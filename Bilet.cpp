#include "Bilet.h"

int Bilet::contor_      = 0;
int Bilet::urmatorulId_ = 1;

Bilet::Bilet()
    : id_(urmatorulId_++), nrLoc_(0), pretBaza_(30.0),
      strategie_(new ReducereAdult())
{ ++contor_; }

Bilet::Bilet(int nrLoc, double pretBaza, const StrategieReducere& strat)
    : id_(urmatorulId_++), nrLoc_(nrLoc), pretBaza_(pretBaza),
      strategie_(strat.clone())
{
    if (pretBaza <= 0.0)
        throw EroareBilet("pretul de baza trebuie sa fie pozitiv");
    if (nrLoc < 0)
        throw EroareBilet("numarul locului nu poate fi negativ");
    ++contor_;
}

Bilet::Bilet(const Bilet& other)
    : id_(urmatorulId_++), nrLoc_(other.nrLoc_),
      pretBaza_(other.pretBaza_),
      strategie_(other.strategie_->clone())
{ ++contor_; }

Bilet::~Bilet() { delete strategie_; --contor_; }

Bilet& Bilet::operator=(Bilet other) { swap(*this, other); return *this; }

void swap(Bilet& a, Bilet& b) noexcept {
    std::swap(a.nrLoc_,    b.nrLoc_);
    std::swap(a.pretBaza_, b.pretBaza_);
    std::swap(a.strategie_,b.strategie_);
    // id_ nu se schimba
}

std::ostream& operator<<(std::ostream& os, const Bilet& b) {
    os << "[Bilet #" << b.id_ << "]"
       << " Loc:" << b.nrLoc_ + 1
       << " " << b.strategie_->nume()
       << " Baza:" << b.pretBaza_ << " RON"
       << " Final:" << b.pretFinal() << " RON";
    return os;
}

double Bilet::pretFinal() const {
    // folosim Pret<double> pentru calcul — demonstreaza clasa template
    Pret<double> p(pretBaza_);
    return p.aplicaReducere(strategie_->getReducere()).getValoare();
}

void Bilet::afisareChitanta(const std::string& titlu,
                             int idSala,
                             const std::string& dataOra) const {
    std::cout << "\n  +--------------------------------------+\n";
    std::cout <<   "  |        CINEMATOGRAF  -  BILET        |\n";
    std::cout <<   "  +--------------------------------------+\n";
    std::cout <<   "  | Bilet  #" << id_ << "\n";
    std::cout <<   "  | Film   : " << titlu << "\n";
    std::cout <<   "  | Data   : " << dataOra << "\n";
    std::cout <<   "  | Sala   : " << idSala << "\n";
    std::cout <<   "  | Loc    : " << nrLoc_ + 1 << "\n";
    std::cout <<   "  | Tip    : " << strategie_->nume() << "\n";
    std::cout <<   "  | Baza   : " << pretBaza_ << " RON\n";
    double red = pretBaza_ * strategie_->getReducere();
    if (red > 0.0)
        std::cout << "  | Reduc. : -" << red << " RON\n";
    std::cout <<   "  +--------------------------------------+\n";
    std::cout <<   "  | TOTAL  : " << pretFinal() << " RON\n";
    std::cout <<   "  +--------------------------------------+\n";
}
