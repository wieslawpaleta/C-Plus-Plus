#ifndef WELT_H                                     // Header-Guard Anfang (Początek strażnika nagłówka)
#define WELT_H                                     // Definiert WELT_H (Definiuje WELT_H)

#include "Organismus.h"                            // Einbinden von Organismus (Dołączenie Organismus)
#include "Raeuber.h"                               // Einbinden von Raeuber (Dołączenie Raeuber)
#include "Nahrung.h"                               // Einbinden von Nahrung (Dołączenie Nahrung)
#include <vector>                                  // Einbinden von std::vector (Dołączenie std::vector)
#include <string>                                  // Einbinden von std::string (Dołączenie std::string)
#include <cstddef>                                 // Einbinden von size_t (Dołączenie size_t)

// Struktur für Statistikeinträge pro Schritt (Struktura wpisów statystycznych dla kroku)
struct StatistikEintrag {
    int schritt;                                   // Schrittnummer (Numer kroku)
    size_t anzahlOrganismen;                         // Anzahl Organismen (Liczba organizmów)
    size_t anzahlRaeuber;                            // Anzahl Raubtiere (Liczba drapieżników)
    size_t anzahlNahrung;                            // Anzahl Nahrung (Liczba jedzenia)
    int gesamtGeburten;                              // Gesamte Geburten (Łączne narodziny)
    int gesamtTode;                                  // Gesamte Tode (Łączne zgony)
    int gesamtErbeutet;                              // Gesamte erbeutete Tiere (Łączne upolowane ofiary)
    int gesamtGegessen;                              // Gesamte gegessene Nahrung (Łączne zjedzone jedzenie)
    double durchschnittsEnergie;                     // Durchschnittsenergie (Średnia energia)
    double durchschnittsSicht;                       // Durchschnittssichtweite (Średni zasięg widzenia)
};

// Klasse zur Verwaltung der Simulation (Klasa zarządzająca symulacją)
class Welt {
private:
    int groesse;                                   // Weltgröße (Rozmiar świata)
    std::vector<Organismus> organismen;            // Beute-Liste (Lista ofiar)
    std::vector<Raeuber> raeuberListe;             // Raubtier-Liste (Lista drapieżników)
    std::vector<Nahrung> nahrungen;                // Nahrungs-Liste (Lista jedzenia)
    std::vector<StatistikEintrag> statistikHistorie; // Statistik-Verlauf (Historia statystyk)

    int aktuellerSchritt = 0;                      // Aktueller Schritt (Aktualny krok)
    int gesamtGeburten = 0;                        // Geburtenzähler (Licznik narodzin)
    int gesamtTode = 0;                            // Todeszähler (Licznik zgonów)
    int gesamtErbeutet = 0;                        // Beutezähler (Licznik upolowanych)
    int gesamtGegessen = 0;                        // Nahrungszähler (Licznik zjedzonego jedzenia)

public:
    Welt(int weltGroesse);                         // Konstruktor (Konstruktor)

    void organismusHinzufuegen(const Organismus& org); // Organismus hinzufügen (Dodaje organizm)
    void raeuberHinzufuegen(const Raeuber& r);     // Raubtier hinzufügen (Dodaje drapieżnika)
    void nahrungSpawnen(int anzahl);               // Nahrung erzeugen (Generuje jedzenie)
    void visualisieren() const;                    // Kartenansicht ausgeben (Wyświetla mapę)
    void statistikenErfassenUndAnzeigen();         // Statistiken erfassen & ausgeben (Zbiera i wyświetla statystyki)
    void exportiereAlsCSV(const std::string& dateiName) const; // CSV-Export (Eksport CSV)
    void simulieren();                             // Ein Simulationsschritt (Jeden krok symulacji)
};

#endif                                             // Header-Guard Ende (Koniec strażnika nagłówka)
