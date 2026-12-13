# LineViking — ESP32-lijnvolger

Dit repository bevat de documentatie, firmware en proof-of-concepts voor een tweewielige lijnvolger. De robot gebruikt een ESP32 DevKit V1, een QTR-8A-reflectiesensorarray, een TB6612FNG-motordriver en twee N20-reductiemotoren. De finale firmware leest zes van de acht sensorkanalen en stuurt de motoren bij op basis van de gemeten lijnpositie.

## Projectstatus en specificaties

| Onderdeel | Uitvoering |
|---|---|
| Microcontroller | ESP32-WROOM-32 DevKit V1 |
| Lijnsensor | Pololu QTR-8A; zes analoge kanalen gebruikt |
| Motordriver | TB6612FNG |
| Motoren | 2 × Aslong JGA12-N20-30, 6 V, 500 rpm volgens de stuklijst |
| Accu | 2S-pakket met twee 18650-cellen en BMS |
| Draadloze bediening | Bluetooth Classic SPP, apparaatnaam `LineViking` |
| Start/stop | Bluetooth-commando of externe knop op GPIO4 |
| Richtprijs onderdelen | €71,33 volgens de huidige bill of materials; prijzen kunnen wijzigen |

De firmware en documentatie zijn projectmateriaal, geen certificering van de complete robot. Controleer de bedrading en test eerst met de wielen vrij van de grond.

## Belangrijke voedingswaarschuwing

De TB6612FNG krijgt **VCC = 5 V van de buckconverter** en **VM rechtstreeks van de geschakelde, door de BMS beschermde accu-plusrail**. Een volledig geladen 2S-accu kan 8,4 V leveren, terwijl de opgegeven motoren 6 V zijn. De TB6612 regelt VM niet: bewaak motorstroom en temperatuur, begin met een lage motorsnelheid en stop bij onverwachte warmte. De externe knop/`stop`-opdracht wordt door de besturingsloop verwerkt; bij een lange regellusperiode kan het stoppen tot één cyclus later worden uitgevoerd. De hoofdschakelaar blijft de manier om de robot direct spanningsloos te maken.

## Snel starten

1. Bekijk het [elektrische schema](<technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>) en de [ESP32/TB6612-pinout](datasheets/pinout.md).
2. Controleer de onderdelen in de [bill of materials](<bill of materials/readme.md>) en volg de [instructable](instructable/readme.md) voor de opbouw.
3. Open de [finale firmwaremap](code/finaal/Eind_code_sensor_uit_lezen_optimaal/) en volg de [firmware-README](code/finaal/Eind_code_sensor_uit_lezen_optimaal/readme.md) voor upload, kalibratie en bediening.
4. Verbind via Bluetooth Classic SPP met **LineViking**. Stuur opdrachten als regels die eindigen op CR of CR+LF.
5. Kalibreer wit en zwart, controleer de waarden met `debug`, stel een lage snelheid in met `set power 60` en start met `start` of de externe knop.

De externe start/stopknop is een normaal open knop tussen GPIO4 en GND. In de finale firmware wordt deze met polling en softwaredebounce gelezen; dit is geen interruptgestuurde knop.

## Belangrijkste opdrachten

| Opdracht | Functie |
|---|---|
| `help` | Toont de opdrachtlijst. |
| `calibrate white` / `calibrate black` | Kalibreert de zes gebruikte sensoren op de ondergrond. |
| `debug` | Toont een momentopname van sensorwaarden en regelparameters. |
| `set power 60` | Stelt de basissnelheid in; het geldige bereik is 0–255. Begin laag. |
| `start` / `stop` | Start of stopt de lijnvolgregeling. |

De volledige opdrachtenlijst, pinmapping, veiligheidsstappen en probleemoplossing staan in de [firmware-README](code/finaal/Eind_code_sensor_uit_lezen_optimaal/readme.md) en de [gebruikershandleiding](gebruiksaanwijzing/readme.md).

## Repository-inhoud

- [Firmware](code/finaal/Eind_code_sensor_uit_lezen_optimaal/) — de uiteindelijke lijnvolger.
- [Basisprogramma](code/basis/) — template met periodieke cyclus, EEPROM en Bluetooth Classic.
- [Proof of concepts](code/proof%20of%20concepts/readme.md) — afzonderlijke hardware- en softwaretests:
  - [TB6612/H-brug](<code/proof of concepts/hbridge/readme.md>)
  - [Sensorarray](<code/proof of concepts/sensor/readme.md>)
  - [Start/stop-interrupt](<code/proof of concepts/interrupt/readme.md>)
  - [BLE-duplexcommunicatie](<code/proof of concepts/wireless communication/readme.md>)
- [Datasheets en pinout](datasheets/readme.md) — componentinformatie en ESP32/TB6612-aansluitingen.
- [Gebruikershandleiding](gebruiksaanwijzing/readme.md) — dagelijks gebruik en probleemoplossing.
- [Instructable](instructable/readme.md) — montage, bedrading, upload en eerste afstelling.
- [Parcours](parcours/) — beschikbare parcours- en testbaanbestanden.
- [Elektrisch schema](<technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>).

Er is nog geen mechanisch maatplan/gatenplan opgenomen. Het EasyEDA-bestand [`easyeda_linefollower_planB.json`](<technische tekeningen/elektronisch/easyeda_linefollower_planB.json>) is een alternatief ontwerp met andere componenten en is niet het schema voor de ESP32/TB6612-uitvoering.
