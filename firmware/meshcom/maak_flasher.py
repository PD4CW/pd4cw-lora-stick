"""Zet de MeshCom-installatiepagina (ESP Web Tools) in github/docs/flash/ klaar uit de bouwuitvoer.

Gebruik (na `pio run` van alle omgevingen, zie LEESMIJ.md):
    python maak_flasher.py P:/pio-build P:/MeshCom-Firmware 4.41a-pd4cw-20261228

Schrijft per module een manifest + firmware, en eenmaal bootloader, partities, otadata en safeboot.
De onderdelen worden los weggeschreven (niet samengevoegd), zodat installeren zonder wissen de
instellingen (NVS op 0x9000) laat staan.
"""
import hashlib, json, shutil, sys
from pathlib import Path

BUILD, REPO, VERSIE = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3]
DOEL = Path(__file__).resolve().parents[2] / "github" / "docs" / "flash"
ENV = "PD4CW-LoRa-Stick-S3-"

# module, band, start-dBm, plafond-dBm, korte uitleg (Engels, voor de pagina)
MODULES = [
    ("E22-400M30S", "433", 18, 22, "1 W"),
    ("E22-400M22S", "433", 22, 22, "160 mW"),
    ("E22P-433M30S", "433", 12, 12, "1 W, leave the E22P 868/915 pads open"),
    ("E22-400M33S", "433", 21, 21, "2 W"),
    ("E22-900M30S", "868", 20, 22, "1 W"),
    ("E22-900M22S", "868", 22, 22, "160 mW"),
    ("E22P-868M30S", "868", 10, 22, "1 W at 10 dBm, solder the E22P 868/915 pads"),
    ("E22-900M33S", "868", 8, 8, "2 W at 8 dBm; any other firmware can destroy this module"),
    ("E22P-915M30S", "915", 13, 22, "1 W, solder the E22P 868/915 pads"),
]


if len(sys.argv) > 4:  # alleen deze modules, bijvoorbeeld: ... 4.41a-pd4cw-20261228 E22-400M30S
    MODULES = [m for m in MODULES if m[0] in sys.argv[4:]]


def md5(p):
    return hashlib.md5(p.read_bytes()).hexdigest()


def main():
    if DOEL.exists():
        for f in DOEL.iterdir():
            if f.suffix in (".bin", ".json") and not f.name.startswith("nrf-"):  # nrf-* = nRF-versie, apart gebouwd
                f.unlink()
    DOEL.mkdir(parents=True, exist_ok=True)

    eerste = BUILD / (ENV + MODULES[0][0])
    gedeeld = {"bootloader.bin": eerste / "bootloader.bin", "partitions.bin": eerste / "partitions.bin",
               "otadata.bin": REPO / "otadata.bin", "safeboot-s3.bin": REPO / "safeboot-s3.bin"}
    for naam, bron in gedeeld.items():
        shutil.copy2(bron, DOEL / naam)

    for mod, band, st, mx, _ in MODULES:
        b = BUILD / (ENV + mod)
        for naam in ("bootloader.bin", "partitions.bin"):  # moeten voor alle modules gelijk zijn
            if md5(b / naam) != md5(DOEL / naam):
                sys.exit(f"{naam} van {mod} verschilt van {MODULES[0][0]}: niet gedeeld te gebruiken")
        fw = f"meshcom-{mod.lower()}.bin"
        shutil.copy2(b / "firmware.bin", DOEL / fw)
        manifest = {
            "name": f"MeshCom for the PD4CW LoRa Stick, XIAO ESP32-S3 + {mod}",
            "version": VERSIE,
            "new_install_prompt_erase": True,
            "builds": [{"chipFamily": "ESP32-S3", "parts": [
                {"path": "bootloader.bin", "offset": 0x0},
                {"path": "partitions.bin", "offset": 0x8000},
                {"path": "otadata.bin", "offset": 0xE000},
                {"path": "safeboot-s3.bin", "offset": 0x10000},
                {"path": fw, "offset": 0xC0000},
            ]}],
        }
        (DOEL / f"manifest-{mod.lower()}.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
        print(f"{mod:13} {band} MHz  start {st:2} dBm  plafond {mx:2} dBm  {fw}")

    # knoppen in index.html vervangen tussen de merktekens
    knop = ('<esp-web-install-button manifest="manifest-{m}.json"><button slot="activate">Install</button>'
            '<span slot="unsupported" class="nosupport">Use Chrome, Edge or Opera on a computer (not Firefox or Safari)</span>'
            '<span slot="not-allowed" class="nosupport">Needs https</span></esp-web-install-button>')
    rijen = []
    for band in ("433", "868", "915"):
        if not any(m[1] == band for m in MODULES):
            continue
        rijen.append(f'<h3>{band} MHz</h3>')
        for mod, b, st, mx, uitleg in MODULES:
            if b != band:
                continue
            grens = f"{st} dBm" if st == mx else f"starts at {st} dBm, max {mx} dBm"
            rijen.append(f'<div class="opt"><div><b>{mod}</b><small>{uitleg} · {grens}</small></div>{knop.format(m=mod.lower())}</div>')
    rijen.append('<p><small>Other modules (E22-M22S, E22-900M30S, E22P, E22-M33S) follow.</small></p>' if len(MODULES) < 9 else '')
    pagina = DOEL / "index.html"
    s = pagina.read_text(encoding="utf-8")
    a, b = "<!-- MODULES -->", "<!-- /MODULES -->"
    s = s[:s.index(a) + len(a)] + "\n" + "\n".join(rijen) + "\n" + s[s.index(b):]
    pagina.write_text(s, encoding="utf-8", newline="\n")
    print("klaar:", DOEL)


main()
