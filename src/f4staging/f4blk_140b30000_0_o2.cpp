// src/f4staging/f4blk_140b30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140b30000
namespace f4m_140b30000 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1c0c0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b30000(void** self, uint32_t flags) {
    *self = DAT_142d1c0c0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b30000

// @f4 0x140b30050
namespace f4m_140b30050 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ComponentCountVerifyFunc;

void FUN_140b2f420(ComponentCountVerifyFunc* object);  // ComponentCountVerifyFunc's destructor

// src: RTTI (slot 0 of ComponentCountVerifyFunc's vtable, .?AVComponentCountVerifyFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ComponentCountVerifyFunc* object, unsigned int flags)
{
    FUN_140b2f420(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b30050

// @f4 0x140b300b0
namespace f4m_140b300b0 {
extern "C" void FUN_140b17b00(void *obj);

struct AllocatorStub
{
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
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b300b0(unsigned int flag);
};

void *ObjectStub::FUN_140b300b0(unsigned int flag)
{
    FUN_140b17b00(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b300b0

// @f4 0x140b300f0
namespace f4m_140b300f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVExitCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ExitCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ExitCallback() {}
};

// src: RTTI (slot 0 of ExitCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitCallback* object, unsigned int flags)
{
    object->ExitCallback::~ExitCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b300f0

// @f4 0x140b30140
namespace f4m_140b30140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b2f4b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b30140(void* apArg1, int apArg2)
{
    FUN_140b2f4b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b30140

// @f4 0x140b301a0
namespace f4m_140b301a0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Subobject{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void FUN_1420f16d0();};struct Owner:Subobject{Subobject member;Owner* FUN_140b301a0(unsigned);};
Owner* Owner::FUN_140b301a0(unsigned flags){member.FUN_1420f16d0();Subobject::FUN_1420f16d0();if(flags&1){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140b301a0

// @f4 0x140b30210
namespace f4m_140b30210 {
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
extern const void* const DAT_142d1c0c0[];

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

struct FindFormFunc
{
    const void* const* visitorVtable;
    Scaleform::GFx::Value result;

    void* Destroy(unsigned int flags);
};

// src: PC_PDB_2019 0x140b30210 (FindFormFunc scalar deleting destructor)
void* FindFormFunc::Destroy(unsigned int flags)
{
    result.Reset();
    visitorVtable = DAT_142d1c0c0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b30210

// @f4 0x140b302a0
namespace f4m_140b302a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AUInspectModeRepeatHandler@?A0xe745e2a6@@; in an anonymous namespace in the original)
struct InspectModeRepeatHandler : public BSInputEventUser {
public:
    virtual ~InspectModeRepeatHandler() {}
};

// src: RTTI (slot 0 of InspectModeRepeatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InspectModeRepeatHandler* object, unsigned int flags)
{
    object->InspectModeRepeatHandler::~InspectModeRepeatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b302a0

// @f4 0x140b302f0
namespace f4m_140b302f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVModConfirmCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ModConfirmCallback() {}
};

// src: RTTI (slot 0 of ModConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModConfirmCallback* object, unsigned int flags)
{
    object->ModConfirmCallback::~ModConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b302f0

// @f4 0x140b30340
namespace f4m_140b30340 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RemoveUsedCountFunc;

void FUN_140b2f6f0(RemoveUsedCountFunc* object);  // RemoveUsedCountFunc's destructor

// src: RTTI (slot 0 of RemoveUsedCountFunc's vtable, .?AVRemoveUsedCountFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RemoveUsedCountFunc* object, unsigned int flags)
{
    FUN_140b2f6f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b30340

// @f4 0x140b303a0
namespace f4m_140b303a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVScrapItemCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ScrapItemCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ScrapItemCallback() {}
};

// src: RTTI (slot 0 of ScrapItemCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ScrapItemCallback* object, unsigned int flags)
{
    object->ScrapItemCallback::~ScrapItemCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b303a0

// @f4 0x140b303f0
namespace f4m_140b303f0 {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,uint>,BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword*,uint>&) (0x14015f120); the declarations below are named after that copy's types.

// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_140b303f0(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::FUN_140b303f0(const BSTTupleBGSKeywordUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(item);
    }
    return index;
}
}   // namespace f4m_140b303f0

// @f4 0x140b30460
namespace f4m_140b30460 {
// BSTTuple<TESForm*,uint>
struct BSTTupleTESFormUint {
    BSTTupleTESFormUint(const BSTTupleTESFormUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleTESFormUint&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleTESFormUintArray::Add(BSTTupleTESFormUint&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESFormUint));
    new (&static_cast<BSTTupleTESFormUint*>(data)[index]) BSTTupleTESFormUint(static_cast<BSTTupleTESFormUint&&>(item));
    return index;
}
}   // namespace f4m_140b30460

// @f4 0x140b30580
namespace f4m_140b30580 {
struct RefCounted_140b30580
{
    uint64_t pad;
    volatile long refCount;         // 0x08
};

struct SmartPointer_140b30580
{
    SmartPointer_140b30580(const SmartPointer_140b30580& other)
    {
        pointer = other.pointer;
        RefCounted_140b30580* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        pointer = p;
    }

    RefCounted_140b30580* pointer;
};

struct PointerArray_140b30580 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

extern PointerArray_140b30580 DAT_1458df510;

void FUN_140b30580(const SmartPointer_140b30580* item)
{
    uint32_t capacity = DAT_1458df510.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_1458df510);
    uint32_t index = DAT_1458df510.base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        SmartPointer_140b30580* slot = (SmartPointer_140b30580*)DAT_1458df510.data + index;
        if (slot)
            new (slot) SmartPointer_140b30580(*item);
    }
}
}   // namespace f4m_140b30580

// @f4 0x140b30600
namespace f4m_140b30600 {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSComponentUcharArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSComponent*,uchar>) */);
}
}   // namespace f4m_140b30600

// @f4 0x140b30640
namespace f4m_140b30640 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFormUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESForm*,uint>) */);
}
}   // namespace f4m_140b30640

// @f4 0x140b30680
namespace f4m_140b30680 {
struct BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfo;  // BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>
class ScrapHeap;

// BSTArray<BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>
struct BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>) */);
}
}   // namespace f4m_140b30680

// @f4 0x140b306c0
namespace f4m_140b306c0 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a61ba0;
extern char DAT_145a61ed0;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a41690(void* table, char* name);
void FUN_140b30be0(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140b306c0(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a61ba0)
            DAT_145a61ba0 = FUN_140a41690(&DAT_145a61ed0, DAT_1458cec18 + 0x10);
        FUN_140b30be0(&DAT_145a61ba0->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a61ba0)
            DAT_145a61ba0 = FUN_140a41690(&DAT_145a61ed0, DAT_1458cec18 + 0x10);
        FUN_140b30be0(&DAT_145a61ba0->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140b306c0

// @f4 0x140b30790
namespace f4m_140b30790 {
struct BGSComponent;  // BGSComponent

// BSTArray<BGSComponent*, BSTArrayHeapAllocator>
struct BGSComponentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSComponentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b30790

// @f4 0x140b307c0
namespace f4m_140b307c0 {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSComponentUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b307c0

// @f4 0x140b307f0
namespace f4m_140b307f0 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFormUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b307f0

// @f4 0x140b30ac0
namespace f4m_140b30ac0 {
void FUN_14210f730();

void FUN_140b30ac0(void)
{
    FUN_14210f730();
    return;
}
}   // namespace f4m_140b30ac0

// @f4 0x140b30ad0
namespace f4m_140b30ad0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void FUN_140b30ad0(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b30ad0

// @f4 0x140b30ae0
namespace f4m_140b30ae0 {
class NiAVObject;
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

bool FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    Allocator allocator;
    BSTArrayBase base;

    bool Insert(unsigned int aiIndex, T const& aValue);
};

// src: PC_PDB_2019 0x140b30ae0
template <>
bool BSTArray<BSTTuple<NiAVObject*, BGSKeyword const*>, BSTArrayHeapAllocator>::Insert(
    unsigned int aiIndex,
    BSTTuple<NiAVObject*, BGSKeyword const*> const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    bool inserted = FUN_141b10e10(&base, functor, allocator.data, allocator.capacity, aiIndex, sizeof(BSTTuple<NiAVObject*, BGSKeyword const*>));
    if (inserted)
    {
        new (static_cast<BSTTuple<NiAVObject*, BGSKeyword const*>*>(allocator.data) + aiIndex)
            BSTTuple<NiAVObject*, BGSKeyword const*>(aValue);
    }
    return inserted;
}
}   // namespace f4m_140b30ae0

// @f4 0x140b30b60
namespace f4m_140b30b60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140b30b60(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140b30b60(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_140b30b60

// @f4 0x140b30bb0
namespace f4m_140b30bb0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_140b30bb0(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_140b30bb0

// @f4 0x140b30be0
namespace f4m_140b30be0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b30be0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b30be0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b30be0;
class Unknown140b30be0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b30be0 {
public:
    virtual ~UnknownSink140b30be0();
    virtual int ProcessEvent(const UnknownEvent140b30be0* event, Unknown140b30be0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b30be0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b30be0*> sinks;
    BSTArray<UnknownSink140b30be0*> pendingRegisters;
    BSTArray<UnknownSink140b30be0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140b30be0(const UnknownEvent140b30be0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b30be0::FUN_140b30be0(const UnknownEvent140b30be0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b30be0

// @f4 0x140b30ee0
namespace f4m_140b30ee0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b30ee0(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    *reinterpret_cast<uint8_t*>((v1 + 0x2F1)) = 0x1;
}
}   // namespace f4m_140b30ee0

// @f4 0x140b30ef0
namespace f4m_140b30ef0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b30ef0(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    char* v2 = *reinterpret_cast<char**>(v1);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(v1))[23](v1, 0);
}
}   // namespace f4m_140b30ef0

// @f4 0x140b30f00
namespace f4m_140b30f00 {
void FUN_140b19080(void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_140b19080).
void FUN_140b30f00(void* p0)
{
    FUN_140b19080(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8), *reinterpret_cast<uint32_t*>(static_cast<char*>(p0) + 0x10));
}
}   // namespace f4m_140b30f00
