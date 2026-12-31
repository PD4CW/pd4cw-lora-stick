#### [Nederlands](README.nl.md) · **English** · [Deutsch](README.de.md)

# Ordering the board

> [!WARNING]
> The first boards are being produced and not yet fully tested: ordering now is at your own risk. Boards will also be available from PD4CW once approved.

Files: `gerbers.zip` (board), `BOM_JLC.csv` (parts), `CPL_JLC.csv` (placement).

## At JLCPCB

1. Upload `gerbers.zip`: 2 layers, 1.6 mm, 1 oz, HASL or ENIG. Pictures show green with ENIG. Other colours can change assembly options or price: check before paying.
2. Switch on **PCB Assembly**: Economic, top side. Upload BOM and CPL.
3. Check the placement preview:
   - pin 1 of U3, U4, U5, U7, Q1, Q2, Q3, Q4
   - stripe on D1, D2, D3 and LED1 (cathode towards U4)
   - SW1 and SW2
   - tooling holes, if added: not in the antenna area or on tracks

JLCPCB fits 43 small parts. XIAO, radio, holder and connectors are soldered by hand: [build guide](../docs/build.md).
