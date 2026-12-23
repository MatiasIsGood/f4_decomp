// src/f4staging/f4blk_142070000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x14207f2b0
namespace f4m_14207f2b0 {
struct ExtensionContext;
struct ArrayDataBase;
extern "C" void FUN_1420c7f00(ArrayDataBase* self, const void* heapAddr, uint64_t newCapacity);

struct ArrayDataBase {
    ExtensionContext** Data;
    uint64_t Size;
    uint64_t Capacity;
};

struct ArrayLH : ArrayDataBase {
};

struct AutoPtr {
    ArrayLH* ptr;
};

struct Allocator {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void* Allocate(unsigned int size, unsigned int align) = 0;
};

inline int64_t FindArray(ArrayLH* arr, ExtensionContext* value) {
    uint64_t i = 0;
    while (i < arr->Size) {
        if (arr->Data[i] == value)
            return (int64_t)i;
        ++i;
    }
    return -1;
}

inline ArrayLH* CreateArray(Allocator* heap) {
    uint64_t zero = 0;
    void* p = heap->Allocate(0x18, 0);
    if (p) {
        ((uint64_t*)p)[0] = zero;
        ((uint64_t*)p)[1] = zero;
        ((uint64_t*)p)[2] = zero;
        return (ArrayLH*)p;
    }
    return (ArrayLH*)zero;
}

inline void ResizeNoConstruct(ArrayLH* arr, const void* heapAddr, uint64_t newSize) {
    uint64_t oldSize = arr->Size;
    if (newSize < oldSize) {
        if (newSize < (arr->Capacity >> 1))
            FUN_1420c7f00(arr, heapAddr, newSize);
    } else if (newSize > arr->Capacity) {
        FUN_1420c7f00(arr, heapAddr, newSize + (newSize >> 2));
    }
    arr->Size = newSize;
}

extern "C" void FUN_14206f980(AutoPtr* self, ArrayLH* value);

struct MovieRoot {
    void AddToExtensionContexts(ExtensionContext* pExtensionContext);
};

// src: PC_PDB_2019 0x14207f2b0
void MovieRoot::AddToExtensionContexts(ExtensionContext* pExtensionContext)
{
    AutoPtr* ext = (AutoPtr*)((char*)this + 0x498);
    uint64_t index = 0;
    if (ext->ptr == 0) {
        void** obj = *(void***)((char*)this + 0x10);
        Allocator* heap = (Allocator*)*(void**)((char*)obj + 0x40);
        FUN_14206f980(ext, CreateArray(heap));
    }

    ArrayLH* arr = ext->ptr;
    if (arr && arr->Size) {
        if (FindArray(arr, pExtensionContext) != -1)
            return;
    }
    ResizeNoConstruct(arr, arr, arr->Size + 1);
    ExtensionContext** slot = arr->Data + arr->Size - 1;
    if (slot)
        *slot = pExtensionContext;
}
}   // namespace f4m_14207f2b0

// @f4 0x14207f3a0
namespace f4m_14207f3a0 {
// src: PC_PDB_2019 0x14207f3a0
// Scaleform::GFx::AS3::MovieRoot::ActionQueueType::AddToFreeList

namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const;   // ?Release@RefCountNTSImpl@Scaleform@@QEBAXXZ
};

struct Heap {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Free(void* p) = 0;
};

extern Heap* DAT_146577eb0;

extern "C" {
void FUN_1420c6790(void* self);
void FUN_1420c6890(void* self);
void FUN_14210ec90(void* self);
}

namespace GFx {
namespace AS3 {

template <unsigned N>
struct RefCountBaseGC {
    unsigned char reserved[0x20];
    unsigned int RefCount;
};

struct Value {
    unsigned int Flags;
    unsigned int Reserved;
    void* Obj;
    void* Extra1;
    void* Extra2;

    ~Value() {
        int flags = (int)Flags;
        if ((flags & 0x1f) > 9) {
            unsigned char b = (unsigned char)((unsigned int)flags >> 9);
            if ((b & 1) != 0) {
                int* refs = static_cast<int*>(Obj);
                if (--*refs == 0)
                    DAT_146577eb0->Free(refs);
                Flags &= ~(0x1fu | 0x200u);
                Obj = 0;
                Extra1 = 0;
                Extra2 = 0;
            } else {
                FUN_1420c6890(this);
            }
        }
        Flags &= ~0x1fu;
    }
};

struct DisplayObject : RefCountNTSImpl {};

struct AS3DisplayObject : RefCountBaseGC<328> {};

struct SPtrBase {
    void* Ptr;

    void Reset() {
        if (Ptr) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(Ptr);
            if (raw & 1) {
                Ptr = reinterpret_cast<void*>(raw - 1);
            } else {
                AS3DisplayObject* obj = static_cast<AS3DisplayObject*>(Ptr);
                if ((obj->RefCount & 0x3fffffu) != 0) {
                    --obj->RefCount;
                    FUN_1420c6790(obj);
                }
            }
            Ptr = 0;
        }
    }
};

struct EventId {
    unsigned char Data[24];
};

namespace MovieRoot {

struct ActionEntry {
    ActionEntry* pNextEntry;
    int Type;
    unsigned int Reserved;
    DisplayObject* pCharacter;
    SPtrBase pAS3Obj;
    EventId mEventId;
    Value Function;
    void* CFunction;
    RefCountNTSImpl* pNLoadInitCL;

    ~ActionEntry();
};

struct ActionQueueType {
    unsigned char Entries[168];
    int ModId;
    ActionEntry* pFreeEntry;
    unsigned int FreeEntriesCount;
    void* pHeap;

    void AddToFreeList(ActionEntry* pentry);
};

// src: PC_PDB_2019 0x14207f3a0
void ActionQueueType::AddToFreeList(ActionEntry* pentry)
{
    ActionEntry* const& ref = pentry;
    ref->Type = 0;
    if (ref->pCharacter)
        ref->pCharacter->Release();
    ref->pCharacter = 0;
    ref->pAS3Obj.Reset();
    ref->CFunction = 0;
    ref->Function.~Value();
    if (ref->pNLoadInitCL)
        FUN_14210ec90(ref->pNLoadInitCL);
    ref->pNLoadInitCL = 0;
    if (FreeEntriesCount < 50) {
        ref->pNextEntry = pFreeEntry;
        ++FreeEntriesCount;
        pFreeEntry = pentry;
    } else {
        ref->~ActionEntry();
        DAT_146577eb0->Free(pentry);
    }
}

} // namespace MovieRoot
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14207f3a0

// @f4 0x14207f4c0
namespace f4m_14207f4c0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
};

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int SID, class Policy>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, SID>, Policy>
{
public:
    ArrayLH() { this->Data = 0; this->Size = 0; this->Policy.Capacity = 0; }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}

    UPInt FindIndex(const T& v) const
    {
        for (UPInt i = 0; i < this->Size; i++)
        {
            if (this->Data[i] == v)
                return i;
        }
        return (UPInt)-1;
    }

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        new (&this->Data[this->Size - 1]) T(val);
    }
};

template <class C>
class AutoPtr
{
public:
    C* pObject;
    AutoPtr& operator=(C* p);
};

namespace GFx {

struct MovieImpl
{
    char pad00[0x40];
    MemoryHeap* pHeap;                  // 0x40
};

namespace AS3 {

namespace Instances { namespace fl_sensors { class Geolocation; } }

class MovieRoot
{
public:
    void AddToGeolocations(Instances::fl_sensors::Geolocation* pGeolocation);

    char pad00[0x10];
    MovieImpl* pMovieImpl;              // 0x10
    char pad18[0x488 - 0x18];
    AutoPtr<ArrayLH<Instances::fl_sensors::Geolocation*, 2, ArrayDefaultPolicy> > GeolocationArray;  // 0x488
};

// src: PC_PDB_2019 0x14207f4c0
void MovieRoot::AddToGeolocations(Instances::fl_sensors::Geolocation* pGeolocation)
{
    typedef ArrayLH<Instances::fl_sensors::Geolocation*, 2, ArrayDefaultPolicy> GeoArray;
    if (!GeolocationArray.pObject)
        GeolocationArray = new (pMovieImpl->pHeap) GeoArray();
    GeoArray* arr = GeolocationArray.pObject;
    if (!arr || arr->FindIndex(pGeolocation) == (UPInt)-1)
        arr->PushBack(pGeolocation);
}

}}}
}   // namespace f4m_14207f4c0

// @f4 0x14207f670
namespace f4m_14207f670 {
struct ObjectState_14207f670
{
    char pad00[0x28];
    uint64_t unk28;
};

void FUN_142141140(ObjectState_14207f670* state);

void FUN_14207f670(ObjectState_14207f670* state)
{
    if (state->unk28 == 0)
        FUN_142141140(state);
}
}   // namespace f4m_14207f670

// @f4 0x14207f680
namespace f4m_14207f680 {
// Root-list node used by the AS3 reference-count collector.
struct RefCountBaseGC
{
    void* vtable;                 // 0x00
    void* pRCC;                   // 0x08
    RefCountBaseGC* pNext;        // 0x10
    RefCountBaseGC* pPrev;        // 0x18
    unsigned long RefCount;       // 0x20
};

struct RootDesc
{
    RefCountBaseGC* pRootHead;    // 0x00
    unsigned int nRoots;          // 0x08
};

class RefCountCollector
{
public:
    void FUN_14207f680(RootDesc& r, RefCountBaseGC* root);
};

void RefCountCollector::FUN_14207f680(RootDesc& r, RefCountBaseGC* root)
{
    root->pNext = r.pRootHead;
    root->pPrev = nullptr;
    if (r.pRootHead != nullptr)
        r.pRootHead->pPrev = root;
    ++r.nRoots;
    r.pRootHead = root;
    root->RefCount |= 0x80000000ul;
}
}   // namespace f4m_14207f680

// @f4 0x14207f6b0
namespace f4m_14207f6b0 {
// src: PC_PDB_2019 0x14207f6b0
// Scaleform::GFx::AS3::VM::AddVMAbcFileWeak — append an ABC file to the VM's weak list,
// unless the VM is being torn down.

// Scaleform::ArrayDataBase<...>::Reserve, bound at 0x1420c8190.
// this (the array) arrives in rcx, the new capacity hint in rdx, the requested count in r8.
void FUN_1420c8190(void* self, const void* p, size_t n);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VMAbcFile;

// Minimal stand-in for Scaleform::ArrayLH_POD<VMAbcFile*,329,ArrayDefaultPolicy>.
struct AbcFileArray {
    VMAbcFile** data;   // +0
    size_t size;        // +8
    size_t capacity;    // +0x10
};

class VM {
    char pad0[9];
public:
    bool InDestructor;                  // +9
private:
    char pad1[0x2b8 - 10];
public:
    AbcFileArray VMAbcFilesWeak;        // +0x2b8

    void AddVMAbcFileWeak(VMAbcFile* f);
};

void VM::AddVMAbcFileWeak(VMAbcFile* f)
{
    if (InDestructor)
        return;

    AbcFileArray& a = VMAbcFilesWeak;
    size_t oldSize = a.size;
    size_t newSize = oldSize + 1;
    if (newSize < oldSize)                 // size + 1 wrapped around
    {
        if (newSize < (a.capacity >> 1))
            FUN_1420c8190(&a, &a, newSize);
    }
    else
    {
        if (newSize > a.capacity)          // grow by 25% when full
            FUN_1420c8190(&a, &a, newSize + newSize / 4);
    }
    a.size = newSize;
    a.data[newSize - 1] = f;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14207f6b0

// @f4 0x14207f730
namespace f4m_14207f730 {
namespace Scaleform {
class RefCountVImpl {
public:
  void AddRef();
  void Release();
};
class AmpStats : public RefCountVImpl {};
template <class T> struct Ptr {
  T *pObject;
  Ptr(T *p) throw() {
    if (p)
      p->AddRef();
    pObject = p;
  }
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace GFx {
namespace AS3 {
template <int Stat> class RefCountCollector {
  unsigned char collectorState[168];

public:
  struct Stats {
    Ptr<AmpStats> AdvanceStats;
    unsigned RootsNumber, RootsFreedTotal, ObjectsIteratedNumber,
        ObjectsFreedTotal, GensNumber;
    explicit Stats(AmpStats *stats) throw() : AdvanceStats(stats) {
      RootsNumber = RootsFreedTotal = ObjectsIteratedNumber =
          ObjectsFreedTotal = GensNumber = 0;
    }
  };
  unsigned __int64 GetRootsCount(unsigned) const;
  bool Collect(unsigned, bool, Stats *) throw();
};
class ASRefCountCollector : public RefCountCollector<328> {
  unsigned FrameCnt, MaxRootCount, PeakRootCount, LastRootCount,
      LastCollectedRoots, LastPeakRootCount;
  unsigned TotalFramesCount, LastCollectionFrameNum, PresetMaxRootCount,
      MaxFramesBetweenCollections;
  unsigned RunsCnt, RunsToUpgradeGen, RunsToCollectYoung, RunsToCollectOld,
      CollectionScheduledFlags;
  unsigned char SuspendCnt;

public:
  void AdvanceFrame(unsigned *, unsigned *, AmpStats *);
};

// src: PC_PDB_2019 0x14207f730
void ASRefCountCollector::AdvanceFrame(unsigned *movieFrameCnt,
                                       unsigned *movieLastCollectFrame,
                                       AmpStats *ampStats) {
  if (*movieLastCollectFrame != LastCollectionFrameNum) {
    *movieLastCollectFrame = LastCollectionFrameNum;
    *movieFrameCnt = 1;
    return;
  }
  unsigned frame = FrameCnt;
  if (*movieFrameCnt < frame) {
    ++*movieFrameCnt;
    return;
  }
  unsigned generation = 0;
  bool upgrade = false;
  if (RunsCnt) {
    if (RunsCnt % RunsToCollectOld == 0)
      generation = 2;
    else if (RunsCnt % RunsToCollectYoung == 0)
      generation = 1;
    if (RunsCnt % RunsToUpgradeGen == 0)
      upgrade = true;
  }
  unsigned roots = static_cast<unsigned>(GetRootsCount(generation));
  ++TotalFramesCount;
  FrameCnt = ++frame;
  PeakRootCount = roots < PeakRootCount ? PeakRootCount : roots;
  if (SuspendCnt <= 0 && ((PresetMaxRootCount && roots > MaxRootCount) ||
                          (MaxFramesBetweenCollections &&
                           FrameCnt >= MaxFramesBetweenCollections &&
                           roots > PresetMaxRootCount))) {
    Stats stats(ampStats);
    Collect(generation, upgrade, &stats);
    ++RunsCnt;
    if (stats.RootsFreedTotal > PresetMaxRootCount) {
      PeakRootCount = roots;
      MaxRootCount = PresetMaxRootCount;
    }
    if (roots > stats.RootsFreedTotal) {
      unsigned remaining = roots - stats.RootsFreedTotal;
      MaxRootCount = remaining < MaxRootCount ? MaxRootCount : remaining;
    }
    unsigned threshold = static_cast<unsigned>(0.7 * MaxRootCount);
    if (PeakRootCount < threshold)
      MaxRootCount = threshold;
    LastPeakRootCount = PeakRootCount;
    LastCollectionFrameNum = TotalFramesCount;
    FrameCnt = 0;
    LastCollectedRoots = stats.RootsFreedTotal;
  }
  LastRootCount = roots;
  *movieFrameCnt = FrameCnt;
  *movieLastCollectFrame = LastCollectionFrameNum;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14207f730

// @f4 0x14207fa60
namespace f4m_14207fa60 {
// Empty stub: returns immediately without touching any state.
void FUN_14207fa60() {
}
}   // namespace f4m_14207fa60

// @f4 0x14207fa70
namespace f4m_14207fa70 {
struct VM
{
    uint8_t pad0[0xa8];
    uint8_t bExecuting;
};

struct MovieRoot
{
    uint8_t pad0[0x48];
    VM* pVM;
    uint8_t pad50[0x328];
    uint32_t actionQueueCount;
};

struct DisplayObjContainer
{
    uint8_t pad0[0x18];
    MovieRoot* pMovieRoot;
};

struct RootHolder
{
    uint8_t pad0[0x10];
    DisplayObjContainer* pDisplayObjContainer;
};

struct FrameCounter
{
    uint8_t pad0[0x20];
    RootHolder* pRoot;

    void FUN_14207fa70(bool nextFrame, float framePos);
};

extern "C" int FUN_142093ff0(VM*, uint32_t);
extern "C" void FUN_142093d60(MovieRoot*, int);
extern "C" void FUN_1420c34e0(FrameCounter*);
extern "C" void FUN_1420c7a40(MovieRoot*, int, int);

void FrameCounter::FUN_14207fa70(bool nextFrame, float framePos)
{
    MovieRoot* pMovieRoot = pRoot->pDisplayObjContainer->pMovieRoot;
    if (!nextFrame)
        return;

    if (pMovieRoot->actionQueueCount != 0)
    {
        FUN_142093ff0(pMovieRoot->pVM, pMovieRoot->actionQueueCount);
        if (pMovieRoot->pVM->bExecuting != 0)
            pMovieRoot->pVM->bExecuting = 0;
        pMovieRoot->actionQueueCount = 0;
    }

    FUN_142093d60(pMovieRoot, 0);
    FUN_142093d60(pMovieRoot, 1);
    FUN_1420c34e0(this);
    FUN_1420c7a40(pMovieRoot, 6, 6 - 3);
}
}   // namespace f4m_14207fa70

// @f4 0x14207fcf0
namespace f4m_14207fcf0 {
struct Object_14207fcf0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(void* arg, int* value);
};

void FUN_14207fcf0(Object_14207fcf0* object, void* arg)
{
    int value = 2;
    object->unk50(arg, &value);
}
}   // namespace f4m_14207fcf0

// @f4 0x14207fd10
namespace f4m_14207fd10 {
struct Handler_14207fd10
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(void* arg, uint32_t* value);
};

void FUN_14207fd10(Handler_14207fd10* handler, void* arg)
{
    uint32_t value = 0x147;
    handler->unk50(arg, &value);
}
}   // namespace f4m_14207fd10

// @f4 0x14207fd30
namespace f4m_14207fd30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct HeapManager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void* unknown050(uint64_t size, const uint32_t& allocatorId);
};

void* FUN_14207fd30(const void* pheap, uint64_t size, const char* source, uint32_t line)
{
    return ((HeapManager*)pheap)->unknown050(size, 328);
}
}   // namespace f4m_14207fd30

// @f4 0x14207fd50
namespace f4m_14207fd50 {
struct Handler_14207fd50
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(void* arg, int* value);
};

void FUN_14207fd50(Handler_14207fd50* handler, void* arg)
{
    int value = 0x149;
    handler->unk50(arg, &value);
}
}   // namespace f4m_14207fd50

// @f4 0x14207fd70
namespace f4m_14207fd70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class Heap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void* unknown050(uint64_t size, const uint32_t& alignment, uint32_t flags);
};

void* FUN_14207fd70(Heap* object, uint64_t size, const char* source, uint32_t flags)
{
    return object->unknown050(size, 341, flags);
}
}   // namespace f4m_14207fd70

// @f4 0x14207fdc0
namespace f4m_14207fdc0 {
struct Parameters
{
    uint32_t value;
    uint8_t unknown004[0x0c];
};

struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(void* object, void* source, const Parameters& parameters);
};

extern Interface* DAT_146577eb0;

void FUN_14207fdc0(void* object, void* source)
{
    Parameters parameters;
    parameters.value = 0x143;
    DAT_146577eb0->unknown070(object, source, parameters);
}
}   // namespace f4m_14207fdc0

// @f4 0x14207fe50
namespace f4m_14207fe50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct HeapManager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void* unknown070(const void* pheapAddr, uint64_t size, const uint32_t* allocatorId);
};

extern HeapManager* DAT_146577eb0;

void* FUN_14207fe50(const void* pheapAddr, uint64_t size, const char* file, unsigned int line)
{
    uint32_t allocatorId = 329;
    return DAT_146577eb0->unknown070(pheapAddr, size, &allocatorId);
}
}   // namespace f4m_14207fe50

// @f4 0x14207fe80
namespace f4m_14207fe80 {
struct Info
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
};

class Manager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(void* object, void* context, const Info& info);
};

extern Manager* DAT_146577eb0;

void FUN_14207fe80(void* object, void* context)
{
    Info info;
    info.unknown000 = 0x14b;
    DAT_146577eb0->unknown070(object, context, info);
}
}   // namespace f4m_14207fe80

// @f4 0x14207feb0
namespace f4m_14207feb0 {
// src: PC_PDB_2019 0x14207feb0

extern void* DAT_146577eb0;

struct AllocRequest
{
    unsigned int m_heapId;  // 333 = 0x14c
};

// Scaleform's heap interface: the allocation virtual is slot 14 of the vtable.
struct HeapInterface
{
    virtual void* m_virtual00();
    virtual void* m_virtual01();
    virtual void* m_virtual02();
    virtual void* m_virtual03();
    virtual void* m_virtual04();
    virtual void* m_virtual05();
    virtual void* m_virtual06();
    virtual void* m_virtual07();
    virtual void* m_virtual08();
    virtual void* m_virtual09();
    virtual void* m_virtual10();
    virtual void* m_virtual11();
    virtual void* m_virtual12();
    virtual void* m_virtual13();
    virtual void* Allocate(const void* pheapAddr, unsigned __int64 size, AllocRequest* request);
};

namespace Scaleform {
namespace AllocatorBaseLH333 {

// Scaleform's fixed-heap allocator forwards to the global heap interface's allocation virtual.
// src: PC_PDB_2019 0x14207feb0
void* Alloc(const void* pheapAddr, unsigned __int64 size, const char*, unsigned int)
{
    AllocRequest request;
    request.m_heapId = 0x14c;
    return ((HeapInterface*)DAT_146577eb0)->Allocate(pheapAddr, size, &request);
}

} // namespace AllocatorBaseLH333
} // namespace Scaleform
}   // namespace f4m_14207feb0

// @f4 0x14207ff10
namespace f4m_14207ff10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct HeapInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void* unknown070(const void* heap, uint64_t size, const uint32_t* heapId);
};

extern HeapInterface* DAT_146577eb0;

void* FUN_14207ff10(const void* pheapAddr, uint64_t size, const char* source, uint32_t line)
{
    uint32_t heapId = 0x152;
    return DAT_146577eb0->unknown070(pheapAddr, size, &heapId);
}
}   // namespace f4m_14207ff10

// @f4 0x14207ff40
namespace f4m_14207ff40 {
struct Manager_14207ff40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70(void* arg, void* data, uint32_t* code);
};

extern Manager_14207ff40* DAT_146577eb0;

void FUN_14207ff40(void* arg, void* data)
{
    uint32_t code[4];
    Manager_14207ff40* manager = DAT_146577eb0;
    code[0] = 0x154;
    manager->unk70(arg, data, code);
}
}   // namespace f4m_14207ff40

// @f4 0x14207ff70
namespace f4m_14207ff70 {
namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* DAT_146577eb0;
namespace Scaleform {
class MemoryHeap {
public:
    void** vtable;
    void* Alloc(uint64_t size, uint64_t alignment, const void* info) {
        typedef void* (*AlignedAlloc)(MemoryHeap*, uint64_t, uint64_t, const void*);
        return reinterpret_cast<AlignedAlloc>(vtable[9])(this, size, alignment, info);
    }
};

struct MemPoolImmediateFree {
    MemoryHeap* pHeap;
    void* Alloc(uint64_t size) {
        if (pHeap) return pHeap->Alloc(size, 8, 0);
        return f4m_14207ff70::DAT_146577eb0->Alloc(size, 8, 0);
    }
};
template<int PoolSize, int Alignment, class Policy> class StackMemPool : public Policy {
public:
    char Buff[PoolSize];
    char* BuffPtr;
    uint64_t BuffSize;
    void* Alloc(uint64_t nbytes);
};
// src: PC_PDB_2019 0x14207ff70
template<> void* StackMemPool<512, 8, MemPoolImmediateFree>::Alloc(uint64_t nbytes) {
    if (nbytes <= BuffSize) {
        char* result = BuffPtr;
        --nbytes;
        nbytes += reinterpret_cast<uintptr_t>(BuffPtr);
        nbytes &= ~uintptr_t(7);
        nbytes += 8;
        BuffPtr = reinterpret_cast<char*>(nbytes);
        uint64_t used = BuffPtr - Buff;
        uint64_t remaining = sizeof(Buff);
        if (used < sizeof(Buff))
            remaining -= used;
        else
            remaining = 0;
        BuffSize = remaining;
        return result;
    }
    return MemPoolImmediateFree::Alloc(nbytes);
}
}


}   // namespace f4m_14207ff70

// @f4 0x14207ffe0
namespace f4m_14207ffe0 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;
    typedef __int64 SPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace Render
    {
        class LinearHeap
        {
        public:
            struct PageType
            {
                UByte* pStart;
                UByte* pEnd;
                UByte* pFree;
            };

            void* Alloc(UPInt size);

        private:
            void* allocFromLastPage(UPInt size);

        public:

            MemoryHeap* pHeap;
            UPInt Granularity;
            PageType* pPagePool;
            PageType* pLastPage;
            UPInt MaxPages;
        };
    }
}

// Allocates size bytes (8-aligned) from the current page, starting a new page (and growing the page table) when needed.
// src: PC_PDB_2019 0x14207ffe0
void* Scaleform::Render::LinearHeap::Alloc(UPInt size)
{
    size = (size + 7) & ~UPInt(7);
    if (pLastPage)
    {
        void* ptr = allocFromLastPage(size);
        if (ptr)
            return ptr;
        ++pLastPage;
    }
    else
    {
        pPagePool = static_cast<PageType*>(pHeap->Alloc(sizeof(PageType) * 64));
        pLastPage = pPagePool;
        memset(pPagePool, 0, sizeof(PageType) * 64);
        MaxPages = 64;
    }

    SPInt numPages = pLastPage - pPagePool;
    if (numPages >= SPInt(MaxPages))
    {
        PageType* newPool = static_cast<PageType*>(pHeap->Alloc(sizeof(PageType) * MaxPages * 2));
        memcpy(newPool, pPagePool, sizeof(PageType) * MaxPages);
        memset(newPool + MaxPages, 0, sizeof(PageType) * MaxPages);
        pHeap->Free(pPagePool);
        pPagePool = newPool;
        MaxPages *= 2;
        pLastPage = pPagePool + numPages;
    }
    return allocFromLastPage(size);
}
}   // namespace f4m_14207ffe0
