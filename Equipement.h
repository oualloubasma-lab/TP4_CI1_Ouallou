#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <cstddef>
#include <string>

enum class EtatEquipement {
    EN_SERVICE,
    EN_MAINTENANCE,
    HORS_SERVICE
};

std::string etatToString(EtatEquipement etat);

class Equipement {
private:
    static int prochainId;
    static std::size_t nbEquipementsActifs;

    int id;
    std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

protected:
    static void validerNumeroSerie(const std::string& sn);
    static void validerAnnee(int annee);
    static void validerPrix(double prix);

public:
    Equipement(const std::string& numeroSerie,
               const std::string& marque,
               const std::string& modele,
               int anneeAcquisition,
               double prixAchat);

    Equipement(const Equipement& autre);
    Equipement& operator=(const Equipement&) = delete;

    virtual ~Equipement();

    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    static std::size_t getNbEquipementsActifs();

    void setNumeroSerie(const std::string& nouveauSn);
    void setPrixAchat(double nouveauPrix);
    void changerEtat(EtatEquipement nouvelEtat);

    virtual std::string getCategorie() const = 0;
    virtual double calculerCoutMaintenance() const = 0;
    virtual void afficherInfos() const;
};

#endif