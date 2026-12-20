# Alarme Arduino à code

Système de sécurité sur Arduino : un capteur ultrason détecte une présence, une LED signale l'alerte, et seul le bon code saisi sur un clavier 4x4 ouvre la « porte » (un servomoteur).

Créé le 10/12/2025.

## Fonctionnement

1. Le capteur ultrason HC-SR04 mesure la distance en continu.
2. Si un objet passe à moins de 10 cm, le système s'active et la LED jaune s'allume.
3. L'utilisateur tape un code à 4 caractères sur le clavier : `#` pour valider, `*` pour effacer. Le code est masqué par des étoiles dans le moniteur série.
4. Code correct : la LED s'éteint, le servomoteur tourne de 0 à 180° (ouverture) puis revient à 0° (fermeture).
5. Code incorrect : la LED reste allumée et l'utilisateur peut réessayer.

## Matériel

| Composant | Broches |
|---|---|
| Capteur ultrason HC-SR04 | TRIG 10, ECHO 11 |
| LED jaune | 13 |
| Servomoteur | 12 |
| Clavier matriciel 4x4 | lignes 9, 8, 7, 6 ; colonnes 5, 4, 3, 2 |

## Lancer le projet

1. Ouvrir `Alarme_Arduino/Alarme_Arduino.ino` dans l'IDE Arduino.
2. Installer la bibliothèque **Keypad** (Mark Stanley, Alexander Brevig) depuis le gestionnaire de bibliothèques. `Servo` est fournie avec l'IDE.
3. Téléverser sur la carte, puis ouvrir le moniteur série à 9600 bauds.

## Pistes d'amélioration

- Le code secret est écrit en dur dans le programme : il pourrait être stocké en EEPROM et modifiable.
- Ajouter un blocage temporaire après plusieurs codes faux (protection contre la force brute).
