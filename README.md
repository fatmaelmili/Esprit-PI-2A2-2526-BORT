# Projet : Bort (Smart fishing port)

## Description

Ce projet est une application desktop développée en C++ avec Qt Creator permettant la gestion d’un port de pêche intelligent.  
L’application inclut la gestion des zones de pêche, des utilisateurs, ainsi que des données liées aux stocks et clients.  
Le système permet d’effectuer des opérations CRUD (création, lecture, mise à jour et suppression) sur les différentes entités.  
Une base de données Oracle est utilisée pour stocker les informations de manière persistante.  
Le projet s’inscrit dans une logique de digitalisation et de supervision d’un port moderne.  
Une interface graphique intuitive a été conçue pour faciliter l’utilisation.

## Technologies utilisées

Frontend (UI) : Qt (Qt Widgets, Qt Designer)  
Backend : C++ (Qt Framework)  
Base de données : Oracle SQL Developer  
Autres : QSS (style personnalisé), Git/GitHub

## Prérequis

- Qt
- Compilateur C++ (MinGW)
- Oracle SQL Developer / Oracle Database
- Git
  -QSS

## Installation

```bash
git clone https://github.com/fatmaelmili/Esprit-PI-2A2-2526-BORT.git
cd ton-projet
```

Ouvrir le projet avec Qt Creator :

- File → Open File or Project → sélectionner le fichier `.pro`

## Lancement

Dans Qt Creator :

- Cliquer sur Run (▶)

Ou en ligne de commande :

```bash
cmake
make
./NomDuProjet
```

## Variables d'environnement

Configurer la connexion à la base de données :

DB_HOST=localhost  
DB_NAME=le_nom_de_votre_base
DB_USER=votre_nom
DB_PASSWORD=votre_password

## Démo

Vidéo : https://www.youtube.com/watch?v=Ps3Ip5llBog
