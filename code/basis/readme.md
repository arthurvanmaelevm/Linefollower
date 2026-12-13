# Basisprogramma

## Doel

Dit ESP32-template laat zien hoe je een eenvoudige taak volgens een instelbare cyclus uitvoert, opdrachten via Bluetooth ontvangt, instellingen in EEPROM bewaart en de cyclus met een knop start of stopt. Als voorbeeld laat het programma de ingebouwde/aangesloten LED knipperen. Het is een basisprogramma en bevat geen lijnvolg- of motoraansturing.

## Bestanden

| Bestand | Functie |
|---|---|
| [`cyclus.ino`](cyclus.ino) | Hoofdprogramma: Bluetooth, opdrachten, cyclus, LED, knop en EEPROM. |
| [`SerialCommand.h`](SerialCommand.h) en [`SerialCommand.cpp`](SerialCommand.cpp) | Lezen en opdelen van opdrachten die met een carriage return (`CR`) eindigen. |
| [`EEPROMAnything.h`](EEPROMAnything.h) | Hulpfuncties om een parameterstructuur byte voor byte in EEPROM te lezen en te schrijven. |

## Benodigdheden en uploaden

- Een ESP32-bord met ondersteuning voor Bluetooth Classic, zoals een ESP32 DevKit V1.
- Arduino IDE met de ESP32-board package.
- Selecteer het juiste ESP32-bord en de bijbehorende seriële uploadpoort.
- Open `cyclus.ino` en compileer/upload het programma.

`BluetoothSerial` en `EEPROM` komen uit de ESP32 Arduino-core. De `SerialCommand`-bestanden zijn in deze map opgenomen.

## Bluetooth bedienen

Na het opstarten maakt de ESP32 de Bluetooth Classic-verbinding zichtbaar als **LineFollower-Basis**. Verbind vanaf een laptop of smartphone en stuur opdrachten als tekst. Elke opdracht moet eindigen op een carriage return (`CR`). De parser gebruikt spaties tussen de opdracht en argumenten.

| Opdracht | Werking |
|---|---|
| `help` | Toont de ondersteunde opdrachten. |
| `set cycle <microseconden>` | Stelt de cyclustijd in en probeert die in EEPROM op te slaan. |
| `debug on` | Schakelt periodieke statusinformatie in. |
| `debug off` | Schakelt periodieke statusinformatie uit. |
| `debug` | Toont de huidige debugstatus en cyclustijd. |
| `start` | Start de cyclus. |
| `stop` | Stopt de cyclus en schakelt de LED uit bij de volgende cyclus. |

Voorbeeld: `set cycle 500000` stelt de cyclus in op 500.000 microseconden (0,5 seconde). De geldige invoer is 1 tot en met 1.000.000 microseconden. De standaardwaarde is 500.000 microseconden.

Wanneer debug actief is, stuurt de ESP32 ongeveer eenmaal per seconde de cyclustijd, de run-status en de gemeten verwerkingstijd via Bluetooth.

## Knop en LED

- **LED:** GPIO 13. Terwijl de cyclus actief is, wisselt de uitgang elke cyclus van toestand. Met de standaardcyclus van 500 ms duurt een volledige aan-uitperiode ongeveer 1 seconde.
- **Start/stopknop:** sluit een normaal open drukknop aan tussen GPIO 4 en GND. De pin is ingesteld als `INPUT_PULLUP`.
- Een neergaande flank op GPIO 4 activeert een interrupt. De interrupt zet alleen een vlag; de start-/stopactie gebeurt daarna in `loop()`. Er is een debouncecontrole van 200 ms.
- Bij het opstarten staat de cyclus stil (`run = false`) en is debug uitgeschakeld.

## EEPROM

Bij `setup()` reserveert `EEPROM.begin()` voldoende ruimte voor de parameters. Het programma bewaart de cyclustijd samen met een herkenningswaarde, zodat ongeldige of niet-geïnitialiseerde data wordt herkend. Bij ongeldige data wordt de standaardcyclus van 500.000 microseconden ingesteld en opgeslagen. Een nieuwe waarde wordt na `set cycle` met `EEPROM.commit()` naar flash geschreven.

Als EEPROM niet kan worden geïnitialiseerd, gebruikt het programma de standaardwaarde in RAM en meldt het dat instellingen niet bewaard kunnen worden. Als een wijziging niet kan worden opgeslagen, meldt het programma dat expliciet; de nieuwe waarde is dan wel tijdens de huidige voedingssessie ingesteld. De run-status en debugstatus worden niet in EEPROM bewaard.

## Werking van de cyclus

De hoofdloop controleert de verstreken tijd met `micros()`. Zodra de ingestelde periode verstreken is, wordt het vorige cyclustijdstip bijgewerkt. Als `run` actief is, wordt GPIO 13 omgeschakeld; anders wordt de LED-uitgang laag gezet. De cyclus is dus een eenvoudig voorbeeld waarop je eigen periodieke taken kunt aansluiten.

## Beperkingen

- Dit programma is een template; het leest geen lijnsensoren en stuurt geen motoren aan.
- De LED wordt alleen bijgewerkt wanneer de volgende cycluscontrole plaatsvindt. Na `stop` kan het daarom tot één cyclustijd duren voordat de uitgang laag wordt gezet.
- Er is geen expliciete Bluetooth-verliesbeveiliging of automatische herstartlogica opgenomen.
- Kies voor Bluetooth Classic een ESP32-variant die dit ondersteunt; niet elke ESP32-familievariant biedt Bluetooth Classic.
- Een USB-seriële monitor is niet de bedieningsinterface in deze sketch: opdrachten en meldingen lopen via `BluetoothSerial`.

Voor de afzonderlijke, uitgewerkte lijnvolgerfirmware, zie [de finale sketch](<../finaal/Eind_code_sensor_uit_lezen_optimaal/Eind_code_sensor_uit_lezen_optimaal.ino>).
