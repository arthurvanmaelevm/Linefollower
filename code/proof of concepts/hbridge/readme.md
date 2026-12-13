# H-brug - TB6612FNG proof of concept

## Doel

Deze proof of concept test of een ESP32 DevKit V1 met een TB6612FNG twee DC-motoren onafhankelijk kan aansturen, met instelbare draairichting en PWM-snelheid. De sketch doorloopt de tests automatisch; dit is geen lijnvolgerprogramma en er worden geen commando's via de seriële monitor ingelezen.

## Benodigdheden

- ESP32 DevKit V1 (ESP32-WROOM-32).
- TB6612FNG-motordriver-module.
- Twee DC-motoren.
- Geschikte motorvoeding en buckconverter voor 5 V-logica.
- Arduino IDE met ESP32 Arduino Core 3.x.
- USB-kabel voor upload en seriële uitvoer.

## Aansluitingen

| TB6612FNG-aansluiting | ESP32 / voeding | Functie |
|---|---|---|
| PWMA | GPIO 23 | PWM-snelheid motor A (linker motor) |
| AIN1 | GPIO 22 | Richting motor A |
| AIN2 | GPIO 21 | Richting motor A |
| PWMB | GPIO 19 | PWM-snelheid motor B (rechter motor) |
| BIN1 | GPIO 18 | Richting motor B |
| BIN2 | GPIO 17 | Richting motor B |
| STBY | GPIO 16 | Hoog = driver actief |
| VCC | Buckconverter-uitgang 5 V | Logische voeding driver |
| VM | Geschakelde, BMS-beschermde accu-plusrail | Motorvoeding |
| GND | Gemeenschappelijke GND | Verbind driver, ESP32, buckconverter en accu-min |
| A1/A2 (module-uitgangen) | Linker motor | Motor A |
| B1/B2 (module-uitgangen) | Rechter motor | Motor B |

De TB6612-uitgangen A1/A2 en B1/B2 gaan naar de motoren, nooit naar ESP32-GPIO's. Verbind de massa's met elkaar. Controleer de aansluitlabels op jouw module; module-indelingen kunnen verschillen.

**Voedingswaarschuwing:** in dit project gaat VM rechtstreeks naar de geschakelde, door de BMS beschermde accu-plusrail; VCC krijgt 5 V van de buckconverter. Een volledig geladen 2S-accu kan 8,4 V leveren, terwijl de opgegeven motoren 6 V zijn. Gebruik een geschikte motorvoeding of test voorzichtig en bewaak motorstroom en temperatuur. Houd rekening met de maximale stroom van de TB6612FNG en de module.

## Configuratie en upload

1. Verbind de ESP32 met USB en open [`POC_HBRUG.ino`](POC_HBRUG.ino) in Arduino IDE.
2. Selecteer een ESP32-bord, bijvoorbeeld **ESP32 Dev Module**, en de juiste COM-poort.
3. Gebruik ESP32 Arduino Core 3.x: de sketch gebruikt `ledcAttachChannel()` en de bijbehorende `ledcWrite(pin, duty)`-API.
4. Upload de sketch en open de Serial Monitor op **115200 baud**.
5. Zet de motoren vóór het inschakelen zo op dat de wielen vrij kunnen draaien. Houd handen, kabels en losse voorwerpen uit de buurt.

De PWM is ingesteld op 5 kHz met 8-bit resolutie. In de sketch zijn motor A en B gekoppeld aan PWM-kanalen 0 en 1. De duty-cycle loopt van 0 tot 255; de motorfuncties gebruiken positieve waarden voor één richting, negatieve voor de andere en 0 voor PWM uit.

## Automatische testcyclus

De ESP32 meldt elke stap in de Serial Monitor en voert de volgende reeks uit:

1. Linker motor vooruit op 50% gedurende 3 seconden.
2. Linker motor achteruit op 50% gedurende 3 seconden.
3. Rechter motor vooruit op 50% gedurende 3 seconden.
4. Rechter motor achteruit op 50% gedurende 3 seconden.
5. Beide motoren op 25% gedurende 3 seconden.
6. Beide motoren op 50% gedurende 3 seconden.
7. Beide motoren op 100% gedurende 3 seconden.
8. Linker motor op ongeveer 30% en rechter motor op 80% gedurende 5 seconden.
9. PWM naar beide motoren op 0; daarna 5 seconden wachten en de test herhalen.

De percentages zijn PWM-duty-cycles, geen gekalibreerde motorsnelheden. Werkelijke snelheid hangt onder andere af van motor, belasting, batterijspanning en wrijving. Als de draairichting niet overeenkomt met de melding, schakel de voeding uit en verwissel de twee draden van die motor.

## Wat de POC aantoont

Controleer tijdens het uitvoeren dat elke motor afzonderlijk kan draaien, dat de richting omkeert en dat beide motoren tegelijk verschillende PWM-waarden kunnen krijgen. De sketch genereert de testwaarden automatisch; er is geen interactieve snelheidsregeling of noodstop ingebouwd. Stop de test door de voeding uit te schakelen.

Bijgevoegde bestanden: [video-opname](c3859a63-7351-4f83-ad60-2b2f91fcf5f4.mp4) en [POC-document](POC_HBRUG.pdf).
