#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include <vector>
#include <string>
#include <iostream>

#include "Auteur.h"
#include "Livre.h"
#include "Lecteur.h"
#include "Emprunt.h"

class Bibliotheque {
private:
    std::vector<Auteur> auteurs_;
    std::vector<Livre> livres_;
    std::vector<Lecteur> lecteurs_;
    std::vector<Emprunt> historique_emprunts_;

    Livre* trouverLivre(const std::string& isbn);
    Lecteur* trouverLecteur(const std::string& idLecteur);

public:
    bool ajouterAuteur(const Auteur& a);
    bool ajouterLivre(const Livre& l);
    bool ajouterLecteur(const Lecteur& le);

    bool emprunterLivre(const std::string& idLecteur, const std::string& isbn, const Date& dateEmprunt);
    bool restituerLivre(const std::string& idLecteur, const std::string& isbn);

    std::vector<Livre> livresDeAuteur(int idAuteur) const;
    std::vector<Livre> livresEmpruntes() const;
    double pourcentageLivresEmpruntes() const;
    std::vector<Livre> livresEmpruntesParLecteur(const std::string& idLecteur) const;
    std::vector<Lecteur> classementLecteursParEmprunts() const;

    const std::vector<Auteur>& auteurs() const;
    const std::vector<Livre>& livres() const;
    const std::vector<Lecteur>& lecteurs() const;
};

#endif
