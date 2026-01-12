#ifndef EMPRUNT_H
#define EMPRUNT_H

#include <string>
#include "Date.h"

class Emprunt {
private:
    Date date_emprunt_;
    std::string isbn_;
    std::string id_lecteur_;
    bool valide_;

public:
    Emprunt();
    Emprunt(const Date& dateEmprunt, const std::string& isbn, const std::string& idLecteur);

    bool estValide() const;

    const Date& dateEmprunt() const;
    const std::string& isbn() const;
    const std::string& idLecteur() const;
};

#endif
