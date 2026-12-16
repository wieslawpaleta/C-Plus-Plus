#ifndef ORGANISMUS_H                               // Header-Guard Anfang (Początek strażnika nagłówka)
#define ORGANISMUS_H                               // Definiert ORGANISMUS_H (Definiuje ORGANISMUS_H)

#include "DNA.h"                                   // Einbinden der DNA-Klasse (Dołączenie klasy DNA)
#include "Nahrung.h"                               // Einbinden der Nahrung-Klasse (Dołączenie klasy Nahrung)
#include <vector>                                  // Einbinden von std::vector (Dołączenie std::vector)
#include <cstddef>                                 // Einbinden von size_t (Dołączenie size_t)

// Klasse zur Darstellung eines Beute-Organismus (Klasa reprezentująca organizm-ofiarę)
class Organismus {
private:
    DNA dna;                                       // Genetisches Material (Materiał genetyczny)
    int energie;                                   // Aktuelle Energiepunkte (Aktualne punkty energii)
    int xPosition;                                 // Aktuelle X-Position (Aktualna pozycja X)
    int yPosition;                                 // Aktuelle Y-Position (Aktualna pozycja Y)
    bool gefressen = false;                        // Status, ob gefressen (Informacja, czy zjedzony)

public:
    Organismus(size_t dnaLaenge, int startEnergie, int startX, int startY); // Konstruktor Startgeneration (Konstruktor pierwszego pokolenia)
    Organismus(const DNA& elternDna, int startX, int startY, int startEnergie); // Konstruktor Nachkomme (Konstruktor potomka)

    void statusAnzeigen() const;                   // Zeigt Status an (Wyświetla status)
    void zufaelligBewegen(int maxGrenze);           // Zufälliger Zug (Losowy ruch)
    void bewegenZurNahrung(const std::vector<Nahrung>& nahrungen, int maxGrenze); // Gezielte Nahrungssuche (Celowe szukanie jedzenia)
    void begrenzenUndEnergieVerbrauchen(int maxGrenze); // Grenzen & Energiekosten (Granice i koszt energii)
    void energieErhoehen(int menge);               // Energie hinzufügen (Dodaje energię)
    void markiereAlsGefressen();                   // Als gefressen markieren (Oznacza jako zjedzony)

    int getX() const;                              // Getter für X (Getter dla X)
    int getY() const;                              // Getter für Y (Getter dla Y)
    int getEnergie() const;                        // Getter für Energie (Getter dla energii)
    int getSichtweite() const;                     // Getter für Sichtweite (Getter dla zasięgu widzenia)

    bool lebt() const;                             // Prüft Überleben (Sprawdza, czy żyje)
    bool kannReproduzieren() const;                // Prüft Fortpflanzungsfähigkeit (Sprawdza zdolność do rozmnażania)
    Organismus reproduzieren();                    // Erzeugt Nachkommen (Tworzy potomka)
};

#endif                                             // Header-Guard Ende (Koniec strażnika nagłówka)
