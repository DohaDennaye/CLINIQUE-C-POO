#include "Outils.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
using namespace std;

static int joursDuMois(int m, int a) {
    int t[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool bissextile = (a % 4 == 0 && a % 100 != 0) || a % 400 == 0;
    return (m == 2 && bissextile) ? 29 : t[m - 1];
}
bool lireDate(const string& s, Date& d) {
    int j, m, a; char reste;
    if (sscanf(s.c_str(), "%d/%d/%d%c", &j, &m, &a, &reste) != 3) return false;
    if (a < 2000 || a > 2100 || m < 1 || m > 12 || j < 1 || j > joursDuMois(m, a)) return false;
    d.j = j; d.m = m; d.a = a;
    return true;
}
bool lireHeure(const string& s, int& min) {
    int h, mn; char reste;
    if (sscanf(s.c_str(), "%d:%d%c", &h, &mn, &reste) != 2) return false;
    if (h < 0 || h > 23 || mn < 0 || mn > 59) return false;
    min = h * 60 + mn;
    return true;
}
string texte(const Date& d) {
    char b[40]; snprintf(b, sizeof b, "%02d/%02d/%04d", d.j, d.m, d.a); return b;
}
string heure(int minutes) {
    char b[40]; snprintf(b, sizeof b, "%02d:%02d", minutes / 60, minutes % 60); return b;
}
string dh(double v) {
    char b[40]; snprintf(b, sizeof b, "%.2f DH", v); return b;
}
int cle(const Date& d) { return d.a * 10000 + d.m * 100 + d.j; }
Date lendemain(Date d) {
    if (++d.j > joursDuMois(d.m, d.a)) {
        d.j = 1;
        if (++d.m > 12) { d.m = 1; d.a++; }
    }
    return d;
}

string saisirTexte(const string& msg) {
    string s;
    while (true) {
        cout << msg;
        if (!getline(cin, s)) exit(0);
        if (!s.empty()) return s;
        cout << "  Saisie vide.\n";
    }
}
int saisirEntier(const string& msg, int mini, int maxi) {
    while (true) {
        string s = saisirTexte(msg); int v; char reste;
        if (sscanf(s.c_str(), "%d%c", &v, &reste) == 1 && v >= mini && v <= maxi) return v;
        cout << "  Valeur attendue entre " << mini << " et " << maxi << ".\n";
    }
}
double saisirReel(const string& msg, double mini, double maxi) {
    while (true) {
        string s = saisirTexte(msg); double v; char reste;
        if (sscanf(s.c_str(), "%lf%c", &v, &reste) == 1 && v >= mini && v <= maxi) return v;
        cout << "  Montant invalide.\n";
    }
}
Date saisirDate(const string& msg) {
    Date d;
    while (!lireDate(saisirTexte(msg + " (JJ/MM/AAAA) : "), d)) cout << "  Date invalide.\n";
    return d;
}
int saisirHeure(const string& msg) {
    int m;
    while (!lireHeure(saisirTexte(msg + " (HH:MM) : "), m)) cout << "  Heure invalide.\n";
    return m;
}
