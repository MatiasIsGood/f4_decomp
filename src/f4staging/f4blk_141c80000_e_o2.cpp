// src/f4staging/f4blk_141c80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141c8e0c0
namespace f4m_141c8e0c0 {
class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arRhs)
    {
        if (m_pObject != arRhs.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arRhs.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            unsigned int eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class D>
    class EntryDB;

    template <class D, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class A>
    class Entry : public EntryBase
    {
    public:
        T Result;
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class T>
    class EntryQueue
    {
    public:
        void* pHead;
        void* pTail;
        unsigned int uiCount;
        unsigned int uiPad;

        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs
> ModelEntry;

typedef BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSResource
{
    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        struct Pad64 { unsigned long long q0, q1, q2, q3, q4, q5, q6, q7; };
        struct Pad512 { Pad64 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad4K { Pad512 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad32K { Pad4K b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad256K { Pad32K b0, b1, b2, b3, b4, b5, b6, b7; };

        Pad256K p00000;
        Pad256K p40000;
        Pad32K p80000;
        Pad512 p88000;
        Pad512 p88200;
        Pad512 p88400;
        Pad64 p88600;
        Pad64 p88640;
        Pad64 p88680;
        Pad64 p886c0;
        EntryQueue<ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;

        void QueueRelease(ModelEntry* apEntry)
        {
            const unsigned long long& uiPrev = uiQueueIndex + 511;  // Q14: preserves add ecx, 0x1ff instead of dec eax
            aQueues[uiPrev & 511].Push(apEntry);
        }
    };
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apNameText, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs);

    // src: PC_PDB_2019 0x141c8e0c0
    BSResource::ErrorCode Demand(const char* apNameText, NiPointer<NiNode>& arResult, const DBTraits::ArgsType& arArgs)
    {
        ModelHandle handle;
        handle.pEntry = 0;
        BSResource::ErrorCode eResult = Demand(apNameText, handle, arArgs);
        if (eResult == BSResource::EC_NONE)
        {
            arResult = handle.pEntry->Result;
        }
        else
        {
            arResult = 0;
        }
        if (handle.pEntry)
        {
            BSResource::EntryDB<DBTraits>* pDB = DAT_1458cd0a0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(handle.pEntry))
            {
                pDB->QueueRelease(handle.pEntry);
            }
        }
        return eResult;
    }
}
}   // namespace f4m_141c8e0c0

// @f4 0x141c8e190
namespace f4m_141c8e190 {
namespace BSResource
{
    struct ID
    {
        ID(const char* apName);
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    struct Entry;

    class RHandleType
    {
    public:
        Entry* pEntry;
    };

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apPrefix);
}

struct EntryCache_141c8e190
{
    char data[1];
};

BSResource::Entry* FUN_141c908c0(EntryCache_141c8e190* cache, const BSResource::ID& arID);
BSResource::RHandleType* FUN_140195840(BSResource::RHandleType* handle, BSResource::Entry* apEntry);

struct EntryDB_141c8e190
{
    char pad00[0x180];
    EntryCache_141c8e190 cache;     // 0x180
};

extern EntryDB_141c8e190* DAT_1458cd0a0;     // BSResource::EntryDB<BSModelDB::DBTraits>::pinstance

struct Ctx_141c8e190
{
    char buffer[0x104];
    const char* pcName;
};

bool FUN_141c8e190(const char* apNameText, BSResource::RHandleType& arResult)
{
    if (apNameText && *apNameText)
    {
        Ctx_141c8e190 ctx;
        ctx.pcName = BSResource::PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "meshes\\");
        EntryDB_141c8e190* db = DAT_1458cd0a0;
        BSResource::Entry* entry = FUN_141c908c0(&db->cache, BSResource::ID(ctx.pcName));
        bool found = entry != 0;
        if (arResult.pEntry == entry)
            FUN_140195840(&arResult, 0);
        FUN_140195840(&arResult, entry);
        return found;
    }
    return false;
}
}   // namespace f4m_141c8e190

// @f4 0x141c8e310
namespace f4m_141c8e310 {
namespace BSResource {
struct EntryBase;
class EntryDBBaseUtil;
}
namespace BSResource { char const * PrepareName(char *, unsigned int, char const *, char const *); }
void FUN_141c8e310(char *a1,uint8_t *a2, uint8_t *a3);
namespace BSResource {
class EntryDBBaseUtil {
public:
    static void PostDemandEntryAction(BSResource::EntryBase *);
};
}

extern int64_t DAT_1458cd0a0;
uint8_t * FUN_140195840(uint8_t *, uint8_t *);

uint64_t FUN_141b6f0e0(uint8_t *, char *);

uint8_t * FUN_141c90580(uint8_t *, uint8_t *);

inline uint32_t decref_21(int64_t * v1, int64_t * v2, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v2 + 8))(v2,v3);
    }
    return count;
}

void FUN_141c8e310(char *a1,uint8_t *a2, uint8_t *a3)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint8_t *v4;
    uint8_t s128[16];
    struct { char f0 [264]; char *f1; } m_s118;

    if ((a1 != (char *)0x0) && (*a1 != '\0')) {
        m_s118.f1 = ((char *)(BSResource::PrepareName(m_s118.f0, 0x104, (char const *)(a1), (char const *)("meshes\\"))));
        FUN_141b6f0e0(s128,m_s118.f1);
        v4 = FUN_141c90580((uint8_t *)(DAT_1458cd0a0 + 0x180),s128);
        FUN_140195840(a3,v4);
        v2 = *(int64_t **)(v4 + 0x20);
        v3 = *(int64_t **)a2;
        if (v2 != v3) {
            if (v3 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            *(int64_t **)(v4 + 0x20) = v3;
            if (v2 != (int64_t *)0x0) {
                v1 = v2 + 1;
                decref_21(v1, v2, v3);
            }
        }
        BSResource::EntryDBBaseUtil::PostDemandEntryAction((BSResource::EntryBase *)((uint8_t *)v4));
    }
    return;
}
}   // namespace f4m_141c8e310

// @f4 0x141c8e3f0
namespace f4m_141c8e3f0 {
extern unsigned char DAT_1458cd0a0[];
void FUN_14000e6f0(__int64, __int64);
void FUN_141c8f4b0(__int64, __int64);
unsigned char FUN_141b6e100(__int64);

void FUN_141c8e3f0(__int64 a0, int a1)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(a0));
    v1004 = (__int64)((__int64)(*(__int64*)DAT_1458cd0a0));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(a1));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        FUN_141c8f4b0((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)DAT_1458cd0a0));
            v1029_in1 = (unsigned char)FUN_141b6e100((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 571136));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)511);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)511);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)69856);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                FUN_14000e6f0((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace f4m_141c8e3f0

// @f4 0x141c8e4a0
namespace f4m_141c8e4a0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSModelDB::QueuedHandles
extern void* DAT_142c4f638[];
extern void* DAT_142c4f6f0[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_14007afa0(HandleArray* array, bool freeMemory) throw();
void FUN_141b10fc0(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_14007afa0(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSModelDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142c4f638;
        LockBase::vtable = DAT_142c4f6f0;
    }
    HandleArray handles;
};

void FUN_141c8e4a0(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_141c8e4a0

// @f4 0x141c8ea70
namespace f4m_141c8ea70 {
struct PathNode
{
    const char* path;
    PathNode* next;
};

struct PathResolver;
struct ResolveContext;

void FUN_141c8e510(PathResolver* resolver, const char* path, ResolveContext* context);

void FUN_141c8ea70(PathResolver* resolver, const PathNode* paths, const char* prefix,
                  ResolveContext* context)
{
    if (paths)
    {
        char fullPath[260];
        do
        {
            const char* path = paths->path;
            if (path)
            {
                if (prefix)
                {
                    strcpy_s(fullPath, sizeof(fullPath), prefix);
                    strcat_s(fullPath, sizeof(fullPath), path);
                    path = fullPath;
                }
                FUN_141c8e510(resolver, path, context);
            }
            paths = paths->next;
        } while (paths);
    }
}
}   // namespace f4m_141c8ea70

// @f4 0x141c8eb20
namespace f4m_141c8eb20 {
class QueuedActor;

void FUN_141c8eb20(QueuedActor*)
{
}
}   // namespace f4m_141c8eb20

// @f4 0x141c8eb30
namespace f4m_141c8eb30 {
struct ModelAnimationHandles {
    char base[0x78];
    unsigned int pendingRequests;
};

extern void FUN_141c8f8d0(ModelAnimationHandles*, unsigned int*);

bool FUN_141c8eb30(ModelAnimationHandles* handles)
{
    unsigned int previousState;
    FUN_141c8f8d0(handles, &previousState);
    handles->pendingRequests = 0;
    return true;
}
}   // namespace f4m_141c8eb30

// @f4 0x141c8eb60
namespace f4m_141c8eb60 {
// Always false (a trivial override).
bool FUN_141c8eb60()
{
    return false;
}
}   // namespace f4m_141c8eb60

// @f4 0x141c8eb70
namespace f4m_141c8eb70 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141c8eb70(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141c8eb70

// @f4 0x141c8eb90
namespace f4m_141c8eb90 {
extern "C" void FUN_141b45660();

extern "C" bool FUN_141c8eb90(void** self, void** node)
{
    void* a = *self;
    void* fn = reinterpret_cast<void*>(&FUN_141b45660);
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*node == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = node;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}
}   // namespace f4m_141c8eb90

// @f4 0x141c8ebd0
namespace f4m_141c8ebd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

template <class T>
struct BSTAtomicValue_141c8ebd0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct ModelEntry_141c8ebd0
{
    bool IsValid() const
    {
        unsigned int uiState = uiCtrl.value & 0x70000000u;
        return !((uiState + 0xD0000000u) & 0xEFFFFFFFu);
    }

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141c8ebd0<volatile long> uiCtrl;
    unsigned int unk10;
    unsigned int unk14;
    void* pNext;
    void* pData;
    long lUserFlags;
};

struct ModelHandle_141c8ebd0
{
    ModelEntry_141c8ebd0* pEntry;
};

struct ModelArgs_141c8ebd0
{
    unsigned int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
};

void FUN_141c8ebd0(ModelHandle_141c8ebd0& arHandle, const ModelArgs_141c8ebd0& arArgs)
{
    if (!arArgs.bPrepareAfterLoad)
        return;
    ModelEntry_141c8ebd0* pEntry = arHandle.pEntry;
    if (!pEntry->IsValid())
        return;

    BSSafeSleep kSleeper;
    unsigned int uiState = pEntry->lUserFlags;
    for (;;)
    {
        switch (uiState)
        {
        case 0:
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
            {
                uiState = _InterlockedCompareExchange(&pEntry->lUserFlags, 1, 0);
                if (uiState != 0)
                    continue;
            }
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
                _InterlockedCompareExchange(&pEntry->lUserFlags, 2, 1);
            _mm_mfence();
            return;
        case 1:
            kSleeper.DoSleep();
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
                uiState = pEntry->lUserFlags;
            else
                uiState = 0;
            break;
        case 2:
            return;
        }
    }
}
}   // namespace f4m_141c8ebd0

// @f4 0x141c8ecd0
namespace f4m_141c8ecd0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141c8ecd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141c8ecd0

// @f4 0x141c8ed40
namespace f4m_141c8ed40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141c8ed40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141c8ed40

// @f4 0x141c8ed90
namespace f4m_141c8ed90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141c8ed90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141c8ed90

// @f4 0x141c8ee00
namespace f4m_141c8ee00 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141c8ee00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141c8ee00

// @f4 0x141c8eeb0
namespace f4m_141c8eeb0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141c8eeb0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141c8eeb0

// @f4 0x141c8eed0
namespace f4m_141c8eed0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141c8eed0(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141c8eed0

// @f4 0x141c8ef50
namespace f4m_141c8ef50 {
void FUN_140195840(void* first, void* second);

uint32_t FUN_141c8ef50(void* self, void* arg1, void* arg2)
{
    FUN_140195840(*(void**)((uint8_t*)self + 8), arg2);
    return 1;
}
}   // namespace f4m_141c8ef50

// @f4 0x141c8ef90
namespace f4m_141c8ef90 {
void FUN_140195840(void* apA, void* apB);
void FUN_141c90470(void* apA, void* apB, void* apC);

void FUN_141c8ef90(void** apThis, void* apA, void* apB)
{
	FUN_140195840(apThis[1], apB);
	FUN_141c90470(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_141c8ef90

// @f4 0x141c8efd0
namespace f4m_141c8efd0 {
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
class NiNode;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_5a6cca6903e991b2f0c042d7dbd7efc4 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436d4100;
ResourceEntry **FUN_140198660(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_140196950(Cache *, const ID &);
void FUN_140198020(Cache *);

// src: PC_PDB_2019 0x141c8efd0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_5a6cca6903e991b2f0c042d7dbd7efc4>(
    const ID &arID, const lambda_5a6cca6903e991b2f0c042d7dbd7efc4 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_140198660(this, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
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
      result = FUN_140196950(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_140198020(this);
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
        if (old && old != &DAT_1436d4100)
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
}   // namespace f4m_141c8efd0
