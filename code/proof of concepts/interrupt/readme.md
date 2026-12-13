# Start/stop met hardware-interrupt — proof of concept

## Doel

Deze POC toont hoe een externe drukknop via een ESP32-hardware-interrupt een eenvoudige toepassing start en stopt. Een LED geeft de run-status weer. De drukknop werkt onafhankelijk van de USB-seriële verbinding en Bluetooth.

## Bestanden

| Bestand | Functie |
|---|---|
| [`start_stop_interrupt.ino`](start_stop_interrupt.ino) | Zelfstandige ESP32-sketch met interrupt, debounce, LED-cyclus en optionele bediening via Serial/Bluetooth. |
| [`schema_start_stop_interrupt.svg`](schema_start_stop_interrupt.svg) | Aansluitschema voor drukknop en externe LED. |

## Aansluitschema

![Aansluitschema voor de ESP32, drukknop en LED](schema_start_stop_interrupt.svg)

| Onderdeel | Aansluiting |
|---|---|
| Normaal open drukknop | Tussen GPIO 4 en GND |
| Externe LED | GPIO 13 → 220 Ω weerstand → LED-anode; LED-kathode → GND |

De knop gebruikt `INPUT_PULLUP`, dus er is geen externe pull-upweerstand nodig. Gebruik alleen 3,3V-logica; zet geen 5 V op een ESP32-GPIO. De POC gebruikt een externe LED op GPIO 13, niet de LEDON-aansluiting van de QTR-sensorarray.

## Werking

- De knop is actief laag. Een neergaande flank (`FALLING`) op GPIO 4 activeert de interrupt.
- De interruptservice routine zet alleen `buttonInterruptFlag`. De run-status, berichten en LED worden buiten de ISR in `loop()` verwerkt.
- Een softwaredebounce van 200 ms negeert snelle herhaalde triggers door contactdender.
- Na reset staat de toepassing stil. Een knopdruk wisselt tussen `running` en gestopt.
- Tijdens het draaien wisselt GPIO 13 elke ingestelde cyclus van toestand. In stoptoestand gaat de LED bij de volgende cycluscontrole uit.
- De standaardcyclustijd is 500.000 µs (0,5 s). De sketch bevat geen motorsturing of EEPROM-opslag.

## Uploaden en testen

1. Open [`start_stop_interrupt.ino`](start_stop_interrupt.ino) in Arduino IDE.
2. Selecteer een ESP32 DevKit V1 / ESP32 Dev Module en de juiste COM-poort.
3. Upload de sketch en open de Serial Monitor op **115200 baud**. Kies als regeleinde **Nieuwe regel**.
4. Typ `help`; de sketch toont de beschikbare opdrachten.
5. Typ `start` en controleer dat de LED knippert en de monitor `started` meldt. Typ `stop`; de LED gaat bij de volgende cycluscontrole uit en de monitor meldt `stopped`.
6. Druk de fysieke knop eenmaal in en laat hem los. Controleer dat de run-status omschakelt. Druk opnieuw om terug te schakelen.
7. Herhaal de knoptest en controleer dat contactdender niet meerdere start/stop-acties veroorzaakt.

De POC kan desgewenst ook Bluetooth Classic gebruiken. `USE_BLUETOOTH` staat standaard op `1`; verbind met **LineFollower-Basis** en gebruik dezelfde opdrachten als via Serial. Zet `USE_BLUETOOTH` op `0` als je een bord/core zonder Bluetooth Classic gebruikt.

## Opdrachten

| Opdracht | Werking |
|---|---|
| `help` | Toont de opdrachtlijst. |
| `start` | Start de cyclus en de LED-indicatie. |
| `stop` | Stopt de cyclus. |
| `set cycle <microseconden>` | Stelt de cyclustijd in van 1 tot en met 1.000.000 µs. |

Commando's zijn kleine letters; de sketch accepteert regels die eindigen op CR of LF.

## Aandachtspunten

- Laat de knop los bij het opstarten en houd de bedrading kort en stevig.
- De ISR doet bewust geen seriële uitvoer, Bluetooth-communicatie of langlopende verwerking.
- De debounce is softwarematig en wordt in de hoofdloop uitgevoerd.
- De LED wordt alleen tijdens de periodieke cyclus bijgewerkt; na `stop` kan het uitschakelen tot één cyclustijd duren.
- Deze sketch is een zelfstandige interruptdemo. De interruptimplementatie in het basisprogramma is in [`code/basis/cyclus.ino`](../../basis/cyclus.ino) te vinden; die sketch heeft daarnaast eigen Bluetooth- en EEPROM-functies.
