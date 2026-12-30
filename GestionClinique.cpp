#include "GestionClinique.h"
#include <algorithm>
#include <iostream>
#include <map>
using namespace std;

bool GestionClinique::refus(const string& motif) const {
    cout << "  REFUS : " << motif << "\n";
    return false;
}
Patient* GestionClinique::patient(int id) {
    for (auto& p : patients) if (p.getId() == id) return &p;
    return nullptr;
}
Praticien* GestionClinique::praticien(int id) {
    for (auto& p : praticiens) if (p.getId() == id) return &p;
    return nullptr;
}
Salle* GestionClinique::salle(int num) {
    for (auto& s : salles) if (s.numero == num) return &s;
    return nullptr;
}
Consultation* GestionClinique::consultation(int num) {
    for (auto& c : consultations) if (c->getNumero() == num) return c.get();
    return nullptr;
}
Facture* GestionClinique::facture(int num) {
    for (auto& f : factures) if (f.numero == num) return &f;
    return nullptr;
}

bool GestionClinique::ajouterPatient(int id, const string& nom, const string& tel, const string& adr) {
    if (patient(id)) return refus("identifiant patient deja utilise");
    patients.emplace_back(id, nom, tel, adr);
    return true;
}
bool GestionClinique::modifierPatient(int id, const string& tel, const string& adr) {
    Patient* p = patient(id);
    if (!p) return refus("patient introuvable");
    p->modifierCoordonnees(tel, adr);
    return true;
}
bool GestionClinique::ajouterPraticien(int id, const string& nom, const string& spec, int d, int f) {
    if (praticien(id)) return refus("identifiant praticien deja utilise");
    if (d >= f) return refus("horaires incoherents");
    praticiens.emplace_back(id, nom, spec, d, f);
    return true;
}
bool GestionClinique::modifierHoraires(int id, int d, int f) {
    Praticien* p = praticien(id);
    if (!p) return refus("praticien introuvable");
    if (d >= f) return refus("horaires incoherents");
    for (auto& c : consultations)
        if (c->getPraticien() == id && ouverte(c.get()) &&
            (c->getDebut() < d || c->getDebut() + c->getDuree() > f))
            return refus("un rendez-vous existant sortirait des horaires");
    p->modifierHoraires(d, f);
    return true;
}
bool GestionClinique::ajouterSalle(int num, int o, int f) {
    if (salle(num)) return refus("salle deja enregistree");
    if (o >= f) return refus("horaires incoherents");
    salles.push_back({num, o, f, true});
    return true;
}
bool GestionClinique::changerDisponibilite(int num, bool dispo) {
    Salle* s = salle(num);
    if (!s) return refus("salle introuvable");
    if (!dispo)
        for (auto& c : consultations)
            if (c->salle() == num && ouverte(c.get()))
                return refus("la salle a des rendez-vous a venir");
    s->disponible = dispo;
    return true;
}
bool GestionClinique::modifierTarifs(double g, double s) {
    if (g <= 0 || s <= 0) return refus("un tarif doit etre positif");
    tarifGeneral = g;
    tarifSpecialise = s;
    return true;
}
// Rendez-vous encore a venir
bool GestionClinique::ouverte(Consultation* c) const {
    return c->getEtat() == Etat::Programmee || c->getEtat() == Etat::Confirmee;
}

string GestionClinique::verifierCreneau(int prat, int pat, int numSalle, const Date& d,
                                        int h, int duree, int ignorer) const {
    for (const auto& p : praticiens)
        if (p.getId() == prat && (h < p.getDebut() || h + duree > p.getFin()))
            return "hors des horaires du praticien";
    for (const auto& s : salles)
        if (s.numero == numSalle) {
            if (!s.disponible) return "salle indisponible";
            if (h < s.ouverture || h + duree > s.fermeture) return "salle fermee a cette heure";
        }
    for (const auto& c : consultations) {
        if (c->getNumero() == ignorer || !c->active() || !c->chevauche(d, h, duree)) continue;
        if (c->getPraticien() == prat) return "praticien deja occupe";
        if (numSalle != 0 && c->salle() == numSalle) return "salle deja occupee";
        if (c->getPatient() == pat) return "patient deja occupe";
    }
    return "";
}

bool GestionClinique::programmer(const Demande& d) {
    // Toutes les verifications sont faites avant de modifier la liste
    if (d.numero <= 0) return refus("numero invalide");
    if (consultation(d.numero)) return refus("numero de consultation en double");
    if (!patient(d.patient)) return refus("patient introuvable");
    Praticien* p = praticien(d.praticien);
    if (!p) return refus("praticien introuvable");
    if (d.duree < 5 || d.duree > 240) return refus("duree invalide (5 a 240 min)");
    if (d.type == Type::Distance && d.lien.empty())
        return refus("teleconsultation sans lien de connexion");
    int numSalle = (d.type == Type::Distance) ? 0 : d.salle;
    if (d.type != Type::Distance && !salle(numSalle))
        return refus("salle obligatoire et existante");
    string motif = verifierCreneau(d.praticien, d.patient, numSalle, d.date, d.debut, d.duree, 0);
    if (!motif.empty()) {
        refus(motif);
        proposerCreneau(d);
        return false;
    }
    double t = (p->getSpecialite() == "Generaliste") ? tarifGeneral : tarifSpecialise;
    if (d.type == Type::SurPlace)
        consultations.emplace_back(new ConsultationSurPlace(d.numero, d.patient, d.praticien,
                                   d.date, d.debut, d.duree, t, numSalle));
    else if (d.type == Type::Distance)
        consultations.emplace_back(new Teleconsultation(d.numero, d.patient, d.praticien,
                                   d.date, d.debut, d.duree, t, d.lien));
    else
        consultations.emplace_back(new ConsultationUrgente(d.numero, d.patient, d.praticien,
                                   d.date, d.debut, d.duree, t, numSalle));
    cout << "  Rendez-vous " << d.numero << " enregistre.\n";
    return true;
}

// Cherche le prochain creneau libre (pas de 15 min, 30 jours) sans rien modifier
void GestionClinique::proposerCreneau(const Demande& d) const {
    Date jour = d.date;
    int numSalle = (d.type == Type::Distance) ? 0 : d.salle;
    for (int i = 0; i < 30; i++, jour = lendemain(jour)) {
        for (int h = (i == 0 ? d.debut + 15 : 0); h + d.duree <= 24 * 60; h += 15) {
            if (verifierCreneau(d.praticien, d.patient, numSalle, jour, h, d.duree, 0).empty()) {
                cout << "  Creneau propose : " << texte(jour) << " a " << heure(h) << "\n";
                return;
            }
        }
    }
    cout << "  Aucun creneau libre sur 30 jours.\n";
}

bool GestionClinique::confirmer(int num) {
    Consultation* c = consultation(num);
    if (!c) return refus("consultation introuvable");
    if (c->getEtat() != Etat::Programmee) return refus("etat actuel : " + c->etatTexte());
    c->setEtat(Etat::Confirmee);
    return true;
}
bool GestionClinique::reporter(int num, const Date& d, int h) {
    Consultation* c = consultation(num);
    if (!c) return refus("consultation introuvable");
    if (!ouverte(c)) return refus("report impossible, etat : " + c->etatTexte());
    string motif = verifierCreneau(c->getPraticien(), c->getPatient(), c->salle(),
                                   d, h, c->getDuree(), num);
    if (!motif.empty()) return refus(motif + " (ancienne reservation conservee)");
    c->deplacer(d, h);
    return true;
}
bool GestionClinique::annuler(int num) {
    Consultation* c = consultation(num);
    if (!c) return refus("consultation introuvable");
    if (!ouverte(c)) return refus("annulation impossible, etat : " + c->etatTexte());
    c->setEtat(Etat::Annulee);
    return true;
}
bool GestionClinique::absence(int num) {
    Consultation* c = consultation(num);
    if (!c) return refus("consultation introuvable");
    if (!ouverte(c)) return refus("absence impossible, etat : " + c->etatTexte());
    c->setEtat(Etat::Absence);
    return true;
}
bool GestionClinique::realiser(int num, const string& cr) {
    Consultation* c = consultation(num);
    if (!c) return refus("consultation introuvable");
    if (!ouverte(c)) return refus("etat actuel : " + c->etatTexte());
    if (cr.empty()) return refus("compte rendu obligatoire");
    c->realiser(cr);
    return true;
}
bool GestionClinique::ajouterActe(int num, const Acte& a) {
    Consultation* c = consultation(num);
    if (!c) return refus("consultation introuvable");
    if (c->getEtat() != Etat::Realisee) return refus("la consultation n'est pas realisee");
    if (a.getMontant() <= 0) return refus("montant invalide");
    for (const auto& f : factures)
        if (f.consultation == num) return refus("consultation deja facturee");
    c->ajouterActe(a);
    return true;
}

bool GestionClinique::facturer(int num, const Date& d, double remise) {
    Consultation* c = consultation(num);
    if (!c) return refus("consultation introuvable");
    if (c->getEtat() != Etat::Realisee) return refus("la consultation n'est pas realisee");
    if (remise < 0 || remise > 100) return refus("remise entre 0 et 100 %");
    for (const auto& f : factures)
        if (f.consultation == num) return refus("facture deja emise");
    Facture f;
    f.numero = static_cast<int>(factures.size()) + 1;
    f.consultation = num;
    f.praticien = c->getPraticien();
    f.date = d;
    f.lignes = c->detailMontant();
    f.remise = remise;
    f.total = c->montant() * (1 - remise / 100);
    f.paye = 0;
    factures.push_back(f);
    cout << "  Facture " << f.numero << " emise : " << dh(f.total) << "\n";
    return true;
}
bool GestionClinique::payer(int num, double m) {
    Facture* f = facture(num);
    if (!f) return refus("facture introuvable");
    if (m <= 0) return refus("montant invalide");
    if (m > f->solde() + 0.001) return refus("montant superieur au solde (" + dh(f->solde()) + ")");
    f->paye += m;
    cout << "  Paiement accepte, reste du : " << dh(f->solde()) << "\n";
    return true;
}
void GestionClinique::afficherFacture(int num) {
    Facture* f = facture(num);
    if (!f) { refus("facture introuvable"); return; }
    cout << "  --- Facture " << f->numero << " du " << texte(f->date)
         << " (consultation " << f->consultation << ") ---\n";
    for (const auto& l : f->lignes) cout << "    " << l.first << " : " << dh(l.second) << "\n";
    cout << "    Remise : " << f->remise << " %\n    Total : " << dh(f->total)
         << " | Paye : " << dh(f->paye) << " | Solde : " << dh(f->solde()) << "\n";
}

void GestionClinique::dossierPatient(int id) {
    Patient* p = patient(id);
    if (!p) { refus("patient introuvable"); return; }
    cout << "  Patient " << id << " : " << p->getNom() << " | " << p->getTelephone()
         << " | " << p->getAdresse() << "\n  Historique :\n";
    for (const auto& c : consultations)
        if (c->getPatient() == id) c->afficher();
}
void GestionClinique::fichePraticien(int id) {
    Praticien* p = praticien(id);
    if (!p) { refus("praticien introuvable"); return; }
    cout << "  Praticien " << id << " : " << p->getNom() << " | " << p->getSpecialite()
         << " | " << heure(p->getDebut()) << "-" << heure(p->getFin()) << "\n";
    planning(id);
}
void GestionClinique::rechercher(int num) {
    Consultation* c = consultation(num);
    if (!c) { refus("consultation introuvable"); return; }
    c->afficher();
    for (const auto& l : c->detailMontant())
        cout << "      " << l.first << " : " << dh(l.second) << "\n";
}
void GestionClinique::comparer(int n1, int n2) {
    Consultation* a = consultation(n1);
    Consultation* b = consultation(n2);
    if (!a || !b) { refus("consultation introuvable"); return; }
    rechercher(n1);
    rechercher(n2);
    cout << "  Ecart (" << n1 << " - " << n2 << ") : " << dh(a->montant() - b->montant()) << "\n";
}
void GestionClinique::planning(int prat) {
    vector<const Consultation*> liste;
    for (const auto& c : consultations)
        if (prat == 0 || c->getPraticien() == prat) liste.push_back(c.get());
    sort(liste.begin(), liste.end(), [](const Consultation* x, const Consultation* y) {
        if (cle(x->getDate()) != cle(y->getDate())) return cle(x->getDate()) < cle(y->getDate());
        return x->getDebut() < y->getDebut();
    });
    if (liste.empty()) cout << "  Aucun rendez-vous.\n";
    for (const Consultation* c : liste) c->afficher();
}
void GestionClinique::rendezVousManques() const {
    bool trouve = false;
    for (const auto& c : consultations)
        if (c->getEtat() == Etat::Absence) { c->afficher(); trouve = true; }
    if (!trouve) cout << "  Aucune absence.\n";
}
void GestionClinique::recettes() {
    // recettes = montants reellement encaisses
    map<string, double> parPraticien, parSpecialite;
    for (const auto& f : factures) {
        Praticien* p = praticien(f.praticien);
        parPraticien[p->getNom()] += f.paye;
        parSpecialite[p->getSpecialite()] += f.paye;
    }
    cout << "  Recettes par praticien :\n";
    for (const auto& r : parPraticien) cout << "    " << r.first << " : " << dh(r.second) << "\n";
    cout << "  Recettes par specialite :\n";
    for (const auto& r : parSpecialite) cout << "    " << r.first << " : " << dh(r.second) << "\n";
}
