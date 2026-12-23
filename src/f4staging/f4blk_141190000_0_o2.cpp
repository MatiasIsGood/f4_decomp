// src/f4staging/f4blk_141190000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <float.h>
#include <stdint.h>

// @f4 0x141190170
namespace f4m_141190170 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141190170(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141190170

// @f4 0x1411901f0
namespace f4m_1411901f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411901f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411901f0

// @f4 0x141190280
namespace f4m_141190280 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141190280(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141190280

// @f4 0x1411902a0
namespace f4m_1411902a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1411902a0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411902a0

// @f4 0x1411902f0
namespace f4m_1411902f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411902f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411902f0

// @f4 0x141190340
namespace f4m_141190340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141190340(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141190340

// @f4 0x1411903e0
namespace f4m_1411903e0 {
struct Reference_140853bf0;

struct Object_1411903e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411903e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411903e0 handleRef;
};

struct PathSource_1411903e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411903e0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1411903e0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1411903e0 {
    Params_1411903e0* params;
};

struct __declspec(align(16)) ReferenceHolder_1411903e0 {
    Reference_1411903e0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_140853bf0**);
float FUN_1410b6b10(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1411903e0(const PathSource_1411903e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411903e0(const Filter_1411903e0* self, Reference_1411903e0* reference)
{
    float distance = FUN_1410b6b10((Reference_140853bf0*)reference, PointsOrNull_1411903e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411903e0
int FUN_1411903e0(Filter_1411903e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411903e0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1411903e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411903e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411903e0

// @f4 0x1411904b0
namespace f4m_1411904b0 {
struct Reference_140853bf0;

struct Object_1411904b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411904b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411904b0 handleRef;
};

struct PathSource_1411904b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411904b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1411904b0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1411904b0 {
    Params_1411904b0* params;
};

struct __declspec(align(16)) ReferenceHolder_1411904b0 {
    Reference_1411904b0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_140853bf0**);
float FUN_1410b6b10(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1411904b0(const PathSource_1411904b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411904b0(const Filter_1411904b0* self, Reference_1411904b0* reference)
{
    float distance = FUN_1410b6b10((Reference_140853bf0*)reference, PointsOrNull_1411904b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411904b0
int FUN_1411904b0(Filter_1411904b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411904b0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1411904b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411904b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411904b0

// @f4 0x1411905a0
namespace f4m_1411905a0 {
extern "C" void* FUN_1410c97a0(void* self);
extern "C" void FUN_1410c5060(void* self, float value);

struct Cls_1411905a0 {
    uint8_t unk00[8];
    float unk08;
    float unk0c;
};

extern "C" Cls_1411905a0* FUN_1411905a0(Cls_1411905a0* self, void** obj)
{
    void* r = FUN_1410c97a0(reinterpret_cast<uint8_t*>(obj) + 8);
    float value = reinterpret_cast<float (*)(void*)>(*obj)(r);
    FUN_1410c5060(self, value);
    self->unk08 = -3.4028234663852886e38f;
    self->unk0c = -3.4028234663852886e38f;
    return self;
}
}   // namespace f4m_1411905a0

// @f4 0x1411905f0
namespace f4m_1411905f0 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartNegatedOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* FUN_1410c0ca0(PartNegatedOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback fails for the found object's +0x128
// part (or null), else 0.
uint32_t FUN_1411905f0(PartNegatedOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->test(object ? object->part : 0) ? 0 : 1;
}
}   // namespace f4m_1411905f0

// @f4 0x141190630
namespace f4m_141190630 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartNegatedOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* FUN_1410c0ca0(PartNegatedOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback fails for the found object's +0x128
// part (or null), else 0.
uint32_t FUN_141190630(PartNegatedOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->test(object ? object->part : 0) ? 0 : 1;
}
}   // namespace f4m_141190630

// @f4 0x141190710
namespace f4m_141190710 {
// BSTArray<void*, BSTArrayHeapAllocator>.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** items() const { return static_cast<void**>(data); }

    uint32_t FUN_141190710(void* item);
};

// push_back: grows the array by one slot and stores the pointer in it; returns the index or 0xffffffff.
uint32_t PointerArray::FUN_141190710(void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != (uint32_t)-1)
        new (&items()[index]) void*(item);
    return index;
}
}   // namespace f4m_141190710

// @f4 0x141190770
namespace f4m_141190770 {
// src: PC_PDB_2019 0x141190770

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;    // 0x00
    uint32_t local : 1;        // 0x00

    union
    {
        void* heap;            // 0x08
        char stack[N];         // 0x08
    };

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return local ? stack : heap; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aFirst, aSecond);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x58
};

typedef BSTTuple<NiPoint3, float> PointFloatPair;
typedef BSTArray<PointFloatPair, BSTSmallArrayHeapAllocator<80>> PointFloatArray;

template unsigned int PointFloatArray::Add<NiPoint3, float>(NiPoint3 aFirst, float aSecond);
}   // namespace f4m_141190770

// @f4 0x1411908c0
namespace f4m_1411908c0 {
void FUN_1411908f0(void*, void*, uint32_t);
void* FUN_141195790(void*);

void FUN_1411908c0(void* object)
{
    FUN_1411908f0(FUN_141195790(object), object, 8);
}
}   // namespace f4m_1411908c0

// @f4 0x1411908f0
namespace f4m_1411908f0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
	char pad14[0x4];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Elem2_0
{
	Arg1* p0;
};



void FUN_1411908f0(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->u18 + (unsigned int)auiArg2;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	apArg1->u10 = (v0 + 3) & 0xfffffffc;
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, apThis->k0.capacity, 8);
	Elem2_0* v3;
	v3 = (Elem2_0*)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)((Elem2_0*)apThis->k0.data);
	Elem2_0* v2 = (Elem2_0*)&v1[(unsigned __int64)((unsigned int)r0)];
	if (v2)
	{
	v2->p0 = apArg1;
	}
	v3 = (Elem2_0*)v1;
	}
	apThis->u18 = apThis->u18 + ((((v0 + 3) & 0xfffffffc) - v0) + 8);
}
}   // namespace f4m_1411908f0

// @f4 0x141190980
namespace f4m_141190980 {
void FUN_1411909c0(void* apThis);

void* FUN_141190980(void* apThis)
{
	FUN_1411909c0(apThis);
	return apThis;
}
}   // namespace f4m_141190980

// @f4 0x1411909a0
namespace f4m_1411909a0 {
void FUN_141190ab0(void* apThis);

void* FUN_1411909a0(void* apThis)
{
	FUN_141190ab0(apThis);
	return apThis;
}
}   // namespace f4m_1411909a0

// @f4 0x1411909c0
namespace f4m_1411909c0 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d74b48;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1411909c0(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d74b48;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_1411909c0

// @f4 0x141190bb0
namespace f4m_141190bb0 {
struct CombatBehaviorStack;

void FUN_14086c050(CombatBehaviorStack* stack, uint32_t size);

// Four running maxima, starting at the lowest float.
struct MaxValues
{
    float values[4];

    MaxValues()
    {
        values[0] = -FLT_MAX;
        values[1] = -FLT_MAX;
        values[2] = -FLT_MAX;
        values[3] = -FLT_MAX;
    }
};

// Where a value lives on the stack.
struct StackRef
{
    CombatBehaviorStack* stack;
    uint32_t offset;

    StackRef(CombatBehaviorStack* stack, uint32_t offset) : stack(stack), offset(offset) {}
};

// Byte stack the behavior tree keeps its values on.
struct CombatBehaviorStack
{
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t top;       // 0x0c

    StackRef FUN_141190bb0();
};

// Pushes a fresh set of maxima and returns where it lives.
StackRef CombatBehaviorStack::FUN_141190bb0()
{
    uint32_t newTop = top + sizeof(MaxValues);
    FUN_14086c050(this, newTop);
    uint32_t offset = top;
    StackRef ref(this, offset);
    top = newTop;
    new (data + offset) MaxValues();
    return ref;
}
}   // namespace f4m_141190bb0

// @f4 0x141190c20
namespace f4m_141190c20 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1410c5060(uint64_t, float);

extern float DAT_142c5fdb0;

uint64_t FUN_141190c20(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 16));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 16);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    const float value8 = DAT_142c5fdb0;
    FUN_1410c5060((static_cast<uint64_t>(value3) + value7), value8);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_141190c20

// @f4 0x141190c90
namespace f4m_141190c90 {
// Appends a 16-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and constructs it in place from the getter's current value (the getter's function applied to its
// argument's FUN_1410c97a0 result; FUN_1410c5060 initialises the record from it) with both limits at the lowest
// float. Real names unknown.

struct GetterArgument141190c90
{
    void* FUN_1410c97a0() const;
};

struct Getter141190c90
{
    float operator()() const { return function(argument.FUN_1410c97a0()); }

    float (*function)(void* object);   // 00
    GetterArgument141190c90 argument;  // 08
};

struct Record141190c90
{
    void Init(const Getter141190c90& getter)
    {
        FUN_1410c5060(getter());
        lower = -3.402823466e+38f;
        upper = -3.402823466e+38f;
    }

    void FUN_1410c5060(float value);

    void* unk00;   // 00
    float lower;   // 08
    float upper;   // 0c
};

struct ByteBuffer141190c90;

struct RecordRef141190c90
{
    ByteBuffer141190c90* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer141190c90
{
    RecordRef141190c90 Append(const Getter141190c90& getter);
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef141190c90 ByteBuffer141190c90::Append(const Getter141190c90& getter)
{
    uint32_t newSize = size + sizeof(Record141190c90);
    FUN_14086c050(newSize);
    uint32_t offset = size;
    size = newSize;
    RecordRef141190c90 ref;
    ref.buffer = this;
    ref.offset = offset;
    Record141190c90* record = (Record141190c90*)(data + offset);
    if (record)
        record->Init(getter);
    return ref;
}
}   // namespace f4m_141190c90

// @f4 0x141190d10
namespace f4m_141190d10 {
// A 16-byte record: a pointer, then two floats that start at the lowest float.
struct RangeRecord
{
	void* unk00;
	float unk08;
	float unk0C;

	RangeRecord() : unk00(0), unk08(-3.402823466e+38F), unk0C(-3.402823466e+38F) {}
};

struct RecordBuffer;

// Where a record lies in a buffer: the buffer and the byte offset.
struct RecordHandle
{
	RecordBuffer* buffer;
	uint32_t offset;
};

// A growable byte buffer.
struct RecordBuffer
{
	char* data;      // 00
	uint32_t unk08;
	uint32_t size;   // 0C

	RecordHandle FUN_141190d10();
};

void FUN_14086c050(RecordBuffer* a_buffer, uint32_t a_size);

// Adds a record at the end of the buffer (grown first) and returns where it lies.
RecordHandle RecordBuffer::FUN_141190d10()
{
	uint32_t newSize = size + sizeof(RangeRecord);
	FUN_14086c050(this, newSize);
	RecordHandle handle;
	handle.buffer = this;
	handle.offset = size;
	size = newSize;
	new (data + handle.offset) RangeRecord();
	return handle;
}
}   // namespace f4m_141190d10

// @f4 0x141190d70
namespace f4m_141190d70 {
struct CommandBuffer;
void FUN_14086c050(CommandBuffer* buffer, uint32_t required);

struct CommandReference
{
    void* object;

    CommandReference() : object(0) {}
};

struct CommandOffset
{
    CommandBuffer* buffer;
    uint32_t offset;

    CommandOffset(CommandBuffer* owner, uint32_t start) : buffer(owner), offset(start) {}
};

struct CommandBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;

    CommandOffset FUN_141190d70();
};

CommandOffset CommandBuffer::FUN_141190d70()
{
    const uint32_t newSize = used + sizeof(CommandReference);
    FUN_14086c050(this, newSize);
    const uint32_t offset = used;
    CommandOffset command(this, offset);
    const size_t start = offset;
    used = newSize;
    new (data + start) CommandReference();
    return command;
}
}   // namespace f4m_141190d70

// @f4 0x141190dc0
namespace f4m_141190dc0 {
struct BufferEntry
{
    void* unk00;
    uint64_t unk08;

    BufferEntry() : unk00(0) {}
};

struct ByteBuffer;

struct BufferRef
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void FUN_14086c050(uint32_t required);
    BufferRef FUN_141190dc0();
};

// Appends an empty entry to the buffer and returns its location.
BufferRef ByteBuffer::FUN_141190dc0()
{
    uint32_t newSize = size + static_cast<uint32_t>(sizeof(BufferEntry));
    FUN_14086c050(newSize);
    BufferRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) BufferEntry();
    return ref;
}
}   // namespace f4m_141190dc0

// @f4 0x141190e10
namespace f4m_141190e10 {
// Appends a 16-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (FUN_1410c6a10, skipped for a null address
// like a placement new). Real names unknown.

struct Source141190e10;

struct Record141190e10
{
    void FUN_1410c6a10(Source141190e10* source, uint32_t value);   // constructor

    char data[0x10];
};

struct ByteBuffer141190e10;

struct RecordRef141190e10
{
    ByteBuffer141190e10* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer141190e10
{
    RecordRef141190e10 Append(Source141190e10* source, const uint32_t& value);
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef141190e10 ByteBuffer141190e10::Append(Source141190e10* source, const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record141190e10);
    FUN_14086c050(newSize);
    RecordRef141190e10 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record141190e10* record = (Record141190e10*)(data + ref.offset);
    if (record)
        record->FUN_1410c6a10(source, value);
    return ref;
}
}   // namespace f4m_141190e10

// @f4 0x141190e80
namespace f4m_141190e80 {
uint64_t FUN_141195790();
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_141192a40(uint64_t);

uint64_t FUN_141190e80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141195790();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    FUN_141192a40((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    return arg2;
}
}   // namespace f4m_141190e80

// @f4 0x141190ef0
namespace f4m_141190ef0 {
struct RecordBuffer;

// Where a record lies in a buffer: the buffer and the byte offset.
struct RecordHandle
{
	RecordBuffer* buffer;
	uint32_t offset;
};

// A growable byte buffer.
struct RecordBuffer
{
	char* data;      // 00
	uint32_t unk08;
	uint32_t size;   // 0C

	RecordHandle FUN_141190d10();
};

void FUN_14086c050(RecordBuffer* a_buffer, uint32_t a_size);

// A 32-byte record: a pointer and two floats that start at the lowest float, then two words the constructor leaves.
struct WideRangeRecord
{
	void* unk00;
	float unk08;
	float unk0C;
	uint64_t unk10;
	uint64_t unk18;

	WideRangeRecord() : unk00(0), unk08(-3.402823466e+38F), unk0C(-3.402823466e+38F) {}
};

// The buffer as this routine uses it: the shared RecordBuffer with the routine that adds a 32-byte record.
struct RecordBuffer_141190ef0 : RecordBuffer
{
	RecordHandle FUN_141190ef0();
};

// Adds a 32-byte record at the end of the buffer (grown first) and returns where it lies.
RecordHandle RecordBuffer_141190ef0::FUN_141190ef0()
{
	uint32_t newSize = size + sizeof(WideRangeRecord);
	FUN_14086c050(this, newSize);
	RecordHandle handle;
	handle.buffer = this;
	handle.offset = size;
	size = newSize;
	new (data + handle.offset) WideRangeRecord();
	return handle;
}
}   // namespace f4m_141190ef0

// @f4 0x141190f50
namespace f4m_141190f50 {
struct Elem8_141190f50 { uint64_t unk00_64; };

struct Iter_141190f50 {
    void* arr;
    uint32_t off;
    Iter_141190f50(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_141190f50 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_141190f50 FUN_141190f50();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_141190f50 Arr_141190f50::FUN_141190f50() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_141190f50 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_141190f50* p = reinterpret_cast<Elem8_141190f50*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_141190f50

// @f4 0x141190fa0
namespace f4m_141190fa0 {
// src: PC_PDB_2019 0x141190fa0

class NiPoint3 {
public:
	float x;
	float y;
	float z;
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key); the layout is the one of the matched 0x14124fd50
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char inlineData[N];
	} data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex)
	{
		T* pData = Allocator::local ? reinterpret_cast<T*>(Allocator::data.inlineData) : static_cast<T*>(Allocator::data.heap);
		return pData[aiIndex];
	}
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

namespace TupleUtils {
	template <class T1, class T2>
	struct SecondObjectSortingFunctor {
		int operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const
		{
			if (arLeft.second <= arRight.second)
				return 0;
			return 1;
		}
	};
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80> >(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80> >&, const TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>&, unsigned int, unsigned int);
}   // namespace f4m_141190fa0
