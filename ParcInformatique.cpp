#include "ParcInformatique.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> eq) {
    if (!eq) {
        throw std::invalid_argument("Pointeur d'equipement nul.");
    }
    if (rechercherParNumeroSerie(eq->getNumeroSerie()) != nullptr) {
        throw std::runtime_error("Doublon de numero de serie : " + eq->getNumeroSerie());
    }
    equipements.push_back(std::move(eq));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& eq : equipements) {
        if (eq->getId() == id) {
            return eq.get();
        }
    }
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& eq : equipements) {
        if (eq->getNumeroSerie() == sn) {
            return eq.get();
        }
    }
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    auto it = std::find_if(equipements.begin(), equipements.end(),
                           [id](const std::unique_ptr<Equipement>& eq) {
                               return eq->getId() == id;
                           });
    if (it == equipements.end()) {
        return false;
    }
    equipements.erase(it);
    return true;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "\n=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    for (const auto& eq : equipements) {
        eq->afficherInfos();
        std::cout << "----------------------------------------\n";
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "\n=== EQUIPEMENTS (" << etatToString(etat) << ") ===\n";
    for (const auto& eq : equipements) {
        if (eq->getEtat() == etat) {
            eq->afficherInfos();
        }
    }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& eq : equipements) {
        total += eq->getPrixAchat();
    }
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& eq : equipements) {
        total += eq->calculerCoutMaintenance();
    }
    return total;
}