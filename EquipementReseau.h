#ifndef EQUIPEMENT_RESEAU_H
#define EQUIPEMENT_RESEAU_H

#include "Equipement.h"
#include <string>

class EquipementReseau : public Equipement {
private:
    int nbPorts;
    double debitGbps;
    std::string adresseIP;

public:
    EquipementReseau(const std::string& numeroSerie,
                     const std::string& marque,
                     const std::string& modele,
                     int anneeAcquisition,
                     double prixAchat,
                     int nbPorts,
                     double debitGbps,
                     const std::string& adresseIP);

    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};

#endif