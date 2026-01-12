#ifndef DATE_H
#define DATE_H

#include <string>
#include <iostream>

class Date {
private:
    int jour_;
    int mois_;
    int annee_;
    bool valide_;

    bool estBissextile(int annee) const;
    int joursDansMois(int mois, int annee) const;

public:
    Date();
    Date(int jour, int mois, int annee);

    bool estValide() const;
    std::string enTexte() const;

    int jour() const;
    int mois() const;
    int annee() const;
};

std::ostream& operator<<(std::ostream& os, const Date& d);

#endif
