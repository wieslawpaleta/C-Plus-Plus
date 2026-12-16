#include "Raeuber.h"                                 // Einbinden des Raeuber-Headers (Dołączenie nagłówka Raeuber)
#include <random>                                    // Einbinden der Zufallsbibliothek (Dołączenie biblioteki losowości)
#include <cmath>                                     // Einbinden von std::abs (Dołączenie std::abs)

// Konstruktor mit Initialisierungsliste (Konstruktor z listą inicjalizacyjną)
Raeuber::Raeuber(int startEnergie, int startX, int startY)
    : energie(startEnergie), xPosition(startX), yPosition(startY) {} // Initialisiert Felder (Inicjalizuje pola)

// Jagt nächste Beute oder bewegt sich zufällig (Poluje na najbliższą ofiarę lub rusza się losowo)
void Raeuber::jagenOderBewegen(const std::vector<Organismus>& beuteListe, int maxGrenze) {
    if (beuteListe.empty()) {                      // Keine Beute vorhanden (Brak ofiar)
        std::random_device rd;                     // Zufallsquelle (Źródło losowości)
        std::mt19937 gen(rd());                    // Generator (Generator)
        std::uniform_int_distribution<> schritt(-1, 1); // Schrittweite -1..1 (Krok -1..1)
        xPosition += schritt(gen);                 // Zufälliger Schritt X (Losowy krok X)
        yPosition += schritt(gen);                 // Zufälliger Schritt Y (Losowy krok Y)
    } else {
        const Organismus* naechsteBeute = nullptr; // Zeiger auf nächste Beute (Wskaźnik na najbliższą ofiarę)
        int kleinsteDistanz = 1000000;             // Großer Startwert (Duża wartość początkowa)

        for (const auto& b : beuteListe) {         // Durchsucht Beute-Liste (Przeszukuje listę ofiar)
            if (!b.lebt()) continue;               // Ignoriert tote/gefressene Beute (Ignoruje martwe/zjedzone ofiary)
            int distanz = std::abs(b.getX() - xPosition) + std::abs(b.getY() - yPosition); // Distanz (Dystans)
            if (distanz < kleinsteDistanz) {       // Nähere Beute (Bliższa ofiara)
                kleinsteDistanz = distanz;         // Aktualisiert Minimum (Aktualizuje minimum)
                naechsteBeute = &b;                // Speichert Adresse (Zapisuje adres)
            }
        }

        if (naechsteBeute != nullptr) {            // Ziel gefunden (Znaleziono cel)
            if (xPosition < naechsteBeute->getX()) xPosition += 1;      // Schritt nach rechts (Krok w prawo)
            else if (xPosition > naechsteBeute->getX()) xPosition -= 1; // Schritt nach links (Krok w lewo)

            if (yPosition < naechsteBeute->getY()) yPosition += 1;      // Schritt nach unten (Krok w dół)
            else if (yPosition > naechsteBeute->getY()) yPosition -= 1; // Schritt nach oben (Krok w górę)
        }
    }

    if (xPosition < 0) xPosition = 0;              // Linke Grenze (Lewa granica)
    if (xPosition > maxGrenze) xPosition = maxGrenze; // Rechte Grenze (Prawa granica)
    if (yPosition < 0) yPosition = 0;              // Untere Grenze (Dolna granica)
    if (yPosition > maxGrenze) yPosition = maxGrenze; // Obere Grenze (Górna granica)

    if (energie > 0) {                             // Energieverbrauch prüfen (Sprawdza zużycie energii)
        energie -= 2;                              // Raubtier verbraucht 2 Energie (Drapieżnik zużywa 2 energie)
    }
}

void Raeuber::energieErhoehen(int menge) { energie += menge; } // Erhöht Energie (Zwiększa energię)
int Raeuber::getX() const { return xPosition; }    // Gibt X zurück (Zwraca X)
int Raeuber::getY() const { return yPosition; }    // Gibt Y zurück (Zwraca Y)
bool Raeuber::lebt() const { return energie > 0; } // Prüft Lebensstatus (Sprawdza, czy żyje)
