# Finale firmware - LineViking

## Overzicht

Deze sketch bestuurt de lijnvolger met een ESP32 DevKit V1, een QTR-8A-reflectiesensorarray en een TB6612FNG-motordriver. De array heeft acht kanalen, maar deze firmware leest zes analoge sensoren. De regeling gebruikt de genormaliseerde sensorpositie om beide motoren bij te sturen.

## Bestanden

- [`Eind_code_sensor_uit_lezen_optimaal.ino`](Eind_code_sensor_uit_lezen_optimaal.ino) — hoofdprogramma, Bluetoothcommando's, kalibratie en motorregeling.
- [`SerialCommand.h`](SerialCommand.h) en [`SerialCommand.cpp`](SerialCommand.cpp) — parser voor tekstcommando's die met CR eindigen.
- [`EEPROMAnything.h`](EEPROMAnything.h) — hulpfuncties voor het bewaren van parameters.

## Benodigdheden en uploaden

- ESP32-WROOM-32 DevKit V1 met Bluetooth Classic.
- Arduino IDE met de ESP32 Arduino Core.
- USB-datakabel en de juiste seriële poort.
- Twee DC-motoren, TB6612FNG en QTR-8A-sensorarray.

Open de `.ino` vanuit deze map, selecteer bijvoorbeeld **ESP32 Dev Module**, compileer en upload. De libraries `BluetoothSerial` en `EEPROM` komen uit de ESP32 Arduino Core; de andere benodigde bronbestanden staan naast de sketch.

## Pinmapping

| Functie | ESP32-GPIO |
|---|---:|
| Sensor 1 t/m 6, in firmwarevolgorde | 39, 36, 34, 35, 32, 33 |
| QTR LEDON | 13 |
| Externe start/stopknop | 4 |
| TB6612 PWMA / AIN1 / AIN2 (links) | 23 / 22 / 21 |
| TB6612 PWMB / BIN1 / BIN2 (rechts) | 19 / 18 / 17 |
| TB6612 STBY | 16 |

Alle sensoringangen zijn ADC1. GPIO34, 35, 36 en 39 zijn alleen inputs. Houd de sensoruitgangen binnen de ESP32-ingangslimiet van 3,3 V. Raadpleeg de [volledige pinout](<../../../datasheets/pinout.md>) en het [elektrische schema](<../../../technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>) voor de aansluitingen.

De knop is normaal open tussen GPIO4 en GND. De firmware gebruikt `INPUT_PULLUP` en polling met 50 ms debounce; deze knop gebruikt in de finale sketch **geen hardware-interrupt**.

## Voeding en motorveiligheid

- TB6612 **VCC** krijgt 5 V van de buckconverter.
- TB6612 **VM** gaat rechtstreeks naar de geschakelde, door de BMS beschermde accu-plusrail; alle GND's zijn gemeenschappelijk.
- De motoren zijn opgegeven als 6 V, terwijl een volledig geladen 2S-accu 8,4 V kan leveren. De TB6612 regelt VM niet. Bewaak motorstroom en temperatuur en begin op lage `power`.
- Een `stop`-opdracht zet de motoruitvoer in de besturingsloop uit. Bij een lange ingestelde `cycle` kan de uitvoer tot één cyclus later worden bijgewerkt; de maximale cyclusinstelling is 1 seconde. Gebruik de hoofdschakelaar om onmiddellijk spanningsloos te maken.

## Verbinden en bedienen

De ESP32 start Bluetooth Classic SPP onder de naam **LineViking**. Verbind met een SPP-terminal op telefoon of computer. Stel de terminal in op een carriage return (**CR**) of CR+LF na elke regel; de USB-serialmonitor is niet de bedieningsinterface.

| Commando | Werking |
|---|---|
| `help` | Toont de opdrachtlijst. |
| `start` / `stop` | Start of stopt de lijnvolgregeling. |
| `debug` | Stuurt één momentopname van sensorwaarden, parameters en motoruitvoer. Dit is geen doorlopende modus. |
| `calibrate white` | Meet per sensor 16 witte samples en bewaart het gemiddelde. |
| `calibrate black` | Meet per sensor 16 zwarte samples en bewaart het gemiddelde. |
| `set cycle <microseconden>` | Regellusperiode: 1–1.000.000 µs. |
| `set power <waarde>` | Basissnelheid: 0–255. Begin laag. |
| `set threshold <waarde>` | Detectiedrempel: 1–999. |
| `set diff <waarde>` | Differentiële correctie tussen de motoren. |
| `set kp <waarde>`, `set ki <waarde>`, `set kd <waarde>` | PID-regelparameters. |

Commando's zijn in kleine letters geschreven in de helptekst. Stuur één opdracht per regel.

## Kalibreren en starten

1. Zet de robot stil en plaats alle zes gebruikte sensoren boven een brede witte ondergrond; stuur `calibrate white`.
2. Plaats ze daarna boven een brede zwarte ondergrond; stuur `calibrate black`. Een smalle lijn bedekt niet alle sensoren tegelijk.
3. Stuur `debug` en controleer dat de ruwe waarden veranderen tussen wit en zwart en dat de genormaliseerde waarden ongeveer 0 op wit en 1000 op zwart zijn.
4. Stel zo nodig een lage snelheid in, bijvoorbeeld `set power 60`.
5. Zet de sensoren boven de lijn en stuur `start` of druk op de externe knop. Stop met `stop` of druk opnieuw op de knop.

De kalibratie en parameters worden in EEPROM bewaard. Bij een lege EEPROM of een EEPROM-indeling van een oudere firmwareversie worden standaardwaarden ingesteld: `cycle=1000 µs`, `power=100`, `threshold=500`, `kp=1.0`, en `ki`, `kd` en `diff` op nul. Kalibreer wit en zwart opnieuw na een update die het EEPROM-formaat wijzigt. Bij dezelfde firmwareversie worden eerder bewaarde instellingen gebruikt.

## Beperkingen en gerelateerde documentatie

- De firmware leest zes van de acht QTR-8A-kanalen.
- De lijnvolgwerking en snelheidsregeling zijn afhankelijk van sensorkalibratie, mechanische uitlijning, baancontrast en motorbelasting; er zijn geen universele PID-instellingen.
- De aparte [gebruikershandleiding](<../../../gebruiksaanwijzing/readme.md>) beschrijft dagelijks gebruik en probleemoplossing. De [instructable](<../../../instructable/readme.md>) behandelt de opbouw en installatie.
