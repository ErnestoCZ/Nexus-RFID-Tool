#ifndef COMMON_FUNCTIONS_H
#define COMMON_FUNCTIONS_H
#include <stdint.h>
#include <stddef.h>

// REVIEW(9): Gut, dass Firmware und GUI denselben CRC nutzen. Bitte dazuschreiben, welcher es ist (das ist CRC-8/MAXIM, Polynom 0x31 gespiegelt = 0x8C). Prüfwert für den Test: "123456789" ergibt 0xA1.
inline uint8_t calculateCRC8(const uint8_t *data, size_t len) {
    uint8_t crc = 0x00;
    while (len--) {
        uint8_t extract = *data++;
        for (uint8_t tempI = 8; tempI; tempI--) {
            uint8_t sum = (crc ^ extract) & 0x01;
            crc >>= 1;
            if (sum) crc ^= 0x8C;
            extract >>= 1;
        }
    }
    return crc;
}

#endif //COMMON_FUNCTIONS_H
