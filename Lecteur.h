#ifndef LECTEUR_H
#define LECTEUR_H

#include <string>
#include <vector>
#include <iostream>

class Lecteur {
private:
    std::string identifiant_;
    std::string nom_;
    std::string prenom_;
    std::vector<std::string> isbns_empruntes_;
    bool valide_;

public:
    Lecteur(); 
    Lecteur(const std::string& identifiant, const std::string& nom, const std::string& prenom);

    bool estValide() const;

    const std::string& identifiant() const;
    const std::string& nom() const;
    const std::string& prenom() const;

    const std::vector<std::string>& isbnsEmpruntes() const;
    int nombreEmprunts() const;

    bool ajouterISBN(const std::string& isbn);
    bool retirerISBN(const std::string& isbn);
    bool possedeISBN(const std::string& isbn) const;

    friend std::ostream& operator<<(std::ostream& os, const Lecteur& l);
};

#endif
