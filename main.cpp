#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

int main() {
    ParcInformatique parc;

    try {
        parc.ajouterEquipement(std::make_unique<PosteTravail>(
            "DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000.0, "Ubuntu 24.04 LTS", 64));
        parc.ajouterEquipement(std::make_unique<PosteTravail>(
            "HP-2023-002", "HP", "EliteBook 840", 2023, 11000.0, "Windows 11 Pro", 16));

        parc.ajouterEquipement(std::make_unique<Serveur>(
            "HPE-SRV-104", "HPE", "ProLiant DL380", 2023, 65000.0, 32, 8.0, true));
        parc.ajouterEquipement(std::make_unique<Serveur>(
            "DELL-SRV-201", "Dell", "PowerEdge R750", 2022, 48000.0, 8, 4.0, false));

        parc.ajouterEquipement(std::make_unique<EquipementReseau>(
            "CSCO-SW-09", "Cisco", "Catalyst 9200", 2022, 22000.0, 48, 10.0, "192.168.10.1"));
        parc.ajouterEquipement(std::make_unique<EquipementReseau>(
            "UBNT-AP-03", "Ubiquiti", "UniFi Pro", 2024, 3500.0, 8, 2.5, "192.168.10.2"));
    } catch (const std::exception& e) {
        std::cerr << "Erreur ajout : " << e.what() << "\n";
    }

    try {
        parc.ajouterEquipement(std::make_unique<PosteTravail>(
            "DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000.0, "Linux", 16));
    } catch (const std::exception& e) {
        std::cout << "[OK] Doublon rejete : " << e.what() << "\n";
    }

    if (auto* eq = parc.rechercherParId(1)) {
        if (auto* pc = dynamic_cast<PosteTravail*>(eq)) {
            pc->affecterUtilisateur("M. Ben Abdellah");
        }
    }

    if (auto* srv = parc.rechercherParId(3)) {
        srv->changerEtat(EtatEquipement::EN_MAINTENANCE);
    }
    if (auto* net = parc.rechercherParId(5)) {
        net->changerEtat(EtatEquipement::HORS_SERVICE);
        try {
            net->changerEtat(EtatEquipement::EN_SERVICE);
        } catch (const std::exception& e) {
            std::cout << "[OK] Transition interdite : " << e.what() << "\n";
        }
    }

    parc.afficherInventaire();
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);

    std::cout << "\nNombre total d'equipements actifs en memoire: "
              << Equipement::getNbEquipementsActifs() << "\n"
              << "Cout total d'acquisition du parc : "
              << std::fixed << std::setprecision(2) << parc.calculerCoutTotalAcquisition() << "\n"
              << "Cout annuel global de maintenance : "
              << parc.calculerCoutTotalMaintenance() << "\n";

    if (parc.supprimerEquipement(2)) {
        std::cout << "\nEquipement #2 supprime. Actifs restants: "
                  << Equipement::getNbEquipementsActifs() << "\n";
    }

    return 0;
}