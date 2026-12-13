# Start/stop met hardware-interrupt - proof of concept

## Doel

Deze proof of concept demonstreert hoe een externe drukknop de run-status van een ESP32-toepassing kan omschakelen via een hardware-interrupt. De interruptservice routine doet alleen het zetten van een vlag; de start-/stopactie zelf wordt later in de hoofdloop afgehandeld.

## Implementatie

Er staat momenteel geen aparte sketch in deze POC-map. De werkende implementatie staat in [`cyclus.ino`](../../basis/cyclus.ino), als onderdeel van het [basisprogramma](../../basis/readme.md). Die sketch gebruikt ook Bluetooth, EEPROM en een LED-cyclus; dit zijn extra onderdelen van de basisfirmware en geen vereiste van het interruptprincipe zelf.

De relevante instellingen en werking zijn:

- Drukknop op **GPIO 4**, ingesteld als `INPUT_PULLUP`.
- Sluit een normaal open drukknop tussen GPIO 4 en GND aan.
- De neergaande flank (`FALLING`) activeert de interrupt.
- De ISR zet alleen `buttonInterruptFlag`; er wordt geen seriële uitvoer, EEPROM-toegang of applicatielogica vanuit de ISR uitgevoerd.
- De hoofdloop leest en wist de vlag, controleert of de knop nog ingedrukt is en past daarna de run-status aan.
- Een debouncecontrole van **200 ms** negeert snelle herhaalde triggers door contactdender.
- De run-status begint na reset op gestopt. Wanneer de cyclus draait, knippert de LED op GPIO 13 volgens de ingestelde cyclustijd; in stoptoestand wordt die uitgang laag gezet bij de volgende cycluscontrole.

## Aansluitschema in tekst

```text
ESP32 DevKit V1             Drukknop
GPIO 4  -------------------- contact 1
GND     -------------------- contact 2
```

Er is geen externe pull-upweerstand nodig: `INPUT_PULLUP` activeert de interne pull-up van de ESP32. Laat de knop los bij het opstarten. Gebruik geen 5 V op GPIO 4; ESP32-GPIO's zijn niet 5V-tolerant.

## Opbouwen en testen

1. Sluit de knop tussen GPIO 4 en GND aan.
2. Open `code/basis/cyclus.ino` in Arduino IDE, selecteer een geschikt ESP32-bord en upload de sketch.
3. Maak via Bluetooth Classic verbinding met **LineFollower-Basis** om meldingen te ontvangen.
4. Druk de knop eenmaal in en laat hem los. De sketch meldt `started`; de LED op GPIO 13 begint met de ingestelde cyclus te wisselen.
5. Druk opnieuw. De sketch meldt `stopped`; de LED wordt bij de volgende cycluscontrole laag gezet.
6. Herhaal de test meerdere keren en controleer dat één druk één omschakeling veroorzaakt. Vergelijk desgewenst met `start` en `stop` via Bluetooth.

De Bluetooth-verbinding is alleen nodig om de meldingen te bekijken; de drukknop werkt onafhankelijk daarvan. De ingestelde cyclustijd is standaard 500.000 microseconden en kan via de Bluetooth-opdracht `set cycle <microseconden>` worden gewijzigd.

## Beperkingen

- Deze POC-map bevat geen zelfstandige sketch of apart elektrisch schema; de test gebruikt de volledige basisfirmware uit [`code/basis/`](../../basis/).
- De knop is actief laag en gebruikt een neergaande flank. Een andere knopbedrading vereist een aangepaste interruptflank en mogelijk een andere ingangconfiguratie.
- De softwaredebounce gebeurt in de hoofdloop, niet in de ISR. Een interrupt zet alleen een vlag; de hoofdloop verwerkt maximaal één pending knopactie per iteratie.
- De stopactie zet de LED niet vanuit de ISR uit. De LED-uitgang wordt bijgewerkt wanneer de volgende cycluscontrole plaatsvindt.
