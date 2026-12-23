// src/f4staging/f4blk_1408b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include <stdint.h>

// @f4 0x1408b7040
namespace f4m_1408b7040 {
struct ArrayState
{
    void* elements;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void KeepStorageAndClear()
    {
        if (elements)
            count = 0;
    }
};

struct CacheEntry
{
    void* value;
    CacheEntry* next;
};

void FUN_1400b3790(CacheEntry* entry, void* value);
void FUN_1400771e0(CacheEntry* entry, void* value);

template <void (*ReleaseEntry)(CacheEntry*, void*)>
struct CacheTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    CacheEntry* chainEnd;
    void* allocationPolicy;
    CacheEntry* entries;

    void KeepStorageAndClear()
    {
        CacheEntry* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    ReleaseEntry(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
        {
            capacity = 0;
        }


    }
};

struct CacheState
{
    uint8_t ownerState[0x88];
    ArrayState pending;
    ArrayState active;
    ArrayState completed;
    void* cacheOwner;
    CacheTable<FUN_1400b3790> primary;
    void* secondaryOwner;
    CacheTable<FUN_1400771e0> secondary;

    void FUN_1408b7040();
};

void CacheState::FUN_1408b7040()
{
    pending.KeepStorageAndClear();
    active.KeepStorageAndClear();
    completed.KeepStorageAndClear();
    primary.KeepStorageAndClear();
    primary.freeCount = primary.capacity;
    primary.freeSearchIndex = primary.capacity;
    secondary.KeepStorageAndClear();
    secondary.freeCount = secondary.capacity;
    secondary.freeSearchIndex = secondary.capacity;
}
}   // namespace f4m_1408b7040

// @f4 0x1408b7150
namespace f4m_1408b7150 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern long DAT_145c08e70;

void FUN_141b0f450(void*, void*) throw();
void FUN_141b10d00(void*) throw();
void FUN_1408b0fb0(void*, void*) throw();

static inline void* AllocHeap(size_t size) throw() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(size, 0, false);
}

class NiRefObject {
public:
    virtual ~NiRefObject() throw() {}
    long m_uiRefCount;

    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement(&DAT_145c08e70);
    }
};

struct CombatObjectData {
    uint32_t m_unk00;
    uint8_t m_pad04[0x144];
    uint8_t m_unk148[8];

    CombatObjectData() throw() : m_unk00(0x80000000) {
        FUN_141b10d00(m_unk148);
    }
};

class CombatObject : public NiRefObject {
public:
    CombatObjectData m_data;
};

class CombatPathingSearchArea : public CombatObject {
public:
    static void* operator new(size_t size) throw() {
        return AllocHeap(size);
    }
    static void operator delete(void*) throw() {}
};

CombatPathingSearchArea* FUN_1408b7150(void* self) {
    CombatPathingSearchArea* area = new CombatPathingSearchArea();
    FUN_1408b0fb0((uint8_t*)self + 0x10, area ? &area->m_data : nullptr);
    return area;
}
}   // namespace f4m_1408b7150

// @f4 0x1408b7210
namespace f4m_1408b7210 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1408b7210(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is FUN_1411ed6e0.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();
    virtual void Unk08();
    virtual void CopyTo(CombatPathingRequest_FUN_1411ed6e0* other);

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
struct CombatCoveredPathParameters
{
    CombatCoveredPathParameters() : a(0), b(0) {}
    void* a;
    void* b;
};

class CombatPathingRequestCovered : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestCovered() : spCoverSearch(0), spPath(0), Parameters(), uiPathNode(0xffffffff) {}
    virtual ~CombatPathingRequestCovered();

    static void* operator new(size_t size) { return Allocate_1408b7210(size); }

    void* spCoverSearch;            // 0x168
    void* spPath;                   // 0x170
    CombatCoveredPathParameters Parameters; // 0x178
    uint32_t uiPathNode;            // 0x188
    char pad18c[4];
};

template <class T>
class SmartPointer_1408b7210
{
public:
    SmartPointer_1408b7210& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};


// src: PC_PDB_2019 0x1408b7210
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer_1408b7210<CombatPathingRequest_FUN_1411ed6e0> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::CloneRequest();
}   // namespace f4m_1408b7210

// @f4 0x1408b7300
namespace f4m_1408b7300 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1408b7210(void*);

void FUN_1408b7300(Object* apArg1)
{
    FUN_1408b7210(&apArg1->md0);
}
}   // namespace f4m_1408b7300

// @f4 0x1408b7310
namespace f4m_1408b7310 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1408b7210(void*);

void FUN_1408b7310(Object* apArg1)
{
    FUN_1408b7210(&apArg1->m98);
}
}   // namespace f4m_1408b7310

// @f4 0x1408b7320
namespace f4m_1408b7320 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1408b7210(void*);

void FUN_1408b7320(Object* apArg1)
{
    FUN_1408b7210(&apArg1->m78);
}
}   // namespace f4m_1408b7320

// @f4 0x1408b7330
namespace f4m_1408b7330 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1408b7210(void*);

void FUN_1408b7330(Object* apArg1)
{
    FUN_1408b7210(&apArg1->m40);
}
}   // namespace f4m_1408b7330

// @f4 0x1408b7340
namespace f4m_1408b7340 {
// src: reasoned name. One 0x10-byte item: its constructor clears the word at +0x8.
struct ClearedItem10 {
    ClearedItem10() : cleared(0) {}

    char unk00[0x8];
    void* cleared;  // 8
};

// src: reasoned name. The array's block of items.
struct ClearedItemArray10 {
    ClearedItem10* items;  // 00
};

// src: reasoned name (one instance of a construct-range template). Constructs count items in place from the index.
void FUN_1408b7340(ClearedItemArray10* array, uint32_t index, uint32_t count)
{
    ClearedItem10* item = &array->items[index];
    if (count) {
        uint64_t left = count;
        do {
            new (item) ClearedItem10;
            ++item;
        } while (--left);
    }
}
}   // namespace f4m_1408b7340

// @f4 0x1408b7370
namespace f4m_1408b7370 {
void FUN_1408b7370(uint8_t *self,uint32_t a1,uint32_t a2)
{
    struct { uint64_t v; } w_v1;
    int64_t v2;

    v2 = *(int64_t *)self + (uint64_t)a1 * 0x28;
    if (a2 != 0) {
        w_v1.v = (uint64_t)a2;
        do {
            if (v2 != 0) {
                *(uint64_t *)(v2 + 0x20) = 0;
            }
            v2 = v2 + 0x28;
            w_v1.v = w_v1.v - 1;
        } while (w_v1.v != 0);
    }
    return;
}
}   // namespace f4m_1408b7370

// @f4 0x1408b73a0
namespace f4m_1408b73a0 {
struct FUN_1408b73a0_Struct {
    uint32_t flags;
    uint32_t pad04;
    uint8_t* data;
};

extern "C" void FUN_1408b73a0(FUN_1408b73a0_Struct* self, uint32_t index, uint32_t count)
{
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    uint8_t* elem = base + static_cast<uint64_t>(index) * 0xA0;
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                elem[2] = 0xFF;
            }
            elem += 0xA0;
        } while (--n);
    }
}
}   // namespace f4m_1408b73a0

// @f4 0x1408b73e0
namespace f4m_1408b73e0 {
void FUN_1408b0fb0();

void FUN_1408b73e0(void)
{
    FUN_1408b0fb0();
    return;
}
}   // namespace f4m_1408b73e0

// @f4 0x1408b73f0
namespace f4m_1408b73f0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatCoverSearch;
class BSPathingSolution;
class CombatPathRequestCovered {
    CombatPathingRequest* spRequest;
    CombatCoverSearch* spCoverSearch;
    BSPathingSolution* spPath;
    struct CombatCoveredPathParameters {
        unsigned __int64 values[2];
    } Parameters;
public:
    CombatPathRequestCovered() : spRequest(nullptr), spCoverSearch(nullptr), spPath(nullptr), Parameters() {}
};
class CombatPathDestinationNone {};
template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone> CoveredPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1408b73f0
CombatObjectBase* BSTDerivedCreator<CoveredPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(CoveredPath), 0, false);
    return new (storage) CoveredPath;
}
}   // namespace f4m_1408b73f0

// @f4 0x1408b7580
namespace f4m_1408b7580 {
extern uint8_t DAT_142d0ea48[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_1411ed6e0(uint64_t);

uint64_t * FUN_1408b7580(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(400),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_1411ed6e0((uint64_t)(destination1));
    *destination1 = (uint64_t)DAT_142d0ea48;
    destination1[0x2d] = 0;
    destination1[0x2e] = 0;
    destination1[0x2f] = 0;
    destination1[0x30] = 0;
    *(uint32_t *)(destination1 + 0x31) = 0xffffffff;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_1408b7580

// @f4 0x1408b7610
namespace f4m_1408b7610 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>
extern char DAT_142d0f4b8;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1408b7610
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1408b7610
{
    void* vtbl;
    Owner_FUN_1408b7610* owner;
};

struct Search_FUN_1408b7610
{
    void* vtbl;
};

void FUN_1408b26f0(void* memory, PathBuilder_FUN_1408b7610* builder, Owner_FUN_1408b7610** owner);
Search_FUN_1408b7610* FUN_1408b2870(void* memory, PathBuilder_FUN_1408b7610* builder, Owner_FUN_1408b7610** owner);

Search_FUN_1408b7610* FUN_1408b7610(PathBuilder_FUN_1408b7610* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1f8, 0, false);
            if (memory)
                return FUN_1408b2870(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1408b7610* search = (Search_FUN_1408b7610*)FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
            if (search)
            {
                FUN_1408b26f0(search, self, &self->owner);
                search->vtbl = &DAT_142d0f4b8;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1408b7610

// @f4 0x1408b7720
namespace f4m_1408b7720 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>
extern char DAT_142d0f398;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1408b7720
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1408b7720
{
    void* vtbl;
    Owner_FUN_1408b7720* owner;
};

struct Search_FUN_1408b7720
{
    void* vtbl;
};

void FUN_1408b2910(void* memory, PathBuilder_FUN_1408b7720* builder, Owner_FUN_1408b7720** owner);
Search_FUN_1408b7720* FUN_1408b29c0(void* memory, PathBuilder_FUN_1408b7720* builder, Owner_FUN_1408b7720** owner);

Search_FUN_1408b7720* FUN_1408b7720(PathBuilder_FUN_1408b7720* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x210, 0, false);
            if (memory)
                return FUN_1408b29c0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1408b7720* search = (Search_FUN_1408b7720*)FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false);
            if (search)
            {
                FUN_1408b2910(search, self, &self->owner);
                search->vtbl = &DAT_142d0f398;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1408b7720
