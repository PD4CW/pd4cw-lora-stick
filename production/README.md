#### [Nederlands](README.nl.md) · **English** · [Deutsch](README.de.md)

# Ordering the board

> [!WARNING]
> The first boards are being produced, but have not yet been fully tested. Ordering now is at your own risk. Will also be available through PD4CW when tested and approved.

## Files

- `gerbers.zip`: the board
- `BOM_JLC.csv`: parts list
- `CPL_JLC.csv`: placement list

## Settings at JLCPCB

1. Upload `gerbers.zip`.
2. Choose 2 layers, 1.6 mm, 1 oz copper and HASL or ENIG finish. The pictures show green with ENIG, as ordered. Other colors can change the assembly options or the price (for example purple with ENIG forces Standard assembly): check what JLCPCB offers before paying.
3. Switch on **PCB Assembly**: Economic, top side.
4. Upload the BOM and CPL files.
5. Check the placement preview before paying:
   - pin 1 of U3, U4, U5, U7, Q1, Q2, Q3 and Q4
   - the stripe on D1, D2 and D3, and on LED1 (cathode towards U4)
   - the position of SW1 and SW2
   - tooling holes: JLCPCB may add them. Make sure they are not in the antenna area or on tracks.

JLCPCB fits 43 small parts. The XIAO, radio, battery holder and connectors are soldered by hand, see the [build guide](../docs/build.md).
