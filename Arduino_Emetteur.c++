const int NB_DOIGTS = 4;
const int PAS_DE_CAPTEUR = -1;

const int PIN_CAPTEUR_FLEXION[NB_DOIGTS] = {A0, A1, A2, A3};
const int PIN_CAPTEUR_ABDUCTION[NB_DOIGTS] = {A4, A5, PAS_DE_CAPTEUR, PAS_DE_CAPTEUR};

int flexionCapteurTendu[NB_DOIGTS] = {300, 300, 300, 300};
int flexionCapteurPlie[NB_DOIGTS] = {700, 700, 700, 700};
int abductionCapteurMin[NB_DOIGTS] = {400, 400, 0, 1};
int abductionCapteurMax[NB_DOIGTS] = {600, 600, 1, 2};

const int FLEXION_MAX_DEG = 60;
const int ABDUCTION_MAX_DEG = 20;
const int SENS_FLEXION = 1;
const int SENS_ABDUCTION = 1;

const int NEUTRE_GAUCHE = 90;
const int NEUTRE_DROIT = 90;
const int ANGLE_MIN_SERVO = 20;
const int ANGLE_MAX_SERVO = 160;

void setup() {
  Serial.begin(9600);
}

void loop() {
  for (int doigt = 0; doigt < NB_DOIGTS; doigt++) {
    int mesureFlexion = analogRead(PIN_CAPTEUR_FLEXION[doigt]);
    int angleFlexion = 0;

    if (mesureFlexion > 0) {
      angleFlexion = map(mesureFlexion, flexionCapteurTendu[doigt], flexionCapteurPlie[doigt], 0, FLEXION_MAX_DEG);
      angleFlexion = constrain(angleFlexion, 0, FLEXION_MAX_DEG) * SENS_FLEXION;
    }

    int angleAbduction = 0;
    if (PIN_CAPTEUR_ABDUCTION[doigt] != PAS_DE_CAPTEUR) {
      int mesureAbduction = analogRead(PIN_CAPTEUR_ABDUCTION[doigt]);
      if (mesureAbduction > 0) {
        angleAbduction = map(mesureAbduction, abductionCapteurMin[doigt], abductionCapteurMax[doigt], -ABDUCTION_MAX_DEG, ABDUCTION_MAX_DEG);
        angleAbduction = constrain(angleAbduction, -ABDUCTION_MAX_DEG, ABDUCTION_MAX_DEG) * SENS_ABDUCTION;
      }
    }

    int consigneGauche = constrain(NEUTRE_GAUCHE + angleFlexion + angleAbduction, ANGLE_MIN_SERVO, ANGLE_MAX_SERVO);
    int consigneDroit = constrain(NEUTRE_DROIT - angleFlexion + angleAbduction, ANGLE_MIN_SERVO, ANGLE_MAX_SERVO);

    Serial.print(consigneGauche);
    Serial.print(" ");
    Serial.print(consigneDroit);
    Serial.print(" ");
  }
  Serial.println();
  delay(10);
}
