// src/f4staging/f4blk_140eb0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
#include "Actor.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"

// @f4 0x140eb7140
namespace f4m_140eb7140 {
// src: PC_PDB_2019 0x140eb7140

enum
{
    kFormType_ACHR = 0x41
};

// A 16-byte aligned point, the way the engine stores world positions.
struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;
};

struct TESObjectREFR
{
    uint8_t pad_formType[0x1a];
    uint8_t formType;                   // 0x1a
    uint8_t pad_position[0xd0 - 0x1b];
    NiPoint3A position;                 // 0xd0
};

// The value of an empty actor handle.
extern uint32_t DAT_1438cce04;
// The smallest reach used when picking an object up.
extern float DAT_143758d90;

struct PlayerCharacter
{
    uint8_t pad_position[0xd0];
    NiPoint3A position;                 // 0xd0
    uint8_t pad_command[0xb1c - 0xe0];
    uint32_t hActorDoingPlayerCommand;  // 0xb1c
    uint8_t pad_type[0xb28 - 0xb20];
    uint32_t eCommandType;              // 0xb28
    uint8_t pad_pickup[0xcd4 - 0xb2c];
    float fPickupDistance;              // 0xcd4

    bool ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const;
};

bool PlayerCharacter::ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const
{
    bool bCloseEnough = false;

    // Reachable when the actor is carrying out a pick-up command, or when the
    // target is a character reference.
    if (apRef && ((this->hActorDoingPlayerCommand != DAT_1438cce04 && this->eCommandType == 6)
                  || (apRef->formType == kFormType_ACHR ? apRef : (TESObjectREFR const*)0)))
    {
        // Offset of the target from the player, as a whole 16-byte vector.
        __m128 vDelta = _mm_sub_ps(_mm_load_ps(&apRef->position.x), _mm_load_ps(&this->position.x));
        NiPoint3A delta;
        _mm_store_ps(&delta.x, vDelta);

        // Reach is the larger of the player's pick-up distance and the base reach.
        float fMax = DAT_143758d90 > this->fPickupDistance ? DAT_143758d90 : this->fPickupDistance;

        float fSqrDist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (fSqrDist <= fMax * fMax)
            bCloseEnough = true;
    }

    return bCloseEnough;
}
}   // namespace f4m_140eb7140

// @f4 0x140eb72d0
namespace f4m_140eb72d0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb72d0
void PlayerCharacter::AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        ++pfriendfact.usFriendCounts[aeRelationshipLevel];
        FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
    }
}
}   // namespace f4m_140eb72d0

// @f4 0x140eb7400
namespace f4m_140eb7400 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb7400
void PlayerCharacter::RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        if (pfriendfact.usFriendCounts[aeRelationshipLevel]) {
            --pfriendfact.usFriendCounts[aeRelationshipLevel];
            FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
        }
    }
}
}   // namespace f4m_140eb7400

// @f4 0x140eb7540
namespace f4m_140eb7540 {
struct Form_140eb7540
{
    bool HasFlag15() const { return (flags >> 15) & 1; }

    char pad00[0x58];
    uint32_t flags;                     // 0x58
};

struct Counts_140eb7540
{
    uint16_t count[4];
};

struct HashEntry_140eb7540
{
    Form_140eb7540* key;                // 0x00
    Counts_140eb7540 value;             // 0x08
    HashEntry_140eb7540* next;          // 0x10: null when the slot is empty
};

struct HashTable_140eb7540
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04: power of two
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    HashEntry_140eb7540* sentinel;      // 0x10: end of a chain
    uint64_t pad18;
    HashEntry_140eb7540* entries;       // 0x20
};

void FUN_141b10830(uint32_t* hash, Form_140eb7540* key, uint32_t seed);
int FUN_140588d30(uint32_t index);

inline HashEntry_140eb7540* Find_140eb7540(HashTable_140eb7540* table, HashEntry_140eb7540* entries, uint32_t hash, Form_140eb7540* key)
{
    HashEntry_140eb7540* result = 0;
    if (entries)
    {
        HashEntry_140eb7540* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Owner_140eb7540
{
    char pad000[0x6d0];
    HashTable_140eb7540 table;          // 0x6d0

    int FUN_140eb7540(Form_140eb7540* form);
};

int Owner_140eb7540::FUN_140eb7540(Form_140eb7540* form)
{
    int result = 0;
    if (form && form->HasFlag15())
    {
        Counts_140eb7540 counts = {};
        uint32_t hash;
        FUN_141b10830(&hash, form, 0);
        HashEntry_140eb7540* found = Find_140eb7540(&table, table.entries, hash, form);
        if (found)
            counts = found->value;
        for (uint32_t i = 0; i < 4; ++i)
        {
            if (counts.count[i] > 0)
                result = FUN_140588d30(i);
        }
    }
    return result;
}
}   // namespace f4m_140eb7540

// @f4 0x140eb7620
namespace f4m_140eb7620 {
struct TESNPC;

struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct PlayerCharacter
{
    bool IsFriendAnOwner(TESForm* apOwner, int aiValue) const; // src: PC_PDB_2019 0x140eb7620
};

struct PlayerCharacterVTable
{
    uint8_t pad0[0x850];
    bool (*IsInFaction)(PlayerCharacter* apSelf, TESFaction* apFaction);
};

extern Actor* DAT_145aa4388;
TESNPC* FUN_140da4320(Actor* apActor);
int FUN_140eb7540(const PlayerCharacter* apSelf, TESFaction* apFaction);
int FUN_140588ca0(const TESNPC* apFirst, const TESNPC* apSecond);

// src: PC_PDB_2019 0x140eb7620
bool PlayerCharacter::IsFriendAnOwner(TESForm* apOwner, int aiValue) const
{
    bool result = false;
    if (apOwner != nullptr)
    {
        if (apOwner == reinterpret_cast<TESForm*>(FUN_140da4320(DAT_145aa4388)))
        {
            result = true;
        }
        else if (apOwner->formType == 14)
        {
            int value = FUN_140eb7540(this, reinterpret_cast<TESFaction*>(apOwner));
            if (value > 1 && aiValue <= value)
                result = true;
            else
                result = reinterpret_cast<PlayerCharacterVTable*>(*reinterpret_cast<void**>(const_cast<PlayerCharacter*>(this)))
                    ->IsInFaction(const_cast<PlayerCharacter*>(this), reinterpret_cast<TESFaction*>(apOwner));
        }
        else
        {
            int value = FUN_140588ca0(FUN_140da4320(DAT_145aa4388), reinterpret_cast<TESNPC*>(apOwner));
            int cmpValue = value;
            if (value > 1)
            {
                if (aiValue <= cmpValue)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140eb7620

// @f4 0x140eb7830
namespace f4m_140eb7830 {
// src: PC_PDB_2019 0x140eb7830 (the map-marker lock: BSSpinLock MapMarkerLock)
extern BSSpinLock DAT_145ac7c28;

// BSTArray<T, BSTArrayHeapAllocator>: only the part this function uses.
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

// src: PC_PDB_2019 0x140eb7830 (class PlayerCharacter, 3,600 bytes; CurrentMapMarkers at +0x738)
class PlayerCharacter {
public:
    void ClearMapMarkerArray();

    char pad0[0x738];
    BSTArray<uint32_t> CurrentMapMarkers;  // BSPointerHandle<TESObjectREFR> elements
};

// src: PC_PDB_2019 0x140eb7830
void PlayerCharacter::ClearMapMarkerArray()
{
    DAT_145ac7c28.Lock();
    CurrentMapMarkers.Clear();
    DAT_145ac7c28.Unlock();
}
}   // namespace f4m_140eb7830

// @f4 0x140eb78b0
namespace f4m_140eb78b0 {
extern "C" {
extern BSSpinLock DAT_145ac7c28;
void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
void FUN_140ecbd00(void* sub, void* arg);
}

struct _140eb78b0_AutoLock {
    BSSpinLock* lock;
    _140eb78b0_AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(l, 0); }
    ~_140eb78b0_AutoLock() {
        uint32_t old = lock->lockCount;
        uint32_t next = old - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct _LockedUpdater_140eb78b0 {
    uint8_t pad00[0x738];
    uint8_t sub[8];

    void UpdateLocked_140eb78b0(void* arg);
};

// Acquires global spin-lock and updates member subobject via FUN_140ecbd00.
// src: reasoned name
void _LockedUpdater_140eb78b0::UpdateLocked_140eb78b0(void* arg) {
    _140eb78b0_AutoLock guard(&DAT_145ac7c28);
    FUN_140ecbd00(sub, arg);
}
}   // namespace f4m_140eb78b0

// @f4 0x140eb7920
namespace f4m_140eb7920 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Projectile : public TESObjectREFR {
public:
  void Kill();
};
class GrenadeProjectile : public Projectile {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}

};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static ProjectileHandle CreateHandle(T *apObject);
  static bool GetSmartPointer(ProjectileHandle &arHandle, NiPointer<T> &arspPointer);
};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileManager;
extern unsigned DAT_1438cce04;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned Add(const T &arItem) {
    unsigned uiCapacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (uiIndex != unsigned(-1))
      new (&static_cast<T *>(this->data)[uiIndex]) T(arItem);
    return uiIndex;
  }
  T &operator[](unsigned auiIndex) { return static_cast<T *>(this->data)[auiIndex]; }
  unsigned QSize() const { return this->size; }
};

extern float DAT_142c4b1f0;
class FindReplacementSlotFunctor {
public:
  FindReplacementSlotFunctor() : uiSlot(0xffffffff), fValue(DAT_142c4b1f0) {}
  unsigned uiSlot;
  float fValue;
};
static __forceinline ProjectileHandle GetHandle(Projectile *apRune) {
  if (!(apRune->refCount & 0x3ff))
    return ProjectileHandle(DAT_1438cce04);
  return ProjectileManager::CreateHandle(apRune);
}
class PlayerCharacter {
public:
  void TrackRune(GrenadeProjectile *apRune);
  template <class F> void ForEachRune(F &aFunctor) const;
  char pad[0x768];
  BSTArray<ProjectileHandle, BSTArrayHeapAllocator> RunesCast;
};
class MagicFormulas {
public:
  static unsigned CalcMaxPlayerRunes();
};

// src: PC_PDB_2019 0x140eb7920
void PlayerCharacter::TrackRune(GrenadeProjectile *apRune) {
  if (apRune) {
    ProjectileHandle hnewRune;
    hnewRune = GetHandle(apRune);
    if (RunesCast.QSize() < MagicFormulas::CalcMaxPlayerRunes()) {
      RunesCast.Add(hnewRune);
    } else if (RunesCast.QSize()) {
      FindReplacementSlotFunctor findReplacementSlot;
      ForEachRune(findReplacementSlot);
      unsigned uiSlot = findReplacementSlot.uiSlot;
      ProjectileHandle &old = RunesCast[uiSlot];
      if (hnewRune.value != old.value) {
        NiPointer<Projectile> spoldRune;
        ProjectileManager::GetSmartPointer(old, spoldRune);
        Projectile *pOldRune = spoldRune.ptr;
        if (pOldRune)
          pOldRune->Kill();
        RunesCast[uiSlot] = hnewRune;
        if (pOldRune)
          pOldRune->Release();
      }
    }
  }
}
}   // namespace f4m_140eb7920

// @f4 0x140eb7b40
namespace f4m_140eb7b40 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    void ClearCachedFactionFightReaction(bool abAll) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: hAssumedIdentity at 0xcec)
class PlayerCharacter : public Actor
{
public:
    bool ClearAssumedIdentity(Actor* apActorMatch);

    Actor* GetAssumedIdentity() const
    {
        NiPointer<Actor> spIdentity;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAssumedIdentity, spIdentity);
        return spIdentity;
    }

    char cPlayerData[0xcec - 0x30];
    BSPointerHandle<Actor> hAssumedIdentity;   // 0xcec
};

// Drops the identity the player assumed (only when it is the given actor, unless none is given).
// src: PC_PDB_2019 0x140eb7b40
bool PlayerCharacter::ClearAssumedIdentity(Actor* apActorMatch)
{
    bool bCleared = false;
    Actor* pIdentity = GetAssumedIdentity();
    if (pIdentity && (!apActorMatch || apActorMatch == pIdentity))
    {
        hAssumedIdentity = DAT_1438cce04;
        ClearCachedFactionFightReaction(true);
        bCleared = true;
    }
    return bCleared;
}
}   // namespace f4m_140eb7b40

// @f4 0x140eb7bf0
namespace f4m_140eb7bf0 {
void FUN_140023870(void* self, void** out);

struct RefCountedSubobject_140eb7bf0 {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct RefCountedNode_140eb7bf0 {
    unsigned char unk00[0x20];
    RefCountedSubobject_140eb7bf0 subobject;
};

RefCountedNode_140eb7bf0* FUN_140eb7bf0(void* self)
{
    RefCountedNode_140eb7bf0* result = 0;
    FUN_140023870((char*)self + 0xcec, (void**)&result);
    if (result != 0) {
        RefCountedSubobject_140eb7bf0* subobject = &result->subobject;
        int remaining = _InterlockedDecrement(&subobject->refCount);
        if ((remaining & 0x3ff) == 0)
            subobject->unk08();
    }
    return result;
}
}   // namespace f4m_140eb7bf0

// @f4 0x140eb7ce0
namespace f4m_140eb7ce0 {
struct Actor;
struct ActorValues;

struct ActorValueDispatch
{
    void* destroy;
    float (*read)(ActorValues*, Actor*);
};

struct ActorValues
{
    const ActorValueDispatch* dispatch;
};

struct Actor
{
    unsigned char actorState[0x16c];
    uint32_t actorFlags;

    bool HasProtectedFlag() const
    {
        return (actorFlags >> 27) & 1;
    }
};

struct PlayerState
{
    unsigned char state[0xd8];
    Actor* player;
};

struct DifficultyContext;

struct ActorValueSystem
{
    unsigned char systemState[0x58];
    ActorValues values;

    void FUN_140eb7ce0(Actor* actor, float change);
};

extern bool DAT_145ac7bb5;
extern bool DAT_145ac7bb4;
extern DifficultyContext* DAT_145aa4388;
extern int32_t DAT_143795c60;
extern bool DAT_143795de0;

PlayerState* FUN_14006b1f0();
void FUN_140df9200(ActorValueSystem* system, Actor* actor, float change);

inline int32_t EffectiveDifficulty(int32_t difficulty)
{
    if (!DAT_145aa4388)
        return 0;

    int32_t result = 0;
    if (difficulty > 6)
        result = 6;
    else if (difficulty >= 0)
        result = difficulty;

    if (result >= 5)
        result = 5 + (DAT_143795de0 != false);

    return result;
}

void ActorValueSystem::FUN_140eb7ce0(Actor* actor, float change)
{
    const float noChange = 0.0f;
    if (DAT_145ac7bb5 && EffectiveDifficulty(DAT_143795c60) != 6 &&
        actor == FUN_14006b1f0()->player && !(change >= noChange) &&
        !(values.dispatch->read(&values, actor) + change > noChange))
    {
        change = noChange;
    }
    const int32_t difficulty = DAT_143795c60;
    if (DAT_145ac7bb4 && EffectiveDifficulty(difficulty) != 6 && actor->HasProtectedFlag() && !(change >= noChange))
        change = noChange;

    return FUN_140df9200(this, actor, change);
}
}   // namespace f4m_140eb7ce0

// @f4 0x140eb7de0
namespace f4m_140eb7de0 {
// src: PC_PDB_2019 0x140eb7de0 (declaration types; members are read and written at byte offsets)

extern float DAT_14372c4c8;
extern float DAT_14372c4f8;
extern uint64_t DAT_145a73360;
bool FUN_140ec70e0(uint8_t*, float, float, int32_t);
uint8_t* FUN_14006b1f0();

void FUN_140eb7de0(uint8_t* self, uint8_t* a1, float a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* r0;
    bool r1;
    uint8_t* r2;
    bool r3;
    uint8_t* r4;
    bool r5;
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)DAT_145a73360 + 0x360) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
        r0 = FUN_14006b1f0();
        if (((uint64_t)a1 == *(uint64_t*)(r0 + 0xd8))) {
            if (((uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0x40) == (uint8_t)0x0)) {
                r1 = FUN_140ec70e0(a1, a2, DAT_14372c4c8, 0x127);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0xbf);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) | (uint8_t)((uint8_t)((uint8_t)r1 & (uint8_t)0x1) << (uint8_t)0x6));
                return;
            } else {
                r2 = FUN_14006b1f0();
                if (((uint64_t)a1 == *(uint64_t*)(r2 + 0x240))) {
                    if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                        r3 = FUN_140ec70e0(a1, a2, DAT_14372c4f8, 0x129);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r3 & (uint8_t)0x1));
                        v0 = (uint8_t*)(uint8_t)((uint8_t)r3 & (uint8_t)0x1);
                    } else {
                        v0 = r2;
                    }
                    v1 = v0;
                } else {
                    v1 = r2;
                }
                return;
            }
        } else {
            r4 = FUN_14006b1f0();
            if (((uint64_t)a1 == *(uint64_t*)(r4 + 0x240))) {
                if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    r5 = FUN_140ec70e0(a1, a2, DAT_14372c4f8, 0x129);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r5 & (uint8_t)0x1));
                    v2 = (uint8_t*)(uint8_t)((uint8_t)r5 & (uint8_t)0x1);
                } else {
                    v2 = r4;
                }
                v3 = v2;
            } else {
                v3 = r4;
            }
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140eb7de0

// @f4 0x140eb7ec0
namespace f4m_140eb7ec0 {
// src: PC_PDB_2019 0x140eb7ec0

enum REMOVE_TYPE {
    REMOVE_TYPE_NONE = 0,
    REMOVE_TYPE_CONSUME = 2
};

class MagicItem {
public:
    virtual ~MagicItem();
};

class TESObject {
public:
    virtual ~TESObject();
};

class TESObjectREFR;

class AlchemyItem : public MagicItem {
public:
    operator TESObject*() { return reinterpret_cast<TESObject*>(this); }
};

class MagicTarget {
public:
    void StartSpell(MagicItem* apSpell);
};

class Actor {
public:
    uint8_t pad_00[0x108];
    MagicTarget magicTarget;

    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};

class UI {
public:
    uint8_t pad_00[0x1e0];
    uint32_t uiMenuMode;
};

extern UI* DAT_1458d0898;
extern TESObjectREFR* DAT_145aa4388;
extern __declspec(thread) int32_t DAT_146a8c8d4;

class PlayerCharacter : public Actor {
public:
    void AddPlayerRemoveItemEvent(TESObject* apItem, TESObjectREFR* apDestContainer, TESObjectREFR* apSourceContainer, REMOVE_TYPE aeType);
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};

bool PlayerCharacter::DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID) {
    ++DAT_146a8c8d4;
    bool result = Actor::DrinkPotion(apPotion, auiStackID);
    if (result) {
        if (DAT_1458d0898->uiMenuMode > 0) {
            magicTarget.StartSpell(apPotion);
        }
        AddPlayerRemoveItemEvent(*apPotion, 0, DAT_145aa4388, REMOVE_TYPE_CONSUME);
    }
    --DAT_146a8c8d4;
    return result;
}
}   // namespace f4m_140eb7ec0

// @f4 0x140eb7f70
namespace f4m_140eb7f70 {
class PlayerCharacter;

// src: RTTI (slot 10 of PlayerCharacter's vtable); the function's name is not known. It returns true.
bool FUN_140eb7f70(PlayerCharacter* object)
{
    return true;
}
}   // namespace f4m_140eb7f70

// @f4 0x140eb7f80
namespace f4m_140eb7f80 {
struct Object;
struct PlayerCharacter;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14;
};

struct PlayerCharacter
{
    uint8_t pad0[0x828];
    unsigned char m828;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* __restrict m20;
};

struct StackObj30
{
    unsigned int m0;
    float m4;
};

extern float DAT_145ac73e4;
extern int DAT_145ac7c30;
extern int DAT_145ac7c34;
int FUN_140e2cd40();
unsigned char FUN_140ed3fc0(Object3*, void*, int, void*, void*, void*);
void* FUN_140ef2070(Object3*);
void* FUN_141b107a0(void*, int, int) throw();
void FUN_140eb7f80(PlayerCharacter* apThis, Object* apTopicInfo)
{
    int tmp2;
    StackObj30 timestamp;
    int tmp3;
    char tmp4;
    if (apTopicInfo != 0)
    {
        BSSpinLock* __restrict lock = (BSSpinLock*)&DAT_145ac7c30;
        lock->Lock();
        int result2 = FUN_140e2cd40();
        int value3 = apTopicInfo->m14;
        tmp3 = value3;
        timestamp.m4 = DAT_145ac73e4;
        timestamp.m0 = result2;
        Object3* sub = (Object3*)&apThis->m828;
        FUN_141b107a0(&tmp2, value3, 0);
        int value6 = tmp2;
        auto t2 = sub->m20;
        unsigned char result4 = FUN_140ed3fc0(sub, t2, tmp2, &tmp3, &timestamp, &tmp4);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                FUN_140ef2070(sub);
                auto t1 = sub->m20;
                result6 = FUN_140ed3fc0(sub, t1, value6, &tmp3, &timestamp, &tmp4);
            } while (result6 == 0);
        }
        lock->Unlock();
    }
}
}   // namespace f4m_140eb7f80
