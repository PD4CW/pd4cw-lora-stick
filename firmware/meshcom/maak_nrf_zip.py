"""Maakt de nRF52840-updatepakketten (DFU-zip voor de Nordic-app "nRF Device Firmware Update") uit de
bestanden van de installatiepagina: github/docs/flash/nrf-<module>.bin + .dat -> nrf-<module>.zip.

Gebruik:  python maak_nrf_zip.py
Controleert per module dat de CRC16 in het init-pakket (.dat) bij de .bin hoort (anders weigert de bootloader).
"""
import json, struct, zipfile
from pathlib import Path

DOEL = Path(__file__).resolve().parents[2] / "github" / "docs" / "flash"
MODULES = ["e22-400m22s", "e22-400m30s", "e22-400m22s-gps", "e22-400m30s-gps"]


def crc16(data):  # CRC-16/CCITT-FALSE zoals de Nordic legacy-DFU (init 0xFFFF)
    crc = 0xFFFF
    for b in data:
        crc = ((crc >> 8) | (crc << 8)) & 0xFFFF
        crc ^= b
        crc ^= (crc & 0xFF) >> 4
        crc ^= (crc << 12) & 0xFFFF
        crc ^= ((crc & 0xFF) << 5) & 0xFFFF
    return crc


for mod in MODULES:
    b = (DOEL / f"nrf-{mod}.bin").read_bytes()
    d = (DOEL / f"nrf-{mod}.dat").read_bytes()
    dev_type, dev_rev, app_ver, n_sd = struct.unpack("<HHIH", d[:10])
    sd = list(struct.unpack("<" + "H" * n_sd, d[10:10 + 2 * n_sd]))
    crc_dat = struct.unpack("<H", d[10 + 2 * n_sd:12 + 2 * n_sd])[0]
    if crc16(b) != crc_dat:
        raise SystemExit(f"{mod}: CRC van .bin ({crc16(b):04x}) past niet bij .dat ({crc_dat:04x})")
    manifest = {"manifest": {"application": {"bin_file": "firmware.bin", "dat_file": "firmware.dat",
                "init_packet_data": {"application_version": app_ver, "device_revision": dev_rev,
                                     "device_type": dev_type, "firmware_crc16": crc_dat, "softdevice_req": sd}},
                "dfu_version": 0.5}}
    with zipfile.ZipFile(DOEL / f"nrf-{mod}.zip", "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("manifest.json", json.dumps(manifest, indent=4))
        z.writestr("firmware.bin", b)
        z.writestr("firmware.dat", d)
    print(f"{mod:16} {len(b)} bytes  crc {crc_dat:04x}  sd {[hex(x) for x in sd]}  -> nrf-{mod}.zip")
