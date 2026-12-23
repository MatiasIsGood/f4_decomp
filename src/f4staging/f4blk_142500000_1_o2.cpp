// src/f4staging/f4blk_142500000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x142501060
namespace f4m_142501060 {
class MovementPathManagerNullTracker;

void FUN_142501060(MovementPathManagerNullTracker*)
{
}
}   // namespace f4m_142501060

// @f4 0x142501070
namespace f4m_142501070 {
class MovementPathManagerNullTracker;

void FUN_142501070(MovementPathManagerNullTracker*)
{
}
}   // namespace f4m_142501070

// @f4 0x142501080
namespace f4m_142501080 {
class MovementPathManagerNullTracker;

void FUN_142501080(MovementPathManagerNullTracker*)
{
}
}   // namespace f4m_142501080

// @f4 0x142501090
namespace f4m_142501090 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_1459d75b8;
extern void* DAT_142d49f50[];

void FUN_142501090(Object* apThis)
{
	apThis->pVtable = DAT_142d49f50;
	DAT_1459d75b8 = 0;
}
}   // namespace f4m_142501090

// @f4 0x1425010b0
namespace f4m_1425010b0 {
extern "C" void* FUN_1425010b0(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_1425010b0

// @f4 0x1425010d0
namespace f4m_1425010d0 {
extern "C" void* FUN_1425010d0(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_1425010d0

// @f4 0x1425010f0
namespace f4m_1425010f0 {
extern "C" void* FUN_1425010f0(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_1425010f0

// @f4 0x142501110
namespace f4m_142501110 {
extern "C" void* FUN_142501110(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_142501110

// @f4 0x142501130
namespace f4m_142501130 {
struct Counted_142501130 {
    void* vtable;
    volatile long refCount;
};

// Copies a reference-counted pointer into the target and takes one more reference on the pointee; returns the target.
Counted_142501130** FUN_142501130(Counted_142501130** target, Counted_142501130* const* source)
{
    *target = *source;
    if (*source) {
        _InterlockedIncrement(&(*source)->refCount);
    }
    return target;
}
}   // namespace f4m_142501130

// @f4 0x142501150
namespace f4m_142501150 {
// Copies the value into `count` consecutive pointer slots of the storage, beginning at slot `start`.
void FUN_142501150(void*** storage, uint32_t start, uint32_t count, void* const* value)
{
    void** slot = *storage + start;
    if (count) {
        size_t left = count;
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace f4m_142501150

// @f4 0x142501180
namespace f4m_142501180 {
// An array of pointer-sized items: BSTArray<T*> layout (data +0, capacity +8, size +0x10).
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    int FUN_142501180(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::FUN_142501180(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (static_cast<void**>(data)[i] == item)
            result = i;
    }
    return result;
}
}   // namespace f4m_142501180

// @f4 0x1425011d0
namespace f4m_1425011d0 {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementPathManagerAgentPtrArray& array, IMovementPathManagerAgent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementPathManagerAgent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1425011d0

// @f4 0x142501240
namespace f4m_142501240 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142501240 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142501240(Source142501240* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142501240

// @f4 0x142501270
namespace f4m_142501270 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPathManagerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPathManagerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace f4m_142501270

// @f4 0x1425012c0
namespace f4m_1425012c0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPathManagerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
}
}   // namespace f4m_1425012c0

// @f4 0x142501310
namespace f4m_142501310 {
struct MovementCreator
{
    const void* const* vtable;
};

struct FixedString
{
    const char* text;
};

struct CreatorTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
};

struct CreatorManager
{
    const void* vtable;
    CreatorTable table;
};

extern const void* const DAT_143030200[];
extern const void* const DAT_143030240[];

CreatorManager* FUN_140f2f950();
void FUN_1424e9820(CreatorTable* table, const FixedString& name, MovementCreator* const& creator);
void FUN_14253a3d0(uint8_t category, const FixedString& name);

MovementCreator* FUN_142501310(MovementCreator* creator, const FixedString& name, uint8_t category)
{
    MovementCreator* const entry = creator;
    creator->vtable = DAT_143030200;
    FUN_1424e9820(&FUN_140f2f950()->table, name, entry);

    creator->vtable = DAT_143030240;
    FUN_14253a3d0(category, name);
    return creator;
}
}   // namespace f4m_142501310

// @f4 0x142501380
namespace f4m_142501380 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_142502220(Object* object, uint32_t count, uint32_t flags);

Object* FUN_142501380(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_142502220(object, count, flags);
    return object;
}
}   // namespace f4m_142501380

// @f4 0x1425013d0
namespace f4m_1425013d0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1425013d0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1425013d0

// @f4 0x1425013f0
namespace f4m_1425013f0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_142502220(Object* object, uint32_t count, uint32_t flags);

Object* FUN_1425013f0(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_142502220(object, count, flags);
    return object;
}
}   // namespace f4m_1425013f0

// @f4 0x142501550
namespace f4m_142501550 {
extern "C" void FUN_1425541c0(void* self);
extern "C" void* DAT_1430300a8;

struct RefCounted_142501550 {
    volatile long refCount;
};

struct MovementMessageNewPath_142501550 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_142501550* ref;
};

extern "C" MovementMessageNewPath_142501550* FUN_142501550(MovementMessageNewPath_142501550* self, void* a2, RefCounted_142501550** src)
{
    FUN_1425541c0(self);
    self->vtable = &DAT_1430300a8;
    self->ref = *src;
    RefCounted_142501550* p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    return self;
}
}   // namespace f4m_142501550

// @f4 0x142501590
namespace f4m_142501590 {
extern "C" void FUN_1425541c0(void* self);
extern "C" void* DAT_1430300a8;
extern "C" void* DAT_1430300e8;

struct MovementMessageNewPath_142501590 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    volatile long* ref18;
};

extern "C" MovementMessageNewPath_142501590* FUN_142501590(MovementMessageNewPath_142501590* self, void* a2, void** a3)
{
    FUN_1425541c0(self);
    self->vtable = &DAT_1430300a8;
    long* p = static_cast<long*>(*a3);
    self->ref18 = p;
    long* q = static_cast<long*>(*a3);
    if (q != nullptr) {
        _InterlockedIncrement(q);
    }
    self->vtable = &DAT_1430300e8;
    return self;
}
}   // namespace f4m_142501590

// @f4 0x1425015e0
namespace f4m_1425015e0 {
struct BSPathingLocation
{
    BSPathingLocation();
    void SetFlag() { bFlag1 = 1; }
    unsigned long long unk00;
    char unk08[0x22];
    unsigned char bFlag0 : 1;
    unsigned char bFlag1 : 1;
    unsigned char bFlagRest : 6;
    char unk2b[5];
};

struct MovementPathManagerAgentReturnData
{
    enum AGENT_RESULT { AR_0 = 0 };
    AGENT_RESULT eResult;
    BSPathingLocation FailureLocation;
    float fFailureRadius;
    MovementPathManagerAgentReturnData();
};

// src: PC_PDB_2019 0x1425015e0
MovementPathManagerAgentReturnData::MovementPathManagerAgentReturnData()
    : eResult(AR_0), FailureLocation(), fFailureRadius(0.0f)
{
    FailureLocation.SetFlag();
}
}   // namespace f4m_1425015e0

// @f4 0x142501660
namespace f4m_142501660 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_1424891c0(void* p);

struct _142501660_Elem {
    uint8_t pad0[0x8];
    void* name;
    uint8_t tail[0x30];
};

struct _142501660_Arr {
    uint64_t pad0;
    _142501660_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _142501660_Arr::Clear() {
    _142501660_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_1424891c0(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_142501660

// @f4 0x1425016c0
namespace f4m_1425016c0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1425016c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_1425016c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1425016c0

// @f4 0x142501700
namespace f4m_142501700 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_1424891c0(void* p);

struct _142501700_Elem {
    uint8_t pad0[0x8];
    void* name;
    uint8_t tail[0x30];
};

struct _142501700_Arr {
    uint64_t pad0;
    _142501700_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _142501700_Arr::Clear() {
    _142501700_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_1424891c0(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_142501700

// @f4 0x142501860
namespace f4m_142501860 {
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_142554100(void* self);
extern "C" void* DAT_1430300a8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_142501860 {
    volatile long refCount;
};

struct Cls_142501860 {
    void* vtable;
    uint8_t unk08[0x10];
    RefCounted_142501860* unk18;
};

extern "C" void FUN_142501860(Cls_142501860* self)
{
    RefCounted_142501860* rbx = self->unk18;
    self->vtable = &DAT_1430300a8;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            FUN_14249c4f0(rbx);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    FUN_142554100(self);
}
}   // namespace f4m_142501860

// @f4 0x14250192c
namespace f4m_14250192c {
struct MovementPathManagerAgentPrimaryBase_14250192c {
    virtual ~MovementPathManagerAgentPrimaryBase_14250192c();
    char pad[0x10];
};

struct MovementPathManagerAgentSecondaryBase_14250192c {
    virtual ~MovementPathManagerAgentSecondaryBase_14250192c();
};

class MovementPathManagerAgent : public MovementPathManagerAgentPrimaryBase_14250192c, public MovementPathManagerAgentSecondaryBase_14250192c {
public:
    // src: RTTI 0x14250192c
    virtual ~MovementPathManagerAgent();
};


template <class T>
void InstantiateVtable_14250192c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14250192c<MovementPathManagerAgent>();
}   // namespace f4m_14250192c

// @f4 0x142501938
namespace f4m_142501938 {
struct MovementPathManagerArbiterPrimaryBase_142501938 {
    virtual ~MovementPathManagerArbiterPrimaryBase_142501938();
    char pad[0x10];
};

struct MovementPathManagerArbiterSecondaryBase_142501938 {
    virtual ~MovementPathManagerArbiterSecondaryBase_142501938();
};

class MovementPathManagerArbiter : public MovementPathManagerArbiterPrimaryBase_142501938, public MovementPathManagerArbiterSecondaryBase_142501938 {
public:
    // src: RTTI 0x142501938
    virtual ~MovementPathManagerArbiter();
};


template <class T>
void InstantiateVtable_142501938() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142501938<MovementPathManagerArbiter>();
}   // namespace f4m_142501938

// @f4 0x142501944
namespace f4m_142501944 {
struct MovementPathManagerArbiterPrimaryBase_142501944 {
    virtual ~MovementPathManagerArbiterPrimaryBase_142501944();
    char pad[0x18];
};

struct MovementPathManagerArbiterSecondaryBase_142501944 {
    virtual ~MovementPathManagerArbiterSecondaryBase_142501944();
};

class MovementPathManagerArbiter : public MovementPathManagerArbiterPrimaryBase_142501944, public MovementPathManagerArbiterSecondaryBase_142501944 {
public:
    // src: RTTI 0x142501944
    virtual ~MovementPathManagerArbiter();
};


template <class T>
void InstantiateVtable_142501944() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142501944<MovementPathManagerArbiter>();
}   // namespace f4m_142501944

// @f4 0x142501950
namespace f4m_142501950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142501950(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_142501950(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142501950

// @f4 0x1425019a0
namespace f4m_1425019a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425019a0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1425019a0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425019a0

// @f4 0x1425019f0
namespace f4m_1425019f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425019f0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1425019f0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425019f0

// @f4 0x142501a40
namespace f4m_142501a40 {
class MovementArbiter;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementPathManagerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142501a40

// @f4 0x142501a90
namespace f4m_142501a90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030128[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142501a90(void** self, uint32_t flags) {
    *self = DAT_143030128;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142501a90

// @f4 0x142501ae0
namespace f4m_142501ae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424ef0f0(void*, int);

void* FUN_142501ae0(void* apArg1, int apArg2)
{
    FUN_1424ef0f0(apArg1, apArg2);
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
}   // namespace f4m_142501ae0

// @f4 0x142501b40
namespace f4m_142501b40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030128[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142501b40(void** self, uint32_t flags) {
    *self = DAT_143030128;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142501b40

// @f4 0x142501b90
namespace f4m_142501b90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryPathingState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryPathingState
{
public:
	virtual ~IMovementQueryPathingState() { FUN_1424ef0d0(this); }

	void* FUN_142501b90(unsigned int flags);
};

void* IMovementQueryPathingState::FUN_142501b90(unsigned int flags)
{
	this->IMovementQueryPathingState::~IMovementQueryPathingState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142501b90

// @f4 0x142501bf0
namespace f4m_142501bf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetGoal, vtable slot 0 is its scalar deleting destructor)
class IMovementSetGoal
{
public:
	virtual ~IMovementSetGoal() { FUN_1424ef0d0(this); }

	void* FUN_142501bf0(unsigned int flags);
};

void* IMovementSetGoal::FUN_142501bf0(unsigned int flags)
{
	this->IMovementSetGoal::~IMovementSetGoal();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142501bf0

// @f4 0x142501c50
namespace f4m_142501c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142501860(void*, int);

void* FUN_142501c50(void* apArg1, int apArg2)
{
    FUN_142501860(apArg1, apArg2);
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
}   // namespace f4m_142501c50

// @f4 0x142501cb0
namespace f4m_142501cb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142501860(void* object);

// src: RTTI (MovementMessageUpdateRequestImmediate, vtable slot 0 is its scalar deleting destructor)
class MovementMessageUpdateRequestImmediate
{
public:
	virtual ~MovementMessageUpdateRequestImmediate() { FUN_142501860(this); }

	void* FUN_142501cb0(unsigned int flags);
};

void* MovementMessageUpdateRequestImmediate::FUN_142501cb0(unsigned int flags)
{
	this->MovementMessageUpdateRequestImmediate::~MovementMessageUpdateRequestImmediate();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142501cb0

// @f4 0x142501d10
namespace f4m_142501d10 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// MovementPathManagerAgent (src: RTTI)
struct MovementPathManagerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPathManagerAgent;
};

// src: RTTI vtable ??_7MovementPathManagerAgent@@6B@
extern const void* const DAT_14302fdc8[];
// src: RTTI vtable ??_7MovementPathManagerAgent@@6BIMovementPathManagerAgent@@@
extern const void* const DAT_14302fe48[];
void FUN_1424ef0f0(void* object);
void FUN_1424e6d00(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementPathManagerAgent vtable)
MovementPathManagerAgent* MovementPathManagerAgent_ScalarDeletingDestructor(MovementPathManagerAgent* object, uint32_t flags)
{
    object->vtable = DAT_14302fdc8;
    object->vtableIMovementPathManagerAgent = DAT_14302fe48;
    FUN_1424ef0f0(&object->vtableIMovementPathManagerAgent);
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142501d10

// @f4 0x142501d90
namespace f4m_142501d90 {
struct FUN_142501d90_Object {
    uint8_t base[8];
    uint8_t member[1];
};

void FUN_1424891c0(void* member);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: destroys the member at +8 and releases the object on request.
FUN_142501d90_Object* FUN_142501d90(FUN_142501d90_Object* object, uint32_t flags)
{
    FUN_1424891c0(object->member);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142501d90

// @f4 0x142501df0
namespace f4m_142501df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424ff000(void*, int);

void* FUN_142501df0(void* apArg1, int apArg2)
{
    FUN_1424ff000(apArg1, apArg2);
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
}   // namespace f4m_142501df0

// @f4 0x142501e50
namespace f4m_142501e50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030128[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142501e50(void** self, uint32_t flags) {
    *self = DAT_143030128;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142501e50

// @f4 0x142501ef0
namespace f4m_142501ef0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_142501ef0(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_142501ef0(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_142501ef0

// @f4 0x142501f50
namespace f4m_142501f50 {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementPathManagerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementPathManagerAgent*));
}
}   // namespace f4m_142501f50

// @f4 0x142501f90
namespace f4m_142501f90 {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementPathManagerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142501f90

// @f4 0x142501fc0
namespace f4m_142501fc0 {
void FUN_1424891c0(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_142501fc0(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_1424891c0((uint64_t)(value1));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_142501fc0
