#### [Nederlands](README.nl.md) · [English](README.md) · **Deutsch**

# Die Platine bestellen

> [!WARNING]
> Die ersten Platinen werden gefertigt, sind aber noch nicht vollständig getestet. Eine Bestellung jetzt erfolgt auf eigenes Risiko. Sie werden auch über PD4CW erhältlich sein, sobald sie getestet und freigegeben sind.

## Dateien

- `gerbers.zip`: die Platine
- `BOM_JLC.csv`: Stückliste
- `CPL_JLC.csv`: Bestückungsliste

## Einstellungen bei JLCPCB

1. Lade `gerbers.zip` hoch.
2. Wähle 2 Lagen, 1,6 mm, 1 oz Kupfer und HASL- oder ENIG-Oberfläche. Die Bilder zeigen Grün mit ENIG, wie bestellt. Andere Farben können die Bestückungsoptionen oder den Preis ändern (zum Beispiel erzwingt Lila mit ENIG die Standard-Bestückung): prüfe vor der Zahlung, was JLCPCB anbietet.
3. Schalte **PCB Assembly** ein: Economic, Oberseite.
4. Lade die BOM- und CPL-Dateien hoch.
5. Prüfe die Bestückungsvorschau, bevor du bezahlst:
   - Pin 1 von U3, U4, U5, U7, Q1, Q2, Q3 und Q4
   - der Streifen an D1, D2 und D3 sowie an LED1 (Kathode Richtung U4)
   - die Position von SW1 und SW2
   - Tooling Holes: JLCPCB kann sie hinzufügen. Stelle sicher, dass sie nicht im Antennenbereich oder auf Leiterbahnen liegen.

JLCPCB bestückt 43 kleine Bauteile. XIAO, Funkmodul, Akkuhalter und Steckverbinder werden von Hand gelötet, siehe die [Bauanleitung](../docs/de/build.md).
