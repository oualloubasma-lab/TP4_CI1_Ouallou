#include "EquipementReseau.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& numeroSerie,
                                 const std::string& marque,
                                 const std::string& modele,
                                 int anneeAcquisition,
                                 double prixAchat,
                                 int nbPorts,
                                 double debitGbps,
                                 const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbPorts(nbPorts),
      debitGbps(debitGbps),
      adresseIP(adresseIP) {
    if (nbPorts <= 0 || debitGbps <= 0.0 || adresseIP.empty()) {
        throw std::invalid_argument("Parametres equipement reseau invalides.");
    }
}

std::string EquipementReseau::getCategorie() const {
    return "Equipement reseau";
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    double cout = 0.07 * getPrixAchat();
    if (debitGbps >= 10.0) {
        cout += 5.0 * static_cast<double>(nbPorts);
    }
    return cout;
}

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: Ports=" << nbPorts
              << " | Debit=" << std::fixed << std::setprecision(1) << debitGbps << " Gbps"
              << " | IP Admin " << adresseIP << "\n";
}