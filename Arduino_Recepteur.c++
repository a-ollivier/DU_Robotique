#include <Servo.h>

const int nombreValeurs = 8;
int consignes[nombreValeurs] = {90, 90, 90, 90, 90, 90, 90, 90};

const int NB_DOIGTS = 4;

// Broches des servos
const int PIN_SERVO_GAUCHE[NB_DOIGTS] = {2, 4, 6, 8};
const int PIN_SERVO_DROIT[NB_DOIGTS] = {3, 5, 7, 9};

Servo servoGauche[NB_DOIGTS];
Servo servoDroit[NB_DOIGTS];

const int NEUTRE_GAUCHE = 90;
const int NEUTRE_DROIT = 90;

void setup() {
  Serial.begin(9600);

  for (int doigt = 0; doigt < NB_DOIGTS; doigt++) {
    servoGauche[doigt].attach(PIN_SERVO_GAUCHE[doigt]);
    servoDroit[doigt].attach(PIN_SERVO_DROIT[doigt]);

    servoGauche[doigt].write(NEUTRE_GAUCHE);
    servoDroit[doigt].write(NEUTRE_DROIT);
  }
}

void loop() {
  if (Serial.available() > 0) {
    // Lecture du message
    String message = Serial.readStringUntil('\n');
    int debut = 0;
    bool messageValide = true;

    for (int i = 0; i < nombreValeurs; i++) {
      int fin = message.indexOf(' ', debut);

      if (fin == -1) {
        fin = message.length();
      }

      String valeur = message.substring(debut, fin);

      if (valeur.length() == 0) {
        messageValide = false;
        break;
      }

      consignes[i] = valeur.toInt();
      debut = fin + 1;
    }

    // Application des consignes
    if (messageValide) {
      for (int doigt = 0; doigt < NB_DOIGTS; doigt++) {
        servoGauche[doigt].write(constrain(consignes[2 * doigt], 20, 160));
        servoDroit[doigt].write(constrain(consignes[2 * doigt + 1], 20, 160));
      }
    }
  }
}
