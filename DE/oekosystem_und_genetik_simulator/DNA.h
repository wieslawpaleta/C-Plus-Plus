#ifndef DNA_H                                      // Verhindert mehrfaches Einbinden der Datei (Zapobiega wielokrotnemu dołączaniu pliku)
#define DNA_H                                      // Definiert das Header-Makro DNA_H (Definiuje makro nagłówkowe DNA_H)

#include <string>                                  // Einbinden der String-Bibliothek (Dołączenie biblioteki stringów)
#include <cstddef>                                 // Einbinden für size_t (Dołączenie dla typu size_t)

// Klasse zur Darstellung der DNA eines Organismus (Klasa reprezentująca DNA organizmu)
class DNA {
private:
    std::string genSequenz;                        // Speichert die Gen-Sequenz (Przechowuje sekwencję genów)
    std::string basen = "ATCG";                    // Verfügbare Basen (Dostępne zasady azotowe)

public:
    DNA(size_t laenge);                            // Konstruktor für zufällige DNA (Konstruktor losowego DNA)
    DNA(const DNA& elternDna, double mutationsRate); // Konstruktor für mutierte Nachkommen-DNA (Konstruktor zmutowanego DNA potomka)

    int berechneSichtweite() const;                // Berechnet Wahrnehmungsreichweite (Oblicza zasięg widzenia)
    std::string getSequenz() const;                // Gibt DNA-Sequenz zurück (Zwraca sekwencję DNA)
};

#endif                                             // Ende des Include-Guards (Koniec strażnika nagłówka)
