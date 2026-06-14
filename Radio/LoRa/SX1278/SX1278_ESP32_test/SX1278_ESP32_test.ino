// ============================================================
//  TEST ÉMISSION LoRa — SX1278 Ra-02 433 MHz
//  Carte  : Adafruit Feather HUZZAH32 (ESP32)
//  Lib    : RadioLib (>= 6.x)
//  Bus    : VSPI par défaut (SCK=5, MOSI=18, MISO=19)
// ============================================================

#include <RadioLib.h>

// ── Broches de contrôle ─────────────────────────────────────
#define LORA_NSS   14   // Chip Select
#define LORA_DIO0  33   // IRQ TX done
#define LORA_RST   27   // Reset
#define LORA_DIO1  32   // IRQ RX timeout (requis par RadioLib)

// ── Instance du module ──────────────────────────────────────
// Constructeur : Module(NSS, DIO0, RST, DIO1)
SX1278 radio = new Module(LORA_NSS, LORA_DIO0, LORA_RST, LORA_DIO1);

// ── Compteur de trames émises ───────────────────────────────
uint32_t compteur = 0;

// ============================================================
void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);   // attente moniteur série (max 3 s)

  Serial.println();
  Serial.println("====================================");
  Serial.println("  TEST TX LoRa — SX1278 Ra-02");
  Serial.println("====================================");

  // ── Initialisation RadioLib ─────────────────────────────
  // begin(fréquence MHz, BW kHz, SF, CR, syncWord, puissance dBm,
  //       préambule symboles, gain AGC)
  Serial.print("[SX1278] Initialisation ... ");

  int etat = radio.begin(
    433.0,    // fréquence porteuse (MHz)  — bande 433 MHz
    125.0,    // bandwidth                 — 125 kHz (standard)
    12,        // spreading factor          — SF9 (compromis portée/débit)
    7,        // coding rate               — 4/7
    0x12,     // sync word                 — réseau privé (0x34 = LoRaWAN public)
    17,       // puissance TX              — 17 dBm (~50 mW)
    8,        // longueur préambule        — 8 symboles
    0         // gain                      — 0 = AGC automatique
  );

  if (etat != RADIOLIB_ERR_NONE) {
    Serial.print("ERREUR, code = ");
    Serial.println(etat);
    Serial.println("Vérifier le câblage SPI et l'alimentation 3,3 V.");
    while (true) {
      delay(1000);   // blocage — rien à faire sans module
    }
  }

  Serial.println("OK");

  // ── Affichage de la configuration ──────────────────────
  Serial.println("------------------------------------");
  Serial.println("  Fréquence  : 433,0 MHz");
  Serial.println("  Bandwidth  : 125 kHz");
  Serial.println("  SF         : 9");
  Serial.println("  Coding Rate: 4/7");
  Serial.println("  Sync Word  : 0x12 (réseau privé)");
  Serial.println("  Puissance  : 17 dBm");
  Serial.println("------------------------------------");
  Serial.println("Démarrage des émissions ...");
  Serial.println();
}

// ============================================================
void loop() {
  compteur++;

  // ── Construction de la trame ────────────────────────────
  // Format : "BTS-CIEL #<n> | T=<ms>"
  String trame = "BTS-CIEL #" + String(compteur)
               + " | T=" + String(millis()) + " ms";

  Serial.print("[TX #");
  Serial.print(compteur);
  Serial.print("] ");
  Serial.print(trame);
  Serial.print(" ... ");

  // ── Émission (bloquante) ────────────────────────────────
  // transmit() attend la fin de l'émission avant de rendre la main
  int etat = radio.transmit(trame);

  if (etat == RADIOLIB_ERR_NONE) {
    // Calcul du temps d'occupation canal (Time on Air)
    uint32_t toa = radio.getTimeOnAir(trame.length());   // résultat en µs
    Serial.print("OK | ToA = ");
    Serial.print(toa / 1000.0, 1);
    Serial.println(" ms");

  } else if (etat == RADIOLIB_ERR_PACKET_TOO_LONG) {
    Serial.println("ERREUR : trame trop longue (> 255 octets)");

  } else {
    Serial.print("ERREUR, code = ");
    Serial.println(etat);
  }

  // ── Pause entre deux émissions ──────────────────────────
  // LoRa : respecter le duty cycle réglementaire (1 % en Europe / La Réunion)
  // À SF9 / BW125 / CR4-7, un paquet ~20 octets ≈ 330 ms d'émission
  // Pause de 5 s → duty cycle ≈ 6,5 % (raisonnable pour les tests)
  delay(5000);
}