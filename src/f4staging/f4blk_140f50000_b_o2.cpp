// src/f4staging/f4blk_140f50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140f5b050
namespace f4m_140f5b050 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f5b050(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f5b050

// @f4 0x140f5b070
namespace f4m_140f5b070 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f5b070(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f5b070

// @f4 0x140f5b0c0
namespace f4m_140f5b0c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f5b0c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f5b0c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f5b0c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f5b0c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f5b0c0(void* context, Entry140f5b0c0** item)
{
    EntryManager140f5b0c0* manager = DAT_1438ccfd0;
    Entry140f5b0c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f5b0c0

// @f4 0x140f5b110
namespace f4m_140f5b110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f5b110(ManagedObject* const& object)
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
}   // namespace f4m_140f5b110

// @f4 0x140f5b1f0
namespace f4m_140f5b1f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f5b1f0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f5b1f0

// @f4 0x140f5b230
namespace f4m_140f5b230 {
void FUN_1400115b0(void* apArg1);

int FUN_140f5b230(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f5b230

// @f4 0x140f5b270
namespace f4m_140f5b270 {
struct Form_140f5b270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f5b270
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f5b270** form);

struct Functor_140f5b270
{
    const uint8_t* formType;
    Collector_140f5b270** collector;

    uint32_t operator()(Form_140f5b270** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f5b270(Functor_140f5b270* self, Form_140f5b270** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f5b270

// @f4 0x140f5b2a0
namespace f4m_140f5b2a0 {
void FUN_140f5b7f0(void*, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_140f5b2a0(void* apArg1, int apArg2, int apArg3)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    FUN_140f5b7f0(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_140f5b2a0

// @f4 0x140f5b3a0
namespace f4m_140f5b3a0 {
void FUN_140f5b550(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140f5b3a0(void* apArg1)
{
    FUN_140f5b550(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140f5b3a0

// @f4 0x140f5b3d0
namespace f4m_140f5b3d0 {
struct FUN_140f5b3d0_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct FUN_140f5b3d0_Record {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad;
    uint64_t d;
    uint32_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t i;
    uint32_t j;
    uint32_t k;
    uint8_t l;
    uint8_t m;
    uint8_t pad2[2];
    FUN_140f5b3d0_RefObject* object;
};

// Copy assignment: copies every field and replaces the held reference, releasing the previous object.
FUN_140f5b3d0_Record* FUN_140f5b3d0(FUN_140f5b3d0_Record* record, const FUN_140f5b3d0_Record* other)
{
    record->a = other->a;
    record->b = other->b;
    record->c = other->c;
    record->d = other->d;
    record->e = other->e;
    record->f = other->f;
    record->g = other->g;
    record->h = other->h;
    record->i = other->i;
    record->j = other->j;
    record->k = other->k;
    record->l = other->l;
    record->m = other->m;
    FUN_140f5b3d0_RefObject* previous = record->object;
    FUN_140f5b3d0_RefObject* incoming = other->object;
    if (previous != incoming) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        record->object = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->Destroy();
        }
    }
    return record;
}
}   // namespace f4m_140f5b3d0

// @f4 0x140f5b490
namespace f4m_140f5b490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SpectatorPackage;

void FUN_140f592b0(SpectatorPackage* object);  // SpectatorPackage's destructor

// src: RTTI (slot 0 of SpectatorPackage's vtable, .?AVSpectatorPackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SpectatorPackage* object, unsigned int flags)
{
    FUN_140f592b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f5b490

// @f4 0x140f5b4f0
namespace f4m_140f5b4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f589f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f5b4f0(void* apArg1, int apArg2)
{
    FUN_140f589f0(apArg1, apArg2);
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
}   // namespace f4m_140f5b4f0

// @f4 0x140f5b550
namespace f4m_140f5b550 {
// src: PC_PDB_2019 0x140f5b550
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::Clear(bool abFreeMemory)

extern "C" void FUN_141b111f0(void*) throw();

typedef void (*VFn1)(void*, void*) throw();
typedef void (*VFn0)(void*) throw();

struct NestedObj { void** vft; };

struct CountedObj
{
    void** vft;              // +0x00
    volatile long ref;       // +0x08
    char pad0[0x1c];         // +0x0c .. +0x27
    NestedObj* nested;       // +0x28
};

class SpectatorThreatInfo
{
public:
    char pad[0x38];          // +0x00 .. +0x37
    CountedObj* ptr;         // +0x38

    void release()
    {
        CountedObj* p1 = ptr;
        if (p1)
        {
            NestedObj* n = p1->nested;
            if (n)
            {
                void** vft = n->vft;
                ((VFn1)vft[0x1e8 / 8])(n, p1);
            }
            CountedObj* p2 = ptr;
            if (p2)
            {
                ptr = 0;
                if (_InterlockedDecrement(&p2->ref) == 0)
                {
                    void** vft = p2->vft;
                    ((VFn0)vft[1])(p2);
                }
            }
        }
        CountedObj* p3 = ptr;
        if (p3)
        {
            long r = _InterlockedDecrement(&p3->ref);
            if (r == 0)
            {
                void** vft = p3->vft;
                ((VFn0)vft[1])(p3);
            }
        }
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    SpectatorThreatInfo* data = (SpectatorThreatInfo*)this->data;
    if (data)
    {
        unsigned int count = this->size;
        if (count)
        {
            SpectatorThreatInfo* p = data;
            size_t i = count;
            do {
                p->release();
                ++p;
            } while (--i);
        }
        if (abFreeMemory)
            FUN_141b111f0(this);
        this->size = 0;
    }
}
}   // namespace f4m_140f5b550

// @f4 0x140f5b600
namespace f4m_140f5b600 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern NiPoint3 DAT_145c08da0;
class NiAVObject;
class SpectatorThreatInfo {
    unsigned hSource, hTarget, eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource, bHasTarget;
    NiAVObject* spDebugGeometry;
public:
    SpectatorThreatInfo()
        : hSource(0), hTarget(0), eThreatLevel(0), iLastPerceivedTime(0), fRadius(1.0f),
          LastKnownPosSource(DAT_145c08da0), LastKnownPosTarget(DAT_145c08da0),
          bHasSource(false), bHasTarget(false), spDebugGeometry(0) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};

template<>
// src: PC_PDB_2019 0x140f5b600
void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpectatorThreatInfo* next = static_cast<SpectatorThreatInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SpectatorThreatInfo;
}
}   // namespace f4m_140f5b600

// @f4 0x140f5b7b0
namespace f4m_140f5b7b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140f5b7b0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140f5b7b0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 64);
}
}   // namespace f4m_140f5b7b0

// @f4 0x140f5b7f0
namespace f4m_140f5b7f0 {
extern "C" void* DAT_142c4a948;
extern "C" bool FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void FUN_140f5b600(void* self, uint32_t index, uint32_t count);

struct Array_140f5b7f0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" bool FUN_140f5b7f0(Array_140f5b7f0* self, uint32_t newSize, uint32_t fillCount)
{
    uint32_t maxCount = (newSize > fillCount) ? newSize : fillCount;
    self->size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    bool ok = FUN_141b10d50(&self->size, &functor, maxCount, 0x40);
    if (ok && fillCount != 0) {
        FUN_140f5b600(self, 0, fillCount);
        self->size = fillCount;
    }
    return ok;
}
}   // namespace f4m_140f5b7f0

// @f4 0x140f5b880
namespace f4m_140f5b880 {
struct SpectatorThreatInfo;  // SpectatorThreatInfo

// BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>
struct SpectatorThreatInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpectatorThreatInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(SpectatorThreatInfo) */);
}
}   // namespace f4m_140f5b880

// @f4 0x140f5b8c0
namespace f4m_140f5b8c0 {
extern void FUN_140f5b6a0(void* self, uint32_t index, uint32_t count);

void FUN_140f5b8c0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_140f5b6a0(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x40);
    base->size -= count;
}
}   // namespace f4m_140f5b8c0

// @f4 0x140f5b940
namespace f4m_140f5b940 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140f5b940(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140f5b940(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140f5b940

// @f4 0x140f5b9a0
namespace f4m_140f5b9a0 {
inline bool Release(volatile long* v)
{
    long count = _InterlockedExchangeAdd(v, -1) - 1;
    return count == 0;
}

class Attachment_140f5b9a0
{
public:
    void Detach();      // vtable slot 61 (+0x1e8) - declared as virtual below
};

class Handle_140f5b9a0;

class Attachable_140f5b9a0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Detach(Handle_140f5b9a0* handle);      // 0x1e8
};

class Handle_140f5b9a0;

class Handle_140f5b9a0
{
public:
    virtual ~Handle_140f5b9a0();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;         // 0x08
    char pad0c[0x28 - 0xc];
    Attachable_140f5b9a0* target;   // 0x28
};

struct HandlePtr_140f5b9a0
{
    Handle_140f5b9a0* handle;

    ~HandlePtr_140f5b9a0() throw()
    {
        Handle_140f5b9a0* p = handle;
        if (p && Release(&p->refCount))
            p->DeleteThis();
    }
    HandlePtr_140f5b9a0& operator=(Handle_140f5b9a0* rhs) throw()
    {
        if (handle != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            Handle_140f5b9a0* old = handle;
            handle = rhs;
            if (old && Release(&old->refCount))
                old->DeleteThis();
        }
        return *this;
    }
    void Reset() throw()
    {
        Handle_140f5b9a0* old = handle;
        if (old)
        {
            handle = 0;
            if (Release(&old->refCount))
                old->DeleteThis();
        }
    }
};

struct Slot_140f5b9a0
{
    char pad00[0x38];
    HandlePtr_140f5b9a0 handle;     // 0x38

    ~Slot_140f5b9a0() throw()
    {
        if (handle.handle)
        {
            if (handle.handle->target)
                handle.handle->target->Detach(handle.handle);
            handle = 0;
        }
    }
};

bool FUN_141b10ff0(void* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                   uint32_t itemSize);

class SlotArray_140f5b9a0
{
public:
    bool FUN_140f5b9a0(uint32_t newSize);
    void FUN_140f5b600(uint32_t index, uint32_t count);     // ConstructItems
    void FUN_140f5b6a0(uint32_t index, uint32_t count);     // DestructItems

    Slot_140f5b9a0* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

bool SlotArray_140f5b9a0::FUN_140f5b9a0(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
        {
            Slot_140f5b9a0* item = data;
            uint32_t count = size;
            if (count)
            {
                uint64_t i = count;
                do
                {
                    item->~Slot_140f5b9a0();
                    ++item;
                } while (--i);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t cur = size;
        if (newSize == cur)
        {
            ok = true;
        }
        else if (newSize > capacity)
        {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, newSize, sizeof(Slot_140f5b9a0));
            else
                ok = FUN_141b11070(this, newSize, cur, 0, 0, sizeof(Slot_140f5b9a0));
            if (ok)
                FUN_140f5b600(size, newSize - size);
        }
        else if (newSize < cur)
        {
            FUN_140f5b6a0(newSize, cur - newSize);
        }
        else
        {
            FUN_140f5b600(cur, newSize - cur);
        }
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140f5b9a0

// @f4 0x140f5bb50
namespace f4m_140f5bb50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f5bb50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5bb50

// @f4 0x140f5bba0
namespace f4m_140f5bba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f5bba0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f5bba0

// @f4 0x140f5bbf0
namespace f4m_140f5bbf0 {
struct Object;
struct Owner;
Owner* FUN_140f5c0a0(Object* object);
void FUN_140f5ccb0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140f5bbf0(Object* object)
{
    FUN_140f5ccb0(FUN_140f5c0a0(object), object);
}
}   // namespace f4m_140f5bbf0

// @f4 0x140f5bc20
namespace f4m_140f5bc20 {
struct Object;
struct Owner;
Owner* FUN_140f5c0a0(Object* object);
void FUN_140f5cec0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140f5bc20(Object* object)
{
    FUN_140f5cec0(FUN_140f5c0a0(object), object);
}
}   // namespace f4m_140f5bc20

// @f4 0x140f5bc50
namespace f4m_140f5bc50 {
void* FUN_140f5c0a0();
void FUN_140f5c9b0(void* apThis, void** apValue);

void FUN_140f5bc50(void* apValue)
{
	void* pValue = apValue;
	FUN_140f5c9b0(FUN_140f5c0a0(), &pValue);
}
}   // namespace f4m_140f5bc50

// @f4 0x140f5bc80
namespace f4m_140f5bc80 {
extern "C" void FUN_140717820(void* self);
extern "C" void* DAT_142d4b2b8;

struct TrespassPackage_140f5bc80 {
    void* vtable;
    uint64_t unk08[0x18];
    uint64_t unkC8;
    uint64_t unkD0;
    uint32_t unkD8;
    uint32_t unkDC;
};

extern "C" TrespassPackage_140f5bc80* FUN_140f5bc80(TrespassPackage_140f5bc80* self)
{
    FUN_140717820(self);
    self->vtable = &DAT_142d4b2b8;
    self->unkD8 = 0xFFFFFFFF;
    self->unkC8 = 0;
    self->unkD0 = 0;
    self->unkDC = 3;
    return self;
}
}   // namespace f4m_140f5bc80

// @f4 0x140f5bcd0
namespace f4m_140f5bcd0 {
extern uint8_t DAT_142d4b2b8[];
void FUN_140717820();
void FUN_140718190(uint64_t, uint64_t);
void FUN_1407264f0(uint64_t);
void FUN_140726850(uint64_t, uint64_t);
void FUN_1407186e0(uint64_t, uint64_t);
void FUN_140729200(uint64_t);
void FUN_140718a60(uint64_t, uint64_t);
void FUN_140729620(uint64_t, uint64_t);
void FUN_1407296a0(uint64_t, uint64_t);
void FUN_140729780(uint64_t, uint32_t);
void FUN_1407293e0(uint64_t);
void FUN_1407265f0(uint64_t);

uint64_t *
FUN_140f5bcd0(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)

{
  uint8_t value1 [24];
  uint8_t value2 [40];
  
  FUN_140717820();
  argument1[0x19] = 0;
  *argument1 = (uint64_t)DAT_142d4b2b8;
  argument1[0x1a] = argument3;
  FUN_140718190((uint64_t)(argument1),(uint64_t)(0x17));
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument1 + 4) | 6;
  FUN_1407264f0((uint64_t)(value2));
  FUN_140726850((uint64_t)(value2),(uint64_t)(argument2));
  FUN_1407186e0((uint64_t)(argument1),(uint64_t)(value2));
  FUN_140729200((uint64_t)(value1));
  FUN_140718a60((uint64_t)(argument1),(uint64_t)(value1));
  *(uint32_t *)(argument1 + 0x18) = 0x12;
  FUN_140729620((uint64_t)(argument1[8]),(uint64_t)(0));
  FUN_1407296a0((uint64_t)(argument1[8]),(uint64_t)(argument2));
  FUN_140729780((uint64_t)(argument1[8]),(uint32_t)(400));
  *(uint32_t *)(argument1 + 0x1b) = 0xffffffff;
  *(uint32_t *)((int64_t)argument1 + 0xdc) = argument4;
  *(uint32_t *)(argument1 + 0x1c) = 0;
  FUN_1407293e0((uint64_t)(value1));
  FUN_1407265f0((uint64_t)(value2));
  return argument1;
}
}   // namespace f4m_140f5bcd0

// @f4 0x140f5bdf0
namespace f4m_140f5bdf0 {
extern "C" void* DAT_142d4b2b8;
extern "C" void* DAT_145aa4388;
extern "C" void FUN_140094c90(void* self, void* obj);
extern "C" void FUN_140717890(void* self);

extern "C" void FUN_140f5bdf0(void* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142d4b2b8;
    void* global = DAT_145aa4388;
    if (global != nullptr) {
        FUN_140094c90(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0x100), self);
    }
    FUN_140717890(self);
}
}   // namespace f4m_140f5bdf0

// @f4 0x140f5be40
namespace f4m_140f5be40 {
struct Record_140f5be40
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
};
void FUN_140f5be40(Record_140f5be40* record, int value)
{
    record->unkcc += value;
}
}   // namespace f4m_140f5be40

// @f4 0x140f5be50
namespace f4m_140f5be50 {
extern "C" void FUN_14071d990(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" void FUN_140d09aa0(void* self, void* data, uint32_t a);

struct Src_140f5be50 {
    uint8_t unk00[0xc8];
    float f_c8;
    uint32_t u_cc;
    void* p_d0;
    uint32_t u_d8;
    uint32_t u_dc;
    uint32_t u_e0;
};

struct Dst_140f5be50 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_140f5be50(Src_140f5be50* src, Dst_140f5be50* dst)
{
    FUN_14071d990(src);

    uint32_t idx = dst->size + 4;
    float f = src->f_c8;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v1 = src->u_cc;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v1;
    dst->size = idx;

    uint32_t v2 = src->u_d8;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v2;
    dst->size = idx;

    uint32_t v3 = src->u_dc;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v3;
    dst->size = idx;

    uint32_t v4 = src->u_e0;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v4;
    dst->size = idx;

    FUN_140d09aa0(dst, src->p_d0, 0);
}
}   // namespace f4m_140f5be50

// @f4 0x140f5bf70
namespace f4m_140f5bf70 {
class TrespassPackageLoadBuffer;
void FUN_140d06e20(TrespassPackageLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes
void FUN_140d06bc0(TrespassPackageLoadBuffer* buffer, uint32_t* formID);                                  // reads a form ID
void* FUN_140152c90(uint32_t formID);                                                                     // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVTrespassPackage@@, a TESPackage); fields from this function
struct TrespassPackageLoadView {
    uint8_t unk00[0xc8];
    uint32_t unkC8;   // C8
    uint32_t unkCC;   // CC
    void* unkD0;      // D0 (a form, saved as its ID)
    uint32_t unkD8;   // D8
    uint32_t unkDC;   // DC
    uint32_t unkE0;   // E0
};

void FUN_14071dab0(TrespassPackageLoadView* package, TrespassPackageLoadBuffer* buffer);  // TESPackage's load

// src: RTTI (slot 18 of TrespassPackage's vtable); the function's name is not known. Loads the base package, the
// 4-byte fields at +0xC8, +0xCC, +0xD8, +0xDC and +0xE0, then the form at +0xD0 (read as a form ID).
void FUN_140f5bf70(TrespassPackageLoadView* package, TrespassPackageLoadBuffer* buffer)
{
    FUN_14071dab0(package, buffer);
    FUN_140d06e20(buffer, &package->unkC8, 4, 4);
    FUN_140d06e20(buffer, &package->unkCC, 4, 4);
    FUN_140d06e20(buffer, &package->unkD8, 4, 4);
    FUN_140d06e20(buffer, &package->unkDC, 4, 4);
    FUN_140d06e20(buffer, &package->unkE0, 4, 4);
    uint32_t formID = 0;
    FUN_140d06bc0(buffer, &formID);
    package->unkD0 = FUN_140152c90(formID);
}
}   // namespace f4m_140f5bf70
