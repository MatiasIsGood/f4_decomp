// src/f4staging/f4blk_140020000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140029010
namespace f4m_140029010 {
struct IntegerArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* array);
extern void FUN_141b10d50(BSTArrayBase* array,
                        BSTArrayBase::IAllocatorFunctor* allocator,
                        unsigned int count, unsigned int itemSize);

// src: reasoned name; initializes a heap-backed array and reserves four-byte elements.
IntegerArrayStorage* InitializeIntegerArrayWithCapacity(
    IntegerArrayStorage* array, unsigned int capacity)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    FUN_141b10d50(&array->base, &allocator, capacity, 4);
    return array;
}
}   // namespace f4m_140029010

// @f4 0x140029070
namespace f4m_140029070 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140029070(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140029070

// @f4 0x1400290b0
namespace f4m_1400290b0 {
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);

struct S_1400290b0 { char pad[0x10]; char pad2[8]; int field18; };

S_1400290b0* FUN_1400290b0(S_1400290b0* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00((char*)self + 0x10);
    self->field18 = 0;
    return self;
}
}   // namespace f4m_1400290b0

// @f4 0x140029110
namespace f4m_140029110 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* array);

struct ProcedureArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ProcedureArrayStorage() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ProcedureArrayStorage storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Procedure, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Procedure {
public:
    BGSProcedureTyped() {}
};

class BGSProcedureStayAway : public BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes> {
public:
    BGSProcedureStayAway();
};

// src: RTTI StayAway procedure and its typed procedure base.
BGSProcedureStayAway::BGSProcedureStayAway() {}
}   // namespace f4m_140029110

// @f4 0x1400291d0
namespace f4m_1400291d0 {
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);
struct A { char pad[0x18]; uint32_t f18; };
void* FUN_1400291d0(A* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00((char*)self + 0x10);
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400291d0

// @f4 0x140029250
namespace f4m_140029250 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140029250();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::FUN_140029250()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140029250

// @f4 0x140029290
namespace f4m_140029290 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140029290();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPathingAvoidNodeArray::FUN_140029290()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140029290

// @f4 0x140029310
namespace f4m_140029310 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayLength
{
    uint32_t count;
};

struct Array
{
    ArrayStorage storage;
    ArrayLength length;

    void FUN_140029310();
};

void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(ArrayLength* length);
void FUN_141b11250(ArrayStorage* storage);

void Array::FUN_140029310()
{
    if (storage.entries)
    {
        FUN_141b111f0(&storage);
        length.count = 0;
    }
    if (storage.entries)
    {
        FUN_141b111f0(&storage);
        length.count = 0;
    }
    FUN_141b10fc0(&length);
    return FUN_141b11250(&storage);
}
}   // namespace f4m_140029310

// @f4 0x140029410
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140029410 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* FUN_140029410(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029410
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140029460
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140029460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* FUN_140029460(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029460
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400294b0
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace f4m_1400294b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* FUN_1400294b0(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400294b0
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140029500
namespace f4m_140029500 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140010cf0(void* object);

void* FUN_140029500(void* object, unsigned int flags)
{
    FUN_140010cf0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029500

// @f4 0x140029560
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_140029560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};
#endif

IProcedureTreeExecState* FUN_140029560(IProcedureTreeExecState* object, unsigned int flags)
{
    object->IProcedureTreeExecState::~IProcedureTreeExecState();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140029560
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1400295b0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400295b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* FUN_1400295b0(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400295b0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140029600
namespace f4m_140029600 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureStayAway, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureStayAway
{
public:
	virtual ~BGSProcedureStayAway() { FUN_140010cf0(this); }

	void* FUN_140029600(unsigned int flags);
};

void* BGSProcedureStayAway::FUN_140029600(unsigned int flags)
{
	this->BGSProcedureStayAway::~BGSProcedureStayAway();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140029600

// @f4 0x140029660
namespace f4m_140029660 {
class BGSProcedureStayAwayExecState {
public:
    void* FUN_140029660(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140027b20(void* object);

void* BGSProcedureStayAwayExecState::FUN_140029660(unsigned int flags)
{
    FUN_140027b20(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140029660

// @f4 0x1400296c0
namespace f4m_1400296c0 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t FUN_1400296c0(UInt32Array* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_1400296c0

// @f4 0x140029720
namespace f4m_140029720 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_DEFAULT = 0
    };

    NiPoint3 Point1;          // 00
    NiPoint3 Point2;          // 0C
    float fRadius;            // 18
    float fCost;              // 1C
    AVOID_NODE_TYPE eType;    // 20

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:

    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x140029720
template <>
unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add(const BSPathingAvoidNode& aValue)
{
    unsigned int currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(BSPathingAvoidNode));
    if (index != 0xFFFFFFFF)
        new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(aValue);
    return index;
}
}   // namespace f4m_140029720

// @f4 0x1400297c0
namespace f4m_1400297c0 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_1400297c0

// @f4 0x140029800
namespace f4m_140029800 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingAvoidNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace f4m_140029800

// @f4 0x140029840
namespace f4m_140029840 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140029840

// @f4 0x140029870
namespace f4m_140029870 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPathingAvoidNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140029870

// @f4 0x140029970
namespace f4m_140029970 {
class BGSProcedureStayAway;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedureStayAway, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureStayAway* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace f4m_140029970

// @f4 0x140029990
namespace f4m_140029990 {
// Does nothing (an empty override or callback).
void FUN_140029990()
{
}
}   // namespace f4m_140029990

// @f4 0x1400299a0
namespace f4m_1400299a0 {
// Does nothing (an empty override or callback).
void FUN_1400299a0()
{
}
}   // namespace f4m_1400299a0

// @f4 0x1400299b0
namespace f4m_1400299b0 {
// Static data object of the package data type check.
extern uint8_t DAT_145a03000[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>, virtual slot 2)
struct BGSPackageDataTypeCheck1400299b0 {
    void* FUN_1400299b0();
};

// Returns the address of the static type data.
void* BGSPackageDataTypeCheck1400299b0::FUN_1400299b0()
{
    return DAT_145a03000;
}
}   // namespace f4m_1400299b0

// @f4 0x1400299c0
namespace f4m_1400299c0 {
// One procedure parameter: its type and description.
struct BGSProcedureParamInfo
{
    uint8_t type;
    uint8_t pad01[7];
    const char* name;   // 0x08
    uint64_t flags;     // 0x10
};

// kProcedureStayAwayParamTypes
extern const BGSProcedureParamInfo DAT_1436ccb90[];

// BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>.
class StayAwayProcedure
{
public:
    uint8_t FUN_1400299c0(uint32_t index) const;
};

// Type of the given parameter of the stay-away procedure.
uint8_t StayAwayProcedure::FUN_1400299c0(uint32_t index) const
{
    return DAT_1436ccb90[index].type;
}
}   // namespace f4m_1400299c0

// @f4 0x1400299e0
namespace f4m_1400299e0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    unsigned int unkc0;
};

unsigned int FUN_1400299e0(C* self)
{
    return self->unkc0;
}
}   // namespace f4m_1400299e0

// @f4 0x1400299f0
namespace f4m_1400299f0 {
extern int DAT_1458cd190;
extern unsigned char DAT_1458cd188[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b51a20();

void* FUN_1400299f0()
{
    if ((DAT_1458cd190 & 1) == 0)
    {
        DAT_1458cd190 = DAT_1458cd190 | 1;
        FUN_141b41d40(DAT_1458cd188, "Target");
        FUN_142936bcc(FUN_142b51a20);
    }
    return DAT_1458cd188;
}
}   // namespace f4m_1400299f0

// @f4 0x140029a50
namespace f4m_140029a50 {
void FUN_141b10d50(void*, void*, uint32_t, uint32_t);

void FUN_140029a50(char* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    FUN_141b10d50(self + 0x10, &f, count, 4);
}
}   // namespace f4m_140029a50

// @f4 0x140029a90
namespace f4m_140029a90 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140029a90

// @f4 0x140029ac0
namespace f4m_140029ac0 {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[0x10];
};

extern Entry DAT_1436ccb80[];

void* FUN_140029ac0(void* object, uint32_t index)
{
    return DAT_1436ccb80[index].unknown000;
}
}   // namespace f4m_140029ac0

// @f4 0x140029ae0
namespace f4m_140029ae0 {
extern "C" char DAT_1436ccb88[];

void* FUN_140029ae0(void* self, unsigned i) { return *(void**)(DAT_1436ccb88 + (unsigned __int64)i * 24); }
}   // namespace f4m_140029ae0

// @f4 0x140029b00
namespace f4m_140029b00 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008(uint32_t index);
};

struct Entry
{
    Object* object;
    uint8_t unknown008[0x10];
};

extern Entry DAT_1436ccb88[];

void FUN_140029b00(void* context, uint32_t index)
{
    Object* object = DAT_1436ccb88[index].object;
    object->unknown008(index);
}
}   // namespace f4m_140029b00

// @f4 0x140029b20
namespace f4m_140029b20 {
extern uint32_t DAT_1458cebc8;
extern void* DAT_1458cebc0;
extern void* DAT_142c4b6d8;
extern char DAT_142b52430;
void FUN_142936bcc(void*);

void** FUN_140029b20()
{
    if (!(DAT_1458cebc8 & 1)) {
        DAT_1458cebc8 |= 1;
        DAT_1458cebc0 = &DAT_142c4b6d8;
        FUN_142936bcc(&DAT_142b52430);
    }
    return &DAT_1458cebc0;
}
}   // namespace f4m_140029b20

// @f4 0x140029b60
namespace f4m_140029b60 {
class BSFixedString;
extern BSFixedString DAT_1458ceb90;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes> {
public:
    virtual const BSFixedString& FUN_140029b60() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::FUN_140029b60() const
{
    return DAT_1458ceb90;
}
}   // namespace f4m_140029b60

// @f4 0x140029b70
namespace f4m_140029b70 {
class BSFixedString;
extern BSFixedString DAT_1458ceb98;

class BGSProcedureStayAwayExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_140029b70() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::FUN_140029b70() const
{
    return DAT_1458ceb98;
}
}   // namespace f4m_140029b70

// @f4 0x140029b80
namespace f4m_140029b80 {
extern unsigned char DAT_1458ceb90[];

// Hands out the address of the shared scratch block.
void* FUN_140029b80()
{
    return DAT_1458ceb90;
}
}   // namespace f4m_140029b80

// @f4 0x140029b90
namespace f4m_140029b90 {
extern unsigned char DAT_145a03000[];

// Hands out the address of the registry block.
void* FUN_140029b90()
{
    return DAT_145a03000;
}
}   // namespace f4m_140029b90

// @f4 0x140029ba0
namespace f4m_140029ba0 {
void FUN_140029ba0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140029ba0

// @f4 0x140029c00
namespace f4m_140029c00 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140029c00(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::FUN_140029c00(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
    size -= count;
}
}   // namespace f4m_140029c00

// @f4 0x140029c60
namespace f4m_140029c60 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathingAvoidNodeArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace f4m_140029c60

// @f4 0x140029ca0
namespace f4m_140029ca0 {
struct Array_140029ca0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_140029ca0(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_140029ca0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(uint32_t));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange_140029ca0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_140029ca0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_140029ca0

// @f4 0x140029e50
namespace f4m_140029e50 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140029e50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140029e50

// @f4 0x140029ea0
namespace f4m_140029ea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140029ea0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140029ea0

// @f4 0x140029fb0
namespace f4m_140029fb0 {
struct ActorRecordFields {
    uint32_t actorHandle;
    float angle;
    uint8_t flags;
};

bool FUN_14001de60(void* reader, uint32_t* actorHandle);
void FUN_140e8f200(float* angle, void* reader);
void FUN_140d06e20(void* reader, void* destination, uint32_t size, uint32_t elementSize);

// src: REASONED reads an actor handle, an angle and a trailing byte.
void ReadActorRecordFields(ActorRecordFields* record, void* reader) {
    FUN_14001de60(reader, &record->actorHandle);
    FUN_140e8f200(&record->angle, reader);
    FUN_140d06e20(reader, &record->flags, 1, 1);
}
}   // namespace f4m_140029fb0
