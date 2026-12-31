## Réglages FFT (Siglent SDS2104X Plus)

| Réglage                     | Valeur                                           | Raison                                                                          |
| --------------------------- | ------------------------------------------------ | ------------------------------------------------------------------------------- |
| Couplage voie 1             | **DC**                                           | Le contenu au voisinage de $0~\text{Hz}$ reste visible (questions Q7, Q12, Q17) |
| Déclenchement               | **Auto**, sans synchronisation sur D8            | Chaque acquisition voit une portion différente de la séquence                   |
| Acquisition                 | 10 bits                                          | Moins de bruit de quantification                                                |
| Base de temps               | $200~\text{ms/div}$, soit $T_{acq} = 2~\text{s}$ | Fixe la résolution $\Delta f = 1/T_{acq}$                                       |
| Fréquence d'échantillonnage | $F_e = 10~\text{kSa/s}$                          | Largement supérieure à $2 \times 500~\text{Hz}$                                 |
| Nombre de points FFT        | 16k                                              | Résolution $\Delta f = F_e/N \approx 0,61~\text{Hz}$                            |
| Fenêtre                     | **Hanning** (ou Blackman)                        | Limite la fuite spectrale, ce qui donne des minimums nets à $k \cdot R$         |
| Moyennage                   | **6**                                            | Lisse le spectre de la séquence PRBS9                                           |
| Échelle verticale           | **dBV** (ou dBm)                                 | Les minimums et les lobes secondaires ressortent mieux qu'en $V_{RMS}$          |
| Plage affichée              | $0$ à $500~\text{Hz}$                            | Permet de voir les cinq premiers lobes (minimums à $100$, $200$, … $\text{Hz}$) |
| Mesure                      | Curseurs X sur les minimums                      | Pour relever le débit de symboles $R$ et l'encombrement spectral $B$            |


