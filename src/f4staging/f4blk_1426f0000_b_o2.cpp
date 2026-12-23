// src/f4staging/f4blk_1426f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1426fb010
namespace f4m_1426fb010 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void FUN_1426fb010(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace f4m_1426fb010

// @f4 0x1426fb360
namespace f4m_1426fb360 {
struct Obj_1426fb360 {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* FUN_1426f84f0(Obj_1426fb360* self, uint64_t* slot, uint32_t c, void* arg);

void* target_1426fb360(Obj_1426fb360* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t d = (self->f44 >> 20) & 0x1FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t idx = (a * 3 + b + c) * 3 + d + e;
    return FUN_1426f84f0(self, &self->table[idx], self->f48 & 0x7FF, arg);
}
}   // namespace f4m_1426fb360

// @f4 0x1426fb3e0
namespace f4m_1426fb3e0 {
struct Obj_1426fb360 {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* FUN_1426f84f0(Obj_1426fb360* self, uint64_t* slot, uint32_t c, void* arg);

void* FUN_1426fb3e0(Obj_1426fb360* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t d = (self->f44 >> 20) & 0x1FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t idx = (a * 3 + b + c) * 3 + d + e;
    return FUN_1426f84f0(self, &self->table[idx], self->f48 & 0x7FF, arg);
}
}   // namespace f4m_1426fb3e0

// @f4 0x1426fb4b0
namespace f4m_1426fb4b0 {
namespace BSScript
{
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        uint32_t uiRefCount;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        struct UserFlagInfo { BSFixedString sName; };
        struct VariableInfo { BSFixedString sName; BSFixedString sTypeName; void* pType; };
        struct InitialValueInfo { uint32_t uiVariableIndex; uint32_t uiPad; uint64_t uiType; uint64_t uiValue; };
        struct PropertyInfo { BSFixedString sName; BSFixedString sGroup; BSFixedString sDoc; uint64_t uiInfo[6]; };
        struct StaticFunctionInfo { void* pFunction; };
        struct EmptyStateMemberFunctionInfo { void* pFunction; };
        struct NamedStateInfo
        {
            BSFixedString name;
            uint32_t uiMemberFunctionCount : 9;
            uint32_t uiMemberFunctionOffset : 23;
        };

        const UserFlagInfo* GetUserFlagIter() const { return static_cast<const UserFlagInfo*>(pData); }
        const VariableInfo* GetVariableIter() const { return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount); }
        const InitialValueInfo* GetInitialValueIter() const { return reinterpret_cast<const InitialValueInfo*>(GetVariableIter() + uiVariableCount); }
        const PropertyInfo* GetPropertyIter() const { return reinterpret_cast<const PropertyInfo*>(GetInitialValueIter() + uiInitialValueCount); }
        const StaticFunctionInfo* GetStaticFunctionIter() const { return reinterpret_cast<const StaticFunctionInfo*>(GetPropertyIter() + uiPropertyCount); }
        const EmptyStateMemberFunctionInfo* GetEmptyStateMemberFunctionIter() const { return reinterpret_cast<const EmptyStateMemberFunctionInfo*>(GetStaticFunctionIter() + uiStaticFunctionCount); }
        const NamedStateInfo* GetNamedStateIter() const { return reinterpret_cast<const NamedStateInfo*>(GetEmptyStateMemberFunctionIter() + uiEmptyStateMemberFunctionCount); }

        const NamedStateInfo* FUN_1426f8330(const NamedStateInfo* apFirst, uint32_t auiCount, const char* aspName) const;
        const NamedStateInfo* FindLinkedState(const char* aspName) const;

        BSFixedString sName;
        void* pParentTypeInfo;
        BSFixedString sDocString;
        BSTArrayHeapAllocator kPropertyGroupsAllocator;
        BSTArrayBase kPropertyGroupsBase;
        uint32_t uiPropertyGroupsPad;
        uint32_t eLinkedValid : 2;
        uint32_t bConst : 1;
        uint32_t uiUserFlagCount : 5;
        uint32_t uiVariableCount : 10;
        uint32_t uiVariableUserFlagCount : 6;
        uint32_t uiInitialValueCount : 10;
        uint32_t uiPropertyCount : 10;
        uint32_t uiStaticFunctionCount : 9;
        uint32_t uiEmptyStateMemberFunctionCount : 11;
        uint32_t uiNamedStateCount : 7;
        uint32_t uiInitialState : 7;
        void* pData;
    };
}

// src: PC_PDB_2019 0x1426fb4b0
const BSScript::ObjectTypeInfo::NamedStateInfo* BSScript::ObjectTypeInfo::FindLinkedState(const char* aspName) const
{
    return FUN_1426f8330(GetNamedStateIter(), uiNamedStateCount, aspName);
}
}   // namespace f4m_1426fb4b0

// @f4 0x1426fb590
namespace f4m_1426fb590 {
struct Obj_1426fb590 {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* FUN_1426f84f0(Obj_1426fb590* self, uint64_t* slot, uint32_t d, void* arg);

void* FUN_1426fb590(Obj_1426fb590* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t idx = (a * 3 + b + c) * 3 + e;
    return FUN_1426f84f0(self, &self->table[idx], (self->f44 >> 20) & 0x1FF, arg);
}
}   // namespace f4m_1426fb590

// @f4 0x1426fb600
namespace f4m_1426fb600 {
struct Obj_1426fb590 {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* FUN_1426f84f0(Obj_1426fb590* self, uint64_t* slot, uint32_t d, void* arg);

void* target_1426fb590(Obj_1426fb590* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t idx = (a * 3 + b + c) * 3 + e;
    return FUN_1426f84f0(self, &self->table[idx], (self->f44 >> 20) & 0x1FF, arg);
}
}   // namespace f4m_1426fb600

// @f4 0x1426fb6e0
namespace f4m_1426fb6e0 {
extern "C" void FUN_141b41ed0(void* self, void* ptr);
extern "C" void FUN_14054b350(void* self, void* ptr);

extern "C" void FUN_1426fb6e0(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        FUN_141b41ed0(r8, ptr);
        FUN_14054b350(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_1426fb6e0

// @f4 0x1426fb720
namespace f4m_1426fb720 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_1426fb720(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_1426fb720

// @f4 0x1426fb760
namespace f4m_1426fb760 {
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

    TableEntry* FUN_1426fb760(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1426fb760(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1426fb760

// @f4 0x1426fb7c0
namespace f4m_1426fb7c0 {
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

    TableEntry* FUN_1426fb7c0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1426fb7c0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1426fb7c0

// @f4 0x1426fb820
namespace f4m_1426fb820 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_1426fb820(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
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
}   // namespace f4m_1426fb820

// @f4 0x1426fb8c0
namespace f4m_1426fb8c0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1426fb8c0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1426fb8c0

// @f4 0x1426fb960
namespace f4m_1426fb960 {
extern "C" void FUN_141b41ed0(void* self, void* ptr);
extern "C" void FUN_14054b350(void* self, void* ptr);

extern "C" void FUN_1426fb960(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        FUN_141b41ed0(r8, ptr);
        FUN_14054b350(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_1426fb960

// @f4 0x1426fb9a0
namespace f4m_1426fb9a0 {
struct Obj_1426fb9a0
{
    uint64_t pad;
    uint64_t value;     // 0x8
};

void FUN_141b41ed0(void* dst, Obj_1426fb9a0* src) throw();

void FUN_1426fb9a0(void* self, Obj_1426fb9a0** pp, void* dst, uint64_t* out) throw()
{
    if (*pp)
    {
        FUN_141b41ed0(dst, *pp);
        *out = (*pp)->value;
    }
}
}   // namespace f4m_1426fb9a0

// @f4 0x1426fba10
namespace f4m_1426fba10 {
class Source_1426fba10 {
public:
    virtual void Unk00();
    virtual void* Get();  // slot 1
};
void FUN_141b41fe0(void* object);

// Passes what the source returns (slot 1) to FUN_141b41fe0.
void FUN_1426fba10(void* context, Source_1426fba10** holder)
{
    FUN_141b41fe0((*holder)->Get());
}
}   // namespace f4m_1426fba10

// @f4 0x1426fba30
namespace f4m_1426fba30 {
uint64_t FUN_141b41fe0(uint64_t);

uint64_t FUN_1426fba30(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = (value1 & 0xfffffffffffffffeULL);
    const uint64_t callResult1 = FUN_141b41fe0(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1426fba30

// @f4 0x1426fbb10
namespace f4m_1426fbb10 {
// BSTScatterTableEntry<BSFixedString, uint>: one slot of the hash table.
struct BSFixedStringUintEntry {
    void* key;
    uint32_t value;
    BSFixedStringUintEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uint: the counts of a hash table.
struct BSFixedStringUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUintEntry* FUN_1426fbb10(BSFixedStringUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUintEntry* BSFixedStringUintEntryKernel::FUN_1426fbb10(BSFixedStringUintEntry* entries)
{
    BSFixedStringUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1426fbb10

// @f4 0x1426fbfe0
namespace f4m_1426fbfe0 {
uint64_t FUN_141b41fe0(uint64_t);

uint64_t FUN_1426fbfe0(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = (value1 & 0xfffffffffffffffeULL);
    const uint64_t callResult1 = FUN_141b41fe0(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1426fbfe0
