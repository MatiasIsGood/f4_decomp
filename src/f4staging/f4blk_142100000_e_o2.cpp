// src/f4staging/f4blk_142100000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210e2f0
namespace f4m_14210e2f0 {
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

class BSGFxDisplayObjectScopedUpdate;

class BSGFxDisplayObject
{
    friend class BSGFxDisplayObjectScopedUpdate;
protected:
    NiRect<float> GetBounds(const char* apRelativeTo) const;
};

struct DisplayInfo
{
    double X;
    char pad[0xd4 - 8];
    unsigned short VarsSet;
    char pad2[0xe0 - 0xd6];
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    enum HORIZONTAL_ALIGNMENT
    {
        HA_LEFT = 0,
        HA_CENTER = 1,
        HA_RIGHT = 2
    };

    void AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX);

    BSGFxDisplayObject* RefDisplayObject;       // 0x00 (reference)
    char pad08[8];
    DisplayInfo BeginningDisplayInfo;           // 0x10
    DisplayInfo DisplayInfoUpdate;              // 0xf0
};

// src: PC_PDB_2019 0x14210e2f0
void BSGFxDisplayObjectScopedUpdate::AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX)
{
    NiRect<float> currentBounds = RefDisplayObject->GetBounds("_parent");
    float offset = 0.0f;
    switch (eAlignment)
    {
    case HA_LEFT:
        offset = aX - currentBounds.m_left;
        break;
    case HA_CENTER:
        offset = aX - (currentBounds.m_right + currentBounds.m_left) * 0.5f;
        break;
    case HA_RIGHT:
        offset = aX - currentBounds.m_right;
        break;
    }
    float newX = (float)BeginningDisplayInfo.X + offset;
    float delta = newX - (float)BeginningDisplayInfo.X;
    if ((delta < 0.0f ? -delta : delta) > 0.0001f)
    {
        DisplayInfoUpdate.VarsSet |= 1;
        DisplayInfoUpdate.X = newX;
    }
}
}   // namespace f4m_14210e2f0

// @f4 0x14210e5a0
namespace f4m_14210e5a0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142eb4ba8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

class BSGFxDisplayObject
{
public:
    void* Destroy(unsigned int flags);
    void RemoveChild(const BSGFxDisplayObject& child);

private:
    const void* const* displayVtable;
    Scaleform::GFx::Value value;
    uint64_t objectState;
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
    BSGFxDisplayObject* pParentDisplayObject;
};

// src: PC_PDB_2019 0x14210e5a0 (BSGFxDisplayObject scalar deleting destructor)
void* BSGFxDisplayObject::Destroy(unsigned int flags)
{
    displayVtable = DAT_142eb4ba8;
    if (pParentDisplayObject)
        pParentDisplayObject->RemoveChild(*this);
    functions.~BSTArray();
    value.Reset();

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_14210e5a0

// @f4 0x14210e650
namespace f4m_14210e650 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
};

void FUN_142081630(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void FUN_14210e650(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_142081630(apThis->u0, apThis->u10, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_14210e650

// @f4 0x14210e7e0
namespace f4m_14210e7e0 {
// Scaleform::MemoryHeap's virtual function table.
extern const void* const DAT_142eae230[];

namespace Scaleform {

typedef size_t UPInt;

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    List() { Clear(); }
    void Clear() { Root.pNext = Root.pPrev = GetListRoot(); }
    T* GetListRoot() { return static_cast<T*>(&Root); }

    ListNode<B> Root;
};

class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// The virtual function table pointer of MemoryHeap (its abstract interface is not modelled here).
struct MemoryHeapVTable
{
    MemoryHeapVTable() : vtable(DAT_142eae230) {}

    const void* const* vtable;
};

class MemoryHeap : public MemoryHeapVTable, public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 8 * 1024, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit), HeapId(heapId), Arena(arena) {}

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    struct HeapInfo
    {
        HeapDesc    Desc;
        MemoryHeap* pParent;
        char*       pName;
    };

    MemoryHeap();

    UPInt                         SelfSize;
    volatile unsigned             RefCount;
    UPInt                         OwnerThreadId;
    void*                         pAutoRelease;
    HeapInfo                      Info;
    List<MemoryHeap, MemoryHeap>  ChildHeaps;
    Lock                          HeapLock;
    bool                          UseLocks;
    bool                          TrackDebugInfo;
};

// src: PC_PDB_2019 0x14210e7e0
MemoryHeap::MemoryHeap()
    : SelfSize(0),
      RefCount(1),
      OwnerThreadId(0),
      pAutoRelease(0),
      UseLocks(true),
      TrackDebugInfo(true)
{
    memset(&Info, 0, sizeof(Info));
}

} // namespace Scaleform
}   // namespace f4m_14210e7e0

// @f4 0x14210e890
namespace f4m_14210e890 {
void FUN_14210e890(uint64_t arg1)
{
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(callResult1);
    return;
}
}   // namespace f4m_14210e890

// @f4 0x14210ea00
namespace f4m_14210ea00 {
// mov qword ptr [rcx + 0x30], rdx. // src: reasoned name

void FUN_14210ea00(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x30) = a2;
}
}   // namespace f4m_14210ea00

// @f4 0x14210ea10
namespace f4m_14210ea10 {
class Type_146577eb0;

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
};

extern Type_146577eb0* DAT_146577eb0;

void FUN_14210ea10()
{
	DAT_146577eb0->V30();
}
}   // namespace f4m_14210ea10

// @f4 0x14210ead0
namespace f4m_14210ead0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d274a0[];
}

void FUN_14210ead0(void* self)
{
    *(void**)self = DAT_142d274a0;
}
}   // namespace f4m_14210ead0

// @f4 0x14210eae0
namespace f4m_14210eae0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142eaf320[];
}

void FUN_14210eae0(void* self)
{
    *(void**)self = DAT_142eaf320;
}
}   // namespace f4m_14210eae0

// @f4 0x14210eaf0
namespace f4m_14210eaf0 {
extern uint8_t* DAT_142eaf320;
extern uint8_t DAT_142eb4bc8;
extern int64_t * DAT_146577eb0;

void FUN_14210eaf0(uint8_t *self)
{
    int *v1;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142eb4bc8);
    if (*(int64_t *)(self + 0x10) != 0) {
        *(uint64_t *)(*(int64_t *)(self + 0x10) + 8) = 0;
        v1 = *(int **)(self + 0x10);
        *v1 = *v1 + -1;
        if (*v1 == 0) {
            (*(void (**)(int64_t *, int *))(*DAT_146577eb0 + 0x60))(DAT_146577eb0,v1);
            *(uint8_t ***)self = &DAT_142eaf320;
            return;
        }
    }
    *(uint8_t ***)self = &DAT_142eaf320;
    return;
}
}   // namespace f4m_14210eaf0

// @f4 0x14210eb50
namespace f4m_14210eb50 {
namespace Scaleform {

class SysAllocPaged;
// Where an object lives; operator new uses it to pick the owner's heap.  class key unknown (no RTTI)
struct MemAddressStub;

// The statistics tag of one allocation.  src: modding community (CommonLibF4)
struct AllocInfo {
    AllocInfo(uint32_t statId) : StatId(statId) {}

    uint32_t StatId;
};

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, uint64_t newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

// Gives a class operator new that allocates from the heap of the object it is placed in, under statistic Stat.
// src: modding community (Buffout 4 PDB)
template <int Stat>
class NewOverrideBase {
public:
    static void* operator new(size_t size, MemAddressStub* owner);
    static void operator delete(void*, MemAddressStub*) {}
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from.  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

// Allocates size bytes from the owner's heap, counted under statistic 2.  src: modding community (Buffout 4 PDB)
template <>
void* NewOverrideBase<2>::operator new(size_t size, MemAddressStub* owner)
{
    AllocInfo info(2);
    return DAT_146577eb0->AllocAutoHeap(owner, size, &info);
}

}
}   // namespace f4m_14210eb50

// @f4 0x14210eb80
namespace f4m_14210eb80 {
struct WeakPtrProxy {
    int refCount;
    void* weakProxyVTable;
};

struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern void* DAT_142eb4bc8;
extern void* DAT_142eaf320;
extern HeapInterface* DAT_146577eb0;

extern "C" void FUN_140003110(void* block);

namespace Scaleform {

class RefCountNTSImpl {
public:
    void** vtable;
    char pad08[8];
};

class RefCountWeakSupportImpl : public RefCountNTSImpl {
public:
    WeakPtrProxy* pWeakProxy;

    void* FUN_14210eb80(unsigned int flags);
};

// src: PC_PDB_2019 0x14210eb80
void* RefCountWeakSupportImpl::FUN_14210eb80(unsigned int flags)
{
    vtable = &DAT_142eb4bc8;
    WeakPtrProxy* proxy = pWeakProxy;
    if (proxy) {
        proxy->weakProxyVTable = nullptr;
        proxy = pWeakProxy;
        if (--proxy->refCount == 0) {
            DAT_146577eb0->functions[12](DAT_146577eb0, proxy);
        }
    }
    vtable = &DAT_142eaf320;
    if (flags & 1) {
        FUN_140003110(this);
    }
    return this;
}

}
}   // namespace f4m_14210eb80

// @f4 0x14210ebf0
namespace f4m_14210ebf0 {
// Reasoned: adds a reference; returns the previous count.
struct FUN_14210ebf0_RefCounted
{
    uint32_t FUN_14210ebf0();

    uint64_t      unk00;
    volatile long refCount; // 0x08
};

uint32_t FUN_14210ebf0_RefCounted::FUN_14210ebf0()
{
    return _InterlockedExchangeAdd(&refCount, 1);
}
}   // namespace f4m_14210ebf0

// @f4 0x14210ec00
namespace f4m_14210ec00 {
struct RefCounted_14210ec00 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

int FUN_14210ec00(RefCounted_14210ec00* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}
}   // namespace f4m_14210ec00

// @f4 0x14210ec10
namespace f4m_14210ec10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class RefCountWeakSupportImpl;

class WeakPtrProxy
{
public:
    uint32_t refCount;
    uint8_t unknown004[0x4];
    const RefCountWeakSupportImpl* owner;
};

class GlobalHeap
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
    virtual WeakPtrProxy* unknown070(const RefCountWeakSupportImpl* owner, uint32_t size, uint32_t* type);
};

class RefCountWeakSupportImpl
{
public:
    uint8_t unknown000[0x10];
    mutable WeakPtrProxy* weakProxy;
    WeakPtrProxy* FUN_14210ec10() const;
};

}

extern Scaleform::GlobalHeap* DAT_146577eb0;

namespace Scaleform {

WeakPtrProxy* RefCountWeakSupportImpl::FUN_14210ec10() const
{
    if (!weakProxy)
    {
        uint32_t type = 2;
        WeakPtrProxy* proxy = DAT_146577eb0->unknown070(this, 0x10, &type);
        if (proxy)
        {
            proxy->refCount = 1;
            proxy->owner = this;
        }
        if (!(weakProxy = proxy))
            return proxy;
    }
    ++weakProxy->refCount;
    return weakProxy;
}

}
}   // namespace f4m_14210ec10

// @f4 0x14210ec90
namespace f4m_14210ec90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    long refCount;
};

class RefCountImpl : public RefCountImplCore
{
public:
    void FUN_14210ec90();
};
}

void Scaleform::RefCountImpl::FUN_14210ec90()
{
    if (_InterlockedDecrement(&refCount) == 0)
        delete this;
}
}   // namespace f4m_14210ec90

// @f4 0x14210ecb0
namespace f4m_14210ecb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();
    mutable uint32_t refCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();
    void FUN_14210ecb0() const;
};

}

void Scaleform::RefCountNTSImpl::FUN_14210ecb0() const
{
    if (--refCount == 0)
        delete this;
}
}   // namespace f4m_14210ecb0

// @f4 0x14210ecd0
namespace f4m_14210ecd0 {
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    volatile long RefCount;
    long reserved;

    virtual void Release();
};

// src: PC_PDB_2019 0x14210ecd0
void RefCountVImpl::Release()
{
    if (_InterlockedDecrement(&RefCount) == 0)
        delete this;
}

} // namespace Scaleform
}   // namespace f4m_14210ecd0

// @f4 0x14210ed80
namespace f4m_14210ed80 {
// src: PC_PDB_2019 0x14210ed80 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c5fba8[];
extern uint8_t DAT_142eb4bf8[];
extern uint8_t DAT_142eb4c98[];
uint8_t* FUN_14203f8d0();
void FUN_141b41e60(uint8_t*);
void FUN_1420b9c80(uint8_t*, uint8_t*, uint8_t*);
void FUN_142107210(uint8_t*);
void FUN_14210e890(uint8_t*);
void FUN_142110090(uint8_t*);

void FUN_14210ed80(uint8_t* a0)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    t0 = *(uint64_t*)(a0 + 0x40);
    *(uint64_t*)(a0) = (uint64_t)DAT_142eb4bf8;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142eb4c98;
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        r2 = FUN_14203f8d0();
        ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0xd8))(t0, r2);
        t3 = *(uint64_t*)(a0 + 0x40);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r5 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x180))(t3);
        FUN_14210e890((uint8_t*)r5);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    FUN_141b41e60((a0 + 0x50));
    FUN_141b41e60((a0 + 0x48));
    if ((*(uint64_t*)(a0 + 0x40) != (uint64_t)0)) {
        FUN_142107210((uint8_t*)*(uint64_t*)(a0 + 0x40));
    }
    if (((uint8_t)((uint8_t)(*(uint32_t*)(a0 + 0x28) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        FUN_1420b9c80((uint8_t*)*(uint64_t*)(a0 + 0x20), (a0 + 0x20), (uint8_t*)*(uint64_t*)(a0 + 0x30));
        *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    }
    ((uint32_t*)(a0 + 0x28))[0] = 0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142c5fba8;
    FUN_142110090(a0);
}
}   // namespace f4m_14210ed80

// @f4 0x14210ee50
namespace f4m_14210ee50 {
struct ContainerMovie_14210ee50;
struct ContainerMessageData_14210ee50;

struct ContainerMessage_14210ee50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual ContainerMessageData_14210ee50* GetData();

    char unknown[8];
    uint32_t type;
};

struct ContainerMenuBase {
    char unknown[0x40];
    ContainerMovie_14210ee50* movie;

    int FUN_14210ee50(ContainerMessage_14210ee50* message);
};

void FUN_14210ef40(ContainerMenuBase* menu, ContainerMessage_14210ee50* message);
int FUN_14210f9f0(ContainerMenuBase* menu, ContainerMovie_14210ee50* movie,
                   ContainerMessageData_14210ee50* data);

int ContainerMenuBase::FUN_14210ee50(ContainerMessage_14210ee50* message)
{
    switch (message->type) {
    case 1:
    case 3:
        return 0;
    case 5: {
        ContainerMovie_14210ee50* view = movie;
        ContainerMessageData_14210ee50* data = message->GetData();
        return FUN_14210f9f0(this, view, data);
    }
    case 7:
        return 2;
    case 11:
        FUN_14210ef40(this, message);
        return 2;
    default:
        return 2;
    }
}
}   // namespace f4m_14210ee50

// @f4 0x14210eed0
namespace f4m_14210eed0 {
// A Scaleform movie view: slot 24 advances it.  src: modding community (CommonLibF4 Scaleform::GFx::Movie)
class Movie {
public:
    virtual ~Movie();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Advance(float deltaT, uint32_t frameCatchUpCount, bool capture);
};

// The base of the game's menus: its movie at 0x40, the advance count at 0x5c, the first-advance mark at 0x63.  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void AdvanceMovie(float timeDelta, uint32_t currentTime);

    char unk00[0x40];
    Movie* uiMovie;
    char unk48[0x14];
    volatile long advanceWithoutRenderCount;
    bool passesTopMenuTest;
    bool menuCanBeVisible;
    bool hasQuadsForCustomRenderer;
    bool hasDoneFirstAdvanceMovie;
};

// Advances the menu's movie by the frame time and counts the advance until the next render.  src: modding community (F4SE 0.6.23)
void GameMenuBase::AdvanceMovie(float timeDelta, uint32_t currentTime)
{
    if (uiMovie) {
        _InterlockedIncrement(&advanceWithoutRenderCount);
        uiMovie->Advance(timeDelta, 2, true);
        hasDoneFirstAdvanceMovie = true;
    }
}
}   // namespace f4m_14210eed0

// @f4 0x14210ef10
namespace f4m_14210ef10 {
class Interface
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
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0(uint32_t context, uint32_t value, bool flag);
};

struct Object
{
    uint8_t unknown000[0x40];
    Interface* owner;
    uint8_t unknown048[0x14];
    uint32_t count;
};

void FUN_14210ef10(Object* object, uint32_t context)
{
    _InterlockedIncrement((long*)&object->count);
    object->owner->unknown0c0(context, 2, true);
}
}   // namespace f4m_14210ef10
