#include "Lecteur.h"

Lecteur::Lecteur()
    : identifiant_(""), nom_(""), prenom_(""), valide_(false) {}

Lecteur::Lecteur(const std::string& identifiant, const std::string& nom, const std::string& prenom)
    : identifiant_(identifiant), nom_(nom), prenom_(prenom), valide_(true) {

    if (identifiant_.empty()) valide_ = false;
    if (nom_.empty() || prenom_.empty()) valide_ = false;
}

bool Lecteur::estValide() const { return valide_; }

const std::string& Lecteur::identifiant() const { return identifiant_; }
const std::string& Lecteur::nom() const { return nom_; }
const std::string& Lecteur::prenom() const { return prenom_; }

const std::vector<std::string>& Lecteur::isbnsEmpruntes() const { return isbns_empruntes_; }
int Lecteur::nombreEmprunts() const { return (int)isbns_empruntes_.size(); }

bool Lecteur::possedeISBN(const std::string& isbn) const {
    for (const auto& x : isbns_empruntes_) if (x == isbn) return true;
    return false;
}

bool Lecteur::ajouterISBN(const std::string& isbn) {
    if (!valide_) return false;
    if (isbn.empty()) return false;
    if (possedeISBN(isbn)) return false;
    isbns_empruntes_.push_back(isbn);
    return true;
}

bool Lecteur::retirerISBN(const std::string& isbn) {
    for (size_t i = 0; i < isbns_empruntes_.size(); ++i) {
        if (isbns_empruntes_[i] == isbn) {
            isbns_empruntes_.erase(isbns_empruntes_.begin() + (long)i);
            return true;
        }
    }
    return false;
}

std::ostream& operator<<(std::ostream& os, const Lecteur& l) {
    os << "Lecteur [" << l.identifiant_ << "] " << l.prenom_ << " " << l.nom_ << "\n";
    os << "  Emprunts (" << l.isbns_empruntes_.size() << ") : ";
    if (l.isbns_empruntes_.empty()) os << "aucun";
    else {
        for (size_t i = 0; i < l.isbns_empruntes_.size(); ++i) {
            os << l.isbns_empruntes_[i];
            if (i + 1 < l.isbns_empruntes_.size()) os << ", ";
        }
    }
    os << "\n";
    return os;
}
