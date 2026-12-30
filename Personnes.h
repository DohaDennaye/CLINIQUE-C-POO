#ifndef PERSONNES_H
#define PERSONNES_H
#include <string>

// L'historique d'un patient et le planning d'un praticien sont construits
// par GestionClinique a partir de la liste des consultations.
class Patient {
    int id;
    std::string nom, telephone, adresse;
public:
    Patient(int id, std::string nom, std::string tel, std::string adr)
        : id(id), nom(nom), telephone(tel), adresse(adr) {}
    int getId() const { return id; }
    std::string getNom() const { return nom; }
    std::string getTelephone() const { return telephone; }
    std::string getAdresse() const { return adresse; }
    void modifierCoordonnees(const std::string& tel, const std::string& adr) {
        telephone = tel; adresse = adr;
    }
};

class Praticien {
    int id;
    std::string nom, specialite;
    int debut, fin;   // horaires en minutes
public:
    Praticien(int id, std::string nom, std::string spec, int debut, int fin)
        : id(id), nom(nom), specialite(spec), debut(debut), fin(fin) {}
    int getId() const { return id; }
    std::string getNom() const { return nom; }
    std::string getSpecialite() const { return specialite; }
    int getDebut() const { return debut; }
    int getFin() const { return fin; }
    void modifierHoraires(int d, int f) { debut = d; fin = f; }
};

struct Salle {
    int numero, ouverture, fermeture;
    bool disponible;
};
#endif
