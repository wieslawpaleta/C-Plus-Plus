#include "Organismus.h"                              // Einbinden des Organismus-Headers (Dołączenie nagłówka Organismus)
#include <iostream>                                  // Einbinden von std::cout (Dołączenie std::cout)
#include <random>                                    // Einbinden von Zufallsgeneratoren (Dołączenie generatorów losowych)
#include <cmath>                                     // Einbinden von std::abs (Dołączenie std::abs)

// Konstruktor für erste Generation (Konstruktor dla pierwszego pokolenia)
Organismus::Organismus(size_t dnaLaenge, int startEnergie, int startX, int startY)
    : dna(dnaLaenge), energie(startEnergie), xPosition(startX), yPosition(startY) {} // Initialisierungsliste (Lista inicjalizacyjna)

// Konstruktor für Nachkommen mit Mutation (Konstruktor dla potomka z mutacją)
Organismus::Organismus(const DNA& elternDna, int startX, int startY, int startEnergie)
    : dna(elternDna, 0.20), energie(startEnergie), xPosition(startX), yPosition(startY) {} // 20% Mutationen (20% mutacji)

// Gibt Zustand in der Konsole aus (Wyświetla stan w konsoli)
void Organismus::statusAnzeigen() const {
    std::cout << "Pos: (" << xPosition << ", " << yPosition
              << ") | Energie: " << energie
              << " | Sicht: " << dna.berechneSichtweite()
              << " | DNA: " << dna.getSequenz() << std::endl; // Statuszeile (Linia statusu)
}

// Zufällige Bewegung auf dem Raster (Losowy ruch na siatce)
void Organismus::zufaelligBewegen(int maxGrenze) {
    std::random_device rd;                         // Zufallsquelle (Źródło losowości)
    std::mt19937 gen(rd());                        // Generator (Generator)
    std::uniform_int_distribution<> schritt(-1, 1); // Schritt -1, 0 oder 1 (Krok -1, 0 lub 1)

    xPosition += schritt(gen);                     // X aktualisieren (Aktualizuje X)
    yPosition += schritt(gen);                     // Y aktualisieren (Aktualizuje Y)
    begrenzenUndEnergieVerbrauchen(maxGrenze);     // Grenzen & Energie prüfen (Sprawdza granice i energię)
}

// Sucht nächste Nahrung innerhalb der Sichtweite (Szuka najbliższego jedzenia w zasięgu wzroku)
void Organismus::bewegenZurNahrung(const std::vector<Nahrung>& nahrungen, int maxGrenze) {
    int sichtweite = dna.berechneSichtweite();       // Sichtweite ermitteln (Wyznacza zasięg widzenia)
    const Nahrung* naechsteNahrung = nullptr;      // Zeiger auf Ziel (Wskaźnik na cel)
    int kleinsteDistanz = sichtweite + 1;          // Maximaler Suchradius (Maksymalny promień wyszukiwania)

    for (const auto& n : nahrungen) {              // Alle Nahrungsquellen prüfen (Sprawdza wszystkie źródła jedzenia)
        int distanz = std::abs(n.xPosition - xPosition) + std::abs(n.yPosition - yPosition); // Manhattan-Distanz (Odległość Manhattan)
        if (distanz <= sichtweite && distanz < kleinsteDistanz) { // In Reichweite und näher (W zasięgu i bliżej)
            kleinsteDistanz = distanz;             // Distanz merken (Zapamiętuje dystans)
            naechsteNahrung = &n;                  // Zieladresse merken (Zapamiętuje adres celu)
        }
    }

    if (naechsteNahrung == nullptr) {               // Kein Ziel in Sicht (Brak celu w zasięgu wzroku)
        zufaelligBewegen(maxGrenze);               // Zufällig laufen (Idzie losowo)
        return;                                    // Früher Rücksprung (Wczesne zakończenie)
    }

    if (xPosition < naechsteNahrung->xPosition) xPosition += 1;      // Nach rechts (W prawo)
    else if (xPosition > naechsteNahrung->xPosition) xPosition -= 1; // Nach links (W lewo)

    if (yPosition < naechsteNahrung->yPosition) yPosition += 1;      // Nach unten (W dół)
    else if (yPosition > naechsteNahrung->yPosition) yPosition -= 1; // Nach oben (W górę)

    begrenzenUndEnergieVerbrauchen(maxGrenze);     // Grenzen & Energie prüfen (Sprawdza granice i energię)
}

// Begrenzt Koordinaten und zieht Bewegungsenergie ab (Ogranicza współrzędne i odejmuje energię ruchu)
void Organismus::begrenzenUndEnergieVerbrauchen(int maxGrenze) {
    if (xPosition < 0) xPosition = 0;              // Linke Grenze (Lewa granica)
    if (xPosition > maxGrenze) xPosition = maxGrenze; // Rechte Grenze (Prawa granica)
    if (yPosition < 0) yPosition = 0;              // Untere Grenze (Dolna granica)
    if (yPosition > maxGrenze) yPosition = maxGrenze; // Obere Grenze (Górna granica)

    if (energie > 0) {                             // Nur bei positiver Energie (Tylko gdy energia > 0)
        energie--;                                 // 1 Energiepunkt Kosten (Koszt 1 punktu energii)
    }
}

// Erhöht Energie (Zwiększa energię)
void Organismus::energieErhoehen(int menge) {
    energie += menge;                              // Addiert menge (Dodaje menge)
}

// Markiert als gefressen (Oznacza jako zjedzony)
void Organismus::markiereAlsGefressen() {
    gefressen = true;                              // Setzt gefressen auf true (Ustawia gefressen na true)
}

int Organismus::getX() const { return xPosition; }   // Gibt X zurück (Zwraca X)
int Organismus::getY() const { return yPosition; }   // Gibt Y zurück (Zwraca Y)
int Organismus::getEnergie() const { return energie; } // Gibt Energie zurück (Zwraca energię)
int Organismus::getSichtweite() const { return dna.berechneSichtweite(); } // Gibt Sichtweite zurück (Zwraca zasięg widzenia)

bool Organismus::lebt() const { return energie > 0 && !gefressen; } // Prüft Lebendstatus (Sprawdza, czy żyje)
bool Organismus::kannReproduzieren() const { return energie >= 60; } // Prüft Schwellenwert 60 (Sprawdza próg 60)

// Teilt Energie und erzeugt Nachkommen (Dzieli energię i tworzy potomka)
Organismus Organismus::reproduzieren() {
    energie /= 2;                                  // Hälfte der Energie an Nachkommen (Połowa energii dla potomka)
    return Organismus(dna, xPosition, yPosition, energie); // Neuer Organismus (Nowy organizm)
}
