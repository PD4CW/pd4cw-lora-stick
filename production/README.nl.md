#### **Nederlands** · [English](README.md) · [Deutsch](README.de.md)

# Het printje bestellen

> [!WARNING]
> De eerste printjes worden geproduceerd, maar zijn nog niet volledig getest. Nu bestellen is op eigen risico. Komt ook beschikbaar via PD4CW zodra het getest en goedgekeurd is.

## Bestanden

- `gerbers.zip`: het printje
- `BOM_JLC.csv`: onderdelenlijst
- `CPL_JLC.csv`: plaatsingslijst

## Instellingen bij JLCPCB

1. Upload `gerbers.zip`.
2. Kies 2 lagen, 1,6 mm, 1 oz koper en HASL- of ENIG-afwerking. De plaatjes tonen groen met ENIG, zoals besteld. Andere kleuren kunnen de assemblage-opties of de prijs veranderen (paars met ENIG dwingt bijvoorbeeld Standard-assemblage af): kijk wat JLCPCB aanbiedt voordat je betaalt.
3. Zet **PCB Assembly** aan: Economic, bovenkant.
4. Upload de BOM- en CPL-bestanden.
5. Controleer het plaatsingsvoorbeeld voordat je betaalt:
   - pin 1 van U3, U4, U5, U7, Q1, Q2, Q3 en Q4
   - de streep op D1, D2 en D3, en op LED1 (kathode richting U4)
   - de positie van SW1 en SW2
   - tooling holes: JLCPCB kan ze toevoegen. Zorg dat ze niet in het antennegebied of op banen liggen.

JLCPCB monteert 43 kleine onderdelen. De XIAO, radio, accuhouder en connectors worden met de hand gesoldeerd, zie de [bouwhandleiding](../docs/nl/build.md).
