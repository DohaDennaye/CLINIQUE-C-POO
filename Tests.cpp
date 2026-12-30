#include "Tests.h"
#include <iostream>
#include "GestionClinique.h"
using namespace std;

void lancerTests() {
    GestionClinique g;
    Date j1{10, 1, 2027};
    g.ajouterPatient(1, "Amine", "0600000001", "Sale");
    g.ajouterPatient(2, "Salma", "0600000002", "Rabat");
    g.ajouterPraticien(1, "Dr Alaoui", "Generaliste", 540, 1020);
    g.ajouterPraticien(2, "Dr Bennani", "Cardiologie", 540, 1020);
    g.ajouterSalle(1, 480, 1080);
    g.ajouterSalle(2, 480, 1080);

    cout << "\n### Test 1 : trois types de consultation\n";
    g.programmer({101, 1, 1, Type::SurPlace, j1, 600, 30, 1, ""});
    g.programmer({102, 2, 1, Type::Distance, j1, 660, 30, 0, "https://visio.clinique.ma/102"});
    g.programmer({103, 2, 2, Type::Urgence, j1, 600, 30, 2, ""});
    g.planning(0);

    cout << "\n### Test 2 : refus (creneau pris, lien absent)\n";
    g.programmer({104, 2, 1, Type::SurPlace, j1, 615, 30, 2, ""});
    g.programmer({105, 1, 2, Type::Distance, j1, 840, 30, 0, ""});
    cout << "  Planning apres les refus :\n";
    g.planning(0);

    cout << "\n### Test 3 : actes et montant detaille\n";
    g.confirmer(101);
    g.realiser(101, "Fatigue, bilan demande");
    g.ajouterActe(101, Acte("A01", Nature::Simple, "compresses", 50));
    g.ajouterActe(101, Acte("T02", Nature::Technique, "electrodes ECG", 150));
    g.ajouterActe(101, Acte("E03", Nature::Examen, "Labo Atlas", 220));
    g.rechercher(101);

    cout << "\n### Test 4 : historique, numero en double, tri par date\n";
    g.programmer({101, 1, 2, Type::SurPlace, {12, 1, 2027}, 600, 30, 1, ""});
    g.programmer({106, 1, 2, Type::SurPlace, {5, 1, 2027}, 600, 30, 1, ""});
    g.dossierPatient(1);
    cout << "  Classement par date :\n";
    g.planning(0);

    cout << "\n### Test 5 : facture definitive et changement de tarif\n";
    g.facturer(101, j1, 10);
    g.payer(1, 200);
    g.payer(1, 1000);
    g.payer(1, 100);
    g.modifierTarifs(300, 450);
    g.programmer({107, 2, 1, Type::SurPlace, {11, 1, 2027}, 600, 30, 1, ""});
    g.rechercher(107);
    g.afficherFacture(1);

    cout << "\n### Test 6 : report, absence, recettes\n";
    g.reporter(102, j1, 600);
    g.reporter(102, j1, 900);
    g.absence(106);
    g.annuler(101);
    cout << "  Rendez-vous non honores :\n";
    g.rendezVousManques();
    g.comparer(102, 103);
    g.recettes();
}
