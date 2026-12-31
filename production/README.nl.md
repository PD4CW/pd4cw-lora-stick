#### **Nederlands** · [English](README.md) · [Deutsch](README.de.md)

# Het printje bestellen

> [!WARNING]
> De eerste printjes worden geproduceerd en zijn nog niet volledig getest: nu bestellen is op eigen risico. Na goedkeuring zijn ze ook bij PD4CW te krijgen.

Bestanden: `gerbers.zip` (printje), `BOM_JLC.csv` (onderdelen), `CPL_JLC.csv` (plaatsing).

## Bij JLCPCB

1. Upload `gerbers.zip`: 2 lagen, 1,6 mm, 1 oz, HASL of ENIG. De plaatjes tonen groen met ENIG. Andere kleuren kunnen de montage-opties of de prijs veranderen: controleer vóór het betalen.
2. Zet **PCB Assembly** aan: Economic, bovenkant. Upload BOM en CPL.
3. Controleer de plaatsingsweergave:
   - pen 1 van U3, U4, U5, U7, Q1, Q2, Q3, Q4
   - streep op D1, D2, D3 en LED1 (kathode naar U4)
   - SW1 en SW2
   - tooling holes, als JLCPCB ze toevoegt: niet in het antennegebied of op sporen

JLCPCB plaatst 43 kleine onderdelen. XIAO, radio, houder en connectoren soldeer je zelf: [bouwhandleiding](../docs/nl/build.md).
