// src/f4staging/f4blk_141c90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c98170
namespace f4m_141c98170 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// A task queue whose queued count sits at +0xc0.  src: STRING "Queued %u queued Textures."
struct TextureQueue {
    char unknown000[0xc0];
    unsigned int queuedCount;

    bool FUN_141c98170(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool TextureQueue::FUN_141c98170(char* buffer, unsigned int bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Queued %u queued Textures.", queuedCount);
    return true;
}
}   // namespace f4m_141c98170

// @f4 0x141c981a0
namespace f4m_141c981a0 {
void FUN_141c98e70(void* apThis, int* apValue);

void FUN_141c981a0(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_141c98e70(apThis, &iValue);
}
}   // namespace f4m_141c981a0

// @f4 0x141c981c0
namespace f4m_141c981c0 {
// Does nothing (an empty override or callback).
void FUN_141c981c0()
{
}
}   // namespace f4m_141c981c0

// @f4 0x141c981d0
namespace f4m_141c981d0 {
void FUN_141ca8bb0();

void FUN_141c981d0(void)
{
    FUN_141ca8bb0();
    return;
}
}   // namespace f4m_141c981d0

// @f4 0x141c981e0
namespace f4m_141c981e0 {
struct BSFixedString_141c981e0
{
    const char* data;
};

struct BSResourceID_141c981e0
{
    uint64_t unk00;
    uint64_t unk08;
};

extern const char DAT_142e2e0b8[];
extern const char DAT_142c4bb83[];
extern const char DAT_142e2e0c8[];

BSFixedString_141c981e0* FUN_141b41d40(BSFixedString_141c981e0* result, const char* text);
BSResourceID_141c981e0* FUN_141b6f0e0(BSResourceID_141c981e0* result, const char* text);
void FUN_141b7d750(BSFixedString_141c981e0* stream, BSResourceID_141c981e0* id, bool recursive, int flags);
void FUN_141b41e60(BSFixedString_141c981e0* value);

void FUN_141c981e0()
{
    BSFixedString_141c981e0 stream;
    FUN_141b41d40(&stream, DAT_142e2e0b8);

    BSResourceID_141c981e0 id;
    BSResourceID_141c981e0* idPtr = FUN_141b6f0e0(&id, DAT_142c4bb83);
    FUN_141b7d750(&stream, idPtr, true, 0);

    idPtr = FUN_141b6f0e0(&id, DAT_142e2e0c8);
    FUN_141b7d750(&stream, idPtr, true, 0);

    FUN_141b41e60(&stream);
}
}   // namespace f4m_141c981e0

// @f4 0x141c98260
namespace f4m_141c98260 {
// src: PC_PDB_2019 0x141c98260 (function name)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

extern "C" __declspec(dllimport) unsigned long Sleep(unsigned long dwMilliseconds);

class NiTexture;

class NiTexture : public NiRefObject
{
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor and the assignments)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr) { return *this = arPtr.m_pObject; }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSTextureDB
{
    struct DBTraits
    {
        class ArgsType
        {
        public:
            ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB,
                     bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap),
                  bIsDDX(abIsDDX), bIsSRGB(abIsSRGB), AllowDegrade(aAllowDegrade)
            {
            }

            unsigned int uiLoadLevel;   // 00
            bool bIsCubeMap;            // 04
            bool bReplicateCubeMap;     // 05
            bool bIsDDX;                // 06
            bool bIsSRGB;               // 07
            bool AllowDegrade;          // 08
            unsigned char unknown009[0x3];
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    struct FileID
    {
        FileID(const char* apPath);
        FileID(const FileID& aRhs);
        FileID(unsigned int auiFile, unsigned int auiExt);
        FileID();
        const FileID& operator=(const FileID& aRhs);

        unsigned int uiFile;    // 00
        unsigned int uiExt;     // 04
    };

    struct ID : public FileID
    {
        ID(const char* apDir, const char* apFile);
        ID(const char* apPath);
        ID(const ID& aRhs);
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt);
        ID();
        const ID& operator=(const ID& aRhs);

        unsigned int uiDir;     // 08
    };

    struct DAP
    {
        static void* Allocate(unsigned int auiSize);
        static void Deallocate(void* apBlock);
    };

    template <class T>
    struct BSTAtomicValue
    {
        T Value;   // 00
    };

    class Stream;
    struct BSTSmartPointerIntrusiveRefCount
    {
        static void Release(Stream* apPtr);
    };

    template <class T, class TPolicy>
    class BSTSmartPointer
    {
    public:
        ~BSTSmartPointer() { TPolicy::Release(pPtr); }

        T* GetPtr() const { return pPtr; }
        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }

        T* pPtr;    // 00
    };

    struct EntryBase
    {
        ID NameID;                                              // 00
        BSTAtomicValue<volatile unsigned int> Ctrl;                      // 0c
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> pStream;    // 10
    };

    struct Location;

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
        static bool ReleaseEntryAction(EntryBase* apEntry);
        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arResult, unsigned int aPriority) const;

        Location* pRootLocation;                    // 00
        unsigned int ResourcePriorityBase;          // 08
        bool bAllowDeadLoadSkipping;                // 0c
        unsigned char unknown00d[0x3];
    };

    template <class T> class EntryDB;

    template <class T0, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename T0::ArgsType UserArgs;     // 00
            BSFixedString NameText;             // 10
        };
    };

    template <class T0, class TArgs>
    class Entry : public EntryBase
    {
    public:
        Entry<T0, TArgs>* pNext;   // 18
        T0 Data;                // 20
        unsigned int UserFlags; // 28
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(TEntry* apEntry);
        TEntry* GetPtr() const { return pEntry; }

        TEntry* pEntry;         // 00
    };

    template <class T0, class TArgs, class TPolicy, unsigned int I0>
    struct EntryCacheTraits
    {
        typedef Entry<T0, TArgs> EntryType;
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        template <class TFunctor>
        typename TTraits::EntryType* Acquire(const ID& arID, const TFunctor& arFunctor);
        typename TTraits::EntryType* AcquireIfExist(const ID& arID);
        typename TTraits::EntryType* AcquireIfAvail(const ID& arID);

        unsigned char unknown000[0x80];
    };

    template <class TEntry>
    struct EntryQueue
    {
        void Push(TEntry* apEntry);

        unsigned char unknown000[0x8];  // 00 (the lock)
        TEntry* pHead;                  // 08
        TEntry** ppTail;                // 10
    };

    template <class TEntry, unsigned int I0>
    struct EntryBucketQueue
    {
        void Push(TEntry* apEntry) { Buckets[(uiStep + I0 - 1) & (I0 - 1)].Push(apEntry); }

        EntryQueue<TEntry> Buckets[I0];     // 000
        volatile unsigned int uiStep;       // 600
    };

    template <class T0>
    struct EntryDBBase;

    template <>
    struct EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > >
        : public EntryDBBaseUtil
    {
        ErrorCode QueueToStreamer(const char* apNameText,
                                  Entry<NiPointer<NiTexture>,
                                        typename EntryDBTraits<BSTextureDB::DBTraits,
                                                               EntryDB<BSTextureDB::DBTraits> >::CArgs>* apEntry,
                                  unsigned int aPriority, const BSTextureDB::DBTraits::ArgsType& arUserArgs);

        unsigned char unknown010[0x70];
        REntryCache<EntryCacheTraits<NiPointer<NiTexture>,
                                     typename EntryDBTraits<BSTextureDB::DBTraits,
                                                            EntryDB<BSTextureDB::DBTraits> >::CArgs,
                                     DAP, 64> > ECache; // 80
        unsigned char unknown100[0x22500];
        EntryBucketQueue<Entry<NiPointer<NiTexture>,
                               typename EntryDBTraits<BSTextureDB::DBTraits,
                                                      EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                         64> ReleaseQueue;  // 22600
        unsigned char unknown22c08[0x78];
    };

    struct EntryDBBaseGap
    {
        unsigned char unknown000[0x100];
    };

    template <class T0>
    class EntryDB : public EntryDBBaseGap,
                    public EntryDBBase<EntryDBTraits<T0, EntryDB<T0> > >
    {
        unsigned char unknown22d80[0x80];
    };

    typedef Entry<NiPointer<NiTexture>,
                  typename EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> > TextureHandle;
}

// src: PDB 1.10.155 (the singleton pointer the code loads the texture database through; the shared map has no
// name for it, so it is read through its placeholder)
extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

// FUN_140cb9e00 (src: PDB 1.10.155, the cache's NoOpFunctor; the shared map has no name for it): the functor
// passed to Acquire
void FUN_140cb9e00(const BSResource::TextureEntry& arEntry);

namespace BSGraphics
{
    struct TextureHeader
    {
        union
        {
            unsigned __int64 ui64;

            struct
            {
                unsigned short uiHeight;    // 00
                unsigned short uiWidth;     // 02
                unsigned char uiMipCount;   // 04
                unsigned char uiFormat;     // 05
                unsigned char uiFlags;      // 06
                unsigned char uiTilemode;   // 07
            };
        };
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        BSResource::ID ID;                  // 00
        unsigned char ucDataFileIndex;      // 0c
        unsigned char ucChunkCount;         // 0d
        unsigned short usChunkOffset;       // 0e
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;  // 00
        unsigned int uiSize;                // 08
        unsigned int uiUncompressedSize;    // 0c
        unsigned short usMipFirst;          // 10
        unsigned short usMipLast;           // 12
        unsigned int uiPadding;             // 14
    };

    template <class T0>
    struct NativeDesc : public TextureDescHeader
    {
        const BSResource::ID& QKey() const { return ID; }

        T0 Info;                    // 10
        ChunkDesc ChunkA[4];        // 18
        BSFixedString StreamName;   // 78
    };

    bool RequestLoadForHandle(const BSResource::TextureHandle& arHandle, const char* apName,
                              const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abForceSRGB,
                              unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);
}

// src: PC_PDB_2019 0x141c98260
namespace BSTextureDB
{
BSResource::ErrorCode StreamerRequestHelper(BSResource::TextureHandle& arHandle,
                                                         const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arDesc,
                                                         const char* apName, bool abForceSRGB, unsigned int auiMinLOD,
                                                         unsigned int auiPriority, bool aAllowDegrade)
{
    BSResource::ErrorCode eResult = BSResource::EC_UNSUPPORTED;
    BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs, BSResource::DAP, 64> >& rCache = DAT_1458d0800->ECache;   // Q14: the entry cache, kept for the bytes (the PDB lists no such local)
    BSResource::TextureEntry* pEntry = rCache.Acquire(arDesc.QKey(), FUN_140cb9e00);
    if (pEntry)
    {
        if (arHandle.pEntry == pEntry) arHandle = 0;
        eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
    }
    arHandle = pEntry;
    if (eResult == BSResource::EC_NOT_EXIST)
    {
        unsigned int uiWaitCount = 0;
        while (!BSTextureStreamer::RequestLoadForHandle(arHandle, apName, arDesc, abForceSRGB, auiMinLOD, auiPriority,
                                                        aAllowDegrade))
        {
            if (uiWaitCount < 10000)
            {
                ++uiWaitCount;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        return BSResource::EC_BUSY;
    }
    return eResult;
}
}
}   // namespace f4m_141c98260

// @f4 0x141c98390
namespace f4m_141c98390 {
extern "C" void* FUN_141b41ca0(void*);
extern "C" void* FUN_141b41e60(void*);
extern "C" void* FUN_141b6f0e0(void*, const char*);
extern "C" int FUN_141c98260(void*, void*, void*, unsigned char, uint32_t, uint32_t, unsigned char);
extern "C" void FUN_141caeb30(void*);
extern "C" void FUN_141caeb80(void*);
extern "C" void FUN_141caebc0(void*, uint32_t, unsigned char, uint32_t);
extern "C" void FUN_141caec10(void*);
extern "C" unsigned char FUN_141caee70(void*, void*);

struct IDBuffer { uint8_t data[0x10]; };
struct DescBuffer {
    uint8_t pad0[0xe];
    uint16_t format;
    uint64_t chunkListHead;
    uint8_t chunks[0x60];
};
struct FixedStringBuffer { uint8_t data[8]; };
struct Locals {
    IDBuffer id;
    DescBuffer desc;
    FixedStringBuffer fixedString;
};

int FUN_141c98390(void* handle, const char* path, unsigned char flag, uint32_t arg4, uint32_t arg5, unsigned char lastFlag)
{
    Locals locals;
    FUN_141caebc0(&locals.desc, 0, flag, arg4);
    locals.desc.chunkListHead = 0;
    int count = 3;
    int index = count;
    uint8_t* chunk = locals.desc.chunks;
    do { FUN_141caeb30(chunk); chunk += 0x18; --index; } while (index >= 0);
    FUN_141b41ca0(&locals.fixedString);
    uint16_t format = 0x18;
    locals.desc.format = format;
    int result = (int)format - 0x17;
    void* id = FUN_141b6f0e0(&locals.id, path);
    if (FUN_141caee70(id, &locals.desc) != 0)
        result = FUN_141c98260(handle, &locals.desc, (void *)(path), flag, arg4, arg5, lastFlag);
    FUN_141b41e60(&locals.fixedString);
    uint8_t* tail = (uint8_t*)&locals.fixedString;
    do { tail -= 0x18; FUN_141caeb80(tail); --count; } while (count >= 0);
    FUN_141caec10(&locals.desc);
    return result;
}
}   // namespace f4m_141c98390

// @f4 0x141c985f0
namespace f4m_141c985f0 {
uint64_t FUN_141caee90(uint64_t);
uint64_t FUN_14010d0b0(uint64_t, uint64_t, uint32_t);
uint64_t FUN_141caef60(uint64_t);
uint64_t FUN_141caef40(uint64_t);

extern uint64_t DAT_1458d0800;

uint8_t FUN_141c985f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_141caee90(value1);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1);
        if (!(value3 != 0)) {
            const uint64_t callResult2 = FUN_141caef40(arg2);
            return 1;
        }
        const uint64_t callResult2 = FUN_141caef60(arg2);
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value3 == 0)) {
        const uint64_t value4 = DAT_1458d0800;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult2 = FUN_14010d0b0((value4 + 0x200), value3, value5);
        return 0;
    }
    return 0;
}
}   // namespace f4m_141c985f0

// @f4 0x141c98680
namespace f4m_141c98680 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141c98680(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141c98680

// @f4 0x141c98740
namespace f4m_141c98740 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141c98740(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141c98740

// @f4 0x141c98760
namespace f4m_141c98760 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_141c98760(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141c98760

// @f4 0x141c987b0
namespace f4m_141c987b0 {
void FUN_140125320(void* target, void* value);

// src: reasoned
struct Forwarder_141c987b0
{
    int32_t FUN_141c987b0(void* unused, void* value);

    uint64_t unk00;
    void*    target; // 0x08
};

// Passes the value on to the target. Always succeeds.
int32_t Forwarder_141c987b0::FUN_141c987b0(void* unused, void* value)
{
    FUN_140125320(target, value);
    return 1;
}
}   // namespace f4m_141c987b0

// @f4 0x141c987d0
namespace f4m_141c987d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool FUN_141b71b00(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_e172693833dabca52a34d69e587c0514 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436f10c8;
ResourceEntry **FUN_140cbad60(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_140cb8a50(Cache *, const ID &);
void FUN_140cba9e0(Cache *);

// src: PC_PDB_2019 0x141c987d0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_e172693833dabca52a34d69e587c0514>(
    const ID &arID, const lambda_e172693833dabca52a34d69e587c0514 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140cbad60(this, arID, &DAT_1436f10c8);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436f10c8;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_140cb8a50(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_140cba9e0(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436f10c8)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_141c987d0

// @f4 0x141c98b80
namespace f4m_141c98b80 {
struct EntryNode_141c98b80 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_141c98b80* apEntry);
extern "C" void FUN_1400f06c0(void* apQueue, EntryNode_141c98b80* apEntry);

struct QueueSlot_141c98b80 {
    EntryNode_141c98b80* pHead;
    EntryNode_141c98b80** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141c98b80* apEntry) {
        FUN_1400f06c0(this, apEntry);
    }
};

struct BucketQueue_141c98b80 {
    QueueSlot_141c98b80 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141c98b80* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_141c98b80 {
    uint64_t aHeader[17632];
    BucketQueue_141c98b80 ReleaseQueue;

    void Release(EntryNode_141c98b80* apEntry) {
        if (FUN_141b6e100(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_141c98b80* DAT_1458d0800;

struct LockCtx_141c98b80 {
    void* pArg;
    EntryNode_141c98b80** ppOutEntry;
};

extern "C" void FUN_141c98c00(void* apLock, LockCtx_141c98b80* apCtx);

struct CacheOwner_141c98b80 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x141c98b80
void CacheOwner_141c98b80::CachedForEach(void* apArg) {
    EntryNode_141c98b80* pEntry = 0;
    LockCtx_141c98b80 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    FUN_141c98c00(&uiLock, &ctx);
    if (pEntry) {
        DAT_1458d0800->Release(pEntry);
    }
}
}   // namespace f4m_141c98b80

// @f4 0x141c98c00
namespace f4m_141c98c00 {
struct _141c98c00_VolInt {
    volatile long v;
    _141c98c00_VolInt() {}
    explicit _141c98c00_VolInt(long x) : v(x) {}
};

static __forceinline long _141c98c00_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c98c00_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c98cb0(_141c98c00_Lock* self, void* arg);
}


struct _141c98c00_Lock {
    _141c98c00_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c98c00_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c98c00_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c98c00(void* arg);
};


void _141c98c00_Lock::WithReadLock_141c98c00(void* arg) {
    LockRead();
    FUN_141c98cb0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c98c00

// @f4 0x141c98cb0
namespace f4m_141c98cb0 {
struct StreamedResource141c98cb0 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable141c98cb0 {
    void* unk00;
    StreamedResource141c98cb0** slots;
    uint32_t slotCount;

    void CopyLoadedResources(ResourceSlotTable141c98cb0* target);
};

inline uint32_t AtomicCompareExchange141c98cb0(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource141c98cb0 DAT_1436f10c8;
extern void FUN_140125320(StreamedResource141c98cb0** dest, StreamedResource141c98cb0* resource);

// src: reasoned name
void ResourceSlotTable141c98cb0::CopyLoadedResources(ResourceSlotTable141c98cb0* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource141c98cb0* resource = slots[i];
        if (resource && resource != &DAT_1436f10c8) {
            StreamedResource141c98cb0* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange141c98cb0(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                FUN_140125320(target->slots, slots[i]);
        }
    }
}
}   // namespace f4m_141c98cb0

// @f4 0x141c98d80
namespace f4m_141c98d80 {
struct PoolNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    PoolNode* next;
};

struct PoolBucket {
    uint32_t lock;
    uint32_t field_04;
    PoolNode* head;
    PoolNode** tail;

    bool PopHead(PoolNode*& node) {
        PoolNode* first = head;
        if (first == 0) {
            return false;
        }
        node = first;
        head = first->next;
        first->next = 0;
        return true;
    }
};

struct BucketPool {
    PoolBucket buckets[64];
    uint32_t cursor;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void FUN_1405506b0(void* target, PoolNode* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void FUN_141c98d80(BucketPool* pool, PoolOwner* owner) {
    uint32_t index;
    do {
        index = pool->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->cursor), (index + 1) & 0x3f, index) != index);

    PoolBucket* bucket = &pool->buckets[index];
    PoolNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->head == 0) {
            bucket->tail = &bucket->head;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->lock), 0);

        if (!popped) {
            break;
        }
        FUN_1405506b0(owner->target, node, index);
    }
}
}   // namespace f4m_141c98d80

// @f4 0x141c98e70
namespace f4m_141c98e70 {
namespace BSResource
{
    // src: reasoned (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

    // The resource entry a handle points to. Its control word is shared with the streaming threads (an atomic
    // value, hence volatile); bits 28-30 are the load state.
    struct Entry_141c98e70
    {
        ID kName;                       // 0x00
        volatile unsigned int uiCtrl;   // 0x0c
    };

    // src: map BSResource::Streamer<...BSTextureDB...,1024>::RescheduleEntry
    struct Streamer_141c98e70
    {
        void FUN_14010d0b0(Entry_141c98e70* apEntry, unsigned int auiPriority);
    };

    // src: map BSResource::EntryDB<BSTextureDB::DBTraits> (only its streamer is used here)
    struct EntryDB_141c98e70
    {
        unsigned char unk000[0x200];
        Streamer_141c98e70 kStreamer;   // 0x200
    };
}

namespace BSTextureStreamer
{
    bool ExistsIn(const BSResource::ID& arID);
}

// src: data name BSResource::EntryDB<BSTextureDB::DBTraits>::pinstanceS
extern BSResource::EntryDB_141c98e70* DAT_1458d0800;

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry
struct HandleEntry_141c98e70
{
    BSResource::Entry_141c98e70* pHandle;  // 0x00 (RHandleType)
    unsigned __int64 uiUnk08;              // 0x08
    unsigned int uiNext;                   // 0x10
    unsigned int uiUnk14;                  // 0x14
};

// src: map BSTextureStreamer::EscalateHandle (two overloads)
void FUN_141caef40(HandleEntry_141c98e70& arHandle);
void FUN_141caef60(HandleEntry_141c98e70& arHandle);

// src: PC_PDB_2019 BSTSmallArray<HandleEntry,2>: the top bit of the size word marks the inline buffer
struct HandleArray_141c98e70
{
    unsigned int uiSize;  // 0x00
    unsigned int uiPad;   // 0x04
    union
    {
        HandleEntry_141c98e70* pHeapData;   // 0x08
        HandleEntry_141c98e70 kLocal[2];    // 0x08
    };
    unsigned int uiCount;  // 0x38

    HandleEntry_141c98e70* GetData() { return (uiSize & 0x80000000) ? kLocal : pHeapData; }
    HandleEntry_141c98e70& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }
};

// The texture database's reschedule lambda (captures the priority by value).
struct lambda_0084b712d22f7918840185656ddc6a88
{
    unsigned int uiPriority;

    bool operator()(HandleEntry_141c98e70& arEntry) const
    {
        bool bKeep = true;
        if (BSTextureStreamer::ExistsIn(arEntry.pHandle->kName))
        {
            if (uiPriority == 0)
            {
                FUN_141caef40(arEntry);
                bKeep = false;
            }
            else
                FUN_141caef60(arEntry);
        }
        else if (arEntry.pHandle)
            DAT_1458d0800->kStreamer.FUN_14010d0b0(arEntry.pHandle, uiPriority);
        return bKeep;
    }
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2> (208 bytes)
class BSQueuedResourceCollection_141c98e70
{
public:
    unsigned int FUN_141c98e70(const lambda_0084b712d22f7918840185656ddc6a88& aFunctor);

private:
    static bool IsBusy(const HandleEntry_141c98e70& arEntry)
    {
        if (!arEntry.pHandle)
            return false;
        const unsigned int uiState = arEntry.pHandle->uiCtrl & 0x70000000;
        return uiState == 0x10000000 || uiState == 0x20000000;
    }

    unsigned char unk00[0x78];
    unsigned int uiBusyCount;          // 0x78
    unsigned char unk7c[0xc];
    HandleArray_141c98e70 HandlesA;    // 0x88
    unsigned int BusyList;             // 0xc8
};

// src: PC_PDB_2019 0x141c98e70 (ProcessBusyHandles<lambda_0084b712d22f7918840185656ddc6a88>)
unsigned int BSQueuedResourceCollection_141c98e70::FUN_141c98e70(const lambda_0084b712d22f7918840185656ddc6a88& aFunctor)
{
    unsigned int* puiIndex = &BusyList;
    unsigned int uiIndex;
    while ((uiIndex = *puiIndex) != 0xffffffff)
    {
        if (IsBusy(HandlesA[uiIndex]) && aFunctor(HandlesA[uiIndex]))
            puiIndex = &HandlesA[uiIndex].uiNext;
        else
        {
            *puiIndex = HandlesA[uiIndex].uiNext;
            --uiBusyCount;
        }
    }
    return uiBusyCount;
}
}   // namespace f4m_141c98e70
