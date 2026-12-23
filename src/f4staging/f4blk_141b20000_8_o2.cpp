// src/f4staging/f4blk_141b20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x141b28080
namespace f4m_141b28080 {
struct UserEventMapping
{
    BSFixedString EventID;             // +0x00
    int iInputKey;                     // +0x08
    unsigned __int8 byIndexInContext;  // +0x0C
    bool bRemappable;                  // +0x0D
    bool bLinked;                      // +0x0E
    int eUserEventGroupFlag;           // +0x10
};

// BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>: the allocator block first, then the element count.
struct UserEventMappingArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ControlMapInputContext
{
    UserEventMappingArray DeviceMappings[3];  // +0x00
};

struct ControlMap
{
    char singletonGap;                        // +0x00, storage of the singleton base
    ControlMapInputContext* pControlMapA[33]; // +0x08
};

// BSFile: an NiBinaryStream/NiFile specialized for the game's files.  src: PDB 1.10.155
struct BSFile;

struct BSFileVtbl
{
    void* dtr;                                                                          // +0x00
    void* isValid;                                                                      // +0x08
    void* Seek;                                                                         // +0x10
    void* GetPosition;                                                                  // +0x18
    void* GetBufferInfo;                                                                // +0x20
    unsigned __int64 (*DoRead)(BSFile* file, void* buffer, unsigned __int64 bytes);      // +0x28
    unsigned __int64 (*DoWrite)(BSFile* file, const void* buffer, unsigned __int64 bytes); // +0x30
};

struct BSFile
{
    const BSFileVtbl* vtable;                 // +0x00
    unsigned __int64 m_uiAbsoluteCurrentPos;  // +0x08
    char m_fileState[0x1A0];                  // +0x10, the rest of the NiFile/BSFile state
};

typedef int (*UserEventMappingCompare)(const UserEventMapping& left, const UserEventMapping& right);

// Callees.  src: PDB 1.10.155
void FUN_141b54c50(BSFile* file, const char* fileName, int mode, unsigned int flags, bool async);
unsigned __int64 FUN_141b55a20(BSFile* file);
void FUN_141b54f60(BSFile* file);
void FUN_141b54da0(BSFile* file);
void FUN_141b29d00(ControlMap* controlMap, int device, const unsigned __int8* buffer, unsigned int size);
void FUN_141b28b90(ControlMap* controlMap);
int FUN_141b2a190(const UserEventMapping& left, const UserEventMapping& right);
unsigned int FUN_141b2a730(UserEventMappingArray* mappings, UserEventMappingCompare* compare, unsigned int first, unsigned int last);
void FUN_141b2a820(UserEventMappingArray* mappings, UserEventMappingCompare* compare, unsigned int first, unsigned int last);
void FUN_142936d38(void* dest, int value, unsigned __int64 count);

// Globals.  src: PDB 1.10.155
extern char DAT_145edb640[];          // BSUtilities::pPersonalPath
extern const char* DAT_143846328;     // sControlsRemapFile.uValue.str

// ControlMap::LoadRemappingsFromFile  // src: PDB 1.10.155
void __fastcall FUN_141b28080(ControlMap* controlMap)
{
    BSFile remapFile;
    unsigned __int8 pbufferA[512];
    char customMappingFile[272];
    UserEventMappingCompare compare;

    strcpy_s(customMappingFile, 0x104, DAT_145edb640);
    strcat_s(customMappingFile, 0x104, DAT_143846328);

    FUN_141b54c50(&remapFile, customMappingFile, 0, 0x2800, false);
    if (FUN_141b55a20(&remapFile) != 0)
    {
        pbufferA[0] = 0;
        FUN_142936d38(&pbufferA[1], 0, 0x1FF);

        unsigned int device = 0;
        do
        {
            remapFile.m_uiAbsoluteCurrentPos += remapFile.vtable->DoRead(&remapFile, pbufferA, 3);
            unsigned __int16 length = (unsigned __int16)((pbufferA[1] << 8) | pbufferA[2]);
            remapFile.m_uiAbsoluteCurrentPos += remapFile.vtable->DoRead(&remapFile, &pbufferA[3], length - 3);

            FUN_141b29d00(controlMap, device, pbufferA, 0x200);
            FUN_141b28b90(controlMap);

            ControlMapInputContext* context = controlMap->pControlMapA[0];
            compare = FUN_141b2a190;
            UserEventMappingArray* mappings = &context->DeviceMappings[device];
            unsigned int size = mappings->size;
            if (size > 1)
            {
                unsigned int last = size - 1;
                if (last != 0)
                {
                    unsigned int pivot = FUN_141b2a730(mappings, &compare, 0, last);
                    if (pivot != 0)
                        FUN_141b2a820(mappings, &compare, 0, pivot - 1);
                    if (pivot < mappings->size - 1)
                        FUN_141b2a820(mappings, &compare, pivot + 1, last);
                }
            }
            ++device;
        } while (device < 3);

        FUN_141b54f60(&remapFile);
    }
    FUN_141b54da0(&remapFile);
}
}   // namespace f4m_141b28080

// @f4 0x141b282b0
namespace f4m_141b282b0 {
extern unsigned char DAT_142e0b7e0[];
void FUN_141b2a1d0(void*, void*);

void FUN_141b282b0(void* apArg1)
{
    FUN_141b2a1d0(apArg1, DAT_142e0b7e0);
}
}   // namespace f4m_141b282b0

// @f4 0x141b285a0
namespace f4m_141b285a0 {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

extern BSReadWriteLock DAT_145b5be70;   // guards the input context stack

namespace UserEvents
{
    enum INPUT_CONTEXT_ID
    {
        ICID_MAIN_GAMEPLAY = 0,
        ICID_CONSOLE = 6,
        ICID_COUNT = 0x21,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __declspec(noalias) bool Insert(unsigned int auiIndex, const T& arItem);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    T& Last() { return (*this)[size - 1]; }

    void Push(const T& arItem)
    {
        const T kItem = arItem;
        BSTArrayAllocatorFunctor<Allocator> kAllocFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kAllocFunctor, Allocator::capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(kItem);
    }
};

// src: PC_PDB_2019 (ControlMap: ContextPriorityStack at 0x128)
class ControlMap
{
public:
    enum
    {
        MAX_CONTEXT_DEPTH = 16,
    };

    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext);

    char cData000[0x128];
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;   // 0x128
};

// Pushes an input context (at most 16 deep). Main gameplay goes to the bottom, and a context pushed while the console
// is on top goes beneath the console.
// src: PC_PDB_2019 0x141b285a0
void ControlMap::PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext)
{
    const UserEvents::INPUT_CONTEXT_ID eNewContext = aeNewActiveContext;
    DAT_145b5be70.LockForWrite();
    if (ContextPriorityStack.size < MAX_CONTEXT_DEPTH && eNewContext < UserEvents::ICID_COUNT)
    {
        if (ContextPriorityStack.size && eNewContext == UserEvents::ICID_MAIN_GAMEPLAY)
            ContextPriorityStack.Insert(0, aeNewActiveContext);
        else if (ContextPriorityStack.size && ContextPriorityStack.Last() == UserEvents::ICID_CONSOLE)
            ContextPriorityStack.Insert(ContextPriorityStack.size - 1, aeNewActiveContext);
        else
            ContextPriorityStack.Push(eNewContext);
    }
    DAT_145b5be70.UnlockWrite();
}
}   // namespace f4m_141b285a0

// @f4 0x141b287b0
namespace f4m_141b287b0 {
void FUN_141b285a0(void* a, void* b);
void FUN_141b28690(void* a, void* b);

// src: reasoned; picks FUN_141b285a0 or FUN_141b28690 by the flag. Name unknown.
void FUN_141b287b0(void* a, void* b, bool flag)
{
    if (flag) {
        FUN_141b285a0(a, b);
    } else {
        FUN_141b28690(a, b);
    }
}
}   // namespace f4m_141b287b0

// @f4 0x141b287d0
namespace f4m_141b287d0 {
// src: PC_PDB_2019
namespace BSStringPool {
class Entry;
}

// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& rhs) throw();

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead() throw();
};

extern BSReadWriteLock DAT_145b5be70;

// src: PC_PDB_2019 (scoped read lock type)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

private:
    BSReadWriteLock& lock;
};

// src: PC_PDB_2019
template <class T>
struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Storage>
struct BSTSDMTraits : Storage {};

template <class Traits>
struct BSTSingletonSDMBase : Traits {};

template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>> {
    static T* GetSingleton();
};

// src: PC_PDB_2019
namespace UserEvents {
enum INPUT_CONTEXT_ID : int;
}

// src: PC_PDB_2019 (array iterator type)
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : current(current) {}
    ~BSTArrayConstIterator() {}

    const T& operator*() const { return *current; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    BSTArrayConstIterator& operator++() {
        ++current;
        return *this;
    }

private:
    const T* current;
};

// src: PC_PDB_2019 (array type); reasoned iterator names
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class reverse_iterator {
    public:
        explicit reverse_iterator(T* current) : current(current) {}
        ~reverse_iterator() {}

        bool operator!=(const reverse_iterator& rhs) const { return current != rhs.current; }
        const T& operator*() const { return *current; }
        reverse_iterator& operator++() {
            --current;
            return *this;
        }

    private:
        T* current;
    };

    T* begin() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data);
    }

    T* end() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) + size;
    }

    T* last() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) + (size - 1);
    }

    T* beforeBegin() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) - 1;
    }
};

// src: PC_PDB_2019 (class and member names); reasoned mapping fields
class ControlMap {
public:
    bool IsEventDefined(const BSFixedString& arSearchString);

private:
    struct UserEventMapping {
        BSFixedString eventID;
        uint32_t inputKey;
        bool remappable;
        bool linked;
        bool userEventCombo;
        int32_t userEventGroupFlag;

        UserEventMapping()
            : inputKey(UINT32_MAX), remappable(false), linked(false), userEventCombo(false), userEventGroupFlag(-1) {}
    };

    struct InputContext {
        BSTArray<UserEventMapping> deviceMappings[3];
    };

    static bool FindMapping(const InputContext* context, int device, const BSFixedString& searchString,
                            UserEventMapping& result) {
        if (context) {
            const BSTArray<UserEventMapping>* mappings = &context->deviceMappings[device];
            typedef BSTArrayConstIterator<UserEventMapping> Iterator;
            for (Iterator mapping(mappings->begin()), end(mappings->end()); mapping != end; ++mapping) {
                if ((*mapping).eventID.pData == searchString.pData) {
                    result = *mapping;
                    return true;
                }
            }
        }
        return false;
    }

    struct LinkedMapping;

    BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> singleton;
    InputContext* pControlMapA[33];
    BSTArray<LinkedMapping> LinkedMappingsA;
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;
};

// src: PC_PDB_2019 0x141b287d0
bool ControlMap::IsEventDefined(const BSFixedString& arSearchString) {
    BSAutoReadLock lock(DAT_145b5be70);
    UserEventMapping unused;
    bool found = false;
    for (unsigned int device = 0; !found && device < 3; ++device) {
        typedef BSTArray<UserEvents::INPUT_CONTEXT_ID>::reverse_iterator ReverseIterator;
        for (ReverseIterator context(ContextPriorityStack.last());
             !found && context != ReverseIterator(ContextPriorityStack.beforeBegin()); ++context) {
            found = FindMapping(pControlMapA[*context], device, arSearchString, unused);
        }
    }
    return found;
}
}   // namespace f4m_141b287d0

// @f4 0x141b28970
namespace f4m_141b28970 {
void FUN_141b28970(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x140) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x140) + 1);
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x140);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value1)) == 0)) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x140) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) - 1);
        return;
    }
    return;
}
}   // namespace f4m_141b28970

// @f4 0x141b289a0
namespace f4m_141b289a0 {
class BSFixedString {
public:
  BSFixedString() throw();
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &aRhs) throw();
  bool operator==(const BSFixedString &aRhs) const { return pData == aRhs.pData; }
  const char *pData;
};
class BSFixedStringCS : public BSFixedString {};
enum INPUT_DEVICE {};
namespace UserEvents {
enum INPUT_CONTEXT_ID {};
}
class BSInputDeviceManager {
public:
  bool GetButtonNameFromID(INPUT_DEVICE aeDevice, int aiButtonID,
                           BSFixedStringCS &arOutName) const throw();
};
extern BSInputDeviceManager *DAT_145a5f668;

class ControlMap {
public:
  struct UserEventMapping {
    BSFixedString eventID;
    int inputKey;
    unsigned char byIndexInContext;
    bool remappable;
    bool linked;
    int userEventGroupFlag;
    UserEventMapping()
        : inputKey(-1), byIndexInContext(0), remappable(false), linked(false),
          userEventGroupFlag(-1) {}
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
  char singleton[8];
  InputContext *pControlMapA[33];
  __forceinline bool GetMappingFromEventName(const BSFixedString &arEventID,
                               INPUT_DEVICE aeDevice,
                               UserEvents::INPUT_CONTEXT_ID aeContext,
                               UserEventMapping &arMapping) const {
    InputContext *pContext = pControlMapA[aeContext];
    if (pContext) {
      for (UserEventMapping &mapping : pContext->deviceMappings[aeDevice]) {
        if (mapping.eventID == arEventID) {
          arMapping = mapping;
          if (arMapping.inputKey != 0xFF)
            return true;
          break;
        }
      }
    }
    return false;
  }
  bool GetButtonNameFromUserEvent(const BSFixedString &arUserEvent,
                                  INPUT_DEVICE aeDevice,
                                  unsigned int aInputContextIdx,
                                  BSFixedStringCS &arButtonName);
};

// src: PC_PDB_2019 0x141b289a0
bool ControlMap::GetButtonNameFromUserEvent(const BSFixedString &arUserEvent,
                                            INPUT_DEVICE aeDevice,
                                            unsigned int aInputContextIdx,
                                            BSFixedStringCS &arButtonName) {
  UserEventMapping foundMapping;
  bool bFound = false;
  if (aInputContextIdx <= 32)
    bFound = GetMappingFromEventName(
        arUserEvent, aeDevice, (UserEvents::INPUT_CONTEXT_ID)aInputContextIdx,
        foundMapping);
  if (!bFound) {
    for (unsigned int i = 0; !bFound && i < 33; ++i)
      bFound = GetMappingFromEventName(arUserEvent, aeDevice,
                                       (UserEvents::INPUT_CONTEXT_ID)i,
                                       foundMapping);
  }
  if (bFound)
    DAT_145a5f668->GetButtonNameFromID(aeDevice, foundMapping.inputKey,
                                       arButtonName);
  return bFound;
}
}   // namespace f4m_141b289a0

// @f4 0x141b28b90
namespace f4m_141b28b90 {
struct InputName {
  const char *text;
};
extern void FUN_141b41ca0(InputName *);
extern void FUN_141b41ed0(InputName *, const InputName *);
extern void FUN_141b41e60(InputName *);
template <class T> struct InputArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase entries;
  bool empty() const { return entries.size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(storage.data); }
  T *end() const {
    return empty() ? 0 : static_cast<T *>(storage.data) + entries.size;
  }
};
struct UserEventMapping {
  InputName event;
  int key;
  unsigned char index, remappable;
  bool linked;
  int group;
  void init() {
    FUN_141b41ca0(&event);
    key = -1;
    index = remappable = 0;
    linked = false;
    group = -1;
  }
  void assign(const UserEventMapping &rhs) {
    FUN_141b41ed0(&event, &rhs.event);
    key = rhs.key;
    index = rhs.index;
    remappable = rhs.remappable;
    linked = rhs.linked;
    group = rhs.group;
  }
};
struct LinkedMapping {
  InputName destination;
  int context, device, sourceContext;
  InputName source;
};
typedef InputArray<UserEventMapping> MappingArray;
typedef int (*MappingCompare)(const UserEventMapping &,
                              const UserEventMapping &);
extern int FUN_141b2a190(const UserEventMapping &, const UserEventMapping &);
extern unsigned FUN_141b2a730(MappingArray *, MappingCompare &, unsigned,
                              unsigned);
extern void FUN_141b2a820(MappingArray *, MappingCompare &, unsigned, unsigned);
static inline void sortMappings(MappingArray &mappings,
                                MappingCompare compare) {
  if (mappings.entries.size > 1) {
    unsigned last = mappings.entries.size - 1;
    if (last > 0) {
      unsigned pivot = FUN_141b2a730(&mappings, compare, 0, last);
      if (pivot > 0)
        FUN_141b2a820(&mappings, compare, 0, pivot - 1);
      if (pivot < mappings.entries.size - 1)
        FUN_141b2a820(&mappings, compare, pivot + 1, last);
    }
  }
}
struct InputContext {
  MappingArray device[3];
};
struct ControlMap {
  void *eventState;
  InputContext *contexts[33];
  InputArray<LinkedMapping> links;
  bool find(UserEventMapping &result, const LinkedMapping &link) const {
    InputContext *context = contexts[link.sourceContext];
    if (context) {
      for (UserEventMapping &mapping : context->device[link.device]) {
        if (mapping.event.text == link.source.text) {
          result.assign(mapping);
          return true;
        }
      }
    }
    return false;
  }
  void RefreshLinkedMappings();
};
// src: REASONED, resolve linked user events for each input context and device.
void ControlMap::RefreshLinkedMappings() {
  for (unsigned i = 0; i < 33; ++i) {
    for (unsigned short device = 0; device < 3; ++device) {
      if (contexts[i]) {
        for (UserEventMapping &mapping : contexts[i]->device[device]) {
          if (mapping.linked)
            mapping.key = 0x7fffffff;
        }
      }
    }
  }
  for (LinkedMapping &link : links) {
    for (UserEventMapping &mapping :
         contexts[link.context]->device[link.device]) {
      UserEventMapping source;
      source.init();
      if (mapping.event.text == link.destination.text &&
          mapping.key == 0x7fffffff && find(source, link)) {
        mapping.key = source.key;
        sortMappings(contexts[link.context]->device[link.device],
                     FUN_141b2a190);
        FUN_141b41e60(&source.event);
        break;
      }
      FUN_141b41e60(&source.event);
    }
  }
}
}   // namespace f4m_141b28b90

// @f4 0x141b28e60
namespace f4m_141b28e60 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b2b140(uint64_t);
extern void FUN_141b41e60(uint64_t);

void FUN_141b28e60(int64_t argument1)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;
  uint64_t value4;
  int64_t *value5;

  value3 = 0x21;
  value5 = (int64_t *)(argument1 + 8);
  do {
    value1 = (int64_t *)*value5;
    if (value1 != (int64_t *)0x0) {
      value2 = *value1;
      if (value2 != 0) {
        if (*(uint32_t *)(value1 + 2) != 0) {
          value4 = (uint64_t)*(uint32_t *)(value1 + 2);
          do {
            FUN_141b41e60((uint64_t)(value2));
            value2 = value2 + 0x18;
            value4 = value4 - 1;
          } while (value4 != 0);
        }
        FUN_141b111f0((uint64_t)(value1));
        *(uint32_t *)(value1 + 2) = 0;
      }
      value2 = *value5;
      if (value2 != 0) {
        FUN_141b2b140((uint64_t)(value2));
        if (DAT_1438cce00 != 2) {
          FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
        }
        FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value2), (uint64_t)(0));
      }
    }
    value5 = value5 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  memset((void *)((int64_t *)(argument1 + 8)), (int)(0), (size_t)(0x108));
  return;
}
}   // namespace f4m_141b28e60
