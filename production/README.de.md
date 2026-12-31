#### [Nederlands](README.nl.md) · [English](README.md) · **Deutsch**

# Platine bestellen

> [!WARNING]
> Die ersten Platinen werden produziert und sind noch nicht vollständig getestet: eine Bestellung jetzt erfolgt auf eigenes Risiko. Nach der Freigabe gibt es sie auch bei PD4CW.

Dateien: `gerbers.zip` (Platine), `BOM_JLC.csv` (Bauteile), `CPL_JLC.csv` (Bestückung).

## Bei JLCPCB

1. `gerbers.zip` hochladen: 2 Lagen, 1,6 mm, 1 oz, HASL oder ENIG. Die Bilder zeigen Grün mit ENIG. Andere Farben können Bestückungsoptionen oder Preis ändern: vor dem Bezahlen prüfen.
2. **PCB Assembly** einschalten: Economic, Oberseite. BOM und CPL hochladen.
3. Bestückungsvorschau prüfen:
   - Pin 1 von U3, U4, U5, U7, Q1, Q2, Q3, Q4
   - Streifen auf D1, D2, D3 und LED1 (Kathode zu U4)
   - SW1 und SW2
   - Tooling Holes, falls JLCPCB sie hinzufügt: nicht im Antennenbereich oder auf Leiterbahnen

JLCPCB bestückt 43 kleine Bauteile. XIAO, Funkmodul, Halter und Stecker lötest du selbst: [Bauanleitung](../docs/de/build.md).
