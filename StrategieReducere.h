#ifndef STRATEGIEREDUCERE_H
#define STRATEGIEREDUCERE_H

/*
 * ============================================================
 *  Design Pattern: STRATEGY
 * ============================================================
 *  Problema rezolvata:
 *    Un bilet poate fi cumparat de adulti, copii, seniori,
 *    studenti sau clienti cu card de fidelitate. Fiecare are
 *    o reducere diferita. In loc sa avem if/else sau switch
 *    in clasa Bilet, extragem logica de reducere intr-o
 *    ierarhie separata. Bilet primeste o strategie si o aplica.
 *
 *  Avantaj: adaugarea unui nou tip de reducere nu modifica
 *  clasa Bilet — doar se adauga o noua clasa derivata.
 *
 *  Ierarhie:
 *    StrategieReducere (abstracta)
 *      |-- ReducereAdult     (0%)
 *      |-- ReducereCopil     (30%)
 *      |-- ReducereSenior    (20%)
 *      |-- ReducereStudent   (15%)
 *      |-- ReducereFidelitate (configurabila, default 25%)
 * ============================================================
 */

#include <string>
#include <memory>

// Clasa abstracta Strategy
class StrategieReducere {
public:
    virtual ~StrategieReducere() = default;

    // Returneaza procentul de reducere (0.0 - 1.0)
    virtual double getReducere() const = 0;

    // Numele strategiei pentru afisare
    virtual std::string nume() const = 0;

    // Constructor virtual (clone)
    virtual StrategieReducere* clone() const = 0;
};

// ── Implementari concrete ─────────────────────────────────────────────────────

class ReducereAdult : public StrategieReducere {
public:
    double      getReducere() const override { return 0.0; }
    std::string nume()        const override { return "Adult (0%)"; }
    StrategieReducere* clone() const override { return new ReducereAdult(*this); }
};

class ReducereCopil : public StrategieReducere {
public:
    double      getReducere() const override { return 0.30; }
    std::string nume()        const override { return "Copil (-30%)"; }
    StrategieReducere* clone() const override { return new ReducereCopil(*this); }
};

class ReducereSenior : public StrategieReducere {
public:
    double      getReducere() const override { return 0.20; }
    std::string nume()        const override { return "Senior (-20%)"; }
    StrategieReducere* clone() const override { return new ReducereSenior(*this); }
};

class ReducereStudent : public StrategieReducere {
public:
    double      getReducere() const override { return 0.15; }
    std::string nume()        const override { return "Student (-15%)"; }
    StrategieReducere* clone() const override { return new ReducereStudent(*this); }
};

// Reducere configurabila — pentru clienti cu card de fidelitate
class ReducereFidelitate : public StrategieReducere {
public:
    explicit ReducereFidelitate(double procent = 0.25)
        : procent_(procent) {}

    double      getReducere() const override { return procent_; }
    std::string nume()        const override {
        return "Fidelitate (-" + std::to_string((int)(procent_*100)) + "%)";
    }
    StrategieReducere* clone() const override {
        return new ReducereFidelitate(*this);
    }

private:
    double procent_;
};

#endif // STRATEGIEREDUCERE_H
