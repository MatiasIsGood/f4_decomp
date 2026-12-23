// src/f4staging/f4blk_140630000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1406361f0
namespace f4m_1406361f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406361f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406361f0

// @f4 0x140636270
namespace f4m_140636270 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140636270(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140636270

// @f4 0x140636300
namespace f4m_140636300 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140636300(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140636300

// @f4 0x140636350
namespace f4m_140636350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140636350(ManagedObject* const& object)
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
}   // namespace f4m_140636350

// @f4 0x1406363d0
namespace f4m_1406363d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406363d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406363d0

// @f4 0x1406363f0
namespace f4m_1406363f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406363f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406363f0

// @f4 0x1406364b0
namespace f4m_1406364b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406364b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406364b0

// @f4 0x140636500
namespace f4m_140636500 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140636500(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140636500

// @f4 0x140636550
namespace f4m_140636550 {
// LoadedAreaBound default constructor.

// src: PDB 1.10.155
extern long DAT_145c08e70;
extern __m128 DAT_143828660;
extern uint64_t DAT_1459db700;
extern uint64_t DAT_1459db708;
extern uint64_t DAT_1459db710;
extern uint64_t DAT_1459db718;
extern uint64_t DAT_1459db720;
extern uint64_t DAT_1459db728;

class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();

    uint32_t refCount;
};

class LoadedAreaBound : public NiRefObject
{
public:
    LoadedAreaBound();
    virtual ~LoadedAreaBound();

private:
    __m128 m_bound;
    __m128 m_negatedBound;
    void* m_unk30;
    void* m_unk38;
    uint8_t m_unk40;
};

// src: PDB 1.10.155
LoadedAreaBound::LoadedAreaBound()
    : m_unk30(0)
    , m_unk38(0)
    , m_unk40(0)
{
    DAT_1459db700 = 0;
    DAT_1459db708 = 0;
    DAT_1459db710 = 0;
    DAT_1459db718 = 0;
    DAT_1459db720 = 0;
    DAT_1459db728 = 0;

    m_bound = DAT_143828660;

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));

    m_negatedBound = _mm_xor_ps(m_bound, mask);
}
}   // namespace f4m_140636550

// @f4 0x1406365e0
namespace f4m_1406365e0 {
class LoadedAreaBound;
void FUN_1406365e0(uint8_t *self);
class LoadedAreaBound {
    friend void FUN_1406365e0(uint8_t *self);
protected:
    void ClearBound(unsigned int);
};

extern uint8_t DAT_142c4cc38;
extern uint8_t DAT_142cbef10;
extern uint64_t DAT_1459db768;
extern uint32_t DAT_1459db778;
extern uint8_t DAT_145c08e70;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b111f0(uint8_t *);

void FUN_1406365e0(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142cbef10);
    w_v1.v = DAT_146a8c9c0;
    v3 = 0;
    DAT_146a8c9c0 = 0x32;
    do {
        ((LoadedAreaBound *)(self))->ClearBound(v3);
        v3 = v3 + 1;
    } while (v3 < 6);
    if (DAT_1459db768 != 0) {
        FUN_141b111f0((uint8_t *)&DAT_1459db768);
        DAT_1459db778 = 0;
    }
    DAT_146a8c9c0 = w_v1.v;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c4cc38);
    _InterlockedDecrement((long *)&DAT_145c08e70);
    return;
}
}   // namespace f4m_1406365e0
