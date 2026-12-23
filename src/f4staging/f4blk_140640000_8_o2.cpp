// src/f4staging/f4blk_140640000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406483a0
namespace f4m_1406483a0 {
struct TypeNode_1406483a0 {
    uint64_t unk00;                             
    TypeNode_1406483a0* next;                   
};

extern TypeNode_1406483a0 DAT_146732b18;

struct FixedString_1406483a0 {
    uint64_t unk00;
};

extern FixedString_1406483a0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint64_t DAT_142b57d10;

void FUN_141b41d40(FixedString_1406483a0* destination, const char* text);
void FUN_142936bcc(void* target);
void FUN_141b41ed0(void* destination, const FixedString_1406483a0* string);

struct RefObject_1406483a0 {
    virtual void unk00_1406483a0() = 0;
    virtual void release_1406483a0() = 0;
    long refCount;                              

    __forceinline void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            release_1406483a0();
    }
};

struct Holder_1406483a0 {
    virtual void unk00_1406483a0() = 0;
    virtual void unk08_1406483a0() = 0;
    virtual TypeNode_1406483a0* unk10_1406483a0() = 0;
    uint8_t unk08Data[0x78];                    
    RefObject_1406483a0* ref;                   
    uint8_t unk88[0x10];                        
    uint64_t unk98;                             
};

struct Intermediate_1406483a0 {
    uint8_t unk00[0x138];
    Holder_1406483a0* target;
};

struct Object_1406483a0 {
    uint8_t unk00[0x20];
    uint8_t pad20[0x8];
    Intermediate_1406483a0* primary;
    Intermediate_1406483a0* secondary;
};

static __forceinline bool IsMatchingType_1406483a0(Holder_1406483a0* holder)
{
    TypeNode_1406483a0* node = holder->unk10_1406483a0();
    while (node != 0) {
        if (node == &DAT_146732b18)
            return true;
        node = node->next;
    }
    return false;
}

static __forceinline void EnsureMarkerString_1406483a0()
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
}

static __forceinline void ProcessHolder_1406483a0(Holder_1406483a0* holder)
{
    if (holder != 0) {
        Holder_1406483a0* selected = IsMatchingType_1406483a0(holder) ? holder : 0;
        if (selected != 0) {
            RefObject_1406483a0* ref = selected->ref;
            if (ref != 0) {
                selected->ref = 0;
                ref->DecRef();
            }
            EnsureMarkerString_1406483a0();
            FUN_141b41ed0((FixedString_1406483a0*)&selected->unk98, &DAT_1458d4170);
        }
    }
}

// src: PC_PDB_2019 0x1406483a0
void FUN_1406483a0(Object_1406483a0* object)
{
    ProcessHolder_1406483a0(object->primary->target);
    ProcessHolder_1406483a0(object->secondary->target);
}
}   // namespace f4m_1406483a0

// @f4 0x140648550
namespace f4m_140648550 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140648550(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140648550

// @f4 0x1406485d0
namespace f4m_1406485d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1406485d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406485d0

// @f4 0x140648660
namespace f4m_140648660 {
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

bool FUN_140648660(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140648660

// @f4 0x1406486b0
namespace f4m_1406486b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406486b0(ManagedObject* const& object)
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
}   // namespace f4m_1406486b0

// @f4 0x140648730
namespace f4m_140648730 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140648730(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140648730

// @f4 0x140648750
namespace f4m_140648750 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140648750(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140648750

// @f4 0x1406487b0
namespace f4m_1406487b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned short u140;
};

extern void* DAT_142cbf678[];
void FUN_141b98920(Object*, unsigned int);

Object* FUN_1406487b0(Object* apThis)
{
	FUN_141b98920(apThis, 0);
	apThis->pVtable = DAT_142cbf678;
	apThis->u140 = 1;
	return apThis;
}
}   // namespace f4m_1406487b0

// @f4 0x140648810
namespace f4m_140648810 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140648810(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140648810

// @f4 0x140648850
namespace f4m_140648850 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140648850(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140648850

// @f4 0x140648920
namespace f4m_140648920 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140647230(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140648920(void* object, uint32_t flags)
{
    FUN_140647230(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140648920

// @f4 0x140648980
namespace f4m_140648980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141b989c0(void*, int);

void* FUN_140648980(void* apArg1, int apArg2)
{
    FUN_141b989c0(apArg1, apArg2);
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
}   // namespace f4m_140648980

// @f4 0x140648a30
namespace f4m_140648a30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a1f8;

class NiBillboardNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBillboardNode::GetRTTI() const
{
    return &DAT_145c0a1f8;
}
}   // namespace f4m_140648a30

// @f4 0x140648a40
namespace f4m_140648a40 {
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
    uint64_t unk70;
    void* unk78;
};

void* FUN_140648a40(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_140648a40

// @f4 0x140648a50
namespace f4m_140648a50 {
extern "C" float DAT_1459db908;
extern "C" const float DAT_142c5b74c;

struct FUN_140648a50_Struct {
    uint8_t unk00[0x40];
    uint8_t* unk40;
    uint8_t unk48[0x394 - 0x48];
    uint32_t unk394;
};

extern "C" float FUN_140648a50(FUN_140648a50_Struct* self)
{
    if ((self->unk394 & 0x200) != 0) {
        uint8_t* p = self->unk40;
        if (p != nullptr) {
            int32_t v = p[0x80];
            DAT_1459db908 = static_cast<float>(v) * DAT_142c5b74c;
            self->unk394 &= 0xFFFFFDFF;
        }
    }
    return DAT_1459db908;
}
}   // namespace f4m_140648a50

// @f4 0x140648aa0
namespace f4m_140648aa0 {
// Settings block whose byte at 0x81 holds a level in sixths.
struct LevelSource
{
    uint8_t header[0x81];
    uint8_t level;  // 0x81
};

extern float DAT_1459db90c;  // cached level

// Owner of the level source; bit 10 of the flags marks the cached value stale.
struct LevelOwner
{
    uint8_t header[0x40];
    LevelSource* source;  // 0x40
    uint8_t pad48[0x34c];
    uint32_t flags;       // 0x394

    float FUN_140648aa0();
};

// Returns the cached level, refreshing it from the source when it is stale.
float LevelOwner::FUN_140648aa0()
{
    if ((flags & 0x400) && source)
    {
        DAT_1459db90c = source->level * 0.16666667f;
        flags &= ~0x400u;
    }
    return DAT_1459db90c;
}
}   // namespace f4m_140648aa0

// @f4 0x140648af0
namespace f4m_140648af0 {
// Settings record; the level byte sits at 0x82.
struct LevelSettings
{
    uint8_t headerData[0x82];
    uint8_t level;  // 0x82
};

// Owner of the settings with a dirty flag (bit 11) for the cached value.
struct SettingsOwner
{
    uint8_t headerData[0x40];
    LevelSettings* settings;  // 0x40
    uint8_t pad48[0x34c];
    uint32_t flags;           // 0x394
};

extern float DAT_1459db910;

// Returns the cached level scale, recomputing it (level / 6) when marked dirty.
float FUN_140648af0(SettingsOwner* owner)
{
    if ((owner->flags & 0x800) && owner->settings)
    {
        DAT_1459db910 = owner->settings->level * (1.0f / 6.0f);
        owner->flags &= ~0x800u;
    }
    return DAT_1459db910;
}
}   // namespace f4m_140648af0

// @f4 0x140648b40
namespace f4m_140648b40 {
extern float DAT_142c5b74c;
extern float DAT_1459db914;

// src: RTTI
struct ActorState
{
    uint8_t unk00[0x40];
    uint8_t* unk40;              
    uint8_t unk48[0x394 - 0x48];
    uint32_t flags;              
};

float FUN_140648b40(ActorState* state)
{
    if ((state->flags & 0x1000) != 0 && state->unk40 != 0)
    {
        uint8_t value = state->unk40[0x83];
        DAT_1459db914 = (float)(int)value * DAT_142c5b74c;
        state->flags &= 0xffffefff;
    }
    return DAT_1459db914;
}
}   // namespace f4m_140648b40

// @f4 0x140648b90
namespace f4m_140648b90 {
// Reasoned: byte i of the four at 0x80 (0 out of range).
struct FUN_140648b90_Object
{
    uint8_t FUN_140648b90(int32_t index) const;

    uint8_t unk00[0x80];
    uint8_t values[4]; // 0x80
};

uint8_t FUN_140648b90_Object::FUN_140648b90(int32_t index) const
{
    if ((uint32_t)index <= 3)
        return values[index];
    return 0;
}
}   // namespace f4m_140648b90

// @f4 0x140648bb0
namespace f4m_140648bb0 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_140648bb0
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    float unk18;       // 18
};

float FUN_140648bb0(UnkFloatSource_140648bb0* self)
{
    return self->unk18;
}
}   // namespace f4m_140648bb0

// @f4 0x140648bc0
namespace f4m_140648bc0 {
extern float DAT_1437191f8;

float FUN_140648bc0()
{
    return DAT_1437191f8;
}
}   // namespace f4m_140648bc0

// @f4 0x140648bd0
namespace f4m_140648bd0 {
extern float DAT_143719210;

float FUN_140648bd0()
{
    return DAT_143719210;
}
}   // namespace f4m_140648bd0

// @f4 0x140648be0
namespace f4m_140648be0 {
extern float DAT_143719228;

float FUN_140648be0()
{
    return DAT_143719228;
}
}   // namespace f4m_140648be0

// @f4 0x140648bf0
namespace f4m_140648bf0 {
// FUN_140648bf0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140648bf0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140648bf0 {
    uint64_t unk00;  // 00

    void FUN_140648bf0(Inner_140648bf0* a_object);
};

void Object_140648bf0::FUN_140648bf0(Inner_140648bf0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140648bf0

// @f4 0x140648c10
namespace f4m_140648c10 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt108Mask20(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[33] |= 0x20;
    } else {
        fields[33] &= ~0x20;
    }
}
}   // namespace f4m_140648c10

// @f4 0x140648c30
namespace f4m_140648c30 {
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge_140648c30
{
public:
    BitFieldMerge_140648c30* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge_140648c30* BitFieldMerge_140648c30::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}
}   // namespace f4m_140648c30

// @f4 0x140648c50
namespace f4m_140648c50 {
uint64_t FUN_140648c50(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x140);
    *reinterpret_cast<uint16_t*>(arg1 + 0x140) = ((static_cast<uint16_t>(arg2) << static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg4)))) | ((~static_cast<uint16_t>(arg3)) & value1));
    return arg1;
}
}   // namespace f4m_140648c50

// @f4 0x140648c80
namespace f4m_140648c80 {
struct Object;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
};



void FUN_140648c80(Object* apThis, unsigned short auiArg1)
{
	apThis->u140 = apThis->u140 & 0xfff8;
	apThis->u140 = apThis->u140 | (unsigned short)auiArg1;
}
}   // namespace f4m_140648c80

// @f4 0x140648ca0
namespace f4m_140648ca0 {
// FUN_140648ca0: sets or clears flag 0x2000 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_140648ca0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_140648ca0(bool a_set);
};

void Object_140648ca0::FUN_140648ca0(bool a_set)
{
    if (a_set) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace f4m_140648ca0

// @f4 0x140648cc0
namespace f4m_140648cc0 {
struct Obj {
    char m_pad[0xa8];
    int m_value;
};

void FUN_140648cc0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140648cc0

// @f4 0x140648cd0
namespace f4m_140648cd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140648cd0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140648cd0

// @f4 0x140648cf0
namespace f4m_140648cf0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140648cf0(void **item);
};

bool HolderStub::FUN_140648cf0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140648cf0

// @f4 0x140648d30
namespace f4m_140648d30 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140648d30(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140648d30

// @f4 0x140648d50
namespace f4m_140648d50 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140648d50(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140648d50

// @f4 0x140648db0
namespace f4m_140648db0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140648db0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140648db0

// @f4 0x140648df0
namespace f4m_140648df0 {
extern "C" long _InterlockedIncrement(long volatile *);

class NiCamera {
public:
  void *vtbl;
  volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->m_uiRefCount);
  }
  NiPointer(const NiPointer &arPointer) {
    T *pObject = arPointer.m_pObject;
    if (pObject)
      _InterlockedIncrement(&pObject->m_uiRefCount);
    m_pObject = pObject;
  }
  ~NiPointer();
};

class BSParticleShaderCubeEmitter;
class BSParticleShaderProperty {
public:
  char pad[0x70];
  BSParticleShaderCubeEmitter *pEmitter;
};
class BSGeometry {
public:
  char pad[0x138];
  BSParticleShaderProperty *pShaderProperty;
};

class Precipitation {
public:
  struct OcclusionMapData {
    char pad[0x40];
    NiPointer<NiCamera> spCamera;
    char pad48[0x18];
  };
  char pad0[0x10];
  OcclusionMapData kOcclusionData;
  char pad70[0x10];
  BSGeometry *spCurrentPrecip;

  static void RenderOcclusionMap();

private:
  void RenderOcclusionMapImpl(BSParticleShaderCubeEmitter *apEmitter);
  void ComputeProjection(NiPointer<NiCamera> aspCamera) const;
};

struct SkyObjectData {
  char pad[0x20];
  struct Inner {
    char pad[0x48];
    int iCount;
  } *pInner;
};
struct SkyObject {
  char pad[0xfb8];
  SkyObjectData *pData;
};

class Sky {
public:
  static Sky *GetInstance();
  SkyObjectData *GetData() const { return pObject ? pObject->pData : 0; }
  char pad[0x48];
  SkyObject *pObject;
  char pad50[0x50];
  Precipitation *pPrecipitation;
};

struct PrecipSettings {
  char pad[0x2f8];
  float fValue;
};

namespace BSGraphics {
enum SetRenderTargetMode {};
enum ClearDepthStencilTarget {};
class Renderer {
public:
  void SetClearColor(float r, float g, float b, float a);
  void ClearDepthStencil(ClearDepthStencilTarget aeClearFlags);
  void Flush();
  void RestorePreviousClearColor();
};
class RenderTargetManager {
public:
  void AcquireRenderTarget(int aRenderTarget);
  void SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode);
  void SetCurrentDepthStencilTarget(int aDepthStencilTarget, SetRenderTargetMode aMode, int aSlice, bool abUseHTILE);
  void SetCurrentViewportForceToRenderTargetDimensions();
  void ReleaseRenderTarget(int aRenderTarget);
};
}

extern void FUN_141d0b390(BSGraphics::Renderer *self);
extern void FUN_141d0b3b0(BSGraphics::Renderer *self);
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern bool DAT_1459db920;
extern const float DAT_142c48d60;
extern bool DAT_143718b80;
extern PrecipSettings *DAT_146721b70;

// src: PC_PDB_2019 0x140648df0
void Precipitation::RenderOcclusionMap() {
  Sky *pSky = Sky::GetInstance();
  Precipitation *pPrecip = pSky->pPrecipitation;
  if (DAT_1459db920) {
    SkyObjectData *pData = pSky->pObject ? pSky->pObject->pData : 0;
    BSParticleShaderCubeEmitter *pEmitter = 0;
    bool bEmpty = pData && pData->pInner->iCount == 0;
    if (!(0.0f >= DAT_146721b70->fValue) || (bEmpty && pPrecip->spCurrentPrecip)) {
      if (pPrecip->spCurrentPrecip)
        pEmitter = pPrecip->spCurrentPrecip->pShaderProperty->pEmitter;
      pPrecip->RenderOcclusionMapImpl(pEmitter);
    }
  } else {
    if (DAT_143718b80) {
      FUN_141d0b390(&DAT_1461e0900);
      DAT_1461e0900.SetClearColor(DAT_142c48d60, DAT_142c48d60, DAT_142c48d60, DAT_142c48d60);
      DAT_14384fd30.AcquireRenderTarget(0x56);
      DAT_14384fd30.SetCurrentRenderTarget(0, 0x56, (BSGraphics::SetRenderTargetMode)0);
      DAT_14384fd30.SetCurrentDepthStencilTarget(8, (BSGraphics::SetRenderTargetMode)0, 0, false);
      DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
      DAT_1461e0900.ClearDepthStencil((BSGraphics::ClearDepthStencilTarget)3);
      DAT_1461e0900.Flush();
      DAT_1461e0900.RestorePreviousClearColor();
      DAT_14384fd30.ReleaseRenderTarget(0x56);
      FUN_141d0b3b0(&DAT_1461e0900);
      DAT_143718b80 = false;
    }
    pPrecip->ComputeProjection(pPrecip->kOcclusionData.spCamera);
  }
}
}   // namespace f4m_140648df0

// @f4 0x140648f80
namespace f4m_140648f80 {
// Flips the flag at DAT_1459db920 and, when that leaves it clear, sets the byte at DAT_143718b80.
// That second byte is only ever tested against zero and then written back as zero by the routine
// that runs while the first flag is clear, so this leaves a request behind for that routine to
// pick up: the flag is what selects the path, the byte is the one-shot that says the path changed.
// Both globals are moved byte-wide at every site that touches them, are only ever compared against
// zero and are only ever written zero or one, which is what makes them flags rather than counters;
// nothing here says what either one reports on.
// src: reasoned name (flipping the flag and leaving the one-shot is all this function does). The
// shared symbol map names neither global, the function has no owner and touches no string.

extern bool DAT_1459db920;      // flipped here; elsewhere its value selects between two paths
extern bool DAT_143718b80;      // set here; tested and cleared by the routine that handles a clear

void ToggleFlagAndArmOneShot()
{
    bool flipped = DAT_1459db920 == 0;

    DAT_1459db920 = flipped;

    if (!flipped) {
        DAT_143718b80 = 1;
    }
}
}   // namespace f4m_140648f80

// @f4 0x140648fb0
namespace f4m_140648fb0 {
extern uint8_t DAT_1438c9fa8;
extern uint8_t DAT_1438c9fb0;

void FUN_141c91e10(void* object);

void FUN_140648fb0()
{
    bool flag = (DAT_1438c9fb0 == 0);
    DAT_1438c9fb0 = flag;
    FUN_141c91e10(&DAT_1438c9fa8);
}
}   // namespace f4m_140648fb0

// @f4 0x140648fd0
namespace f4m_140648fd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x70];
    void* m70;
    unsigned char m78;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x320];
    Object5* m320;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern Object3* DAT_146721b70;
extern Object4* DAT_146541fc8;
void* FUN_140125320(void*, int);
void* FUN_141b41ed0(void*, Object2*);
void* FUN_141b41fe0(void*);
int FUN_141b42170(void*);
void* FUN_141c96040(void*, void*, unsigned char, unsigned char, int, int, unsigned char, unsigned char, unsigned char);

void FUN_140648fd0(Object* apArg1, Object2* apArg2)
{
    if ((void*)apArg2->m0 != (void*)apArg1->m70)
    {
        FUN_141b41ed0(&apArg1->m70, apArg2);
        FUN_140125320(&apArg1->m78, 0);
        Object3* value1 = DAT_146721b70;
        Object4* value2 = DAT_146541fc8;
        Object5* value3 = value1->m320;
        if ((void*)value3 != (void*)value2)
        {
            Object5* value4 = value3;
            if (value2 != 0)
            {
                _InterlockedIncrement((long*)&value2->m8);
            }
            value1->m320 = (Object5*)value2;
            if (value4 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value4->m8);
                if (count0 == 0)
                {
                    void* vtable = *(void**)value4;
                    ((void(*)(void*))(((void**)vtable)[1]))(value4);
                }
            }
        }
        if (FUN_141b42170(&apArg1->m70) != 0)
        {
            FUN_141c96040((FUN_141b41fe0(&apArg1->m70)), &apArg1->m78, 1, 1, 0, 0, 0, 1, 1);
        }
    }
}
}   // namespace f4m_140648fd0
