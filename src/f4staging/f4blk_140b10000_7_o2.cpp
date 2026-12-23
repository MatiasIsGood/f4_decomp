// src/f4staging/f4blk_140b10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b17030
namespace f4m_140b17030 {
extern "C" void* DAT_142d1bd50;
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InitData_140b17030 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" InitData_140b17030* FUN_140b17030(InitData_140b17030* self, uint32_t flags)
{
    self->vtable = &DAT_142d1bd50;
    FUN_141b427e0(&self->unk10);
    FUN_141b41e60(&self->unk08);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b17030

// @f4 0x140b170a0
namespace f4m_140b170a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);
void* FUN_141b41e60(void*);
void* FUN_141b427e0(void*);

Object* FUN_140b170a0(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        FUN_141b111f0(&apArg1->m28, apArg2);
        apArg1->m38 = 0;
    }
    FUN_141b10fc0(&apArg1->m38);
    FUN_141b11250(&apArg1->m28);
    apArg1->m0 = DAT_142d1bd50;
    FUN_141b427e0(&apArg1->m10);
    FUN_141b41e60(&apArg1->m8);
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
}   // namespace f4m_140b170a0

// @f4 0x140b17140
namespace f4m_140b17140 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_1438cc980[];
void* FUN_140b16d10(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b427e0(void*);

void* FUN_140b17140(Object* apArg1, int apArg2)
{
    FUN_140b16d10(&apArg1->m30, apArg2);
    apArg1->m0 = DAT_142d1bd50;
    FUN_141b427e0(&apArg1->m10);
    FUN_141b41e60(&apArg1->m8);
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
}   // namespace f4m_140b17140

// @f4 0x140b171c0
namespace f4m_140b171c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b16ed0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b171c0(void* apArg1, int apArg2)
{
    FUN_140b16ed0(apArg1, apArg2);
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
}   // namespace f4m_140b171c0

// @f4 0x140b172a0
namespace f4m_140b172a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b172a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b172a0

// @f4 0x140b17300
namespace f4m_140b17300 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140b17300(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140b17300(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_140b17300

// @f4 0x140b17360
namespace f4m_140b17360 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_140b17360(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140b17360

// @f4 0x140b17450
namespace f4m_140b17450 {
// Does nothing (an empty override or callback).
void FUN_140b17450()
{
}
}   // namespace f4m_140b17450

// @f4 0x140b17460
namespace f4m_140b17460 {
extern int DAT_145a671a0;
extern unsigned char DAT_145a67198[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcbf90();

void* FUN_140b17460()
{
    if ((DAT_145a671a0 & 1) == 0)
    {
        DAT_145a671a0 = DAT_145a671a0 | 1;
        FUN_141b41d40(DAT_145a67198, "Accept");
        FUN_142936bcc(FUN_142bcbf90);
    }
    return DAT_145a67198;
}
}   // namespace f4m_140b17460

// @f4 0x140b174e0
namespace f4m_140b174e0 {
extern int DAT_145a671b0;
extern unsigned char DAT_145a671a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcbfa0();

void* FUN_140b174e0()
{
    if ((DAT_145a671b0 & 1) == 0)
    {
        DAT_145a671b0 = DAT_145a671b0 | 1;
        FUN_141b41d40(DAT_145a671a8, "LeftStick");
        FUN_142936bcc(FUN_142bcbfa0);
    }
    return DAT_145a671a8;
}
}   // namespace f4m_140b174e0

// @f4 0x140b17620
namespace f4m_140b17620 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b17620(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b17620

// @f4 0x140b17670
namespace f4m_140b17670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b17670(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b17670
