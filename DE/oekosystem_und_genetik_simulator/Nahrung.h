#ifndef NAHRUNG_H                                  // Header-Guard Anfang (Początek strażnika nagłówka)
#define NAHRUNG_H                                  // Definiert NAHRUNG_H (Definiuje NAHRUNG_H)

// Klasse zur Darstellung von Nahrung im Oekosystem (Klasa reprezentująca jedzenie w ekosystemie)
class Nahrung {
public:
    int xPosition;                                 // X-Koordinate (Współrzędna X)
    int yPosition;                                 // Y-Koordinate (Współrzędna Y)
    int energieWert;                               // Energiewert der Nahrung (Wartość energetyczna jedzenia)

    // Konstruktor mit Initialisierungsliste (Konstruktor z listą inicjalizacyjną)
    Nahrung(int x, int y, int energie)
        : xPosition(x), yPosition(y), energieWert(energie) {} // Initialisiert Felder (Inicjalizuje pola)
};

#endif                                             // Header-Guard Ende (Koniec strażnika nagłówka)
