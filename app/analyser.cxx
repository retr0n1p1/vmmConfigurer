#include "analyser.h"
#include "vector"

Analyser::Analyser() {
  unparsedData = new QByteArray();
  mutex = new QMutex();
  vmmHits.clear();
  currentSlice.clear();
  adcCounts.clear();
}
Analyser::~Analyser() {
  delete mutex;
}

void Analyser::read(QByteArray responseData, qint64 readTime) {
#if 1
  printf("Read (%lld bytes):", responseData.size());
  // for (auto i = 0; i < responseData.size(); i++)
  //   printf(" 0x%02x", static_cast<uint8_t>(responseData.at(i)));
  // printf(" %c", static_cast<uint8_t>(responseData.at(i)));
  // printf(" %d", static_cast<uint8_t>(responseData.at(i)));
  printf("\n");
#endif
  // Do we need mutex lock ?
  mutex->lock();
  unparsedData->append(responseData);
  lastReadTime = readTime;
  mutex->unlock();
  parse();
  // We do not need to send slices now, it sends per-slige during splitting
  splitToSlices();
  sendAdcCounts();
}

void Analyser::parse() {
  mutex->lock();
  uint64_t upsize = unparsedData->size();
  // printf("Currently, %lld bytes unparsed...\n", upsize);
  uint64_t nSkipped = 0, entrySize = 0;
  for (uint64_t byte = 0; byte < upsize;) {
    uint8_t *p = reinterpret_cast<uint8_t *>(&unparsedData->data()[byte]);
    entrySize = 0;
    if (isStmCommandResponce(p, upsize - byte)) { // Check for command responce
      StmCommandResponce *resp = reinterpret_cast<StmCommandResponce *>(p);
#if 1
      printf("Found command responce 0x%0x\n", resp->f.responce);
#endif
      entrySize = sizeof(StmCommandResponce);
    } else if (isStmVmmHit(p, upsize - byte)) { // Check for vmm hit
      StmVmmHit *hit = reinterpret_cast<StmVmmHit *>(p);
#if 1
      printf("%20lld\tFound VMM hit for board %u channel %u timeslice %u bcid %u\n", lastReadTime,
             hit->f.boardID, hit->f.channelID,
             hit->f.slice, hit->f.bcid);
#endif
      entrySize = sizeof(StmVmmHit);
      vmmHits.push_back(VmmHit(hit, lastReadTime));
    } else if (isStmAdcCount(p, upsize - byte)) { // check for stm adc
      StmAdcCount *adc = reinterpret_cast<StmAdcCount *>(p);
#if 1
      printf("%20lld\tFound adc count %d (%g)\n", lastReadTime, adc->f.value, adcToMV(adc->f.value));
#endif
      entrySize = sizeof(StmAdcCount);
      adcCounts.push_back(AdcCount(adc, lastReadTime));
    }

    if (!entrySize) {
      nSkipped++;
    } else if (nSkipped) {
#if 0
      // If data recognized, but there is skipped data before current parsed event,
      // that byte will be removed
      printf("Dropped data (%d bytes):", nSkipped);
      for (auto i = byte - nSkipped; i < byte; i++)
        printf(" 0x%02x", static_cast<uint8_t>(unparsedData->at(i)));
      printf("\n");
#endif
      nSkipped = 0;
    }
    byte += (entrySize) ? entrySize : 1;
  }
  unparsedData->remove(0, upsize - nSkipped);
  mutex->unlock();
}

void Analyser::sendSlice() {
#if 0
  printf("Current slice size: %lu\n", currentSlice.size());
#endif
  if (currentSlice.size()) {
    emit writeSlice(currentSlice);
    currentSlice.clear();
  }
}

void Analyser::splitToSlices() {
  mutex->lock();
  static uint16_t lastSlice = 0;
  if (currentSlice.size())
    lastSlice = currentSlice.back().slice;
  for (auto &h : vmmHits) {
    // If the new hit has the new slice,
    // "finish" (move "unfinished" slice to common slices)
    if (currentSlice.size() && h.slice != lastSlice) {
      sendSlice();
      lastSlice = h.slice;
    }
    currentSlice.push_back(h);
  }
  vmmHits.clear();
  mutex->unlock();
}

void Analyser::sendSliceLocked() {
  mutex->lock();
  sendSlice();
  mutex->unlock();
}
void Analyser::sendAdcCounts() {
  mutex->lock();
#if 0
  printf("adcCounts size: %lu\n", adcCounts.size());
#endif
  if (adcCounts.size()) {
    emit writeAdc(adcCounts);
    adcCounts.clear();
  }
  mutex->unlock();
}
