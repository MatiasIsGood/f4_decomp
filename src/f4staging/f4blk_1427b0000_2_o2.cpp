// src/f4staging/f4blk_1427b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427b2c70
namespace f4m_1427b2c70 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1427b2c70(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427b2c70

// @f4 0x1427b2d30
namespace f4m_1427b2d30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

namespace Umbra
{
    class Tome
    {
    public:
        int getObjectCount() const;
    };
}

struct Grid_1427b2d30
{
    char pad[0x19000];
    char block[0x200];
    uint32_t* bits;      // 0x19200
    char pad2[0x10];
    int capacity;        // 0x19218

    void FUN_1427b2d30(void* a, Umbra::Tome* c);
};

void FUN_1428af3e0(Grid_1427b2d30* self, Umbra::Tome* c);
void FUN_1427b0630(void* a, void* block);

static void* AllocBits_1427b2d30(int n)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    size_t words = (size_t)(int64_t)(n + 31);
    return FUN_141b0efd0(&DAT_1438cc980, (words * 4) >> 5, 16, true);
}

static void FreeBits_1427b2d30(uint32_t*& p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, true);
}

void Grid_1427b2d30::FUN_1427b2d30(void* a, Umbra::Tome* c)
{
    FUN_1428af3e0(this, c);
    int n = c->getObjectCount();
    FUN_1427b0630(a, block);
    if (capacity < n || !bits) {
        if (bits)
            FreeBits_1427b2d30(bits);
        bits = (uint32_t*)AllocBits_1427b2d30(n);
    }
    capacity = n;
}
}   // namespace f4m_1427b2d30

// @f4 0x1427b2e20
namespace f4m_1427b2e20 {
// src: PC_PDB_2019 0x1427b2e20 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
int32_t FUN_1428a4510(uint8_t*);
uint64_t FUN_1428a7b40(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_1428a9020(uint8_t*, uint64_t);
void FUN_1428af3e0();

void FUN_1427b2e20(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t l28[4];
    int32_t r0;
    uint8_t* r1;
    uint64_t r2;
    FUN_1428af3e0();
    r0 = FUN_1428a4510(a1);
    if (((int32_t)r0 > (int32_t)*(uint32_t*)(self + 0x19030))) {
        if ((*(uint64_t*)(self + 0x19028) != (uint64_t)0)) {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)*(uint64_t*)(self + 0x19028), true);
        }
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        r1 = FUN_141b0efd0(DAT_1438cc980, ((uint64_t)(int64_t)r0 << (uint8_t)0x2), 0x10, true);
        *(uint64_t*)(self + 0x19028) = (uint64_t)r1;
        r2 = FUN_1428a7b40(((uint8_t*)l28), r1, (uint32_t)r0, 0);
        FUN_1428a9020((self + 0x19008), r2);
    }
    *(uint64_t*)(self + 0x19000) = (uint64_t)a2;
    ((uint32_t*)(self + 0x19030))[0] = (uint32_t)r0;
}
}   // namespace f4m_1427b2e20

// @f4 0x1427b2f10
namespace f4m_1427b2f10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Grid_1427b2f10
{
    char pad[0x19000];
    char block[0x200];
    uint32_t* bits;      // 0x19200
    char pad2[0x10];
    int capacity;        // 0x19218

    void FUN_1427b2f10(void* a, void* c);
};

void FUN_1428af450(Grid_1427b2f10* self, void* c);
int FUN_1428a4520(void* c);
void FUN_1427b0630(void* a, void* block);

static void* AllocBits_1427b2f10(int n)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    size_t words = (size_t)(int64_t)(n + 31);
    return FUN_141b0efd0(&DAT_1438cc980, (words * 4) >> 5, 16, true);
}

static void FreeBits_1427b2f10(uint32_t*& p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, true);
}

void Grid_1427b2f10::FUN_1427b2f10(void* a, void* c)
{
    FUN_1428af450(this, c);
    int n = FUN_1428a4520(c);
    FUN_1427b0630(a, block);
    if (capacity < n || !bits) {
        if (bits)
            FreeBits_1427b2f10(bits);
        bits = (uint32_t*)AllocBits_1427b2f10(n);
    }
    capacity = n;
}
}   // namespace f4m_1427b2f10
