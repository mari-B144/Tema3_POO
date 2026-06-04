#ifndef PRET_H
#define PRET_H

/*
 * ============================================================
 *  Clasa template Pret<T>
 * ============================================================
 *  T poate fi:
 *    double — pret normal in RON
 *    float  — pret compact
 *    int    — puncte de fidelitate
 *
 *  Atribut de tip T: valoare_
 *  Functie membra dependenta de T: aplicaReducere(double procent)
 *  Functie friend template: operator<<
 * ============================================================
 */

#include <iostream>
#include <string>
#include "Exceptii.h"

template <typename T>
class Pret {
public:
    explicit Pret(T valoare, const std::string& moneda = "RON")
        : valoare_(valoare), moneda_(moneda)
    {
        if (valoare < T(0))
            throw EroareBilet("pretul nu poate fi negativ");
    }

    Pret(const Pret<T>& other) = default;
    Pret<T>& operator=(const Pret<T>& other) = default;
    ~Pret() = default;

    // Getteri
    T                  getValoare() const { return valoare_; }
    const std::string& getMoneda()  const { return moneda_; }

    // Functie membra dependenta de T:
    // aplica o reducere procentuala si returneaza un Pret nou
    Pret<T> aplicaReducere(double procent) const {
        if (procent < 0.0 || procent > 1.0)
            throw EroareBilet("procentul de reducere trebuie sa fie intre 0 si 1");
        T nouaValoare = static_cast<T>(valoare_ * (1.0 - procent));
        return Pret<T>(nouaValoare, moneda_);
    }

    // Aduna doua preturi de acelasi tip
    Pret<T> operator+(const Pret<T>& other) const {
        return Pret<T>(valoare_ + other.valoare_, moneda_);
    }

    bool operator<(const Pret<T>& other) const { return valoare_ < other.valoare_; }
    bool operator>(const Pret<T>& other) const { return valoare_ > other.valoare_; }

    // Operator<< friend template
    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const Pret<U>& p);

private:
    T           valoare_;   // atribut de tip T
    std::string moneda_;
};

template <typename U>
std::ostream& operator<<(std::ostream& os, const Pret<U>& p) {
    os << p.valoare_ << " " << p.moneda_;
    return os;
}

// ============================================================
//  Functie libera template (non-member)
//  Afiseaza un raport sumar pentru orice vector de elemente
//  care au operator<< definit.
//  Cerinta: functie normala/libera template
// ============================================================
template <typename T>
void afiseazaRaport(const std::string& titlu,
                    const std::vector<T>& elemente)
{
    std::cout << "\n--- " << titlu << " (" << elemente.size() << " elemente) ---\n";
    for (int i = 0; i < (int)elemente.size(); ++i)
        std::cout << "  [" << i << "] " << elemente[i] << "\n";
}

#endif // PRET_H
