#include "Cinematograf.h"
#include <fstream>

int Cinematograf::contor_ = 0;

Cinematograf::Cinematograf(const std::string& n, const std::string& a)
    : nume_(n), adresa_(a) { ++contor_; }

Cinematograf::Cinematograf(const Cinematograf& other)
    : nume_(other.nume_), adresa_(other.adresa_), sali_(other.sali_)
{
    for (int i = 0; i < (int)other.proiectii_.size(); ++i)
        proiectii_.push_back(other.proiectii_[i]->clone());
    ++contor_;
}

Cinematograf& Cinematograf::operator=(Cinematograf other) {
    swap(*this, other); return *this;
}

Cinematograf::~Cinematograf() { elibereazaProiectii(); }

void Cinematograf::elibereazaProiectii() {
    for (int i = 0; i < (int)proiectii_.size(); ++i) delete proiectii_[i];
    proiectii_.clear();
}

void swap(Cinematograf& a, Cinematograf& b) noexcept {
    std::swap(a.nume_, b.nume_); std::swap(a.adresa_, b.adresa_);
    std::swap(a.proiectii_, b.proiectii_); std::swap(a.sali_, b.sali_);
}

std::ostream& operator<<(std::ostream& os, const Cinematograf& c) {
    os << "=== " << c.nume_;
    if (!c.adresa_.empty()) os << " | " << c.adresa_;
    os << " | Proiectii:" << c.nrProiectii()
       << " | Incasare:" << c.incasareTotala() << " RON";
    return os;
}

void Cinematograf::adaugaProiectie(Proiectie* p) {
    // Adauga toti observerii globali la proiectia noua
    for (int i = 0; i < (int)observeriGlobali_.size(); ++i)
        p->adaugaObserver(observeriGlobali_[i]);
    proiectii_.push_back(p);
}

void Cinematograf::adaugaSala(const Sala& s) { sali_.push_back(s); }

void Cinematograf::adaugaObserverGlobal(Observer* obs) {
    observeriGlobali_.push_back(obs);
    // Il adaugam si la proiectiile existente
    for (int i = 0; i < (int)proiectii_.size(); ++i)
        proiectii_[i]->adaugaObserver(obs);
}

Proiectie& Cinematograf::getProiectie(int idx) {
    if (idx < 0 || idx >= (int)proiectii_.size())
        throw EroareProiectie("index invalid: " + std::to_string(idx));
    return *proiectii_[idx];
}

const Proiectie& Cinematograf::getProiectie(int idx) const {
    if (idx < 0 || idx >= (int)proiectii_.size())
        throw EroareProiectie("index invalid: " + std::to_string(idx));
    return *proiectii_[idx];
}

void Cinematograf::afiseazaToate() const {
    if (proiectii_.empty()) { std::cout << "  (nicio proiectie)\n"; return; }
    for (int i = 0; i < (int)proiectii_.size(); ++i)
        std::cout << "  [" << i << "] " << *proiectii_[i] << "\n";
}

void Cinematograf::afiseazaDisponibile() const {
    bool gasit = false;
    for (int i = 0; i < (int)proiectii_.size(); ++i) {
        if (proiectii_[i]->areLucuriDisponibile()) {
            std::cout << "  [" << i << "] " << *proiectii_[i] << "\n";
            gasit = true;
        }
    }
    if (!gasit) std::cout << "  (nicio proiectie disponibila)\n";
}

double Cinematograf::incasareTotala() const {
    double total = 0.0;
    for (int i = 0; i < (int)proiectii_.size(); ++i)
        total += proiectii_[i]->incasareReala();
    return total;
}

void Cinematograf::topProiectii(int n) const {
    if (proiectii_.empty()) { std::cout << "  (nicio proiectie)\n"; return; }
    std::vector<Proiectie*> copie(proiectii_);
    for (int i = 0; i < (int)copie.size()-1; ++i)
        for (int j = 0; j < (int)copie.size()-i-1; ++j)
            if (copie[j]->incasareReala() < copie[j+1]->incasareReala())
                std::swap(copie[j], copie[j+1]);
    int afis = (n < (int)copie.size()) ? n : (int)copie.size();
    std::cout << "\n  Top " << afis << " proiectii:\n";
    for (int i = 0; i < afis; ++i)
        std::cout << "  " << (i+1) << ". "
                  << copie[i]->getTitlu()
                  << " | " << copie[i]->descriere()
                  << " | " << copie[i]->incasareReala() << " RON\n";
}

void Cinematograf::cautaDupaTitlu(const std::string& cheie) const {
    std::cout << "  Rezultate \"" << cheie << "\":\n";
    bool gasit = false;
    for (int i = 0; i < (int)proiectii_.size(); ++i) {
        if (proiectii_[i]->getTitlu().find(cheie) != std::string::npos) {
            std::cout << "  [" << i << "] " << *proiectii_[i] << "\n";
            gasit = true;
        }
    }
    if (!gasit) std::cout << "  (niciun rezultat)\n";
}

const Sala* Cinematograf::gasesteaSala(int id) const {
    for (int i = 0; i < (int)sali_.size(); ++i)
        if (sali_[i].getId() == id) return &sali_[i];
    return nullptr;
}

std::vector<std::string> Cinematograf::split(const std::string& linie, char d) {
    std::vector<std::string> rez;
    std::string tok;
    for (int i = 0; i <= (int)linie.size(); ++i) {
        if (i == (int)linie.size() || linie[i] == d) {
            rez.push_back(tok); tok.clear();
        } else tok += linie[i];
    }
    return rez;
}

void Cinematograf::incarcaDinFisier(const std::string& cale) {
    std::ifstream fin(cale);
    if (!fin.is_open())
        throw EroareProiectie("nu pot deschide: " + cale);

    enum class Sec { NIMIC, SALI, PROIECTII, BILETE } sec = Sec::NIMIC;
    std::string linie;
    int nrS=0, nrP=0, nrB=0;

    while (std::getline(fin, linie)) {
        if (!linie.empty() && linie.back()=='\r') linie.pop_back();
        if (linie.empty() || linie[0]=='#') continue;
        if (linie=="[SALI]")      { sec=Sec::SALI;      continue; }
        if (linie=="[PROIECTII]") { sec=Sec::PROIECTII; continue; }
        if (linie=="[BILETE]")    { sec=Sec::BILETE;    continue; }

        auto tok = split(linie, '|');

        if (sec==Sec::SALI && (int)tok.size()>=4) {
            Sala::Tip tip = Sala::Tip::Standard2D;
            if (tok[3]=="3D")   tip = Sala::Tip::Standard3D;
            if (tok[3]=="IMAX") tip = Sala::Tip::IMAX;
            adaugaSala(Sala(std::stoi(tok[0]), tok[1],
                            std::stoi(tok[2]), tip));
            ++nrS;
        }
        else if (sec==Sec::PROIECTII && (int)tok.size()>=5) {
            double pret = std::stod(tok[4]);
            const Sala* s = gasesteaSala(std::stoi(tok[2]));
            if (!s) { std::cout << "  [!] Sala negasita\n"; continue; }
            Proiectie* p = nullptr;
            if      (tok[0]=="standard") p = new ProiectieStandard(tok[1],*s,tok[3],pret);
            else if (tok[0]=="imax") {
                double m = ((int)tok.size()>=6) ? std::stod(tok[5]) : 1.5;
                p = new ProiectieIMAX(tok[1],*s,tok[3],pret,m);
            }
            else if (tok[0]=="speciala") {
                auto ev = ProiectieSpeciala::TipEveniment::Premiera;
                if ((int)tok.size()>=6) {
                    if (tok[5]=="festival")      ev=ProiectieSpeciala::TipEveniment::Festival;
                    if (tok[5]=="retrospectiva") ev=ProiectieSpeciala::TipEveniment::Retrospectiva;
                }
                p = new ProiectieSpeciala(tok[1],*s,tok[3],pret,ev);
            }
            else if (tok[0]=="vip") {
                double taxa = ((int)tok.size()>=6) ? std::stod(tok[5]) : 30.0;
                p = new ProiectieVIP(tok[1],*s,tok[3],pret,taxa);
            }
            if (p) { adaugaProiectie(p); ++nrP; }
        }
        else if (sec==Sec::BILETE && (int)tok.size()>=3) {
            int idx   = std::stoi(tok[0]);
            int nrLoc = std::stoi(tok[1]);
            if (idx<0 || idx>=(int)proiectii_.size()) continue;

            StrategieReducere* strat = new ReducereAdult();
            if      (tok[2]=="copil")   { delete strat; strat = new ReducereCopil(); }
            else if (tok[2]=="senior")  { delete strat; strat = new ReducereSenior(); }
            else if (tok[2]=="student") { delete strat; strat = new ReducereStudent(); }

            try {
                proiectii_[idx]->adaugaBilet(nrLoc, *strat);
                ++nrB;
            } catch (const EroareCinematograf& e) {
                std::cout << "  [!] " << e.what() << "\n";
            }
            delete strat;
        }
    }
    std::cout << "[OK] " << nrS << " sali, "
              << nrP << " proiectii, "
              << nrB << " bilete.\n";
}
