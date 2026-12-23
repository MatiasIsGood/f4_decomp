// src/f4staging/f4blk_140010000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140014020
namespace f4m_140014020 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140014020

// @f4 0x140014070
namespace f4m_140014070 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140014070(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140014070

// @f4 0x1400140c0
namespace f4m_1400140c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140010cf0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1400140c0(void* object, uint32_t flags)
{
    FUN_140010cf0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400140c0

// @f4 0x140014120
namespace f4m_140014120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140014120(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140014120

// @f4 0x140014170
namespace f4m_140014170 {
class IProcedure;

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

// src: RTTI (BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140014170

// @f4 0x1400141c0
namespace f4m_1400141c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4a1e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400141c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4a1e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400141c0

// @f4 0x140014290
namespace f4m_140014290 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedurePlayIdle, vtable slot 0 is its scalar deleting destructor)
class BGSProcedurePlayIdle
{
public:
	virtual ~BGSProcedurePlayIdle() { FUN_140010cf0(this); }

	void* FUN_140014290(unsigned int flags);
};

void* BGSProcedurePlayIdle::FUN_140014290(unsigned int flags)
{
	this->BGSProcedurePlayIdle::~BGSProcedurePlayIdle();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140014290

// @f4 0x1400142f0
namespace f4m_1400142f0 {
// src: RTTI vtables ??_7BGSProcedurePlayIdleExecState@@6B@, ??_7?$BSTEventSink@UTESPickNewIdleEvent@@@@6B@, ??_7IProcedureTreeExecState@@6B@
class BGSProcedurePlayIdleExecState { public: virtual void f() {} };
struct TESPickNewIdleEvent {};
template<class T> class BSTEventSink { public: virtual void g() {} };
class IProcedureTreeExecState { public: virtual void h() {} };
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
extern char DAT_142c4a258;
void FUN_140438370(void* a);

void* FUN_1400142f0(void* self, uint32_t flags)
{
    ((BGSProcedurePlayIdleExecState*)self)->BGSProcedurePlayIdleExecState::BGSProcedurePlayIdleExecState();
    *(void**)((char*)self + 8) = &DAT_142c4a258;
    FUN_140438370((char*)self + 8);
    ((BSTEventSink<TESPickNewIdleEvent>*)((char*)self + 8))->BSTEventSink::BSTEventSink();
    ((IProcedureTreeExecState*)self)->IProcedureTreeExecState::IProcedureTreeExecState();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400142f0

// @f4 0x140014410
namespace f4m_140014410 {
struct Object
{
    uint8_t unknown000[0x8];
    void* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);

void FUN_140014410(Object* object, bool release)
{
    if (object->data != NULL)
    {
        if (release)
        {
            FUN_141b114b0(object);
        }
        object->count = 0;
    }
}
}   // namespace f4m_140014410

// @f4 0x140014450
namespace f4m_140014450 {
class C {
public:
    void* f0;
    void* f8;
    int f10;
    char pad14[4];
    void* f18;
    char pad20[8];
    int f28;
};
void FUN_141b41ed0(void* a, void* b);

void FUN_140014450(C* src, C* dst)
{
    FUN_141b41ed0(dst, src);
    dst->f10 = src->f10;
    int t = src->f28;
    dst->f18 = src->f18;
    dst->f28 = t;
}
}   // namespace f4m_140014450

// @f4 0x140014490
namespace f4m_140014490 {
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& source);

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    virtual ~ActionInput();

protected:
    void CopyTo(ActionInput& result) const;

private:
    enum ACTIONPRIORITY : unsigned int;
    struct Data { unsigned int value; };

    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    void CopyTo(ActionOutput& result) const
    {
        result.animEvent = animEvent;
        result.sequenceType = sequenceType;
        const unsigned int index = sequenceIndex;
        result.idleSequence = idleSequence;
        result.sequenceIndex = index;
    }

private:
    enum SequenceType : int;
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    void CopyTo(BGSActionData& result) const;
};

// src: PC_PDB_2019 0x140014490
void BGSActionData::CopyTo(BGSActionData& result) const
{
    ActionInput::CopyTo(result);
    ActionOutput::CopyTo(result);
}
}   // namespace f4m_140014490

// @f4 0x140014630
namespace f4m_140014630 {
class BGSProcedurePlayIdle;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedurePlayIdle* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace f4m_140014630

// @f4 0x140014650
namespace f4m_140014650 {
// Does nothing (an empty override or callback).
void FUN_140014650()
{
}
}   // namespace f4m_140014650

// @f4 0x140014660
namespace f4m_140014660 {
// Always false (a trivial override).
bool FUN_140014660()
{
    return false;
}
}   // namespace f4m_140014660

// @f4 0x140014670
namespace f4m_140014670 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_140014670();
};

int BGSActionData::FUN_140014670() {
    return 0;
}
}   // namespace f4m_140014670

// @f4 0x140014680
namespace f4m_140014680 {
// BGSActionData virtual slot 1: stub that returns zero.
int FUN_140014680()
{
    return 0;
}
}   // namespace f4m_140014680

// @f4 0x140014690
namespace f4m_140014690 {
// BGSActionData virtual slot 3: stub that returns zero.
int FUN_140014690()
{
    return 0;
}
}   // namespace f4m_140014690

// @f4 0x1400146a0
namespace f4m_1400146a0 {
// FUN_1400146a0: true if any mask bit is set in the flags dword.
// src: reasoned â€” test/setne pair is a bool bit test.
bool FUN_1400146a0(int* self, int mask) { return (*self & mask) != 0; }
}   // namespace f4m_1400146a0

// @f4 0x1400146b0
namespace f4m_1400146b0 {
struct Record_1400146b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned int unkf4;
    unsigned int unkf8;
    unsigned int unkfc;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10c;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11c;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12c;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14c;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16c;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17c;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18c;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19c;
    unsigned int unk1a0;
    unsigned int unk1a4;
    unsigned int unk1a8;
    unsigned int unk1ac;
    unsigned int unk1b0;
    unsigned int unk1b4;
    unsigned int unk1b8;
    unsigned int unk1bc;
    unsigned int unk1c0;
    unsigned int unk1c4;
    unsigned int unk1c8;
    unsigned int unk1cc;
    unsigned int unk1d0;
    unsigned int unk1d4;
    unsigned int unk1d8;
    unsigned int unk1dc;
    unsigned int unk1e0;
    unsigned int unk1e4;
    unsigned int unk1e8;
    unsigned int unk1ec;
    unsigned int unk1f0;
    unsigned int unk1f4;
    unsigned int unk1f8;
    unsigned int unk1fc;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20c;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21c;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22c;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23c;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    unsigned int unk24c;
    unsigned int unk250;
    unsigned int unk254;
    unsigned int unk258;
    unsigned int unk25c;
    unsigned int unk260;
    unsigned int unk264;
    unsigned int unk268;
    unsigned int unk26c;
    unsigned int unk270;
    unsigned int unk274;
    unsigned int unk278;
    unsigned int unk27c;
    unsigned int unk280;
    unsigned int unk284;
    unsigned int unk288;
    unsigned int unk28c;
    unsigned int unk290;
    unsigned int unk294;
    unsigned int unk298;
    unsigned int unk29c;
    unsigned int unk2a0;
    unsigned int unk2a4;
    unsigned int unk2a8;
    unsigned int unk2ac;
    unsigned int unk2b0;
    unsigned int unk2b4;
    unsigned int unk2b8;
    unsigned int unk2bc;
    unsigned int unk2c0;
    unsigned int unk2c4;
    unsigned int unk2c8;
    unsigned int unk2cc;
    unsigned int unk2d0;
};
bool FUN_1400146b0(const Record_1400146b0* record, unsigned int mask)
{
    return (record->unk2d0 & mask) != 0;
}
}   // namespace f4m_1400146b0

// @f4 0x1400146c0
namespace f4m_1400146c0 {
// Shared type-check object for target-selector package data.
extern uint8_t DAT_145a02fd0[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* FUN_1400146c0();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::FUN_1400146c0()
{
    return DAT_145a02fd0;
}
}   // namespace f4m_1400146c0

// @f4 0x1400146d0
namespace f4m_1400146d0 {
struct ByteEntry
{
    uint8_t value;
    uint8_t pad[23];
};

extern "C" ByteEntry DAT_1436cbc58[];

class ByteTable
{
public:
    uint8_t FUN_1400146d0(uint32_t index);
};

uint8_t ByteTable::FUN_1400146d0(uint32_t index)
{
    return DAT_1436cbc58[index].value;
}
}   // namespace f4m_1400146d0

// @f4 0x1400146f0
namespace f4m_1400146f0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned FUN_1400146f0(Obj* self) { return (self->m_value >> 22) & 1; }
}   // namespace f4m_1400146f0

// @f4 0x140014700
namespace f4m_140014700 {
// Shared type-check object for target-selector package data.
extern uint8_t DAT_145a02fd0[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* FUN_140014700();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::FUN_140014700()
{
    return DAT_145a02fd0;
}
}   // namespace f4m_140014700

// @f4 0x140014710
namespace f4m_140014710 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* FUN_140014710(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_140014710

// @f4 0x140014720
namespace f4m_140014720 {
// Returns the address of the object's field at offset 0xa0.
// src: reasoned name from the returned address offset
unsigned char* FUN_140014720(unsigned char* object)
{
    return object + 0xa0;
}
}   // namespace f4m_140014720

// @f4 0x140014730
namespace f4m_140014730 {
class BSScrapArrayAllocator {};
void FUN_141b10d50(void* a, void* b, uint32_t c, uint32_t d);

void FUN_140014730(void* self, uint32_t n)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    FUN_141b10d50((char*)self + 0x18, &f, n, 4);
}
}   // namespace f4m_140014730

// @f4 0x140014770
namespace f4m_140014770 {
class ScrapHeap;        // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool FUN_141b10d50(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<unsigned int, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct UIntScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned int, BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool FUN_140014770(UIntScrapArray* this_, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    BSTArrayBase* base = &this_->base;
    unsigned int initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;
    base->size = 0;
    ScrapAllocatorFunctor functor;
    functor.pAllocator = &this_->allocator;
    functor.__vftable = (const void*)DAT_142c49db8;
    bool result = FUN_141b10d50(base, &functor, aiInitialSize, 4);
    if (result && initial != 0)
        base->size = initial;
    return result;
}
}   // namespace f4m_140014770

// @f4 0x140014820
namespace f4m_140014820 {
extern void* DAT_1436cbc48[];

void* FUN_140014820(unsigned int, unsigned int index)
{
    return DAT_1436cbc48[(uint64_t)index * 3];
}
}   // namespace f4m_140014820

// @f4 0x140014840
namespace f4m_140014840 {
extern void* DAT_1436cbc50[];

void* FUN_140014840(unsigned int, unsigned int index)
{
    return DAT_1436cbc50[(uint64_t)index * 3];
}
}   // namespace f4m_140014840

// @f4 0x140014860
namespace f4m_140014860 {
struct TestObject
{
    virtual void first() = 0;
    virtual void second() = 0;
};

extern TestObject* DAT_1436cbc50[];

void FUN_140014860(unsigned int, unsigned int index)
{
    DAT_1436cbc50[(uint64_t)index * 3]->second();
}
}   // namespace f4m_140014860

// @f4 0x140014880
namespace f4m_140014880 {
// src: RTTI vtable ??_7?$BGSPackageDataTypeCheck@VBGSPackageDataTargetSelector@@V1@@@6B@
class BGSPackageDataTargetSelector {};
template<class A, class B> class BGSPackageDataTypeCheck { public: virtual void f() {} };
typedef BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> T;
extern int DAT_1458cea88;
extern char DAT_142b51ba0;
extern T DAT_1458cea80;
void FUN_142936bcc(void* a);

void* FUN_140014880()
{
    if (!(DAT_1458cea88 & 1)) {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80.BGSPackageDataTypeCheck::BGSPackageDataTypeCheck();
        FUN_142936bcc(&DAT_142b51ba0);
    }
    return &DAT_1458cea80;
}
}   // namespace f4m_140014880

// @f4 0x140014900
namespace f4m_140014900 {
class BSFixedString;
extern BSFixedString DAT_1458cea60;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes> {
public:
    virtual const BSFixedString& FUN_140014900() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::FUN_140014900() const
{
    return DAT_1458cea60;
}
}   // namespace f4m_140014900

// @f4 0x140014910
namespace f4m_140014910 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity DAT_1458cea68;

class BGSProcedurePlayIdleExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState> {
public:
    virtual const void* FUN_140014910() const;
};

const void* BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::FUN_140014910() const
{
    return &DAT_1458cea68;
}
}   // namespace f4m_140014910

// @f4 0x140014920
namespace f4m_140014920 {
extern uint8_t DAT_145a02fd0[];

// Returns the address of a static object.
void* FUN_140014920()
{
    return DAT_145a02fd0;
}
}   // namespace f4m_140014920

// @f4 0x140014930
namespace f4m_140014930 {
extern uint8_t DAT_1458cea60[];

// Returns the address of a static object.
void* FUN_140014930()
{
    return DAT_1458cea60;
}
}   // namespace f4m_140014930

// @f4 0x140014940
namespace f4m_140014940 {
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int aiMax);
}

// src: PC_PDB_2019 0x140014940
unsigned int RandomUnsignedInt(unsigned int aiMax)
{
    return BSRandom::UnsignedInt(aiMax);
}
}   // namespace f4m_140014940

// @f4 0x140014950
namespace f4m_140014950 {
struct DwordSlot {                    // Q5 debt
    char pad0000[0x10];
    unsigned int value;               // 0x10
};

// Stores the caller's word into the slot.
void FUN_140014950(DwordSlot* slot, unsigned int value)
{
    slot->value = value;
}
}   // namespace f4m_140014950

// @f4 0x140014960
namespace f4m_140014960 {
// Unknown object type: stores two fields, one 64-bit value at 0x18 and one 32-bit value at 0x28.
void FUN_140014960(void *obj, uint64_t value18, uint32_t value28)
{
    *(uint64_t *)((char *)obj + 0x18) = value18;
    *(uint32_t *)((char *)obj + 0x28) = value28;
}
}   // namespace f4m_140014960

// @f4 0x140014970
namespace f4m_140014970 {
struct ElementList
{
    char pad[8];
    uint32_t* elements;
};

void FUN_140014970(ElementList* self, uint32_t left, uint32_t right)
{
    uint32_t* elements = self->elements;
    uint32_t* leftSlot = &elements[left];
    uint32_t* rightSlot = &elements[right];
    uint32_t value = *leftSlot;
    *leftSlot = *rightSlot;
    *rightSlot = value;
}
}   // namespace f4m_140014970

// @f4 0x140014990
namespace f4m_140014990 {
void FUN_140014990(int* apA, int* apB)
{
	int iTmp = *apA;
	*apA = *apB;
	*apB = iTmp;
}
}   // namespace f4m_140014990

// @f4 0x1400149a0
namespace f4m_1400149a0 {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** FUN_1400149a0(Descriptor* self, void** out)
{
    if (self->count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = self->value;
    return out;
}
}   // namespace f4m_1400149a0

// @f4 0x1400149c0
namespace f4m_1400149c0 {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** FUN_1400149c0(Descriptor* self, void** out)
{
    uint32_t count = self->count;
    if (count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = (char*)self->value + (uint64_t)count * 4;
    return out;
}
}   // namespace f4m_1400149c0

// @f4 0x140014a00
namespace f4m_140014a00 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140014a00(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140014a00

// @f4 0x140014a20
namespace f4m_140014a20 {
void FUN_141b45660();

struct Entry
{
    void* refCount;
};

struct Holder
{
    Entry* current;
    Entry** slot;
};

bool FUN_140014a20(Holder* self, Entry* other)
{
    void (*currentHelper)() = FUN_141b45660;
    if (self->current->refCount == 0)
    {
        currentHelper = nullptr;
    }
    void (*otherHelper)() = FUN_141b45660;
    if (other->refCount == 0)
    {
        otherHelper = nullptr;
    }
    if (otherHelper == currentHelper)
    {
        *self->slot = other;
    }
    return *self->slot == nullptr;
}
}   // namespace f4m_140014a20

// @f4 0x140014a60
namespace f4m_140014a60 {
extern const __m128 DAT_142db9e90;

__m128 FUN_140014a60(const __m128* value)
{
    __m128 c = DAT_142db9e90;
    __m128 r = _mm_rcp_ps(*value);
    __m128 p = _mm_mul_ps(*value, r);
    __m128 q = _mm_sub_ps(c, p);
    return _mm_mul_ps(q, r);
}
}   // namespace f4m_140014a60

// @f4 0x140014a80
namespace f4m_140014a80 {
// A 32-bit value wrapper.
struct Value140014a80 {
    uint32_t value;

    Value140014a80& FUN_140014a80(const Value140014a80& other);
};

// Copies the value from another wrapper and returns this one.
Value140014a80& Value140014a80::FUN_140014a80(const Value140014a80& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140014a80

// @f4 0x140014a90
namespace f4m_140014a90 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140014a90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140014a90

// @f4 0x140014ae0
namespace f4m_140014ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140014ae0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140014ae0

// @f4 0x140014b50
namespace f4m_140014b50 {
// A visitor step: when an item is given, asks the checker about it and keeps the running answer true only while
// every answer is true. Always asks to continue.

typedef unsigned int uint32_t;

class Item;

class Checker
{
public:
    // Slots 0-2 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual bool Check(Item* item);
};

class AllCheck
{
public:
    uint32_t FUN_140014b50(uint32_t index, Item* item);

    bool* allPassed;
    Checker* checker;
};

uint32_t AllCheck::FUN_140014b50(uint32_t index, Item* item)
{
    if (item)
        *allPassed &= checker->Check(item);
    return 1;
}
}   // namespace f4m_140014b50

// @f4 0x140014bb0
namespace f4m_140014bb0 {
struct Validator
{
    virtual void* unknown000();
    virtual void* unknown008();
    virtual void* unknown010();
    virtual void* unknown018();
    virtual bool unknown020(void* argument);
};

struct ValidationContext
{
    bool* accepted;
    Validator* validator;
};

int FUN_140014bb0(ValidationContext* context, void* category, void* argument)
{
    if (argument == NULL)
        return 1;
    Validator* validator = context->validator;
    bool* accepted = context->accepted;
    bool valid = validator->unknown020(argument);
    *accepted &= valid;
    return 1;
}
}   // namespace f4m_140014bb0

// @f4 0x140014bf0
namespace f4m_140014bf0 {
struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void FUN_141b10fd0(HeapArrayStorage* storage);
void FUN_141b10d00(uint32_t* count);

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t allocationFlags;
    bool active;

    void Initialize()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&count);
        active = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable DAT_142c49878;
extern ProcedureVTable DAT_142c4aaf8;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ConditionArray conditions;

    void Initialize()
    {
        vtable = &DAT_142c49878;
        conditions.Initialize();
    }
};

struct BGSProcedureRange : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        void Clear()
        {
            id = 0;
            object = 0;
        }
    };

    Target target;

    BGSProcedureRange* FUN_140014bf0();
};

BGSProcedureRange* BGSProcedureRange::FUN_140014bf0()
{
    Initialize();
    target.Clear();
    vtable = &DAT_142c4aaf8;
    return this;
}
}   // namespace f4m_140014bf0

// @f4 0x140014c70
namespace f4m_140014c70 {
// FUN_140014c70: returns the constant 15.
// src: reasoned â€” immediate-return shape.
int FUN_140014c70(void* self) { return 15; }
}   // namespace f4m_140014c70

// @f4 0x140014c80
namespace f4m_140014c80 {
// Always true (a trivial override).
bool FUN_140014c80()
{
    return true;
}
}   // namespace f4m_140014c80

// @f4 0x140014c90
namespace f4m_140014c90 {
void FUN_140014d60(void*, void*);
void FUN_140015080(void*, void*);
void FUN_1400151e0(void*, void*);
bool FUN_140015280(void*, void*);
void FUN_140015830(void*, void*);

struct VClass {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9(void* arg) = 0;
};

struct Inner {
    char pad[0x2c];
    int field2c;
};

struct Arg2 {
    Inner* ptr;
};

void FUN_140014c90(VClass* self, Arg2* arg2)
{
    self->v9(arg2);
    int v = arg2->ptr->field2c;
    if (v < 0)
        return;
    if (v > 1) {
        if (v <= 3)
            FUN_140014d60(self, arg2);
    } else {
        FUN_140015080(self, arg2);
        FUN_1400151e0(self, arg2);
        if (!FUN_140015280(self, arg2))
            FUN_140015830(self, arg2);
    }
}
}   // namespace f4m_140014c90

// @f4 0x140014d10
namespace f4m_140014d10 {
struct FormProcessor;
struct FormContext;

void FUN_140015080(FormProcessor* processor, FormContext* context);
void FUN_1400151e0(FormProcessor* processor, FormContext* context);
bool FUN_140015280(FormProcessor* processor, FormContext* context);
void FUN_140015830(FormProcessor* processor, FormContext* context);

void FUN_140014d10(FormProcessor* processor, FormContext* context)
{
    FUN_140015080(processor, context);
    FUN_1400151e0(processor, context);
    if (!FUN_140015280(processor, context))
    {
        FUN_140015830(processor, context);
    }
}
}   // namespace f4m_140014d10

// @f4 0x140014d60
namespace f4m_140014d60 {
extern const float DAT_142c4b1dc;
extern float DAT_1436cc0ec;
extern float DAT_1436cc2c8;
extern float DAT_1436cc2cc;
extern float DAT_1436cc2d0;
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class BGSProcessParams;
class IProcedureTreeExecState;
class Actor;
class TESObjectREFR;
class TESWorldSpace;
class IPackageData;
class PathingRequest;

class BGSProcessContext {
public:
	BGSProcessParams* rParams;            // 0x00
	IProcedureTreeExecState* rExecState;  // 0x08
	bool bNodeDone;                       // 0x10
	bool bNodeSucceeded;                  // 0x11
	bool bSuccessCompletesPackage;        // 0x12
};

class BGSProcedureRange;

void FUN_140015080(const BGSProcedureRange* self, BGSProcessContext* context); // BGSProcedureRange::UpdateLeader  // src: PDB 1.10.155
TESWorldSpace* FUN_14040f290(TESObjectREFR* ref); // TESObjectREFR::GetWorldSpace  // src: PDB 1.10.155
IPackageData* FUN_1406c09e0(void* parameters, unsigned int index, void* packageData); // BGSProcedureBase::ParameterArray::GetParam  // src: PDB 1.10.155
PathingRequest* FUN_14077b570(PathingRequest* request); // PathingRequest::PathingRequest  // src: PDB 1.10.155
void* FUN_140d704e0(Actor* actor); // Actor::GetLocationOnActor  // src: PDB 1.10.155
float FUN_140d87570(Actor* actor); // Actor::GetNormalizedAcceleration  // src: PDB 1.10.155
float FUN_140d875a0(Actor* actor); // Actor::GetNormalizedDeceleration  // src: PDB 1.10.155
float FUN_140d875d0(Actor* actor); // Actor::GetNormalizedAngleAcceleration  // src: PDB 1.10.155
void FUN_140dae310(Actor* actor, void* goal); // Actor::SetPathfindingGoal  // src: PDB 1.10.155
void FUN_140daf050(Actor* actor, void* request, void* location, void* parentCell, TESWorldSpace* worldSpace, float targetRadius, void* goal, bool a8); // Actor::BuildRequest  // src: PDB 1.10.155
char FUN_140daf7c0(Actor* actor); // Actor::IsPathingComplete  // src: PDB 1.10.155
void* FUN_141b0efd0(void* manager, unsigned __int64 size, unsigned int alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* manager, void* memory, bool aligned); // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(void* buffer, unsigned* initFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_14249c4f0(void* solution); // BSPathingSolution::~BSPathingSolution  // src: PDB 1.10.155

class BGSProcedureRange {
public:
	void ProcessLow(BGSProcessContext& arContext) const; // src: PC_PDB_2019 0x140014d60
};

// src: PC_PDB_2019 0x140014d60
void BGSProcedureRange::ProcessLow(BGSProcessContext& arContext) const
{
	IProcedureTreeExecState* rExecState = arContext.rExecState;
	if (*(unsigned int*)((char*)rExecState + 0xC0) != 3) {
		*(unsigned int*)((char*)rExecState + 0xC0) = 3;
		void** pV5 = (void**)((char*)rExecState + 0xA0);
		void* v5 = *pV5;
		if (v5 != 0) {
			*pV5 = 0;
			if (_InterlockedDecrement((long*)((char*)v5 + 8)) == 0) {
				(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)v5))(v5, 1);
			}
		}
		void* pathingSolution = *(void**)((char*)rExecState + 0xC8);
		if (pathingSolution != 0) {
			*(void**)((char*)rExecState + 0xC8) = 0;
			if (_InterlockedDecrement((long*)pathingSolution) == 0) {
				FUN_14249c4f0(pathingSolution);
				if (DAT_1438cce00 != 2) {
					FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
				}
				FUN_141b0f2e0(DAT_1438cc980, pathingSolution, false);
			}
		}
	}

	void** requestSlot = (void**)((char*)rExecState + 0xA0);
	Actor* processingActor = *(Actor**)arContext.rParams;
	if (*requestSlot == 0 || FUN_140daf7c0(processingActor) != 0) {
		FUN_140015080(this, &arContext);
		void* targetRef = *(void**)((char*)rExecState + 0xF8);
		if (targetRef != 0) {
			Actor* locationActor = 0;
			if (*((unsigned char*)targetRef + 0x1A) == 0x41) {
				locationActor = (Actor*)targetRef;
			}
			if (DAT_1438cce00 != 2) {
				FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
			}
			PathingRequest* newRequest = (PathingRequest*)FUN_141b0efd0(DAT_1438cc980, 0x140, 0, false);
			if (newRequest != 0) {
				newRequest = FUN_14077b570(newRequest);
			}
			PathingRequest* oldRequest = (PathingRequest*)*requestSlot;
			if (newRequest != oldRequest) {
				if (newRequest != 0) {
					_InterlockedIncrement((long*)((char*)newRequest + 8));
				}
				*requestSlot = newRequest;
				if (oldRequest != 0) {
					if (_InterlockedDecrement((long*)((char*)oldRequest + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)oldRequest))(oldRequest, 1);
					}
				}
			}

			BGSProcessParams* p2 = arContext.rParams;
			void* packageData = *(void**)((char*)p2 + 0x10);
			IPackageData* param = FUN_1406c09e0((char*)this + 8, 1, packageData);
			float targetRadius;
			if (param != 0) {
				targetRadius = *(float*)((char*)param + 0x10);
			} else {
				targetRadius = DAT_142c4b1dc;
			}

			void* location;
			if (locationActor != 0) {
				location = FUN_140d704e0(locationActor);
			} else {
				location = (char*)*(void**)((char*)rExecState + 0xF8) + 0xD0;
			}

			TESObjectREFR* targetObject = (TESObjectREFR*)*(void**)((char*)rExecState + 0xF8);
			void* parentCell = *(void**)((char*)targetObject + 0xB8);
			TESWorldSpace* worldSpace = FUN_14040f290(targetObject);
			FUN_140daf050(processingActor, requestSlot, location, parentCell, worldSpace, targetRadius, 0, false);

			void* execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x10) = DAT_1436cc2c8;
			*(float*)((char*)execData + 0x14) = DAT_1436cc2cc;
			*(float*)((char*)execData + 0x18) = DAT_1436cc2d0;
			void* execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x20) = FUN_140d87570(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x24) = FUN_140d875a0(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x28) = FUN_140d875d0(processingActor);
			execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x1C) = DAT_1436cc0ec;

			void* desiredGoal = *(void**)((char*)rExecState + 0xA8);
			if (desiredGoal != 0) {
				_InterlockedIncrement((long*)((char*)desiredGoal + 8));
			}
			void* requestObject = *requestSlot;
			void* currentGoal = *(void**)((char*)requestObject + 0x100);
			if (desiredGoal != currentGoal) {
				if (desiredGoal != 0) {
					_InterlockedIncrement((long*)((char*)desiredGoal + 8));
				}
				*(void**)((char*)requestObject + 0x100) = desiredGoal;
				if (currentGoal != 0) {
					if (_InterlockedDecrement((long*)((char*)currentGoal + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)currentGoal))(currentGoal, 1);
					}
				}
			}
			if (desiredGoal != 0) {
				if (_InterlockedDecrement((long*)((char*)desiredGoal + 8)) == 0) {
					(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)desiredGoal))(desiredGoal, 1);
				}
			}

			requestObject = *requestSlot;
			*((unsigned char*)requestObject + 0x83) &= 0xFE;
			*((unsigned char*)requestObject + 0x83) |= 2;
			FUN_140dae310(processingActor, requestSlot);
		}
	}
}
}   // namespace f4m_140014d60
