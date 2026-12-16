#include "Welt.h"                                    // Einbinden der Welt-Klasse (Dołączenie klasy Welt)
#include <iostream>                                  // Einbinden von std::cout (Dołączenie std::cout)

// Hauptprogramm (Program główny)
int main() {
    std::cout << "--- Oekosystem & Genetik Simulator ---" << std::endl; // Startmeldung (Komunikat startowy)

    Welt meineWelt(9);                             // Erstellt 10x10-Welt (0..9) (Tworzy świat 10x10 (0..9))

    meineWelt.organismusHinzufuegen(Organismus(10, 45, 2, 2)); // Erster Organismus (Pierwszy organizm)
    meineWelt.organismusHinzufuegen(Organismus(10, 45, 7, 7)); // Zweiter Organismus (Drugi organizm)
    meineWelt.raeuberHinzufuegen(Raeuber(30, 5, 5));          // Raubtier hinzufügen (Dodaje drapieżnika)

    meineWelt.visualisieren();                     // Initiale Karte ausgeben (Wyświetla początkową mapę)

    for (int i = 0; i < 10; ++i) {                 // 10 Simulationsschritte (10 kroków symulacji)
        meineWelt.simulieren();                    // Simuliert einen Schritt (Symuluje jeden krok)
        meineWelt.visualisieren();                 // Zeigt Karte an (Wyświetla mapę)
        meineWelt.statistikenErfassenUndAnzeigen(); // Zeigt & speichert Statistik (Wyświetla i zapisuje statystyki)
    }

    meineWelt.exportiereAlsCSV("simulation_daten.csv"); // Exportiert Daten als CSV (Eksportuje dane do CSV)

    return 0;                                      // Programmende ohne Fehler (Koniec programu bez błędów)
}
