/*
  C27 - TP1 - Transmission numérique en bande de base
  Codage Manchester - Arduino Giga R1 WiFi

  Codage Manchester : 2 symboles, 1 bit par symbole (symbole = bit entier)
    Transition au milieu du symbole.
    Convention G.E. Thomas (MANCHESTER_IEEE = false) :
      bit 1 -> +A puis -A (front descendant)
      bit 0 -> -A puis +A (front montant)
    Convention IEEE 802.3 (MANCHESTER_IEEE = true) : inverse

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
const bool MANCHESTER_IEEE = false;  // false : G.E. Thomas, true : IEEE 802.3

const uint8_t PIN_SYNC = 8;

// ---------------- Variables ----------------
uint16_t lfsr = GRAINE;      // Registre à décalage PRBS9
uint16_t numSymbole = 0;     // Rang du symbole dans la séquence
uint8_t demiSymbole = 0;     // 0 : première moitié, 1 : seconde moitié
int16_t niveau = 0;          // Niveau de la première moitié du symbole
uint32_t tProchain;          // Instant de la prochaine demi-période (µs)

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
    tProchain += TS_US / 2;

    if (demiSymbole == 0) {
      // Début de séquence : réinitialisation et synchronisation
      if (numSymbole == 0) {
        lfsr = GRAINE;
        digitalWrite(PIN_SYNC, HIGH);
      } else if (numSymbole == 1) {
        digitalWrite(PIN_SYNC, LOW);
      }

      // Première moitié du symbole
      uint8_t b = bitSuivant();
      if (MANCHESTER_IEEE) b = !b;
      niveau = b ? A : -A;
      ecrireNiveau(niveau);
    } else {
      // Seconde moitié du symbole : transition au milieu
      ecrireNiveau(-niveau);
      numSymbole = (numSymbole + 1) % N_SYMB;
    }

    demiSymbole ^= 1;
  }
}
