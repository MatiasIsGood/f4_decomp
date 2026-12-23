// src/f4staging/f4blk_140620000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140627080
namespace f4m_140627080 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1406264e0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_14062c8f0(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140627080(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1406264e0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_14062c8f0(table);
    }
}
}   // namespace f4m_140627080

// @f4 0x140627110
namespace f4m_140627110 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_140626650(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_14062ca00(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140627110(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_140626650(table, table->entries, hash, key, arg1, arg2)) {
        FUN_14062ca00(table);
    }
}
}   // namespace f4m_140627110

// @f4 0x1406271a0
namespace f4m_1406271a0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1406267f0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_14062cb10(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_1406271a0(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1406267f0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_14062cb10(table);
    }
}
}   // namespace f4m_1406271a0

// @f4 0x140627230
namespace f4m_140627230 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_140626960(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_14062cc20(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140627230(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_140626960(table, table->entries, hash, key, arg1, arg2)) {
        FUN_14062cc20(table);
    }
}
}   // namespace f4m_140627230

// @f4 0x1406272c0
namespace f4m_1406272c0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_140626ad0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_14062cd30(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_1406272c0(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_140626ad0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_14062cd30(table);
    }
}
}   // namespace f4m_1406272c0

// @f4 0x140627350
namespace f4m_140627350 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_140626c40(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_14062ce40(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140627350(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_140626c40(table, table->entries, hash, key, arg1, arg2)) {
        FUN_14062ce40(table);
    }
}
}   // namespace f4m_140627350

// @f4 0x140627690
namespace f4m_140627690 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFixedStringCS>: a BSTArray<BSFixedStringCS, BSScrapArrayAllocator>.
class BSFixedStringCSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFixedStringCSScrapArray* BSFixedStringCSScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSFixedStringCS) */);
    return this;
}
}   // namespace f4m_140627690

// @f4 0x140627700
namespace f4m_140627700 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFixedStringCS, BSScrapArrayAllocator>
class BSFixedStringCSScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFixedStringCSScrapBSTArray* BSFixedStringCSScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSFixedStringCS) */);
    return this;
}
}   // namespace f4m_140627700

// @f4 0x140627f20
namespace f4m_140627f20 {
struct RefPtr {
    void* pointee;
};

void FUN_141b42770(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* FUN_140627f20(RefCountedHolder* self, const RefCountedHolder* rhs, const RefPtr* extra)
{
    self->unk00 = rhs->unk00;
    FUN_141b42770(&self->unk08, extra);
    return self;
}
}   // namespace f4m_140627f20

// @f4 0x140627f50
namespace f4m_140627f50 {
struct RefPtr_140627f50 {
    void* pointee;
};

void FUN_141b41d70(RefPtr_140627f50* self, const RefPtr_140627f50* rhs);

struct RefCountedHolder_140627f50 {
    int64_t unk00;
    RefPtr_140627f50 unk08;
};

RefCountedHolder_140627f50* FUN_140627f50(RefCountedHolder_140627f50* self, const RefCountedHolder_140627f50* rhs, const RefPtr_140627f50* extra)
{
    self->unk00 = rhs->unk00;
    FUN_141b41d70(&self->unk08, extra);
    return self;
}
}   // namespace f4m_140627f50
