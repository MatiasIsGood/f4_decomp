// src/f4staging/f4blk_140d20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140d21240
namespace f4m_140d21240 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d21240(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d21240

// @f4 0x140d212c0
namespace f4m_140d212c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d212c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d212c0

// @f4 0x140d21350
namespace f4m_140d21350 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d21350 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d21350 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d21350* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140d21350* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d21350(void* context, Entry140d21350** item)
{
    EntryManager140d21350* manager = DAT_1438ccfd0;
    Entry140d21350* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d21350

// @f4 0x140d213a0
namespace f4m_140d213a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d213a0(ManagedObject* const& object)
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
}   // namespace f4m_140d213a0

// @f4 0x140d21420
namespace f4m_140d21420 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d21420(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d21420

// @f4 0x140d21440
namespace f4m_140d21440 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d21440(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d21440

// @f4 0x140d214a0
namespace f4m_140d214a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140d214a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d214a0

// @f4 0x140d214f0
namespace f4m_140d214f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140d214f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d214f0

// @f4 0x140d21540
namespace f4m_140d21540 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent>*, BSTEventSink<BeamProjectileImpactEvent>*>: tells whether two items are the same.
struct BSTEventSinkBeamProjectileImpactEventEqualFunctor {
    bool operator()(const BSTEventSinkBeamProjectileImpactEvent* a, const BSTEventSinkBeamProjectileImpactEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBeamProjectileImpactEventPtrArray& array, BSTEventSinkBeamProjectileImpactEvent*& key, BSTEventSinkBeamProjectileImpactEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBeamProjectileImpactEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d21540

// @f4 0x140d215a0
namespace f4m_140d215a0 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBeamProjectileImpactEventPtrArray& array, BSTEventSinkBeamProjectileImpactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBeamProjectileImpactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d215a0

// @f4 0x140d21600
namespace f4m_140d21600 {
// src: RTTI
class Projectile : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a Projectile; returns whether the read worked.
bool FUN_140d21600(Reader* reader, Projectile** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<Projectile*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140d21600

// @f4 0x140d21660
namespace f4m_140d21660 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR_140d21660
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_14378a948[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int DAT_1438cce04;
extern "C" bool FUN_140d06bc0(void* a_object, int* a_id);
extern "C" TESForm* FUN_140152c90(int a_id);
extern "C" void FUN_140d21bd0(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool FUN_140d21660(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = FUN_140d06bc0(a_object, &id);
    TESObjectREFR_140d21660* ref = (TESObjectREFR_140d21660*)FUN_142936c62(
        FUN_140152c90(id), 0, (const void*)DAT_1436cb140, (const void*)DAT_14378a948, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = DAT_1438cce04;
        return ok;
    }
    int value;
    FUN_140d21bd0(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace f4m_140d21660

// @f4 0x140d21700
namespace f4m_140d21700 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct BSHandleRefObject_140c5e2b0 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct Hazard_140c5e2b0 {
    char pad00[0x20];
    BSHandleRefObject_140c5e2b0 handleRefObject; // 0x20
};

struct BGSSaveGameBuffer_140c5e2b0;

__declspec(noalias) bool FUN_140c69b80(uint32_t* handle, Hazard_140c5e2b0** smartPointer) throw();
void FUN_140d09aa0(BGSSaveGameBuffer_140c5e2b0* buffer, const Hazard_140c5e2b0* form, uint32_t flags) throw();

void FUN_140d21700(BGSSaveGameBuffer_140c5e2b0* buffer, uint32_t* handle, uint32_t flags)
{
    Hazard_140c5e2b0* hazard = 0;
    FUN_140c69b80(handle, &hazard);
    FUN_140d09aa0(buffer, hazard, flags);
    if (hazard)
    {
        BSHandleRefObject_140c5e2b0* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140d21700

// @f4 0x140d217b0
namespace f4m_140d217b0 {
void FUN_140fa9d10(uint8_t kind, void* object);
extern char DAT_142d3afc0[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d3afc0, then registers the object with
// FUN_140fa9d10 under kind 1).
void** FUN_140d217b0(void** object)
{
    object[0] = DAT_142d3afc0;
    FUN_140fa9d10(1, object);
    return object;
}
}   // namespace f4m_140d217b0

// @f4 0x140d21820
namespace f4m_140d21820 {
uint64_t FUN_140fa9d50(uint8_t);
uint64_t FUN_140fa9cb0(uint64_t);

extern unsigned char DAT_142d3afc0[];

uint64_t FUN_140d21820(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3afc0);
    FUN_140fa9d50(1);
    return FUN_140fa9cb0(arg1);
}
}   // namespace f4m_140d21820

// @f4 0x140d21900
namespace f4m_140d21900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BeamProjectileImpactEvent;

// src: RTTI (BSTEventSink<BeamProjectileImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d21900(unsigned int flags);
};

template <>
void* BSTEventSink<BeamProjectileImpactEvent>::FUN_140d21900(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d21900

// @f4 0x140d21950
namespace f4m_140d21950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3afc0[];
extern unsigned char DAT_1438cc980[];
void* FUN_140fa9cb0(void*);
void* FUN_140fa9d50(unsigned char, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140d21950(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3afc0;
    FUN_140fa9d50(1, apArg2);
    FUN_140fa9cb0(apArg1);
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
}   // namespace f4m_140d21950

// @f4 0x140d219c0
namespace f4m_140d219c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d30200[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140d219c0(void** self, uint32_t flags) {
    *self = DAT_142d30200;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d219c0

// @f4 0x140d21a10
namespace f4m_140d21a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d20330(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_140d21a10(void* apArg1, int apArg2)
{
    FUN_140d20330(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140d21a10

// @f4 0x140d21a70
namespace f4m_140d21a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140fa9cb0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d21a70(void* apArg1, int apArg2)
{
    FUN_140fa9cb0(apArg1, apArg2);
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
}   // namespace f4m_140d21a70

// @f4 0x140d21ad0
namespace f4m_140d21ad0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140d21ad0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d21ad0

// @f4 0x140d21b30
namespace f4m_140d21b30 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBeamProjectileImpactEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBeamProjectileImpactEvent*));
}
}   // namespace f4m_140d21b30

// @f4 0x140d21b70
namespace f4m_140d21b70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_140d20130(void*, void*);
void* FUN_141b0efd0(void*, int, int, bool);
void FUN_141b0f450(void*, void*);

void FUN_140d21b70(void*, void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 1648, 16, true);
    if (result != 0) {
        FUN_140d20130(result, object);
    }
}
}   // namespace f4m_140d21b70

// @f4 0x140d21bd0
namespace f4m_140d21bd0 {
struct VolU32_140d21bd0 {
    volatile uint32_t v;
};

struct HandleEntry_140d21bd0 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_140d21bd0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_140d21bd0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_140d21bd0 kRefObj;
};

struct BSPointerHandle_140d21bd0 {
    uint32_t uiHandle;
    BSPointerHandle_140d21bd0() : uiHandle(0) {}
    BSPointerHandle_140d21bd0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_140d21bd0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_140d21bd0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_140d21bd0 FUN_1438cd020;
extern uint32_t FUN_1438cd024;
extern uint8_t FUN_1438cd028[];
extern HandleEntry_140d21bd0 FUN_1438cd030[];
extern BSPointerHandle_140d21bd0 FUN_1438cce04;
void __fastcall FUN_141b109b0(void* lock);
void __fastcall FUN_141b10c00(void* lock);
void __fastcall FUN_14000a360(void** dst, BSHandleRefObject_140d21bd0* obj);
}

__forceinline BSPointerHandle_140d21bd0 GetHandle_140d21bd0(Object_140d21bd0* apObject) {
    BSPointerHandle_140d21bd0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = FUN_1438cd030[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140d21bd0
BSPointerHandle_140d21bd0 __fastcall CreateHandle_140d21bd0(Object_140d21bd0* apObject) {
    BSPointerHandle_140d21bd0 outHandle;
    if (apObject) {
        outHandle = GetHandle_140d21bd0(apObject);
        if (outHandle == FUN_1438cce04) {
            FUN_141b109b0(FUN_1438cd028);

            outHandle = GetHandle_140d21bd0(apObject);
            if (outHandle == FUN_1438cce04) {
                if (FUN_1438cd020.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_140d21bd0& entry = FUN_1438cd030[FUN_1438cd020.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = FUN_1438cd020.v | age;
                    FUN_14000a360(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(FUN_1438cd020.v);
                    uint32_t nextFree = FUN_1438cd030[FUN_1438cd020.v].GetNextFree();
                    if (nextFree == FUN_1438cd020.v) {
                        FUN_1438cd020.v = 0xFFFFFFFFu;
                        FUN_1438cd024 = 0xFFFFFFFFu;
                    } else {
                        FUN_1438cd020.v = nextFree;
                    }
                }
            }

            FUN_141b10c00(FUN_1438cd028);
        }
    }
    return outHandle;
}
}   // namespace f4m_140d21bd0

// @f4 0x140d21dc0
namespace f4m_140d21dc0 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_140d21bd0(void* self);

struct Param_140d21dc0 {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" uint32_t* FUN_140d21dc0(uint32_t* self, Param_140d21dc0* param)
{
    if (param != nullptr && (param->unk28 & 0x3FF) == 0) {
        *self = DAT_1438cce04;
        return self;
    }
    FUN_140d21bd0(self);
    return self;
}
}   // namespace f4m_140d21dc0
