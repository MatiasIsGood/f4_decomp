// src/f4staging/f4blk_140000000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x140007070
namespace f4m_140007070 {
struct BigItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct BigTable {
    void* slots[0x8000];
    char pad40000[0x200498];
    void* sentinel;
    int count;
};

void FUN_140007070(BigTable* table, BigItem* item)
{
    uint32_t index = (uint32_t)((item->key >> 4) & 0x7fff);
    uint32_t found = 0x8000;
    uint32_t tries = 0x8000;
    while (found == 0x8000 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7fff;
        --tries;
    }
    void** slot = &table->slots[found];
    item->link = slot;
    *slot = item;
    ++table->count;
}
}   // namespace f4m_140007070

// @f4 0x1400070e0
namespace f4m_1400070e0 {
struct SmallItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct SmallTable {
    void* slots[0x800];
    char pad4000[0x1e498];
    void* sentinel;
    int count;
};

void FUN_1400070e0(SmallTable* table, SmallItem* item)
{
    uint32_t index = (uint32_t)((item->key >> 4) & 0x7ff);
    uint32_t found = 0x800;
    uint32_t tries = 0x800;
    while (found == 0x800 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7ff;
        --tries;
    }
    void** slot = &table->slots[found];
    item->link = slot;
    *slot = item;
    ++table->count;
}
}   // namespace f4m_1400070e0

// @f4 0x140007150
namespace f4m_140007150 {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStore
{
    uint8_t unk0000[0x240498];
    void* pending;    // 240498
    uint32_t queued;  // 2404A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueueSlot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void FUN_140007150(PendingStore* store, QueueSlot* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace f4m_140007150

// @f4 0x140007170
namespace f4m_140007170 {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStoreSmall
{
    uint8_t unk0000[0x22498];
    void* pending;    // 22498
    uint32_t queued;  // 224A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueuedSlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void FUN_140007170(PendingStoreSmall* store, QueuedSlotEntry* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace f4m_140007170

// @f4 0x140007190
namespace f4m_140007190 {
// Publishes the null replacement across all threads: fence first, then the
// atomic swap that hands back the previous value.
long FUN_140007190(long* target)
{
    _mm_mfence();
    return _InterlockedExchange(target, 0);
}
}   // namespace f4m_140007190

// @f4 0x1400071a0
namespace f4m_1400071a0 {
// Releases the lock: the fence publishes earlier writes, then the owner slot is cleared
// and the previous owner is handed back.
int FUN_1400071a0(int *pOwner)
{
    _mm_mfence();
    return (int)_InterlockedExchange((long *)pOwner, 0);
}
}   // namespace f4m_1400071a0

// @f4 0x1400071b0
namespace f4m_1400071b0 {
extern "C" {
void* FUN_140001690(void* object);
void FUN_1400064a0(void* object);
}

void FUN_1400064a0_remove(void* self, void* object) // src: Fallout 4 1.10.163
{
    void*& current = *reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x240490);
    if (object == current)
        current = FUN_140001690(object);

    FUN_1400064a0(object);
}
}   // namespace f4m_1400071b0

// @f4 0x1400071f0
namespace f4m_1400071f0 {
extern "C" {
void* FUN_140001700(void* item);
void FUN_140006640(void* item);
}

void FUN_1400071f0(void* self, void* item)
{
    void** current = reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x22490);

    if (item == *current)
        *current = FUN_140001700(item);

    FUN_140006640(item);
}
}   // namespace f4m_1400071f0

// @f4 0x140007230
namespace f4m_140007230 {
void noop()
{
}
}   // namespace f4m_140007230

// @f4 0x140007240
namespace f4m_140007240 {
struct PointerPair
{
    void *first;
    void *second;
};

// Fills both slots of the pair and hands the pair back.
PointerPair *FUN_140007240(PointerPair *pPair, void *pFirst, void *pSecond)
{
    pPair->first = pFirst;
    pPair->second = pSecond;
    return pPair;
}
}   // namespace f4m_140007240

// @f4 0x140007260
namespace f4m_140007260 {
extern "C" void FUN_141b45660();

struct SomeObj {
    void* type;
};

struct Holder {
    SomeObj* obj;
    SomeObj** slot;
};

bool FUN_140007260(Holder* self, SomeObj* item)
{
    void* ca = (self->obj->type == nullptr) ? nullptr : (void*)&FUN_141b45660;
    void* cb = (item->type == nullptr) ? nullptr : (void*)&FUN_141b45660;
    if (cb == ca)
        *self->slot = item;
    return *self->slot == nullptr;
}
}   // namespace f4m_140007260

// @f4 0x1400072a0
namespace f4m_1400072a0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class BGSAIWorldLocationInteriorCell {
public:
    virtual ~BGSAIWorldLocationInteriorCell() {}
    void* field8;
    float f10;
    float f14;
    float f18;
};

BGSAIWorldLocationInteriorCell* FUN_1400072a0(BGSAIWorldLocationInteriorCell* self)
{
    self->field8 = nullptr;
    self->BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell();
    self->f10 = DAT_145c08da0;
    self->f14 = DAT_145c08da4;
    self->f18 = DAT_145c08da8;
    return self;
}
}   // namespace f4m_1400072a0

// @f4 0x1400072f0
namespace f4m_1400072f0 {
class TESObjectCELL;

// Thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Saved memory context id.
struct SavedContext {
    uint32_t value;
};

// AI world location: its cell at +8 and a point found in it at +0x10.
class BGSAIWorldLocationInteriorCell {  // src: RTTI
public:
    virtual ~BGSAIWorldLocationInteriorCell();
    BGSAIWorldLocationInteriorCell* FUN_1400072f0() const;

    TESObjectCELL* cell;  // +0x08
    uint64_t location;    // +0x10
};

// Factory for world locations; slot 1 creates one.
class WorldLocationFactory {
public:
    virtual ~WorldLocationFactory();
    virtual BGSAIWorldLocationInteriorCell* Create();
};

extern WorldLocationFactory* DAT_1438ccfe0;

// Position output of the location search.
struct SearchPoint {
    float x;
    float y;
    float z;
};

void FUN_1403bb0b0(TESObjectCELL* cell, uint64_t* location, SearchPoint* point);

// Creates a copy for the same cell, recomputing its location, in memory context 0x70.
BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell::FUN_1400072f0() const {
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x70;
    TESObjectCELL* source = cell;
    BGSAIWorldLocationInteriorCell* copy = DAT_1438ccfe0->Create();
    copy->cell = source;
    SearchPoint point;
    FUN_1403bb0b0(source, &copy->location, &point);
    DAT_146a8c9c0 = saved.value;
    return copy;
}
}   // namespace f4m_1400072f0

// @f4 0x140007380
namespace f4m_140007380 {
extern float DAT_142c48d68;

struct SelfCell {
    char pad00[8];
    void* ptr8;
};

struct OtherCell {
    char pad00[0xb8];
    void* ptrB8;
};

float FUN_140007380(SelfCell* self, OtherCell* other)
{
    if (other->ptrB8 == self->ptr8)
        return 0.0f;
    return DAT_142c48d68;
}
}   // namespace f4m_140007380

// @f4 0x1400073a0
namespace f4m_1400073a0 {
struct SA { char pad[8]; void* p; };
struct SB { char pad[0xb8]; void* p; };
bool FUN_1400073a0(SA* self, SB* other) {
    bool r = false;
    if (other->p == self->p) r = true;
    return r;
}
}   // namespace f4m_1400073a0

// @f4 0x1400073c0
namespace f4m_1400073c0 {
class TESObjectCELL : public TESForm {};

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
    void Set(NiPoint3 point, TESForm* space)
    {
        pSpace = space;
        Point = point;
    }
};

class BGSAIWorldLocationInteriorCell
{
public:
    virtual bool GetWorldLocation(BGSWorldLocation& arWorldLocation) const;
    TESObjectCELL* pCell;
    NiPoint3 Point;
};

// src: PC_PDB_2019 0x1400073c0
bool BGSAIWorldLocationInteriorCell::GetWorldLocation(BGSWorldLocation& arWorldLocation) const
{
    arWorldLocation.Set(Point, pCell);
    return pCell != 0;
}
}   // namespace f4m_1400073c0

// @f4 0x140007400
namespace f4m_140007400 {
// BGSAIWorldLocationInteriorCell virtual slot 17: returns false. // src: RTTI (owner in pack.json)

bool AlwaysFalse()
{
    return false;
}
}   // namespace f4m_140007400

// @f4 0x140007410
namespace f4m_140007410 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_140007410()
{
    return true;
}
}   // namespace f4m_140007410

// @f4 0x140007420
namespace f4m_140007420 {
extern "C" {
void FUN_140d09aa0(void* buffer, const void* value, uint32_t flags);
void FUN_140d0a110(void* buffer, uint32_t capacity);
}

void FUN_140007420(const void* self, void* buffer)
{
    const unsigned char* source = static_cast<const unsigned char*>(self);
    unsigned char* stream = static_cast<unsigned char*>(buffer);

    FUN_140d09aa0(buffer, *reinterpret_cast<const void* const*>(source + 0x08), 0);

    const float x = *reinterpret_cast<const float*>(source + 0x10);
    const float y = *reinterpret_cast<const float*>(source + 0x14);
    const float z = *reinterpret_cast<const float*>(source + 0x18);

    uint32_t& size = *reinterpret_cast<uint32_t*>(stream + 0x14);
    const uint32_t newSize = size + 12;
    if (newSize > *reinterpret_cast<const uint32_t*>(stream + 0x10))
        FUN_140d0a110(buffer, newSize);

    unsigned char* data = *reinterpret_cast<unsigned char**>(stream + 0x08);
    float* destination = reinterpret_cast<float*>(data + size);
    destination[0] = x;
    destination[1] = y;
    destination[2] = z;
    size = newSize;
}
}   // namespace f4m_140007420

// @f4 0x1400074b0
namespace f4m_1400074b0 {
class TESObjectCELL : public TESForm { };

TESForm* FUN_140152c90(uint32_t id);
void FUN_140d06bc0(void* stream, uint32_t* out);
void FUN_140d06e20(void* stream, void* buf, uint32_t size, uint32_t align);

inline uint32_t ReadFormID(void* stream)
{
    uint32_t id = 0;
    FUN_140d06bc0(stream, &id);
    return id;
}
// src: RTTI (owner of vtable slot 25: loads the cell form id and the 12-byte location data)
class BGSAIWorldLocationInteriorCell
{
public:
    char pad0[8];
    TESObjectCELL* cell;
    char data[12];
    void FUN_1400074b0(void* stream);
};
void BGSAIWorldLocationInteriorCell::FUN_1400074b0(void* stream)
{
    cell = dynamic_cast<TESObjectCELL*>(FUN_140152c90(ReadFormID(stream)));
    FUN_140d06e20(stream, data, 12, 4);
}
}   // namespace f4m_1400074b0

// @f4 0x140007530
namespace f4m_140007530 {
// Empty function: does nothing and returns.
void FUN_140007530()
{
}
}   // namespace f4m_140007530

// @f4 0x140007540
namespace f4m_140007540 {
// Node produced by the shared provider and filled in with the caller's state.
struct Node
{
    void* unk00;
    void* owner;
    NiPoint3 pos;
    NiPoint3 rot;
};

class Provider
{
public:
    virtual void* vf00();
    virtual Node* GetNode();
};

extern Provider* DAT_1438ccfe0;

void FUN_1403bb0b0(void* self, NiPoint3* pos, NiPoint3* rot);

void* FUN_140007540(void* self)
{
    Node* node = DAT_1438ccfe0->GetNode();
    node->owner = self;

    NiPoint3 rot;
    FUN_1403bb0b0(self, &node->pos, &rot);
    return node;
}
}   // namespace f4m_140007540

// @f4 0x1400075a0
namespace f4m_1400075a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400075a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400075a0

// @f4 0x140007620
namespace f4m_140007620 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140007620(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140007620

// @f4 0x1400076f0
namespace f4m_1400076f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400076f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400076f0

// @f4 0x140007740
namespace f4m_140007740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140007740(ManagedObject* const& object)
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
}   // namespace f4m_140007740

// @f4 0x1400077c0
namespace f4m_1400077c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400077c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400077c0

// @f4 0x1400077e0
namespace f4m_1400077e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400077e0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400077e0

// @f4 0x140007810
namespace f4m_140007810 {
// Reads a form ID, looks the form up and hands it back as a cell (null when it is not one); returns whether the
// read succeeded.

typedef unsigned int uint32_t;

class TESObjectCELL : public TESForm  // src: RTTI
{
};

TESForm* FUN_140152c90(uint32_t formID);  // looks a form up by its form ID

class FormReader
{
public:
    bool FUN_140d06bc0(uint32_t& formID);  // reads a form ID
    bool FUN_140007810(TESObjectCELL*& cell);
};

bool FormReader::FUN_140007810(TESObjectCELL*& cell)
{
    uint32_t formID = 0;
    bool read = FUN_140d06bc0(formID);
    cell = dynamic_cast<TESObjectCELL*>(FUN_140152c90(formID));
    return read;
}
}   // namespace f4m_140007810

// @f4 0x140007870
namespace f4m_140007870 {
struct SerializationBuffer {
    void* context;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_140d0a110(SerializationBuffer* buffer, uint32_t requiredCapacity);

// src: Fallout 4 1.10.163
void AppendThreeWords(SerializationBuffer* buffer, const uint32_t* words)
{
    const uint32_t newSize = buffer->size + 12;
    if (newSize > buffer->capacity)
        FUN_140d0a110(buffer, newSize);

    uint32_t* destination = reinterpret_cast<uint32_t*>(buffer->data + buffer->size);
    destination[0] = words[0];
    destination[1] = words[1];
    destination[2] = words[2];
    buffer->size = newSize;
}
}   // namespace f4m_140007870

// @f4 0x1400078e0
namespace f4m_1400078e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's value for the lifetime of the object, remembering the previous one.
struct ScopedThreadValue1400078e0 {
    ScopedThreadValue1400078e0(uint32_t value);

    uint32_t previous;
};

ScopedThreadValue1400078e0::ScopedThreadValue1400078e0(uint32_t value)
{
    previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_1400078e0

// @f4 0x140007910
namespace f4m_140007910 {
class BGSAIWorldLocation {
public:
    BGSAIWorldLocation();
    virtual ~BGSAIWorldLocation();
};

// src: RTTI BGSAIWorldLocation and default-constructor initialization.
BGSAIWorldLocation::BGSAIWorldLocation() {}
}   // namespace f4m_140007910

// @f4 0x140007920
namespace f4m_140007920 {
struct A04_7920_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad[4];
    void* p;
};

A04_7920_S* FUN_140007920(A04_7920_S* dst, A04_7920_S* src, void* p)
{
    uint32_t a = src->a;
    dst->p = p;
    dst->a = a;
    dst->b = src->b;
    dst->c = src->c;
    return dst;
}
}   // namespace f4m_140007920

// @f4 0x140007940
namespace f4m_140007940 {
class IAIWorldLocation {
public:
    IAIWorldLocation();
    virtual ~IAIWorldLocation();
};

// src: RTTI IAIWorldLocation and default-constructor initialization.
IAIWorldLocation::IAIWorldLocation() {}
}   // namespace f4m_140007940

// @f4 0x140007950
namespace f4m_140007950 {
struct ScalarTriple {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

// src: reasoned name from copying three scalar fields and returning the target.
ScalarTriple* CopyScalarTriple(ScalarTriple* target, const ScalarTriple* source) {
    target->first = source->first;
    target->second = source->second;
    target->third = source->third;
    return target;
}
}   // namespace f4m_140007950

// @f4 0x140007970
namespace f4m_140007970 {
void* FUN_140007970(void* value)
{
    return value;
}
}   // namespace f4m_140007970

// @f4 0x140007980
namespace f4m_140007980 {
extern "C" void FUN_140001060(void* self);

// src: PC_PDB_2019 0x140007980
void FUN_140007980(void* self)
{
    FUN_140001060(self);
}
}   // namespace f4m_140007980

// @f4 0x140007990
namespace f4m_140007990 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_140007990(uint32_t* p)
{
    DAT_146a8c9c0 = *p;
}
}   // namespace f4m_140007990

// @f4 0x1400079b0
namespace f4m_1400079b0 {
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocation : public IAIWorldLocation
{
public:
    virtual ~BGSAIWorldLocation();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

// Q14: the game's destructor is the implicit one, which stores no vtable; novtable gives the
// written-out definition the same behaviour.
class __declspec(novtable) BGSAIWorldLocationInteriorCell
    : public BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>
{
public:
    virtual ~BGSAIWorldLocationInteriorCell();
};

// src: RTTI class name; reasoned from its place next to
// ~BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation> (0x140007980).
BGSAIWorldLocationInteriorCell::~BGSAIWorldLocationInteriorCell()
{
}
}   // namespace f4m_1400079b0

// @f4 0x1400079c0
namespace f4m_1400079c0 {
struct A04_79c0_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad[4];
    uint64_t q;
};

A04_79c0_S* FUN_1400079c0(A04_79c0_S* dst, A04_79c0_S* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->q = src->q;
    return dst;
}
}   // namespace f4m_1400079c0

// @f4 0x1400079e0
namespace f4m_1400079e0 {
struct A04_79e0_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

A04_79e0_S* FUN_1400079e0(A04_79e0_S* dst, A04_79e0_S* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    return dst;
}
}   // namespace f4m_1400079e0

// @f4 0x140007a00
namespace f4m_140007a00 {
struct Object;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140001060(Object* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

Object* FUN_140007a00(Object* object, uint32_t deleteFlags)
{
    FUN_140001060(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140007a00

// @f4 0x140007a60
namespace f4m_140007a60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140007a60(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140007a60

// @f4 0x140007ac0
namespace f4m_140007ac0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140007ac0(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140007ac0

// @f4 0x140007b50
namespace f4m_140007b50 {
struct Object_140007b50
{
    uint8_t unk00[0x10];
    uint8_t value; // 0x10
};

// Returns the address of the member at offset 0x10.
uint8_t* FUN_140007b50(Object_140007b50* object)
{
    return &object->value;
}
}   // namespace f4m_140007b50

// @f4 0x140007b60
namespace f4m_140007b60 {
float FUN_140007b60()
{
    return 1.0f;
}
}   // namespace f4m_140007b60

// @f4 0x140007b70
namespace f4m_140007b70 {
struct Object_140007b70
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140007b70(const Object_140007b70* object)
{
    return object->value;
}
}   // namespace f4m_140007b70

// @f4 0x140007b80
namespace f4m_140007b80 {
float FUN_140007b80()
{
    return 3.402823466e+38f;
}
}   // namespace f4m_140007b80

// @f4 0x140007b90
namespace f4m_140007b90 {
// Always answers false.
bool FUN_140007b90()
{
    return false;
}
}   // namespace f4m_140007b90

// @f4 0x140007ba0
namespace f4m_140007ba0 {
float FUN_140007ba0()
{
    return 2.2e+09f;
}
}   // namespace f4m_140007ba0

// @f4 0x140007bb0
namespace f4m_140007bb0 {
int FUN_140007bb0()
{
    return 0;
}
}   // namespace f4m_140007bb0

// @f4 0x140007bc0
namespace f4m_140007bc0 {
class BGSAIWorldLocationInteriorCell {
public:
    virtual bool FUN_140007bc0() const;
};

bool BGSAIWorldLocationInteriorCell::FUN_140007bc0() const
{
    return false;
}
}   // namespace f4m_140007bc0

// @f4 0x140007bd0
namespace f4m_140007bd0 {
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int g_146a8c9c0;  // src: TLS template + 0x9c0

struct WorldLocationThreadState  // src: field accessed at offset 0
{
    int locationIndex;
};

// FUN_140007bd0: publish the object's location index into thread-local storage.
void FUN_140007bd0(WorldLocationThreadState* self)
{
    g_146a8c9c0 = self->locationIndex;
}
}   // namespace f4m_140007bd0

// @f4 0x140007bf0
namespace f4m_140007bf0 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_140007bf0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_140007bf0

// @f4 0x140007c00
namespace f4m_140007c00 {
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int g_146a8c9c0;  // src: TLS template + 0x9c0

// FUN_140007c00: read the thread-local location index.
int FUN_140007c00(void)
{
    return g_146a8c9c0;
}
}   // namespace f4m_140007c00

// @f4 0x140007c20
namespace f4m_140007c20 {
extern unsigned char DAT_1438ccff0[];

void* FUN_140007c20()
{
    return DAT_1438ccff0;
}
}   // namespace f4m_140007c20

// @f4 0x140007c30
namespace f4m_140007c30 {
extern "C" {
void FUN_140d0a110(void* self, uint32_t size);
void FUN_140d09eb0(void* self, const void* source, uint32_t size,
                  uint32_t alignment, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void AppendFloatTriple(void* self, const float* source, uint32_t size,
                       uint32_t flags)
{
    if (size == 12) {
        uint8_t* buffer = static_cast<uint8_t*>(self);
        uint32_t& used = *reinterpret_cast<uint32_t*>(buffer + 0x14);
        const uint32_t end = used + size;
        const float x = source[0];
        const float y = source[1];
        const float z = source[2];

        if (end > *reinterpret_cast<const uint32_t*>(buffer + 0x10))
            FUN_140d0a110(self, end);

        float* destination = reinterpret_cast<float*>(
            *reinterpret_cast<uint8_t**>(buffer + 8) + used);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        used = end;
    } else {
        FUN_140d09eb0(self, source, size, 4, flags);
    }
}
}   // namespace f4m_140007c30

// @f4 0x140007d40
namespace f4m_140007d40 {
// src: PC_PDB_2019 0x140007d40 (class layout from the same build)
class TESObjectCELL;
class TESWorldSpace;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}

    float x, y, z;
};

extern NiPoint3 DAT_1438487e0;

class BGSAIWorldLocation
{
public:
    virtual ~BGSAIWorldLocation();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSAIWorldLocationPointRadius : public BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>
{
public:
    BGSAIWorldLocationPointRadius();

    NiPoint3 Point;                // 08
    TESObjectCELL* pParentCell;    // 18
    TESWorldSpace* pWorldSpace;    // 20
    float fRadius;                 // 28
    float fOrientation;            // 2C
    bool bShouldOrient;            // 30
    bool bPreferSoftPathing;       // 31
};

BGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius()
    : Point(DAT_1438487e0), pParentCell(0), pWorldSpace(0), fRadius(0.0f), fOrientation(0.0f), bShouldOrient(false),
      bPreferSoftPathing(true)
{
}
}   // namespace f4m_140007d40

// @f4 0x140007d90
namespace f4m_140007d90 {
struct BGSAIWorldLocationPointRadius;

struct BGSAIWorldLocationPointRadius
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* pParentCell; // +0x18
    void* pWorldSpace; // +0x20
    float fRadius; // +0x28
};

extern __declspec(thread) int DAT_146a8c9c0;
void FUN_1400080c0(void*, void*, void*, float);

void FUN_140007d90(BGSAIWorldLocationPointRadius* apThis)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x70;
    FUN_1400080c0(&apThis->m8, apThis->pParentCell, apThis->pWorldSpace, apThis->fRadius);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_140007d90

// @f4 0x140007e00
namespace f4m_140007e00 {
class IAIWorldLocation;
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR {
public:
    char precedingFields[0xc0];
    struct OBJ_REFR {
        __declspec(align(16)) NiPoint3 angle;
        __declspec(align(16)) NiPoint3 location;
    } data;
};

class BGSAIWorldLocationPointRadius {
public:
    virtual ~BGSAIWorldLocationPointRadius();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsInSameWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const;

    NiPoint3 Point;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
    float fRadius, fOrientation;
    bool bShouldOrient, bPreferSoftPathing;
};

// src: PC_PDB_2019 0x140007e00
float BGSAIWorldLocationPointRadius::GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const {
    float distance = FLT_MAX;
    if (IsInSameWorld(apThatRef)) {
        const NiPoint3& location = apThatRef->data.location;
        NiPoint3 delta = Point;
        delta.x -= location.x;
        delta.y -= location.y;
        delta.z -= location.z;
        distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    }
    return distance;
}
}   // namespace f4m_140007e00

// @f4 0x140007e80
namespace f4m_140007e80 {
// FUN_140007e80: BGSAIWorldLocationPointRadius, virtual function slot 5 (point within radius test).

struct Actor_140007e80
{
    char pad[0xd0];
    float x;
    float y;
    float z;
};

class BGSAIWorldLocationPointRadius_140007e80
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual bool IsValid();
    virtual void V4();
    bool FUN_140007e80(Actor_140007e80* ref);

    float x;
    float y;
    float z;
    char pad[0x14];
    float radius;
};

bool BGSAIWorldLocationPointRadius_140007e80::FUN_140007e80(Actor_140007e80* ref)
{
    bool result = false;
    if (IsValid()) {
        float dz = ref->z - z;
        if (!((dz < 0.0f ? -dz : dz) > radius)) {
            float dx = ref->x - x;
            float dy = ref->y - y;
            result = dx * dx + dy * dy <= radius * radius;
        }
    }
    return result;
}
}   // namespace f4m_140007e80

// @f4 0x140007f10
namespace f4m_140007f10 {
// BGSAIWorldLocationPointRadius, virtual function slot 6 (src: RTTI):
// returns the float member at offset 0x2c.
class BGSAIWorldLocationPointRadius
{
public:
    virtual float FUN_140007f10(void);

    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    float unk2c;
};

static_assert(offsetof(BGSAIWorldLocationPointRadius, unk2c) == 0x2c, "");

float BGSAIWorldLocationPointRadius::FUN_140007f10(void)
{
    return unk2c;
}
}   // namespace f4m_140007f10

// @f4 0x140007f20
namespace f4m_140007f20 {
struct Object_140007f20
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* FUN_140007f20(Object_140007f20* object)
{
    return &object->value;
}
}   // namespace f4m_140007f20

// @f4 0x140007f30
namespace f4m_140007f30 {
struct Object_140007f30
{
    uint8_t unk00[0x18];
    uint64_t value; // 0x18
};

// Returns the 64-bit field at offset 0x18.
uint64_t FUN_140007f30(const Object_140007f30* object)
{
    return object->value;
}
}   // namespace f4m_140007f30

// @f4 0x140007f40
namespace f4m_140007f40 {
struct Object_140007f40
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t FUN_140007f40(const Object_140007f40* object)
{
    return object->value;
}
}   // namespace f4m_140007f40

// @f4 0x140007f50
namespace f4m_140007f50 {
// Always answers false.
bool FUN_140007f50()
{
    return false;
}
}   // namespace f4m_140007f50

// @f4 0x140007f60
namespace f4m_140007f60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int FUN_140007f60(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140007f60

// @f4 0x140007f70
namespace f4m_140007f70 {
extern float DAT_14371c308;
extern const float DAT_1436cb24c;

float FUN_140007f70()
{
    return DAT_1436cb24c * DAT_14371c308;
}
}   // namespace f4m_140007f70

// @f4 0x140007f90
namespace f4m_140007f90 {
struct WorldLocationPosition {
  WorldLocationPosition(float x, float y, float z) : x(x), y(y), z(z) {}
  float x;
  float y;
  float z;
};
struct WorldLocationOutput {
  WorldLocationPosition position;
  void *space;
};
struct PointRadiusLocation {
  void **vtable;
  WorldLocationPosition position;
  float radius;
  void *cell;
  void *world;
};

// src: RTTI BGSAIWorldLocationPointRadius; reasoned position and space output.
bool CopyPointRadiusLocation(const PointRadiusLocation *location,
                              WorldLocationOutput *output) {
  void *space = location->cell;
  if (!space)
    space = location->world;
  WorldLocationPosition position(location->position.x, location->position.y,
                                  location->position.z);
  output->space = space;
  output->position = position;
  return space != 0;
}
}   // namespace f4m_140007f90

// @f4 0x140007fd0
namespace f4m_140007fd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

unsigned int FUN_140007fd0(UnkObject* self) {
    return self->unk31;
}
}   // namespace f4m_140007fd0

// @f4 0x140007fe0
namespace f4m_140007fe0 {
// FUN_140007fe0: float setter at offset 0x28.
// src: reasoned â€” movss setter shape.
struct Self140007fe0 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float value;
};
void FUN_140007fe0(Self140007fe0* self, float v) { self->value = v; }
}   // namespace f4m_140007fe0

// @f4 0x140007ff0
namespace f4m_140007ff0 {
struct TESObjectREFR {
    bool IsActor() const { return (flags & 1) != 0; }

    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* parent;
};

struct Point3 {
    __forceinline Point3& operator=(const Point3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    int32_t x;
    int32_t y;
    int32_t z;
};

struct ImpactEvent {
    uint64_t unk00;
    Point3 position;
    uint32_t unk14;
    TESObjectREFR* ref;
    void* owner;
    float strength;
    float radius;
    bool active;
    bool clamped;
};

class EventPool {
public:
    virtual void Unk00();
    virtual ImpactEvent* Create();
};

extern EventPool* DAT_1438ccff8;
extern const float DAT_14371b450;
extern const float DAT_14371b438;

// Queues an impact event.
void FUN_140007ff0(const Point3* position, TESObjectREFR* ref, void* owner, float strength, float radius) {
    ImpactEvent* event = DAT_1438ccff8->Create();
    bool clamped = strength < DAT_14371b450;
    event->position = *position;
    event->ref = ref;
    event->owner = owner;
    if (clamped) {
        strength = DAT_14371b438;
    }
    event->strength = strength;
    event->active = true;
    event->clamped = clamped;
    event->radius = radius;
    if (ref) {
        if (!owner) {
            owner = ref->IsActor() ? 0 : ref->parent;
        }
        event->owner = owner;
        event->ref = ref->IsActor() ? ref : 0;
    }
}
}   // namespace f4m_140007ff0
