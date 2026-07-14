# DCC-Decoder

8-fach DCC Decoder für Modelleisenbahn-Zubehör

## Features
- 8 Ausgänge schaltbar
- Lernmodus für Adressenprogrammierung
- LED-Feedback (blinkt im Lernmodus)
- DCC-Signalverarbeitung

## Hardware
- **Mikrocontroller:** Arduino Nano kompatibel (LGT8F328P-32)
- **DCC-Eingang:** Pin 2
- **8 Ausgänge:** Pins 5-12
- **Lern-LED:** Pin 13
- **Lern-Schalter:** Pin 4

## Lernmodus
1. Lern-Schalter drücken → LED blinkt
2. DCC-Befehl senden (Zentrale)
3. Adresse wird gespeichert
4. Lern-Schalter nochmal drücken → Lernmodus aus

## Änderungen in dieser Version
- ✅ Pin-Konflikte behoben (Lern-Schalter auf Pin 4)
- ✅ notifyCVAck() implementiert
- ✅ Lernmodus jetzt unbegrenzt (kein Timeout mehr)
- ✅ Toggle-Logik für Lernmodus
- ✅ Dokumentiert für LGT8F328P-32
