# SX1278 — Transceiver LoRa 433 MHz

> Module RF longue portée de Semtech, famille SX127x.  
> Utilisé ici avec un **ESP32-S3** via bus **SPI** et la bibliothèque **RadioLib**.

---

## Caractéristiques générales

| Paramètre | Valeur |
|---|---|
| Fabricant | Semtech |
| Fréquence de fonctionnement | 433 MHz (plage 137 – 525 MHz) |
| Tension d'alimentation | 1,8 – 3,6 V (typique : **3,3 V**) |
| Puissance d'émission | 0 à **+20 dBm** (100 mW) |
| Sensibilité en réception (LoRa) | jusqu'à **−148 dBm** |
| Interface microcontrôleur | **SPI** (demi-duplex) |
| Courant RX | ≤ 10,8 mA |
| Courant TX (+20 dBm) | ≤ 120 mA |
| Courant veille (sleep) | ≤ 0,2 µA |
| Température de fonctionnement | −40 °C à +85 °C |
| Taille du module Ra-02 | 17 × 16 mm |

---

## Modes de modulation

Le SX1278 supporte plusieurs modes :

| Mode | Usage typique |
|---|---|
| **LoRa** (CSS) | Longue portée, faible débit, IoT |
| **FSK** | Débit plus élevé, portée réduite |
| **GFSK / MSK / GMSK** | Compatibilité systèmes existants |
| **OOK** | Télécommandes, domotique |

---

## Paramètres LoRa configurables

### Spreading Factor (SF)

| SF | Portée | Débit approximatif | SNR minimum |
|---|---|---|---|
| SF6 | Courte | ~37 kbps | −5 dB |
| SF7 | Moyenne | ~5,5 kbps | −7,5 dB |
| SF9 | Longue | ~1,8 kbps | −12,5 dB |
| SF12 | Maximale (~10 km) | ~250 bps | −20 dB |

> Plus le SF est élevé → portée accrue, débit réduit, temps d'émission plus long.

### Bandwidth (BW)

Valeurs disponibles : `7,8 / 10,4 / 15,6 / 20,8 / 31,25 / 41,7 / 62,5 / 125 / 250 / 500 kHz`

- **125 kHz** → usage standard, portée maximale  
- **500 kHz** → débit doublé, portée réduite

### Coding Rate (CR)

| CR | Overhead FEC | Robustesse |
|---|---|---|
| 4/5 | +25 % | Faible |
| 4/6 | +50 % | Moyenne |
| 4/7 | +75 % | Bonne |
| 4/8 | +100 % | Maximale |

---

## Fonctionnalités avancées

- **RSSI dynamique** : plage de 127 dB
- **Détection automatique de préambule**
- **CAD** (Channel Activity Detection) : détection d'activité RF avant émission
- **AFC** (Automatic Frequency Correction) : compensation automatique de dérive
- **FEC** (Forward Error Correction) : correction d'erreurs intégrée
- **CRC** sur les paquets (jusqu'à 256 octets de payload)
- **FIFO TX/RX** : 256 octets
- **Capteur de température interne**
- **Sync word** programmable (réseau privé / public)
- **Mode WOR** (Wake On Radio) : réveil sur détection de signal

---

## Interface SPI — Broches du module Ra-02

| Broche | Fonction |
|---|---|
| VCC | Alimentation 3,3 V |
| GND | Masse |
| SCK | Horloge SPI |
| MOSI | Données SPI (maître → esclave) |
| MISO | Données SPI (esclave → maître) |
| NSS | Chip Select (actif bas) |
| RST | Reset (actif bas) |
| DIO0 | IRQ TX done / RX done |
| DIO1 | IRQ RX timeout / FHSS |
| DIO2 | IRQ FHSS / FSK |

> ⚠️ Toutes les broches sont en **logique 3,3 V uniquement** — pas de compatibilité 5 V.

---

## Configuration RadioLib par défaut (SX1278)

```cpp
SX1278::begin(434.0,   // fréquence (MHz)
              125.0,   // bandwidth (kHz)
              9,       // spreading factor
              7,       // coding rate (4/7)
              0x12,    // sync word
              10,      // puissance TX (dBm)
              8,       // longueur préambule (symboles)
              0);      // gain AGC automatique
```

---

## Portée typique (conditions dégagées)

| Configuration | Portée estimée |
|---|---|
| SF7, BW 500 kHz | 1 – 2 km |
| SF9, BW 125 kHz | 3 – 5 km |
| SF12, BW 125 kHz, CR 4/8 | **8 – 10 km** |

---

## Applications

- **IoT** : relevé de capteurs (température, humidité, CO₂…)
- **Domotique / Smart Agriculture**
- **Suivi d'actifs / géolocalisation**
- **Réseaux maillés LoRaWAN** (via gateway)
- **Communication point-à-point** (P2P)
- **Projets embarqués BTS CIEL** : transmission de données série longue distance

---

## Ressources

- [Datasheet SX1276/77/78/79 — Semtech](https://www.semtech.com/products/wireless-rf/lora-connect/sx1278)
- [RadioLib — GitHub](https://github.com/jgromes/RadioLib)
- [RadioLib — Configuration par défaut SX1278](https://github.com/jgromes/RadioLib/wiki/Default-configuration)
