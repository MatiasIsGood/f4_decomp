// src/f4staging/f4blk_140560000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x1405630f0
namespace f4m_1405630f0 {
// FUN_1405630f0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140563000, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1405630f0 {
public:
    virtual ~Result_1405630f0();

    volatile long refCount;  // 08
};

void FUN_140563000(Result_1405630f0* a_result, void* a_arg);

class Object_1405630f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1405630f0** a_result);  // 20

    void FUN_1405630f0(void* a_arg);
};

void Object_1405630f0::FUN_1405630f0(void* a_arg)
{
    Result_1405630f0* result = 0;
    if (Unk04(&result)) {
        FUN_140563000(result, a_arg);
    }
    Result_1405630f0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1405630f0

// @f4 0x1405631a0
namespace f4m_1405631a0 {
// BGSLocalizedString::BGSLocalizedString  // src: PDB 1.10.155
void FUN_1401b2cf0(void* string);
// BGSLocalizedString::SetString  // src: PDB 1.10.155
void FUN_1401b2e60(void* string, const char* value);

// `vftable' of BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
extern const unsigned char DAT_142cb4498[];

struct BGSPerk;    // src: PDB 1.10.155
struct SpellItem;  // src: PDB 1.10.155

// BGSLocalizedString  // src: PDB 1.10.155
struct BGSLocalizedString
{
    const void* StringData;
};

// BGSEntryPointFunctionDataActivateChoice : BGSEntryPointFunctionData  // src: PDB 1.10.155
struct BGSEntryPointFunctionDataActivateChoice
{
    const void* vftable;                        // 0x00
    BGSPerk* pParent;                           // 0x08
    unsigned short ID;                          // 0x10
    BGSLocalizedString ActivateChoiceLabel;     // 0x18
    SpellItem* pSpell;                          // 0x20
    unsigned short usFlags;                     // 0x28
};

// BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
BGSEntryPointFunctionDataActivateChoice* FUN_1405631a0(
    BGSEntryPointFunctionDataActivateChoice* self,
    BGSPerk* apParent,
    unsigned short ausID)
{
    self->pParent = apParent;
    self->ID = ausID;
    self->vftable = DAT_142cb4498;
    FUN_1401b2cf0(&self->ActivateChoiceLabel);
    self->pSpell = nullptr;
    self->usFlags = 0;
    FUN_1401b2e60(&self->ActivateChoiceLabel, nullptr);
    return self;
}
}   // namespace f4m_1405631a0

// @f4 0x140563270
namespace f4m_140563270 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	char pad12[0x6];
	Member18_Object k18;
};

extern void* DAT_142cb4460[];
void FUN_1401b2cf0(void*);

Object* FUN_140563270(Object* apThis, unsigned __int64 auiArg1, unsigned short auiArg2)
{
	apThis->u8 = auiArg1;
	apThis->u10 = (unsigned short)auiArg2;
	apThis->pVtable = DAT_142cb4460;
	FUN_1401b2cf0(&apThis->k18);
	return apThis;
}
}   // namespace f4m_140563270

// @f4 0x1405632e0
namespace f4m_1405632e0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cb4498[];
void FUN_141b427e0(void* apThis);
extern void* DAT_142cb42d8[];

void FUN_1405632e0(Object* apThis)
{
	apThis->pVtable = DAT_142cb4498;
	FUN_141b427e0(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
}
}   // namespace f4m_1405632e0

// @f4 0x140563310
namespace f4m_140563310 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int32_t* state);

// The vtable restored when the object is torn down.  src: reasoned name
extern "C" char DAT_142cb42d8[];

// An object owning one pointer that is released during teardown.
// src: reasoned name
struct Payload {
    void*   vtable;    // +0x00
    uint8_t pad08[0x10];
    void*   field18;   // +0x18
};

// Releases the owned pointer and restores the vtable.
// src: reasoned name
void FUN_140563310(Payload* self)
{
    void* owned = self->field18;
    if (owned != NULL)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(owned, false);
        self->field18 = NULL;
    }

    self->vtable = DAT_142cb42d8;
}
}   // namespace f4m_140563310

// @f4 0x1405633c0
namespace f4m_1405633c0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void FUN_141b427e0(void* apThis);
extern void* DAT_142cb42d8[];

void FUN_1405633c0(Object* apThis)
{
	FUN_141b427e0(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
}
}   // namespace f4m_1405633c0

// @f4 0x140563400
namespace f4m_140563400 {
uint64_t FUN_140560d00(uint32_t, uint64_t, uint64_t);

uint32_t FUN_140563400(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    FUN_140560d00(value3, value2, value1);
    return 1;
}
}   // namespace f4m_140563400

// @f4 0x140563430
namespace f4m_140563430 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140563430(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_140563430

// @f4 0x140563480
namespace f4m_140563480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140563480(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_140563480

// @f4 0x1405634d0
namespace f4m_1405634d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cb4498[];
void FUN_141b427e0(void* apThis);
extern void* DAT_142cb42d8[];

Object* FUN_1405634d0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142cb4498;
	FUN_141b427e0(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1405634d0

// @f4 0x140563540
namespace f4m_140563540 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140563310(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140563540(void* object, uint32_t flags)
{
    FUN_140563310(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140563540

// @f4 0x1405635a0
namespace f4m_1405635a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1405635a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_1405635a0

// @f4 0x1405635f0
namespace f4m_1405635f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1405635f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_1405635f0

// @f4 0x140563640
namespace f4m_140563640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140563640(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_140563640

// @f4 0x140563690
namespace f4m_140563690 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void FUN_141b427e0(void* apThis);
extern void* DAT_142cb42d8[];

Object* FUN_140563690(Object* apThis, unsigned int auiFlags)
{
	FUN_141b427e0(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140563690

// @f4 0x140563700
namespace f4m_140563700 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140563700(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_140563700

// @f4 0x140563750
namespace f4m_140563750 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_140563750;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140563750> SmallPointerAllocator_140563750;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140563750 : public SmallPointerStorage_140563750
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140563750(SmallPointerArray_140563750* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140563750 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140563750

// @f4 0x1405637d0
namespace f4m_1405637d0 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct PointerArray_1405637d0 : public BSTSmallArrayHeapAllocator<0x20>
{
    BSTArrayBase base;          // 0x28

    uint32_t FUN_1405637d0();
};

uint32_t PointerArray_1405637d0::FUN_1405637d0()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
}
}   // namespace f4m_1405637d0

// @f4 0x140563810
namespace f4m_140563810 {
class BGSEntryPointFunctionData;

int FUN_140563810(const BGSEntryPointFunctionData*)
{
    return 0;
}
}   // namespace f4m_140563810

// @f4 0x140563820
namespace f4m_140563820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_140563820(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140563820

// @f4 0x140563830
namespace f4m_140563830 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140563830(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563830

// @f4 0x140563840
namespace f4m_140563840 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned short u28;
};



unsigned int FUN_140563840(Object* apThis)
{

	return (apThis->u28 >> 1) & 1;
}
}   // namespace f4m_140563840

// @f4 0x140563850
namespace f4m_140563850 {
struct Record_140563850
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short flags;
};
unsigned int FUN_140563850(const Record_140563850* record)
{
    return record->flags & 0x1u;
}
}   // namespace f4m_140563850

// @f4 0x140563860
namespace f4m_140563860 {
// src: RTTI .?AVBGSEntryPointFunctionDataAVAndValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataAVAndValue {
public:
    virtual uint32_t FUN_140563860();  // vtable slot 1
};

// Returns the constant 8 for this class.
uint32_t BGSEntryPointFunctionDataAVAndValue::FUN_140563860()
{
    return 8;
}
}   // namespace f4m_140563860

// @f4 0x140563870
namespace f4m_140563870 {
// src: RTTI .?AVBGSEntryPointFunctionDataActivateChoice@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataActivateChoice {
public:
    virtual uint32_t FUN_140563870();  // vtable slot 1
};

// Returns the constant 4 for this class.
uint32_t BGSEntryPointFunctionDataActivateChoice::FUN_140563870()
{
    return 4;
}
}   // namespace f4m_140563870

// @f4 0x140563880
namespace f4m_140563880 {
// src: RTTI .?AVBGSEntryPointFunctionDataBooleanGraphVariable@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataBooleanGraphVariable {
public:
    virtual uint32_t FUN_140563880();  // vtable slot 1
};

// Returns the constant 6 for this class.
uint32_t BGSEntryPointFunctionDataBooleanGraphVariable::FUN_140563880()
{
    return 6;
}
}   // namespace f4m_140563880

// @f4 0x140563890
namespace f4m_140563890 {
// src: RTTI .?AVBGSEntryPointFunctionDataLeveledList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataLeveledList {
public:
    virtual uint32_t FUN_140563890();  // vtable slot 1
};

// Returns the constant 3 for this class.
uint32_t BGSEntryPointFunctionDataLeveledList::FUN_140563890()
{
    return 3;
}
}   // namespace f4m_140563890

// @f4 0x1405638a0
namespace f4m_1405638a0 {
// src: RTTI .?AVBGSEntryPointFunctionDataOneValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataOneValue {
public:
    virtual uint32_t FUN_1405638a0();  // vtable slot 1
};

// Returns the constant 1 for this class.
uint32_t BGSEntryPointFunctionDataOneValue::FUN_1405638a0()
{
    return 1;
}
}   // namespace f4m_1405638a0

// @f4 0x1405638b0
namespace f4m_1405638b0 {
// src: RTTI .?AVBGSEntryPointFunctionDataSpellItem@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataSpellItem {
public:
    virtual uint32_t FUN_1405638b0();  // vtable slot 1
};

// Returns the constant 5 for this class.
uint32_t BGSEntryPointFunctionDataSpellItem::FUN_1405638b0()
{
    return 5;
}
}   // namespace f4m_1405638b0

// @f4 0x1405638c0
namespace f4m_1405638c0 {
// src: RTTI .?AVBGSEntryPointFunctionDataText@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataText {
public:
    virtual uint32_t FUN_1405638c0();  // vtable slot 1
};

// Returns the constant 7 for this class.
uint32_t BGSEntryPointFunctionDataText::FUN_1405638c0()
{
    return 7;
}
}   // namespace f4m_1405638c0

// @f4 0x1405638d0
namespace f4m_1405638d0 {
// src: RTTI .?AVBGSEntryPointFunctionDataTwoValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataTwoValue {
public:
    virtual uint32_t FUN_1405638d0();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t BGSEntryPointFunctionDataTwoValue::FUN_1405638d0()
{
    return 2;
}
}   // namespace f4m_1405638d0

// @f4 0x1405638e0
namespace f4m_1405638e0 {
float FUN_1405638e0(float* param)
{
	return param[6];
}
}   // namespace f4m_1405638e0

// @f4 0x1405638f0
namespace f4m_1405638f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    unsigned char pad18;
    unsigned char pad19;
    unsigned char pad1a;
    unsigned char pad1b;
    float unk1c;
};

float FUN_1405638f0(C* self)
{
    return self->unk1c;
}
}   // namespace f4m_1405638f0

// @f4 0x140563900
namespace f4m_140563900 {
// Reads the float stored at offset 0x18 and returns it.
struct FUN_140563900_Owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    float f18;
};

static_assert(offsetof(FUN_140563900_Owner, f18) == 0x18, "");

float FUN_140563900(FUN_140563900_Owner* a)
{
    return a->f18;
}
}   // namespace f4m_140563900

// @f4 0x140563910
namespace f4m_140563910 {
// src: RTTI .?AVBGSEntryPointFunctionData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionData {
public:
    virtual void FUN_140563910();  // vtable slot 2
    virtual void FUN_1405620d0();  // vtable slot 3
};

// Does nothing in this class.
void BGSEntryPointFunctionData::FUN_140563910()
{
}
}   // namespace f4m_140563910

// @f4 0x140563920
namespace f4m_140563920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140563920(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563920

// @f4 0x140563930
namespace f4m_140563930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_140563930(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140563930

// @f4 0x140563940
namespace f4m_140563940 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140563940(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563940

// @f4 0x140563950
namespace f4m_140563950 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1401b2e10(void*);

void FUN_140563950(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m18);
}
}   // namespace f4m_140563950

// @f4 0x140563960
namespace f4m_140563960 {
// Unknown class; FUN_140563960 returns the float stored at offset 0x20.  src: placeholder
struct Unk_140563960
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float FUN_140563960(Unk_140563960* object)
{
    return object->unk20;
}
}   // namespace f4m_140563960

// @f4 0x140563970
namespace f4m_140563970 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_140563970(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140563970

// @f4 0x140563980
namespace f4m_140563980 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_140563980(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_140563980

// @f4 0x140563990
namespace f4m_140563990 {
// Object touched by this setter; only the field at offset 0x20 is known.
struct Unk563990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

static_assert(offsetof(Unk563990, unk20) == 0x20, "field offset");

// Stores the float argument into the object's field at offset 0x20.
void FUN_140563990(Unk563990* obj, float value)
{
    obj->unk20 = value;
}
}   // namespace f4m_140563990

// @f4 0x1405639a0
namespace f4m_1405639a0 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&count);
    }
};

class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    unsigned char formData[0x12];
    unsigned char formType;
    unsigned char padding[5];
};

class ActorValueInfo;
class BGSEquipSlot : public TESForm {
public:
    BGSEquipSlot();
    virtual ~BGSEquipSlot();
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;
    unsigned int uiFlags;
    ActorValueInfo* pConditionActorValue;
};
static_assert(sizeof(BGSEquipSlot) == 72, "equip slot size");

// src: PC_PDB_2019 0x1405639a0
BGSEquipSlot::BGSEquipSlot() : uiFlags(0), pConditionActorValue(nullptr)
{
    formType = 0x7c;
}
}   // namespace f4m_1405639a0

// @f4 0x1405639f0
namespace f4m_1405639f0 {
// The thread's memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern const void* DAT_142cb44d8[];

struct SavedContext {
    uint32_t value;
};

// BSTArray<T, BSTArrayHeapAllocator> with its two parts.
struct EquipSlotArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct BGSEquipSlot;
void FUN_140152030(BGSEquipSlot* form);

// src: RTTI
struct BGSEquipSlot {
    const void* const* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    EquipSlotArray parentSlots;

    void FUN_1405639f0();
};

// Destructor body: frees the parent slot array under the form memory context, then tears down the array and the
// TESForm base.
void BGSEquipSlot::FUN_1405639f0()
{
    vtable = DAT_142cb44d8;
    EquipSlotArray& slots = parentSlots;
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x62;
    slots.Clear();
    DAT_146a8c9c0 = saved.value;
    slots.Clear();
    FUN_141b10fc0(&slots.base);
    FUN_141b11250(&slots.allocator);
    FUN_140152030(this);
}
}   // namespace f4m_1405639f0

// @f4 0x140563aa0
namespace f4m_140563aa0 {
// src: PC_PDB_2019 0x140563aa0
// Initializes flag bit 2 on all BGSEquipSlot forms based on whether any base slot has bit 2 set.

class BGSEquipSlot;

struct EquipSlotFunctorA { uint8_t dummy; };
struct EquipSlotFunctorB { uint8_t dummy; };

extern int FUN_1405656e0(BGSEquipSlot* apSlot, const EquipSlotFunctorB* apFunctorB, const EquipSlotFunctorA* apFunctorA);

struct EquipSlotArray
{
    BGSEquipSlot** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    struct const_iterator
    {
        BGSEquipSlot* const* ptr;
        explicit const_iterator(BGSEquipSlot* const* p) : ptr(p) {}
        BGSEquipSlot* operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : data);
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : data + size);
    }
};

class BGSEquipSlot
{
public:
    uint8_t pad00[0x20];
    EquipSlotArray ParentSlotA;
    unsigned int uiFlags;
    void* pConditionActorValue;

    int ForEachBaseSlot(const EquipSlotFunctorB& arFunctorB, const EquipSlotFunctorA& arFunctorA)
    {
        if (ParentSlotA.size != 0)
        {
            int result = 1;
            for (EquipSlotArray::const_iterator pit = ParentSlotA.begin(), pend = ParentSlotA.end(); pit != pend; ++pit)
            {
                result = FUN_1405656e0(*pit, &arFunctorB, &arFunctorA);
                if (result != 1)
                    break;
            }
            return result;
        }
        return (static_cast<uint8_t>(~(uiFlags >> 2)) & 1);
    }

    static void InitEquipSlots();
};

struct TESDataHandler
{
    uint8_t pad00[0xc08];
    EquipSlotArray equipSlots;
};

extern TESDataHandler* DAT_1458cf080;

void BGSEquipSlot::InitEquipSlots()
{
    const EquipSlotArray& slots = DAT_1458cf080->equipSlots;
    for (EquipSlotArray::const_iterator it = slots.begin(), endIt = slots.end(); it != endIt; ++it)
    {
        BGSEquipSlot* pSlot = *it;
        if (!pSlot)
            continue;

        EquipSlotFunctorA functorA = {};
        EquipSlotFunctorB functorB = {};

        if (pSlot->ForEachBaseSlot(functorB, functorA) == 0)
            pSlot->uiFlags |= 4;
        else
            pSlot->uiFlags &= ~4u;
    }
}
}   // namespace f4m_140563aa0

// @f4 0x140563ba0
namespace f4m_140563ba0 {
// Gives the form its default data: no flags and no condition actor value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class ActorValueInfo;

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEquipSlot); members after CommonLibF4 TESForms.h
class BGSEquipSlot : public TESForm
{
public:
    void FUN_140563ba0();   // InitializeData (src: CommonLibF4 TESForms.h, TESForm slot 07)

    unsigned char unknown020[0x18];          // parentSlots
    uint32_t flags;                          // 038
    ActorValueInfo* conditionActorValue;     // 040
};

void BGSEquipSlot::FUN_140563ba0()
{
    flags = 0;
    conditionActorValue = 0;
}
}   // namespace f4m_140563ba0
