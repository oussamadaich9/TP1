#include <iostream>
#include "Bibliotheque.h"

static void afficherLivres(const std::vector<Livre>& livres) {
    if (livres.empty()) {
        std::cout << "(aucun)\n";
        return;
    }
    for (const auto& l : livres) {
        std::cout << l << "\n";
    }
}

int main() {
    Date d_ok(29, 2, 2024);
    Date d_bad(31, 11, 2024);

    std::cout << "Test Date:\n";
    std::cout << d_ok << " valide ? " << (d_ok.estValide() ? "oui" : "non") << "\n";
    std::cout << d_bad << " valide ? " << (d_bad.estValide() ? "oui" : "non") << "\n\n";

    Bibliotheque b;

    Auteur a1(1, "Adams", "Douglas", Date(11, 3, 1952));
    Auteur a2(2, "Orwell", "George", Date(25, 6, 1903));
    Auteur a3(3, "Camus", "Albert", Date(7, 11, 1913));
    Auteur a4(4, "Asimov", "Isaac", Date(2, 1, 1920));

    b.ajouterAuteur(a1);
    b.ajouterAuteur(a2);
    b.ajouterAuteur(a3);
    b.ajouterAuteur(a4);


    b.ajouterLivre(Livre("H2G2", a1, "Anglais", "Science-Fiction", Date(12,10,1979), "ISBN001"));
    b.ajouterLivre(Livre("1984", a2, "Anglais", "Dystopie", Date(8,6,1949), "ISBN002"));
    b.ajouterLivre(Livre("Animal Farm", a2, "Anglais", "Satire", Date(17,8,1945), "ISBN003"));
    b.ajouterLivre(Livre("L'Etranger", a3, "Francais", "Roman", Date(19,5,1942), "ISBN004"));
    b.ajouterLivre(Livre("La Peste", a3, "Francais", "Roman", Date(10,6,1947), "ISBN005"));
    b.ajouterLivre(Livre("Foundation", a4, "Anglais", "Science-Fiction", Date(1,6,1951), "ISBN006"));
    b.ajouterLivre(Livre("I, Robot", a4, "Anglais", "Science-Fiction", Date(2,12,1950), "ISBN007"));
    b.ajouterLivre(Livre("The Caves of Steel", a4, "Anglais", "Science-Fiction", Date(1,1,1953), "ISBN008"));
    b.ajouterLivre(Livre("Encore un livre", a1, "Anglais", "Humour", Date(1,1,1980), "ISBN009"));
    b.ajouterLivre(Livre("Dernier livre", a2, "Anglais", "Roman", Date(1,1,1950), "ISBN010"));


    b.ajouterLecteur(Lecteur("oussama", "Dh", "Oussama"));
    b.ajouterLecteur(Lecteur("amina", "El", "Amina"));
    b.ajouterLecteur(Lecteur("youssef", "Ben", "Youssef"));

    std::cout << "=== Auteurs ===\n";
    for (const auto& a : b.auteurs()) std::cout << a << "\n";

    std::cout << "\n=== Lecteurs ===\n";
    for (const auto& le : b.lecteurs()) std::cout << le;

    std::cout << "\n=== Exemple livre ===\n";
    std::cout << b.livres()[0] << "\n";

    std::cout << "\n=== Emprunter ===\n";
    std::cout << "oussama emprunte ISBN002 -> " << (b.emprunterLivre("oussama","ISBN002", Date(12,1,2026)) ? "OK" : "ECHEC") << "\n";
    std::cout << "amina emprunte ISBN002 (deja pris) -> " << (b.emprunterLivre("amina","ISBN002", Date(12,1,2026)) ? "OK" : "ECHEC") << "\n";
    std::cout << "amina emprunte ISBN004 -> " << (b.emprunterLivre("amina","ISBN004", Date(12,1,2026)) ? "OK" : "ECHEC") << "\n";
    std::cout << "youssef emprunte ISBN006 -> " << (b.emprunterLivre("youssef","ISBN006", Date(12,1,2026)) ? "OK" : "ECHEC") << "\n";

    std::cout << "\n=== Restitution interdite ===\n";
    std::cout << "amina rend ISBN002 (pas a elle) -> " << (b.restituerLivre("amina","ISBN002") ? "OK" : "ECHEC") << "\n";

    std::cout << "\n=== Restitution correcte ===\n";
    std::cout << "oussama rend ISBN002 -> " << (b.restituerLivre("oussama","ISBN002") ? "OK" : "ECHEC") << "\n";

    std::cout << "\n=== Livres de Asimov (id=4) ===\n";
    afficherLivres(b.livresDeAuteur(4));

    std::cout << "\n=== Livres empruntes ===\n";
    afficherLivres(b.livresEmpruntes());
    std::cout << "Pourcentage emprunte: " << b.pourcentageLivresEmpruntes() << " %\n";

    std::cout << "\n=== Livres empruntes par amina ===\n";
    afficherLivres(b.livresEmpruntesParLecteur("amina"));

    std::cout << "\n=== Classement lecteurs (emprunts actuels) ===\n";
    auto classement = b.classementLecteursParEmprunts();
    for (const auto& le : classement) {
        std::cout << le.identifiant() << " -> " << le.nombreEmprunts() << " emprunt(s)\n";
    }

    return 0;
}
