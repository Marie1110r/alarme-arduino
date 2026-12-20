#include <Keypad.h>  // Bibliothèque pour utiliser le clavier matriciel
#include <Servo.h>   // Bibliothèque pour contrôler le servomoteur

// ========================================
// CONFIGURATION DES COMPOSANTS
// ========================================

// Configuration du capteur ultrason HC-SR04
#define TRIG_PIN 10  // Pin qui envoie le signal ultrason
#define ECHO_PIN 11  // Pin qui reçoit l'écho du signal

// Configuration de la LED
#define LED_JAUNE 13  // Pin de la LED qui indique l'alarme

// Configuration du servomoteur
#define SERVO_PIN 12  // Pin qui contrôle le servomoteur
Servo monServo;       // Création d'un objet Servo pour contrôler le moteur

// ========================================
// CONFIGURATION DU CLAVIER 4x4
// ========================================

const byte ROWS = 4;  // Le clavier a 4 lignes
const byte COLS = 4;  // Le clavier a 4 colonnes

// Définition des touches du clavier (ce qui est écrit sur chaque bouton)
char keys[ROWS][COLS] = {
  {'1','2','3','A'},  // Première ligne du clavier
  {'4','5','6','B'},  // Deuxième ligne du clavier
  {'7','8','9','C'},  // Troisième ligne du clavier
  {'*','0','#','D'}   // Quatrième ligne du clavier
};

// Connexion des LIGNES du clavier aux pins Arduino (de gauche à droite)
byte rowPins[ROWS] = {9, 8, 7, 6};   // L1, L2, L3, L4

// Connexion des COLONNES du clavier aux pins Arduino (de gauche à droite)
byte colPins[COLS] = {5, 4, 3, 2};   // C1, C2, C3, C4

// Création de l'objet clavier avec toutes les informations ci-dessus
Keypad clavier = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ========================================
// VARIABLES DU SYSTÈME
// ========================================

String codeSecret = "1234";      // Le code secret à entrer pour désactiver l'alarme
String codeSaisi = "";           // Le code que l'utilisateur est en train de taper
bool systemeActif = false;       // true = alarme activée, false = alarme désactivée

// ========================================
// FONCTION SETUP (exécutée UNE SEULE FOIS au démarrage)
// ========================================

void setup() {
  Serial.begin(9600);  // Démarre la communication avec l'ordinateur (pour afficher des messages)

  // Initialisation des pins du capteur ultrason
  pinMode(TRIG_PIN, OUTPUT);  // TRIG envoie le signal → OUTPUT
  pinMode(ECHO_PIN, INPUT);   // ECHO reçoit le signal → INPUT
  pinMode(LED_JAUNE, OUTPUT); // LED peut être allumée/éteinte → OUTPUT

  // Initialisation du servomoteur
  monServo.attach(SERVO_PIN);  // Connecte le servomoteur au pin 12
  monServo.write(0);           // Place le servomoteur à 0° (position fermée)

  digitalWrite(LED_JAUNE, LOW);  // Éteint la LED au démarrage

  // Affichage de messages de démarrage dans le moniteur série
  Serial.println("=== Système de sécurité ===");
  Serial.println("Capteur prêt !");
  Serial.println();
}

// ========================================
// FONCTION LOOP (exécutée EN BOUCLE indéfiniment)
// ========================================

void loop() {
  
  // -----------------------------------
  // ÉTAPE 1 : MESURER LA DISTANCE
  // -----------------------------------
  
  long distance = mesurerDistance();  // Appelle la fonction qui calcule la distance

  // Affiche la distance mesurée dans le moniteur série
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // -----------------------------------
  // ÉTAPE 2 : VÉRIFIER SI OBJET ÉLOIGNÉ (> 10 cm)
  // -----------------------------------
  
  if (distance > 10) {
    // Si l'objet s'éloigne ET que le système était actif
    if (systemeActif) {
      Serial.println(">>> Distance > 10 cm - Système réinitialisé <<<");
      digitalWrite(LED_JAUNE, LOW);  // Éteint la LED
      systemeActif = false;          // Désactive le système
      codeSaisi = "";                // Efface le code en cours
    }
  }
  
  // -----------------------------------
  // ÉTAPE 3 : VÉRIFIER SI OBJET PROCHE (≤ 10 cm)
  // -----------------------------------
  
  else if (distance > 0 && distance <= 10 && !systemeActif) {
    // Si un objet est détecté à moins de 10 cm ET le système n'est pas encore actif
    Serial.println(">>> OBJET DÉTECTÉ ! <<<");
    systemeActif = true;               // Active le système d'alarme
    digitalWrite(LED_JAUNE, HIGH);     // Allume la LED jaune
    Serial.println("LED JAUNE ALLUMÉE");
    Serial.println("Entrez le code PIN (1234) puis appuyez sur #");
    codeSaisi = "";                    // Réinitialise le code saisi
  }

  // -----------------------------------
  // ÉTAPE 4 : ATTENDRE LA SAISIE DU CODE
  // -----------------------------------
  
  if (systemeActif) {
    // Si le système est actif, on attend que l'utilisateur tape sur le clavier
    char touche = clavier.getKey();  // Lit la touche pressée (null si aucune)

    if (touche) {  // Si une touche a été pressée
      Serial.print("Touche pressée: ");
      Serial.println(touche);

      // CAS 1 : L'utilisateur appuie sur '#' pour valider le code
      if (touche == '#') {
        verifierCode();  // Appelle la fonction qui vérifie si le code est bon
      }
      
      // CAS 2 : L'utilisateur appuie sur '*' pour effacer le code
      else if (touche == '*') {
        codeSaisi = "";  // Efface tout le code saisi
        Serial.println("Code effacé");
      }
      
      // CAS 3 : L'utilisateur tape un chiffre ou une lettre
      else if (codeSaisi.length() < 4) {  // Limite à 4 caractères maximum
        codeSaisi += touche;  // Ajoute le caractère au code en cours
        Serial.print("Code actuel: ");
        // Affiche des étoiles pour cacher le code (sécurité)
        for(int i = 0; i < codeSaisi.length(); i++) {
          Serial.print("*");
        }
        Serial.println();
      }
    }
  }

  delay(500);  // Attend 500 millisecondes (0.5 seconde) avant de recommencer
}

// ========================================
// FONCTION : Mesurer la distance avec le capteur ultrason
// ========================================

long mesurerDistance() {
  
  // ÉTAPE 1 : Préparer le capteur (le mettre à LOW)
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);  // Attend 2 microsecondes
  
  // ÉTAPE 2 : Envoyer une impulsion ultrason (signal HIGH pendant 10 microsecondes)
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // ÉTAPE 3 : Lire le temps que met l'écho à revenir
  long duree = pulseIn(ECHO_PIN, HIGH);  // Temps en microsecondes

  // ÉTAPE 4 : Calculer la distance en centimètres
  // Formule : distance = (temps × vitesse du son) / 2
  // Vitesse du son = 340 m/s = 0.034 cm/µs
  // On divise par 2 car le son fait un aller-retour
  long distance = duree * 0.034 / 2;

  return distance;  // Renvoie la distance calculée
}

// ========================================
// FONCTION : Vérifier le code saisi
// ========================================

void verifierCode() {
  
  // Affiche le code saisi dans le moniteur série
  Serial.print("Vérification du code: ");
  Serial.println(codeSaisi);

  // -----------------------------------
  // CAS 1 : LE CODE EST CORRECT ✓
  // -----------------------------------
  
  if (codeSaisi == codeSecret) {
    Serial.println("✓ CODE CORRECT !");
    digitalWrite(LED_JAUNE, LOW);  // Éteint la LED (alarme désactivée)
    Serial.println("LED JAUNE ÉTEINTE");

    // ---- OUVERTURE DE LA PORTE ----
    Serial.println(">>> OUVERTURE EN COURS <<<");

    // Fait tourner le servomoteur de 0° à 180° progressivement
    for (int angle = 0; angle <= 180; angle += 5) {  // Augmente de 5° à chaque fois
      monServo.write(angle);  // Positionne le servo à cet angle
      delay(800);             // Attend 800 ms (vitesse de rotation lente)
    }

    Serial.println("Servomoteur à 180°");
    delay(600);  // Maintient la porte ouverte pendant 600 ms

    // ---- FERMETURE DE LA PORTE ----
    
    // Fait revenir le servomoteur de 180° à 0° progressivement
    for (int angle = 180; angle >= 0; angle -= 5) {  // Diminue de 5° à chaque fois
      monServo.write(angle);  // Positionne le servo à cet angle
      delay(800);             // Attend 800 ms
    }

    Serial.println("Servomoteur revenu à 0°");
    Serial.println(">>> FERMETURE TERMINÉE <<<");

    // ---- RÉINITIALISATION DU SYSTÈME ----
    systemeActif = false;  // Désactive le système
    codeSaisi = "";        // Efface le code
    Serial.println("Système réinitialisé");
    Serial.println();
  }
  
  // -----------------------------------
  // CAS 2 : LE CODE EST INCORRECT ✗
  // -----------------------------------
  
  else {
    Serial.println("✗ CODE INCORRECT !");
    codeSaisi = "";  // Efface le code incorrect
    Serial.println("LED JAUNE RESTE ALLUMÉE");
    Serial.println("Réessayez...");
    // Le système reste actif, l'utilisateur peut réessayer
  }
}
