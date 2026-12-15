#include <AccelStepper.h>

// LDRs (quadrantes)
const int LDR_SD = A0;  // Superior-Direito
const int LDR_SE = A1;  // Superior-Esquerdo
const int LDR_ID = A2;  // Inferior-Direito
const int LDR_IE = A3;  // Inferior-Esquerdo

// Elevação: dois motores nos mesmos pinos
AccelStepper motorElev(AccelStepper::HALF4WIRE, 8, 10, 9, 11);
// Azimute: um motor
AccelStepper motorAz(AccelStepper::HALF4WIRE, 4, 6, 5, 7);

const int TOLERANCIA = 40;
const int PASSOS = 30;
const int DIR_ELEV = 1;   // troque para -1 se a elevação for pro lado errado
const int DIR_AZ   = 1;   // troque para -1 se o azimute for pro lado errado

unsigned long ultimaLeitura = 0;
unsigned long ultimoPrint = 0;

void setup() {
  motorElev.setMaxSpeed(1000);
  motorElev.setAcceleration(200);
  motorAz.setMaxSpeed(1000);
  motorAz.setAcceleration(200);
  Serial.begin(9600);
}

void loop() {
  if (millis() - ultimaLeitura >= 50) {
    ultimaLeitura = millis();

    int sd = analogRead(LDR_SD);
    int se = analogRead(LDR_SE);
    int id = analogRead(LDR_ID);
    int ie = analogRead(LDR_IE);

    int difVert  = (sd + se) - (id + ie);   // cima - baixo
    int difHoriz = (sd + id) - (se + ie);   // direita - esquerda

    if (abs(difVert) > TOLERANCIA) {
      motorElev.move(difVert > 0 ? PASSOS * DIR_ELEV : -PASSOS * DIR_ELEV);
    }
    if (abs(difHoriz) > TOLERANCIA) {
      motorAz.move(difHoriz > 0 ? PASSOS * DIR_AZ : -PASSOS * DIR_AZ);
    }

    if (millis() - ultimoPrint >= 500) {
      ultimoPrint = millis();

      Serial.print("SD: "); Serial.print(sd);
      Serial.print(" | SE: "); Serial.print(se);
      Serial.print(" | ID: "); Serial.print(id);
      Serial.print(" | IE: "); Serial.println(ie);

      Serial.print("Cima: "); Serial.print(sd + se);
      Serial.print(" | Baixo: "); Serial.print(id + ie);
      Serial.print(" | Direita: "); Serial.print(sd + id);
      Serial.print(" | Esquerda: "); Serial.println(se + ie);

      Serial.print("Vert (cima-baixo): "); Serial.print(difVert);
      Serial.print(" | Horiz (dir-esq): "); Serial.println(difHoriz);
      Serial.println("--------------------");
    }
  }

  motorElev.run();
  motorAz.run();
}