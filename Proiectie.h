#ifndef PROIECTIE_H
#define PROIECTIE_H

/*
 * Proiectie mosteneste SubiectObservabil (Observer pattern).
 * Cand se vinde un bilet, se ocupa ultimul loc sau se modifica
 * pretul, notifica automat toti observerii inregistrati.
 *
 * Ierarhie:
 *   Proiectie (abstracta, NVI, SubiectObservabil)
 *     |-- ProiectieStandard
 *     |-- ProiectieIMAX
 *     |-- ProiectieSpeciala
 *     |-- ProiectieVIP  (adaugata separat)
 */

#include <iostream>
#include <string>
#include <vector>
#include "Bilet.h"
#include "Sala.h"
#include "Observer.h"
#include "Exceptii.h"

class Proiectie : public SubiectObservabil {
public:
    virtual ~Proiectie() = default;

    // Constructor virtual clone
    virtual Proiectie* clone() const = 0;

    // ── NVI ──────────────────────────────────────────────────
    double      pretBilet()  const { return pretBilet_(); }
    std::string descriere()  const { return descriere_(); }

    // Functie specifica temei: eficienta financiara
    double eficientaFinanciara() const;

    friend std::ostream& operator<<(std::ostream& os, const Proiectie& p);

    // ── Operatii bilete ───────────────────────────────────────
    // Vinde un bilet cu strategia de reducere data
    void adaugaBilet(int nrLoc, const StrategieReducere& strategie);
    bool anuleazaBilet(int idBilet);
    void afisareChitanta(int idBilet) const;

    // ── Getteri ───────────────────────────────────────────────
    const std::string& getTitlu()    const { return titlu_; }
    const std::string& getDataOra()  const { return dataOra_; }
    const Sala&        getSala()     const { return sala_; }
    int                getId()       const { return id_; }
    int                getNrBilete() const { return (int)bilete_.size(); }
    bool               areLucuriDisponibile() const {
        return sala_.locuriDisponibile() > 0;
    }

    double incasareReala()    const;
    double incasareEstimata() const { return sala_.getCapacitate() * pretBilet_(); }

    void afisareRaport() const;
    void afisareHarta()  const { sala_.afiseazaHarta(); }

    static int totalProiectii() { return contor_; }

public:
    Proiectie& operator=(const Proiectie& other);
protected:
    Proiectie(const std::string& titlu,
              const Sala& sala,
              const std::string& dataOra);
    Proiectie(const Proiectie& other);

private:
    virtual double      pretBilet_()                     const = 0;
    virtual std::string descriere_()                     const = 0;
    virtual void        afisare_(std::ostream& /*os*/)   const {}

    int                id_;
    std::string        titlu_;
    Sala               sala_;
    std::string        dataOra_;
    std::vector<Bilet> bilete_;

    static int contor_;
    static int urmatorulId_;
};

// ── Derivate ──────────────────────────────────────────────────────────────────

class ProiectieStandard : public Proiectie {
public:
    ProiectieStandard(const std::string& titlu, const Sala& sala,
                      const std::string& dataOra, double pretBaza);
    ProiectieStandard(const ProiectieStandard&);
    ProiectieStandard& operator=(ProiectieStandard other);
    Proiectie* clone() const override;
private:
    double pretBaza_;
    double pretBilet_()  const override { return pretBaza_; }
    std::string descriere_()  const override;
    void afisare_(std::ostream& os) const override;
};

class ProiectieIMAX : public Proiectie {
public:
    ProiectieIMAX(const std::string& titlu, const Sala& sala,
                  const std::string& dataOra, double pretBaza,
                  double multiplicator = 1.5);
    ProiectieIMAX(const ProiectieIMAX&);
    ProiectieIMAX& operator=(ProiectieIMAX other);
    Proiectie* clone() const override;
private:
    double pretBaza_;
    double multiplicator_;
    double pretBilet_()  const override { return pretBaza_ * multiplicator_; }
    std::string descriere_()  const override;
    void afisare_(std::ostream& os) const override;
};

class ProiectieSpeciala : public Proiectie {
public:
    enum class TipEveniment { Premiera, Festival, Retrospectiva };
    ProiectieSpeciala(const std::string& titlu, const Sala& sala,
                      const std::string& dataOra, double pretPremium,
                      TipEveniment ev);
    ProiectieSpeciala(const ProiectieSpeciala&);
    ProiectieSpeciala& operator=(ProiectieSpeciala other);
    Proiectie* clone() const override;
    static std::string evToString(TipEveniment e);
private:
    double       pretPremium_;
    TipEveniment eveniment_;
    double pretBilet_()  const override { return pretPremium_; }
    std::string descriere_()  const override;
    void afisare_(std::ostream& os) const override;
};

#endif // PROIECTIE_H
