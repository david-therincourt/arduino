/*
  C27 - TP1 - Transmission numérique en bande de base
  Codage NRZ 4-aire - Arduino Giga R1 WiFi

  Codage NRZ 4-aire : 4 symboles, 2 bits par symbole (code de Gray)
    00 -> -A
    01 -> -A/3
    11 -> +A/3
    10 -> +A

  Message binaire : séquence pseudo-aléatoire PRBS9 (polynôme x^9 + x^5 + 1),
  période de 511 bits (5,11 s).

  Sorties :
    DAC0 (A12) : s+(t)
    DAC1 (A13) : s-(t)
    D8         : synchronisation, à l'état haut pendant le premier symbole
                 de chaque séquence

  L'AD620 fait la différence s(t) = G.(s+(t) - s-(t)).
*/

// ---------------- Paramètres ----------------
const uint32_t TS_US  = 10000;  // Durée d'un symbole Ts = 10 ms -> R = 100 Bd
const uint16_t A      = 2400;   // Amplitude différentielle (12 bits) : 2400/4095 x 3,3 V = 1,93 V
const uint16_t MILIEU = 2048;   // Mode commun des DAC (12 bits)
const uint16_t N_SYMB = 511;    // Nombre de symboles par séquence
const uint16_t GRAINE = 0x16C;  // État initial du registre PRBS9 (non nul)

const uint8_t PIN_SYNC = 8;

// ---------------- Variables ----------------
uint16_t lfsr = GRAINE;      // Registre à décalage PRBS9
uint16_t numSymbole = 0;     // Rang du symbole dans la séquence
uint32_t tProchain;          // Instant du prochain symbole (µs)

// ---------------- Fonctions ----------------

// Bit suivant de la séquence PRBS9
uint8_t bitSuivant() {
  uint8_t b = ((lfsr >> 8) ^ (lfsr >> 4)) & 1;
  lfsr = ((lfsr << 1) | b) & 0x1FF;
  return b;
}

// Écriture du niveau différentiel v (-A <= v <= +A) sur les deux DAC
void ecrireNiveau(int16_t v) {
  analogWrite(A12, MILIEU + v / 2);   // s+
  analogWrite(A13, MILIEU - v / 2);   // s-
}

// ---------------- Programme ----------------

void setup() {
  pinMode(PIN_SYNC, OUTPUT);
  analogWriteResolution(12);
  ecrireNiveau(0);
  tProchain = micros();
}

void loop() {
  if ((int32_t)(micros() - tProchain) >= 0) {
    tProchain += TS_US;

    // Début de séquence : réinitialisation et synchronisation
    if (numSymbole == 0) {
      lfsr = GRAINE;
      digitalWrite(PIN_SYNC, HIGH);
    } else if (numSymbole == 1) {
      digitalWrite(PIN_SYNC, LOW);
    }

    // Codage NRZ 4-aire (code de Gray)
    uint8_t b1 = bitSuivant();
    uint8_t b0 = bitSuivant();
    uint8_t dibit = (b1 << 1) | b0;
    switch (dibit) {
      case 0b00: ecrireNiveau(-A);     break;
      case 0b01: ecrireNiveau(-A / 3); break;
      case 0b11: ecrireNiveau( A / 3); break;
      default:   ecrireNiveau( A);     break;   // 10
    }

    numSymbole = (numSymbole + 1) % N_SYMB;
  }
}