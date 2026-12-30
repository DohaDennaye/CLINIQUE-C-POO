#ifndef GESTIONCLINIQUE_H
#define GESTIONCLINIQUE_H
#include <memory>
#include <string>
#include <vector>
#include "Consultation.h"
#include "Personnes.h"

enum class Type { SurPlace = 1, Distance, Urgence };

struct Demande {
    int numero, patient, praticien;
    Type type;
    Date date;
    int debut, duree, salle;
    std::string lien;
};

struct Facture {
    int numero, consultation, praticien;
    Date date;
    Lignes lignes;     // copie des montants : la facture ne change plus
    double remise, total, paye;
    double solde() const { return total - paye; }
};

class GestionClinique {
    std::vector<Patient> patients;
    std::vector<Praticien> praticiens;
    std::vector<Salle> salles;
    std::vector<std::unique_ptr<Consultation> > consultations;
    std::vector<Facture> factures;
    double tarifGeneral = 200, tarifSpecialise = 350;

    Patient* patient(int id);
    Praticien* praticien(int id);
    Salle* salle(int num);
    Consultation* consultation(int num);
    Facture* facture(int num);
    // Renvoie "" si le creneau est libre, sinon le motif du refus
    std::string verifierCreneau(int prat, int pat, int salle, const Date& d,
                                int h, int duree, int ignorer) const;
    bool refus(const std::string& motif) const;
    bool ouverte(Consultation* c) const;
public:
    bool ajouterPatient(int id, const std::string& nom, const std::string& tel, const std::string& adr);
    bool modifierPatient(int id, const std::string& tel, const std::string& adr);
    bool ajouterPraticien(int id, const std::string& nom, const std::string& spec, int debut, int fin);
    bool modifierHoraires(int id, int debut, int fin);
    bool ajouterSalle(int num, int ouverture, int fermeture);
    bool changerDisponibilite(int num, bool dispo);
    bool modifierTarifs(double general, double specialise);

    bool programmer(const Demande& d);
    void proposerCreneau(const Demande& d) const;
    bool confirmer(int num);
    bool reporter(int num, const Date& d, int h);
    bool annuler(int num);
    bool absence(int num);
    bool realiser(int num, const std::string& compteRendu);
    bool ajouterActe(int num, const Acte& a);

    bool facturer(int numConsultation, const Date& d, double remise);
    bool payer(int numFacture, double montant);
    void afficherFacture(int numFacture);

    void dossierPatient(int id);
    void fichePraticien(int id);
    void rechercher(int num);
    void comparer(int n1, int n2);
    void planning(int praticien);          // 0 = tous, trie par date
    void rendezVousManques() const;
    void recettes();
};
#endif
