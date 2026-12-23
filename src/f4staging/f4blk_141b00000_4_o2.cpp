// src/f4staging/f4blk_141b00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <stdint.h>
#include <math.h>

// @f4 0x141b04020
namespace f4m_141b04020 {
extern "C" void FUN_141b016c4(void* self, void* param);
extern "C" void* FUN_142936d38(void* dest, int value, size_t size);
extern "C" void* DAT_1438438b0;
extern "C" char DAT_142e0a448;

struct BSDelayEffect_XAPO_141b04020 {
    void* vtable;
    uint8_t unk08[0x28];
    void* ptr30;
    uint8_t unk38[0x95f8];
    void* ptr9630;
    void* ptr9638;
    void* ptr9640;
    void* ptr9648;
};

extern "C" BSDelayEffect_XAPO_141b04020* FUN_141b04020(BSDelayEffect_XAPO_141b04020* self)
{
    FUN_141b016c4(self, &DAT_1438438b0);
    self->vtable = &DAT_142e0a448;
    void* p = &self->ptr30;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->ptr9630 = p;
    self->ptr9638 = p;
    self->ptr9640 = nullptr;
    self->ptr9648 = nullptr;
    FUN_142936d38(&self->ptr30, 0, 0x9600);
    return self;
}
}   // namespace f4m_141b04020

// @f4 0x141b04080
namespace f4m_141b04080 {
// BSOverdrive_XAPO (anonymous namespace): the effect parameters are stored
// directly behind the base object.  src: RTTI (??_7BSOverdrive_XAPO@?A0xd3ae6fc7@@6B@)
struct BSOverdrive_XAPO {
    void* m_pVtable;          // 0x00
    uint8_t pad008[0x28];     // 0x08
    int32_t m_iField30;       // 0x30
    float m_fGain;            // 0x34
    float m_fField38;         // 0x38
    float m_fField3C;         // 0x3c
    float m_fField40;         // 0x40
    float m_fField44;         // 0x44
    float m_fField48;         // 0x48
};

// Vtable of the class and the base-class descriptor.  src: RTTI / reasoned name
extern "C" char DAT_142e0a308[];
extern "C" char DAT_143843050[];

// Base constructor.  src: reasoned name
extern "C" void FUN_141b016c4(void* self, void* descriptor);

// Constructs an overdrive effect with its default parameter set.
// src: RTTI (BSOverdrive_XAPO)
void* FUN_141b04080(BSOverdrive_XAPO* self)
{
    FUN_141b016c4(self, DAT_143843050);
    self->m_pVtable = DAT_142e0a308;
    self->m_iField30 = 0;
    self->m_fGain = 1.0f;
    self->m_fField38 = 1.0f;
    self->m_fField3C = 0.25f;
    self->m_fField40 = 0.75f;
    self->m_fField44 = 2.0f;
    self->m_fField48 = 3.0f;
    return self;
}
}   // namespace f4m_141b04080

// @f4 0x141b040e0
namespace f4m_141b040e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    float m74; // +0x74
    __int64 m78; // +0x78
    int m80; // +0x80
};

extern unsigned char DAT_142e0a3a8[];
extern unsigned char DAT_143843480[];
void FUN_141b016c4(void*, void*);
float FUN_142936c80(float);

void* FUN_141b040e0(Object* apArg1)
{
    FUN_141b016c4(apArg1, DAT_143843480);
    apArg1->m78 = 0x3f800000;
    apArg1->m0 = DAT_142e0a3a8;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m74 = (FUN_142936c80(((*(float*)&apArg1->m70) * 3.1415927f) * 2.0833333e-05f)) * 2.0f;
    return apArg1;
}
}   // namespace f4m_141b040e0

// @f4 0x141b04170
namespace f4m_141b04170 {
extern "C" void FUN_141b00fbc(void* self);
extern "C" void* DAT_142e0a208;

extern "C" void FUN_141b04170(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x4b280;
    for (int i = 7; i >= 0; --i) {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &DAT_142e0a208;
        FUN_141b00fbc(p);
    }
}
}   // namespace f4m_141b04170

// @f4 0x141b041c0
namespace f4m_141b041c0 {
extern "C" void* DAT_142e0a208;
extern "C" void FUN_141b00fbc(void* self);

struct BSCXAPOWrapper_141b041c0 {
    void* vtable;
};

extern "C" void FUN_141b041c0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSCXAPOWrapper_141b041c0* elem = reinterpret_cast<BSCXAPOWrapper_141b041c0*>(p + 0x500);
    int count = 0xF;
    do {
        elem = reinterpret_cast<BSCXAPOWrapper_141b041c0*>(reinterpret_cast<uint8_t*>(elem) - 0x50);
        elem->vtable = &DAT_142e0a208;
        FUN_141b00fbc(elem);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_141b041c0

// @f4 0x141b04220
namespace f4m_141b04220 {
extern "C" void FUN_141b00fbc(void* self);
extern "C" void* DAT_142e0a208;

extern "C" void FUN_141b04220(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = p + 0x880;
    int edi = 0xF;
    void* vtable = &DAT_142e0a208;
    do {
        rbx -= 0x88;
        *reinterpret_cast<void**>(rbx) = vtable;
        FUN_141b00fbc(rbx);
        --edi;
    } while (edi >= 0);
}
}   // namespace f4m_141b04220

// @f4 0x141b042b0
namespace f4m_141b042b0 {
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

void FUN_141b04ae0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141b042b0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141b04ae0(entry, &entry->owner);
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
}   // namespace f4m_141b042b0

// @f4 0x141b043e0
namespace f4m_141b043e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_141b043e0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141b043e0

// @f4 0x141b04430
namespace f4m_141b04430 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b00fbc(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { FUN_141b00fbc(this); }

	void* FUN_141b04430(unsigned int flags);
};

void* BSCXAPOWrapper::FUN_141b04430(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141b04430

// @f4 0x141b04490
namespace f4m_141b04490 {
struct MemoryManager;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct AudioProcessorWrapper
{
    const void* dispatch;
};

extern const void* DAT_142e0a208;
void FUN_141b00fbc(AudioProcessorWrapper* wrapper);

inline void FreeWrapper(AudioProcessorWrapper* wrapper)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, wrapper, false);
}

AudioProcessorWrapper* FUN_141b04490(AudioProcessorWrapper* wrapper, uint32_t flags)
{
    wrapper->dispatch = &DAT_142e0a208;
    FUN_141b00fbc(wrapper);

    if (flags & 1)
        FreeWrapper(wrapper);
    return wrapper;
}
}   // namespace f4m_141b04490

// @f4 0x141b044f0
namespace f4m_141b044f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b00fbc(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { FUN_141b00fbc(this); }

	void* FUN_141b044f0(unsigned int flags);
};

void* BSCXAPOWrapper::FUN_141b044f0(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141b044f0

// @f4 0x141b04550
namespace f4m_141b04550 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b00fbc(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { FUN_141b00fbc(this); }

	void* FUN_141b04550(unsigned int flags);
};

void* BSCXAPOWrapper::FUN_141b04550(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141b04550

// @f4 0x141b045b0
namespace f4m_141b045b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b045b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141b045b0

// @f4 0x141b04620
namespace f4m_141b04620 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b04620(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b04620

// @f4 0x141b04670
namespace f4m_141b04670 {
struct FUN_141b04670_Parameters {
    uint8_t base[8];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

struct FUN_141b04670_Effect {
    uint8_t base[0x9640];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

// Copies the delay, feedback and mix settings from the parameter block into the effect.
void FUN_141b04670(FUN_141b04670_Effect* effect, const FUN_141b04670_Parameters* parameters)
{
    effect->delay = parameters->delay;
    effect->feedback = parameters->feedback;
    effect->mix = parameters->mix;
}
}   // namespace f4m_141b04670

// @f4 0x141b04690
namespace f4m_141b04690 {
struct RangeSource_141b04690
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t start;
    uint32_t unk0c;
    uint32_t low;
    uint32_t high;
};

struct RangeTarget_141b04690
{
    char pad00[0x34];
    uint32_t start;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t high;
    float inverseSpan;
    float ratio;
};

void FUN_141b04690(RangeTarget_141b04690* target, const RangeSource_141b04690* source)
{
    target->start = source->start;
    target->unk38 = source->unk0c;
    target->unk3c = source->low;
    target->high = source->high;

    float span = *(const float*)&source->high - *(const float*)&source->low;
    target->inverseSpan = 1.0f / span;
    target->ratio = *(const float*)&source->high / *(const float*)&source->low;
}
}   // namespace f4m_141b04690

// @f4 0x141b046e0
namespace f4m_141b046e0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	float fc;
	unsigned int u10;
};

struct Object
{
	char pad00[0x70];
	unsigned int u70;
	char pad74[0x4];
	float f78;
	char pad7c[0x4];
	unsigned int u80;
};



void FUN_141b046e0(Object* apThis, Arg1* apArg1)
{
	apThis->u70 = apArg1->u8;
	float v0 = 1.0f / apArg1->fc;
	apThis->f78 = v0;
	unsigned int v1 = apArg1->u10;
	apThis->u80 = v1;
}
}   // namespace f4m_141b046e0

// @f4 0x141b04710
namespace f4m_141b04710 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b04780(void*);

void FUN_141b04710(Object* apArg1)
{
    FUN_141b04780(&apArg1->m8);
}
}   // namespace f4m_141b04710

// @f4 0x141b04720
namespace f4m_141b04720 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141b04720(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141b04720(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141b04720

// @f4 0x141b04780
namespace f4m_141b04780 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_141b04780(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_141b04780

// @f4 0x141b04810
namespace f4m_141b04810 {
void FUN_141aec680();

void FUN_141b04810(void)
{
    FUN_141aec680();
    return;
}
}   // namespace f4m_141b04810

// @f4 0x141b04820
namespace f4m_141b04820 {
void FUN_141aeba70();

void FUN_141b04820(void)
{
    FUN_141aeba70();
    return;
}
}   // namespace f4m_141b04820

// @f4 0x141b04830
namespace f4m_141b04830 {
void FUN_141aec0f0();

void FUN_141b04830(void)
{
    FUN_141aec0f0();
    return;
}
}   // namespace f4m_141b04830

// @f4 0x141b04840
namespace f4m_141b04840 {
void FUN_141aec720();

void FUN_141b04840(void)
{
    FUN_141aec720();
    return;
}
}   // namespace f4m_141b04840

// @f4 0x141b04850
namespace f4m_141b04850 {
void FUN_141aebb10();

void FUN_141b04850(void)
{
    FUN_141aebb10();
    return;
}
}   // namespace f4m_141b04850

// @f4 0x141b04860
namespace f4m_141b04860 {
void FUN_141aec190();

void FUN_141b04860(void)
{
    FUN_141aec190();
    return;
}
}   // namespace f4m_141b04860

// @f4 0x141b04870
namespace f4m_141b04870 {
struct BSCXAPOWrapper;   // src: PDB 1.10.155

// BSCXAPOWrapper* (__cdecl*)(void): creates one of the engine's XAPO wrappers. // src: PDB 1.10.155
typedef BSCXAPOWrapper* (*BSCXAPOFactory)();

// BSTScatterTableEntry<unsigned int, BSCXAPOFactory, BSTScatterTableDefaultKVStorage>: one bucket of the
// unsigned int -> XAPO factory hash map in BSXAudio2AudioEffect. // src: PDB 1.10.155
struct BSCXFactoryMapEntry
{
    unsigned int      key;      // 0x00
    unsigned int      pad04;    // 0x04
    BSCXAPOFactory    value;    // 0x08
    BSCXFactoryMapEntry* pNext; // 0x10  src: PDB 1.10.155
};

// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSCXAPOWrapper* (__cdecl*)(void),
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSCXAPOWrapper* (__cdecl*)(void),
// BSTScatterTableDefaultKVStorage>>>, 8>: the shared scatter table bookkeeping for that map.
// src: PDB 1.10.155
struct BSCXFactoryMapKernel
{
    unsigned int pad00;       // 0x00
    unsigned int uiSize;      // 0x04  src: PDB 1.10.155
    unsigned int uiFree;      // 0x08  src: PDB 1.10.155
    unsigned int uiLastFree;  // 0x0C  src: PDB 1.10.155

    // BSTScatterTableKernel<...>::GetNewEntry // src: PDB 1.10.155
    BSCXFactoryMapEntry* FUN_141b04870(BSCXFactoryMapEntry* apTable);
};

// Takes a free bucket from the table, walking backwards from uiLastFree and wrapping through the whole
// table; caller stores the entry's key and value and links it.
BSCXFactoryMapEntry* BSCXFactoryMapKernel::FUN_141b04870(BSCXFactoryMapEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSCXFactoryMapEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;  // uiSize is a power of two
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_141b04870

// @f4 0x141b04940
namespace f4m_141b04940 {
struct BufferHolder_141b04940
{
    uint32_t buffer[0x258c];       
    uint32_t* bufferPtr;           
    uint64_t unk9638;              
    uint64_t unk9640;              
    uint32_t count;                
    uint32_t mode;                 
};

struct AudioInfo_141b04940
{
    uint8_t unk00;                 
    uint8_t unk01;                 
    uint16_t channels;             
    uint32_t sampleRate;           
};

void FUN_141b029b0(BufferHolder_141b04940* holder, uint32_t arg2, AudioInfo_141b04940** info, uint32_t arg4, uint32_t arg5);

void FUN_141b04940(BufferHolder_141b04940* holder, uint32_t arg2, AudioInfo_141b04940** info, uint32_t arg4, uint32_t arg5)
{
    AudioInfo_141b04940* audio;
    if (arg2 != 0 && info != 0 && (audio = *info) != 0 &&
        audio->channels <= 2 && audio->sampleRate <= 48000 && holder->count != 0)
    {
        size_t pos = audio->channels * holder->count * audio->sampleRate / 1000;
        holder->bufferPtr = &holder->buffer[pos + 12];
        holder->mode = audio->channels;
    }
    else
    {
        holder->mode = 0;
        holder->bufferPtr = &holder->buffer[12];
    }
    FUN_141b029b0(holder, arg2, info, arg4, arg5);
}
}   // namespace f4m_141b04940

// @f4 0x141b049f0
namespace f4m_141b049f0 {
uint64_t FUN_141b029b0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141b049f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
            const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x2);
            *reinterpret_cast<uint32_t*>(arg1 + 0x30) = static_cast<uint32_t>(value2);
            return FUN_141b029b0(arg1, arg2, arg3, arg4);
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
        return FUN_141b029b0(arg1, arg2, arg3, arg4);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return FUN_141b029b0(arg1, arg2, arg3, arg4);
}
}   // namespace f4m_141b049f0

// @f4 0x141b04a20
namespace f4m_141b04a20 {
// The audio format block of the Windows SDK (the leading fields used here).
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;        // 0x00
    unsigned short nChannels;         // 0x02
    unsigned long nSamplesPerSec;     // 0x04
    unsigned long nAvgBytesPerSec;    // 0x08
    unsigned short nBlockAlign;       // 0x0c
    unsigned short wBitsPerSample;    // 0x0e
    unsigned short cbSize;            // 0x10
};

// src: PC_PDB_2019 (XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS: the buffer parameters an audio processing object is locked with)
struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS
{
    const tWAVEFORMATEX* pFormat;      // 0x00
    unsigned int MaxFrameCount;       // 0x08
};

// The audio processing object base of the XAudio2 SDK.
class CXAPOBase
{
public:
    virtual ~CXAPOBase();
    virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

    char cData08[0x68];
};

namespace
{
    // src: PC_PDB_2019 (BSStateVariableFilter_XAPO: a state variable filter effect; field names assumed)
    class BSStateVariableFilter_XAPO : public CXAPOBase
    {
    public:
        virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
            unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

        float fFrequency;         // 0x70
        float fFrequencyCoef;     // 0x74
        char cData78[4];
        unsigned int uiChannels;  // 0x7c
    };

    // Takes the channel count (at most 8) and the sample rate of the input format, and sets the filter's frequency
    // coefficient 2 sin(pi f / rate); without an input it assumes 48000 Hz.
    // src: PC_PDB_2019 0x141b04a20
    long BSStateVariableFilter_XAPO::LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
    {
        if (auiInputParamCount && apInputParams)
        {
            const unsigned short usChannels = apInputParams->pFormat->nChannels;
            uiChannels = usChannels < 8 ? usChannels : 8;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f / static_cast<float>(apInputParams->pFormat->nSamplesPerSec)) * 2.0f;
        }
        else
        {
            uiChannels = 0;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f * (1.0f / 48000.0f)) * 2.0f;
        }
        return CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
    }
}
}   // namespace f4m_141b04a20

// @f4 0x141b04ae0
namespace f4m_141b04ae0 {
// Does nothing (an empty override or callback).
void FUN_141b04ae0()
{
}
}   // namespace f4m_141b04ae0

// @f4 0x141b04af0
namespace f4m_141b04af0 {
struct AudioProcessBuffer {
    float* samples;
    unsigned flags;
    unsigned validFrames;
};

struct EchoEffect {
    char processorState[0x30];
    float delay[9600];
    float* delayEnd;
    float* cursor;
    float wetGain;
    float feedback;
    unsigned delayFrames;
    unsigned channels;
};

void FUN_141b04af0(EchoEffect* effect, unsigned inputCount, const AudioProcessBuffer* inputs,
                   unsigned, AudioProcessBuffer*, int enabled)
{
    if (!enabled || !inputCount || !inputs || inputs->flags != 1 || !effect->channels)
        return;

    float* sample = inputs->samples;
    float* end = sample + inputs->validFrames * effect->channels;
    for (; sample < end; ++sample) {
        if (effect->cursor == effect->delayEnd)
            effect->cursor = effect->delay;
        float delayed = *effect->cursor;
        float input = *sample;
        float output = delayed * effect->wetGain;
        float next = delayed * effect->feedback + input;
        *effect->cursor = next >= 1.0f ? 1.0f : next;
        output += input;
        *sample = output >= 1.0f ? 1.0f : output;
        ++effect->cursor;
    }
}
}   // namespace f4m_141b04af0
