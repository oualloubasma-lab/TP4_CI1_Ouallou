```mermaid
classDiagram
    class ParcInformatique {
        -vector~unique_ptr~Equipement~~ equipements
        +ajouterEquipement() bool
        +rechercherParId(int) Equipement*
        +rechercherParNumeroSerie(string) Equipement*
        +supprimerEquipement(int) bool
        +afficherInventaire() void
        +afficherParEtat(EtatEquipement) void
        +calculerCoutTotalAcquisition() double
        +calculerCoutTotalMaintenance() double
    }

    class Equipement {
        <<abstract>>
        -int id
        -string numeroSerie
        -string marque
        -string modele
        -int anneeAcquisition
        -double prixAchat
        -EtatEquipement etat
        -static int prochainId
        -static size_t nbEquipementsActifs
        +getCategorie()* string
        +calculerCoutMaintenance()* double
        +afficherInfos() void
        +changerEtat(EtatEquipement) void
    }

    class PosteTravail {
        -string os
        -int ramGo
        -string utilisateur
        +affecterUtilisateur(string) void
    }

    class Serveur {
        -int nbCoeurs
        -double stockageTo
        -bool estVirtualise
    }

    class EquipementReseau {
        -int nbPorts
        -double debitGbps
        -string adresseIP
    }

    ParcInformatique "1" *-- "0..*" Equipement : compose
    Equipement <|-- PosteTravail
    Equipement <|-- Serveur
    Equipement <|-- EquipementReseau
```