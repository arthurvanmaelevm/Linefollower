# Gebruiksaanwijzing — LineViking-lijnvolger

Deze handleiding is bedoeld voor het bedienen van de afgemonteerde lijnvolger. De robot volgt een donkere lijn op een lichte ondergrond met zes analoge sensorkanalen. De besturing gebeurt met de externe start/stopknop of via Bluetooth Classic.

## Voor je de robot gebruikt

- Controleer dat de wielen vrij kunnen draaien, de sensorprint stevig vastzit en er geen kabel in een wiel of motoras kan komen.
- Controleer de accupolariteit, de BMS-aansluitingen en de voedingsbedrading voordat je de schakelaar omzet.
- In deze uitvoering gaat TB6612-VM rechtstreeks naar de geschakelde, door de BMS beschermde accu-plusrail. TB6612-VCC krijgt **5 V van de buckconverter**. ESP32 VIN/5V krijgt eveneens 5 V; zet nooit 5 V op de ESP32-3V3-pin. Verbind de massa's met elkaar.
- De motoren zijn opgegeven als 6 V, terwijl een volledig geladen 2S-accu 8,4 V kan leveren. De TB6612 regelt VM niet. Start op lage snelheid en let op motorstroom en temperatuur. Gebruik niet zomaar de maximale PWM-instelling.
- Stop bij ongewenste warmte, rook, geur, vonken, een opgezwollen cel of onverwacht gedrag. Zet de hoofdschakelaar uit en koppel de accu los voordat je iets controleert.

## Accu plaatsen, vervangen en opladen

1. Zet de hoofdschakelaar uit voordat je de accu plaatst of verwijdert.
2. Gebruik twee passende 18650-cellen van hetzelfde type, dezelfde capaciteit en vergelijkbare leeftijd/laadtoestand. Controleer de polariteitsmarkeringen van de houder; vertrouw niet alleen op de draadkleuren.
3. Vervang bij twijfel beide cellen als paar. Meng geen oude en nieuwe cellen of verschillende celtypes.
4. De BMS beschermt het 2S-pakket, maar laadt de cellen niet op. Gebruik een geschikte lader voor het 2S-pakket en de aanwezige BMS. Laad niet via de USB-C-aansluiting van de ESP32 of via de step-downconverter.
5. Laad de accu niet op terwijl de robot ingeschakeld is. Laat een lithium-ionaccu tijdens het laden niet onbeheerd achter en gebruik geen beschadigde of abnormaal warme cellen.
6. Schakel na gebruik de hoofdschakelaar uit. Verwijder de accu voor langdurige opslag als de houder daarvoor bedoeld is.

## Inschakelen en uitschakelen

1. Zet de robot op de baan met de sensorarray boven de lijn.
2. Zet de hoofdschakelaar aan. De firmware start in stopstand; de motoren beginnen niet vanzelf te rijden.
3. Start met de externe drukknop of stuur via Bluetooth het commando `start`.
4. Stop met dezelfde drukknop of stuur `stop`.
5. Zet de hoofdschakelaar uit wanneer je klaar bent, de robot moet verplaatsen of je bedrading/onderdelen wilt aanraken.

De firmware leest de externe drukknop op GPIO4 met een interne pull-up. De knop moet normaal open zijn en tussen GPIO4 en GND aangesloten worden. De fysieke plaats van de knop hangt af van de montage; deze is niet als vaste positie vastgelegd. De BOOT- en EN-knoppen op de ESP32 zijn geen rij-startknoppen.

## Verbinden via Bluetooth

1. Schakel de robot in.
2. Zoek op een telefoon, tablet of computer naar het Bluetooth Classic-apparaat **LineViking** en maak verbinding.
3. Open een Bluetooth Classic SPP-seriële terminal. De USB-seriële monitor van de Arduino IDE is niet de bedieningsinterface van deze firmware.
4. Stel de terminal zo in dat elke verzonden regel eindigt met een carriage return (**CR**) of CR+LF. Zonder CR verwerkt de robot de opdracht niet.
5. Stuur `help` om de beschikbare opdrachten te zien.

De commando's zijn hoofdlettergevoelig; typ ze in kleine letters en gebruik spaties tussen opdracht en argumenten. Stuur telkens één opdracht per regel.

## Sensoren kalibreren

Kalibreer vóór het rijden en opnieuw wanneer de sensorhoogte, ondergrond, verlichting of sensorprint verandert.

1. Zet de robot stil en houd hem zo dat alle zes gebruikte sensoren tegelijk naar een gelijkmatig lichte/witte ondergrond kijken.
2. Stuur `calibrate white`. De firmware neemt per sensor 16 metingen en slaat het gemiddelde op.
3. Plaats daarna alle zes sensoren tegelijk boven een brede donkere/zwarte kaart of oppervlakte en stuur `calibrate black`.
4. Gebruik niet alleen de smalle lijn van het parcours als zwarte kalibratie-oppervlakte: die bedekt niet alle zes sensoren tegelijk.
5. Stuur `debug` en controleer of alle zes ruwe waarden verschillen tussen wit en zwart. De genormaliseerde waarde hoort ongeveer 0 op wit en 1000 op zwart te zijn.
6. Als de waarden niet veranderen of een sensor uitschiet, stop dan en controleer sensorvoeding, GND, LEDON, uitgangsbedrading, sensorhoogte en de volgorde van de sensoren.

De sensorwaarden worden opgeslagen in EEPROM en blijven dus na uitschakelen bewaard. De firmware leest zes kanalen; twee van de acht QTR-8A-kanalen worden niet gebruikt. Raadpleeg de [pinout](<../datasheets/pinout.md>) en het [elektrische schema](<../technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>) als je een aansluiting moet nalopen.

## Bluetooth-commando's

| Commando | Voorbeeld | Betekenis |
|---|---|---|
| `help` | `help` | Toont de opdrachtenlijst. |
| `start` | `start` | Start de lijnvolgregeling. |
| `stop` | `stop` | Stopt de motorbesturing. |
| `debug` | `debug` | Toont één momentopname van sensorwaarden, instellingen en motoruitvoer. Dit is geen doorlopende modus; er is geen `debug on/off`-commando. |
| `calibrate white` | `calibrate white` | Kalibreert alle zes sensoren op wit. |
| `calibrate black` | `calibrate black` | Kalibreert alle zes sensoren op zwart. |
| `set power <waarde>` | `set power 60` | Stelt de basissnelheid in van 0 tot 255. Begin laag; 255 is de maximale PWM-instelling. |
| `set threshold <waarde>` | `set threshold 500` | Stelt de sensordrempel in van 1 tot 999. |
| `set cycle <µs>` | `set cycle 1000` | Stelt de regellusperiode in microseconden in (1–1.000.000). |
| `set diff <waarde>` | `set diff 0.0` | Stelt de differentiële motorcorrectie in. |
| `set kp <waarde>` | `set kp 1.0` | Stelt de proportionele PID-term in. |
| `set ki <waarde>` | `set ki 0.0` | Stelt de integrale PID-term in. |
| `set kd <waarde>` | `set kd 0.0` | Stelt de afgeleide PID-term in. |

`debug` geeft onder andere de ruwe en genormaliseerde sensorwaarden, `position`, `threshold`, `pwr`, `diff`, `kp`, `ki`, `kd` en de motoruitvoer (`left`/`right`). Gebruik dit om te controleren wat de robot meet voordat je parameters wijzigt.

## Instellingen en afstellen

Op een lege EEPROM gebruikt de firmware deze beginwaarden:

| Parameter | Beginwaarde | Opmerking |
|---|---:|---|
| `cycle` | 1000 µs | Regellusperiode. |
| `power` | 100 | Basissnelheid, schaal 0–255. |
| `threshold` | 500 | Drempel op de genormaliseerde schaal 0–1000. |
| `kp` | 1.0 | Proportionele correctie. |
| `ki` | 0 | Integrale correctie. |
| `kd` | 0 | Afgeleide correctie. |
| `diff` | 0 | Differentieel tussen motoruitvoer. |

Eerder opgeslagen instellingen kunnen de beginwaarden vervangen. Gebruik `debug` om de actieve instellingen te zien. De repository bevat geen metingen die aantonen dat één vaste set instellingen op elke baan stabiel rijdt; pas instellingen daarom voorzichtig aan:

1. Kalibreer de sensoren eerst opnieuw.
2. Zet de robot op de baan en begin met een lage `power`, bijvoorbeeld `set power 60`.
3. Verander één parameter per keer. Als de robot slingert, verlaag dan eerst `power` of `kp`. Controleer bij het missen van bochten eerst de sensorvolgorde, kalibratie en mechanische uitlijning.
4. Pas `ki`, `kd` en `diff` pas aan als de basissnelheid en `kp` bruikbaar zijn.
5. Stuur `stop` voordat je een instelling wijzigt als de robot onvoorspelbaar rijdt.

Geldige parameterwijzigingen worden in EEPROM opgeslagen en blijven actief na een herstart.

## Normaal rijden

1. Controleer dat de baan schoon en vlak is en dat de sensorarray de donkere lijn kan onderscheiden van de lichte ondergrond.
2. Kalibreer als de lichtomstandigheden of baan sterk veranderd zijn.
3. Zet de robot op een recht stuk met de sensorarray gecentreerd boven de lijn.
4. Start de robot en laat voldoende vrije ruimte rondom. Houd de stopknop of de Bluetooth-terminal bereikbaar.
5. Stop de robot zodra hij de lijn verlaat, vastloopt of iemand/iets kan raken.
6. Verhoog de snelheid alleen in kleine stappen nadat hij betrouwbaar bochten en kruisingen volgt.

De firmware telt een kruising wanneer minstens vijf van de zes sensoren boven de drempel zitten. Rondetijdmeldingen worden via Bluetooth verstuurd. De exacte detectie kan afhangen van de breedte en het contrast van de lijn.

## Problemen oplossen

| Probleem | Wat te controleren |
|---|---|
| Robot verschijnt niet als Bluetooth-apparaat | Controleer dat hij ingeschakeld is en een klassieke ESP32-WROOM gebruikt; zoek opnieuw naar `LineViking`. |
| Verbonden, maar commando's werken niet | Stel CR of CR+LF als regeleinde in; typ kleine letters, bijvoorbeeld `start`. |
| Robot start niet met de knop | Controleer dat het een externe normaal-open knop tussen GPIO4 en GND is. Gebruik `start` via Bluetooth om de knop apart te testen. |
| Sensorwaarden zijn gelijk of blijven vast | Controleer VCC, GND, LEDON, analoge uitgangen, sensorhoogte en kalibratie; gebruik `debug`. |
| Robot rijdt van de lijn af | Stop, controleer sensororiëntatie en kanaalvolgorde, kalibreer wit/zwart opnieuw en verlaag zo nodig `power` of `kp`. |
| Eén motor draait de verkeerde kant op | Schakel uit en verwissel de twee motordraden op de betreffende TB6612-uitgang. |
| Geen motorbeweging | Controleer accuspanning/BMS, hoofdschakelaar, gemeenschappelijke GND, VM, 5 V op VCC en ESP32-signalen; STBY wordt door de firmware hoog gezet op GPIO16. |
| ESP32 herstart of driver/motor wordt warm | Stop en schakel uit. Controleer accuspanning onder belasting, motorstroom, kortsluiting en de directe VM-accuverbinding. Verhoog `power` niet verder voordat de oorzaak bekend is. |

## Documentatie

- [Instructable: opbouw en programmeren](<../instructable/readme.md>)
- [Pinout ESP32 en TB6612-module](<../datasheets/pinout.md>)
- [Elektrisch schema](<../technische tekeningen/elektronisch/Elektrisch schema Line Follower.pdf>)
- [Bill of materials](<../bill of materials/readme.md>)
