#include <Arduino.h>
#include <SimpleSerialShell.h>
#include <MFRC522.h>
#include <SPI.h>
#include "../../common/common_defs.h" //TODO need to be fixed
#include "../../common/common_functions.h"


MFRC522 mfrc522(10, 9); // SS pin 10, RST pin 9
MFRC522::MIFARE_Key key = { .keyByte = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} }; // Default key for MIFARE cards

//
enum class STATE {
    IDLE,
    CARD_IS_PRESENT,
};
//PFP
static STATE current_state = STATE::IDLE; //inital state
void state_machine(enum class STATE &state);


void setup() {
    //Serial
    Serial.begin(115200);
    SPI.begin();
    pinMode(LED_BUILTIN,OUTPUT);
    digitalWrite(LED_BUILTIN,0);

    mfrc522.PCD_Init();
    if(!mfrc522.PCD_PerformSelfTest()) {
        Serial.println("Self test failed");
    }else{
        Serial.println("Self test passed"); 
    }
    mfrc522.PCD_Init();
    delay(500);
    mfrc522.PCD_DumpVersionToSerial();
    delay(1000);
    Serial.println(sizeof(NexusCommand));
    delay(1000);
}
#define BUFFER_SIZE 16
static uint8_t commandInterfaceBuffer[sizeof(NexusCommand)];
static size_t bytesRead = 0;
void loop() {

    // uint8_t cmdBuffer[sizeof(NexusCommand)];
    // memset(cmdBuffer,0,sizeof(NexusCommand));

    while (Serial.available() > 0) {
        // Lies jedes Byte einzeln aus dem kleinen 64-Byte-Hardware-Puffer
        uint8_t b = Serial.read();
        
        if (bytesRead < sizeof(NexusCommand)) {
            commandInterfaceBuffer[bytesRead++] = b;
        }

        // Erst wenn unser EIGENER Buffer voll ist, verarbeiten wir
        if (bytesRead == sizeof(NexusCommand)) {
            // Debug-Ausgabe: Nutze Serial.print() für Text!
            NexusCommand* cmd = (NexusCommand*)commandInterfaceBuffer;
            Serial.println("\n--- Paket erhalten ---");
            Serial.print("Typ: "); Serial.println((uint8_t)cmd->type);
            Serial.print("CRC: "); Serial.println(cmd->crc8, DEC);

            // ECHO: Schicke das Paket binär zurück an Qt
            // Serial.write(commandInterfaceBuffer, sizeof(NexusCommand));
            bytesRead = 0; // Reset für das nächste Paket
        }
    }
    

    // Serial.println("Statemachine execution");
    // delay(1000);
    // state_machine(current_state);

}

void state_machine(enum STATE &state){


    switch (state){
    case STATE::IDLE:
        if(mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()){
            char buffer[16];
            memset(buffer,0,10);
            memcpy(buffer,mfrc522.uid.uidByte,mfrc522.uid.size);
            Serial.println((char)buffer);
        }else{

        }
        break;
    
    default:
        break;
    }

};
