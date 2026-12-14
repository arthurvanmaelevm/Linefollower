# Draadloze communicatie - BLE proof of concept

## Doel

Deze proof of concept demonstreert bidirectionele Bluetooth Low Energy-communicatie tussen een smartphone en een ESP32:

1. De smartphone schrijft een opdracht naar de ESP32.
2. De ESP32 voert die opdracht uit door de LED te schakelen.
3. De ESP32 stuurt het resultaat als BLE-notificatie terug naar de smartphone.

De sketch en de afbeeldingen staan samen in deze map. De sketch staat niet in een aparte submap.

## Benodigdheden

- ESP32 DevKit V1 of een ander ESP32-bord dat Bluetooth Low Energy ondersteunt.
- Arduino IDE met de ESP32 Arduino Core geïnstalleerd.
- Een smartphone met **nRF Connect for Mobile** (Nordic Semiconductor).
- USB-kabel voor voeding en upload.

De sketch gebruikt de BLE-library uit de ESP32 Arduino Core; installeer geen aparte BLE-library. De ESP32-radio en de ingebouwde LED op GPIO 2 volstaan voor deze test. Op borden zonder ingebouwde LED kan een externe LED met serieweerstand (220-330 ohm) tussen GPIO 2 en GND worden aangesloten.

De sketch gebruikt `String` voor BLE-waarden, zodat deze met ESP32 Arduino Core 2 en Core 3 compileert. Gebruik geen aparte `std::string`-conversie voor `setValue()` of `getValue()` in deze POC.

## Configuratie

| Instelling | Waarde |
|---|---|
| Arduino-sketch | [`POC_Wireless_Communication.ino`](POC_Wireless_Communication.ino) |
| BLE-apparaatnaam | `LineFollower-POC` |
| BLE-profiel | Nordic UART Service-compatibele GATT-service |
| Service UUID | `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` |
| RX-karakteristiek (gsm → ESP32) | `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` — schrijven |
| TX-karakteristiek (ESP32 → gsm) | `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` — notificaties |
| LED | GPIO 2, actief hoog |
| Seriële debug | 115200 baud |

De RX-karakteristiek aanvaardt gewone schrijfopdrachten. De TX-karakteristiek verstuurt antwoorden als notificaties; de app moet notificaties eerst inschakelen.

## Uploaden

1. Open `POC_Wireless_Communication.ino` in Arduino IDE.
2. Selecteer een geschikt ESP32-bord, bijvoorbeeld **ESP32 Dev Module**, en de juiste COM-poort.
3. Compileer en upload de sketch.
4. Open eventueel de Serial Monitor op 115200 baud. Bij het opstarten meldt de ESP32 dat de BLE-UART-POC klaar is.

## Gebruiksaanwijzing

1. Open **nRF Connect for Mobile** en scan naar BLE-apparaten.
2. Selecteer **LineFollower-POC** en maak verbinding.
3. Open de service met UUID `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`.
4. Schakel **Notifications** in op de TX-karakteristiek (`...0003...`).
5. Schrijf een tekstcommando naar de RX-karakteristiek (`...0002...`). Gebruik UTF-8/tekst en schrijf zonder terminator; eventueel toegevoegde CR/LF wordt genegeerd.
6. Bekijk de notificatie op TX en controleer tegelijk de LED op het ESP32-bord.

| Naar RX schrijven | Actie op ESP32 | Verwachte TX-notificatie |
|---|---|---|
| `ON` | Zet de LED aan. | `OK LED ON` |
| `OFF` | Zet de LED uit. | `OK LED OFF` |
| `TOGGLE` | Wisselt de LED-toestand om. | `OK LED ON` of `OK LED OFF` |
| `STATUS` | Verandert de LED niet. | `LED ON` of `LED OFF` |
| Andere tekst | Geen LED-actie. | `ERROR Use ON, OFF, TOGGLE or STATUS` |

Opdrachten zijn niet hoofdlettergevoelig. Met `STATUS` kan je controleren dat een antwoord van ESP32 naar de app terugkomt zonder de LED-toestand te veranderen. Na verbreken van de verbinding start de ESP32 BLE-advertising opnieuw.

## Controleren van duplexcommunicatie

Een geslaagde test toont beide richtingen:

- **Gsm → ESP32:** de app schrijft `ON`, `OFF` of `TOGGLE` naar de RX-karakteristiek en de LED verandert.
- **ESP32 → gsm:** de app ontvangt het bijbehorende antwoord als notificatie op TX. `STATUS` controleert de teruggaande richting afzonderlijk.

De bestaande [eerste afbeelding](1c396ddc-0f9d-4c9d-8b0c-17e6107fe24b.jpg) en [tweede afbeelding](683d99d7-34f1-4750-86bd-f65a5f76aadc.jpg) tonen de oorspronkelijke BLE-scan/discovery. Ze bewijzen op zichzelf geen uitwisseling van berichten. Vervang of vul ze na een test op echte hardware aan met schermafbeeldingen waarop de verbonden service, ingeschakelde TX-notificaties en een ontvangen antwoord zichtbaar zijn.

## Opmerkingen

- Deze POC is bedoeld voor demonstratie en heeft geen BLE-authenticatie of encryptie op applicatieniveau.
- GPIO 2 is gebruikelijk als onboard-LED-pin op ESP32 DevKit V1-borden, maar controleer de pinout van andere bordvarianten.
- De sketch is verplaatst naar deze map naast de README en afbeeldingen: `code/proof of concepts/wireless communication/`.
- De bestaande afbeeldingen zijn niet aangepast. Er is voor deze wijziging geen live BLE-verbinding met een ESP32 uitgevoerd; bevestig de werking door de sketch te compileren, te uploaden en de stappen hierboven te testen.
