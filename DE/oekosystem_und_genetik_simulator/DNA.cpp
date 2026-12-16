#include "DNA.h"                                   // Einbinden des eigenen Headers (Dołączenie własnego pliku nagłówkowego)
#include <random>                                  // Einbinden der Zufallszahlen-Bibliothek (Dołączenie biblioteki losowości)

// Konstruktor 1: Generiert eine zufällige DNA-Sequenz (Konstruktor 1: Generuje losową sekwencję DNA)
DNA::DNA(size_t laenge) {
    std::random_device rd;                         // Hardware-Zufallsquelle (Sprzętowe źródło losowości)
    std::mt19937 gen(rd());                        // Mersenne-Twister-Generator (Generator Mersenne-Twister)
    std::uniform_int_distribution<> dis(0, 3);     // Zufallszahl zwischen 0 und 3 (Liczba losowa od 0 do 3)

    for (size_t i = 0; i < laenge; ++i) {          // Schleife über gewünschte DNA-Länge (Pętla po żądanej długości DNA)
        genSequenz += basen[dis(gen)];             // Fügt zufällige Basis hinzu (Dodaje losową zasadę)
    }
}

// Konstruktor 2: Kopiert und mutiert Eltern-DNA (Konstruktor 2: Kopiuje i mutuje DNA rodzica)
DNA::DNA(const DNA& elternDna, double mutationsRate) {
    genSequenz = elternDna.genSequenz;             // Kopiert Elternsequenz (Kopiuje sekwencję rodzica)
    std::random_device rd;                         // Zufallsquelle (Źródło losowości)
    std::mt19937 gen(rd());                        // Zufallsgenerator (Generator losowy)
    std::uniform_real_distribution<> wahrscheinlichkeit(0.0, 1.0); // Bereich [0.0, 1.0) (Zakres [0.0, 1.0))
    std::uniform_int_distribution<> basenAuswahl(0, 3); // Basis-Index 0..3 (Indeks zasady 0..3)

    for (size_t i = 0; i < genSequenz.length(); ++i) { // Prüft jede Position (Sprawdza każdą pozycję)
        if (wahrscheinlichkeit(gen) < mutationsRate) { // Mutiert bei Treffer (Mutuje przy trafieniu)
            genSequenz[i] = basen[basenAuswahl(gen)]; // Neue Basis setzen (Ustawia nową zasadę)
        }
    }
}

// Berechnet Sichtweite anhand von 'A' und 'G' (Oblicza zasięg widzenia na podstawie 'A' oraz 'G')
int DNA::berechneSichtweite() const {
    int reichweite = 2;                            // Startwert der Sichtweite (Wartość początkowa zasięgu)
    for (char base : genSequenz) {                 // Iteriert durch DNA-Zeichen (Iteruje po znakach DNA)
        if (base == 'A' || base == 'G') {          // Vorteilhafte Basen (Korzystne zasady)
            reichweite += 1;                       // Sichtweite um 1 erhöhen (Zwiększa zasięg o 1)
        }
    }
    return reichweite;                             // Gibt Sichtweite zurück (Zwraca zasięg widzenia)
}

// Getter für Sequenz (Getter sekwencji)
std::string DNA::getSequenz() const {
    return genSequenz;                             // Gibt genSequenz zurück (Zwraca genSequenz)
}
