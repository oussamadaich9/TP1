#ifndef LIVRE_H
#define LIVRE_H

#include <string>
#include <vector>
#include <iostream>
#include "Auteur.h"
#include "Date.h"

class Livre {
private:
    std::string titre_;
    Auteur auteur_;
    std::string langue_;
    std::string genre_;
    Date date_publication_;
    std::string isbn_;

    bool est_emprunte_;
    std::string emprunteur_actuel_;
    std::vector<std::string> anciens_emprunteurs_;
    bool valide_;

public:
    Livre();
    Livre(const std::string& titre,
          const Auteur& auteur,
          const std::string& langue,
          const std::string& genre,
          const Date& datePublication,
          const std::string& isbn);

    bool estValide() const;

    const std::string& titre() const;
    const Auteur& auteur() const;
    const std::string& langue() const;
    const std::string& genre() const;
    const Date& datePublication() const;
    const std::string& isbn() const;

    bool estEmprunte() const;
    const std::string& emprunteurActuel() const;

    bool emprunterPar(const std::string& idLecteur);
    bool restituerPar(const std::string& idLecteur);

    const std::vector<std::string>& anciensEmprunteurs() const;

    friend std::ostream& operator<<(std::ostream& os, const Livre& l);
};

#endif
