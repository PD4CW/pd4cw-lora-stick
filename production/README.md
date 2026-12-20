# Ordering the board

> [!WARNING]
> The first boards have not been built yet. Ordering now is at your own risk.

## Files

- `gerbers.zip`: the board
- `BOM_JLC.csv`: parts list
- `CPL_JLC.csv`: placement list

## Settings at JLCPCB

1. Upload `gerbers.zip`.
2. Choose 2 layers, 1.6 mm, 1 oz copper and HASL finish. Every color works; purple is shown in the pictures.
3. Switch on **PCB Assembly**: Economic, top side.
4. Upload the BOM and CPL files.
5. Check the placement preview before paying:
   - pin 1 of U3, U4, U5, U7, Q1, Q2 and Q3
   - the stripe on D1, D2 and D3
   - the position of SW1 and SW2

JLCPCB fits 37 small parts. The XIAO, radio, battery holder and connectors are soldered by hand, see the [build guide](../docs/build.md).

## Price

Calculated on 20 December 2026, including 21% VAT, without shipping:

| Boards | Total | Each |
|---|---|---|
| 5 | €41 | €8.30 |
| 10 | €51 | €5.13 |
| 30 | €86 | €2.87 |
