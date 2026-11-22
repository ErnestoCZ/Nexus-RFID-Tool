#ifndef COMMON_DEFS_H
#define COMMON_DEFS_H
#include <stdint.h>

// REVIEW(1) [FEHLER]: data_size ist uint8_t (max. 255), MAX_DATA_LEN ist 256: ein voller Puffer lässt sich gar nicht angeben. Außerdem: Ein MIFARE-Block hat 16 Byte, ein Sektor 64 Byte. Und NexusCommand + NexusResponse belegen zusammen ca. 530 Byte, der Arduino Uno hat nur 2 KB RAM. Vorschlag: MAX_DATA_LEN 64 (ein Sektor) oder kleiner.
#define MAX_DATA_LEN 256

// REVIEW(2) [Vereinfachen]: Ein Enum-Wert pro Zahl (ZERO..FIFTEEN) bringt wenig. Einfacher: `uint8_t sector` (0..15) und eine Konstante `SECTOR_ALL = 0xFF`. Dann passt es auch für MIFARE 4K (40 Sektoren) ohne Enum-Umbau.
enum class SECTOR: uint8_t{
    ZERO,
    ONE,
    TWO,
    // REVIEW(3) [Tippfehler]: TREE -> THREE (auch in BLOCK).
    TREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    ELEVEN,
    TWELVE,
    THIRTEEN,
    FOURTEEN,
    FIFTEEN,
    ALL,
};
enum class BLOCK: uint8_t{
    ZERO,
    ONE,
    TWO,
    // REVIEW(3): TREE -> THREE.
    TREE,
    ALL,
};

enum class COMMAND_TYPE: uint8_t{
    TEST,
    READ,
    WRITE,
    RESP,
};

// REVIEW(4): Nur OK/ERROR reicht beim Debuggen nicht. Vorschlag: NO_CARD, AUTH_FAILED, CRC_ERROR, INVALID_ARGS, TIMEOUT. Dann zeigt die GUI, *was* schiefging.
enum class COMMAND_STATUS: uint8_t{
    OK,
    ERROR,
};
// REVIEW(5) [Protokoll]: Feste Rahmen mit 256-Byte-Datenfeld heißt: jedes Kommando schickt ~267 Byte, auch wenn 1 Byte genügt. Besser variabel: [Präambel][Typ][Sektor][Block][Key 6][Länge][Daten: Länge Byte][CRC]. CRC nur über die tatsächlich gesendeten Bytes. Beschreiben in PROTOCOL.md (die Datei ist noch leer).
//Command and Response may be included in one union type
#pragma pack(push,1)
struct NexusCommand{
    // REVIEW(6): Schreibweise preemble -> preamble. Die Antwort hat keine Präambel: Kommt ein Byte verloren, findet die GUI den Anfang der nächsten Antwort nicht wieder. Beide Richtungen gleich aufbauen, z.B. 0xAA für Kommandos, 0x55 für Antworten.
    uint8_t preemble = {0xAA};
    COMMAND_TYPE type = {COMMAND_TYPE::TEST};
    SECTOR sector = {SECTOR::ZERO};
    BLOCK block = {BLOCK::ZERO};
    // REVIEW(7): Es fehlt die Angabe Key A oder Key B (MIFARE kennt beide, PCD_Authenticate braucht das). Vorschlag: Feld `uint8_t key_type`.
    uint8_t key[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF}; // contains default key
    uint8_t data_size = {0};
    uint8_t data[MAX_DATA_LEN] = {0};
    uint8_t crc8 = {0};
};
#pragma pack(pop)
#pragma pack(push,1)
// REVIEW(8): Ohne laufende Nummer (`uint8_t seq`) kann die GUI eine Antwort nicht eindeutig einem Kommando zuordnen, z.B. nach einem Timeout. Die Antwort sollte die Nummer des Kommandos zurückschicken.
struct NexusResponse{

    COMMAND_TYPE type = {COMMAND_TYPE::RESP};
    COMMAND_STATUS status = {COMMAND_STATUS::ERROR};
    SECTOR sector = {SECTOR::ZERO};
    BLOCK block = {BLOCK::ZERO};
    uint8_t data_size = {0};
    uint8_t data[MAX_DATA_LEN] = {0};
    uint8_t crc8 = {0};
};
#pragma pack(pop)


#endif // COMMON_DEFS_H
