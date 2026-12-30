#include "Consultation.h"
#include <iostream>
using namespace std;

Consultation::Consultation(int num, int pat, int prat, Date d, int debut, int duree, double tarif)
    : numero(num), idPatient(pat), idPraticien(prat), date(d), debut(debut),
      duree(duree), tarif(tarif), etat(Etat::Programmee) {}

Lignes Consultation::detailMontant() const {
    Lignes l;
    l.push_back({"Consultation", tarif});
    for (const Acte& a : actes)
        l.push_back({"Acte " + a.getCode() + " (" + a.getNature() + ", " + a.getDetail() + ")",
                     a.getMontant()});
    return l;
}
Lignes Teleconsultation::detailMontant() const {
    Lignes l = Consultation::detailMontant();
    l.push_back({"Frais techniques", FRAIS});
    return l;
}
Lignes ConsultationUrgente::detailMontant() const {
    Lignes l = Consultation::detailMontant();
    l.push_back({"Supplement urgence 30 %", tarif * SUPPLEMENT});
    return l;
}
double Consultation::montant() const {
    double total = 0;
    for (const auto& ligne : detailMontant()) total += ligne.second;
    return total;
}
bool Consultation::active() const {
    return etat != Etat::Annulee && etat != Etat::Absence;
}
bool Consultation::chevauche(const Date& d, int h, int dur) const {
    return cle(d) == cle(date) && h < debut + duree && debut < h + dur;
}
string Consultation::etatTexte() const {
    const char* t[] = {"Programmee", "Confirmee", "Realisee", "Annulee", "Absence"};
    return t[static_cast<int>(etat)];
}
void Consultation::afficher() const {
    cout << "  N." << numero << " | " << texte(date) << " " << heure(debut) << "-"
         << heure(debut + duree) << " | " << type() << " | patient " << idPatient
         << " | praticien " << idPraticien << " | " << lieu() << " | " << etatTexte()
         << " | " << dh(montant()) << "\n";
    if (!compteRendu.empty()) cout << "      Compte rendu : " << compteRendu << "\n";
}
