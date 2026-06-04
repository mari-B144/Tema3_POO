#ifndef CASADETICKET_H
#define CASADETICKET_H

/*
 * ============================================================
 *  Design Pattern: SINGLETON
 * ============================================================
 *  Problema rezolvata:
 *    Intr-un cinematograf exista un singur punct central de
 *    vanzare bilete — Casa de Tickete. Nu are sens sa existe
 *    mai multe instante. Singleton garanteaza ca exista exact
 *    o singura instanta accesibila global.
 *
 *  Retine statistici globale: total bilete vandute, total
 *  incasat din toate sesiunile, ultima vanzare.
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <string>
#include "StrategieReducere.h"
#include "Exceptii.h"

class CasaDeTickete {
public:
    // Acces la singura instanta
    static CasaDeTickete& getInstance() {
        static CasaDeTickete instanta;
        return instanta;
    }

    // Sterge posibilitatea de copiere — Singleton nu se copiaza
    CasaDeTickete(const CasaDeTickete&)            = delete;
    CasaDeTickete& operator=(const CasaDeTickete&) = delete;

    // Inregistreaza o vanzare si o salveaza persistent
    void inregistreazaVanzare(const std::string& titluFilm,
                              double pretFinal,
                              const std::string& strategie) {
        ++totalBileteVandute_;
        totalIncasat_ += pretFinal;

        // Salvare in fisier persistent
        std::ofstream fout(FISIER_INCASARI_, std::ios::app);
        if (fout.is_open())
            fout << titluFilm << "|" << pretFinal
                 << "|" << strategie << "\n";
    }

    // Citeste incasarile din sesiunile anterioare
    double incasariPersistente() const {
        std::ifstream fin(FISIER_INCASARI_);
        if (!fin.is_open()) return 0.0;
        double total = 0.0;
        std::string linie;
        while (std::getline(fin, linie)) {
            size_t p1 = linie.find('|');
            size_t p2 = linie.find('|', p1 + 1);
            if (p1 != std::string::npos && p2 != std::string::npos) {
                try { total += std::stod(linie.substr(p1+1, p2-p1-1)); }
                catch (...) {}
            }
        }
        return total;
    }

    void resetIncasari() {
        std::ofstream fout(FISIER_INCASARI_, std::ios::trunc);
        totalBileteVandute_ = 0;
        totalIncasat_       = 0.0;
    }

    int    getTotalBilete()  const { return totalBileteVandute_; }
    double getTotalIncasat() const { return totalIncasat_; }

    void afiseazaSumar() const {
        std::cout << "\n  [Casa de Tickete]\n";
        std::cout << "  Bilete vandute (sesiunea curenta): "
                  << totalBileteVandute_ << "\n";
        std::cout << "  Incasat (sesiunea curenta):        "
                  << totalIncasat_ << " RON\n";
        std::cout << "  Incasat (sesiuni anterioare):      "
                  << incasariPersistente() << " RON\n";
        std::cout << "  TOTAL CUMULAT:                     "
                  << totalIncasat_ + incasariPersistente() << " RON\n";
    }

private:
    CasaDeTickete() : totalBileteVandute_(0), totalIncasat_(0.0) {}

    int    totalBileteVandute_;
    double totalIncasat_;

    static const std::string FISIER_INCASARI_;
};

// Definitie variabila statica (in .h pt simplitate, un singur translation unit o include)
inline const std::string CasaDeTickete::FISIER_INCASARI_ = "incasari.txt";

#endif // CASADETICKET_H
