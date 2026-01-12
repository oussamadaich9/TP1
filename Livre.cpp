#include "Livre.h"

Livre::Livre()
    : titre_(""), auteur_(Auteur()), langue_(""), genre_(""), date_publication_(Date()),
      isbn_(""), est_emprunte_(false), emprunteur_actuel_(""), valide_(false) {}

Livre::Livre(const std::string& titre,
             const Auteur& auteur,
             const std::string& langue,
             const std::string& genre,
             const Date& datePublication,
             const std::string& isbn)
    : titre_(titre), auteur_(auteur), langue_(langue), genre_(genre),
      date_publication_(datePublication), isbn_(isbn),
      est_emprunte_(false), emprunteur_actuel_(""), valide_(true) {

    if (titre_.empty()) valide_ = false;
    if (!auteur_.estValide()) valide_ = false;
    if (langue_.empty()) valide_ = false;
    if (genre_.empty()) valide_ = false;
    if (!date_publication_.estValide()) valide_ = false;
    if (isbn_.empty()) valide_ = false;
}

bool Livre::estValide() const { return valide_; }

const std::string& Livre::titre() const { return titre_; }
const Auteur& Livre::auteur() const { return auteur_; }
const std::string& Livre::langue() const { return langue_; }
const std::string& Livre::genre() const { return genre_; }
const Date& Livre::datePublication() const { return date_publication_; }
const std::string& Livre::isbn() const { return isbn_; }

bool Livre::estEmprunte() const { return est_emprunte_; }
const std::string& Livre::emprunteurActuel() const { return emprunteur_actuel_; }

bool Livre::emprunterPar(const std::string& idLecteur) {
    if (!valide_) return false;
    if (idLecteur.empty()) return false;
    if (est_emprunte_) return false;

    est_emprunte_ = true;
    emprunteur_actuel_ = idLecteur;
    return true;
}

bool Livre::restituerPar(const std::string& idLecteur) {
    if (!valide_) return false;
    if (!est_emprunte_) return false;
    if (idLecteur != emprunteur_actuel_) return false;

    anciens_emprunteurs_.push_back(emprunteur_actuel_);
    est_emprunte_ = false;
    emprunteur_actuel_.clear();
    return true;
}

const std::vector<std::string>& Livre::anciensEmprunteurs() const {
    return anciens_emprunteurs_;
}

std::ostream& operator<<(std::ostream& os, const Livre& l) {
    os << "Livre [" << l.isbn_ << "]\n"
       << "  Titre : " << l.titre_ << "\n"
       << "  Auteur: " << l.auteur_ << "\n"
       << "  Langue: " << l.langue_ << "\n"
       << "  Genre : " << l.genre_ << "\n"
       << "  Date  : " << l.date_publication_ << "\n"
       << "  Etat  : " << (l.est_emprunte_ ? "EMPRUNTE" : "DISPONIBLE") << "\n";
    if (l.est_emprunte_) os << "  Emprunteur: " << l.emprunteur_actuel_ << "\n";
    os << "  Anciens emprunteurs: " << l.anciens_emprunteurs_.size() << "\n";
    return os;
}
