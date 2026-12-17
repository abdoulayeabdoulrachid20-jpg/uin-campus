#include "uincampus/etudiant.hpp"

#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

namespace {

void verifierIdentite(const Identite &identite) {
  if (identite.nom.empty() || identite.prenom.empty()) {
    throw std::invalid_argument(
        std::format("Étudiant {} : le nom et le prénom sont obligatoires",
                    identite.matricule.texte()));
  }
}

} // namespace

Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)} {
  verifierIdentite(identite_);
}

Etudiant::Etudiant(Identite identite,
                   std::initializer_list<ResultatUE> resultats)
    : identite_{std::move(identite)} {
  verifierIdentite(identite_);
  for (const ResultatUE &r : resultats) {
    enregistrerResultat(r.ue, r.note);
  }
}

std::string Etudiant::nomComplet() const {
  return std::format("{} {}", identite_.prenom, identite_.nom);
}

void Etudiant::enregistrerResultat(const UE &ue, Note note) {
  for (ResultatUE &resultat : resultats_) {
    if (resultat.ue.code() == ue.code()) {
      resultat.note = std::move(note);
      return;
    }
  }
  resultats_.push_back(ResultatUE{ue, std::move(note)});
}

double Etudiant::moyenne() const {
  if (!aDesResultats()) {
    throw std::logic_error("Etudiant::moyenne : aucun résultat enregistré");
  }
  double sommePonderee{0.0};
  double sommeCoefficients{0.0};
  for (const ResultatUE &r : resultats_) {
    const double coef = r.ue.coefficient();
    sommePonderee += r.note.valeur() * coef;
    sommeCoefficients += coef;
  }
  return sommeCoefficients > 0.0 ? (sommePonderee / sommeCoefficients) : 0.0;
}

int Etudiant::creditsObtenus() const {
  int total{0};
  for (const ResultatUE &r : resultats_) {
    if (r.note.valeur() >= 10.0) {
      total += r.ue.credits();
    }
  }
  return total;
}

int Etudiant::creditsInscrits() const {
  int total{0};
  for (const ResultatUE &r : resultats_) {
    total += r.ue.credits();
  }
  return total;
}

Mention Etudiant::mention() const {
  if (!aDesResultats()) {
    throw std::logic_error("Etudiant::mention : aucun résultat enregistré");
  }
  return mentionPour(moyenne());
}

} // namespace uin