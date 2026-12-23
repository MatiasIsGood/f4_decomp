// src/f4staging/f4blk_141b20000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include <io.h>

// @f4 0x141b27a00
namespace f4m_141b27a00 {
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool IsGood() const;
  size_t m_uiAbsoluteCurrentPos;
};
class NiMemStream : public NiBinaryStream {
public:
  NiMemStream(void *, size_t);
  virtual ~NiMemStream();
  char *m_pBuffer;
  size_t m_uiPos, m_uiEnd, m_uiAllocSize;
  bool m_bUserMemory, m_bFreeze;
};
extern unsigned __int64 FUN_141b3f1f0(NiBinaryStream *, char *, size_t);
extern char DAT_142e0d680[];
enum PC_GAMEPAD_TYPE : int;
class ControlMap {
public:
  struct UserEventMapping {
    const char *eventID;
    int inputKey;
    unsigned char byIndexInContext;
    bool remappable, linked;
    int userEventGroupFlag;
  };
  struct MappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    UserEventMapping *begin() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data);
    }
    UserEventMapping *end() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data) + size;
    }
  };
  struct InputContext {
    MappingArray deviceMappings[3];
  };
  char singleton;
  InputContext *pControlMapA[33];
  char contextState[52];
  PC_GAMEPAD_TYPE pcGamePadMapType;
  void SwitchGamepadBindings(PC_GAMEPAD_TYPE);

protected:
  static int MappingsValueCompFunc(const UserEventMapping &,
                                   const UserEventMapping &);
};
typedef int (*MappingComparator)(const ControlMap::UserEventMapping &,
                                 const ControlMap::UserEventMapping &);
extern unsigned FUN_141b2a730(ControlMap::MappingArray &,
                              const MappingComparator &, unsigned, unsigned);
extern void FUN_141b2a820(ControlMap::MappingArray &, const MappingComparator &,
                          unsigned, unsigned);
extern void FUN_141b28b90(ControlMap *);
// src: PC_PDB_2019 0x141b27a00
void ControlMap::SwitchGamepadBindings(PC_GAMEPAD_TYPE aGamePadToUse) {
  NiMemStream stream(DAT_142e0d680, 257);
  NiBinaryStream &arStream = stream;
  if (!arStream.IsGood() || pcGamePadMapType == aGamePadToUse)
    return;
  char pbufferA[1024] = {0}, tempString[1024];
  unsigned row = 1;
  unsigned uihardwareVal = 0;
  char *context = 0;
  unsigned translationTable[2][32] = {0};
  while (FUN_141b3f1f0(&arStream, pbufferA, sizeof(pbufferA))) {
    if (pbufferA[0] && !(pbufferA[0] == '/' && pbufferA[1] == '/') &&
        pbufferA[0] != ' ' && pbufferA[0] != '\t' && pbufferA[0] != '\n' &&
        pbufferA[0] != '\r') {
      strncpy_s(tempString, sizeof(tempString), pbufferA,
                sizeof(tempString) - 1);
      tempString[1023] = 0;
      char *token = strtok_s(tempString, "\t\r", &context);
      if (token != NULL) {
        sscanf_s(token, "%x", &uihardwareVal);
        translationTable[0][row] = uihardwareVal;
      }
      for (int col = 1; col < 2; ++col) {
        token = strtok_s(0, "\t\r", &context);
        if (token != NULL) {
          sscanf_s(token, "%x", &uihardwareVal);
          translationTable[col][row] = uihardwareVal;
        }
      }
    }
    ++row;
  }
  for (InputContext *pcontext : pControlMapA) {
    MappingArray &mappings = pcontext->deviceMappings[2];
    for (UserEventMapping &mapping : mappings) {
      for (int i = 0; i < 32; ++i) {
        if (translationTable[pcGamePadMapType][i] ==
            static_cast<unsigned>(mapping.inputKey)) {
          mapping.inputKey = translationTable[aGamePadToUse][i];
          break;
        }
      }
    }
    MappingComparator compare = MappingsValueCompFunc;
    if (mappings.size > 1) {
      unsigned last = mappings.size - 1;
      if (last) {
        unsigned pivot = FUN_141b2a730(mappings, compare, 0, last);
        if (pivot)
          FUN_141b2a820(mappings, compare, 0, pivot - 1);
        if (pivot < mappings.size - 1)
          FUN_141b2a820(mappings, compare, pivot + 1, last);
      }
    }
  }
  FUN_141b28b90(this);
  pcGamePadMapType = aGamePadToUse;
}
}   // namespace f4m_141b27a00

// @f4 0x141b27e60
namespace f4m_141b27e60 {
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* lpFileName);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const { return !size ? 0 : (T*)data; }
    T* end() const { return !size ? 0 : (T*)data + size; }
};

class NiFile {
public:
    enum OpenMode {
        READ_ONLY,
        WRITE_ONLY,
        APPEND_ONLY
    };
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int aiOffset);
    virtual size_t GetPosition() const;
    virtual void GetBufferSize(size_t* apSize) const;
    virtual void SetEndianSwap(bool abDoSwap);
    virtual size_t DoWrite(const void* apBuffer, size_t auiTotalBytes);

    size_t Write(const void* apBuffer, size_t auiTotalBytes) {
        size_t uiWritten = DoWrite(apBuffer, auiTotalBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    size_t uiAbsoluteCurrentPos;
};

class BSFile : public NiBinaryStream {
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, size_t auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abTestOnly, bool abRelative);

    uint8_t aData[0x1a0];
};

template <class T, class Allocator>
class BSTSingletonSDM {
public:
    void* pSingletonPad;
};

struct BSTSingletonSDMOpStaticBuffer {
};

struct UserEventMapping {
    BSFixedString eventID;
    int32_t inputKey;
    uint8_t modifier;
    bool remappable;
    uint8_t pad0E[0xa];
};

namespace UserEvents {
    enum INPUT_CONTEXT_ID {
        ICID_MAIN_GAMEPLAY
    };
    enum INPUT_DEVICE {
        INPUT_DEVICE_KEYBOARD,
        INPUT_DEVICE_MOUSE,
        INPUT_DEVICE_GAMEPAD,
        INPUT_DEVICE_TOTAL
    };
}

enum PC_GAMEPAD_TYPE {
    PC_GAMEPAD_TYPE_DIRECT_X
};

extern char DAT_145edb640[];
extern const char* DAT_143846328;

class ControlMap : public BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> {
public:
    struct InputContext {
        BSTArray<UserEventMapping> DeviceMappingsA[UserEvents::INPUT_DEVICE_TOTAL];
    };
    struct LinkedMapping {
        uint8_t aData[0x20];
    };

    void SaveRemappings();
    void RefreshLinkedMappings();

    InputContext* pControlMapA[33];
    BSTArray<LinkedMapping> LinkedMappingsA;
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;
    uint8_t byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
    PC_GAMEPAD_TYPE pcGamePadMapType;
};

// src: PC_PDB_2019 0x141b27e60
void ControlMap::SaveRemappings()
{
    char dataArr[512] = { 0 };
    char customMappingFile[260];
    strcpy_s(customMappingFile, DAT_145edb640);
    strcat_s(customMappingFile, DAT_143846328);
    if (_access(customMappingFile, 0) != -1)
        DeleteFileA(customMappingFile);
    BSFile remapFile(customMappingFile, NiFile::WRITE_ONLY, 0x2800, false);
    if (remapFile.Open(false, false)) {
        for (uint32_t i = 0; i < UserEvents::INPUT_DEVICE_TOTAL; ++i) {
            dataArr[0] = 5;
            uint16_t uiIndex = 3;
            const BSTArray<UserEventMapping>& mappings = pControlMapA[UserEvents::ICID_MAIN_GAMEPLAY]->DeviceMappingsA[i];
            for (UserEventMapping* pMapping = mappings.begin(), *pEnd = mappings.end(); pMapping != pEnd && uiIndex < 512; ++pMapping) {
                if (pMapping->remappable) {
                    dataArr[uiIndex++] = pMapping->modifier;
                    dataArr[uiIndex++] = (char)(pMapping->inputKey >> 24);
                    dataArr[uiIndex++] = (char)(pMapping->inputKey >> 16);
                    dataArr[uiIndex++] = (char)(pMapping->inputKey >> 8);
                    dataArr[uiIndex++] = (char)pMapping->inputKey;
                }
            }
            dataArr[2] = (char)uiIndex;
            dataArr[1] = (char)(uiIndex >> 8) & 0xf0;
            remapFile.Write(dataArr, uiIndex);
        }
    }
    RefreshLinkedMappings();
}
}   // namespace f4m_141b27e60
