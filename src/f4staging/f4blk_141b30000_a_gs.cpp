// src/f4staging/f4blk_141b30000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x141b3a070
namespace f4m_141b3a070 {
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
__declspec(dllimport) int CloseHandle(void *);
__declspec(dllimport) int TerminateThread(void *, unsigned);
__declspec(dllimport) void _endthread();
}
extern void FUN_141b3c760(ControllerDevice *, const unsigned char *);
extern int FUN_141b37a90(unsigned);
extern void FUN_141b3c5d0(CalibrationData *, const unsigned char *, bool);
extern int FUN_141b34b50(int, int, const char *, const MotionDeviceInfo *, int, CalibrationData *,
                         unsigned char);
extern int FUN_141b32a20();
extern unsigned __int64 FUN_141b35040();
extern void FUN_141b3c1f0(ControllerDevice *, const unsigned char *, unsigned, bool, ControllerSample *);
extern void FUN_141b34770(unsigned, const ControllerSample *);
extern void FUN_141b34db0(unsigned);
extern int FUN_141b35790();
extern void FUN_141b357c0();

static inline void *Allocate(size_t size) {
  return DAT_145b67288 ? DAT_145b67288(size) : malloc(size);
}
static inline void Free(void *buffer) {
  if (DAT_145b67280)
    DAT_145b67280(buffer);
  else
    free(buffer);
}
static inline void FreeIfAllocated(void *buffer, void (*&release)(void *)) {
  if (!buffer)
    return;
  if (release) {
    release(buffer);
    release = DAT_145b67280;
  } else {
    free(buffer);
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

// Only input reports use a variable transfer length. Feature reads use fixed sizes.
struct ReportState {
  unsigned long transferLength;
  unsigned short descriptorCount;
};

struct ControllerReports {
  ReportState feature;
  ReportState input;
  unsigned short inputValueCount;
  PreparsedData *data;
};

void FUN_141b3a070(ControllerDevice *device) {
  SetThreadPriority(GetCurrentThread(), 15);
  void *thread = device->thread;
  ControllerReports reports;
  if (HidD_GetPreparsedData(device->handle, &reports.data)) {
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    HidP_GetCaps(reports.data, &caps);

    unsigned short &buttonCount = reports.input.descriptorCount;
    buttonCount = caps.inputButtonCaps;
    HidButtonCaps *buttons =
        static_cast<HidButtonCaps *>(Allocate(buttonCount * sizeof(HidButtonCaps)));
    HidP_GetButtonCaps(0, buttons, &buttonCount, reports.data);

    reports.inputValueCount = caps.inputValueCaps;
    HidValueCaps *values =
        static_cast<HidValueCaps *>(Allocate(reports.inputValueCount * sizeof(HidValueCaps)));
    HidP_GetValueCaps(0, values, &reports.inputValueCount, reports.data);

    reports.feature.descriptorCount = caps.featureValueCaps;
    HidValueCaps *features =
        static_cast<HidValueCaps *>(Allocate(reports.feature.descriptorCount * sizeof(HidValueCaps)));
    HidP_GetValueCaps(2, features, &reports.feature.descriptorCount, reports.data);

    unsigned long &inputLength = reports.input.transferLength;
    inputLength = caps.inputReportLength;
    unsigned char *input = static_cast<unsigned char *>(Allocate(inputLength));
    unsigned long featureLength = caps.featureReportLength;
    size_t featureSize = featureLength;
    unsigned char *feature = static_cast<unsigned char *>(Allocate(featureSize));
    void (*release)(void *);
    if (inputLength >= 64 && featureLength >= 49) {
      if (!input || !feature) {
        release = DAT_145b67280;
        // A missing buffer jumps directly to descriptor cleanup.
        goto freeDescriptors;
      }
      memset(input, 0, inputLength);
      if (device->protocolVersion >= 19) {
        bool firmwareSupported =
            HasFeature(features, reports.feature.descriptorCount, 0xff80, 0x43, 48, 0xa3);
        bool incompatible =
            HasFeature(features, reports.feature.descriptorCount, 0xff04, 0x27, 52, 6);
        if (!incompatible && firmwareSupported) {
          // The optional feature scan rejoins initialization on a hit or a miss.
          for (int i = 0; i < reports.feature.descriptorCount; ++i) {
            const HidValueCaps &f = features[i];
            if (f.usagePage == 0xff02 && f.usage == 0x22 && f.reportCount == 22)
              break;
          }
          memset(feature, 0, featureSize);
          feature[0] = 0xa3;
          if (HidD_GetFeature(device->handle, feature, 49)) {
            FUN_141b3c760(device, feature);
            if (device->info.firmware >= 0x3100 && FUN_141b37a90(device->id) >= 0) {
              CalibrationData calibration;
              memset(&calibration, 0, sizeof(calibration));
              memset(feature, 0, featureSize);
              feature[0] = 2;
              if (HidD_GetFeature(device->handle, feature, 37)) {
                FUN_141b3c5d0(&calibration, feature, false);
                if (FUN_141b34b50(device->id, device->protocolVersion, device->serial, &device->info, 0,
                                  &calibration, true) >= 0) {
                  while (FUN_141b32a20() && DAT_145b65d42) {
                    if (!ReadFile(device->handle, input, inputLength, &inputLength, 0))
                      break;
                    ControllerSample sample;
                    memset(&sample, 0, sizeof(sample));
                    sample.timestamp = FUN_141b35040();
                    sample.group = false;
                    FUN_141b3c1f0(device, input, 78ul < inputLength ? 78ul : inputLength,
                                  false, &sample);
                    FUN_141b34770(device->id, &sample);
                    timeBeginPeriod(DAT_14384686c);
                    Sleep(2);
                    timeEndPeriod(DAT_14384686c);
                  }
                }
              } else
                GetLastError();
            }
          } else
            GetLastError();
        }
      }
    }
    release = DAT_145b67280;
    FreeIfAllocated(input, release);
    FreeIfAllocated(feature, release);
  freeDescriptors:
    FreeIfAllocated(buttons, release);
    FreeIfAllocated(values, release);
    FreeIfAllocated(features, release);
    HidD_FreePreparsedData(reports.data);
  }
  FUN_141b34db0(device->id);
  if (!FUN_141b35790()) {
    if (!device->wireless)
      CloseHandle(device->handle);
    Free(device->path);
    memset(device, 0, sizeof(*device));
    FUN_141b357c0();
  }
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
}   // namespace f4m_141b3a070

// @f4 0x141b3aed0
namespace f4m_141b3aed0 {
// HID feature-report read (no PDB name; same library as tried/0x141b37e50, whose HID types are reused here).
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
extern void *(*DAT_145b67288)(size_t); // optional user allocator
extern void (*DAT_145b67280)(void *);   // optional user free
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

enum ReportStatus {
  reportOk = 0,
  reportFailed = 0x8001002b,
  lengthExceeded = 0x80010028,
  insufficientMemory = 0x80010004
};

unsigned FUN_141b3aed0(void *handle, unsigned char *data, unsigned char count, unsigned short length) {
  memset(data, 0, count);
  if (handle) {
    PreparsedData *preparsed;
    if (!HidD_GetPreparsedData(handle, &preparsed))
      return reportFailed;
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    if (HidP_GetCaps(preparsed, &caps) != 0x110000) {
      HidD_FreePreparsedData(preparsed);
      return reportFailed;
    }
    unsigned featureLength = caps.featureReportLength;
    size_t size = featureLength;
    if (featureLength >= length) {
      unsigned char *buffer =
          static_cast<unsigned char *>(DAT_145b67288 ? DAT_145b67288(featureLength) : malloc(featureLength));
      if (buffer) {
        if (featureLength > 64) {
          // The listing tests the count as a signed int loop bound (movzx, test, jle), stores 0xff to the first byte
          // only and returns: a loop over the output that returns on its first pass (it also leaks the buffer and
          // the preparsed data, as the game does).
          for (int i = 0; i < count; ++i) {
            data[i] = 0xff;
            return reportOk;
          }
        }
        memset(buffer, 0, size);
        buffer[0] = length == 7 ? 0xe5 : 0x12;
        if (HidD_GetFeature(handle, buffer, length)) {
          for (int i = 0; i < count; ++i)
            data[i] = buffer[6 - i];
          if (DAT_145b67280)
            DAT_145b67280(buffer);
          else
            free(buffer);
          HidD_FreePreparsedData(preparsed);
        } else {
          if (DAT_145b67280)
            DAT_145b67280(buffer);
          else
            free(buffer);
          GetLastError();
          HidD_FreePreparsedData(preparsed);
          return reportFailed;
        }
      } else {
        HidD_FreePreparsedData(preparsed);
        return insufficientMemory;
      }
    } else {
      HidD_FreePreparsedData(preparsed);
      return lengthExceeded;
    }
  }
  return reportOk;
}
}   // namespace f4m_141b3aed0
