#ifndef OBSERVER_H
#define OBSERVER_H

/*
 * ============================================================
 *  Design Pattern: OBSERVER
 * ============================================================
 *  Problema rezolvata:
 *    Cand o proiectie isi modifica pretul sau se ocupa ultimul
 *    loc, mai multe componente trebuie notificate automat:
 *    - ecranul principal (afisaj)
 *    - sistemul de log
 *    - casa de tickete
 *    In loc sa apelam manual fiecare componenta la fiecare
 *    modificare, folosim Observer: proiectia (Subject) tine
 *    o lista de observatori si ii notifica automat.
 *
 *  Ierarhie:
 *    Observer (interfata abstracta)
 *      |-- ObservatorAfisaj   (afiseaza pe ecran)
 *      |-- ObservatorLog      (scrie in fisier)
 *
 *  Subject = orice clasa care mosteneste SubiectObservabil
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

// Evenimentele posibile
enum class EventCinema {
    LOC_OCUPAT,
    SALA_PLINA,
    PRET_MODIFICAT,
    BILET_ANULAT
};

static std::string eventToString(EventCinema e) {
    switch(e) {
        case EventCinema::LOC_OCUPAT:      return "LOC_OCUPAT";
        case EventCinema::SALA_PLINA:      return "SALA_PLINA";
        case EventCinema::PRET_MODIFICAT:  return "PRET_MODIFICAT";
        case EventCinema::BILET_ANULAT:    return "BILET_ANULAT";
        default:                           return "EVENIMENT";
    }
}

// ── Interfata Observer ────────────────────────────────────────────────────────

class Observer {
public:
    virtual ~Observer() = default;
    // Apelat de Subject cand se intampla ceva
    virtual void notifica(EventCinema ev,
                          const std::string& titluFilm,
                          const std::string& detalii) = 0;
};

// ── Implementari concrete Observer ───────────────────────────────────────────

// Afiseaza notificarea pe ecran
class ObservatorAfisaj : public Observer {
public:
    void notifica(EventCinema ev,
                  const std::string& titluFilm,
                  const std::string& detalii) override {
        std::cout << "\033[33m  [NOTIFICARE] " << eventToString(ev)
                  << " | " << titluFilm
                  << " | " << detalii << "\033[0m\n";
    }
};

// Scrie notificarea in fisier log
class ObservatorLog : public Observer {
public:
    explicit ObservatorLog(const std::string& caleFisier = "cinema.log")
        : caleFisier_(caleFisier) {}

    void notifica(EventCinema ev,
                  const std::string& titluFilm,
                  const std::string& detalii) override {
        std::ofstream fout(caleFisier_, std::ios::app);
        if (fout.is_open())
            fout << "[" << eventToString(ev) << "] "
                 << titluFilm << " | " << detalii << "\n";
    }

private:
    std::string caleFisier_;
};

// ── Clasa de baza Subject ─────────────────────────────────────────────────────

class SubiectObservabil {
public:
    virtual ~SubiectObservabil() = default;

    void adaugaObserver(Observer* obs) {
        observeri_.push_back(obs);
    }
    void stergeObserver(Observer* obs) {
        for (int i = 0; i < (int)observeri_.size(); ++i) {
            if (observeri_[i] == obs) {
                observeri_.erase(observeri_.begin() + i);
                return;
            }
        }
    }

protected:
    // Apeleaza notifica() pe toti observerii inregistrati
    void notificaToti(EventCinema ev,
                      const std::string& titlu,
                      const std::string& detalii) const {
        for (int i = 0; i < (int)observeri_.size(); ++i)
            observeri_[i]->notifica(ev, titlu, detalii);
    }

private:
    std::vector<Observer*> observeri_;
};

#endif // OBSERVER_H
