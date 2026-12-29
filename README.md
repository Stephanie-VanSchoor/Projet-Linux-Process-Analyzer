# Linux Security Analyzer

Outil d'analyse de sécurité système pour Linux, écrit en C++17.
Il inspecte `/proc` et le système de fichiers pour produire un
rapport d'alertes classé par gravité (CRIT / WARN / INFO).

## Fonctionnalités

1. Identification : utilisateur, UID, GID, privilèges (ROOT ou non)
2. Inventaire des processus : lecture de `/proc/<pid>/`
3. Propriétaire de chaque processus : via `/etc/passwd`
4. Surveillance mémoire : `VmRSS` de chaque processus
5. Détection de processus suspects :
   - noms connus (miners, netcat, hydra, hashcat...)
   - exécution depuis `/tmp`, `/dev/shm`, `/var/tmp`
   - consommation RAM > 500 MB
   - ROOT exécutant depuis un chemin suspect
6. Vérification des permissions :
   - fichiers sensibles world-writable (`/etc/passwd`, `shadow`, `sudoers`, `sshd_config`)
   - fichiers world-writable dans `/tmp`, `/var/tmp`, `/dev/shm`
   - binaires SETUID non standards
7. Analyse réseau :
   - sockets TCP/TCP6/UDP/UDP6 via `/proc/net/*`
   - mapping socket vers PID via `/proc/<pid>/fd/`
   - ports sensibles en LISTEN (21, 23, 69, 111, 135, 139, 445, 3389)
   - port 4444 (Metasploit) en CRIT
8. Rapport de sécurité :
   - compteurs CRIT / WARN / INFO
   - affichage groupé par gravité
   - code de sortie exploitable en automatisation

## Prérequis

- Linux (testé sur Fedora 40+, devrait marcher sur Debian/Ubuntu/Arch)
- `g++` avec support C++17
- `findutils` (pour le scan SETUID rapide)
- root recommandé pour le module réseau (mapping socket vers PID complet)

## Compilation
bash
g++ -std=c++17 analyse.cpp -o analyse

Utilisation
bash

# Analyse standard (utilisateur normal, module réseau partiel)
./analyse

# Analyse complète (root, tous les modules)
sudo ./analyse

# Rediriger vers un fichier
sudo ./analyse > rapport.txt 2>&1

# En boucle / cron
sudo ./analyse > /var/log/sec-analyzer-$(date +%F).log 2>&1

Code de sortie
Code	Signification
0	Système propre, aucune alerte
1	Avertissements (WARN) présents
2	Au moins une alerte critique (CRIT)
99	Exception interne (bug)

Exemple d'utilisation en cron avec alerte mail :
bash

0 * * * * root /usr/local/bin/analyse || mail -s "Alerte secu" admin@example.com < /tmp/rapport.txt

Sortie type
text

=== LINUX SECURITY ANALYZER ===

Utilisateur : root
PID : 16797
UID : 0
GID : 0
Privileges : ROOT

=== PROCESSUS ACTIFS ===
PID:      1 | Nom: systemd          | User: root       | RAM: 18808 kB
PID:    873 | Nom: clamd            | User: clamscan   | RAM: 972592 kB
PID:   3405 | Nom: firefox          | User: vanschoor  | RAM: 737516 kB
...

Total processus: 250

=== VERIFICATION DES PERMISSIONS ===
Verifications terminees.

=== CONNEXIONS RESEAU ===
TCP LISTEN 127.0.0.1:631 (PID 1234)
TCP LISTEN 0.0.0.0:22 (PID 890)
...
Total connexions: 42

=== RAPPORT DE SECURITE ===
Alertes: 0 CRIT, 5 WARN, 1 INFO

--- AVERTISSEMENTS ---
[WARN] [MEMOIRE] Processus gourmand: clamd (PID 873) = 972592 kB
[WARN] [MEMOIRE] Processus gourmand: firefox (PID 3405) = 737516 kB
...

--- INFORMATIONS ---
[INFO] [PRIVILEGES] Analyse en cours en tant que ROOT

Architecture

Le programme fait une seule passe :

    Parcours /proc : remplit processus et génère alertes processus/mémoire

    Vérifie permissions fichiers : remplit alertes FICHIERS

    Scanne SETUID via find : remplit alertes FICHIERS

    Parse /proc/net/* et mapping inode vers PID : remplit connexions et alertes RESEAU

    Affiche le rapport final groupé par gravité

Toutes les alertes sont accumulées dans std::vector<Alerte> alertes
puis affichées à la fin.
Limites connues

    Faux positifs sur nc, socat (souvent installés légitimement)

    Faux positifs sur RAM > 500 MB (browsers, IDE, JVM, antivirus)

    Pas de baseline : ne compare pas à la veille (à ajouter via un log et diff)

    Pas de signatures (YARA, hash SHA256) : un miner nommé kworker dans /usr/local/bin passe sous le radar

    Pas de conversion IPv6 correcte (affichage hex brut)

    Scan SETUID via find : rapide, mais dépend de findutils

Améliorations possibles

    Export JSON (--json) pour ingestion SIEM

    Baseline : sauvegarde du rapport et diff avec le précédent

    Vérification des hash SHA256 des binaires SETUID contre un référentiel

    Conversion IPv6 correcte

    Support de /sys pour l'analyse matérielle

    Mode --watch (daemon qui surveille en continu)

    Événements inotify sur /etc, /tmp, /dev/shm

Auteur

Projet d'apprentissage : analyse de sécurité système Linux en C++17.
Licence

MIT
text


---

Pour le créer :

bash
> README.md
nano README.md
# coller le contenu ci-dessus
# Ctrl+O, Enter, Ctrl+X



```bash
g++ -std=c++17 analyse.cpp -o analyse
