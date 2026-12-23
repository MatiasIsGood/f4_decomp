// src/f4staging/f4blk_141310000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141313320
namespace f4m_141313320 {
struct BSTSmartPointerIntrusiveRefCount {};
namespace BSScript {
class IVirtualMachine;
class Object {
public:
  void IncRef() throw();
  void DecRef() throw();
};
} // namespace BSScript
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) : pPtr(p.pPtr) {
    if (pPtr)
      pPtr->IncRef();
  }
  __forceinline ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRef();
  }
  const BSTSmartPointer &operator=(T *replacement) {
    T *old = pPtr;
    if (replacement != old) {
      if (replacement)
        replacement->IncRef();
      pPtr = replacement;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (pPtr != rhs.pPtr) {
      BSTSmartPointer copy(rhs);
      T *old = pPtr;
      pPtr = copy.pPtr;
      copy.pPtr = old;
    }
    return *this;
  }
  bool operator==(const BSTSmartPointer &rhs) const { return pPtr == rhs.pPtr; }
};
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;

extern const BSFixedString &FUN_140158810() throw();
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned) throw();
extern char DAT_14380db24;
extern void FUN_14131a7d0(const BSFixedString &, const void *) throw();
extern void FUN_141317470(void *, decltype(FUN_14131a7d0) &, bool) throw();

struct BSIntrusiveRefCounted {
  long refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
  void IncRef() { _InterlockedIncrement(&refCount); }
};
namespace GameScript {
namespace Internal {
class CustomEventRelay : public BSIntrusiveRefCounted {
public:
  struct Table {
    unsigned flags, capacity, freeCount, freeOffset;
    const void *sentinel;
    void *allocation;
    void *entries;
    Table()
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_14380db24),
          entries(0) {}
    ~Table() { FUN_141317470(this, FUN_14131a7d0, true); }
  };
  struct EventsHashMap {
    void *policy;
    Table kernel;
  } EventsMap;
  __forceinline void DecRef() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }

  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  void AddRelay(const BSFixedString &, const ObjectPtr &) throw();
};
} // namespace Internal
typedef Internal::CustomEventRelay Relay;
typedef BSTSmartPointer<Relay> RelayPtr;
} // namespace GameScript
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &value, BSTScatterTableEntry *n)
      : key(k), value(value), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  typedef typename Traits::Key Key;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const Key &key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<uint64_t>(key.pPtr), 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline bool find(const Key &key, Entry *&found) const {
    unsigned hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(const Key &key, V &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }

  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const V &value,
             Previous &previous) {
    if (!table)
      return false;
    Entry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, value, sentinel);
      --freeCount;
      return true;
    }
    for (Entry *entry = target; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
    }
    Entry *fresh = GetNewEntry(table);
    if (!fresh)
      return false;
    Entry *home = &table[Hash(target->key) & (capacity - 1)];
    if (home == target) {
      fresh->Init(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, value, sentinel);
    }
    return true;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
  typedef BSTScatterTableKernel<Traits> Kernel;
  void Rehash();

public:
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
namespace GameScript {
typedef BSTScatterTableDefaultKVStorage Storage;
typedef BSTScatterTableEntry<ObjectPtr, RelayPtr, Storage> RelayEntry;
typedef BSTScatterTableTraits<ObjectPtr, RelayPtr, Storage,
                              BSTScatterTableDefaultHashPolicy<ObjectPtr>,
                              BSTScatterTableHeapAllocator<RelayEntry>, 8>
    RelayTraits;
typedef BSTScatterTableBase<RelayTraits> RelayTable;
class CustomEventHandler {
public:
  char singleton[16];
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;
  BSSpinLock CustomEventLock;
  struct {
    void *allocator;
    RelayTable kernel;
  } CustomEventRelays;
  void RegisterForCustomEvent(const ObjectPtr &, const BSFixedString &,
                              const ObjectPtr &) throw();
};
// src: PC_PDB_2019 0x141313320
void CustomEventHandler::RegisterForCustomEvent(
    const ObjectPtr &apEventSource, const BSFixedString &asEventName,
    const ObjectPtr &apEventTarget) throw() {
  if (!apEventSource.pPtr || !apEventTarget.pPtr ||
      asEventName.pData == FUN_140158810().pData)
    return;
  BSAutoLock<BSSpinLock> lock(CustomEventLock);
  RelayPtr prelay;
  if (!CustomEventRelays.kernel.get(apEventSource, prelay) || !prelay.pPtr) {
    prelay = new Relay;
    CustomEventRelays.kernel.set(apEventSource, prelay);
  }
  prelay.pPtr->AddRelay(asEventName, apEventTarget);
}
} // namespace GameScript
}   // namespace f4m_141313320

// @f4 0x1413136f0
namespace f4m_1413136f0 {
void FUN_1413164b0(void* list, void** item);

struct Holder_1413136f0 {
    uint8_t unk00[0x18];
    BSSpinLock lock;
    uint8_t unk20[8];
    uint8_t list28;
};

void FUN_1413136f0(Holder_1413136f0* holder, void** item)
{
    if (*item == 0)
        return;

    BSSpinLock* lock = &holder->lock;
    lock->Lock(0);

    void* local = item;
    FUN_1413164b0(&holder->list28, &local);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1413136f0

// @f4 0x141313770
namespace f4m_141313770 {
namespace BSScript
{
    class Object;
    class IVirtualMachine;
    class Variable;
}

// The intrusive reference-count policy of BSTSmartPointer.  // src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// BSTSmartPointer<T, RefCountPolicy>  // src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;    // 0x00
};

// BSScrapArray<T>  // src: PC_PDB_2019
template <class T>
class BSScrapArray;

// A relay of custom events to the script objects that listen for them.  // src: PC_PDB_2019
namespace GameScript
{
    namespace Internal
    {
        struct CustomEventRelay
        {
            void RelayEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                            const BSFixedString& asEventName,
                            const BSScrapArray<BSScript::Variable>& aArgsA,
                            BSScript::IVirtualMachine& arVM) const;    // 0x141313f40

            long uiRefCount;          // 0x00
            uint32_t uiReserved;      // 0x04
            uint64_t uiReserved2;     // 0x08
            char EventsMap[0x30];     // 0x10  the map of event names to the targets that listen for them
        };
    }
}

// One bucket entry of the custom event relay map.  // src: PC_PDB_2019
struct RelayEntry
{
    BSScript::Object* pKey;                                         // 0x00
    BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;   // 0x08
    RelayEntry* pNext;                                              // 0x10
};

// The relay map of a custom event handler: a scatter table keyed by the script object.  // src: PC_PDB_2019
struct CustomEventRelayMap
{
    char pad00[0x0c];
    uint32_t uiSize;            // 0x0c
    char pad10[0x08];
    RelayEntry* pTerminator;    // 0x18
    char pad20[0x08];
    RelayEntry* pTable;         // 0x28

    bool Find(uint32_t auiHash, const BSTSmartPointer<BSScript::Object>& apKey, RelayEntry*& apEntry) const
    {
        apEntry = 0;
        RelayEntry* entries = pTable;
        if (entries)
        {
            RelayEntry* entry = &entries[auiHash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->pKey == apKey.pPtr)
                    {
                        apEntry = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return apEntry != 0;
    }
};

namespace GameScript
{
    class CustomEventHandler
    {
    public:
        void SendCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                             const BSFixedString& asEventName,
                             const BSScrapArray<BSScript::Variable>& aArgsA) const;    // 0x141313770

        char pad00[0x10];
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // 0x10
        mutable BSSpinLock CustomEventLock;                // 0x18
        CustomEventRelayMap CustomEventRelays;             // 0x20
    };
}

// Calls the memory manager's protected first-use set-up.  // src: PC_PDB_2019
class MemoryManagerAccess : public MemoryManager
{
public:
    static void InitState(char* apBuffer, unsigned int* apInitFence)
    {
        MemoryManager::UpdateInitState(apBuffer, apInitFence);
    }
};

// The empty string published by BSFixedString::QEmptyString, with its init guard and its atexit destructor.
extern BSFixedString DAT_1458d4170;      // 0x1458d4170
extern unsigned int DAT_1458d4178;       // 0x1458d4178
extern const char DAT_142c4bb83[];       // the empty string of the pool

// BSFixedString::BSFixedString  // src: PC_PDB_2019
extern void FUN_141b41d40(BSFixedString* apString, const char* apText);
extern __int64 FUN_142936bcc(void (*apDestructor)());
extern void FUN_142b57d10();

// The memory manager's own buffer and first-use fence.  // src: PC_PDB_2019
extern char DAT_1438cc980[];             // 0x1438cc980
extern unsigned int DAT_1438cce00;       // 0x1438cce00

// BSCRC32::GenerateCRC  // src: PC_PDB_2019
namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiValue, uint32_t auiSeed);
}

// BSTScatterTableBase<...>::KillTable  // src: PC_PDB_2019
extern void FUN_141317470(void* apTable, void (*apFunctor)(), bool abDeallocate);
extern void FUN_14131a7d0();

// GameScript::CustomEventHandler::SendCustomEvent  // src: PC_PDB_2019 0x141313770
void GameScript::CustomEventHandler::SendCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                                     const BSFixedString& asEventName,
                                                     const BSScrapArray<BSScript::Variable>& aArgsA) const
{
    if (apEventSource.pPtr == nullptr)
        return;

    // The empty string of BSFixedString::QEmptyString is built on its first use.
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1u;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    if (asEventName.pData == DAT_1458d4170.pData)
        return;

    BSSpinLock* pLock = &this->CustomEventLock;
    pLock->Lock();

    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apEventSource.pPtr), 0);

    RelayEntry* pEntry;
    const bool bHasRelay = CustomEventRelays.Find(uiHash, apEventSource, pEntry);
    // Q14: the doubled operand keeps the compiler from folding the lookup's bool result away.
    if ((bHasRelay & bHasRelay) != 0)
    {
        Internal::CustomEventRelay* pRelay = pEntry->Value.pPtr;
        if (pRelay != nullptr)
        {
            _InterlockedIncrement(&pRelay->uiRefCount);
            pRelay->RelayEvent(apEventSource, asEventName, aArgsA, *this->pVM.pPtr);
            if (_InterlockedDecrement(&pRelay->uiRefCount) == 0)
            {
                FUN_141317470(&pRelay->EventsMap, FUN_14131a7d0, true);
                if (DAT_1438cce00 != 2)
                    MemoryManagerAccess::InitState(DAT_1438cc980, &DAT_1438cce00);
                reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(pRelay, false);
            }
        }
    }

    if (pLock != nullptr)
    {
        const long lockCount = static_cast<long>(pLock->lockCount);
        const long remaining = lockCount - 1;
        if (remaining == 0)
        {
            pLock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&pLock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&pLock->lockCount);
        }
    }
}
}   // namespace f4m_141313770

// @f4 0x141313910
namespace f4m_141313910 {
struct Object_141313910
{
    const char* text;                     
};

extern "C" Object_141313910 DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;
extern "C" const char DAT_142c4bb83;
extern "C" uint8_t DAT_142b57d10;

void FUN_141b41d40(void* object, const char* text);
void FUN_142936bcc(void* target);
bool FUN_1413139e0(void* object, bool flag, void* arg2, void* arg3, Object_141313910* name, void* arg4);

bool FUN_141313910(void* object, void* arg2, void* arg3, void* arg4)
{
    uint32_t flags = DAT_1458d4178;
    Object_141313910* name = &DAT_1458d4170;

    if ((flags & 1) == 0)
    {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(name, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    return FUN_1413139e0(object, true, arg2, arg3, name, arg4);
}
}   // namespace f4m_141313910

// @f4 0x1413139b0
namespace f4m_1413139b0 {
void FUN_1413139e0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1413139b0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1413139e0(auiArg0, 0, auiArg1, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1413139b0

// @f4 0x1413139e0
namespace f4m_1413139e0 {
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    const char* pData;
};

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol: the characters live inside the string object)
class FixedLengthMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,64,FixedLengthMemoryManagementPol>; only the parts used here)
template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...) throw();

    T cBuffer[N];        // 00
    T* pString;          // 40
    uint16_t sLen;       // 48
    uint16_t sMaxLen;    // 4a
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

void FUN_14270a120(void* apMessage) throw();   // BSScript::ICachedErrorMessage::ICachedErrorMessage
void FUN_14270a140(void* apMessage) throw();   // BSScript::ICachedErrorMessage::~ICachedErrorMessage

namespace BSScript
{
    class Object;

    // src: RTTI (BSScript::ICachedErrorMessage, modelled with its vtable pointer as a field)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const void* apVftable)
        {
            FUN_14270a120(this);
            vftable = apVftable;
        }
        ~ICachedErrorMessage() { FUN_14270a140(this); }

        const void* vftable;   // 00
    };

    namespace Internal
    {
        class CustomEventRelay;

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable for the handler's header line)
        extern const void* const DAT_142d8f710[];

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<F>: formats the message lazily through F)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& arFunctor) : ICachedErrorMessage(DAT_142d8f710), rFunctor(arFunctor) {}

            const F& rFunctor;          // 08
            BSFixedString kMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(const F& arFunctor, Severity aeSeverity)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(arFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    };
}

namespace GameScript
{
    namespace Internal
    {
        class CustomEventRelay;
    }

    // src: PC_PDB_2019 (BSTHashMap<BSTSmartPointer<Object>, BSTSmartPointer<CustomEventRelay>> entry)
    struct CustomEventRelayEntry
    {
        BSScript::Object* pObject;                  // 00 key
        Internal::CustomEventRelay* pRelay;         // 08 value
        CustomEventRelayEntry* pNext;               // 10 chain link, null when the slot is free
    };

    // src: PC_PDB_2019 (BSTHashMap<..., BSTDefaultScatterTable>; only the parts used here)
    struct CustomEventRelayMap
    {
        uint32_t pad00[3];
        uint32_t uiCapacity;                        // 0c
        char pad10[0x28 - 0x10];
        CustomEventRelayEntry* pEntries;            // 28

        CustomEventRelayEntry* End() const { return pEntries ? pEntries + uiCapacity : 0; }
    };

    // Reasoned: the header line's message lambda (captures the line prefix).
    struct HeaderMessage
    {
        const char* pLinePrefix;
    };

    // Reasoned: the per-relay lambda's captures.
    struct RelayDumper
    {
        bool bIncludePersistenceInfo;               // 00
        unsigned __int64 uiObject;                  // 08
        const BSFixedString& rScriptName;           // 10
        BSScript::ErrorLogger& rLogger;             // 18
        BSStringT<char, 64, FixedLengthMemoryManagementPol>& rPrefix;   // 20
    };

    // src: PC_PDB_2019 (GameScript::CustomEventHandler; only the parts used here)
    class CustomEventHandler
    {
    public:
        char pad00[0x18];
        BSSpinLock CustomEventLock;                 // 18
        CustomEventRelayMap CustomEventRelays;      // 20

    private:
        void DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char* apLinePrefix, unsigned __int64 aObject,
                                      const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
    };
}

// <lambda_f2366b676a57d018914eecf0c87ae936>::operator(): logs one relay.
BSContainer::ForEachResult FUN_141315d60(const GameScript::RelayDumper* apDumper, BSScript::Object* const& arpObject,
                                         GameScript::Internal::CustomEventRelay* const& arpRelay) throw();

// "%s\t": the indented line prefix.
extern const char DAT_142d8e0e0[];

// src: PC_PDB_2019 0x1413139e0 (Game/Script/EventHandlers/BGSGameScriptCustomEventHandler.cpp)
// Logs a header line, then every custom event relay of the given object.
void GameScript::CustomEventHandler::DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char* apLinePrefix,
                                                              unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                              BSScript::ErrorLogger& arLogger) const
{
    BSStringT<char, 64, FixedLengthMemoryManagementPol> kPrefix;
    kPrefix.SPrintF(DAT_142d8e0e0, apLinePrefix);
    HeaderMessage kHeader = { apLinePrefix };
    arLogger.PostError(kHeader, BSScript::ErrorLogger::kInfo);

    BSAutoLock<BSSpinLock> kLock(const_cast<BSSpinLock&>(CustomEventLock));
    RelayDumper kDumper = { aIncludePersistenceInfo, aObject, aScriptName, arLogger, kPrefix };
    CustomEventRelayEntry* pEntries = CustomEventRelays.pEntries;
    CustomEventRelayEntry* pEntry = 0;
    CustomEventRelayEntry* pScanEnd = 0;
    if (pEntries)
    {
        pEntry = pEntries;
        pScanEnd = pEntries + CustomEventRelays.uiCapacity;
        bool bFound = false;
        while (!bFound && pEntry < pScanEnd)
        {
            if (pEntry->pNext)
                bFound = true;
            else
                ++pEntry;
        }
    }
    CustomEventRelayEntry* pEnd = CustomEventRelays.End();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (pEntry != pEnd && eResult == BSContainer::kContinue)
    {
        eResult = FUN_141315d60(&kDumper, pEntry->pObject, pEntry->pRelay);
        do
            ++pEntry;
        while (pEntry < pScanEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_1413139e0

// @f4 0x141313b80
namespace f4m_141313b80 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char DAT_142c4bb83[];

struct FormatBuffer_141313b80
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

const char* FUN_141b41fe0(void* name);
void FUN_140550b00(FormatBuffer_141313b80* out, const char* format, const char* arg);

void FUN_141313b80(void* source, BSFixedString* result)
{
    FormatBuffer_141313b80 text;
    text.pString = 0;
    text.length = 0;
    FUN_140550b00(&text, "::remote_%s", FUN_141b41fe0(source));
    *result = text.pString ? text.pString : DAT_142c4bb83;
}
}   // namespace f4m_141313b80

// @f4 0x141313f10
namespace f4m_141313f10 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void FUN_141313f10(Arg* arg);
};

void FUN_141316640(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FUN_141313f10(Arg* arg)
{
    Arg* copy = arg;
    FUN_141316640(&member, &copy);
}
}   // namespace f4m_141313f10
