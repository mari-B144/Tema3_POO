#ifndef EXCEPTII_H
#define EXCEPTII_H

#include <stdexcept>
#include <string>

// Ierarhie proprie de exceptii
class EroareCinematograf : public std::runtime_error {
public:
    explicit EroareCinematograf(const std::string& msg)
        : std::runtime_error("[Cinema] " + msg) {}
};

class EroareBilet : public EroareCinematograf {
public:
    explicit EroareBilet(const std::string& msg)
        : EroareCinematograf("[Bilet] " + msg) {}
};

class EroareSala : public EroareCinematograf {
public:
    explicit EroareSala(const std::string& msg)
        : EroareCinematograf("[Sala] " + msg) {}
};

class EroareProiectie : public EroareCinematograf {
public:
    explicit EroareProiectie(const std::string& msg)
        : EroareCinematograf("[Proiectie] " + msg) {}
};

#endif // EXCEPTII_H
