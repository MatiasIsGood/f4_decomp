// src/f4staging/f4blk_141b30000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x141b38280
namespace f4m_141b38280 {
extern uint8_t DAT_145b65d60[];
extern uint8_t DAT_145b66ca0[];
extern void (*DAT_145b67280)(void*);
extern void* (*DAT_145b67288)(size_t);

extern "C" unsigned char HidD_GetPreparsedData(void* apDeviceObject, void** appPreparsedData);
extern "C" int32_t HidP_GetCaps(void* apPreparsedData, void* apCapabilities);
extern "C" unsigned char HidD_FreePreparsedData(void* apPreparsedData);
extern "C" __declspec(dllimport) int WriteFile(
    void* apFile,
    const void* apBuffer,
    unsigned long aulNumberOfBytesToWrite,
    unsigned long* apNumberOfBytesWritten,
    void* apOverlapped);
extern "C" uint32_t FUN_141b358a0(uint8_t aucHeader, uint8_t* apBuffer, uint32_t auiSize);

static inline void* padAlloc(size_t n)
{
    if (DAT_145b67288) return DAT_145b67288(n);
    return malloc(n);
}
static inline void padFree(void* p)
{
    if (DAT_145b67280) DAT_145b67280(p);
    else free(p);
}

struct ScePadHidDevice
{
    void* pInterface;
    uint32_t uiHandle;
    void* pDeviceHandle;
    uint8_t aDeviceState[0x1D0];
};

struct SceHidCaps
{
    uint16_t usUsage;
    uint16_t usUsagePage;
    uint16_t usInputReportByteLength;
    uint16_t usOutputReportByteLength;
    uint16_t usFeatureReportByteLength;
    uint8_t aReserved[54];
};

// src: reasoned name (Sony libScePad Windows HID output report sender, 0x141b38280)
uint32_t scePadSendHidOutputReport(int32_t aiHandle, const uint8_t* apData, uint16_t ausLength)
{
    uint32_t uiStatus;
    uint16_t usResultLength;
    void* pPreparsedData;

    ScePadHidDevice* pDevice = reinterpret_cast<ScePadHidDevice*>(DAT_145b65d60);
    ScePadHidDevice* const pDevicesEnd = reinterpret_cast<ScePadHidDevice*>(DAT_145b66ca0);
    for (;;)
    {
        if (pDevice->pInterface && pDevice->uiHandle == static_cast<uint32_t>(aiHandle))
        {
            break;
        }
        ++pDevice;
        if (reinterpret_cast<intptr_t>(pDevice) >= reinterpret_cast<intptr_t>(pDevicesEnd))
        {
            uiStatus = 0x8001002Du;
            goto finish;
        }
    }

    void* pDeviceHandle = pDevice->pDeviceHandle;
    if (!pDeviceHandle)
    {
        uiStatus = 0x8001002Du;
        goto finish;
    }

    if (HidD_GetPreparsedData(pDeviceHandle, &pPreparsedData))
    {
        SceHidCaps kCaps;
        memset(&kCaps, 0, sizeof(kCaps));
        if (HidP_GetCaps(pPreparsedData, &kCaps) != 0x110000)
        {
            HidD_FreePreparsedData(pPreparsedData);
            return 0x8001002Bu;
        }

        uint32_t uiReportLength = kCaps.usOutputReportByteLength;
        usResultLength = ausLength;
        unsigned long ulBytesWritten = 0x4Eu;
        if (uiReportLength >= ausLength)
        {
            uint8_t* pBuffer = static_cast<uint8_t*>(padAlloc(uiReportLength));
            if (pBuffer)
            {
                bool bBluetooth;
                if (uiReportLength > 0x20u) { bBluetooth = true; } else { bBluetooth = false; }
                memset(pBuffer, 0, uiReportLength);
                if (bBluetooth)
                {
                    if (uiReportLength < ulBytesWritten)
                    {
                        HidD_FreePreparsedData(pPreparsedData);
                        return 0x8001002Bu;
                    }
                    pBuffer[0] = 0x11u;
                    pBuffer[1] = 0xC0u;
                    pBuffer[2] = 0x00u;
                    memcpy(pBuffer + 3, apData + 1, static_cast<int32_t>(ausLength) - 1);
                    uint32_t uiCrc = FUN_141b358a0(0xA2u, pBuffer, ulBytesWritten);
                    uint32_t uiCrcOffset = ulBytesWritten - 4u;
                    *reinterpret_cast<uint32_t*>(pBuffer + uiCrcOffset) = uiCrc;
                }
                else
                {
                    memcpy(pBuffer, apData, ausLength);
                    pBuffer[0] = 0x05u;
                }

                uiStatus = WriteFile(pDeviceHandle, pBuffer, uiReportLength, &ulBytesWritten, 0)
                    ? 0u
                    : 0x8001002Bu;

                padFree(pBuffer);
            }
            else
            {
                uiStatus = 0x80010004u;
            }
        }
        else
        {
            uiStatus = 0x80010028u;
        }

        HidD_FreePreparsedData(pPreparsedData);
    }
    else
    {
        uiStatus = 0x8001002Bu;
    }

finish:
    return uiStatus ? uiStatus : usResultLength;
}
}   // namespace f4m_141b38280

// @f4 0x141b38bd0
namespace f4m_141b38bd0 {
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
struct HidButtonCaps {
  unsigned char descriptor[72];
};
struct HidValueCaps {
  unsigned short usagePage;
  unsigned char reportID, isAlias;
  unsigned short bitField, linkCollection, linkUsage, linkUsagePage;
  unsigned char isRange, isStringRange, isDesignatorRange, isAbsolute, hasNull, reserved;
  unsigned short bitSize, reportCount, reserved2[5];
  unsigned unitsExp, units;
  int logicalMin, logicalMax, physicalMin, physicalMax;
  unsigned short usage, reportIndices[7];
};
struct MotionDeviceInfo {
  unsigned char identification[0x22];
  unsigned short firmware;
  unsigned char capabilities[12];
};
// Registration copies the numeric handle and report metadata into a device slot.
struct PadDescription {
  uintptr_t path;
  int id;
  uintptr_t handle, thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct ControllerDevice {
  wchar_t *path;
  int id;
  void *handle, *thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct CalibrationData {
  short gyroBias[3], gyroLimits[3][2], referenceSpeed[2], accelLimits[3][2];
  short reserved;
};
struct ControllerSample {
  unsigned __int64 timestamp;
  unsigned char group, index;
  unsigned flags;
  unsigned char parameters[6];
  unsigned short firstValue;
  unsigned char mode;
  unsigned short values[6];
  unsigned char reserved, rangeA, rangeB;
  unsigned short limits[4];
};
extern void *(*DAT_145b67288)(size_t);
extern void (*DAT_145b67280)(void *);
extern unsigned char DAT_145b65d42;
extern unsigned DAT_14384686c;
extern void *DAT_145b66ca0[8];
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" long HidP_GetButtonCaps(int, HidButtonCaps *, unsigned short *, PreparsedData *);
extern "C" long HidP_GetValueCaps(int, HidValueCaps *, unsigned short *, PreparsedData *);
extern "C" {
__declspec(dllimport) void *GetCurrentThread();
__declspec(dllimport) int SetThreadPriority(void *, int);
__declspec(dllimport) unsigned long GetLastError();
__declspec(dllimport) int ReadFile(void *, void *, unsigned long, unsigned long *, void *);
__declspec(dllimport) unsigned timeBeginPeriod(unsigned);
__declspec(dllimport) unsigned timeEndPeriod(unsigned);
__declspec(dllimport) void Sleep(unsigned long);
__declspec(dllimport) int TerminateThread(void *, unsigned);
__declspec(dllimport) void _endthread();
}
extern void FUN_141b3c760(ControllerDevice *, const unsigned char *);
extern int FUN_141b37a90(unsigned);
extern void FUN_141b3c5d0(CalibrationData *, const unsigned char *, bool);
extern int FUN_141b34b50(int, int, const char *, const MotionDeviceInfo *, int,
                         CalibrationData *, unsigned char);
extern int FUN_141b32a20();
extern unsigned __int64 FUN_141b35040();
extern void FUN_141b3c1f0(ControllerDevice *, const unsigned char *, unsigned, bool,
                          ControllerSample *);
extern void FUN_141b34770(unsigned, const ControllerSample *);
extern void FUN_141b34db0(unsigned);
extern int FUN_141b35790();
extern void FUN_141b357c0();

static inline void *Allocate(size_t size) {
  return DAT_145b67288 ? DAT_145b67288(size) : malloc(size);
}
static inline void FreeIfAllocated(void *buffer, void (*&release)(void *)) {
  if (buffer) {
    if (release) {
      release(buffer);
      release = DAT_145b67280;
    } else {
      free(buffer);
    }
  }
}
static inline bool HasFeature(const HidValueCaps *features, int count, unsigned short page,
                              unsigned short usage, unsigned short length, int reportID) {
  for (ptrdiff_t i = 0; i < count; ++i) {
    const HidValueCaps &f = features[i];
    if (f.usagePage == page && f.usage == usage && f.reportCount == length &&
        (reportID < 0 || f.reportID == reportID))
      return true;
  }
  return false;
}

struct PendingPad {
  bool active;
  int id;
};
extern PendingPad DAT_145b66d20[4];
extern "C" unsigned char HidD_SetFeature(void *, void *, unsigned long);
extern void FUN_141b3cce0(ControllerDevice *);
extern void FUN_141b379c0(ControllerDevice *);
extern unsigned short FUN_141b34740(const unsigned char *);
extern bool FUN_141b355a0(unsigned short, unsigned short, int);
extern ControllerDevice *FUN_141b3acf0(const unsigned char *, unsigned char);
extern ControllerDevice *FUN_141b39af0(const PadDescription *, wchar_t *, unsigned char);
extern int FUN_141b39f70(ControllerDevice *);

static __forceinline void ClearPendingPad(int id) {
  for (ptrdiff_t i = 0; i < 4; ++i) {
    PendingPad &slot = DAT_145b66d20[i];
    if (slot.id == id) {
      slot.id = 0;
      slot.active = false;
      break;
    }
  }
}

static __forceinline void WaitForReport() {
  timeBeginPeriod(DAT_14384686c);
  Sleep(2);
  timeEndPeriod(DAT_14384686c);
}

void FUN_141b38bd0(ControllerDevice *device) {
  SetThreadPriority(GetCurrentThread(), 15);
  void *thread = device->thread;
  ControllerDevice *pad = 0;
  bool connected = false;
  bool waitingForDisconnect = false;
  bool pending = true;
  PreparsedData *data;
  if (HidD_GetPreparsedData(device->handle, &data)) {
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    HidP_GetCaps(data, &caps);
    unsigned short buttonCount = caps.inputButtonCaps;
    HidButtonCaps *buttons =
        static_cast<HidButtonCaps *>(Allocate(buttonCount * sizeof(HidButtonCaps)));
    if (buttons)
      HidP_GetButtonCaps(0, buttons, &buttonCount, data);
    unsigned short valueCount = caps.inputValueCaps;
    HidValueCaps *values =
        static_cast<HidValueCaps *>(Allocate(valueCount * sizeof(HidValueCaps)));
    if (values)
      HidP_GetValueCaps(0, values, &valueCount, data);
    unsigned short featureCount = caps.featureValueCaps;
    HidValueCaps *features =
        static_cast<HidValueCaps *>(Allocate(featureCount * sizeof(HidValueCaps)));
    if (features)
      HidP_GetValueCaps(2, features, &featureCount, data);
    unsigned long inputLength = caps.inputReportLength;
    unsigned char *input = static_cast<unsigned char *>(Allocate(inputLength));
    unsigned long featureLength = caps.featureReportLength;
    size_t featureSize = featureLength;
    unsigned char *feature = static_cast<unsigned char *>(Allocate(featureSize));
    void (*release)(void *);
    if (inputLength >= 64 && featureLength >= 49) {
      if (!input || !feature) {
        release = DAT_145b67280;
        // Neither report buffer is released on this path.
        goto freeDescriptors;
      }
      bool firmware = HasFeature(features, featureCount, 0xff80, 0x43, 48, 0xa3);
      bool calibration = HasFeature(features, featureCount, 0xff00, 0x24, 36, 2);
      bool adapter = HasFeature(features, featureCount, 0xff80, 0x57, 48, 0xe1);
      bool pairing = HasFeature(features, featureCount, 0xff02, 0x21, 15, 0x12);
      bool identity = HasFeature(features, featureCount, 0xff80, 0x57, 4, 0xe3);
      bool control = HasFeature(features, featureCount, 0xff80, 0x57, 16, -1);
      if (firmware && calibration && pairing && adapter && control && identity) {
        memset(feature, 0, featureSize);
        feature[0] = 0xe1;
        if (HidD_GetFeature(device->handle, feature, 49)) {
          if (!FUN_141b35790()) {
            FUN_141b3c760(device, feature);
            FUN_141b357c0();
          }
          while (FUN_141b32a20() && DAT_145b65d42) {
            if (!ReadFile(device->handle, input, inputLength, &inputLength, 0))
              break;
            unsigned char status = input[31];
            if (waitingForDisconnect) {
              if (!(status & 4)) {
                timeBeginPeriod(DAT_14384686c);
                // The waiting path joins the delay after starting the timer period.
                goto sleep;
              }
              waitingForDisconnect = false;
              WaitForReport();
              continue;
            } else {
              if (connected) {
                if (status & 4) {
                  if (pad->flags) {
                    FUN_141b3cce0(pad);
                  } else if (!FUN_141b35790()) {
                    if (pad->wireless) {
                      FUN_141b34db0(pad->id);
                      FUN_141b379c0(pad);
                    }
                    FUN_141b357c0();
                  }
                  pad = 0;
                  // Both detach paths clear the connection before the pending check.
                  goto disconnected;
                } else {
                  ControllerSample sample;
                  memset(&sample, 0, sizeof(sample));
                  sample.timestamp = FUN_141b35040();
                  sample.group = 0;
                  FUN_141b3c1f0(pad, input, inputLength > 78 ? 78 : inputLength, false,
                                &sample);
                  FUN_141b34770(pad->id, &sample);
                }
              } else if (!(status & 4)) {
                PadDescription description;
                memset(&description, 0, sizeof(description));
                memset(feature, 0, featureSize);
                feature[0] = 0xe3;
                if (!HidD_GetFeature(device->handle, feature, 5)) {
                  GetLastError();
                  break;
                }
                unsigned short group = FUN_141b34740(feature + 1);
                description.group = group;
                description.padIndex = FUN_141b34740(feature + 3);
                description.protocolVersion = device->protocolVersion;
                description.wireless = 1;
                description.flags = 0;
                if (!FUN_141b355a0(group, description.padIndex, description.protocolVersion)) {
                  connected = false;
                  break;
                }
                memset(feature, 0, featureSize);
                feature[0] = 0x12;
                if (!HidD_GetFeature(device->handle, feature, 16)) {
                  GetLastError();
                  break;
                }
                for (int i = 0; i < 6; ++i) {
                  description.reportInfo[i] = feature[6 - i];
                  device->reportInfo[i] = feature[15 - i];
                }
                memcpy(description.manufacturer, device->manufacturer,
                       sizeof(description.manufacturer));
                memcpy(description.product, device->product, sizeof(description.product));
                memcpy(description.serial, device->serial, sizeof(description.serial));
                description.handle = reinterpret_cast<uintptr_t>(device->handle);
                pad = FUN_141b3acf0(description.reportInfo, 6);
                if (pad) {
                  memset(feature, 0, featureSize);
                  feature[0] = 0xe2;
                  feature[1] = 2;
                  if (!HidD_SetFeature(device->handle, feature, 17)) {
                    GetLastError();
                    break;
                  }
                  waitingForDisconnect = true;
                } else {
                  pad = FUN_141b39af0(&description, device->path, 1);
                  if (pad) {
                    connected = true;
                    memset(feature, 0, featureSize);
                    feature[0] = 0xa3;
                    if (!HidD_GetFeature(device->handle, feature, 49)) {
                      GetLastError();
                      break;
                    }
                    if (!FUN_141b35790()) {
                      FUN_141b3c760(pad, feature);
                      FUN_141b357c0();
                    }
                    if (pad->info.firmware < 0x3100) {
                      FUN_141b37a90(pad->id);
                      waitingForDisconnect = true;
                      // Old firmware skips the pending slot update for this report.
                      WaitForReport();
                      continue;
                    }
                    CalibrationData report;
                    memset(&report, 0, sizeof(report));
                    memset(feature, 0, featureSize);
                    feature[0] = 2;
                    if (!HidD_GetFeature(device->handle, feature, 37)) {
                      GetLastError();
                      break;
                    }
                    FUN_141b3c5d0(&report, feature, true);
                    if (FUN_141b34b50(pad->id, pad->protocolVersion, pad->serial, &pad->info, 0,
                                      &report, calibration) < 0)
                      break;
                  } else {
                    memset(feature, 0, featureSize);
                    feature[0] = 0xe2;
                    feature[1] = 2;
                    if (!HidD_SetFeature(device->handle, feature, 17)) {
                      GetLastError();
                      break;
                    }
                    waitingForDisconnect = true;
                  disconnected:
                    connected = false;
                  }
                }
              }
              if (pending) {
                ClearPendingPad(device->id);
                pending = false;
              }
            }
            timeBeginPeriod(DAT_14384686c);
          sleep:
            Sleep(2);
            timeEndPeriod(DAT_14384686c);
          }
        } else {
          GetLastError();
        }
      }
    }
    if (pending)
      ClearPendingPad(device->id);
    release = DAT_145b67280;
    FreeIfAllocated(input, release);
    FreeIfAllocated(feature, release);
  freeDescriptors:
    FreeIfAllocated(buttons, release);
    FreeIfAllocated(values, release);
    FreeIfAllocated(features, release);
    HidD_FreePreparsedData(data);
    if (connected) {
      if (pad->flags)
        FUN_141b3cce0(pad);
      else {
        if (pad->wireless)
          FUN_141b34db0(pad->id);
        FUN_141b39f70(pad);
      }
    }
  }
  FUN_141b39f70(device);
  if (!DAT_145b65d42)
    TerminateThread(thread, 0);
  else {
    for (ptrdiff_t i = 0; i < 8; ++i) {
      void **slot = &DAT_145b66ca0[i];
      if (*slot == thread) {
        *slot = 0;
        break;
      }
    }
  }
  _endthread();
}
}   // namespace f4m_141b38bd0
