import serial
import time

port_emetteur = 'COM3'
port_recepteur = 'COM6'
vitesse = 9600

#ouverture connexions serie
arduino_1 = serial.Serial(port_emetteur, vitesse, timeout=1)
arduino_2 = serial.Serial(port_recepteur, vitesse, timeout=1)

#Pause de 2s => les arduinos redemarrent lors de l'initialisation du port serie
time.sleep(2)
print("Pont série actif. Appuie sur Ctrl+C pour arrêter.")

try:
    while True:
        if arduino_1.in_waiting > 0:
            #Lire la donnee envoyee par l'Arduino 1
            donnee = arduino_1.readline()
            print("Transmis :", donnee.decode('utf-8').strip())

            #On envoie la donnee directement a l'arduino 2
            arduino_2.write(donnee)

except KeyboardInterrupt:
    print("Arrêt du pont.")
finally:
    arduino_1.close()
    arduino_2.close()
