# Datasheets

| Onderdeel | Datasheet | Wat belangrijk is |
|---|---|---|
| Aslong JGA12-N20-30 DC-transmissiemotor | [12 mm DC-reductiemotor (PDF)](<12MM Small Dc Gear Motor_PDF00.pdf>) | Ja: de PDF is van Aslong en vermeldt expliciet model JGA12-N20. De tabel geeft specificaties per voedingsspanning en overbrenging; vergelijk daar de stuklijstvariant 6 V, 500 rpm mee. |
| Drukknop | [Button datasheet](Button.pdf) | Controleer de aansluitingen en elektrische contactwaarden voor gebruik. Het exacte knoptype staat niet in de stuklijst. |
| KCD1-101-wipschakelaar | [JINGHAN KCD1-101 datasheet](JINGHAN_ROCKER_SWITCH_KCD1_101.pdf) | Controleer de maximale schakelspanning en -stroom. |
| MP2315 step-downconverter | [MP2315 datasheet](MP2315-Datasheet%20%28OT253-B47%29.pdf) | Controleer het toegestane ingangsspanningsbereik en de uitgangsbelasting; de stuklijst gebruikt een 5 V-uitgang. |
| Pololu QTR-8A reflectiesensorarray | [QTR-8x datasheet](QTR-8x.pdf) | Let op voedingsspanning, sensoropstelling en kalibratie van de reflectiewaarden. |
| TB6612FNG motordriver | [TB6612FNG datasheet](TB6612FNG.pdf) | Controleer de motorvoeding, stroomlimieten en de STBY/PWM-aansluitingen. |
| LG 18650-batterij | [Batterijdatasheet](batterij.pdf) | Houd rekening met de celspanning en de laad- en ontlaadlimieten. De stuklijst noemt 3500 mAh en 10 A. |
| 2S-batterijbescherming (BMS) | [Batterijbescherming datasheet](batterijbesherming.pdf) | Controleer dat de BMS geschikt is voor twee in serie geschakelde 18650-cellen en de verwachte stroom. |
| Dubbele 18650-batterijhouder | [Batterijhouder datasheet](batterijhouder.pdf) | Controleer de celoriëntatie en polariteit bij het aansluiten. |
| ESP32 DevKit | [ESP32 datasheet](esp32_datasheet_en.pdf) | Raadpleeg de voedings- en GPIO-limieten en de pinfuncties. |

Zie ook de [pinout van het ESP32 DevKit V1-bord en de TB6612-module](pinout.md), inclusief GPIO-toewijzingen en bronnen.
