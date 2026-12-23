// src/f4staging/f4blk_1400a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1400aa190
namespace f4m_1400aa190 {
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
	unsigned char u12;
	char pad13[0x5];
	Member18_Object k18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	unsigned short u40;
};

extern void* DAT_142c52788[];
void FUN_141b426a0(void*);

Object* FUN_1400aa190(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	apThis->u12 = 0x99;
	apThis->pVtable = DAT_142c52788;
	apThis->u8 = 0;
	apThis->u10 = 0;
	FUN_141b426a0(&apThis->k18);
	apThis->u20 = auiArg1;
	apThis->u28 = auiArg2;
	apThis->u30 = (unsigned int)auiArg3;
	apThis->u38 = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_1400aa190

// @f4 0x1400aa210
namespace f4m_1400aa210 {
// ExtraTextDisplayData (src: RTTI — ??_7ExtraTextDisplayData@@6B@ and
// ??_R0?AVExtraTextDisplayData@@@8 in the executable's symbol map).
struct ExtraTextDisplayData {
    ExtraTextDisplayData();

    virtual void vfunc0() = 0;      // 0x00 — vtable pointer via virtual slot

    void*  field_08;                // 0x08
    uint16_t field_10;              // 0x10
    uint8_t  field_12;              // 0x12
    void*  ref_18;                  // 0x18 — initialised through the helper below

    void*  field_20;                // 0x20
    void*  field_28;                // 0x28
    int32_t field_30;               // 0x30
    void*  field_38;                // 0x38
    uint16_t field_40;              // 0x40
};

// Lazily-built static string attached to the object (src: disassembly of the callee).
extern "C" void FUN_141b426a0(void* p);

ExtraTextDisplayData::ExtraTextDisplayData()
{
    field_08 = nullptr;
    field_10 = 0;
    field_12 = 0x99;
    FUN_141b426a0(&ref_18);
    field_20 = nullptr;
    field_28 = nullptr;
    field_30 = -1;
    field_38 = nullptr;
    field_40 = 0;
}
}   // namespace f4m_1400aa210

// @f4 0x1400aa320
namespace f4m_1400aa320 {
struct WaterCurrentZone;
struct WaterCurrentEntry;

struct Position
{
    float x;
    float y;
    float z;
};

struct ExtraData
{
    const void* vtable;
    ExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

extern const WaterCurrentEntry DAT_1436d13e8;

struct WaterCurrentTable
{
    uint32_t tableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    const WaterCurrentEntry* chainEnd;
    void* allocator;
    WaterCurrentEntry* buckets;

    void Initialize()
    {
        capacity = 0;
        freeCount = 0;
        freeSearchIndex = 0;
        buckets = 0;
        chainEnd = &DAT_1436d13e8;
    }
};

struct ExtraWaterCurrentZoneData : ExtraData
{
    uintptr_t zoneData18;
    WaterCurrentTable currents;
    WaterCurrentEntry* lastEntry;
    WaterCurrentZone* zone;
    Position minimum;
    Position maximum;
};

extern const void* DAT_142c528a8[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

ExtraWaterCurrentZoneData* FUN_1400aa320(ExtraWaterCurrentZoneData* extra)
{
    extra->type = 0xab;
    extra->vtable = DAT_142c528a8;
    extra->next = 0;
    extra->linkFlags = 0;
    extra->currents.Initialize();
    extra->lastEntry = 0;
    extra->zone = 0;

    extra->minimum.x = DAT_145c08da0;
    extra->minimum.y = DAT_145c08da4;
    extra->minimum.z = DAT_145c08da8;
    extra->maximum.x = DAT_145c08da0;
    extra->maximum.y = DAT_145c08da4;
    extra->maximum.z = DAT_145c08da8;
    return extra;
}
}   // namespace f4m_1400aa320

// @f4 0x1400aa3b0
namespace f4m_1400aa3b0 {
struct S { void* a; void* b; S() : a(0), b(0) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraWaterLightRefs : BSExtraData { S s; ExtraWaterLightRefs(); virtual ~ExtraWaterLightRefs(); };
ExtraWaterLightRefs::ExtraWaterLightRefs() : BSExtraData(0x80) {}
}   // namespace f4m_1400aa3b0

// @f4 0x1400aa3e0
namespace f4m_1400aa3e0 {
// A pointer at +0x0 and an 8-bit value at +0x8.
struct PointerAndByte_1400aa3e0
{
	void* m_pointer;       // 00
	unsigned char m_byte;  // 08

	PointerAndByte_1400aa3e0* FUN_1400aa3e0(void* a_pointer, unsigned char a_byte);
};

// Sets both and returns the object.
PointerAndByte_1400aa3e0* PointerAndByte_1400aa3e0::FUN_1400aa3e0(void* a_pointer, unsigned char a_byte)
{
	m_pointer = a_pointer;
	m_byte = a_byte;
	return this;
}
}   // namespace f4m_1400aa3e0

// @f4 0x1400aa3f0
namespace f4m_1400aa3f0 {
// Returns the object it is given unchanged.
void* FUN_1400aa3f0(void* object)
{
    return object;
}
}   // namespace f4m_1400aa3f0

// @f4 0x1400aa400
namespace f4m_1400aa400 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_1400aa400

// @f4 0x1400aa410
namespace f4m_1400aa410 {
struct Integer {
    int value;
};

Integer* FUN_1400aa410(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1400aa410

// @f4 0x1400aa420
namespace f4m_1400aa420 {
void* FUN_1400aa420(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1400aa420

// @f4 0x1400aa430
namespace f4m_1400aa430 {
struct DispatchObject1400aa430 { const void* dispatch; };
extern const char DAT_142c51f78[];

DispatchObject1400aa430* FUN_1400aa430(DispatchObject1400aa430* self)
{
    self->dispatch = DAT_142c51f78;
    return self;
}
}   // namespace f4m_1400aa430

// @f4 0x1400aa440
namespace f4m_1400aa440 {
namespace TESObjectREFRDef {

// Interface of the functors applied to linked references.  src: RTTI
class ILinkedReferenceFunctor {
public:
    ILinkedReferenceFunctor();

    virtual void Unknown0() = 0;
};

// src: RTTI (the vtable this constructor installs)
ILinkedReferenceFunctor::ILinkedReferenceFunctor()
{
}

}
}   // namespace f4m_1400aa440

// @f4 0x1400aa450
namespace f4m_1400aa450 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1400aa450(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1400aa450

// @f4 0x1400aa460
namespace f4m_1400aa460 {
struct Pair16 {
    uint64_t a;
    uint64_t b;
};

Pair16* FUN_1400aa460(Pair16* self, const Pair16* src)
{
    self->a = src->a;
    self->b = src->b;
    return self;
}
}   // namespace f4m_1400aa460

// @f4 0x1400aa480
namespace f4m_1400aa480 {
struct Pair12 {
    uint64_t a;
    uint32_t b;
};

Pair12* FUN_1400aa480(Pair12* self, const Pair12* src)
{
    self->a = src->a;
    self->b = src->b;
    return self;
}
}   // namespace f4m_1400aa480

// @f4 0x1400aa490
namespace f4m_1400aa490 {
// src: REASONED initializes a value field and copies a dword from the caller-provided source.
uint8_t* InitializeValueAt0AndDwordAt8(uint8_t* fields, uint64_t value, const uint32_t* source) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = source[0];
    return fields;
}
}   // namespace f4m_1400aa490

// @f4 0x1400aa4a0
namespace f4m_1400aa4a0 {
extern "C" char DAT_142c52c80;

struct LinkedRefFinderCtor {
    void* vtable;
    void* unk08;
    void* unk10;

    LinkedRefFinderCtor* FUN_1400aa4a0(void* p);
};

LinkedRefFinderCtor* LinkedRefFinderCtor::FUN_1400aa4a0(void* p)
{
    vtable = &DAT_142c52c80;
    unk08 = 0;
    unk10 = p;
    return this;
}
}   // namespace f4m_1400aa4a0

// @f4 0x1400aa4c0
namespace f4m_1400aa4c0 {
struct Data {
  uint64_t first;
  uint16_t second;
};

Data *FUN_1400aa4c0(Data *destination, const Data *source) {
  destination->first = source->first;
  destination->second = source->second;
  return destination;
}
}   // namespace f4m_1400aa4c0

// @f4 0x1400aa4e0
namespace f4m_1400aa4e0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint16_t*>(fields + 8) = 0;
    return fields;
}
}   // namespace f4m_1400aa4e0

// @f4 0x1400aa4f0
namespace f4m_1400aa4f0 {
struct FourFloats {
    float a;
    float b;
    float c;
    float d;
};

FourFloats* FUN_1400aa4f0(FourFloats* self, float a, float b, float c, float d)
{
    self->a = a;
    self->b = b;
    self->c = c;
    self->d = d;
    return self;
}
}   // namespace f4m_1400aa4f0

// @f4 0x1400aa510
namespace f4m_1400aa510 {
// src: RTTI vtable ??_7NonActorMagicCaster@@6B@
class NonActorMagicCaster { public: virtual void f() {} };
extern void FUN_1400c4b50(void*);
extern char DAT_142c52b88[];
void* FUN_1400aa510(uint8_t* self)
{
    FUN_1400c4b50(self);
    ((NonActorMagicCaster*)self)->NonActorMagicCaster::NonActorMagicCaster();
    *(void**)(self + 0x18) = DAT_142c52b88;
    *(uint64_t*)(self + 0x60) = 0;
    *(uint32_t*)(self + 0x68) = 0;
    return self;
}
}   // namespace f4m_1400aa510

// @f4 0x1400aa6f0
namespace f4m_1400aa6f0 {
void FUN_1400b48f0(void*, int, int);

void FUN_1400aa6f0(void* apArg1)
{
    FUN_1400b48f0(apArg1, 0, 0);
}
}   // namespace f4m_1400aa6f0

// @f4 0x1400aa700
namespace f4m_1400aa700 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    void* value;
    ListNode* next;

    void FUN_1400aa700();
};

void ListNode::FUN_1400aa700()
{
    while (next)
    {
        ListNode* successor = next->next;
        next->next = 0;
        ListNode* node = next;
        if (node)
        {
            node->FUN_1400aa700();
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
        next = successor;
    }
    value = 0;
}
}   // namespace f4m_1400aa700

// @f4 0x1400aa7a0
namespace f4m_1400aa7a0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1400aa7a0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1400aa7a0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1400aa7a0

// @f4 0x1400aa840
namespace f4m_1400aa840 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct PointerList
{
    void* value;
    PointerList* next;

    void FUN_1400aa840();
};

inline void ReleaseListNode(void* node)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
}

void PointerList::FUN_1400aa840()
{
    while (next)
    {
        PointerList* remaining = next->next;
        next->next = 0;
        PointerList* detached = next;
        if (detached)
        {
            detached->FUN_1400aa840();
            ReleaseListNode(detached);
        }
        next = remaining;
    }
    value = 0;
}
}   // namespace f4m_1400aa840

// @f4 0x1400aa8e0
namespace f4m_1400aa8e0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1400aa8e0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1400aa8e0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1400aa8e0

// @f4 0x1400aa980
namespace f4m_1400aa980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct List {
    int count;
    uint8_t pad4[0x4];
    List* head;
};

void FUN_1400aa980(List* list)
{
    if (list->head != nullptr)
    {
        do
        {
            List* next = list->head->head;
            list->head->head = nullptr;
            List* obj = list->head;
            if (obj)
            {
                FUN_1400aa980(obj);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, obj, 0);
            }
            list->head = next;
        } while (list->head != nullptr);
    }
    list->count = 0;
}
}   // namespace f4m_1400aa980

// @f4 0x1400aaa20
namespace f4m_1400aaa20 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aaa20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FloatArray::FUN_1400aaa20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aaa20

// @f4 0x1400aaa60
namespace f4m_1400aaa60 {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aaa60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_DeletedItemInfoPtrArray::FUN_1400aaa60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aaa60

// @f4 0x1400aaaa0
namespace f4m_1400aaaa0 {
struct BGSLocationRefType;  // BGSLocationRefType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aaaa0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLocationRefTypePtrArray::FUN_1400aaaa0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aaaa0

// @f4 0x1400aaae0
namespace f4m_1400aaae0 {
struct DECAL_CREATION_DATA;  // DECAL_CREATION_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator>
struct DECAL_CREATION_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aaae0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DECAL_CREATION_DATAPtrArray::FUN_1400aaae0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aaae0

// @f4 0x1400aab20
namespace f4m_1400aab20 {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aab20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiAVObjectPtrArray::FUN_1400aab20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aab20

// @f4 0x1400aab60
namespace f4m_1400aab60 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aab60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PowerUtils_PowerGridPtrArray::FUN_1400aab60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aab60

// @f4 0x1400aaba0
namespace f4m_1400aaba0 {
struct TESForm;  // TESForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aaba0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFormPtrArray::FUN_1400aaba0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aaba0

// @f4 0x1400aabe0
namespace f4m_1400aabe0 {
struct BGSKeyword;  // BGSKeyword
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aabe0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSKeywordPtrArray::FUN_1400aabe0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aabe0

// @f4 0x1400aac20
namespace f4m_1400aac20 {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aac20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSKeywordBoolArray::FUN_1400aac20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aac20

// @f4 0x1400aac60
namespace f4m_1400aac60 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_1400aac60(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1400aac60

// @f4 0x1400aacd0
namespace f4m_1400aacd0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_1400aacd0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_1400aacd0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1400aacd0

// @f4 0x1400aad10
namespace f4m_1400aad10 {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aad10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ExtraPowerLinks_ElementArray::FUN_1400aad10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aad10

// @f4 0x1400aad50
namespace f4m_1400aad50 {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aad50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ExtraFollower_FollowerInfoArray::FUN_1400aad50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aad50

// @f4 0x1400aad90
namespace f4m_1400aad90 {
struct ReferencePtr;

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heap;
        uint64_t inlineValue;
    };
    uint32_t count;
};

struct ReferenceGroup
{
    uint64_t groupKey;
    InlineArrayStorage keys;
    InlineArrayStorage values;
    InlineArrayStorage references;
    uint64_t groupFlags;
    ReferencePtr* owner;
    uint64_t groupState60;
    uint64_t groupState68;
};

struct ReferenceGroupStorage
{
    uint32_t capacityAndFlags;
    union
    {
        ReferenceGroup* heap;
        ReferenceGroup inlineGroup;
    };

    ReferenceGroup* Data()
    {
        return (capacityAndFlags & 0x80000000u) ? &inlineGroup : heap;
    }
};

struct ReferenceGroups
{
    ReferenceGroupStorage storage;
    uint32_t count;

    void FUN_1400aad90();
};

void FUN_1400b2a20(ReferenceGroups* groups, uint32_t first, uint32_t count);
void FUN_141b11be0(ReferenceGroupStorage* storage);
void FUN_141b10fc0(uint32_t* count);

void ReferenceGroups::FUN_1400aad90()
{
    if (storage.Data())
    {
        FUN_1400b2a20(this, 0, count);
        FUN_141b11be0(&storage);
        count = 0;
    }
    return FUN_141b10fc0(&count);
}
}   // namespace f4m_1400aad90

// @f4 0x1400aade0
namespace f4m_1400aade0 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { uint32_t flags; char pad04[4]; void* field08; uint32_t field10; };
void FUN_1400aade0(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        FUN_141b11be0(self);
        self->field10 = 0;
    }
    return FUN_141b10fc0(&self->field10);
}
}   // namespace f4m_1400aade0

// @f4 0x1400aae20
namespace f4m_1400aae20 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

void FUN_1400aae20(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_1400aae20

// @f4 0x1400aaea0
namespace f4m_1400aaea0 {
extern void FUN_141b41e60(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1400aaea0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(data);
                data += 8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1400aaea0

// @f4 0x1400aaf10
namespace f4m_1400aaf10 {
struct RefBase_1400aaf10 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1400aaf10 { RefBase_1400aaf10* obj; uint64_t unk08; uint64_t unk10; };

struct ScrapArr_1400aaf10 {
    Elem_1400aaf10* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1400aaf10();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1400aaf10::FUN_1400aaf10() {
    Elem_1400aaf10* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1400aaf10

// @f4 0x1400aaf80
namespace f4m_1400aaf80 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400aaf80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BoolArray::FUN_1400aaf80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400aaf80
