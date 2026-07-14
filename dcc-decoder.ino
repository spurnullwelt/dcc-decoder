#include <NmraDcc.h>

// DCC Eingang
#define DCC_PIN 2

// CV, in der die Basisadresse gespeichert wird
#define CV_BASEADDR 1

NmraDcc Dcc;

// 8 Ausgänge des Decoders
const uint8_t outputs[8] = { 5, 6, 7, 8, 9, 10, 11, 12 };

// Lernmodus-Variablen
bool learnMode = false;

// LED + Button für Lernmodus
#define LEARN_LED 13
#define LEARN_BUTTON 3

bool ledState = false;
unsigned long lastBlink = 0;

// Sendet ein ACK an die Zentrale
void notifyCVAck() {
  Serial.println("ACK gesendet!");
}

// Aktiviert oder deaktiviert den Lernmodus (Toggle)
void startLearnMode() {
  learnMode = !learnMode;  // An/Aus schalten
  
  if (learnMode) {
    Serial.println("Lernmodus aktiviert - warte auf DCC-Befehl...");
  } else {
    Serial.println("Lernmodus beendet");
  }
}

// Blinkende LED im Lernmodus
void blinkLearnLed() {
  if (!learnMode) {
    digitalWrite(LEARN_LED, LOW);
    return;
  }

  // LED blinkt alle 400 ms
  if (millis() - lastBlink > 400) {
    ledState = !ledState;
    digitalWrite(LEARN_LED, ledState);
    lastBlink = millis();
  }
}

// Prüft, ob der Lernknopf gedrückt wurde
void checkLearnButton() {
  if (!digitalRead(LEARN_BUTTON)) {
    delay(50);  // Entprellen
    if (!digitalRead(LEARN_BUTTON)) {
      startLearnMode();
      while (!digitalRead(LEARN_BUTTON));  // Warten bis losgelassen
      delay(200);
    }
  }
}

// Wird aufgerufen, wenn ein DCC-Zubehörbefehl empfangen wurde
void notifyDccAccTurnoutOutput(uint16_t Addr, uint8_t Direction, uint8_t OutputPower) {

  // LERNMODUS
  if (learnMode) {

    // Adresse prüfen
    if (Addr < 1 || Addr > 2044) {
      Serial.println("Ungültige Adresse empfangen - ignoriert");
      return;
    }

    // Adresse in CV speichern
    Dcc.setCV(CV_BASEADDR, Addr);
    delay(20);

    // Rücklesen
    uint16_t verify = Dcc.getCV(CV_BASEADDR);

    if (verify == Addr) {
      Serial.print("Neue Basisadresse gespeichert: ");
      Serial.println(Addr);
      notifyCVAck();
    } else {
      Serial.println("Fehler beim Schreiben der CV!");
    }

    learnMode = false;
    return;
  }

  // NORMALBETRIEB
  // Basisadresse aus CV lesen
  uint16_t baseAddr = Dcc.getCV(CV_BASEADDR);

  // Offset berechnen (0–3)
  int offset = Addr - baseAddr;

  if (offset < 0 || offset > 3) return;

  // Ausgang berechnen (0–7)
  int outIndex = offset * 2 + Direction;

  // Ausgang schalten
  digitalWrite(outputs[outIndex], OutputPower ? HIGH : LOW);

  // Debug-Ausgabe
  Serial.print("Addr: ");
  Serial.println(Addr);
  Serial.print("Output: ");
  Serial.println(outIndex);
  Serial.print("Power: ");
  Serial.println(OutputPower);
  Serial.println("----------------------------");
}

void setup() {
  Serial.begin(115200);
  Serial.println("8-fach DCC Decoder gestartet");

  // Ausgänge initialisieren
  for (int i = 0; i < 8; i++) {
    pinMode(outputs[i], OUTPUT);
    digitalWrite(outputs[i], LOW);
  }

  pinMode(LEARN_LED, OUTPUT);
  pinMode(LEARN_BUTTON, INPUT_PULLUP);

  // DCC Eingang aktivieren
  Dcc.pin(digitalPinToInterrupt(DCC_PIN), DCC_PIN, false);

  // Decoder initialisieren
  Dcc.init(
    MAN_ID_DIY,
    10,
    FLAGS_DCC_ACCESSORY_DECODER | FLAGS_OUTPUT_ADDRESS_MODE,
    0
  );

  // Falls CV leer ist → Standardadresse setzen
  if (Dcc.getCV(CV_BASEADDR) == 0xFF) {
    Dcc.setCV(CV_BASEADDR, 100);
  }
}

void loop() {
  Dcc.process();       // DCC Signale verarbeiten
  checkLearnButton();  // Lernknopf prüfen
  blinkLearnLed();     // LED steuern
}
