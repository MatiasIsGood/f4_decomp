// src/f4staging/f4blk_141f40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f46090
namespace f4m_141f46090 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() = 0;
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_14382a4d0;
extern void FUN_1416ddfb0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1416de070(uint64_t, uint64_t, uint64_t);
extern void FUN_1416de130(uint64_t);
extern void FUN_14174d030(uint64_t, uint64_t);
extern uint64_t FUN_141f44c00(uint64_t, uint64_t);

void FUN_141f46090(int64_t argument1,int64_t argument2)
{
  uint32_t value1;
  int value2;
  uint64_t *value3;
  int64_t *value4;
  int64_t value5;
  uint64_t value6;
  int64_t value7;
  int64_t value8;
  uint64_t *value9;
  int value10;
  int reqBytes;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value5 = FUN_141f44c00((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
  if (value5 != 0) {
    value10 = 0;
    *(uint32_t *)(value5 + 0x18) = 0;
    *(uint32_t *)(value5 + 0x28) = 0;
    value1 = *(uint32_t *)(value5 + 0x1c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x20)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&DAT_14382a4d0)->bufFree(*(void **)(value5 + 0x10), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x20) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&DAT_14382a4d0)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x10) = value6;
      *(int *)(value5 + 0x1c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x20);
    value7 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x10);
    *(int *)(value5 + 0x18) = value2;
    value8 = *(int64_t *)(argument2 + 0x18);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value8 - (int64_t)value3) + (int64_t)value9);
        value7 = value7 + -1;
        value9 = value9 + 1;
      } while (value7 != 0);
    }
    value1 = *(uint32_t *)(value5 + 0x2c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x30)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&DAT_14382a4d0)->bufFree(*(void **)(value5 + 0x20), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x30) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&DAT_14382a4d0)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x20) = value6;
      *(int *)(value5 + 0x2c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x30);
    value8 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x20);
    *(int *)(value5 + 0x28) = value2;
    value5 = *(int64_t *)(argument2 + 0x28);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value5 - (int64_t)value3) + (int64_t)value9);
        value8 = value8 + -1;
        value9 = value9 + 1;
      } while (value8 != 0);
    }
    if (0 < *(int *)(argument1 + 0x38)) {
      value5 = 0;
      do {
        value4 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x30));
        ((Callback3V)(*(uint64_t *)(*value4 + 0x38)))((uint64_t)(value4), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
        value10 = value10 + 1;
        value5 = value5 + 8;
      } while (value10 < *(int *)(argument1 + 0x38));
    }
  }
  else {
    FUN_1416de070((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    FUN_14174d030((uint64_t)(buffer228), (uint64_t)("Character does not exist in client."));
    FUN_1416ddfb0((uint64_t)(0x4fda0119), (uint64_t)(buffer208), (uint64_t)("VisualDebugger\\Client\\hkbBehaviorClient.cpp"), (uint64_t)(0x30d));
    FUN_1416de130((uint64_t)(buffer228));
  }
  return;
}
}   // namespace f4m_141f46090

// @f4 0x141f46f40
namespace f4m_141f46f40 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_141f46f40(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  int value3;

  value3 = 0;
  *(uint8_t *)(argument1 + 0x78) = *(uint8_t *)(argument2 + 0x10);
  if (0 < *(int *)(argument1 + 0x38)) {
    value2 = 0;
    do {
      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x30));
      ((Callback3V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(*(uint8_t *)(argument2 + 0x10)));
      value3 = value3 + 1;
      value2 = value2 + 8;
    } while (value3 < *(int *)(argument1 + 0x38));
  }
  return;
}
}   // namespace f4m_141f46f40

// @f4 0x141f46fb0
namespace f4m_141f46fb0 {
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    void clear();
    void insert(unsigned __int64 key, unsigned __int64 val);
    char m_storage[24];
};


class hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_variableNames;
};

class hkbBehaviorClient {
public:
    void handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info) throw();
private:
    char m_pad[0x40];
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_eventNameToIdMap;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_variableNameToIdMap;
};

// src: PC_PDB_2019 0x141f46fb0
void hkbBehaviorClient::handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info)
{
    (m_eventNameToIdMap.clear)();
    (m_variableNameToIdMap.clear)();
    m_linkedSymbolInfo = &info;
    int eventIndex = 0;
    const int long numEvents = (&m_linkedSymbolInfo->m_eventNames)[0].getSize();
    for (long long i = 0; i < numEvents; ++i, ++eventIndex)
    {
        m_eventNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_eventNames.begin()[i].cString()), eventIndex);
    }
    int variableIndex = 0;
    const long long numVariables = m_linkedSymbolInfo->m_variableNames.getSize();
    for (long long i = 0; i < numVariables; ++i, ++variableIndex)
    {
        m_variableNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_variableNames.begin()[i].cString()), variableIndex);
    }
}
}   // namespace f4m_141f46fb0
