# MyTeams

Un projet réseau en C reproduisant les fonctionnalités de base d'un outil de communication collaborative type Microsoft Teams.

## 📡 Fonctionnalités
- **Architecture Client/Serveur**: Communication via sockets TCP.
- **Messagerie**: Envoi de messages privés et de groupe.
- **Gestion d'équipes**: Création de teams, channels et threads.
- **Authentification**: Connexion et déconnexion utilisateurs.
- **Persistance**: Sauvegarde des données serveur.

## 🛠 Stack Technique
- **Langage**: C
- **Réseau**: Sockets TCP, Select
- **Build**: Makefile

## 🚀 Installation

1. Cloner le repo :
\`\`\`bash
git clone https://github.com/JosueNANTHAKUMAR/myteams.git
\`\`\`

2. Compiler le projet :
\`\`\`bash
make
\`\`\`

3. Lancer le serveur :
\`\`\`bash
./myteams_server <port>
\`\`\`

4. Lancer le client :
\`\`\`bash
./myteams_cli <ip> <port>
\`\`\`
