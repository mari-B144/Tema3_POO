#ifndef BILET_H
#define BILET_H

/*
 * Bilet foloseste Strategy pattern pentru reduceri.
 * In loc de enum Tip cu if/else, primeste un pointer
 * la StrategieReducere si aplica reducerea prin el.
 *
 * Foloseste Pret<double> pentru pretul final.
 */

#include <iostream>
#include <string>
#include <vector>
#include "Pret.h"
#include "StrategieReducere.h"
#include "Exceptii.h"

class Bilet {
public:
    Bilet();
    // strategie este clonat intern — Bilet detine propria copie
    Bilet(int nrLoc, double pretBaza, const StrategieReducere& strategie);
    Bilet(const Bilet& other);
    Bilet& operator=(Bilet other);
    ~Bilet();

    friend void swap(Bilet& a, Bilet& b) noexcept;
    friend std::ostream& operator<<(std::ostream& os, const Bilet& b);

    int    getId()     const { return id_; }
    int    getNrLoc()  const { return nrLoc_; }
    double pretFinal() const;
    double pretBaza()  const { return pretBaza_; }
    const  StrategieReducere& getStrategie() const { return *strategie_; }

    void afisareChitanta(const std::string& titluFilm,
                         int idSala,
                         const std::string& dataOra) const;

    static int totalBilete() { return contor_; }

private:
    int                 id_;
    int                 nrLoc_;
    double              pretBaza_;
    StrategieReducere*  strategie_;   // pointer la strategia de reducere

    static int contor_;
    static int urmatorulId_;
};

#endif // BILET_H
