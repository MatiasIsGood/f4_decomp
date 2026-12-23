// src/f4staging/f4blk_141b20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b2e1e0
namespace f4m_141b2e1e0 {
struct Record_141b2e1e0
{
    unsigned int current;
    unsigned int initial;
    unsigned __int64 field08;
    unsigned int first;
    unsigned int second;
};

// src: reasoned - restores the initial value and clears the final pair of fields.
void ResetRecordValues(Record_141b2e1e0* record)
{
    record->current = record->initial;
    record->first = 0;
    record->second = 0;
}
}   // namespace f4m_141b2e1e0

// @f4 0x141b2e330
namespace f4m_141b2e330 {
struct RangeSettings
{
    unsigned char prefix[0x74];
    float primaryUpper;
    float primaryLower;
    unsigned char secondaryState[0x14];
    float secondaryUpper;
    float secondaryLower;

    void FUN_141b2e330(float lower, float upper, bool primary);
};

void RangeSettings::FUN_141b2e330(float lower, float upper, bool primary)
{
    if (primary)
    {
        primaryLower = lower;
        primaryUpper = upper;
    }
    else
    {
        secondaryLower = lower;
        secondaryUpper = upper;
    }
}
}   // namespace f4m_141b2e330

// @f4 0x141b2e360
namespace f4m_141b2e360 {
// src: PC_PDB_2019 0x141b2e360
extern volatile float DAT_1438465d0;
extern volatile float DAT_1438465e8;
struct BSGamepadDevice {
    uint8_t pad0[0x70];
    float f70, f74, f78;
    uint8_t pad7c[0x10];
    float f8c, f90, f94;
    void RestoreDirectionRepeatRates(bool b);
};

void BSGamepadDevice::RestoreDirectionRepeatRates(bool b)
{
    float* p = &this->f70;
    if (!b) p = &this->f8c;
    float y = DAT_1438465e8;
    float x = DAT_1438465d0;
    p[2] = x;
    p[1] = y;
}
}   // namespace f4m_141b2e360

// @f4 0x141b2e390
namespace f4m_141b2e390 {
struct GamepadDevice;

// src: reasoned name (converts the raw thumbstick axes to normalized floats)
void NormalizeThumbstick(GamepadDevice* device, int rawX, int rawY, float* x, float* y)
{
    float axis = rawX * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *x = axis;
    axis = rawY * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *y = axis;
}
}   // namespace f4m_141b2e390

// @f4 0x141b2e5a0
namespace f4m_141b2e5a0 {
// Maps value from the range [inMin, inMax] onto [outMin, outMax] linearly.  src: reasoned name
float RemapRange(float outMin, float outMax, float inMin, float inMax, float value)
{
    return (value - inMin) / (inMax - inMin) * (outMax - outMin) + outMin;
}
}   // namespace f4m_141b2e5a0

// @f4 0x141b2e5d0
namespace f4m_141b2e5d0 {
extern float DAT_142c48d60;

float FUN_141b2e5d0(float start, float end, float value)
{
    float ratio = (value - start) / (end - start);
    if (ratio > 0.0f)
    {
        if (ratio >= DAT_142c48d60)
            return DAT_142c48d60;
    }
    else
    {
        ratio = 0.0f;
    }
    return ratio;
}
}   // namespace f4m_141b2e5d0

// @f4 0x141b2e600
namespace f4m_141b2e600 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141b2e600(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141b2e600

// @f4 0x141b2e6c0
namespace f4m_141b2e6c0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b427e0(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_141b2e6c0(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b427e0(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_141b2e6c0

// @f4 0x141b2e9f0
namespace f4m_141b2e9f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_141b2ef10(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141b2e9f0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141b2ef10(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141b2e9f0

// @f4 0x141b2eab0
namespace f4m_141b2eab0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct FixedString
{
    const char* text;
};

struct ScatterEntry
{
    FixedString key;
    void* value;
    ScatterEntry* next;
};

void FUN_141b2ef20(ScatterEntry* entry, void** value);
void FUN_141b427e0(FixedString* key);

inline void ReleaseStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, storage, false);
}

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void FUN_141b2eab0();
};

void ScatterTable::FUN_141b2eab0()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                FUN_141b2ef20(entry, &entry->value);
                entry->next = 0;
                FUN_141b427e0(&entry->key);
            }
        }
        ReleaseStorage(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeSlotHint = 0;
        return;
    }
    capacity = 0;
    freeCount = 0;
    freeSlotHint = 0;
}
}   // namespace f4m_141b2eab0

// @f4 0x141b2ebf0
namespace f4m_141b2ebf0 {
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual void unknown000();
    uint8_t unknown008[0x10];
    uint8_t unknown018;
    uint8_t unknown019[0x2f];
    uint8_t unknown048;
};

void FUN_141b2ffb0(void* object);
void FUN_141b2eab0(void* object);
void FUN_141b2e9f0(void* object);

void FUN_141b2ebf0(BSInputDevice* object)
{
    object->BSInputDevice::BSInputDevice();
    FUN_141b2ffb0(object);
    FUN_141b2eab0(&object->unknown048);
    FUN_141b2e9f0(&object->unknown018);
}
}   // namespace f4m_141b2ebf0

// @f4 0x141b2ec20
namespace f4m_141b2ec20 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b2ec20(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b2ec20

// @f4 0x141b2ec70
namespace f4m_141b2ec70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b2ec70(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b2ec70

// @f4 0x141b2ecc0
namespace f4m_141b2ecc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_141b2ecc0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b427e0(apArg1, apArg2);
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
}   // namespace f4m_141b2ecc0

// @f4 0x141b2ed20
namespace f4m_141b2ed20 {
extern const unsigned char DAT_142e0db18[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSGamepadDevice;  // src: PDB 1.10.155

void FUN_141b2ffb0(BSGamepadDevice* self);  // BSInputDevice::ClearButtonMap  // src: PDB 1.10.155
void FUN_141b2eab0(void* table);            // ~BSTScatterTableBase<BSFixedStringCS,unsigned int>  // src: PDB 1.10.155
void FUN_141b2e9f0(void* table);            // ~BSTScatterTableBase<unsigned int,InputButton*>  // src: PDB 1.10.155
void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// Opaque storage for one of the scatter tables embedded in the device. // src: PDB 1.10.155
struct BSTScatterTableStorage
{
    char data[0x30];
};

// BSGamepadDevice from the PDB class layout. // src: PDB 1.10.155
struct BSGamepadDevice
{
    const unsigned char* vftable;         // +0x00
    char pad08[0x10];                     // +0x08
    BSTScatterTableStorage deviceButtons;     // +0x18
    BSTScatterTableStorage buttonNameIDMap;   // +0x48
};

// BSGamepadDevice::`scalar deleting destructor' (virtual slot 4)  // src: PDB 1.10.155
BSGamepadDevice* FUN_141b2ed20(BSGamepadDevice* self, int flags)
{
    self->vftable = DAT_142e0db18;

    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->buttonNameIDMap);
    FUN_141b2e9f0(&self->deviceButtons);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_141b2ed20

// @f4 0x141b2eda0
namespace f4m_141b2eda0 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b2eda0(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b2eda0

// @f4 0x141b2ee20
namespace f4m_141b2ee20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b2ee20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b2ee20

// @f4 0x141b2ee60
namespace f4m_141b2ee60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b2ee60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b2ee60

// @f4 0x141b2eec0
namespace f4m_141b2eec0 {
class BSGamepadDevice;

void FUN_141b2eec0(BSGamepadDevice*)
{
}
}   // namespace f4m_141b2eec0

// @f4 0x141b2eed0
namespace f4m_141b2eed0 {
// src: reasoned layout from this function
struct Object_141b2eed0 {
    char unk00[0xc];
    int id;            // 0c
    char unk10[0x9c];
    bool enabled;      // ac
};

// src: reasoned; true when enabled with a valid id. Name unknown.
bool FUN_141b2eed0(const Object_141b2eed0* object)
{
    return object->enabled && object->id != -1;
}
}   // namespace f4m_141b2eed0

// @f4 0x141b2eef0
namespace f4m_141b2eef0 {
class BSInputDevice;

bool FUN_141b2eef0(const BSInputDevice*)
{
    return true;
}
}   // namespace f4m_141b2eef0

// @f4 0x141b2ef00
namespace f4m_141b2ef00 {
class BSGamepadDevice;

bool FUN_141b2ef00(const BSGamepadDevice*)
{
    return false;
}
}   // namespace f4m_141b2ef00

// @f4 0x141b2ef10
namespace f4m_141b2ef10 {
// Does nothing (an empty override or callback).
void FUN_141b2ef10()
{
}
}   // namespace f4m_141b2ef10

// @f4 0x141b2ef20
namespace f4m_141b2ef20 {
// Does nothing (an empty override or callback).
void FUN_141b2ef20()
{
}
}   // namespace f4m_141b2ef20

// @f4 0x141b2ef30
namespace f4m_141b2ef30 {
void* FUN_141b2ef30(void* value)
{
    return value;
}
}   // namespace f4m_141b2ef30

// @f4 0x141b2ef40
namespace f4m_141b2ef40 {
void* FUN_141b2ef40(void* value)
{
    return value;
}
}   // namespace f4m_141b2ef40

// @f4 0x141b2ef50
namespace f4m_141b2ef50 {
void* FUN_141b2ef50(void* value)
{
    return value;
}
}   // namespace f4m_141b2ef50

// @f4 0x141b2ef60
namespace f4m_141b2ef60 {
// Returns its argument unchanged.
void* FUN_141b2ef60(void* object)
{
    return object;
}
}   // namespace f4m_141b2ef60

// @f4 0x141b2ef70
namespace f4m_141b2ef70 {
extern char DAT_143846610;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b2ef70() const;
};

const void* BGSProcedureRangeExecState::FUN_141b2ef70() const
{
    return &DAT_143846610;
}
}   // namespace f4m_141b2ef70

// @f4 0x141b2ef80
namespace f4m_141b2ef80 {
extern char DAT_143846614;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b2ef80() const;
};

const void* BGSProcedureRangeExecState::FUN_141b2ef80() const
{
    return &DAT_143846614;
}
}   // namespace f4m_141b2ef80

// @f4 0x141b2ef90
namespace f4m_141b2ef90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b2ef90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b2ef90

// @f4 0x141b2efa0
namespace f4m_141b2efa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b2efa0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b2efa0

// @f4 0x141b2efb0
namespace f4m_141b2efb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b2efb0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b2efb0

// @f4 0x141b2efc0
namespace f4m_141b2efc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b2efc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b2efc0

// @f4 0x141b2efd0
namespace f4m_141b2efd0 {
class BSGamepadDevice;

void FUN_141b2efd0(BSGamepadDevice*)
{
}
}   // namespace f4m_141b2efd0

// @f4 0x141b2efe0
namespace f4m_141b2efe0 {
class BSGamepadDevice;

void FUN_141b2efe0(BSGamepadDevice*)
{
}
}   // namespace f4m_141b2efe0

// @f4 0x141b2eff0
namespace f4m_141b2eff0 {
// src: reasoned layout: two floats at +4 and +8
struct Object_141b2eff0 {
    unsigned int unk00;  // 00
    float second;        // 04
    float first;         // 08
};

// src: reasoned; stores the two values (the first at +8, the second at +4). Name unknown.
void FUN_141b2eff0(Object_141b2eff0* object, float first, float second)
{
    object->first = first;
    object->second = second;
}
}   // namespace f4m_141b2eff0
