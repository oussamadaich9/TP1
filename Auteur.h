#ifndef AUTEUR_H
#define AUTEUR_H

#include <string>
#include <iostream>
#include "Date.h"

class Auteur {
private:
    int identifiant_;
    std::string nom_;
    std::string prenom_;
    Date date_naissance_;
    bool valide_;

public:
    Auteur();
    Auteur(int identifiant, const std::string& nom, const std::string& prenom, const Date& dateNaissance);

    bool estValide() const;

    int identifiant() const;
    const std::string& nom() const;
    const std::string& prenom() const;
    const Date& dateNaissance() const;

    friend std::ostream& operator<<(std::ostream& os, const Auteur& a);
};

#endif
