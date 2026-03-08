#include "stmCommunication.h"

// bool isStmCommand(uint8_t *data, uint64_t size) {
//   if (size < sizeof(VBAU_COMMAND_BYTES))
//     return false;
//   if (*data == VBAU_COMMAND_BYTES::run)
//     return true;
//   if (*data == VBAU_COMMAND_BYTES::pulser)
//     return true;
//   if (*data == VBAU_COMMAND_BYTES::adc_monitor)
//     return true;
//   if (*data == VBAU_COMMAND_BYTES::stress_test)
//     return true;
//   if (*data == VBAU_COMMAND_BYTES::configure)
//     return true;
//   return false;
// }
std::string getStmCommandName(VBAU_COMMAND_BYTES command) {
  std::string cmdName = "";
  switch (command) {
  case VBAU_COMMAND_BYTES::run:
    cmdName = "run";
    break;
  case VBAU_COMMAND_BYTES::pulser:
    cmdName = "pulser";
    break;
  case VBAU_COMMAND_BYTES::adc_monitor:
    cmdName = "adc_monitor";
    break;
  case VBAU_COMMAND_BYTES::stress_test:
    cmdName = "stress_test";
    break;
  case VBAU_COMMAND_BYTES::configure:
    cmdName = "configure";
    break;
  default:
    break;
  }
  return cmdName;
}
bool isStmCommandResponce(uint8_t *data, uint64_t size) {
  if (size < sizeof(StmCommandResponce))
    return false;

  if (reinterpret_cast<StmCommandResponce *>(data)->f.header != VBAU_RESPONCE_BYTES::responce_start_package)
    return false;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.tail != VBAU_RESPONCE_BYTES::responce_end_package)
    return false;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.cmd != VBAU_RESPONCE_BYTES::command_responce)
    return false;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.length != sizeof(StmCommandResponce))
    return false;

  bool isCommandResponce = false;

  if (reinterpret_cast<StmCommandResponce *>(data)->f.responce == VBAU_RESPONCE_BYTES::command_error)
    isCommandResponce = true;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.responce == (VBAU_COMMAND_BYTES::run | 1 << 7))
    isCommandResponce = true;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.responce == (VBAU_COMMAND_BYTES::pulser | 1 << 7))
    isCommandResponce = true;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.responce == (VBAU_COMMAND_BYTES::adc_monitor | 1 << 7))
    isCommandResponce = true;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.responce == (VBAU_COMMAND_BYTES::stress_test | 1 << 7))
    isCommandResponce = true;
  if (reinterpret_cast<StmCommandResponce *>(data)->f.responce == (VBAU_COMMAND_BYTES::configure | 1 << 7))
    isCommandResponce = true;

  return isCommandResponce;
}

bool isStmVmmHit(uint8_t *data, uint64_t size) {
  if (size < sizeof(StmVmmHit))
    return false;
  return reinterpret_cast<StmVmmHit *>(data)->f.tail == 0xAAAAAAAA;
}
bool isStmAdcCount(uint8_t *data, uint64_t size) {
  if (size < sizeof(StmAdcCount))
    return false;
  if (reinterpret_cast<StmAdcCount *>(data)->f.header != VBAU_RESPONCE_BYTES::responce_start_package)
    return false;
  if (reinterpret_cast<StmAdcCount *>(data)->f.tail != VBAU_RESPONCE_BYTES::responce_end_package)
    return false;
  if (reinterpret_cast<StmAdcCount *>(data)->f.cmd != VBAU_RESPONCE_BYTES::adc)
    return false;
  if (reinterpret_cast<StmAdcCount *>(data)->f.length != sizeof(StmAdcCount))
    return false;
  return true;
}

VmmHit::VmmHit() : timestamp(0),
                   boardID(0),
                   channelID(0),
                   eventFlag(0),
                   thrCrossedFlag(0),
                   slice(0),
                   pdo(0),
                   tdo(0),
                   bcid(0),
                   pdoMV(0),
                   tdoMV(0) {
}
VmmHit::VmmHit(StmVmmHit hit, uint64_t time) : timestamp(time),
                                               boardID(hit.f.boardID),
                                               channelID(hit.f.channelID),
                                               eventFlag(hit.f.eventFlag),
                                               thrCrossedFlag(hit.f.thrCrossedFlag),
                                               slice(hit.f.slice),
                                               pdo(hit.f.pdo),
                                               tdo(hit.f.tdo),
                                               bcid(hit.f.bcid),
                                               pdoMV(adcToMV(hit.f.pdo)),
                                               tdoMV(adcToMV(hit.f.tdo)){
}
VmmHit::VmmHit(StmVmmHit *hit, uint64_t time) : timestamp(time),
                                                boardID(hit->f.boardID),
                                                channelID(hit->f.channelID),
                                                eventFlag(hit->f.eventFlag),
                                                thrCrossedFlag(hit->f.thrCrossedFlag),
                                                slice(hit->f.slice),
                                                pdo(hit->f.pdo),
                                                tdo(hit->f.tdo),
                                                bcid(hit->f.bcid),
                                                pdoMV(adcToMV(hit->f.pdo)),
                                                tdoMV(adcToMV(hit->f.tdo)) {
}

AdcCount::AdcCount() : timestamp(0), count(0), value(0) {};
AdcCount::AdcCount(StmAdcCount adc, uint64_t time) : timestamp(time),
                                                     count(adc.f.value),
                                                     value(adcToMV(adc.f.value)) {}
AdcCount::AdcCount(StmAdcCount *adc, uint64_t time) : timestamp(time),
                                                      count(adc->f.value),
                                                      value(adcToMV(adc->f.value)) {}
double adcToMV(int countInt) {
  return (4095 - countInt) * 0.311;
}
