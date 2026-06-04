#ifndef CINEMATOGRAF_H
#define CINEMATOGRAF_H

#include <iostream>
#include <string>
#include <vector>
#include "Proiectie.h"
#include "ProiectieVIP.h"
#include "CasaDeTickete.h"
#include "Observer.h"
#include "Exceptii.h"

class Cinematograf {
public:
    explicit Cinematograf(const std::string& nume,
                          const std::string& adresa = "");
    Cinematograf(const Cinematograf& other);
    Cinematograf& operator=(Cinematograf other);
    ~Cinematograf();

    friend void swap(Cinematograf& a, Cinematograf& b) noexcept;
    friend std::ostream& operator<<(std::ostream& os, const Cinematograf& c);

    // Adaugare — preia ownership pointerului
    void adaugaProiectie(Proiectie* p);
    void adaugaSala(const Sala& s);

    // Inregistreaza un observer la toate proiectiile existente si viitoare
    void adaugaObserverGlobal(Observer* obs);

    // Acces
    Proiectie&       getProiectie(int index);
    const Proiectie& getProiectie(int index) const;
    int              nrProiectii() const { return (int)proiectii_.size(); }

    void afiseazaToate()       const;
    void afiseazaDisponibile() const;

    // Functii nivel inalt prin pointer de baza
    double incasareTotala()                    const;
    void   topProiectii(int n)                 const;
    void   cautaDupaTitlu(const std::string& c)const;

    void incarcaDinFisier(const std::string& cale);

    static int totalCinematografe() { return contor_; }

private:
    std::string            nume_;
    std::string            adresa_;
    std::vector<Proiectie*>proiectii_;
    std::vector<Sala>      sali_;
    std::vector<Observer*> observeriGlobali_;  // tinuti pentru a fi adaugati la proiectii noi

    static int contor_;

    void        elibereazaProiectii();
    const Sala* gasesteaSala(int id) const;

    static std::vector<std::string> split(const std::string& s, char d);
};

#endif // CINEMATOGRAF_H
