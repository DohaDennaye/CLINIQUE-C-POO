#ifndef ACTE_H
#define ACTE_H
#include <string>

enum class Nature { Simple = 1, Technique, Examen };

class Acte {
    std::string code;
    Nature nature;
    std::string detail;   // consommables utilises ou laboratoire
    double montant;
public:
    Acte(std::string code, Nature n, std::string detail, double montant)
        : code(code), nature(n), detail(detail), montant(montant) {}
    std::string getCode() const { return code; }
    double getMontant() const { return montant; }
    std::string getDetail() const { return detail; }
    std::string getNature() const {
        if (nature == Nature::Simple) return "simple";
        if (nature == Nature::Technique) return "technique";
        return "examen";
    }
    void modifierMontant(double m) { montant = m; }
};
#endif
