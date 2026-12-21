#include "Equipement.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
std::size_t Equipement::nbEquipementsActifs = 0;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE:     return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE:   return "Hors service";
    }
    return "Inconnu";
}

void Equipement::validerNumeroSerie(const std::string& sn) {
    if (sn.empty()) {
        throw std::invalid_argument("Le numero de serie ne peut pas etre vide.");
    }
}

void Equipement::validerAnnee(int annee) {
    if (annee < 1990) {
        throw std::invalid_argument("Annee d'acquisition invalide (>= 1990 requis).");
    }
}

void Equipement::validerPrix(double prix) {
    if (prix <= 0.0) {
        throw std::invalid_argument("Le prix d'achat doit etre strictement positif.");
    }
}

Equipement::Equipement(const std::string& numeroSerie,
                       const std::string& marque,
                       const std::string& modele,
                       int anneeAcquisition,
                       double prixAchat)
    : id(prochainId++),
      numeroSerie(numeroSerie),
      marque(marque),
      modele(modele),
      anneeAcquisition(anneeAcquisition),
      prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE) {
    validerNumeroSerie(this->numeroSerie);
    validerAnnee(this->anneeAcquisition);
    validerPrix(this->prixAchat);
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++),
      numeroSerie(autre.numeroSerie),
      marque(autre.marque),
      modele(autre.modele),
      anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat),
      etat(autre.etat) {
    ++nbEquipementsActifs;
}

Equipement::~Equipement() {
    if (nbEquipementsActifs > 0) {
        --nbEquipementsActifs;
    }
}

int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
const std::string& Equipement::getMarque() const { return marque; }
const std::string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

std::size_t Equipement::getNbEquipementsActifs() {
    return nbEquipementsActifs;
}

void Equipement::setNumeroSerie(const std::string& nouveauSn) {
    validerNumeroSerie(nouveauSn);
    numeroSerie = nouveauSn;
}

void Equipement::setPrixAchat(double nouveauPrix) {
    validerPrix(nouveauPrix);
    prixAchat = nouveauPrix;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE && nouvelEtat != EtatEquipement::HORS_SERVICE) {
        throw std::logic_error("Equipement HORS_SERVICE : reaffectation interdite.");
    }
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id << "] " << getCategorie()
              << " | SN: " << numeroSerie
              << " | " << marque << " " << modele
              << " (" << anneeAcquisition << ")\n"
              << "Etat: " << etatToString(etat)
              << " | Prix achat: " << std::fixed << std::setprecision(2) << prixAchat
              << " | Maintenance/an: " << calculerCoutMaintenance() << "\n";
}