// src/f4staging/f4blk_140c50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140c5e080
namespace f4m_140c5e080 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_140c5e600(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_140c5e080(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_140c5e600(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140c5e080

// @f4 0x140c5e120
namespace f4m_140c5e120 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class TableVisitor;

// src: reasoned name. A table walked under the manager's spin lock.
class GuardedTable {
public:
    // Visits each entry. The game keeps no unwind state across this call, so it is declared as not throwing.
    void FUN_140c5e080(TableVisitor& visitor) throw();
};

// src: reasoned name. A manager with a spin lock at +0x630 that guards the table at +0x7f8.
class GuardedTableOwner {
public:
    void FUN_140c5e120(TableVisitor& visitor);

    char unk000[0x630];
    BSSpinLock lock;  // 630
    char unk638[0x7f8 - 0x638];
    GuardedTable table;  // 7f8
};

// Visits the table while holding the spin lock.
void GuardedTableOwner::FUN_140c5e120(TableVisitor& visitor)
{
    BSAutoSpinLock locker(&lock);
    table.FUN_140c5e080(visitor);
}
}   // namespace f4m_140c5e120

// @f4 0x140c5e1b0
namespace f4m_140c5e1b0 {
class Hazard : public TESForm
{
public:
	virtual ~Hazard();
};

bool FUN_140d06bc0(void* a_stream, uint32_t* a_formID);
TESForm* FUN_140152c90(uint32_t a_formID);

bool FUN_140c5e1b0(void* a_stream, Hazard** a_spell)
{
	uint32_t formID = 0;
	bool result = FUN_140d06bc0(a_stream, &formID);
	*a_spell = dynamic_cast<Hazard*>(FUN_140152c90(formID));
	return result;
}
}   // namespace f4m_140c5e1b0

// @f4 0x140c5e210
namespace f4m_140c5e210 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR_140c5e210
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_143786d68[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int DAT_1438cce04;
extern "C" bool FUN_140d06bc0(void* a_object, int* a_id);
extern "C" TESForm* FUN_140152c90(int a_id);
extern "C" void FUN_140c5ee30(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool FUN_140c5e210(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = FUN_140d06bc0(a_object, &id);
    TESObjectREFR_140c5e210* ref = (TESObjectREFR_140c5e210*)FUN_142936c62(
        FUN_140152c90(id), 0, (const void*)DAT_1436cb140, (const void*)DAT_143786d68, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = DAT_1438cce04;
        return ok;
    }
    int value;
    FUN_140c5ee30(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace f4m_140c5e210

// @f4 0x140c5e2b0
namespace f4m_140c5e2b0 {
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

__declspec(noalias) bool FUN_140c5f0e0(uint32_t* handle, Hazard_140c5e2b0** smartPointer) throw();
void FUN_140d09aa0(BGSSaveGameBuffer_140c5e2b0* buffer, const Hazard_140c5e2b0* form, uint32_t flags) throw();

void FUN_140c5e2b0(BGSSaveGameBuffer_140c5e2b0* buffer, uint32_t* handle, uint32_t flags)
{
    Hazard_140c5e2b0* hazard = 0;
    FUN_140c5f0e0(handle, &hazard);
    FUN_140d09aa0(buffer, hazard, flags);
    if (hazard)
    {
        BSHandleRefObject_140c5e2b0* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140c5e2b0

// @f4 0x140c5e360
namespace f4m_140c5e360 {
void FUN_140c5f0e0(void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c5e360(char* arg0, void* arg1)
{
    *reinterpret_cast<char**>(arg0) = 0;
    FUN_140c5f0e0(arg1, arg0);
    return arg0;
}
}   // namespace f4m_140c5e360

// @f4 0x140c5e390
namespace f4m_140c5e390 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c5e390(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c5e390

// @f4 0x140c5e3f0
namespace f4m_140c5e3f0 {
struct ArrayHeap;
struct ArrayCount;
struct ActiveEffect;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();
void FUN_140c4e360(ActiveEffect* effect) throw();

// src: RTTI GuideEffect
extern void* DAT_142d2f468[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// src: reasoned name
struct ActiveEffect {
    void** vtable;
    char unknown008[0x90];
    ActiveEffect() { FUN_140c4e360(this); }
};

// src: RTTI GuideEffect
struct GuideEffectHead : ActiveEffect {
    GuideEffectHead() { vtable = DAT_142d2f468; }
};

// src: RTTI GuideEffect
struct GuideEffect : GuideEffectHead {
    void* target;
    void* path;
    uint32_t step;
    Array points;

    GuideEffect();
};

GuideEffect::GuideEffect()
    : target(0), path(0), step(0)
{
}
}   // namespace f4m_140c5e3f0

// @f4 0x140c5e480
namespace f4m_140c5e480 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140c5e480();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::FUN_140c5e480()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140c5e480

// @f4 0x140c5e4f0
namespace f4m_140c5e4f0 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// An object whose array sits at +0xb0.  src: reasoned name
struct ArrayOwner {
    char unknown000[0xb0];
    HeapArray array;

    void FUN_140c5e4f0();
};

void FUN_140c4e550(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FUN_140c5e4f0()
{
    array.Destroy();
    FUN_140c4e550(this);
}
}   // namespace f4m_140c5e4f0

// @f4 0x140c5e560
namespace f4m_140c5e560 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* FUN_140c5e560(RefObject* rhs);
};

PtrHolder* PtrHolder::FUN_140c5e560(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140c5e560

// @f4 0x140c5e730
namespace f4m_140c5e730 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base) throw();                // BSTArrayBase destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw(); // BSTArrayHeapAllocator destructor

// src: modding community (BSTArray)
struct BSTArray_140c5e730 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// src: RTTI
class GuideEffect
{
public:
    GuideEffect* FUN_140c5e730(uint32_t flags);

    uint8_t            base[0xB0]; // the ActiveEffect part
    BSTArray_140c5e730 targets;    // 0xB0
};

void FUN_140c4e550(GuideEffect* effect) throw(); // ActiveEffect destructor

// Virtual slot 0, the scalar deleting destructor: destroys the target array and the base part, then frees the block
// when asked.
GuideEffect* GuideEffect::FUN_140c5e730(uint32_t flags)
{
    targets.Destroy();
    FUN_140c4e550(this);
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140c5e730

// @f4 0x140c5e7e0
namespace f4m_140c5e7e0 {
// BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleHazardBSUntypedPointerHandle215 {
    BSPointerHandleHazardBSUntypedPointerHandle215(const BSPointerHandleHazardBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSPointerHandleHazardBSUntypedPointerHandle215&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSPointerHandleHazardBSUntypedPointerHandle215Array::Add(BSPointerHandleHazardBSUntypedPointerHandle215&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleHazardBSUntypedPointerHandle215));
    new (&static_cast<BSPointerHandleHazardBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleHazardBSUntypedPointerHandle215(static_cast<BSPointerHandleHazardBSUntypedPointerHandle215&&>(item));
    return index;
}
}   // namespace f4m_140c5e7e0

// @f4 0x140c5e840
namespace f4m_140c5e840 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleHazardBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140c5e840

// @f4 0x140c5e880
namespace f4m_140c5e880 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1459d6fd0;
unsigned __int64 FUN_140c6cc60(unsigned __int64);

unsigned char FUN_140c5e880(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140c6cc60(v0);
	unsigned __int64 v1 = r0;
	if (v1)
	{
	if (v1 == DAT_1459d6fd0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c5e880

// @f4 0x140c5e8b0
namespace f4m_140c5e8b0 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c5e8b0

// @f4 0x140c5ee30
namespace f4m_140c5ee30 {
struct VolU32_140c5ee30 {
    volatile uint32_t v;
};

struct HandleEntry_140c5ee30 {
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

struct BSHandleRefObject_140c5ee30 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_140c5ee30 {
    uint8_t pad00[0x20];
    BSHandleRefObject_140c5ee30 kRefObj;
};

struct BSPointerHandle_140c5ee30 {
    uint32_t uiHandle;
    BSPointerHandle_140c5ee30() : uiHandle(0) {}
    BSPointerHandle_140c5ee30(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_140c5ee30& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_140c5ee30& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_140c5ee30 FUN_1438cd020;
extern uint32_t FUN_1438cd024;
extern uint8_t FUN_1438cd028[];
extern HandleEntry_140c5ee30 FUN_1438cd030[];
extern BSPointerHandle_140c5ee30 FUN_1438cce04;
void __fastcall FUN_141b109b0(void* lock);
void __fastcall FUN_141b10c00(void* lock);
void __fastcall FUN_14000a360(void** dst, BSHandleRefObject_140c5ee30* obj);
}

__forceinline BSPointerHandle_140c5ee30 GetHandle_140c5ee30(Object_140c5ee30* apObject) {
    BSPointerHandle_140c5ee30 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = FUN_1438cd030[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140c5ee30
BSPointerHandle_140c5ee30 __fastcall CreateHandle_140c5ee30(Object_140c5ee30* apObject) {
    BSPointerHandle_140c5ee30 outHandle;
    if (apObject) {
        outHandle = GetHandle_140c5ee30(apObject);
        if (outHandle == FUN_1438cce04) {
            FUN_141b109b0(FUN_1438cd028);

            outHandle = GetHandle_140c5ee30(apObject);
            if (outHandle == FUN_1438cce04) {
                if (FUN_1438cd020.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_140c5ee30& entry = FUN_1438cd030[FUN_1438cd020.v];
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
}   // namespace f4m_140c5ee30
