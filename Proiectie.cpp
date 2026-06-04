#include "Proiectie.h"

int Proiectie::contor_      = 0;
int Proiectie::urmatorulId_ = 1;

Proiectie::Proiectie(const std::string& titlu, const Sala& sala,
                     const std::string& dataOra)
    : id_(urmatorulId_++), titlu_(titlu), sala_(sala), dataOra_(dataOra)
{
    if (titlu.empty())  throw EroareProiectie("titlul nu poate fi gol");
    if (dataOra.empty())throw EroareProiectie("data/ora nu poate fi goala");
    ++contor_;
}

Proiectie::Proiectie(const Proiectie& other)
    : SubiectObservabil(), // observerii NU se copiaza — fiecare obiect are ai sai
      id_(urmatorulId_++), titlu_(other.titlu_), sala_(other.sala_),
      dataOra_(other.dataOra_), bilete_(other.bilete_)
{ ++contor_; }

Proiectie& Proiectie::operator=(const Proiectie& other) {
    if (this != &other) {
        titlu_   = other.titlu_;
        sala_    = other.sala_;
        dataOra_ = other.dataOra_;
        bilete_  = other.bilete_;
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Proiectie& p) {
    os << "[#" << p.id_ << "] \"" << p.titlu_ << "\""
       << " | " << p.dataOra_
       << " | Sala:" << p.sala_.getId()
       << " | Bilete:" << p.getNrBilete()
       << " | " << p.incasareReala() << " RON"
       << " | " << p.descriere();
    p.afisare_(os);
    return os;
}

double Proiectie::eficientaFinanciara() const {
    double est = incasareEstimata();
    if (est <= 0.0) return 0.0;
    return incasareReala() / est * 100.0;
}

double Proiectie::incasareReala() const {
    double total = 0.0;
    for (int i = 0; i < (int)bilete_.size(); ++i)
        total += bilete_[i].pretFinal();
    return total;
}

void Proiectie::adaugaBilet(int nrLoc, const StrategieReducere& strat) {
    // ocupaLoc arunca EroareSala daca invalid/ocupat
    sala_.ocupaLoc(nrLoc);

    Bilet b(nrLoc, pretBilet_(), strat);
    bilete_.push_back(b);

    // Observer: notifica ca s-a ocupat un loc
    notificaToti(EventCinema::LOC_OCUPAT, titlu_,
                 "Loc " + std::to_string(nrLoc+1) + " | " + strat.nume()
                 + " | " + std::to_string(bilete_.back().pretFinal()) + " RON");

    // Observer: notifica daca sala s-a umplut complet
    if (sala_.locuriDisponibile() == 0)
        notificaToti(EventCinema::SALA_PLINA, titlu_, "Toate locurile sunt ocupate!");

    std::cout << "  [OK] Loc " << nrLoc+1
              << " | " << strat.nume()
              << " | " << bilete_.back().pretFinal() << " RON\n";
}

bool Proiectie::anuleazaBilet(int idBilet) {
    for (int i = 0; i < (int)bilete_.size(); ++i) {
        if (bilete_[i].getId() == idBilet) {
            sala_.elibereazaLoc(bilete_[i].getNrLoc());
            bilete_[i] = bilete_.back();
            bilete_.pop_back();
            notificaToti(EventCinema::BILET_ANULAT, titlu_,
                         "Bilet #" + std::to_string(idBilet) + " anulat");
            std::cout << "  [OK] Bilet #" << idBilet << " anulat.\n";
            return true;
        }
    }
    std::cout << "  [ERR] Bilet #" << idBilet << " negasit.\n";
    return false;
}

void Proiectie::afisareChitanta(int idBilet) const {
    for (int i = 0; i < (int)bilete_.size(); ++i) {
        if (bilete_[i].getId() == idBilet) {
            bilete_[i].afisareChitanta(titlu_, sala_.getId(), dataOra_);
            return;
        }
    }
    std::cout << "  [ERR] Bilet #" << idBilet << " negasit.\n";
}

void Proiectie::afisareRaport() const {
    std::cout << "\n============================================\n";
    std::cout << "  RAPORT PROIECTIE #" << id_ << "\n";
    std::cout << "============================================\n";
    std::cout << "  Film      : " << titlu_ << "\n";
    std::cout << "  Tip       : " << descriere() << "\n";
    std::cout << "  Data      : " << dataOra_ << "\n";
    std::cout << "  " << sala_ << "\n";
    std::cout << "  Pret/loc  : " << pretBilet() << " RON\n";
    std::cout << "  Estimat   : " << incasareEstimata() << " RON\n";
    std::cout << "  Eficienta : " << eficientaFinanciara() << "%\n";
    std::cout << "--------------------------------------------\n";
    std::cout << "  Bilete (" << bilete_.size() << "):\n";
    for (int i = 0; i < (int)bilete_.size(); ++i)
        std::cout << "    " << bilete_[i] << "\n";
    std::cout << "--------------------------------------------\n";
    std::cout << "  INCASARE: " << incasareReala() << " RON\n";
    std::cout << "============================================\n";
}

// ── ProiectieStandard ─────────────────────────────────────────────────────────

ProiectieStandard::ProiectieStandard(const std::string& t, const Sala& s,
                                     const std::string& d, double pret)
    : Proiectie(t, s, d), pretBaza_(pret)
{
    if (pret <= 0) throw EroareBilet("pret baza invalid");
}
ProiectieStandard::ProiectieStandard(const ProiectieStandard& o)
    : Proiectie(o), pretBaza_(o.pretBaza_) {}
ProiectieStandard& ProiectieStandard::operator=(ProiectieStandard o) {
    static_cast<Proiectie&>(*this) = o;
    std::swap(pretBaza_, o.pretBaza_);
    return *this;
}
Proiectie* ProiectieStandard::clone() const { return new ProiectieStandard(*this); }
std::string ProiectieStandard::descriere_() const {
    return "Standard (" + Sala::tipToString(getSala().getTip()) + ")";
}
void ProiectieStandard::afisare_(std::ostream& os) const {
    os << " Pret:" << pretBaza_ << " RON";
}

// ── ProiectieIMAX ─────────────────────────────────────────────────────────────

ProiectieIMAX::ProiectieIMAX(const std::string& t, const Sala& s,
                              const std::string& d, double pb, double mult)
    : Proiectie(t, s, d), pretBaza_(pb), multiplicator_(mult)
{
    if (pb <= 0 || mult <= 0) throw EroareBilet("parametri invalizi IMAX");
}
ProiectieIMAX::ProiectieIMAX(const ProiectieIMAX& o)
    : Proiectie(o), pretBaza_(o.pretBaza_), multiplicator_(o.multiplicator_) {}
ProiectieIMAX& ProiectieIMAX::operator=(ProiectieIMAX o) {
    static_cast<Proiectie&>(*this) = o;
    std::swap(pretBaza_, o.pretBaza_);
    std::swap(multiplicator_, o.multiplicator_);
    return *this;
}
Proiectie* ProiectieIMAX::clone() const { return new ProiectieIMAX(*this); }
std::string ProiectieIMAX::descriere_() const {
    return "IMAX (x" + std::to_string(multiplicator_) + ")";
}
void ProiectieIMAX::afisare_(std::ostream& os) const {
    os << " Pret:" << pretBaza_ << "*" << multiplicator_
       << "=" << pretBilet_() << " RON";
}

// ── ProiectieSpeciala ─────────────────────────────────────────────────────────

ProiectieSpeciala::ProiectieSpeciala(const std::string& t, const Sala& s,
                                     const std::string& d, double pp,
                                     TipEveniment ev)
    : Proiectie(t, s, d), pretPremium_(pp), eveniment_(ev)
{
    if (pp <= 0) throw EroareBilet("pret premium invalid");
}
ProiectieSpeciala::ProiectieSpeciala(const ProiectieSpeciala& o)
    : Proiectie(o), pretPremium_(o.pretPremium_), eveniment_(o.eveniment_) {}
ProiectieSpeciala& ProiectieSpeciala::operator=(ProiectieSpeciala o) {
    static_cast<Proiectie&>(*this) = o;
    std::swap(pretPremium_, o.pretPremium_);
    std::swap(eveniment_, o.eveniment_);
    return *this;
}
Proiectie* ProiectieSpeciala::clone() const { return new ProiectieSpeciala(*this); }
std::string ProiectieSpeciala::evToString(TipEveniment e) {
    if (e == TipEveniment::Festival)      return "Festival";
    if (e == TipEveniment::Retrospectiva) return "Retrospectiva";
    return "Premiera";
}
std::string ProiectieSpeciala::descriere_() const {
    return evToString(eveniment_) + " (premium)";
}
void ProiectieSpeciala::afisare_(std::ostream& os) const {
    os << " " << evToString(eveniment_) << " Pret:" << pretPremium_ << " RON";
}
