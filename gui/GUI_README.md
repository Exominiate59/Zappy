# Zappy | Client graphique (GUI)

Client graphique qui observe en temps réel le monde du serveur Zappy.
Écrit en **C++17 / SFML**, il se connecte au serveur en **TCP** et s'authentifie
avec la commande `GRAPHIC`.

## Compilation & lancement

```bash
make
./zappy_gui -p <port> -h <machine>
```

| Option | Description |
|--------|-------------|
| `-p`   | port du serveur |
| `-h`   | hôte du serveur (ex. `localhost`) |

## Contrôles

| Action | Entrée |
|--------|--------|
| Déplacer la caméra | `Z` / `Q` / `S` / `D` |
| Zoom avant / arrière | flèches `Haut` / `Bas` |
| Réinitialiser la caméra | bouton « Reset camera » |
| Sélectionner une case (popup d'info) | clic gauche sur la map |
| Replier / déplier un panneau | clic sur l'en-tête `[-]` / `[+]` |
| Envoyer une commande au serveur | la taper dans le **terminal** ayant lancé le GUI |

## Commandes envoyables au serveur

Tapées dans le terminal, validées avant envoi (`CommandValidator`) puis transmises
au serveur par le `ConsoleCommandHandler` :

| Commande | Effet |
|----------|-------|
| `sst T` | change la fréquence du jeu (`T` entre 2 et 10000) |
| `sgt` | demande la fréquence actuelle |
| `ppo #n` / `plv #n` / `pin #n` | position / niveau / inventaire d'un joueur |

Une commande inconnue ou mal formée n'est **pas** envoyée (message d'erreur affiché).

## Architecture

Flux de données :

```
Serveur ──TCP──> Network ──> Parser ──> GameState ──> Views ──> écran
                                                         
```

- **Network** — connexion TCP, handshake `GRAPHIC`, envoi/réception (possède le socket).
- **Parser** — interprète les messages du protocole et remplit le `GameState`.
- **GameState** — état du monde (map, joueurs, œufs, inventaires, effets…).
- **Console** / **CommandValidator** / **ConsoleCommandHandler** — lecture non bloquante du terminal, validation et envoi de requêtes ciblées au serveur.
- **Camera** — déplacement, zoom, redimensionnement de la fenêtre.
- **Views** — une classe par élément à dessiner.

### Vues

| Classe | Rôle |
|--------|------|
| `Map` | carte 2D + ressources des cases |
| `PlayerRenderer` | joueurs (position, orientation, niveau, couleur d'équipe) |
| `Eggs` | œufs + animation d'éclosion |
| `Team` | panneau équipes + inventaire cumulé |
| `MapInfo` | infos générales (taille, joueurs, œufs, équipes) |
| `Legend` | légende des ressources + totaux |
| `InventoryView` | rendu d'un inventaire en icônes |
| `SidePanel` | panneau latéral à sections repliables |
| `TileInfo` | popup d'info au clic sur une case |
| `Timer` / `Frequency` | temps écoulé / fréquence |
| `MessagesView` | broadcasts des joueurs + messages serveur |
| `IncantationView` | cercle d'incantation animé |
| `ExpulsionView` | onde de choc d'expulsion |
| `Death` | animation de mort d'un joueur (croix rouge) |

## Protocole géré (serveur → GUI)

Commandes actuellement parsées :

```
msz  bct  tna  pnw  ppo  plv  pin  pex  pbc  pic  pie  pfk
pdr  pgt  pdi  enw  ebo  edi  sgt  sst  seg  smg
```

## Fonctionnalités

- Carte 2D avec ressources affichées par case, mises à jour en direct (`pgt`/`pdr`).
- Joueurs : orientation, niveau, couleur d'équipe, badge si plusieurs sur une case.
- Inventaire d'équipe et inventaire individuel d'un joueur.
- Panneau latéral repliable (Teams / Map / Resources).
- Zone de messages (broadcasts + messages serveur).
- Animations : incantation, expulsion, ponte / éclosion d'œuf, mort.
- Changement de la vitesse du jeu en direct (`sst`).
