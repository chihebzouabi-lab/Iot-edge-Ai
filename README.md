Développement d’un système embarqué connecté

Stage ingénieur — Actia Power Lab (ENIT)

Ce dépôt contient l’ensemble des travaux réalisés dans le cadre de mon stage ingénieur.
L’objectif du projet est de développer un système embarqué connecté basé sur la carte CY8CPROTO-062S3-4343W permettant :

La surveillance des paramètres électriques (courant et tension)

Le contrôle d’actionneurs (ex. moteurs)

L’intégration d’une communication MQTT via Wi-Fi

La gestion multitâche avec FreeRTOS

📁 Structure du dépôt
Stage_Actia/
│
├── 1_Exemples_Périphériques/
│   ├── ADC_Example/           → Exemple d'acquisition analogique-numérique
│   ├── PWM_Control/           → Commande d’un moteur via PWM
│   ├── UART_Communication/    → Transmission série UART
│   ├── WiFi_Connect/          → Exemple de connexion au Wi-Fi
│   └── MQTT_Demo/             → Démonstration basique MQTT
│
└── 2_Projet_Stage/
    ├── main.c
    ├── subscriber_task.c
    ├── publisher_task.c
    ├── current_voltage_task.c
    ├── motor_control_task.c
    ├── mqtt_task.c
    ├── wifi_connect.c
    ├── mqtt_client_config.h
    ├── Makefile
    ├── *.mtb / *.lib
    └── README.md  ← **(ce fichier)**

🔧 Matériel requis

Carte CY8CPROTO-062S3-4343W (PSoC™ 6 Wi-Fi BT Pioneer Kit)

PC avec ModusToolbox 3.0+ installé

Accès Internet pour la première compilation (téléchargement des dépendances)

🛠 Étapes pour importer et compiler le projet
1. Ouvrir ModusToolbox IDE

Lancer ModusToolbox 3.0 ou une version ultérieure.

2. Importer le projet

Aller dans : File > Open Project from File System

Sélectionner le dossier :
Stage_Actia/2_Projet_Stage

3. Récupérer les bibliothèques

Dans un terminal, ouvrir le dossier du projet, puis exécuter :

make getlibs

4. Compiler et flasher

Cliquer sur Build Project

Connecter la carte CY8CPROTO-062S3-4343W via USB

Sélectionner Run > Launch on Hardware pour flasher le binaire.

🌐 Configuration MQTT

Les paramètres MQTT se configurent dans :
mqtt_client_config.h

Par défaut :

Broker MQTT : test.mosquitto.org (public)

Topics :

/Courant1 → Valeur du courant

/Tension1 → Valeur de la tension

/Alerte → Publication d’alertes

/Commande_Moteur → Contrôle distant du moteur

📌 Exemples périphériques

Le dossier 1_Exemples_Périphériques contient plusieurs projets permettant de découvrir et tester les périphériques clés de la carte :

ADC : Acquisition de tension/courant

PWM : Commande moteur

UART : Transmission série

Wi-Fi et Bluetooth : Connexion réseau

MQTT : Démonstration simple

👨‍💻 Auteur

Chiheb ZOUABI
Élève ingénieur – ENIT
Stage réalisé au Actia Power Lab, École Nationale d’Ingénieurs de Tunis.