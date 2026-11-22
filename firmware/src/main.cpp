#include <Arduino.h>
#include <SimpleSerialShell.h>
#include <MFRC522.h>
#include <SPI.h>


// REVIEW(13): Dieser Konstruktor ist in der Bibliothek veraltet (Compiler-Warnung). Neue Form laut Bibliothek: MFRC522(MFRC522_BUS_DEVICE). Pins als benannte Konstanten (constexpr uint8_t PIN_SS = 10).
MFRC522 mfrc522(10, 9); // SS pin 10, RST pin 9
MFRC522::MIFARE_Key key = { .keyByte = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} }; // Default key for MIFARE cards

//
// REVIEW(14): Das Zustandsdiagramm in Diagrams.md hat SCAN, AUTH, READ, WRITE, UNAUTH, hier gibt es nur IDLE. Zustände aus dem Diagramm übernehmen. Wichtig im UNAUTH-Zustand: PICC_HaltA() und PCD_StopCrypto1(), sonst klappt die nächste Karte nicht.
enum class STATE {
    IDLE,
};
//PFP
static STATE current_state = STATE::IDLE; //inital state
// REVIEW(15): `enum class STATE &` erzeugt eine Compiler-Warnung, einfach `STATE &state` schreiben (auch unten bei der Definition gleich halten). Da current_state ohnehin global ist, kann der Parameter auch ganz entfallen.
void state_machine(enum class STATE &state);


void setup() {
    //Serial
    Serial.begin(115200);
    SPI.begin();

    mfrc522.PCD_Init();
    if(!mfrc522.PCD_PerformSelfTest()) {
        // REVIEW(16) [AVR-RAM]: Konstante Texte mit F() schreiben: Serial.println(F("Self test failed")). Ohne F() landen alle Texte im 2-KB-RAM des Uno.
        Serial.println("Self test failed");
    }else{
        Serial.println("Self test passed"); 
    }
    // REVIEW(17): Das zweite PCD_Init() ist richtig (nach dem Selbsttest muss neu initialisiert werden), aber ohne Kommentar sieht es wie ein Versehen aus. Kommentar ergänzen.
    mfrc522.PCD_Init();
    delay(500);
    mfrc522.PCD_DumpVersionToSerial();
}

void loop() {
    // REVIEW(18): Hier fehlt der Empfang: Bytes von Serial lesen, auf Präambel synchronisieren, Länge und CRC prüfen, mit Timeout verwerfen. Nicht blockierend arbeiten (kein Serial.readBytes mit langem Timeout), sonst hängt die Zustandsmaschine. SimpleSerialShell (Text) und binäres Protokoll passen nicht zusammen: für eins entscheiden, das README beschreibt noch Textbefehle.
    //TODO wait for shell command

    state_machine(current_state);

}

void state_machine(enum STATE &state){

    switch (state){
    case STATE::IDLE:
        /* code */
        if(mfrc522.PICC_IsNewCardPresent()){

        }else{

        }
        break;
    
    default:
        break;
    }

};
