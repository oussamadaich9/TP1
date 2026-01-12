#include "Date.h"
#include <sstream>
#include <iomanip>

Date::Date() : jour_(1), mois_(1), annee_(2000), valide_(true) {}

Date::Date(int jour, int mois, int annee)
    : jour_(jour), mois_(mois), annee_(annee), valide_(true) {
    valide_ = estValide();
}

bool Date::estBissextile(int annee) const {
    return (annee % 400 == 0) || ((annee % 4 == 0) && (annee % 100 != 0));
}

int Date::joursDansMois(int mois, int annee) const {
    static const int jours[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (mois < 1 || mois > 12) return 0;
    if (mois == 2 && estBissextile(annee)) return 29;
    return jours[mois - 1];
}

bool Date::estValide() const {
    if (annee_ < 1) return false;
    if (mois_ < 1 || mois_ > 12) return false;
    int maxJ = joursDansMois(mois_, annee_);
    return (jour_ >= 1 && jour_ <= maxJ);
}

std::string Date::enTexte() const {
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << jour_ << "/"
        << std::setw(2) << mois_ << "/"
        << std::setw(4) << annee_;
    return oss.str();
}

int Date::jour() const { return jour_; }
int Date::mois() const { return mois_; }
int Date::annee() const { return annee_; }

std::ostream& operator<<(std::ostream& os, const Date& d) {
    os << d.enTexte();
    return os;
}
