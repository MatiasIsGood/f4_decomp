// src/f4staging/f4blk_141ba0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141ba0030
namespace f4m_141ba0030 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b9fcd0(void*, int);

void* FUN_141ba0030(void* apArg1, int apArg2)
{
    FUN_141b9fcd0(apArg1, apArg2);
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
}   // namespace f4m_141ba0030

// @f4 0x141ba00a0
namespace f4m_141ba00a0 {
void* FUN_141ba05a0(void*, void*);

int FUN_141ba00a0(void* apArg1, void* apArg2)
{
    void* result = FUN_141ba05a0(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_141ba00a0

// @f4 0x141ba00d0
namespace f4m_141ba00d0 {
void* FUN_141ba05a0(void*, void*);

int FUN_141ba00d0(void* apArg1, void* apArg2)
{
    void* result = FUN_141ba05a0(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_141ba00d0

// @f4 0x141ba0100
namespace f4m_141ba0100 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_141ba0100(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141ba0100

// @f4 0x141ba0330
namespace f4m_141ba0330 {
struct NiRTTI;
extern const NiRTTI DAT_145c08ee8;

class BSGeometrySegmentData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGeometrySegmentData::GetRTTI() const
{
    return &DAT_145c08ee8;
}
}   // namespace f4m_141ba0330

// @f4 0x141ba0340
namespace f4m_141ba0340 {
struct Record_141ba0340
{
    unsigned __int64 field00, field08;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero_141ba0340(const Record_141ba0340* record)
{
    return record->value == 0;
}
}   // namespace f4m_141ba0340

// @f4 0x141ba0350
namespace f4m_141ba0350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_141ba0350(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_141ba0350

// @f4 0x141ba0360
namespace f4m_141ba0360 {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b9fcd0(ReferencedResourceStorage* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_141b9fcd0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141ba0360

// @f4 0x141ba03b0
namespace f4m_141ba03b0 {
// FUN_141ba03b0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ba03b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141b9ecc0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ba03b0
{
	void*           vtbl;   // 00
	Table_141ba03b0 table;  // 08

	void FUN_141ba03b0(const uint32_t& a_key, void* a_value);
};
void Owner_141ba03b0::FUN_141ba03b0(const uint32_t& a_key, void* a_value)
{
	Table_141ba03b0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141b9ecc0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ba03b0

// @f4 0x141ba0410
namespace f4m_141ba0410 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141b9ecc0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ba0410(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141b9ecc0(a, b, c, d, &value);
}
}   // namespace f4m_141ba0410

// @f4 0x141ba0440
namespace f4m_141ba0440 {
extern "C" {
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, int seed);
    void FUN_141b41ed0(void* dst, const void* src);
    void FUN_141b41e60(void* slot);
}

struct Entry_141ba0440 {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    Entry_141ba0440* next;
};

struct Iter_141ba0440 {
    Entry_141ba0440* cur;
    Entry_141ba0440* end;
};

struct Table_141ba0440 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141ba0440* sentinel;
    uint64_t pad18;
    Entry_141ba0440* entries;
    Iter_141ba0440 RemoveAtImpl(Iter_141ba0440 pos);
};

// Erases an occupied string-valued scatter-table entry and returns the next valid iterator.
// src: PC_PDB_2019 0x141ba0440
Iter_141ba0440 Table_141ba0440::RemoveAtImpl(Iter_141ba0440 pos) {
    Entry_141ba0440* cur = pos.cur;
    if (cur) {
        Entry_141ba0440* next = cur->next;
        if (next) {
            Entry_141ba0440* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                Entry_141ba0440* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                FUN_141b41ed0(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            FUN_141b41e60(&toFree->val);
            ++freeCount;
        }
        bool go = true;
        Entry_141ba0440* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141ba0440 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141ba0440

// @f4 0x141ba0540
namespace f4m_141ba0540 {
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool FUN_141b9ecc0(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool FUN_141ba0540(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* tmp = val;
    return FUN_141b9ecc0(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ba0540

// @f4 0x141ba05a0
namespace f4m_141ba05a0 {
extern "C" void* FUN_141b13f70(void* allocator, uint32_t size, uint32_t align);

struct FUN_1402c0180_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* FUN_141ba05a0(FUN_1402c0180_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = FUN_141b13f70(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace f4m_141ba05a0

// @f4 0x141ba0690
namespace f4m_141ba0690 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_141ba0690(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141ba0690

// @f4 0x141ba0750
namespace f4m_141ba0750 {
// The destructor of IRendererResourceManager: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager();
};

IRendererResourceManager::~IRendererResourceManager()
{
}
}   // namespace f4m_141ba0750

// @f4 0x141ba0760
namespace f4m_141ba0760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIRendererResourceManager@@)
class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager() {}
};

// src: RTTI (slot 0 of IRendererResourceManager's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IRendererResourceManager* object, unsigned int flags)
{
    object->IRendererResourceManager::~IRendererResourceManager();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141ba0760
