#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace uin {

namespace {

struct EntierLu {
    bool valide{false};
    int valeur{0};
};

struct ReelLu {
    bool valide{false};
    double valeur{0.0};
};

std::string lireLigne(std::string_view invite) {
    std::cout << invite;
    std::string ligne;
    std::getline(std::cin, ligne);
    return ligne;
}

[[nodiscard]] EntierLu versEntier(const std::string& texte) {
    std::istringstream flux(texte);
    int valeur{};
    char reste{};
    const bool valide = (flux >> valeur) && !(flux >> reste);
    return {.valide = valide, .valeur = valeur};
}

[[nodiscard]] ReelLu versReel(std::string texte) {
    for (char& c : texte) {
        if (c == ',') {
            c = '.';
        }
    }
    std::istringstream flux(texte);
    double valeur{};
    char reste{};
    const bool valide = (flux >> valeur) && !(flux >> reste);
    return {.valide = valide, .valeur = valeur};
}

} // namespace

std::string lireTexte(std::string_view invite) {
    return lireLigne(invite);
}

std::string lireTexteNonVide(std::string_view invite) {
    while (true) {
        std::string texte = lireLigne(invite);
        if (!texte.empty()) {
            return texte;
        }
        std::cout << "Veuillez saisir un texte non vide.\n";
    }
}

int lireEntier(std::string_view invite, int min, int max) {
    while (true) {
        std::string ligne = lireLigne(invite);
        EntierLu res = versEntier(ligne);
        if (res.valide && res.valeur >= min && res.valeur <= max) {
            return res.valeur;
        }
        std::cout << "Veuillez saisir un entier entre " << min << " et " << max << ".\n";
    }
}

double lireNote(std::string_view invite) {
    while (true) {
        std::string ligne = lireLigne(invite);
        ReelLu res = versReel(ligne);
        if (res.valide) {
            return res.valeur;
        }
        std::cout << "Veuillez saisir un nombre valide.\n";
    }
}

} // namespace uin
