# Code-Review (2026-11-22)

Alle Stellen sind im Code als `REVIEW(n)` markiert (`git grep -n REVIEW`). Geprüft durch Lesen und Bauen (Qt 6.12, PlatformIO), nicht auf Hardware.

## 1. Baut nicht (zuerst beheben)
| Nr. | Datei | Problem |
|---|---|---|
| 11 | `firmware/platformio.ini` | `pio run` bricht ab: Unity in `lib_deps` (unity_config.h fehlt) |
| 26 | `gui/mainwindow.cpp` | `SELECTOR` existiert nicht → GUI kompiliert nicht |
| 33 | `gui/test/CMakeLists.txt` | Widgets/SerialPort nicht gesucht → CMake-Fehler |
| 34 | `gui/test/tst_uitest.cpp` | Header für NexusCommand/CRC auskommentiert |

## 2. Fehler in der Logik
1 (256 vs. uint8_t, RAM auf dem Uno), 35 (doppeltes delete im Test), 36 (CRC-Test kann nie fehlschlagen), 32 (Kabel ziehen → GUI zeigt weiter „Connected“).

## 3. Protokoll festlegen (größter Hebel)
5 (variable Rahmenlänge), 6 (Präambel in beide Richtungen), 7 (Key A/B), 8 (Sequenznummer), 4 (Fehlercodes), 2 (Sektor als Zahl). Ergebnis in `PROTOCOL.md` schreiben, die Datei ist noch leer. Entscheiden: Text-Shell (README) oder Binärprotokoll (common_defs.h), siehe 18.

## 4. Struktur und Tests
20 (Logik in eigene Bibliothek, App + Tests nutzen sie), 12 (native-Tests in PlatformIO), 9 (CRC dokumentieren, Prüfwert 0xA1), 21/30 (Empfangen und Rahmen bauen), 14/18 (Zustandsmaschine wie im Diagramm).

## 5. Kleinkram
3, 10, 13, 15, 16 (F()-Makro), 17, 19, 22–25, 27–29, 31.

Außerdem im README: „Optimiert für nRF5340 / Arduino“, gebaut wird aber nur für den Arduino Uno. Und die beschriebenen Textbefehle (`READ_BLOCK:4`) gibt es noch nicht.
