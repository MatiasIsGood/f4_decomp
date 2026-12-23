// src/f4staging/f4blk_141b30000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x141b37a90
namespace f4m_141b37a90 {
char FUN_142938018(void* deviceHandle, void** preparsedData);
int FUN_142937ffa(void* preparsedData, void* capabilities);
void FUN_14293801e(void* preparsedData);
char FUN_14293802a(void* deviceHandle, void* report, int reportSize);
void FUN_142936d38(void* destination, int value, size_t count);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern void (*DAT_145b67280)(void*);
extern void* (*DAT_145b67288)(size_t);

struct PadEntry
{
    void* device;
    int index;
    uint8_t reserved00c[4];
    void* handle;
    uint8_t reserved018[0x10];
    uint8_t disconnectFlag;
    uint8_t reserved029[0x1bf];
};

extern PadEntry DAT_145b65d60[];
extern PadEntry DAT_145b66ca0;

// src: PDB 1.10.155
int _libpadDisconnect(int index)
{
    PadEntry* entries = DAT_145b65d60;
    PadEntry* entry = entries;
    void* handle;
    bool foundHandle = false;
    do
    {
        if (entry->device && entry->index == index)
        {
            handle = entry->handle;
            foundHandle = true;
            break;
        }
        ++entry;
    } while ((__int64)entry < (__int64)&DAT_145b66ca0);
    if (!foundHandle)
        handle = nullptr;

    PadEntry* foundScanEntry;
    bool foundScan = false;
    do
    {
        if (entries->device && entries->index == index)
        {
            foundScanEntry = entries;
            foundScan = true;
            break;
        }
        ++entries;
    } while ((__int64)entries < (__int64)&DAT_145b66ca0);
    unsigned char reportByte = foundScan && foundScanEntry->disconnectFlag ? 0xe2 : 0x14;

    if (handle)
    {
        void* preparsedData;
        if (!FUN_142938018(handle, &preparsedData))
            return 0x8001002b;

        uint8_t capabilities[0x40];
        memset(capabilities, 0, sizeof(capabilities));
        if (FUN_142937ffa(preparsedData, capabilities) != 0x110000)
        {
            FUN_14293801e(preparsedData);
            return 0x8001002b;
        }

        unsigned int reportSize = *(unsigned short*)(capabilities + 8);
        if (reportSize >= 0x11)
        {
            size_t featureSize = reportSize;
            uint8_t* buffer = DAT_145b67288 ? (uint8_t*)DAT_145b67288((unsigned int)featureSize) : (uint8_t*)malloc(featureSize);
            if (buffer)
            {
                FUN_142936d38(buffer, 0, featureSize);
                buffer[0] = reportByte;
                buffer[1] = 2;

                if (FUN_14293802a(handle, buffer, 0x11))
                {
                    if (DAT_145b67280)
                        DAT_145b67280(buffer);
                    else
                        free(buffer);
                    FUN_14293801e(preparsedData);
                    return 0;
                }

                if (DAT_145b67280)
                    DAT_145b67280(buffer);
                else
                    free(buffer);
                GetLastError();
                FUN_14293801e(preparsedData);
                return 0x8001002b;
            }
            FUN_14293801e(preparsedData);
            return 0x80010004;
        }
        FUN_14293801e(preparsedData);
        return 0x80010028;
    }
    return 0x8001002d;
}
}   // namespace f4m_141b37a90

// @f4 0x141b37e50
namespace f4m_141b37e50 {
struct PadDevice {
  void *interfaceData;
  int id;
  void *handle;
  char deviceInfo[0x1d0];
};

struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};

extern PadDevice DAT_145b65d60[8];
extern void *(*DAT_145b67288)(size_t);
extern void (*DAT_145b67280)(void *);
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
// hasCrcErrorOnBtHid returns the error flag in the low byte.
extern bool FUN_141b35900(unsigned char reportID, const void *report, unsigned length);

enum ReportStatus {
  reportOk = 0,
  invalidDevice = int(0x8001002d),
  reportFailed = int(0x8001002b),
  lengthExceeded = int(0x80010028),
  insufficientMemory = int(0x80010004)
};

// src: PDB 1.10.155
int _libpadReceiveFeatureReport(int deviceID, unsigned char *report, unsigned short length) {
  void *handle = 0;
  for (int i = 0; i < 8; ++i) {
    const PadDevice& device = DAT_145b65d60[i];
    if (device.interfaceData && device.id == deviceID) {
      handle = device.handle;
      break;
    }
  }

  int status;
  if (handle) {
    PreparsedData *data;
    if (HidD_GetPreparsedData(handle, &data)) {
      HidCaps caps;
      memset(&caps, 0, sizeof(caps));
      if (HidP_GetCaps(data, &caps) != 0x110000) {
        HidD_FreePreparsedData(data);
        return reportFailed;
      }
      const unsigned featureLength = caps.featureReportLength;
      const size_t reportLength = featureLength;
      const unsigned long requested = length;
      if (featureLength >= requested) {
        void *buffer = DAT_145b67288 ? DAT_145b67288(reportLength) : malloc(reportLength);
        if (buffer) {
          bool checkCrc;
          if (featureLength > 64u)
            checkCrc = true;
          else
            checkCrc = false;

          memset(buffer, 0, reportLength);
          memcpy(buffer, report, length);
          status = HidD_GetFeature(handle, buffer, requested) ? reportOk : reportFailed;
          GetLastError();
          if (!status) {
            if (checkCrc && FUN_141b35900(0xa3, buffer, requested))
              status = reportFailed;
            else {
              memset(report, 0, length);
              memcpy(report, buffer, length);
            }
          }
          if (DAT_145b67280)
            DAT_145b67280(buffer);
          else
            free(buffer);
        } else {
          status = insufficientMemory;
        }
      } else {
        status = lengthExceeded;
      }
      HidD_FreePreparsedData(data);
    } else {
      status = reportFailed;
    }
  } else {
    status = invalidDevice;
  }
  return status;
}
}   // namespace f4m_141b37e50
