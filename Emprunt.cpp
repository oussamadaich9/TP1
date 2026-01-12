#include "Emprunt.h"

Emprunt::Emprunt() : date_emprunt_(Date()), isbn_(""), id_lecteur_(""), valide_(false) {}

Emprunt::Emprunt(const Date& dateEmprunt, const std::string& isbn, const std::string& idLecteur)
    : date_emprunt_(dateEmprunt), isbn_(isbn), id_lecteur_(idLecteur), valide_(true) {

    if (!date_emprunt_.estValide()) valide_ = false;
    if (isbn_.empty()) valide_ = false;
    if (id_lecteur_.empty()) valide_ = false;
}

bool Emprunt::estValide() const { return valide_; }

const Date& Emprunt::dateEmprunt() const { return date_emprunt_; }
const std::string& Emprunt::isbn() const { return isbn_; }
const std::string& Emprunt::idLecteur() const { return id_lecteur_; }
