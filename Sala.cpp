#include "Sala.h"

int Sala::contor_ = 0;

Sala::Sala() : id_(0), nume_("Default"), locuri_(50, false), tip_(Tip::Standard2D)
{ ++contor_; }

Sala::Sala(int id, const std::string& n, int cap, Tip tip)
    : id_(id), nume_(n), locuri_(cap, false), tip_(tip)
{
    if (cap <= 0) throw EroareSala("capacitate invalida: " + std::to_string(cap));
    ++contor_;
}

Sala& Sala::operator=(Sala other) { swap(*this, other); return *this; }

void swap(Sala& a, Sala& b) noexcept {
    std::swap(a.id_, b.id_); std::swap(a.nume_, b.nume_);
    std::swap(a.locuri_, b.locuri_); std::swap(a.tip_, b.tip_);
}

std::ostream& operator<<(std::ostream& os, const Sala& s) {
    os << "[Sala] ID:" << s.id_ << " \"" << s.nume_ << "\""
       << " " << Sala::tipToString(s.tip_)
       << " Cap:" << s.getCapacitate()
       << " Libere:" << s.locuriDisponibile();
    return os;
}

void Sala::verificaIndex(int idx) const {
    if (idx < 0 || idx >= (int)locuri_.size())
        throw EroareSala("index invalid: " + std::to_string(idx + 1));
}

void Sala::ocupaLoc(int idx) {
    verificaIndex(idx);
    if (locuri_[idx])
        throw EroareSala("locul " + std::to_string(idx+1) + " deja ocupat in \"" + nume_ + "\"");
    locuri_[idx] = true;
}

void Sala::elibereazaLoc(int idx) { verificaIndex(idx); locuri_[idx] = false; }

bool Sala::esteDisponibil(int idx) const { verificaIndex(idx); return !locuri_[idx]; }

int Sala::locuriDisponibile() const {
    int n = 0;
    for (int i = 0; i < (int)locuri_.size(); ++i) if (!locuri_[i]) ++n;
    return n;
}

void Sala::afiseazaHarta() const {
    std::cout << "\n  Harta \"" << nume_ << "\" [O=ocupat L=liber]\n  ";
    for (int i = 0; i < (int)locuri_.size(); ++i) {
        std::cout << (locuri_[i] ? " O" : " L");
        if ((i+1) % 10 == 0) std::cout << "\n  ";
    }
    std::cout << "\n";
}

void Sala::resetLocuri() {
    for (int i = 0; i < (int)locuri_.size(); ++i) locuri_[i] = false;
}

std::string Sala::tipToString(Tip t) {
    if (t == Tip::Standard3D) return "3D";
    if (t == Tip::IMAX)       return "IMAX";
    return "2D";
}
