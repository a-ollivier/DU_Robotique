//const int nombreValeurs = 8;
//int valeurs[nombreValeurs] = {12, 45, 78, 23, 56, 89, 34, 67};

const int NB_DOIGTS = 4;
const int PAS_DE_CAPTEUR = -1;

// Capteurs de flexion et d'abduction
const int PIN_CAPTEUR_FLEXION[NB_DOIGTS] = {A0, A1, A2, A3};
const int PIN_CAPTEUR_ABDUCTION[NB_DOIGTS] = {A4, A5, PAS_DE_CAPTEUR, PAS_DE_CAPTEUR};

// Calibration : {pouce, index, majeur, annulaire}
int flexionCapteurTendu[NB_DOIGTS] = {300, 300, 300, 300};
int flexionCapteurPlie[NB_DOIGTS] = {700, 700, 700, 700};
int abductionCapteurMin[NB_DOIGTS] = {400, 400, 0, 1};
int abductionCapteurMax[NB_DOIGTS] = {600, 600, 1, 2};

// Amplitudes de mouvement
const int FLEXION_MAX_DEG = 60;
const int ABDUCTION_MAX_DEG = 20;

// Sens de rotation
const int SENS_FLEXION = 1;
const int SENS_ABDUCTION = 1;

// Positions et limites des servos
const int NEUTRE_GAUCHE = 90;
const int NEUTRE_DROIT = 90;
const int ANGLE_MIN_SERVO = 20;
const int ANGLE_MAX_SERVO = 160;

void setup() {
  Serial.begin(9600);
}

void loop() {

  for (int doigt = 0; doigt < NB_DOIGTS; doigt++) {

    // Calcul de la flexion
    int mesureFlexion = analogRead(PIN_CAPTEUR_FLEXION[doigt]);
    int angleFlexion = map(mesureFlexion, flexionCapteurTendu[doigt], flexionCapteurPlie[doigt], 0, FLEXION_MAX_DEG);
    angleFlexion = constrain(angleFlexion, 0, FLEXION_MAX_DEG) * SENS_FLEXION;

    // Calcul de l'abduction
    int angleAbduction = 0;
    if (PIN_CAPTEUR_ABDUCTION[doigt] != PAS_DE_CAPTEUR) {
      int mesureAbduction = analogRead(PIN_CAPTEUR_ABDUCTION[doigt]);
      angleAbduction = map(mesureAbduction, abductionCapteurMin[doigt], abductionCapteurMax[doigt], -ABDUCTION_MAX_DEG, ABDUCTION_MAX_DEG);
      angleAbduction = constrain(angleAbduction, -ABDUCTION_MAX_DEG, ABDUCTION_MAX_DEG) * SENS_ABDUCTION;
    }

    // Commande des deux servos
    int consigneGauche = NEUTRE_GAUCHE + angleFlexion + angleAbduction;
    int consigneDroit = NEUTRE_DROIT - angleFlexion + angleAbduction;

    // Limitation des angles
    consigneGauche = constrain(consigneGauche, ANGLE_MIN_SERVO, ANGLE_MAX_SERVO);
    consigneDroit = constrain(consigneDroit, ANGLE_MIN_SERVO, ANGLE_MAX_SERVO);

    //Construction et envoi du message
    //Format "12 34 56 78"
    Serial.print(consigneGauche);
    Serial.print(" ");
    Serial.print(consigneDroit);
    Serial.print(" ");
  }
  //Fin message
  Serial.println("");
  delay(10);
}
