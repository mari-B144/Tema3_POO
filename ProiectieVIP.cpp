#include "ProiectieVIP.h"

ProiectieVIP::ProiectieVIP(const std::string& t, const Sala& s,
                           const std::string& d, double pb, double taxa)
    : Proiectie(t, s, d), pretBaza_(pb), taxaServicii_(taxa)
{
    if (pb <= 0 || taxa < 0) throw EroareBilet("parametri invalizi VIP");
}
ProiectieVIP::ProiectieVIP(const ProiectieVIP& o)
    : Proiectie(o), pretBaza_(o.pretBaza_), taxaServicii_(o.taxaServicii_) {}
ProiectieVIP& ProiectieVIP::operator=(ProiectieVIP o) {
    static_cast<Proiectie&>(*this) = o;
    std::swap(pretBaza_,     o.pretBaza_);
    std::swap(taxaServicii_, o.taxaServicii_);
    return *this;
}
Proiectie* ProiectieVIP::clone() const { return new ProiectieVIP(*this); }
std::string ProiectieVIP::descriere_() const {
    return "VIP (open bar + scaune reclinabile)";
}
void ProiectieVIP::afisare_(std::ostream& os) const {
    os << " Pret:" << pretBaza_ << "+" << taxaServicii_
       << "=" << pretBilet_() << " RON";
}
