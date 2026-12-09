#include <Servo.h>

const int NB_DOIGTS = 4;        // 0 = pouce, 1 = index, 2 = majeur, 3 = annulaire
const int PAS_DE_CAPTEUR = -1;  // pour les doigts sans capteur d'abduction

//  CÂBLAGE : récapitulatif des broches
//
//  Doigt (indice)    Flex flexion  Flex abduction  Servo gauche  Servo droit
//  Pouce      (0)        A0             A4             D2            D3
//  Index      (1)        A1             A5             D4            D5
//  Majeur     (2)        A2          (aucun)           D6            D7
//  Annulaire  (3)        A3          (aucun)           D8            D9
//
//  Chaque flex sensor est monté en pont diviseur de tension :
//  5V - [flex sensor] - point milieu - (vers la broche A_) - [10 kOhm] - GND

//Broches des capteurs flex
const int PIN_CAPTEUR_FLEXION[NB_DOIGTS] = {
  A0,   // doigt 0 : flex sensor de FLEXION du POUCE
  A1,   // doigt 1 : flex sensor de FLEXION de l'INDEX
  A2,   // doigt 2 : flex sensor de FLEXION du MAJEUR
  A3    // doigt 3 : flex sensor de FLEXION de l'ANNULAIRE
};

const int PIN_CAPTEUR_ABDUCTION[NB_DOIGTS] = {
  A4,               // POUCE : flex sensor d'ABDUCTION
  A5,               // INDEX : flex sensor d'ABDUCTION
  PAS_DE_CAPTEUR,   //Pas de capteur majeur & annulaire
  PAS_DE_CAPTEUR    
};

//Broches des servos
const int PIN_SERVO_GAUCHE[NB_DOIGTS] = {
  2,    // POUCE     : servo GAUCHE (signal sur D2)
  4,    // INDEX     : servo GAUCHE (signal sur D4)
  6,    // MAJEUR    : servo GAUCHE (signal sur D6)
  8     // ANNULAIRE : servo GAUCHE (signal sur D8)
};

const int PIN_SERVO_DROIT[NB_DOIGTS] = {
  3,    // POUCE     : servo DROIT (signal sur D3)
  5,    // INDEX     : servo DROIT (signal sur D5)
  7,    // MAJEUR    : servo DROIT (signal sur D7)
  9     // ANNULAIRE : servo DROIT (signal sur D9)
};

Servo servoGauche[NB_DOIGTS];
Servo servoDroit[NB_DOIGTS];

//Calibration des capteurs (valeurs lues de 0 à 1023)
// Ordre des cases dans chaque tableau : {pouce, index, majeur, annulaire}
int flexionCapteurTendu[NB_DOIGTS] = {300, 300, 300, 300};  // valeur de chaque capteur doigt tendu
int flexionCapteurPlie[NB_DOIGTS]  = {700, 700, 700, 700};  // valeur de chaque capteur doigt plié

int abductionCapteurMin[NB_DOIGTS] = {400, 400, 0, 1};      // {pouce, index, -, -} écartement minimal
int abductionCapteurMax[NB_DOIGTS] = {600, 600, 1, 2};      // {pouce, index, -, -} écartement maximal
// (0/1 et 1/2 pour majeur et annulaire : valeurs distinctes pour éviter une division par zéro,
//  ces valeurs ne sont jamais utilisées car ces doigts n'ont pas de capteur d'abduction)

//Amplitudes de mouvement (degrés de palonnier)
const int FLEXION_MAX_DEG    = 60;   // flexion : de 0 à 60°
const int ABDUCTION_MAX_DEG  = 20;   // abduction : de -20 à +20°

//Sens de rotation (+1 ou -1, à inverser si le doigt va à l'envers)
const int SENS_FLEXION    = 1;
const int SENS_ABDUCTION  = 1;

//Position neutre et limites de sécurité des servos
const int NEUTRE_GAUCHE = 90;
const int NEUTRE_DROIT  = 90;
const int ANGLE_MIN_SERVO = 20;
const int ANGLE_MAX_SERVO = 160;

void setup() {
  for (int doigt = 0; doigt < NB_DOIGTS; doigt++) {
    servoGauche[doigt].attach(PIN_SERVO_GAUCHE[doigt]);
    servoDroit[doigt].attach(PIN_SERVO_DROIT[doigt]);

    // Au démarrage : doigt tendu et centré
    servoGauche[doigt].write(NEUTRE_GAUCHE);
    servoDroit[doigt].write(NEUTRE_DROIT);
  }
}

void loop() {
  for (int doigt = 0; doigt < NB_DOIGTS; doigt++) {

    // 1. Angle de flexion voulu (0° à 60°)
    //    lu sur A0 (pouce), A1 (index), A2 (majeur) ou A3 (annulaire)
    int mesureFlexion = analogRead(PIN_CAPTEUR_FLEXION[doigt]);
    int angleFlexion = map(mesureFlexion,flexionCapteurTendu[doigt], flexionCapteurPlie[doigt], 0, FLEXION_MAX_DEG);
    angleFlexion = constrain(angleFlexion, 0, FLEXION_MAX_DEG) * SENS_FLEXION;

    // 2. Angle d'abduction voulu (-20° à +20°)
    //    lu sur A4 (pouce) ou A5 (index) ; ignoré pour majeur et annulaire
    int angleAbduction = 0;
    if (PIN_CAPTEUR_ABDUCTION[doigt] != PAS_DE_CAPTEUR) {
      int mesureAbduction = analogRead(PIN_CAPTEUR_ABDUCTION[doigt]);
      angleAbduction = map(mesureAbduction, abductionCapteurMin[doigt], abductionCapteurMax[doigt], -ABDUCTION_MAX_DEG, ABDUCTION_MAX_DEG);
      angleAbduction = constrain(angleAbduction, -ABDUCTION_MAX_DEG, ABDUCTION_MAX_DEG) * SENS_ABDUCTION;
    }

    // 3. Mixage : angle à envoyer à chaque servo (montés en miroir)
    int consigneGauche = NEUTRE_GAUCHE + angleFlexion + angleAbduction;
    int consigneDroit  = NEUTRE_DROIT  - angleFlexion + angleAbduction;

    // 4. Limites de sécurité
    consigneGauche = constrain(consigneGauche, ANGLE_MIN_SERVO, ANGLE_MAX_SERVO);
    consigneDroit  = constrain(consigneDroit,  ANGLE_MIN_SERVO, ANGLE_MAX_SERVO);

    // 5. Envoi aux servos
    servoGauche[doigt].write(consigneGauche);
    servoDroit[doigt].write(consigneDroit);
  }
  delay(10);
}