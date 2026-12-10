#include <cstdio>
#include <cstdlib>
#include <exception>
#include <print>
#include <string>
#include <utility>

#include "uincampus/etudiant.hpp"
#include "uincampus/note.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/version.hpp"

namespace {

void afficherReleve(const uin::Etudiant& etudiant) {
    std::println("\n--- Relevé de {} ({}) ---", etudiant.nomComplet(), etudiant.matricule());
    for (const auto& resultat : etudiant.resultats()) {
        std::println("  {} ({}) : {}/20 [crédits: {}, coef: {}]",
                     resultat.ue.intitule(),
                     resultat.ue.code(),
                     resultat.note.valeur(),
                     resultat.ue.credits(),
                     resultat.ue.coefficient());
    }
    if (etudiant.aDesResultats()) {
        std::println("Moyenne : {:.2f} | Crédits obtenus : {}/{} | Mention : {}",
                     etudiant.moyenne(),
                     etudiant.creditsObtenus(),
                     etudiant.creditsInscrits(),
                     static_cast<int>(etudiant.mention()));
    }
}

[[nodiscard]] uin::UE saisirUE(int numero) {
    std::println("UE {}", numero);
    std::string code = uin::lireTexteNonVide("Code : ");
    std::string intitule = uin::lireTexteNonVide("Intitulé : ");
    const int credits = uin::lireEntier("Crédits (1 à 30) : ", 1, 30);
    const int coefficient =
        uin::lireEntier("Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);

    if (coefficient == 0) {
        return uin::UE(std::move(code), std::move(intitule), credits);
    }
    return uin::UE{std::move(code), std::move(intitule), credits,
                   static_cast<double>(coefficient)};
}

} // namespace

int main() {
    try {
        std::println("UIN-Campus {} — Relevé d'un étudiant\n", uin::version());

        // Dans une liste entre accolades, les initialiseurs sont évalués dans l'ordre :
        // les questions sont posées de haut en bas.
        uin::Etudiant etudiant{{
            .matricule = uin::lireTexteNonVide("Matricule : "),
            .nom = uin::lireTexteNonVide("Nom : "),
            .prenom = uin::lireTexteNonVide("Prénom : "),
        }};

        const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);
        for (int i{1}; i <= nbUE; ++i) {
            const uin::UE ue = saisirUE(i);
            etudiant.enregistrerResultat(ue, uin::Note(uin::lireNote("Note : ")));
        }

        afficherReleve(etudiant);
    } catch (const std::exception& e) {
        std::print(stderr, "Erreur : {}\n", e.what());
        return EXIT_FAILURE;
    }
}