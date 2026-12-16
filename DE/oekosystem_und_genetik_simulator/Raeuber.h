#ifndef RAEUBER_H                                  // Header-Guard Anfang (Początek strażnika nagłówka)
#define RAEUBER_H                                  // Definiert RAEUBER_H (Definiuje RAEUBER_H)

#include "Organismus.h"                            // Einbinden von Organismus (Dołączenie Organismus)
#include <vector>                                  // Einbinden von std::vector (Dołączenie std::vector)

// Klasse zur Darstellung eines Raubtiers (Klasa reprezentująca drapieżnika)
class Raeuber {
private:
    int energie;                                   // Energie des Raubtiers (Energia drapieżnika)
    int xPosition;                                 // X-Position (Pozycja X)
    int yPosition;                                 // Y-Position (Pozycja Y)

public:
    Raeuber(int startEnergie, int startX, int startY); // Konstruktor (Konstruktor)

    void jagenOderBewegen(const std::vector<Organismus>& beuteListe, int maxGrenze); // Jagd oder Bewegung (Polowanie lub ruch)
    void energieErhoehen(int menge);               // Energie hinzufügen (Dodaje energię)

    int getX() const;                              // Getter für X (Getter dla X)
    int getY() const;                              // Getter für Y (Getter dla Y)
    bool lebt() const;                             // Prüft, ob Raubtier lebt (Sprawdza, czy drapieżnik żyje)
};

#endif                                             // Header-Guard Ende (Koniec strażnika nagłówka)
