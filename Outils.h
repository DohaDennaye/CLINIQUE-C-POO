#ifndef OUTILS_H
#define OUTILS_H
#include <string>

// Date et heure sous forme simple
struct Date { int j = 1, m = 1, a = 2027; };

bool lireDate(const std::string& s, Date& d);     // format JJ/MM/AAAA
bool lireHeure(const std::string& s, int& min);   // format HH:MM
std::string texte(const Date& d);
std::string heure(int minutes);
std::string dh(double montant);
int cle(const Date& d);                           // AAAAMMJJ pour comparer
Date lendemain(Date d);

// Saisie controlee au clavier
std::string saisirTexte(const std::string& msg);
int saisirEntier(const std::string& msg, int mini, int maxi);
double saisirReel(const std::string& msg, double mini, double maxi);
Date saisirDate(const std::string& msg);
int saisirHeure(const std::string& msg);
#endif
