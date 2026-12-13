# Instructable: LineViking-lijnvolger

Deze handleiding beschrijft de opbouw en ingebruikname van de lijnvolger met ESP32 DevKit V1, QTR-8A-reflectiesensorarray, TB6612FNG-motordriver en twee DC-reductiemotoren. De bedrading en softwarestappen zijn gebaseerd op het elektrische schema en de finale sketch in deze repository.

## Projectbestanden

- [Bill of materials](<../bill of materials/readme.md>) — onderdelen, aantallen en aankoopbronnen.
- [Elektrisch schema](<../technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>) — volg dit schema voor de voedings- en signaalbedrading.
- [Pinout van het ESP32-bord en TB6612-module](../datasheets/pinout.md) — pinaanduidingen, beperkingen en de firmwaretoewijzing.
- [Finale firmware](<../code/finaal/Eind_code_sensor_uit_lezen_optimaal/Eind_code_sensor_uit_lezen_optimaal.ino>) — de lijnvolgercode.
- [Parcours 1](../parcours/parcours1.pdf), [parcours 2](../parcours/parcours2.pdf), [parcours 3](../parcours/parcours3.pdf) en [testbaan](../parcours/testbaan.pdf) — banen om de robot op te testen.

Gebruik het elektrische schema samen met de pinout hieronder. Het bestand [easyeda_linefollower_planB.json](<../technische tekeningen/elektronisch/easyeda_linefollower_planB.json>) beschrijft een ander/alternatief ontwerp met onder andere een DRV8833, Arduino Pro Micro en HC-06; gebruik dat bestand niet als bedradingsschema voor deze ESP32/TB6612-build.

## Lees dit voor je begint

### Veiligheid en open ontwerpkeuzes

- **Accu's:** de houder en BMS zijn bedoeld voor twee 18650-cellen in serie (2S). Volg de aansluitlabels op jouw houder en BMS; sluit geen cellen aan op basis van alleen draadkleur. Een 2S-lithium-ionpakket kan tot 8,4 V bereiken wanneer het volledig geladen is. Gebruik een geschikte 2S-lader; de BMS is geen lader. Werk spanningsloos, voorkom kortsluiting en gebruik geen beschadigde cellen.
- **Motorspanning:** in dit ontwerp is TB6612-VM rechtstreeks verbonden met de geschakelde, door de BMS beschermde accu-plusrail; VM loopt dus niet via de buckconverter. De driver regelt de motorspanning niet. De motoren zijn opgegeven als 6 V en een 2S-pakket kan 8,4 V leveren. Houd daarom PWM, motorstroom en temperatuur binnen de motorspecificaties; de firmware laat `power` tot 255 instellen. Verhoog de snelheid niet zonder eerst de motorbelasting te controleren.
- **Voedingsrails:** stel de step-downconverter in op 5 V en meet de uitgang met een multimeter vóór aansluiting. Verbind de 5 V-uitgang met ESP32 VIN/5V en TB6612-VCC; sluit 5 V niet aan op de ESP32-3V3-pin. Verbind de massa's van ESP32, sensoren, driver en voedingen met elkaar.
- **Mechanische onderdelen:** er staat momenteel geen mechanische tekening of gatenplan in de map [mechanische tekeningen](<../technische tekeningen/mechanisch/readme.md>). Schroeven, afstandhouders/motorbevestigingen en een eventuele voorste steun of caster zijn niet als aparte onderdelen in de stuklijst uitgewerkt. Bepaal en controleer de montage voordat je gaten boort of onderdelen vastlijmt.
- **Startknop:** de firmware verwacht een normaal open drukknop tussen GPIO4 en GND. Daarvoor staat geen afzonderlijke knop in de bill of materials. Voeg er een toe als je de fysieke start/stop wilt gebruiken; starten en stoppen kan ook via Bluetooth.

Stop onmiddellijk bij onverwachte warmte, geur, rook, een opgezwollen cel, sterk vonken of een motor/driver die heet wordt. Schakel uit en koppel de accu los voordat je bedrading aanpast.

## Benodigdheden

### Onderdelen uit de bill of materials

1. Twee LG 18650-cellen van het opgegeven type en een dubbele 18650-houder.
2. Een geschikte 2S-batterijbeschermingsmodule (BMS).
3. ESP32 USB-C WROOM DevKit V1 en breakoutboard met schroefterminals.
4. TB6612FNG-motordriver.
5. Twee Aslong JGA12-N20-30-motoren en twee D-aswielen.
6. QTR-8A-reflectiesensorarray.
7. MP2315-step-downconverter, wipschakelaar en PCB-paneel.
8. Dupont-kabels en de rode, gele en zwarte massieve draad uit de stuklijst.

Raadpleeg de [bill of materials](<../bill of materials/readme.md>) voor exacte productvermeldingen en aantallen. De fysieke drukknop, 2S-lader en mechanische bevestigingsmaterialen moeten nog worden voorzien als je ze nodig hebt.

### Gereedschap

- Computer met Arduino IDE en een USB-C-datakabel.
- Multimeter.
- Soldeerbout, soldeer en basisgereedschap voor de montage.
- Bluetooth-terminal op een apparaat dat Bluetooth Classic SPP ondersteunt.
- Optioneel: schuifmaat, dubbelzijdige tape en isolatiemateriaal voor tijdelijke montage.

## Bouw de robot

### 1. Controleer de onderdelen

1. Vergelijk alle onderdelen met de [bill of materials](<../bill of materials/readme.md>).
2. Lees de [pinout](../datasheets/pinout.md) en bekijk het [elektrische schema](<../technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>) volledig.
3. Controleer dat de ESP32 een klassieke ESP32-WROOM-32-variant is. De firmware gebruikt Bluetooth Classic; ESP32-C3-, ESP32-S2- of ESP32-S3-borden zijn niet zonder softwareaanpassing uitwisselbaar.
4. Controleer met de datasheets dat de accu-, BMS-, motor-, driver- en converterratings bij elkaar passen.

### 2. Bepaal de mechanische plaatsing

Er is geen mechanisch gatenplan beschikbaar, dus onderstaande stap beschrijft de plaatsingseisen, niet een maatvaste montage.

1. Gebruik het PCB-paneel alleen als basisplaat als dat overeenkomt met de bedoelde constructie. Bepaal eerst waar motoren, accu, ESP32, driver en converter kunnen komen zonder kortsluitgevaar.
2. Monteer de twee motoren parallel en plaats de wielen op de D-assen. Zorg dat de wielen vrij draaien en elkaar niet raken.
3. Bepaal hoe de voorkant van de robot ondersteund wordt. De stuklijst noemt geen caster of glijsteun; de sensorprint mag niet als dragend onderdeel over de baan schuren.
4. Monteer de sensorprint aan de voorkant, dwars op de rijrichting en gericht naar de baan. Houd de print stevig en op een constante hoogte; volg de richtlijnen in de [QTR-8x-datasheet](../datasheets/QTR-8x.pdf). De exacte sensorhoogte en montageafstand zijn niet in de repository vastgelegd.
5. Bevestig de accu zo dat hij niet kan verschuiven en de cellen niet tegen soldeerpunten of geleidende delen kunnen komen.
6. Plaats de elektronica zo dat de USB-C-poort bereikbaar blijft en motor- en sensorsnoeren niet in de wielen kunnen komen.

### 3. Bouw de voedingssectie spanningsloos op

1. Laat de cellen uit de houder en zet de wipschakelaar uit.
2. Sluit de cellen en houder aan op de BMS volgens de labels en de datasheet van precies die BMS. Een 2S-BMS kan een middenaansluiting voor het seriepunt van de cellen nodig hebben; controleer dat de houder dit punt beschikbaar maakt. Verbind geen willekeurige BMS-aansluitingen op basis van hun fysieke positie.
3. Verbind de beschermde uitgang van de BMS met de voedingsschakeling zoals getekend in het [elektrische schema](<../technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>).
4. Controleer met een multimeter polariteit en spanning op de uitgang voordat je de converter of ESP32 aansluit.
5. Stel de MP2315-uitgang in op 5 V en meet opnieuw. Sluit deze 5 V-rail volgens schema aan op ESP32 VIN/5V en TB6612-VCC. Voed de ESP32 niet via zijn 3V3-pin met 5 V.
6. Verbind TB6612-VM rechtstreeks met de geschakelde, door de BMS beschermde accu-plusrail, zoals in het schema. VM is dus niet de 5 V-uitgang van de buckconverter. Controleer vóór de motortest dat de 6 V-motoren de accuspanning en stroom aankunnen; een volledig geladen 2S-pakket is 8,4 V.
7. Verbind alle GND-aansluitingen met een gemeenschappelijke massa. Zet de accu nog niet in de houder.

### 4. Sluit de TB6612FNG-module aan

Verbind de ESP32-signalen met de TB6612-module volgens deze tabel. De motorkanalen zijn in de firmware aangeduid als links (A) en rechts (B).

| ESP32 DevKit V1 | TB6612FNG-module | Functie |
|---|---|---|
| GPIO23 | PWMA | PWM/snelheid linkermotor |
| GPIO22 | AIN1 | Richting linkermotor |
| GPIO21 | AIN2 | Richting linkermotor |
| GPIO19 | PWMB | PWM/snelheid rechtermotor |
| GPIO18 | BIN1 | Richting rechtermotor |
| GPIO17 | BIN2 | Richting rechtermotor |
| GPIO16 | STBY | Driver inschakelen; firmware zet deze pin hoog |
| Buckconverter-uitgang 5 V | VCC | Logische voeding van de module |
| GND | GND | Gemeenschappelijke massa |
| Geschakelde, door de BMS beschermde accu-plusrail | VM | Rechtstreeks vanaf het accupakket, niet vanaf de buckconverter |
| Motor links | A1 en A2 | Uitgang kanaal A |
| Motor rechts | B1 en B2 | Uitgang kanaal B |

De twee motoruitgangen zijn geen ESP32-GPIO's. Sluit ze nooit rechtstreeks op het microcontrollerbord aan. Als een motor later de verkeerde kant op draait, schakel dan uit en verwissel de twee motordraden op dat kanaal.

### 5. Sluit de QTR-8A-sensorarray aan

1. Verbind VCC en GND van de sensorarray met de voedings- en massapunten zoals aangegeven in het schema. Gebruik een sensorspanning die binnen de QTR-8A-specificaties en de ESP32-ingangslimieten valt.
2. Verbind LEDON met GPIO13. De firmware zet GPIO13 hoog om de sensor-LED's in te schakelen.
3. Verbind de zes gebruikte analoge sensoruitgangen in dezelfde volgorde als in het elektrische schema en de firmware:

   | Sensorindex in firmware | ESP32-ingang |
   |---:|---|
   | 0 | GPIO39 (VN) |
   | 1 | GPIO36 (VP) |
   | 2 | GPIO34 |
   | 3 | GPIO35 |
   | 4 | GPIO32 |
   | 5 | GPIO33 |

4. De QTR-8A heeft acht sensorkanalen, maar de finale firmware leest er zes. Verbind de zes kanalen zoals het schema ze gebruikt; de overige twee worden niet door deze firmware gelezen.
5. Deze zes GPIO's behoren tot ADC1. Dat is nuttig wanneer Bluetooth/Wi-Fi actief is. GPIO34, 35, 36 en 39 zijn alleen inputs en kunnen geen LED, motor of andere uitgang aansturen.

Controleer de kanaalvolgorde en de fysieke linker/rechteroriëntatie aan de hand van de sensorprint en het schema. Als de waarden bij het rijden in de verkeerde richting veranderen, schakel uit en controleer eerst de oriëntatie en bedrading.

### 6. Sluit de start/stopknop aan (optioneel)

1. Sluit een normaal open drukknop aan tussen GPIO4 en GND.
2. De firmware gebruikt `INPUT_PULLUP`: losgelaten is de ingang hoog en ingedrukt laag.
3. Eén druk schakelt de besturing aan; de volgende druk stopt de motorbesturing.
4. Als je geen drukknop monteert, gebruik dan `start` en `stop` via Bluetooth.

### 7. Controleer de bedrading vóór het inschakelen

- Geen losse draadjes, soldeerbruggen of blootliggende aansluitingen die elkaar kunnen raken.
- Cellen zijn correct georiënteerd en de BMS-aansluitingen zijn op functie gecontroleerd.
- Gemeten ESP32-voeding is 5 V op VIN/5V en niet op 3V3.
- TB6612-VCC krijgt 5 V van de buckconverter; VM komt rechtstreeks van de geschakelde, door de BMS beschermde accu-plusrail.
- ESP32, sensor, driver en voedingsmassa zijn gemeenschappelijk verbonden.
- De motoruitgangen zitten alleen op de motoren.
- De wielen kunnen vrij draaien en staan bij de eerste motortest los van de tafel.

## Installeer en upload de firmware

1. Installeer de Arduino IDE.
2. Open **Bestand > Voorkeuren** en voeg deze ESP32 Boards Manager-URL toe aan **Additional boards manager URLs** indien die nog niet beschikbaar is: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`.
3. Open **Hulpmiddelen > Board > Boards Manager**, zoek naar **esp32 by Espressif Systems** en installeer de ESP32-ondersteuning.
4. Open het bestand [Eind_code_sensor_uit_lezen_optimaal.ino](<../code/finaal/Eind_code_sensor_uit_lezen_optimaal/Eind_code_sensor_uit_lezen_optimaal.ino>) vanuit de bijbehorende map. Laat `SerialCommand.cpp`, `SerialCommand.h` en `EEPROMAnything.h` in diezelfde sketchmap staan.
5. Selecteer als board **ESP32 Dev Module** (of de passende klassieke ESP32 DevKit V1-optie die jouw boards-pakket toont) en kies de seriële poort die verschijnt wanneer je het bord via USB aansluit.
6. Gebruik een USB-C-kabel die data ondersteunt. Klik op **Verifiëren** om te compileren en daarna op **Uploaden**.
7. Als de upload blijft wachten op de ESP32, houd BOOT ingedrukt tot de upload start en laat de knop daarna los.
8. De bibliotheken `BluetoothSerial` en `EEPROM` komen met de ESP32-core. `SerialCommand` en `EEPROMAnything` zijn al in de projectmap opgenomen; installeer hiervoor geen aparte library.

De firmware start met Bluetooth Classic onder de naam **LineViking**. Ze gebruikt de Bluetooth-verbinding voor opdrachten en status; de USB-serialmonitor is niet de bedieningsinterface van deze sketch.

## Eerste opstart en kalibratie

Voer de eerste test uit op een vrije, vlakke ondergrond, met de wielen vrij van de grond. Schakel uit voordat je iets aan de bedrading wijzigt.

1. Plaats de cellen pas terug nadat de voedingsbedrading gecontroleerd is. Zet de schakelaar aan en let op ongewenste warmte, geluid of geur.
2. Koppel een Bluetooth Classic SPP-seriële terminal aan **LineViking**.
3. Stel de terminal in om een carriage return (**CR**) of CR+LF na elke regel te sturen. De commando-parser gebruikt CR als regeleinde.
4. Verstuur `help` om de beschikbare opdrachten te zien.
5. Kalibreer wit: plaats alle zes gebruikte sensorposities boven de witte achtergrond en verstuur `calibrate white`.
6. Kalibreer zwart: plaats alle zes sensorposities boven een brede zwarte kaart/oppervlakte en verstuur `calibrate black`. Een smalle baanlijn bedekt niet alle sensoren tegelijk en is daarom geen geschikte zwarte kalibratie-oppervlakte.
7. Verstuur `debug`. Controleer dat de zes ruwe waarden verschillen tussen wit en zwart, dat de genormaliseerde waarden veranderen en dat wit ongeveer naar 0 en zwart ongeveer naar 1000 wordt geschaald.
8. Als een sensor geen bruikbare waarden geeft, stop dan en controleer VCC, GND, LEDON, de analoge pinvolgorde, sensorhoogte en reflecterende oppervlakken.
9. Stel voor de eerste motorproef een lage basissnelheid in, bijvoorbeeld `set power 60`. Houd de robot vast of zet hem op een steun zodat hij niet weg kan rijden.
10. Plaats de sensoren boven de lijn en verstuur `start`, of druk op de fysieke startknop. Stop met `stop` of druk nogmaals op de knop.
11. Controleer dat beide motoren draaien en dat links/rechts overeenkomt met de bedrading. Corrigeer een verkeerde motorrichting door na uitschakelen de draden van dat motorkanaal om te wisselen.
12. Zet de robot op de testbaan en verhoog de snelheid pas wanneer de sensorwaarden, motorrichtingen en stopfunctie betrouwbaar zijn.

Kalibratiewaarden en ingestelde parameters worden in EEPROM opgeslagen. Herhaal de kalibratie na wijziging van sensorhoogte, sensorprint, verlichting of ondergrond.

## Bluetooth-opdrachten

Stuur elke opdracht als één regel, met spaties tussen opdracht en argumenten. Gebruik CR als regeleinde.

| Opdracht | Voorbeeld | Doel |
|---|---|---|
| `help` | `help` | Toont de opdrachtenlijst. |
| `calibrate white` | `calibrate white` | Slaat per sensor het gemiddelde van 16 witte metingen op. |
| `calibrate black` | `calibrate black` | Slaat per sensor het gemiddelde van 16 zwarte metingen op. |
| `debug` | `debug` | Toont een momentopname van ruwe/genormaliseerde sensorwaarden, positie en motoruitvoer. |
| `start` | `start` | Start de lijnvolgregeling. |
| `stop` | `stop` | Stopt de motorbesturing. |
| `set power <waarde>` | `set power 60` | Stelt de basissnelheid in (0–255). |
| `set threshold <waarde>` | `set threshold 500` | Stelt de detectiedrempel in (1–999). |
| `set kp <waarde>` | `set kp 1.0` | Stelt de proportionele PID-term in. |
| `set ki <waarde>` | `set ki 0.0` | Stelt de integrale PID-term in. |
| `set kd <waarde>` | `set kd 0.0` | Stelt de afgeleide PID-term in. |
| `set diff <waarde>` | `set diff 0.0` | Past de differentiële motorcorrectie aan. |
| `set cycle <microseconden>` | `set cycle 1000` | Stelt de regellusperiode in (1–1.000.000 µs). |

Op een lege EEPROM start de code met `power=100`, `threshold=500`, `kp=1.0`, `ki=0`, `kd=0`, `diff=0` en `cycle=1000 µs`. Eerder opgeslagen waarden kunnen deze beginwaarden vervangen. Gebruik `debug` om de actieve instellingen te controleren. Verander bij het afstellen één parameter tegelijk en sla de nieuwe waarde op met de `set`-opdracht.

## Testen en afstellen

1. Beweeg de baan onder de sensor terwijl de motoren uit staan. Gebruik `debug` om te zien of alle zes sensorkanalen reageren.
2. Begin met een lage `power`-waarde en controleer de rijrichting voordat je de robot loslaat.
3. Laat de robot een recht stuk volgen en test daarna bochten en kruisingen op de parcoursbestanden.
4. Als de robot slingert, verlaag dan eerst snelheid of proportionele versterking (`kp`). Als hij een bocht niet haalt, controleer eerst de sensorvolgorde, kalibratie en mechanische uitlijning voordat je de snelheid/versterking verhoogt.
5. Pas `ki`, `kd` en `diff` pas aan nadat de sensoren, motorpolariteit en basissnelheid goed werken. Er zijn geen universele waarden; test kleine wijzigingen en noteer werkende instellingen.
6. Druk op stop of stuur `stop` zodra de robot de lijn verlaat. Zet de schakelaar uit voordat je de baan, bedrading of motoren aanpast.

De firmware detecteert een kruising wanneer minstens vijf van de zes genormaliseerde sensoren boven de drempel zitten. Ze meldt rondetijden via Bluetooth; de beschikbare opdrachten bevatten geen automatische start/stop van een timer.

## Problemen oplossen

| Probleem | Controleer |
|---|---|
| Sketch compileert niet | ESP32-boardpakket geïnstalleerd; juiste `.ino` geopend; `SerialCommand.cpp`, `SerialCommand.h` en `EEPROMAnything.h` staan in dezelfde sketchmap. |
| Upload start niet | USB-C-datakabel, juiste poort en board; houd BOOT kort ingedrukt wanneer de uploader daarom vraagt. |
| `LineViking` verschijnt niet | Klassieke ESP32-WROOM gebruiken, bord herstarten en Bluetooth opnieuw zoeken; ESP32-S2/C3/S3 ondersteunen deze `BluetoothSerial`-implementatie niet op dezelfde manier. |
| Bluetooth maakt verbinding maar opdrachten doen niets | Terminal stuurt CR of CR+LF; schrijf de opdracht correct, bijvoorbeeld `start` of `set power 60`. |
| Sensorwaarden zijn steeds nul of onveranderd | Controleer sensorvoeding, gemeenschappelijke GND, LEDON op GPIO13, outputbedrading en dat de sensor naar het oppervlak gericht is. |
| Een sensor reageert omgekeerd of de lijn wordt niet gevonden | Kalibreer opnieuw met brede witte en zwarte oppervlakken; controleer de volgorde van de zes analoge uitgangen en de `threshold`-waarde. |
| Robot stuurt de verkeerde kant op | Controleer sensororiëntatie en indexvolgorde; controleer daarna motor A/B, AIN/BIN en de polariteit van de motordraden. |
| Motoren bewegen niet | Controleer VM, VCC, gemeenschappelijke GND, STBY (GPIO16 moet hoog zijn), BMS-uitgang, schakelaar en motorconnectoren. |
| ESP32 herstart wanneer motoren starten | Schakel uit; controleer accuspanning onder belasting, motorstroom, convertercapaciteit en voedingsbedrading. Houd motor- en logica-voeding binnen hun specificaties. |
| Driver, converter of motor wordt warm | Stop onmiddellijk en controleer VM, kortsluiting, motorstalling en stroomlimieten. De driver is geen spanningsregelaar. |

## Afrondingschecklist

- [ ] Alle cellen en BMS-aansluitingen zijn volgens hun eigen labels gecontroleerd.
- [ ] De 5 V-rail voor de ESP32 is met een multimeter gecontroleerd.
- [ ] De motorspanning en stroom zijn geschikt voor de 6 V-motoren en TB6612FNG.
- [ ] Sensoren reageren op wit en zwart; de kalibratie is opgeslagen.
- [ ] Links/rechts en voorwaartse rijrichting zijn gecontroleerd met de wielen vrij van de grond.
- [ ] De Bluetooth-opdrachten `start`, `stop` en `debug` werken.
- [ ] Alle bedrading is vastgezet en kan niet in wielen of assen raken.
- [ ] De robot is getest op een vrije testbaan op lage snelheid.
