# Sensorarray - proof of concept

## Doel

Deze proof of concept controleert of zes analoge uitgangen van de sensorarray afzonderlijk kunnen worden uitgelezen en via de seriële monitor zichtbaar zijn. De ESP32-sketch geeft ruwe ADC-waarden weer; er wordt niet gekalibreerd, genormaliseerd of geïnterpoleerd. Dit is een sensorproef, geen lijnvolgerregeling.

## Bestanden

| Bestand | Doel |
|---|---|
| [`test_sensorarray_esp.ino`](test_sensorarray_esp.ino) | Zes analoge sensoren uitlezen met een ESP32 DevKit V1. Dit is de sketch voor de ESP32-opstelling. |
| [`test_sensorarray6A.ino`](test_sensorarray6A.ino) | Alternatieve test voor een Arduino Leonardo met analoge ingangen A0-A5. Niet gebruiken als ESP32-sketch. |

## ESP32-configuratie en aansluitingen

De ESP32-sketch gebruikt zes ADC1-ingangen. De volgorde in de uitvoer komt rechtstreeks overeen met de volgorde in `qtrPins`:

| Uitvoerpositie | ESP32-GPIO | ADC-kanaal |
|---|---:|---|
| 1 | GPIO 39 (VN) | ADC1_CH3 |
| 2 | GPIO 36 (VP) | ADC1_CH0 |
| 3 | GPIO 34 | ADC1_CH6 |
| 4 | GPIO 35 | ADC1_CH7 |
| 5 | GPIO 32 | ADC1_CH4 |
| 6 | GPIO 33 | ADC1_CH5 |

Sluit de zes analoge uitgangen van de sensorarray in deze volgorde aan. Verbind de GND van de sensorarray met GND van de ESP32. Voed de sensor volgens de documentatie van de exacte sensorversie. **ESP32-GPIO's zijn niet 5V-tolerant:** houd elke analoge uitgang binnen het toegestane ESP32-ingangsspanningsbereik (maximaal 3,3 V). Gebruik zo nodig een geschikte niveau-aanpassing of spanningsdeler.

GPIO 34-39 zijn input-only; dat is geschikt voor analoge ingangen. Alle zes gekozen sensorpinnen zijn ADC1-kanalen. GPIO 13 is daarnaast als uitgang geconfigureerd en wordt HIGH gemaakt onder de naam `ledonpin`. Als die pin is aangesloten op de LEDON-ingang van de sensorarray, controleer dan de polariteit en functie in de documentatie van jouw array.

## Uploaden en uitlezen

1. Open [`test_sensorarray_esp.ino`](test_sensorarray_esp.ino) in Arduino IDE.
2. Selecteer een ESP32-bord, bijvoorbeeld **ESP32 Dev Module**, en de juiste COM-poort.
3. Upload de sketch en open de Serial Monitor op **115200 baud**.
4. Houd de sensor boven een contrasterend oppervlak en controleer of de waarden per sensor veranderen.

De sketch stelt `analogReadResolution(12)` in en leest elke sensor afzonderlijk met `analogRead()`. Per meting verschijnt één regel met het voorvoegsel `QTR:` en zes tab-gescheiden ruwe waarden. De loop wacht daarna 50 ms, ongeveer 20 meetregels per seconde.

De waarden zijn ADC-tellingen, geen gekalibreerde spanning of afstand. Een 12-bit resultaat heeft een nominale codering van 0-4095; de bruikbare ingangsspanning en gemeten waarden hangen ook af van de ESP32-ADC-instellingen, sensoruitgang, voeding en lichtomstandigheden. De sketch stelt geen eigen ADC-attenuatie in en bewijst op zichzelf niet dat het volledige ADC-bereik wordt benut.

## Arduino Leonardo-variant

`test_sensorarray6A.ino` gebruikt A0-A5 en kan afzonderlijk op een Arduino Leonardo worden getest. Die sketch stelt geen 12-bit resolutie in; gebruik de juiste bordselectie en seriële poort voor de Leonardo. De ESP32-pinmapping hierboven geldt niet voor deze variant.

## Bewijs en grenzen

De bijgevoegde [opstellingsfoto 1](20261111_112628.jpg), [opstellingsfoto 2](20261111_112635.jpg), [testvideo](8efc14b8-5f1e-48e7-bbfb-8cb3479220d0.mp4) en [POC-document](<POC sensor array.pdf>) horen bij deze sensorproef. De code toont zes onafhankelijke ruwe uitlezingen; ze bevat geen meetresultaten, kalibratiecurves of automatische controle dat iedere sensor het volledige ADC-bereik doorloopt.
