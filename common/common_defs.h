#ifndef COMMON_DEFS_H
#define COMMON_DEFS_H
#include <stdint.h>

#define MAX_DATA_LEN 256

enum class SECTOR: uint8_t{
    ZERO,
    ONE,
    TWO,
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
    TREE,
    ALL,
};

enum class COMMAND_TYPE: uint8_t{
    TEST,
    READ,
    WRITE,
    RESP,
};

enum class COMMAND_STATUS: uint8_t{
    OK,
    ERROR,
};
//Command and Response may be included in one union type
#pragma pack(push,1)
struct NexusCommand{
    uint8_t preemble = {0xAA};
    COMMAND_TYPE type = {COMMAND_TYPE::TEST};
    SECTOR sector = {SECTOR::ZERO};
    BLOCK block = {BLOCK::ZERO};
    uint8_t key[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF}; // contains default key
    uint8_t data_size = {0};
    uint8_t data[MAX_DATA_LEN] = {0};
    uint8_t crc8 = {0};
};
#pragma pack(pop)
#pragma pack(push,1)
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
