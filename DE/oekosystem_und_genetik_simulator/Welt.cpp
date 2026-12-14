#include "Welt.h"                                    // Einbinden des Welt-Headers (Dołączenie nagłówka Welt)
#include <iostream>                                  // Einbinden von std::cout / std::cerr (Dołączenie std::cout / std::cerr)
#include <random>                                    // Einbinden von Zufallsgeneratoren (Dołączenie generatorów losowych)
#include <algorithm>                                 // Einbinden von std::remove_if (Dołączenie std::remove_if)
#include <fstream>                                   // Einbinden von std::ofstream (Dołączenie std::ofstream)

// Konstruktor der Welt (Konstruktor świata)
Welt::Welt(int weltGroesse) : groesse(weltGroesse) {} // Initialisiert groesse (Inicjalizuje groesse)

void Welt::organismusHinzufuegen(const Organismus& org) {
    organismen.push_back(org);                     // Fügt Organismus hinzu (Dodaje organizm)
}

void Welt::raeuberHinzufuegen(const Raeuber& r) {
    raeuberListe.push_back(r);                     // Fügt Raubtier hinzu (Dodaje drapieżnika)
}

// Erzeugt zufällige Nahrungsquellen (Generuje losowe źródła jedzenia)
void Welt::nahrungSpawnen(int anzahl) {
    std::random_device rd;                         // Zufallsquelle (Źródło losowości)
    std::mt19937 gen(rd());                        // Generator (Generator)
    std::uniform_int_distribution<> dis(0, groesse); // Koordinatenbereich 0..groesse (Zakres współrzędnych 0..groesse)

    for (int i = 0; i < anzahl; ++i) {             // Schleife für anzahl Stücke (Pętla dla anzahl sztuk)
        int zufallX = dis(gen);                    // Zufälliges X (Losowe X)
        int zufallY = dis(gen);                    // Zufälliges Y (Losowe Y)
        nahrungen.push_back(Nahrung(zufallX, zufallY, 25)); // Nahrung anlegen (Tworzy jedzenie)
    }
}

// Zeichnet die Weltkarte in der Konsole (Rysuje mapę świata w konsoli)
void Welt::visualisieren() const {
    std::cout << "\n--- WELTKARTE (MAPA ŚWIATA) ---" << std::endl; // Überschrift (Nagłówek)

    for (int y = 0; y <= groesse; ++y) {           // Zeilen / Y-Achse (Wiersze / oś Y)
        for (int x = 0; x <= groesse; ++x) {       // Spalten / X-Achse (Kolumny / oś X)
            char symbol = '.';                     // Leeres Feld (Puste pole)

            for (const auto& n : nahrungen) {      // Prüft Nahrung (Sprawdza jedzenie)
                if (n.xPosition == x && n.yPosition == y) {
                    symbol = 'N';                  // Symbol für Nahrung (Symbol jedzenia)
                    break;                         // Schleife verlassen (Przerywa pętlę)
                }
            }

            for (const auto& o : organismen) {     // Prüft Organismen (Sprawdza organizmy)
                if (o.getX() == x && o.getY() == y) {
                    symbol = 'O';                  // Symbol für Organismus (Symbol organizmu)
                    break;                         // Schleife verlassen (Przerywa pętlę)
                }
            }

            for (const auto& r : raeuberListe) {     // Prüft Raubtiere (Sprawdza drapieżniki)
                if (r.getX() == x && r.getY() == y) {
                    symbol = 'R';                  // Symbol für Raubtier (Symbol drapieżnika)
                    break;                         // Schleife verlassen (Przerywa pętlę)
                }
            }

            std::cout << symbol << " ";            // Gibt Feldzeichen aus (Wypisuje znak pola)
        }
        std::cout << std::endl;                    // Zeilenumbruch (Nowa linia)
    }
    std::cout << "-------------------------------" << std::endl; // Trennlinie (Linia oddzielająca)
}

// Berechnet, protokolliert und zeigt Statistiken an (Oblicza, rejestruje i wyświetla statystyki)
void Welt::statistikenErfassenUndAnzeigen() {
    double durchschnittsEnergie = 0.0;             // Durchschnittliche Energie (Średnia energia)
    double durchschnittsSicht = 0.0;               // Durchschnittliche Sichtweite (Średni zasięg widzenia)

    if (!organismen.empty()) {                     // Falls Organismen vorhanden (Jeśli są organizmy)
        int gesamtEnergie = 0;                     // Energiesumme (Suma energii)
        int gesamtSicht = 0;                       // Sichtweitensumme (Suma zasięgów widzenia)
        for (const auto& o : organismen) {         // Summiert Werte (Sumuje wartości)
            gesamtEnergie += o.getEnergie();       // Addiert Energie (Dodaje energię)
            gesamtSicht += o.getSichtweite();      // Addiert Sichtweite (Dodaje zasięg widzenia)
        }
        durchschnittsEnergie = static_cast<double>(gesamtEnergie) / organismen.size(); // Mittelwert Energie (Średnia energii)
        durchschnittsSicht = static_cast<double>(gesamtSicht) / organismen.size();     // Mittelwert Sicht (Średnia widzenia)
    }

    StatistikEintrag eintrag;                      // Neuer Statistikdatensatz (Nowy rekord statystyk)
    eintrag.schritt = aktuellerSchritt;            // Schritt setzen (Ustawia krok)
    eintrag.anzahlOrganismen = organismen.size(); // Anzahl Organismen (Liczba organizmów)
    eintrag.anzahlRaeuber = raeuberListe.size();   // Anzahl Raubtiere (Liczba drapieżników)
    eintrag.anzahlNahrung = nahrungen.size();      // Anzahl Nahrung (Liczba jedzenia)
    eintrag.gesamtGeburten = gesamtGeburten;       // Gesamte Geburten (Łączne narodziny)
    eintrag.gesamtTode = gesamtTode;               // Gesamte Tode (Łączne zgony)
    eintrag.gesamtErbeutet = gesamtErbeutet;       // Gesamte Beute (Łączne upolowane)
    eintrag.gesamtGegessen = gesamtGegessen;       // Gesamte Nahrung verzehrt (Łączne zjedzone jedzenie)
    eintrag.durchschnittsEnergie = durchschnittsEnergie; // Energie speichern (Zapisuje energię)
    eintrag.durchschnittsSicht = durchschnittsSicht;     // Sicht speichern (Zapisuje zasięg widzenia)
    statistikHistorie.push_back(eintrag);          // In Historie speichern (Zapisuje do historii)

    std::cout << "=== OEKOSYSTEM STATISTIKEN (STATYSTYKI EKOSYSTEMU) ===" << std::endl; // Titel (Tytuł)
    std::cout << "Schritt (Krok):                        " << aktuellerSchritt << std::endl; // Schritt (Krok)
    std::cout << "Lebende Organismen (Żyjące organizmy): " << organismen.size() << std::endl; // Organismen (Organizmy)
    std::cout << "Lebende Raubtiere (Żyjące drapieżniki): " << raeuberListe.size() << std::endl; // Raubtiere (Drapieżniki)
    std::cout << "Verfügbare Nahrung (Dostępne jedzenie): " << nahrungen.size() << std::endl; // Nahrung (Jedzenie)
    std::cout << "Gesamte Geburten (Łączne narodziny):   " << gesamtGeburten << std::endl; // Geburten (Narodziny)
    std::cout << "Gesamte Tode (Łączne zgony):         " << gesamtTode << std::endl;     // Tode (Zgony)
    std::cout << "Erbeutete Tiere (Upolowane ofiary):    " << gesamtErbeutet << std::endl; // Erbeutet (Upolowane)
    std::cout << "Verzehrte Nahrung (Zjedzone jedzenie): " << gesamtGegessen << std::endl; // Gegessen (Zjedzone)
    std::cout << "Durchschnittsenergie (Średnia energia):   " << durchschnittsEnergie << std::endl; // Energie (Energia)
    std::cout << "Durchschnittssicht (Średni zasięg wzroku): " << durchschnittsSicht << std::endl; // Sicht (Wzrok)
    std::cout << "==================================================" << std::endl; // Trennlinie (Linia oddzielająca)
}

// Schreibt alle Statistikdaten in eine CSV-Datei (Zapisuje wszystkie dane statystyczne do pliku CSV)
void Welt::exportiereAlsCSV(const std::string& dateiName) const {
    std::ofstream datei(dateiName);                // Öffnet Datei zum Schreiben (Otwiera plik do zapisu)

    if (!datei.is_open()) {                        // Prüft Öffnung (Sprawdza otwarcie)
        std::cerr << "Fehler beim Oeffnen der CSV-Datei! (Błąd podczas otwierania pliku CSV!)" << std::endl; // Fehler (Błąd)
        return;                                    // Abbrechen (Przerywa)
    }

    datei << "Schritt,Organismen,Raeuber,Nahrung,Geburten,Tode,Erbeutet,Gegessen,DurchschnittsEnergie,DurchschnittsSicht\n"; // Header (Nagłówek)

    for (const auto& eintrag : statistikHistorie) { // Schreibt jede Zeile (Zapisuje każdy wiersz)
        datei << eintrag.schritt << ","
              << eintrag.anzahlOrganismen << ","
              << eintrag.anzahlRaeuber << ","
              << eintrag.anzahlNahrung << ","
              << eintrag.gesamtGeburten << ","
              << eintrag.gesamtTode << ","
              << eintrag.gesamtErbeutet << ","
              << eintrag.gesamtGegessen << ","
              << eintrag.durchschnittsEnergie << ","
              << eintrag.durchschnittsSicht << "\n"; // CSV-Zeile (Wiersz CSV)
    }

    datei.close();                                 // Schließt Datei (Zamyka plik)
    std::cout << "CSV exportiert nach (Wyeksportowano CSV do): " << dateiName << std::endl; // Bestätigung (Potwierdzenie)
}