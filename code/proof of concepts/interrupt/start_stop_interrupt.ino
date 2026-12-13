/*
  Start/stop met hardware-interrupt - proof of concept (ESP32 DevKit V1)

  Een drukknop op GPIO 4 schakelt de run-status om via een hardware-interrupt.

  - De ISR zet alleen een vlag. Geen Serial, geen EEPROM, geen logica in de ISR.
  - loop() leest en wist de vlag, controleert of de knop nog LOW is, past een
    debounce van 200 ms toe en schakelt dan de run-status om.
  - Draait de cyclus, dan wisselt de LED op GPIO 13 elke cyclustijd van toestand.
    In stoptoestand wordt de LED bij de volgende cycluscontrole laag gezet.
  - Na reset staat de run-status op gestopt.

  Bediening via de seriële monitor (115200 baud, regeleinde "Nieuwe regel")
  en, indien beschikbaar, Bluetooth Classic (apparaatnaam "LineFollower-Basis"):
    start                      start de cyclus
    stop                       stopt de cyclus
    set cycle <microseconden>  cyclustijd instellen (1 - 1000000, standaard 500000)
    help                       toont deze lijst

  De drukknop werkt onafhankelijk van Bluetooth en de seriële poort.
  Zet USE_BLUETOOTH op 0 voor een bord of een core zonder Bluetooth Classic.

  Aansluitingen:
    Drukknop (normaal open): GPIO 4 <-> GND   (INPUT_PULLUP, geen externe weerstand)
    LED + weerstand 220 ohm: GPIO 13 -> 220 ohm -> LED anode, LED kathode -> GND
*/

#include <Arduino.h>

#define USE_BLUETOOTH 1

#if USE_BLUETOOTH
  #include "BluetoothSerial.h"
  #if !defined(CONFIG_BT_ENABLED)
    #error Bluetooth is niet ingeschakeld voor dit bord. Zet USE_BLUETOOTH op 0.
  #endif
  BluetoothSerial SerialBT;
  String btBuffer;
#endif

// ---------------------------------------------------------------- instellingen
const uint8_t buttonPin = 4;                  // actief laag, naar GND
const uint8_t ledPin    = 13;                 // externe LED met voorschakelweerstand
const unsigned long debounceMs = 200;         // negeert contactdender

// --------------------------------------------------------------------- status
volatile bool buttonInterruptFlag = false;    // enige schakelaar tussen ISR en loop()
bool running = false;                         // na reset: gestopt
unsigned long cycleTime = 500000UL;           // microseconden
unsigned long lastCycle = 0;                  // micros() van de laatste cycluscontrole
unsigned long lastPressMs = 0;                // millis() van de laatst geaccepteerde druk
bool ledState = false;
String serialBuffer;

// ------------------------------------------------------------------------ ISR
// Doet alleen het zetten van een vlag.
void IRAM_ATTR onButtonInterrupt() {
  buttonInterruptFlag = true;
}

// ------------------------------------------------------------------- uitvoer
void say(const String &msg) {
  Serial.println(msg);
#if USE_BLUETOOTH
  if (SerialBT.hasClient()) SerialBT.println(msg);
#endif
}

void setRunning(bool value) {
  running = value;
  say(running ? "started" : "stopped");
}

// ---------------------------------------------------------------- commando's
void handleLine(String line) {
  line.trim();
  if (line.length() == 0) return;

  if (line == "start") {
    setRunning(true);
  } else if (line == "stop") {
    setRunning(false);
  } else if (line.startsWith("set cycle ")) {
    long value = line.substring(10).toInt();
    if (value >= 1 && value <= 1000000L) {
      cycleTime = (unsigned long)value;
      say("cycle = " + String(value) + " us");
    } else {
      say("cycle moet tussen 1 en 1000000 microseconden liggen");
    }
  } else if (line == "help") {
    say("start | stop | set cycle <microseconden> | help");
  } else {
    say("Onbekend commando: " + line);
  }
}

void pollStream(Stream &stream, String &buffer) {
  while (stream.available() > 0) {
    char c = (char)stream.read();
    if (c == '\n' || c == '\r') {
      if (buffer.length() > 0) handleLine(buffer);
      buffer = "";
    } else if (buffer.length() < 64) {
      buffer += c;
    }
  }
}

// ------------------------------------------------------------------- de knop
// Wordt vanuit loop() aangeroepen: verwerkt hoogstens één knopactie per iteratie.
void handleButton() {
  if (!buttonInterruptFlag) return;
  buttonInterruptFlag = false;                      // vlag wissen

  unsigned long now = millis();
  if (now - lastPressMs < debounceMs) return;       // te snel na vorige druk: dender
  if (digitalRead(buttonPin) != LOW) return;        // knop niet meer ingedrukt: storing

  lastPressMs = now;
  setRunning(!running);
}

// ------------------------------------------------------------------- de LED
void updateCycle() {
  unsigned long now = micros();
  if (now - lastCycle < cycleTime) return;
  lastCycle = now;

  ledState = running ? !ledState : false;           // gestopt: LED laag bij deze controle
  digitalWrite(ledPin, ledState ? HIGH : LOW);
}

// -------------------------------------------------------------------- setup
void setup() {
  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  pinMode(buttonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(buttonPin), onButtonInterrupt, FALLING);

#if USE_BLUETOOTH
  SerialBT.begin("LineFollower-Basis");
#endif

  say("ready - druk op de knop of tik 'help'");
}

// --------------------------------------------------------------------- loop
void loop() {
  pollStream(Serial, serialBuffer);
#if USE_BLUETOOTH
  pollStream(SerialBT, btBuffer);
#endif

  handleButton();
  updateCycle();
}
