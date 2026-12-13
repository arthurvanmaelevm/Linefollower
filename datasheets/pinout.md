# Pinout ESP32 DevKit V1 en TB6612-module

Deze pinout hoort bij het ESP32-WROOM-32 DevKit V1 met USB-C uit de stuklijst en de TB6612FNG-module van Otronic. Controleer altijd de opschriften op je eigen bord; clones kunnen kleine verschillen hebben.

## ESP32 DevKit V1

De twee rijen hieronder volgen de pinopschriften op het Otronic-bord. De labels `Dxx` betekenen GPIO `xx`.

| Bordlabel | GPIO / functie |
|---|---|
| VIN | Voedingspin VIN |
| 3V3 | 3,3 V-voedingspin |
| GND | Massa |
| EN | Chip enable/reset |
| VP | GPIO36, ADC1_CH0, alleen input |
| VN | GPIO39, ADC1_CH3, alleen input |
| D34 | GPIO34, ADC1_CH6, alleen input |
| D35 | GPIO35, ADC1_CH7, alleen input |
| D32 | GPIO32, ADC1_CH4, touch 9 |
| D33 | GPIO33, ADC1_CH5, touch 8 |
| D25 | GPIO25, ADC2_CH8, DAC1 |
| D26 | GPIO26, ADC2_CH9, DAC2 |
| D27 | GPIO27, ADC2_CH7, touch 7 |
| D14 | GPIO14, ADC2_CH6, touch 6 |
| D12 | GPIO12, ADC2_CH5, touch 5, boot-strappingpin |
| D13 | GPIO13, ADC2_CH4, touch 4 |
| D15 | GPIO15, ADC2_CH3, touch 3, boot-strappingpin |
| D2 | GPIO2, ADC2_CH2, touch 2, boot-strappingpin |
| D4 | GPIO4, ADC2_CH0, touch 0 |
| RX2 | GPIO16, standaard UART2-RX |
| TX2 | GPIO17, standaard UART2-TX |
| D5 | GPIO5, boot-strappingpin |
| D18 | GPIO18, standaard SPI-klok (SCK) |
| D19 | GPIO19, standaard SPI-MISO |
| D21 | GPIO21, standaard I2C-SDA |
| RX0 | GPIO3, UART0-RX; gedeeld met USB-serieel/programmeren |
| TX0 | GPIO1, UART0-TX; gedeeld met USB-serieel/programmeren |
| D22 | GPIO22, standaard I2C-SCL |
| D23 | GPIO23, standaard SPI-MOSI |

De BOOT-knop gebruikt GPIO0 (ADC2_CH1, touch 1); GPIO0 staat niet op de headerlijst hierboven. GPIO6–GPIO11 zijn voor het flashgeheugen gereserveerd en zijn niet als gewone GPIO's te gebruiken.

### ADC en pinbeperkingen

- **ADC1:** GPIO32–GPIO39. Op de headers zijn GPIO32, 33, 34, 35, 36 (VP) en 39 (VN) beschikbaar. ADC1 is de aangewezen keuze voor analoge metingen wanneer Wi-Fi actief kan zijn.
- **ADC2:** GPIO0, 2, 4, 12–15 en 25–27. Op dit bord zijn GPIO0 (BOOT), 2, 4, 12–15 en 25–27 beschikbaar. ADC2-metingen conflicteren met Wi-Fi-gebruik; gebruik dan ADC1.
- **Alleen input:** GPIO34–GPIO39. Van deze zes ESP32-pinnen zijn GPIO34, 35, 36 en 39 op dit bord uitgebroken; GPIO37 en 38 zitten niet op de header. Input-only-pinnen kunnen geen output aansturen en hebben geen interne pull-up of pull-down.
- **Boot-strapping:** GPIO0, 2, 5, 12 en 15 beïnvloeden de opstartmodus. Houd externe circuits van deze pinnen weg die tijdens reset een ongewenst niveau kunnen afdwingen.

De zes sensoringangen in de huidige sketch (GPIO39, 36, 34, 35, 32 en 33) zijn allemaal ADC1-pinnen. De pinnen die de sketch voor de TB6612 gebruikt, staan hieronder; zie ook de [finale sketch](<../code/finaal/Eind_code_sensor_uit_lezen_optimaal/Eind_code_sensor_uit_lezen_optimaal.ino>).

## TB6612FNG-module

De module heeft de onderstaande aansluitingen. De signaalnamen zijn de opschriften op de module; `A1/A2` en `B1/B2` zijn de motoraansluitingen.

| Modulelabel | Functie | Aansluiting in de finale sketch |
|---|---|---|
| VM | Voeding voor de motoren | Motorvoeding |
| VCC | Logische voeding (2,7–5,5 V) | 5 V-uitgang van de buckconverter |
| GND (2 pinnen) | Gemeenschappelijke massa | ESP32 GND en motorvoeding GND |
| A1, A2 | Uitgangen voor motor A | Linkermotor |
| B1, B2 | Uitgangen voor motor B | Rechtermotor |
| PWMA | PWM/snelheidsingang kanaal A | ESP32 GPIO23 |
| AIN1 | Richtingsingang kanaal A | ESP32 GPIO22 |
| AIN2 | Richtingsingang kanaal A | ESP32 GPIO21 |
| STBY | Hoog = actief; laag = standby | ESP32 GPIO16 |
| BIN1 | Richtingsingang kanaal B | ESP32 GPIO18 |
| BIN2 | Richtingsingang kanaal B | ESP32 GPIO17 |
| PWMB | PWM/snelheidsingang kanaal B | ESP32 GPIO19 |

Verbind de GND van de ESP32, de module en de motorvoeding met elkaar. In dit ontwerp komt VCC van de buckconverter (5 V) en is VM rechtstreeks verbonden met de geschakelde, door de BMS beschermde accu-plusrail. STBY moet hoog zijn om de driver in te schakelen. De motoraansluitingen A1/A2 en B1/B2 zijn uitgangen; sluit ze niet aan op GPIO-pinnen. De motoren zijn opgegeven als 6 V; een volledig geladen 2S-pakket kan 8,4 V leveren, dus controleer motorstroom en temperatuur bij gebruik.

## Bronnen

- [Otronic: ESP32 USB-C WROOM 4Mb DevKit V1](https://www.otronic.nl/nl/esp32-usb-c-wroom-4mb-devkit-v1-board-met-wifi-bluetooth-en-dual-core-processor) — bordvariant en foto met headerlabels.
- [Espressif: ESP32-DevKitC V4 gebruikersgids](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html) — functies van de ESP32-headerpinnen. De fysieke headerindeling van de hier gebruikte clone kan afwijken.
- [Espressif: GPIO & RTC GPIO](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html) — ADC-kanalen, input-only-pinnen, flash- en bootstrappingbeperkingen en ADC2/Wi-Fi-beperking.
- [Otronic: TB6612FNG motorstuurmodule](https://www.otronic.nl/nl/motorstuurmodule-tb6612fng-voor-arduino) — modulefoto, aansluitingen en voedingsinformatie.
- [TB6612FNG-datasheet](TB6612FNG.pdf) — elektrische eigenschappen en gedrag van de driverchip.
- [Finale sketch](<../code/finaal/Eind_code_sensor_uit_lezen_optimaal/Eind_code_sensor_uit_lezen_optimaal.ino>) — GPIO-toewijzingen van sensoren, knop en motordriver.
