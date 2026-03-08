#pragma once
#include <cstdint>
#include <string>

/// Commands for communication with stm
enum VBAU_COMMAND_BYTES : uint8_t { start_package_serial = 0xAA,
                                    end_package_serial = 0xBB,
                                    run = 0x11,         // 0 - disable, 1 - enable
                                    pulser = 0x22,      // 0 - disable, otherwise -- pulser period in clocks (currently, 6.25ns)
                                    adc_monitor = 0x33, // 0 - disable, 1 - enable
                                    stress_test = 0x44, // 0 - disable, 1 - enable
                                    configure = 0x55,
                                    // read_error = 0xff
};
enum VBAU_RESPONCE_BYTES : uint8_t { responce_start_package = 0xAA,
  responce_end_package = 0xBB,
  adc = 0xAD,
  command_responce = 0xCC,
  command_error = 0xff
};
// bool isStmCommand(uint8_t *data, uint64_t size = 1);
std::string getStmCommandName(VBAU_COMMAND_BYTES command);

typedef union {
  struct __attribute__((__packed__)) {
    uint16_t header : 8; ///< should be 0xAA
    uint16_t length : 8; ///< 
    uint16_t cmd : 8; ///< 
    uint16_t responce : 8; ///< 
    uint16_t tail : 8;   ///< should be 0xBB
  } f;
  uint8_t w[5];
} StmCommandResponce;
bool isStmCommandResponce(uint8_t *data, uint64_t size);

typedef union {
  struct __attribute__((__packed__)) {
    uint16_t boardID : 8;   ///<
    uint16_t eventFlag : 1;     ///<
    uint16_t thrCrossedFlag : 1;     ///<
    uint16_t channelID : 6; ///<
    uint16_t slice : 16;    ///<
    uint16_t pdo : 16;      ///<
    uint16_t tdo : 16;      ///<
    uint32_t bcid : 32;     ///<
    uint32_t tail : 32;     ///< should be 0xAA (four times)
  } f;
  uint8_t w[16];
} StmVmmHit;
bool isStmVmmHit(uint8_t *data, uint64_t size);
typedef union {
  struct __attribute__((__packed__)) {
    uint16_t header : 8; ///< should be 0xAA
    uint16_t length : 8; 
    uint16_t cmd : 8; 
    uint16_t value : 16; ///<
    uint16_t tail : 8;   ///< should be 0xBB
  } f;
  uint8_t w[6];
} StmAdcCount;
bool isStmAdcCount(uint8_t *data, uint64_t size);

struct VmmHit {
  uint64_t timestamp; ///< timestamp: ms since UTC time start
  uint16_t boardID;   ///<
  uint16_t channelID; ///<
  bool eventFlag;         ///<
  bool thrCrossedFlag;         ///<
  uint16_t slice;     ///<
  uint16_t pdo;       ///<
  double pdoMV;       ///<
  uint16_t tdo;       ///<
  double tdoMV;       ///<
  uint32_t bcid;      ///<
  VmmHit();
  VmmHit(StmVmmHit hit, uint64_t time);
  VmmHit(StmVmmHit *hit, uint64_t time);
  ~VmmHit() {}
};
struct AdcCount {
  uint64_t timestamp; ///< timestamp: ms since UTC time start
  uint16_t count;     ///<
  double value;       ///<
  AdcCount();
  AdcCount(StmAdcCount adc, uint64_t time);
  AdcCount(StmAdcCount *adc, uint64_t time);
  ~AdcCount() {}
};
double adcToMV(int countInt);
