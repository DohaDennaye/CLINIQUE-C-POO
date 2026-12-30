#include <iostream>
#include "GestionClinique.h"
#include "Tests.h"
using namespace std;

static int num(const string& msg) { return saisirEntier(msg, 1, 1000000); }

static void menuDossiers(GestionClinique& g) {
    int c;
    do {
        cout << "\n-- Dossiers --\n1.Ajouter patient 2.Modifier patient 3.Dossier patient\n"
                "4.Ajouter praticien 5.Modifier horaires 6.Fiche praticien\n"
                "7.Ajouter salle 8.Disponibilite salle 0.Retour\n";
        c = saisirEntier("Choix : ", 0, 8);
        if (c == 1 || c == 2) {
            int id = num("Id patient : ");
            string nom = (c == 1) ? saisirTexte("Nom : ") : "";
            string tel = saisirTexte("Telephone : "), adr = saisirTexte("Adresse : ");
            if (c == 1) g.ajouterPatient(id, nom, tel, adr); else g.modifierPatient(id, tel, adr);
        } else if (c == 3) g.dossierPatient(num("Id patient : "));
        else if (c == 4 || c == 5) {
            int id = num("Id praticien : ");
            string nom, spec;
            if (c == 4) { nom = saisirTexte("Nom : "); spec = saisirTexte("Specialite (Generaliste, Cardiologie...) : "); }
            int d = saisirHeure("Debut"), f = saisirHeure("Fin");
            if (c == 4) g.ajouterPraticien(id, nom, spec, d, f); else g.modifierHoraires(id, d, f);
        } else if (c == 6) g.fichePraticien(num("Id praticien : "));
        else if (c == 7) {
            int n = num("Numero salle : ");
            int o = saisirHeure("Ouverture"), f = saisirHeure("Fermeture");
            g.ajouterSalle(n, o, f);
        } else if (c == 8) {
            int n = num("Numero salle : ");
            g.changerDisponibilite(n, saisirEntier("1.Disponible 0.Indisponible : ", 0, 1) == 1);
        }
    } while (c != 0);
}

static void menuRendezVous(GestionClinique& g) {
    int c;
    do {
        cout << "\n-- Rendez-vous --\n1.Programmer 2.Confirmer 3.Reporter 4.Annuler\n"
                "5.Absence 6.Consultation realisee 7.Ajouter un acte 0.Retour\n";
        c = saisirEntier("Choix : ", 0, 7);
        if (c == 1) {
            Demande d;
            d.type = static_cast<Type>(saisirEntier("1.Sur place 2.A distance 3.Urgence : ", 1, 3));
            d.numero = num("Numero consultation : ");
            d.patient = num("Id patient : ");
            d.praticien = num("Id praticien : ");
            d.date = saisirDate("Date");
            d.debut = saisirHeure("Heure");
            d.duree = saisirEntier("Duree (min) : ", 5, 240);
            d.salle = 0;
            if (d.type == Type::Distance) {
                cout << "Lien de connexion : ";
                getline(cin, d.lien);   // un lien vide est refuse par programmer()
            }
            else d.salle = num("Salle : ");
            g.programmer(d);
        } else if (c == 2) g.confirmer(num("Numero : "));
        else if (c == 3) {
            int n = num("Numero : ");
            Date d = saisirDate("Nouvelle date");
            g.reporter(n, d, saisirHeure("Nouvelle heure"));
        } else if (c == 4) g.annuler(num("Numero : "));
        else if (c == 5) g.absence(num("Numero : "));
        else if (c == 6) {
            int n = num("Numero : ");
            g.realiser(n, saisirTexte("Compte rendu : "));
        } else if (c == 7) {
            int n = num("Numero : ");
            string code = saisirTexte("Code acte : ");
            Nature nat = static_cast<Nature>(saisirEntier("1.Simple 2.Technique 3.Examen : ", 1, 3));
            string det = saisirTexte("Consommables ou laboratoire : ");
            g.ajouterActe(n, Acte(code, nat, det, saisirReel("Montant : ", 0.01, 100000)));
        }
    } while (c != 0);
}

static void menuFinance(GestionClinique& g) {
    int c;
    do {
        cout << "\n-- Finance --\n1.Emettre facture 2.Paiement 3.Afficher facture\n"
                "4.Modifier les tarifs 5.Recettes 0.Retour\n";
        c = saisirEntier("Choix : ", 0, 5);
        if (c == 1) {
            int n = num("Numero consultation : ");
            Date d = saisirDate("Date facture");
            g.facturer(n, d, saisirReel("Remise (%) : ", 0, 100));
        } else if (c == 2) {
            int n = num("Numero facture : ");
            g.payer(n, saisirReel("Montant : ", 0.01, 100000));
        } else if (c == 3) g.afficherFacture(num("Numero facture : "));
        else if (c == 4) {
            double a = saisirReel("Tarif generaliste : ", 1, 100000);
            g.modifierTarifs(a, saisirReel("Tarif specialiste : ", 1, 100000));
        } else if (c == 5) g.recettes();
    } while (c != 0);
}

static void menuConsultations(GestionClinique& g) {
    int c;
    do {
        cout << "\n-- Consultations --\n1.Rechercher 2.Comparer 3.Planning general (par date)\n"
                "4.Planning d'un praticien 5.Rendez-vous non honores 0.Retour\n";
        c = saisirEntier("Choix : ", 0, 5);
        if (c == 1) g.rechercher(num("Numero : "));
        else if (c == 2) { int a = num("Numero 1 : "); g.comparer(a, num("Numero 2 : ")); }
        else if (c == 3) g.planning(0);
        else if (c == 4) g.planning(num("Id praticien : "));
        else if (c == 5) g.rendezVousManques();
    } while (c != 0);
}

int main() {
    GestionClinique g;
    int choix;
    do {
        cout << "\n===== GESTION DE LA CLINIQUE =====\n"
                "1. Dossiers et ressources\n2. Rendez-vous et actes\n3. Finance\n"
                "4. Consultations et plannings\n5. Scenarios de test\n0. Quitter\n";
        choix = saisirEntier("Choix : ", 0, 5);
        if (choix == 1) menuDossiers(g);
        else if (choix == 2) menuRendezVous(g);
        else if (choix == 3) menuFinance(g);
        else if (choix == 4) menuConsultations(g);
        else if (choix == 5) lancerTests();
    } while (choix != 0);
    return 0;
}
