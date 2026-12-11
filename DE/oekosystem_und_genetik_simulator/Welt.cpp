#include "Welt.h"
#include <iostream>
#include <random>
#include <algorith>
#include <fstream>

Welt::Welt(int weltGroesse) : groesse(weltGroesse) {}

void Welt::organismusHinzufuegen(const Organismus& org) {
    organismen.push_back(org);
}

void Welt::raeuberHinzufuegen(const Raeuber& r) {
    raeuberListe.push_back(r);
}

void Welt::nahrungSpawnen(int anzahl) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, groesse);

    for (int i = 0; i < anzahl; ++i) {
        int zufallX = dis(gen);
        int zufallY = dis(gen);
        nahrungen.push_back(Nahrung(zufallX, zufallY, 25));
    }
}

void Welt::visualisieren() const {
    std::cout << "\n--- WELTKARTE (MAPA ŚWIATA) ---" << std::endl;

    for (int y = 0; y <= groesse; ++y) {
        for (int x = 0; x <= groesse; ++x) {
            char symbol = '.';

            for (const auto& n : nahrungen) {
                if (n.xPosition == x && n.yPosition == y) {
                    symbol = 'N';
                    break;
                }
            }
            
            for (const auto& o : organismen) {
                if (o.getX() == x && o.getY() == y) {
                    symbol = 'O';
                    break;
                }
            }

            for (const auto& r : raeuberListe) {
                if (r.getX() == x && r.getY() == y) {
                    symbol = 'R';
                    break;
                }
            }
        }
    }
}