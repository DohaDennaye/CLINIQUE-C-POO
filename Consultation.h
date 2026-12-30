#ifndef CONSULTATION_H
#define CONSULTATION_H
#include <string>
#include <utility>
#include <vector>
#include "Acte.h"
#include "Outils.h"

enum class Etat { Programmee, Confirmee, Realisee, Annulee, Absence };
typedef std::vector<std::pair<std::string, double> > Lignes;  // libelle, montant

class Consultation {
protected:
    int numero, idPatient, idPraticien;
    Date date;
    int debut, duree;
    double tarif;               // tarif fige a la creation
    Etat etat;
    string compteRendu;
    vector<Acte> actes;
public:
    Consultation(int num, int pat, int prat, Date d, int debut, int duree, double tarif);
    virtual ~Consultation() {}

    // Specifique a chaque categorie (polymorphisme)
    virtual std::string type() const = 0;
    virtual Lignes detailMontant() const;
    virtual int salle() const { return 0; }       // 0 = aucune salle
    virtual std::string lieu() const = 0;

    double montant() const;
    bool active() const;                          // occupe encore le creneau
    bool chevauche(const Date& d, int h, int dur) const;
    std::string etatTexte() const;
    void afficher() const;

    int getNumero() const { return numero; }
    int getPatient() const { return idPatient; }
    int getPraticien() const { return idPraticien; }
    Date getDate() const { return date; }
    int getDebut() const { return debut; }
    int getDuree() const { return duree; }
    Etat getEtat() const { return etat; }
    void setEtat(Etat e) { etat = e; }
    void deplacer(const Date& d, int h) { date = d; debut = h; etat = Etat::Programmee; }
    void realiser(const std::string& cr) { compteRendu = cr; etat = Etat::Realisee; }
    void ajouterActe(const Acte& a) { actes.push_back(a); }
};

class ConsultationSurPlace : public Consultation {
protected:
    int numSalle;
public:
    ConsultationSurPlace(int num, int pat, int prat, Date d, int h, int dur,
                         double tarif, int salle)
        : Consultation(num, pat, prat, d, h, dur, tarif), numSalle(salle) {}
    std::string type() const override { return "Sur place"; }
    int salle() const override { return numSalle; }
    std::string lieu() const override { return "salle " + std::to_string(numSalle); }
};

class Teleconsultation : public Consultation {
    std::string lien;
public:
    static constexpr double FRAIS = 20.0;
    Teleconsultation(int num, int pat, int prat, Date d, int h, int dur,
                     double tarif, std::string lien)
        : Consultation(num, pat, prat, d, h, dur, tarif), lien(lien) {}
    std::string type() const override { return "Teleconsultation"; }
    std::string lieu() const override { return lien; }
    Lignes detailMontant() const override;
};

// Une urgence se fait sur place : elle herite de ConsultationSurPlace
class ConsultationUrgente : public ConsultationSurPlace {
public:
    static constexpr double SUPPLEMENT = 0.30;
    using ConsultationSurPlace::ConsultationSurPlace;
    std::string type() const override { return "Urgente"; }
    Lignes detailMontant() const override;
};
#endif
