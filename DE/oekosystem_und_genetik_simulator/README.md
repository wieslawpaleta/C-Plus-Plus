# Ökosystem- & Genetik-Simulator (C++)

Eine objektorientierte C++-Simulation eines kleinen Ökosystems mit genetischer Vererbung, Mutation, gezielter Nahrungssuche, Räuber-Beute-Dynamik und CSV-Datenexport.

## Features
- **Genetik (`DNA`):** Sequenzen aus `ATCG`, Vererbung mit Mutation sowie genetisch beeinflusste Wahrnehmungsreichweite.
- **Beute (`Organismus`):** Energiehaushalt, Bewegung in Richtung sichtbarer Nahrung und Fortpflanzung bei ausreichender Energie.
- **Raubtiere (`Raeuber`):** Jagd auf Organismen, Energiegewinn durch Beute und höherer Energieverbrauch.
- **Umwelt & Analyse (`Welt`):** Automatisches Spawnen von Nahrung, Konsolen-Kartenansicht (`O`, `R`, `N`, `.`), Statistiken und Export nach `simulation_daten.csv`.

## Kompilieren und Ausführen (g++)
```bash
g++ -std=c++17 -Wall -Wextra main.cpp DNA.cpp Organismus.cpp Raeuber.cpp Welt.cpp -o simulator
./simulator