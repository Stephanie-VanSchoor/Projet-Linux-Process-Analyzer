=== LINUX SECURITY ANALYZER ===

Utilisateur : root
PID : 16797
UID : 0
GID : 0
Privileges : ROOT

=== PROCESSUS ACTIFS ===
PID:      1 | Nom: systemd          | User: root       | RAM: 18808 kB
PID:    873 | Nom: clamd            | User: clamscan   | RAM: 972592 kB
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
