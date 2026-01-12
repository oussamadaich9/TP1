#include "Auteur.h"

Auteur::Auteur()
    : identifiant_(-1), nom_(""), prenom_(""), date_naissance_(Date()), valide_(false) {}

Auteur::Auteur(int identifiant, const std::string& nom, const std::string& prenom, const Date& dateNaissance)
    : identifiant_(identifiant), nom_(nom), prenom_(prenom), date_naissance_(dateNaissance), valide_(true) {

    if (identifiant_ < 0) valide_ = false;
    if (nom_.empty() || prenom_.empty()) valide_ = false;
    if (!date_naissance_.estValide()) valide_ = false;
}

bool Auteur::estValide() const { return valide_; }

int Auteur::identifiant() const { return identifiant_; }
const std::string& Auteur::nom() const { return nom_; }
const std::string& Auteur::prenom() const { return prenom_; }
const Date& Auteur::dateNaissance() const { return date_naissance_; }

std::ostream& operator<<(std::ostream& os, const Auteur& a) {
    os << "Auteur #" << a.identifiant_
       << " : " << a.prenom_ << " " << a.nom_
       << " (naissance: " << a.date_naissance_ << ")";
    return os;
}
