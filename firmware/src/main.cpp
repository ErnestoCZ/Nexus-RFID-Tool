#include <Arduino.h>
#include <SimpleSerialShell.h>
#include <MFRC522.h>
#include <SPI.h>


MFRC522 mfrc522(10, 9); // SS pin 10, RST pin 9
MFRC522::MIFARE_Key key = { .keyByte = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} }; // Default key for MIFARE cards

//
enum class STATE {
    IDLE,
};
//PFP
static STATE current_state = STATE::IDLE; //inital state
void state_machine(enum class STATE &state);


void setup() {
    //Serial
    Serial.begin(115200);
    SPI.begin();

    mfrc522.PCD_Init();
    if(!mfrc522.PCD_PerformSelfTest()) {
        Serial.println("Self test failed");
    }else{
        Serial.println("Self test passed"); 
    }
    mfrc522.PCD_Init();
    delay(500);
    mfrc522.PCD_DumpVersionToSerial();
}

void loop() {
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
