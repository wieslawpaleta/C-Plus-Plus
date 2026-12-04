#include "DNA.h" 
#include <random>

DNA::DNA(size_t laenge) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 3);

    for (size_t i = 0; i < laenge; ++i) {
        genSequenz += basen[dis(gen)];
    }
}

DNA::DNA(const DNA& elternDna, double mutationsRate) {
    genSequenz = elternDna.genSequenz;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> wahrscheinlichkeit(0.0, 1.0);
    std::uniform_int_distribution<> basenAuswahl(0, 3);

    for (size_t i = 0; i < genSequenz.length(); ++i) {
        if (wahrscheinlichkeit(gen) < mutationsRate) {
            genSequenz[i] = basen[basenAuswahl(gen)];
        }
    }
}