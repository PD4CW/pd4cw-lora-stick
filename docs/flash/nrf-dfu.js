// Serial DFU for the Adafruit nRF52 bootloader (XIAO nRF52840) over Web Serial.
// Port of adafruit-nrfutil (nordicsemi/dfu/dfu_transport_serial.py): 1200 baud touch, then HCI/SLIP packets at 115200.
(function (root) {
  const sleep = ms => new Promise(r => setTimeout(r, ms));
  const DFU_INIT = 1, DFU_START = 3, DFU_DATA = 4, DFU_STOP = 5, MODE_APP = 4;
  const PAGE = 4096, ERASE_MS = 89.7, PAGE_WRITE_MS = 102.4, MAXDATA = 512;

  function crc16(d, crc = 0xffff) {
    for (const b of d) {
      crc = ((crc >> 8) & 0x00ff) | ((crc << 8) & 0xff00);
      crc ^= b;
      crc ^= (crc & 0x00ff) >> 4;
      crc ^= (crc << 8) << 4;
      crc ^= ((crc & 0x00ff) << 4) << 1;
    }
    return crc & 0xffff;
  }
  const i32 = v => [v & 255, (v >> 8) & 255, (v >> 16) & 255, (v >>> 24) & 255];

  function packet(seq, data) {
    const h = [0, 0, 0, 0], n = data.length;
    h[0] = seq | (((seq + 1) % 8) << 3) | (1 << 6) | (1 << 7);
    h[1] = 14 | ((n & 0x000f) << 4);
    h[2] = (n & 0x0ff0) >> 4;
    h[3] = (~(h[0] + h[1] + h[2]) + 1) & 0xff;
    const t = Uint8Array.from([...h, ...data]);
    const c = crc16(t);
    const raw = [...t, c & 255, c >> 8];
    const out = [0xc0];
    for (const b of raw) { if (b === 0xc0) out.push(0xdb, 0xdc); else if (b === 0xdb) out.push(0xdb, 0xdd); else out.push(b); }
    out.push(0xc0);
    return Uint8Array.from(out);
  }

  class Link {
    constructor(port) { this.port = port; this.buf = []; this.seq = 0; this.waiters = []; }
    async open(baud) {
      await this.port.open({ baudRate: baud, flowControl: 'none' });
      this.writer = this.port.writable.getWriter();
      this.reader = this.port.readable.getReader();
      this.pump = (async () => {
        try { for (;;) { const { value, done } = await this.reader.read(); if (done) break; if (value) { for (const b of value) this.buf.push(b); } } } catch (e) { }
      })();
    }
    async close() {
      try { this.reader && await this.reader.cancel(); } catch (e) { }
      try { this.writer && this.writer.releaseLock(); } catch (e) { }
      try { await this.pump; } catch (e) { }
      try { await this.port.close(); } catch (e) { }
    }
    async ack(timeoutMs = 3000) {
      const t0 = Date.now();
      for (;;) {
        const i = this.buf.indexOf(0xc0);
        if (i >= 0) {
          const j = this.buf.indexOf(0xc0, i + 1);
          if (j > i) {
            const frame = this.buf.splice(0, j + 1).slice(i + 1, j);
            const dec = [];
            for (let k = 0; k < frame.length; k++) {
              if (frame[k] === 0xdb) { dec.push(frame[++k] === 0xdc ? 0xc0 : 0xdb); } else dec.push(frame[k]);
            }
            return (dec[0] >> 3) & 7;
          }
        }
        if (Date.now() - t0 > timeoutMs) throw new Error('No answer from the bootloader (timeout).');
        await sleep(5);
      }
    }
    async send(data) {
      this.seq = (this.seq + 1) % 8;
      await this.writer.write(packet(this.seq, data));
      await this.ack();
    }
  }

  // Touch: open at 1200 baud and close, the app resets into the bootloader.
  async function touch(port) {
    await port.open({ baudRate: 1200 });
    await sleep(100);
    await port.close();
  }

  // Send the update over a port that is in bootloader mode. app = Uint8Array (.bin), dat = Uint8Array (.dat)
  async function flashBootloaderPort(port, app, dat, onProgress, onLog) {
    const log = onLog || (() => { });
    const L = new Link(port);
    await L.open(115200);
    try {
      await sleep(100);
      log('Starting the transfer');
      await L.send([...i32(DFU_START), ...i32(MODE_APP), ...i32(0), ...i32(0), ...i32(app.length)]);
      const eraseMs = Math.max(500, (Math.floor(app.length / PAGE) + 1) * ERASE_MS);
      log('Erasing, ' + Math.round(eraseMs / 1000) + ' s');
      await sleep(eraseMs);
      await L.send([...i32(DFU_INIT), ...dat, 0, 0]);
      const n = Math.ceil(app.length / MAXDATA);
      for (let c = 0; c < n; c++) {
        await L.send([...i32(DFU_DATA), ...app.subarray(c * MAXDATA, (c + 1) * MAXDATA)]);
        if (onProgress) onProgress(c + 1, n);
        if (c % 8 === 0) await sleep(PAGE_WRITE_MS);
      }
      await sleep(PAGE_WRITE_MS);
      await L.send(i32(DFU_STOP));
      log('Done, the stick restarts');
    } finally {
      await L.close();
    }
  }

  root.NrfDfu = { crc16, packet, touch, flashBootloaderPort, sleep };
})(typeof window !== 'undefined' ? window : globalThis);
