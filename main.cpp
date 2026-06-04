/*
 * ============================================================
 * PROIECT POO  -  Sistem Management Cinematograf (Tema 3)
 * ============================================================
 *
 * NOU fata de Tema 2:
 *   - Clasa template Pret<T>        (Pret.h)
 *   - Functie libera template       (afiseazaRaport in Pret.h)
 *   - Design Pattern Strategy       (StrategieReducere.h)
 *   - Design Pattern Observer       (Observer.h)
 *   - Design Pattern Singleton      (CasaDeTickete.h)
 *
 * LIBRARII:
 *   <iostream>   - afisare/citire
 *   <string>     - text
 *   <vector>     - liste dinamice
 *   <fstream>    - fisiere
 *   <stdexcept>  - baza exceptii
 * ============================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include "Cinematograf.h"
#include "CasaDeTickete.h"
#include "Observer.h"
#include "StrategieReducere.h"
#include "Pret.h"
#include "Exceptii.h"

// ── Culori ANSI ───────────────────────────────────────────────────────────────
#define RESET    "\033[0m"
#define BOLD     "\033[1m"
#define DIM      "\033[2m"
#define ROSU     "\033[31m"
#define VERDE    "\033[32m"
#define GALBEN   "\033[33m"
#define ALBASTRU "\033[34m"
#define MAGENTA  "\033[35m"
#define CYAN     "\033[36m"

// ── Utilitare I/O ─────────────────────────────────────────────────────────────

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(1000, '\n');
}

static void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void linie(char c='-', int n=54, const char* col=DIM) {
    std::cout << col;
    for (int i=0; i<n; ++i) std::cout << c;
    std::cout << RESET << "\n";
}

static void header(const std::string& t, const char* col=CYAN) {
    std::cout << col << BOLD;
    int pad = (54 - (int)t.size()) / 2;
    for (int i=0; i<pad; ++i) std::cout << ' ';
    std::cout << t;
    for (int i=0; i<54-pad-(int)t.size(); ++i) std::cout << ' ';
    std::cout << RESET << "\n";
}

static void ok(const std::string& m)  { std::cout << VERDE  << BOLD << "  [OK] " << RESET << VERDE  << m << RESET << "\n"; }
static void err(const std::string& m) { std::cout << ROSU   << BOLD << "  [!]  " << RESET << ROSU   << m << RESET << "\n"; }
static void info(const std::string& m){ std::cout << CYAN   << "  >>   " << RESET << m << "\n"; }

static int citesteInt(const std::string& p) {
    int v; std::cout << GALBEN << p << RESET;
    while (!(std::cin >> v)) { clearInput(); std::cout << "  Nr: "; }
    clearInput(); return v;
}

static std::string citesteStr(const std::string& p) {
    std::string s; std::cout << GALBEN << p << RESET;
    std::getline(std::cin, s); return s;
}

static int citesteIndexProiectie(const Cinematograf& c) {
    int nr = c.nrProiectii();
    if (nr==0) { err("Nu exista proiectii."); return -1; }
    linie('-',54,ALBASTRU);
    c.afiseazaToate();
    linie('-',54,ALBASTRU);
    int idx = citesteInt("  Selectati indexul: ");
    if (idx<0 || idx>=nr) { err("Index invalid (0-"+std::to_string(nr-1)+")"); return -1; }
    return idx;
}

// Selecteaza o strategie de reducere interactiv
static StrategieReducere* selecteazaStrategie() {
    std::cout << CYAN << "  Tip bilet:\n" << RESET;
    std::cout << VERDE   << "    1" << RESET << " Adult\n";
    std::cout << GALBEN  << "    2" << RESET << " Copil     (-30%)\n";
    std::cout << ALBASTRU<< "    3" << RESET << " Senior    (-20%)\n";
    std::cout << MAGENTA << "    4" << RESET << " Student   (-15%)\n";
    std::cout << CYAN    << "    5" << RESET << " Fidelitate(-25%)\n";
    int t = citesteInt("  Alegeti tipul: ");
    switch(t) {
        case 2: return new ReducereCopil();
        case 3: return new ReducereSenior();
        case 4: return new ReducereStudent();
        case 5: return new ReducereFidelitate();
        default:return new ReducereAdult();
    }
}

static void afiseazaMeniu(double totalCumulat) {
    clearScreen();
    std::cout << "\n";
    linie('=',54,CYAN);
    header("C I N E M A X  B U C U R E S T I", CYAN);
    linie('=',54,CYAN);
    std::cout << ALBASTRU << "  Total cumulat: "
              << BOLD << GALBEN << totalCumulat << " RON" << RESET << "\n";
    linie('-',54,DIM);
    std::cout << BOLD<<CYAN    <<"  [1]"<<RESET<<"  Afisare toate proiectiile\n";
    std::cout << BOLD<<CYAN    <<"  [2]"<<RESET<<"  Raport detaliat proiectie\n";
    std::cout << BOLD<<CYAN    <<"  [3]"<<RESET<<"  Harta locuri sala\n";
    std::cout << BOLD<<VERDE   <<"  [4]"<<RESET<<"  Vanzare bilet\n";
    std::cout << BOLD<<ROSU    <<"  [5]"<<RESET<<"  Anulare bilet\n";
    std::cout << BOLD<<GALBEN  <<"  [6]"<<RESET<<"  Chitanta bilet\n";
    std::cout << BOLD<<CYAN    <<"  [7]"<<RESET<<"  Cautare dupa titlu\n";
    std::cout << BOLD<<MAGENTA <<"  [8]"<<RESET<<"  Top proiectii\n";
    std::cout << BOLD<<MAGENTA <<"  [9]"<<RESET<<"  Sumar Casa de Tickete\n";
    std::cout << BOLD<<ROSU    <<"  [0]"<<RESET<<"  Iesire\n";
    linie('=',54,CYAN);
    std::cout << GALBEN<<BOLD<<"  Alegeti optiunea: "<<RESET;
}

// ── main ──────────────────────────────────────────────────────────────────────

int main() {
    clearScreen();
    linie('*',54,CYAN);
    header("SISTEM MANAGEMENT CINEMATOGRAF", CYAN);
    header("Tema 3  -  Template + Strategy + Observer + Singleton", DIM);
    linie('*',54,CYAN);
    std::cout << "\n";

    // ── Observatori globali ───────────────────────────────────────────────────
    ObservatorAfisaj obsAfisaj;
    ObservatorLog    obsLog("cinema.log");

    // ── Cinematograf ──────────────────────────────────────────────────────────
    Cinematograf cinema("CineMax Bucuresti", "Bd. Unirii nr. 10");
    cinema.adaugaObserverGlobal(&obsAfisaj);
    cinema.adaugaObserverGlobal(&obsLog);

    try {
        cinema.incarcaDinFisier("date.txt");
        ok("Date incarcate din date.txt");
    } catch (const EroareProiectie& e) {
        err(e.what()); return 1;
    }

    // ── Demonstrare clasa template Pret<T> ────────────────────────────────────
    std::cout << "\n>>> Demonstrare Pret<T>:\n";
    {
        Pret<double> p1(55.0);
        Pret<int>    p2(100);   // puncte fidelitate
        Pret<float>  p3(35.5f);

        info("Pret<double>: " + std::to_string(p1.getValoare()) + " RON");
        info("Pret<int>   : " + std::to_string(p2.getValoare()) + " puncte");
        info("Pret<float> : " + std::to_string(p3.getValoare()) + " RON");

        Pret<double> redus = p1.aplicaReducere(0.20);
        info("Dupa reducere 20%: " + std::to_string(redus.getValoare()) + " RON");

        // Functie libera template afiseazaRaport<T>
        std::vector<Pret<double>> preturi = {
            Pret<double>(35.0), Pret<double>(55.0), Pret<double>(80.0)
        };
        afiseazaRaport("Preturi bilete disponibile", preturi);
    }

    // ── Demonstrare Strategy ─────────────────────────────────────────────────
    std::cout << "\n>>> Demonstrare Strategy (reduceri):\n";
    {
        ReducereAdult     ra;
        ReducereCopil     rc;
        ReducereSenior    rs;
        ReducereStudent   rst;
        ReducereFidelitate rf(0.35);

        double pretBaza = 55.0;
        // Array de pointeri la baza — polimorfism Strategy
        StrategieReducere* strategii[] = { &ra, &rc, &rs, &rst, &rf };
        for (int i = 0; i < 5; ++i) {
            Pret<double> p(pretBaza);
            Pret<double> final = p.aplicaReducere(strategii[i]->getReducere());
            info(strategii[i]->nume() + " -> " +
                 std::to_string(final.getValoare()) + " RON");
        }
    }

    // ── Demonstrare Observer ─────────────────────────────────────────────────
    std::cout << "\n>>> Demonstrare Observer (vanzare bilet cu notificare):\n";
    {
        // Vanzare directa pe proiectia 0 — triggereaza notificarile
        ReducereStudent strat;
        try {
            cinema.getProiectie(0).adaugaBilet(10, strat);
        } catch (const EroareCinematograf& e) {
            err(e.what());
        }
    }

    // ── Demonstrare Singleton CasaDeTickete ───────────────────────────────────
    std::cout << "\n>>> Demonstrare Singleton CasaDeTickete:\n";
    {
        CasaDeTickete& casa = CasaDeTickete::getInstance();
        casa.inregistreazaVanzare("Inception", 29.75, "student");
        casa.inregistreazaVanzare("Oppenheimer", 88.0, "adult");
        info("Sesiuni anterioare: " +
             std::to_string(casa.incasariPersistente()) + " RON");
        // A doua referinta la acelasi obiect — verificam Singleton
        CasaDeTickete& casa2 = CasaDeTickete::getInstance();
        info("Aceeasi instanta: " +
             std::string(&casa == &casa2 ? "DA" : "NU"));
    }

    // ── Demonstrare clone / cc / dynamic_cast ─────────────────────────────────
    std::cout << "\n>>> Demonstrare clone / dynamic_cast:\n";
    {
        Sala s(10, "Sala Test", 10, Sala::Tip::IMAX);
        ProiectieIMAX p1("Dune 2", s, "30/03/2025 21:00", 50.0, 1.7);
        Proiectie* p2 = p1.clone();
        std::cout << "  Original: " << p1 << "\n";
        std::cout << "  Clone   : " << *p2 << "\n";
        if (dynamic_cast<ProiectieIMAX*>(p2))
            info("dynamic_cast la ProiectieIMAX: reusit");
        if (!dynamic_cast<ProiectieStandard*>(p2))
            info("dynamic_cast la ProiectieStandard: nullptr (corect)");
        delete p2;
    }

    // ── Meniu interactiv ──────────────────────────────────────────────────────
    CasaDeTickete& casa = CasaDeTickete::getInstance();
    int optiune = -1;

    while (true) {
        double totalCumulat = casa.getTotalIncasat() +
                              casa.incasariPersistente() +
                              cinema.incasareTotala();
        afiseazaMeniu(totalCumulat);
        std::cin >> optiune;
        clearInput();
        std::cout << "\n";

        try {
            switch (optiune) {

            case 0:
                clearScreen();
                linie('=',54,CYAN);
                header("LA REVEDERE!", CYAN);
                casa.afiseazaSumar();
                linie('=',54,CYAN);
                return 0;

            case 1:
                linie('=',54,CYAN);
                header("TOATE PROIECTIILE ("+std::to_string(cinema.nrProiectii())+")",CYAN);
                linie('=',54,CYAN);
                cinema.afiseazaToate();
                break;

            case 2: {
                header("RAPORT DETALIAT", CYAN);
                int idx = citesteIndexProiectie(cinema);
                if (idx>=0) cinema.getProiectie(idx).afisareRaport();
                break;
            }

            case 3: {
                header("HARTA LOCURI", CYAN);
                int idx = citesteIndexProiectie(cinema);
                if (idx>=0) {
                    info(cinema.getProiectie(idx).getSala().getNume());
                    cinema.getProiectie(idx).afisareHarta();
                }
                break;
            }

            case 4: {
                header("VANZARE BILET", VERDE);
                int idx = citesteIndexProiectie(cinema);
                if (idx<0) break;
                Proiectie& p = cinema.getProiectie(idx);
                if (!p.areLucuriDisponibile()) { err("Sala plina!"); break; }
                p.afisareHarta();
                info("Locuri libere: " +
                     std::to_string(p.getSala().locuriDisponibile()) +
                     "/" + std::to_string(p.getSala().getCapacitate()));
                int loc = citesteInt("  Numarul locului (1-based): ") - 1;
                StrategieReducere* strat = selecteazaStrategie();
                p.adaugaBilet(loc, *strat);
                // Inregistreaza in Singleton
                casa.inregistreazaVanzare(p.getTitlu(),
                    Pret<double>(p.pretBilet()).aplicaReducere(
                        strat->getReducere()).getValoare(),
                    strat->nume());
                delete strat;
                break;
            }

            case 5: {
                header("ANULARE BILET", ROSU);
                int idx = citesteIndexProiectie(cinema);
                if (idx<0) break;
                Proiectie& p = cinema.getProiectie(idx);
                if (p.getNrBilete()==0) { info("Niciun bilet."); break; }
                p.afisareRaport();
                int idB = citesteInt("  ID bilet de anulat: ");
                p.anuleazaBilet(idB);
                break;
            }

            case 6: {
                header("CHITANTA BILET", GALBEN);
                int idx = citesteIndexProiectie(cinema);
                if (idx<0) break;
                Proiectie& p = cinema.getProiectie(idx);
                if (p.getNrBilete()==0) { info("Niciun bilet."); break; }
                p.afisareRaport();
                int idB = citesteInt("  ID bilet: ");
                p.afisareChitanta(idB);
                break;
            }

            case 7: {
                header("CAUTARE DUPA TITLU", CYAN);
                std::string cheie = citesteStr("  Cuvant cheie: ");
                cinema.cautaDupaTitlu(cheie);
                break;
            }

            case 8: {
                header("TOP PROIECTII", MAGENTA);
                int n = citesteInt("  Cate pozitii: ");
                cinema.topProiectii(n);
                break;
            }

            case 9:
                header("SUMAR CASA DE TICKETE", MAGENTA);
                casa.afiseazaSumar();
                break;

            default:
                err("Optiune invalida (0-9)");
            }

        } catch (const EroareSala& e)      { err(std::string("[SALA] ")      + e.what()); }
          catch (const EroareBilet& e)     { err(std::string("[BILET] ")     + e.what()); }
          catch (const EroareProiectie& e) { err(std::string("[PROIECTIE] ") + e.what()); }
          catch (const EroareCinematograf& e){ err(e.what()); }

        std::cout << "\n" << DIM << "  Apasati ENTER..." << RESET;
        std::cin.ignore(1000, '\n');
    }

    return 0;
}
