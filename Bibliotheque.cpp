#include "Bibliotheque.h"
#include <algorithm>

Livre* Bibliotheque::trouverLivre(const std::string& isbn) {
    for (auto& l : livres_) if (l.isbn() == isbn) return &l;
    return nullptr;
}

Lecteur* Bibliotheque::trouverLecteur(const std::string& idLecteur) {
    for (auto& le : lecteurs_) if (le.identifiant() == idLecteur) return &le;
    return nullptr;
}

bool Bibliotheque::ajouterAuteur(const Auteur& a) {
    if (!a.estValide()) {
        std::cout << "Erreur: auteur invalide (ajout refuse).\n";
        return false;
    }
    for (const auto& x : auteurs_) {
        if (x.identifiant() == a.identifiant()) {
            std::cout << "Erreur: auteur deja present.\n";
            return false;
        }
    }
    auteurs_.push_back(a);
    return true;
}

bool Bibliotheque::ajouterLivre(const Livre& l) {
    if (!l.estValide()) {
        std::cout << "Erreur: livre invalide (ajout refuse).\n";
        return false;
    }
    for (const auto& x : livres_) {
        if (x.isbn() == l.isbn()) {
            std::cout << "Erreur: ISBN deja present.\n";
            return false;
        }
    }
    livres_.push_back(l);
    return true;
}

bool Bibliotheque::ajouterLecteur(const Lecteur& le) {
    if (!le.estValide()) {
        std::cout << "Erreur: lecteur invalide (ajout refuse).\n";
        return false;
    }
    for (const auto& x : lecteurs_) {
        if (x.identifiant() == le.identifiant()) {
            std::cout << "Erreur: lecteur deja present.\n";
            return false;
        }
    }
    lecteurs_.push_back(le);
    return true;
}

bool Bibliotheque::emprunterLivre(const std::string& idLecteur, const std::string& isbn, const Date& dateEmprunt) {
    if (!dateEmprunt.estValide()) {
        std::cout << "Erreur: date d'emprunt invalide.\n";
        return false;
    }

    Livre* livre = trouverLivre(isbn);
    Lecteur* lecteur = trouverLecteur(idLecteur);

    if (!livre) { std::cout << "Erreur: livre introuvable.\n"; return false; }
    if (!lecteur) { std::cout << "Erreur: lecteur introuvable.\n"; return false; }

    if (livre->estEmprunte()) {
        std::cout << "Erreur: livre deja emprunte.\n";
        return false;
    }
    if (lecteur->possedeISBN(isbn)) {
        std::cout << "Erreur: ce lecteur a deja ce livre.\n";
        return false;
    }

    if (!livre->emprunterPar(idLecteur)) {
        std::cout << "Erreur: emprunt impossible.\n";
        return false;
    }

    if (!lecteur->ajouterISBN(isbn)) {
        livre->restituerPar(idLecteur);
        std::cout << "Erreur: ajout ISBN chez lecteur impossible.\n";
        return false;
    }

    Emprunt e(dateEmprunt, isbn, idLecteur);
    if (e.estValide()) historique_emprunts_.push_back(e);

    return true;
}

bool Bibliotheque::restituerLivre(const std::string& idLecteur, const std::string& isbn) {
    Livre* livre = trouverLivre(isbn);
    Lecteur* lecteur = trouverLecteur(idLecteur);

    if (!livre) { std::cout << "Erreur: livre introuvable.\n"; return false; }
    if (!lecteur) { std::cout << "Erreur: lecteur introuvable.\n"; return false; }


    if (!livre->restituerPar(idLecteur)) {
        std::cout << "Erreur: restitution refusee (pas le bon lecteur ou livre non emprunte).\n";
        return false;
    }

    if (!lecteur->retirerISBN(isbn)) {
        std::cout << "Attention: ISBN pas trouve chez lecteur (incoherence).\n";
        return false;
    }

    return true;
}

std::vector<Livre> Bibliotheque::livresDeAuteur(int idAuteur) const {
    std::vector<Livre> res;
    for (const auto& l : livres_) {
        if (l.auteur().identifiant() == idAuteur) res.push_back(l);
    }
    return res;
}

std::vector<Livre> Bibliotheque::livresEmpruntes() const {
    std::vector<Livre> res;
    for (const auto& l : livres_) if (l.estEmprunte()) res.push_back(l);
    return res;
}

double Bibliotheque::pourcentageLivresEmpruntes() const {
    if (livres_.empty()) return 0.0;
    int nb = 0;
    for (const auto& l : livres_) if (l.estEmprunte()) nb++;
    return 100.0 * nb / (double)livres_.size();
}

std::vector<Livre> Bibliotheque::livresEmpruntesParLecteur(const std::string& idLecteur) const {
    std::vector<Livre> res;
    for (const auto& l : livres_) {
        if (l.estEmprunte() && l.emprunteurActuel() == idLecteur) res.push_back(l);
    }
    return res;
}

std::vector<Lecteur> Bibliotheque::classementLecteursParEmprunts() const {
    std::vector<Lecteur> copie = lecteurs_;
    std::sort(copie.begin(), copie.end(), [](const Lecteur& a, const Lecteur& b) {
        return a.nombreEmprunts() > b.nombreEmprunts();
    });
    return copie;
}

const std::vector<Auteur>& Bibliotheque::auteurs() const { return auteurs_; }
const std::vector<Livre>& Bibliotheque::livres() const { return livres_; }
const std::vector<Lecteur>& Bibliotheque::lecteurs() const { return lecteurs_; }
