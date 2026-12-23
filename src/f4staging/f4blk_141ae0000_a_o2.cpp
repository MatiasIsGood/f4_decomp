// src/f4staging/f4blk_141ae0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141aea010
namespace f4m_141aea010 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
bool FUN_141ad8400(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool FUN_141aea010(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = FUN_141ad8400(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_141aea010

// @f4 0x141aea130
namespace f4m_141aea130 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ad98e0(HashMap_141aea130* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6760(HashMap_141aea130* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea130(HashMap_141aea130* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ad98e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6760(map);
    }
}
}   // namespace f4m_141aea130

// @f4 0x141aea1c0
namespace f4m_141aea1c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea1c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ad9a50(HashMap_141aea1c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6870(HashMap_141aea1c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea1c0(HashMap_141aea1c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ad9a50(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6870(map);
    }
}
}   // namespace f4m_141aea1c0

// @f4 0x141aea250
namespace f4m_141aea250 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ad9bc0(HashMap_141aea250* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6980(HashMap_141aea250* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea250(HashMap_141aea250* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ad9bc0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6980(map);
    }
}
}   // namespace f4m_141aea250

// @f4 0x141aea2e0
namespace f4m_141aea2e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea2e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ad9d30(HashMap_141aea2e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6a90(HashMap_141aea2e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea2e0(HashMap_141aea2e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ad9d30(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6a90(map);
    }
}
}   // namespace f4m_141aea2e0

// @f4 0x141aea370
namespace f4m_141aea370 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea370
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ad9ed0(HashMap_141aea370* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6ba0(HashMap_141aea370* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea370(HashMap_141aea370* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ad9ed0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6ba0(map);
    }
}
}   // namespace f4m_141aea370

// @f4 0x141aea400
namespace f4m_141aea400 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea400
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ada0b0(HashMap_141aea400* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6cb0(HashMap_141aea400* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea400(HashMap_141aea400* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ada0b0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6cb0(map);
    }
}
}   // namespace f4m_141aea400

// @f4 0x141aea490
namespace f4m_141aea490 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea490
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ada270(HashMap_141aea490* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6dc0(HashMap_141aea490* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea490(HashMap_141aea490* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ada270(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6dc0(map);
    }
}
}   // namespace f4m_141aea490

// @f4 0x141aea520
namespace f4m_141aea520 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141ada450(HashMap_141aea520* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae6ed0(HashMap_141aea520* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea520(HashMap_141aea520* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141ada450(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae6ed0(map);
    }
}
}   // namespace f4m_141aea520

// @f4 0x141aea5b0
namespace f4m_141aea5b0 {
struct HashMap_141aea5b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141ada620(HashMap_141aea5b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141ae6fe0(HashMap_141aea5b0* map);

void FUN_141aea5b0(HashMap_141aea5b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141ada620(map, map->entries, keyHash, key, value, &result))
        FUN_141ae6fe0(map);
}
}   // namespace f4m_141aea5b0

// @f4 0x141aea640
namespace f4m_141aea640 {
struct HashMap_141aea640
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141ada7c0(HashMap_141aea640* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141ae70f0(HashMap_141aea640* map);

void FUN_141aea640(HashMap_141aea640* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141ada7c0(map, map->entries, keyHash, key, value, &result))
        FUN_141ae70f0(map);
}
}   // namespace f4m_141aea640

// @f4 0x141aea6d0
namespace f4m_141aea6d0 {
struct MapEntry
{
    const void* key;
    void* value;
    MapEntry* next;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;

    bool FUN_141ada930(MapEntry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void FUN_141ae7200();
    void FUN_141aea6d0(const void* const& key, void* const& value);
};

void PointerTable::FUN_141aea6d0(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    FUN_141b10830(&hashValue, key, 0);
    const uint32_t hash = hashValue;

    bool inserted;
    while (!FUN_141ada930(entries, hash, key, value, &inserted))
    {
        FUN_141ae7200();
    }
}
}   // namespace f4m_141aea6d0

// @f4 0x141aea760
namespace f4m_141aea760 {
struct HashMap_141aea760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141adaaa0(HashMap_141aea760* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141ae7310(HashMap_141aea760* map);

void FUN_141aea760(HashMap_141aea760* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141adaaa0(map, map->entries, keyHash, key, value, &result))
        FUN_141ae7310(map);
}
}   // namespace f4m_141aea760

// @f4 0x141aea7f0
namespace f4m_141aea7f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea7f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141adac40(HashMap_141aea7f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141ae7420(HashMap_141aea7f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141aea7f0(HashMap_141aea7f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141adac40(map, map->entries, hash, key, value, &existed))
    {
        FUN_141ae7420(map);
    }
}
}   // namespace f4m_141aea7f0

// @f4 0x141aeabc0
namespace f4m_141aeabc0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141aeabc0_6e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141ba5830(uint64_t);
class DispatchInterface141aeabc0_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141aeabc0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value151 == 0)) {
        outputValue1 = value151;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value151)->value);
        FUN_141ba5830(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value491 = outputValue1;
        if (!(value491 == 0)) {
            const uint32_t atomicValue591 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value491)->value));
            if (!(atomicValue591 != 0)) {
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value491);
                reinterpret_cast<DispatchInterface141aeabc0_44*>(value491)->Invoke();
            }
        }
    }
    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value711 == value751) {
        return value751;
    } else {
        if (!(value751 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value751)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value751;
        if (value711 == 0) {
            return value751;
        } else {
            const uint32_t atomicValue1011 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value711)->value));
            if (atomicValue1011 != 0) {
                return value751;
            } else {
                const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value711);
                const uint64_t callResult1101 = reinterpret_cast<DispatchInterface141aeabc0_6e*>(value711)->Invoke();
                return callResult1101;
            }
        }
    }
}
}   // namespace f4m_141aeabc0

// @f4 0x141aeae10
namespace f4m_141aeae10 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_141aeae10(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeae10

// @f4 0x141aeaec0
namespace f4m_141aeaec0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_141aeaec0(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeaec0

// @f4 0x141aeafb0
namespace f4m_141aeafb0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_141aeafb0(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeafb0
