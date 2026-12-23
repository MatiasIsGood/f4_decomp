// src/f4staging/f4blk_141270000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include <new>

// @f4 0x141270000
namespace f4m_141270000 {
template <class T, class Allocator> class BSTArray;
namespace InventoryInterface { class Handle; }
class FavoritesManager;
class PipboyObject;

class ExtraDataList {
public:
    char GetQuickkeyIndex() const;
};

class BGSInventoryItem {
public:
    struct Stack {
        void* vtable;
        unsigned refCount;
        Stack* next;
        ExtraDataList* extra;
    };
    void* object;
    Stack* stacks;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned& handle) const;
    void SetQuickkeyIndex(const unsigned& handle, unsigned stack, char index);
};

extern BGSInventoryInterface* DAT_1458d4980;
extern unsigned __int64 DAT_145a69378;
struct Owner_140b8ad80;
void* ScatterTableFindValue_140b8ad80(Owner_140b8ad80*, const unsigned __int64&);

typedef BSTArray<unsigned, BSTArrayHeapAllocator> UIStacks;
struct SetQuickkeyCapture {
    const InventoryInterface::Handle& handle;
    FavoritesManager* manager;
    int& quickkey;
};
void FUN_141273270(const UIStacks*, const SetQuickkeyCapture&);

struct LoadedAmmoArray {
    unsigned capacityFlags;
    union {
        int local[12];
        int* heap;
    } storage;

    int* data() { return (capacityFlags & 0x80000000U) ? storage.local : storage.heap; }
};

class FavoritesManager {
public:
    void SetQuickkeyItem(const InventoryInterface::Handle&, const UIStacks&, int);

private:
    const PipboyObject* GetQuickkeyInvEntry(int index);
};

// src: PC_PDB_2019 0x141270000
void FavoritesManager::SetQuickkeyItem(const InventoryInterface::Handle& arHandleID,
                                       const UIStacks& arUIStacksA, int aQuickkeyIdx)
{
    const PipboyObject* entry = GetQuickkeyInvEntry(aQuickkeyIdx);
    bool cleared = false;
    if (entry) {
        void* member = ScatterTableFindValue_140b8ad80(
            reinterpret_cast<Owner_140b8ad80*>(const_cast<PipboyObject*>(entry)), DAT_145a69378);
        unsigned handleID = *reinterpret_cast<unsigned*>(static_cast<char*>(member) + 0x18);
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(handleID);
        unsigned short stackIndex = 0;
        if (item) {
            for (BGSInventoryItem::Stack* stack = item->stacks; !cleared && stack; stack = stack->next, ++stackIndex) {
                if (stack->extra->GetQuickkeyIndex() == aQuickkeyIdx) {
                    DAT_1458d4980->SetQuickkeyIndex(handleID, stackIndex, -2);
                    cleared = true;
                }
            }
        }
    }
    SetQuickkeyCapture capture = { arHandleID, this, aQuickkeyIdx };
    FUN_141273270(&arUIStacksA, capture);
    if (static_cast<unsigned>(aQuickkeyIdx) <= 11) {
        LoadedAmmoArray& weaponLoadedAmmo = *reinterpret_cast<LoadedAmmoArray*>(reinterpret_cast<char*>(this) + 0x1b0);
        weaponLoadedAmmo.data()[static_cast<unsigned>(aQuickkeyIdx)] = -1;
    }
}
}   // namespace f4m_141270000

// @f4 0x1412702e0
namespace f4m_1412702e0 {
// FavoritesManager::ToggleModFavorite (0x1412702e0): adds a mod recipe to the favorites, or removes it if it is
// already there, and plays the matching Pip-Boy sound.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

class BGSConstructibleObject;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

struct BSTSetKeyValuePolicy
{
};

// A set entry: the key is also the value.
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    // True if the key is in the table.
    __forceinline bool QContainsKey(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound ? true : false;
    }

    // Removes the key if it is there.
    __forceinline void Remove(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        if (!pEntries)
            return;
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        entry_type* pPrev = 0;
        do
        {
            if (pEntry->kKey == kKey)
                goto found;
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return;
    found:
        entry_type* pNext = pEntry->pNext;
        if (pNext == pSentinel)
        {
            if (pPrev)
                pPrev->pNext = pSentinel;
            pEntry->pNext = 0;
        }
        else
        {
            pEntry->pNext = 0;
            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
            pNext->pNext = 0;
        }
        ++uiFree;
    }

private:
    void Rehash();

    friend class BSTScatterTableKernel<Traits>;

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) const {}
    };

    // Takes a free entry for a displaced chain, or null when the table is full.
    entry_type* GetNewEntry();

    // Stores the key; false when the table must grow first.
    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor)
    {
        if (!apEntries)
            return false;
        entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
        if (!pBucket->pNext)
        {
            pBucket->kKey = arValue;
            pBucket->pNext = this->pSentinel;
            --this->uiFree;
            return true;
        }
        entry_type* pEntry = pBucket;
        do
        {
            if (pEntry->kKey == arKey)
                return true;
            pEntry = pEntry->pNext;
        } while (pEntry != this->pSentinel);

        entry_type* pFree = GetNewEntry();
        if (!pFree)
            return false;
        entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
        if (pBucket == pHome)
        {
            pFree->kKey = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pPrev->pNext = pFree;
            pBucket->pNext = this->pSentinel;
            pBucket->kKey = arValue;
        }
        return true;
    }

    // Adds the key, growing the table until it fits.
    __forceinline void Insert(const key_type& arKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arKey, kFunctor))
            this->Rehash();
    }
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy,
               public BSTScatterTableKernel<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
                                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >,
                                                                  8> >
{
};

class FavoritesManager
{
public:
    void ToggleModFavorite(const BGSConstructibleObject* apRecipe);

    char cPad000[0x150];
    BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy> FavoriteModsA;   // 150
};

// src: PC_PDB_2019 0x1412702e0
void FavoritesManager::ToggleModFavorite(const BGSConstructibleObject* apRecipe)
{
    if (!FavoriteModsA.QContainsKey(apRecipe))
    {
        FavoriteModsA.Insert(apRecipe);
        UIUtils::PlayMenuSound("UIPipBoyFavoriteOn");
    }
    else
    {
        FavoriteModsA.Remove(apRecipe);
        UIUtils::PlayMenuSound("UIPipBoyFavoriteOff");
    }
}
}   // namespace f4m_1412702e0

// @f4 0x1412704b0
namespace f4m_1412704b0 {
extern unsigned char DAT_142c18048[];
unsigned char FUN_141273d20(__int64, __int64, int, __int64, __int64, __int64);
void FUN_141275450(__int64, __int64);
void FUN_141275f80(__int64);
void FUN_141b10830(__int64, __int64, int);

void FUN_1412704b0(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    unsigned char v1011;
    __int64 v1025;
    unsigned int v1026;
    __int64 v1027;
    int v_lh0;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1033;
    __int64 v1034;
    int v_lh2;
    unsigned int v1048;
    int v_lh3;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1053;
    __int64 v1054;
    unsigned char v1059;
    __int64 v1068;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    unsigned int v1086;
    __int64 v1087;
    unsigned char v1092;
    __int64 v1101;
    __int64 v1102;
    __int64 v1121;
    unsigned int v1122;
    __int64 v1123;
    __int64 v1137;
    unsigned int v1138;
    __int64 v1139;
    __int64 v1140;
    __int64 v1141;
    __int64 v1142;
    __int64 v1143;
    __int64 v1144;
    __int64 v1145;
    __int64 v1146;
    unsigned int v1147;
    __int64 v1148;
    unsigned int v1149;
    __int64 t5;
    __int64 t6;
    __int64 t36;
    __int64 t37;
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)((__int64)(a0) + (__int64)392);
    v1008 = (__int64)((__int64)&v_lh0);
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(a1));
    v1011 = (unsigned char)((unsigned char)0);
    FUN_141b10830((__int64)(v1008), (__int64)((__int64)(a1)), (int)((int)(v1009)));
    v1025 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    if (v1025 != (__int64)0) {
        v1026 = (unsigned int)(*(int*)((char*)(v1007) + 4));
        v1027 = (unsigned int)(v_lh0);
        v1028 = (unsigned int)(v1026 - (unsigned int)1);
        v1029 = (__int64)(v1028 & v1027);
        t5 = (__int64)(v1029 << (int)1);
        v1030 = (__int64)(v1029 + t5);
        t6 = (__int64)(v1030 << (int)3);
        v1031 = (__int64)(v1025 + t6);
        if (v1031 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1031) + 16) != (__int64)0) {
                L141270505:;
                if ((__int64)*(__int64*)((char*)(v1031)) == v1010) goto L1412705ce;
                v1031 = (__int64)(*(__int64*)((char*)(v1031) + 16));
                if (v1031 != (__int64)0) {
                    if (v1031 != (__int64)*(__int64*)((char*)(v1007) + 16)) goto L141270505;
                }
            }
        }
    }
    v1032 = (__int64)((__int64)&v_lh3);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (__int64)(v1010);
    v_lh2 = (int)((int)1);
    FUN_141b10830((__int64)(v1032), (__int64)(v1034), (int)((int)(v1033)));
    v1048 = (unsigned int)(v_lh3);
    v1049 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    v1050 = (__int64)((__int64)&v_lh0);
    v1051 = (__int64)((__int64)&a1);
    v1052 = (__int64)((__int64)&v_lh2);
    v1053 = (unsigned int)(v1048);
    v1054 = (__int64)(v1007);
    v1059 = (unsigned char)FUN_141273d20((__int64)(v1054), (__int64)(v1049), (int)((int)(v1053)), (__int64)(v1051), (__int64)(v1052), (__int64)(v1050));
    if (v1059 == (unsigned char)0) {
        do {
            v1068 = (__int64)(v1007);
            FUN_141275f80((__int64)(v1068));
            v1082 = (__int64)(*(__int64*)((char*)(v1007) + 32));
            v1083 = (__int64)((__int64)&v_lh0);
            v1084 = (__int64)((__int64)&v_lh2);
            v1085 = (__int64)((__int64)&a1);
            v1086 = (unsigned int)(v1048);
            v1087 = (__int64)(v1007);
            v1092 = (unsigned char)FUN_141273d20((__int64)(v1087), (__int64)(v1082), (int)((int)(v1086)), (__int64)(v1085), (__int64)(v1084), (__int64)(v1083));
        } while (v1092 == (unsigned char)0);
    }
    v1011 = (unsigned char)((unsigned char)1);
    L1412705ab:;
    v1101 = (__int64)(v1006 + (__int64)56);
    v1102 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1010);
    *(unsigned char*)((char*)((__int64)&lframe) + 8) = (unsigned char)(v1011);
    FUN_141275450((__int64)(v1101), (__int64)(v1102));
    return;
    L1412705ce:;
    v1121 = (__int64)((__int64)&a1);
    v1122 = (unsigned int)((unsigned int)0);
    v1123 = (__int64)(v1010);
    FUN_141b10830((__int64)(v1121), (__int64)(v1123), (int)((int)(v1122)));
    v1137 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    if (v1137 == (__int64)0) goto L1412705ab;
    v1138 = (unsigned int)(*(int*)((char*)(v1007) + 4));
    v1139 = (unsigned int)((int)(a1));
    v1140 = (unsigned int)(v1138 - (unsigned int)1);
    v1141 = (__int64)(v1140 & v1139);
    t36 = (__int64)(v1141 << (int)1);
    v1142 = (__int64)(v1141 + t36);
    t37 = (__int64)(v1142 << (int)3);
    v1143 = (__int64)(v1137 + t37);
    if ((__int64)*(__int64*)((char*)(v1137) + (v1142)*8 + 16) == (__int64)0) goto L1412705ab;
    v1144 = (unsigned int)((unsigned int)0);
    L141270605:;
    if ((__int64)*(__int64*)((char*)(v1143)) != v1010) {
        v1144 = (__int64)(v1143);
        v1143 = (__int64)(*(__int64*)((char*)(v1143) + 16));
        if (v1143 != (__int64)*(__int64*)((char*)(v1007) + 16)) goto L141270605;
        goto L1412705ab;
    }
    v1145 = (__int64)(*(__int64*)((char*)(v1143) + 16));
    v1146 = (__int64)(*(__int64*)((char*)(v1007) + 16));
    if (v1145 == v1146) {
        if (v1144 != (__int64)0) {
            *(__int64*)((char*)(v1144) + 16) = (__int64)(v1146);
        }
        *(__int64*)((char*)(v1143) + 16) = (__int64)((__int64)0);
        *(int*)((char*)(v1007) + 8) += (int)1;
        goto L1412705ab;
    }
    v1147 = (unsigned int)((int)24);
    v1148 = (__int64)(v1145);
    *(__int64*)((char*)(v1143) + 16) = (__int64)((__int64)0);
    v1149 = (unsigned int)(v1147);
    ((void (*)(__int64, int, __int64, int))((__int64)(*(__int64*)DAT_142c18048)))((__int64)(v1143), (int)((int)(v1149)), (__int64)(v1148), (int)((int)(v1147)));
    *(__int64*)((char*)(v1145) + 16) = (__int64)((__int64)0);
    *(int*)((char*)(v1007) + 8) += (int)1;
    goto L1412705ab;
}
}   // namespace f4m_1412704b0

// @f4 0x141270670
namespace f4m_141270670 {
void FUN_141b10830(uint32_t& crc, const void* key, uint32_t seed);

struct SetEntry {
    const void* key;
    SetEntry* next;
};

struct PointerSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SetEntry* sentinel;
    void* allocator;
    SetEntry* entries;

    SetEntry* GetEntry(uint32_t hash) const { return entries ? &entries[hash & (capacity - 1)] : 0; }
};

struct Owner {
    uint8_t unk000[0x158];
    PointerSet set;  // +0x158

    bool FUN_141270670(const void* key);
};

bool Owner::FUN_141270670(const void* key) {
    uint32_t crc;
    FUN_141b10830(crc, key, 0);
    SetEntry* found = 0;
    SetEntry* entry = set.GetEntry(crc);
    if (entry && entry->next) {
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != set.sentinel);
    }
    return found ? true : false;
}
}   // namespace f4m_141270670

// @f4 0x141270710
namespace f4m_141270710 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct TESBoundObject {
    uint8_t pad0[104];
};

struct FavoriteComponentEntry {
    TESBoundObject const* key;
    uint8_t pad8[8];
    FavoriteComponentEntry* next;
};

struct FavoriteComponentTable {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    FavoriteComponentEntry* sentinel;
    uint8_t pad18[0x8];
    FavoriteComponentEntry* entries;

    __forceinline FavoriteComponentEntry* find(TESBoundObject const* key) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)key, 0);
        FavoriteComponentEntry* result = 0;
        if (entries) {
            FavoriteComponentEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

struct FavoritesManager {
    uint8_t pad0[0x188];
    FavoriteComponentTable FavoritedComponents;

    bool IsComponentFavorite(TESBoundObject const* apComponent) const;
};

// src: PC_PDB_2019 0x141270710
bool FavoritesManager::IsComponentFavorite(TESBoundObject const* apComponent) const
{
    return FavoritedComponents.find(apComponent) ? true : false;
}
}   // namespace f4m_141270710

// @f4 0x1412707b0
namespace f4m_1412707b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}
class TESBoundObject : public TESForm {};
struct ComponentTuple {
    TESForm *first;
    unsigned int second;
};
typedef BSTArray<ComponentTuple, BSTArrayHeapAllocator> ComponentArray;
struct ComponentIterator {
    ComponentTuple *p;
    ComponentIterator(ComponentTuple *a) : p(a) {}
    ComponentTuple *operator->() const { return p; }
    ComponentIterator &operator++() {
        ++p;
        return *this;
    }
    bool operator!=(const ComponentIterator &other) const { return p != other.p; }
};
static inline ComponentIterator begin(const ComponentArray &ar) {
    return ar.size == 0 ? nullptr : static_cast<ComponentTuple *>(ar.data);
}
static inline ComponentIterator end(const ComponentArray &ar) {
    return ar.size == 0 ? nullptr : static_cast<ComponentTuple *>(ar.data) + ar.size;
}
class TESObjectMISC : public TESBoundObject {
  public:
    char miscData[0x158 - sizeof(TESBoundObject)];
    ComponentArray *pComponentDataA;
};
struct ComponentEntry {
    const TESBoundObject *key;
    unsigned int value;
    ComponentEntry *next;
};

class ComponentTable {
  public:
    static unsigned int Hash(const TESBoundObject *apKey) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(apKey), 0);
        return hash;
    }
    __forceinline const ComponentEntry *Find(const TESBoundObject *key) const {
        unsigned int hash = Hash(key);
        ComponentEntry *match = nullptr;
        if (entries) {
            ComponentEntry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }
    __forceinline bool GetAt(const TESBoundObject *key, unsigned &result) const {
        const ComponentEntry *item = Find(key);
        bool hit = item != nullptr;
        if (hit)
            result = item->value;
        else
            result = 0;
        return hit;
    }

    unsigned int traits, capacity, freeCount, lastFree;
    ComponentEntry *sentinel;
    void *allocator;
    ComponentEntry *entries;
};

class FavoritesManager {
  public:
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject *apItem) const;

    char favoritesState[0x180];
    struct {
        void *policy;
        ComponentTable table;
    } FavoritedComponents;
};

// src: PC_PDB_2019 0x1412707b0
bool FavoritesManager::DoesItemProvideComponentForFavoritedItem(const TESBoundObject *apItem) const {
    const unsigned char kMiscItem = 0x23;
    bool bProvides = false;
    if (apItem) {
        unsigned count;
        bProvides = FavoritedComponents.table.GetAt(apItem, count);
        if (!bProvides && apItem->cFormType == kMiscItem) {
            const ComponentArray *pComponents = static_cast<const TESObjectMISC *>(apItem)->pComponentDataA;
            if (pComponents) {
                ComponentIterator it = begin(*pComponents);
                ComponentIterator last = end(*pComponents);
                for (; it != last; ++it) {
                    if (FavoritedComponents.table.GetAt(static_cast<const TESBoundObject *>(it->first),
                                                        count)) {
                        bProvides = true;
                        break;
                    }
                }
            }
        }
    }
    return bProvides;
}
}   // namespace f4m_1412707b0

// @f4 0x141270960
namespace f4m_141270960 {
// src: PC_PDB_2019
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSConstructibleObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);

    template <class T>
    void Write(T aValue)
    {
        const uint32_t uiSize = iBufferPosition + sizeof(T);
        if (uiSize > iBufferSize)
            ExpandBuffer(uiSize);
        *(T*)(Buffer + iBufferPosition) = aValue;
        iBufferPosition = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* Buffer;               // 08 BGSSaveLoadBuffer
    uint32_t iBufferSize;       // 10
    uint32_t iBufferPosition;   // 14
};

// src: symbol map (BSTScatterTableEntry<const BGSConstructibleObject*, BSTSetKeyValuePolicy>)
struct ConstructibleObjectSetEntry
{
    const BGSConstructibleObject* key;      // 00
    ConstructibleObjectSetEntry* next;      // 08
};

// src: PC_PDB_2019 (BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy>; layout from the code)
struct ConstructibleObjectSet
{
    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const ConstructibleObjectSet& arSet) : m_entry(0), m_end(0)
        {
            if (arSet.m_entries) {
                m_entry = arSet.m_entries;
                m_end = arSet.m_entries + arSet.m_capacity;
                while (arSet.m_entries && m_entry < m_end && !m_entry->next)
                    ++m_entry;
            }
        }
        iterator(ConstructibleObjectSetEntry* apEntry, ConstructibleObjectSetEntry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        const BGSConstructibleObject* operator*() const { return m_entry->key; }

        ConstructibleObjectSetEntry* m_entry;
        ConstructibleObjectSetEntry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }

    iterator end() const
    {
        ConstructibleObjectSetEntry* end;
        if (m_entries)
            end = m_entries + m_capacity;
        else
            end = 0;
        return iterator(end, end);
    }

    uint32_t size() const { return m_capacity - m_freeCount; }

    uint8_t pad00[0x04];
    uint32_t m_capacity;                        // 04
    uint32_t m_freeCount;                       // 08
    uint32_t m_freeIndex;                       // 0c
    ConstructibleObjectSetEntry* m_sentinel;    // 10
    uint8_t pad18[0x20 - 0x18];
    ConstructibleObjectSetEntry* m_entries;     // 20
};

// src: PC_PDB_2019 (BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy>)
struct ConstructibleObjectSetMap
{
    uint32_t size() const { return m_table.size(); }

    uint8_t pad00[0x08];
    ConstructibleObjectSet m_table;             // 08
};

// The lambda FavoritesManager::SaveGame passes to ForEach: captures the buffer by reference.  src: reasoned name
struct SaveFavoritedComponentFunctor
{
    BGSSaveGameBuffer*& rpSaveGameBuffer;
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap<const TESBoundObject*, uint32_t>; layout from the code)
struct FavoritedComponentTable
{
    void FUN_1412734f0(const SaveFavoritedComponentFunctor& arFunctor);    // ForEachImpl<lambda>

    uint32_t size() const { return m_capacity - m_freeCount; }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint8_t pad0c[0x28 - 0x0c];
};

// src: PC_PDB_2019 (BSTHashMap<const TESBoundObject*, uint32_t, BSTDefaultScatterTable>)
struct FavoritedComponentMap
{
    uint32_t size() const { return m_table.size(); }
    uint8_t pad00[0x08];
    FavoritedComponentTable m_table;    // 08
};

// src: PC_PDB_2019 (BSTSmallArray<int, 12>; layout from the code)
struct LoadedAmmoArray
{
    int32_t operator[](uint32_t auiIndex) const
    {
        const int32_t* pData = (uiCapacity & 0x80000000) ? Local : pHeap;
        return pData[auiIndex];
    }

    uint32_t uiCapacity;        // 00 (top bit: local storage)
    uint32_t pad04;
    union {
        int32_t* pHeap;         // 08
        int32_t Local[12];      // 08
    };
    uint32_t uiSize;            // 38
    uint32_t pad3c;
};

// src: PC_PDB_2019
class FavoritesManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad000[0x150];
    ConstructibleObjectSetMap FavoriteModsA;        // 150
    FavoritedComponentMap FavoritedComponents;      // 180
    LoadedAmmoArray WeaponLoadedAmmo;               // 1b0
};

// src: PC_PDB_2019 0x141270960
void FavoritesManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveVariableSizedValue(&FavoriteModsA ? FavoriteModsA.size() : 0);
    for (ConstructibleObjectSet::iterator it = FavoriteModsA.m_table.begin(), itEnd = FavoriteModsA.m_table.end(); it != itEnd; ++it)
        apSaveGameBuffer->SaveFormID(*it, 0);
    apSaveGameBuffer->SaveVariableSizedValue(FavoritedComponents.size());
    SaveFavoritedComponentFunctor functor = { apSaveGameBuffer };
    FavoritedComponents.m_table.FUN_1412734f0(functor);
    const LoadedAmmoArray* pAmmo = &WeaponLoadedAmmo;
    const uint32_t uiCount = pAmmo ? WeaponLoadedAmmo.uiSize : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        apSaveGameBuffer->Write(WeaponLoadedAmmo[i]);
}
}   // namespace f4m_141270960

// @f4 0x141270af0
namespace f4m_141270af0 {
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion();
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  void LoadDataEndian(void *, unsigned, unsigned);
};

// The lookup takes only the numeric ID and returns the form for a runtime cast.
extern TESForm *FUN_140152c90(unsigned aiSearchID);
class BGSConstructibleObject : public TESForm {};
class TESBoundObject : public TESForm {};
class BGSComponent : public TESBoundObject {};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
// Both rehash calls receive the embedded scatter table as their only argument.
extern void FUN_141275e70(void *);
extern void FUN_141275f80(void *);

struct ModEntry {
  typedef unsigned Mask;
  const BGSConstructibleObject *key;
  ModEntry *next;
  ModEntry(const BGSConstructibleObject *k, const unsigned &, ModEntry *n)
      : key(k), next(n) {}
  void update(const unsigned &) {}
  static void rehash(void *p) { FUN_141275e70(p); }
};

struct ComponentEntry {
  // Q14: The component lookup widens the mask separately from the hash.
  typedef const size_t &Mask;
  const TESBoundObject *key;
  unsigned count;
  ComponentEntry *next;
  ComponentEntry(const TESBoundObject *k, const unsigned &v, ComponentEntry *n)
      : key(k), count(v), next(n) {}
  void update(const unsigned &value) { count = value; }
  static void rehash(void *p) { FUN_141275f80(p); }
};

template <class E, class K> struct FavoriteTable {
  unsigned policy, capacity, freeCount, freeIndex;
  E *sentinel;
  void *allocator;
  E *entries;

  static unsigned hash(K key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }

  __forceinline E *freeSlot(E *cells, unsigned mask) {
    unsigned remaining = freeCount;
    E *slot = 0;
    if (!remaining)
      return 0;
    do {
      const unsigned previous = --freeIndex;
      freeIndex = previous & mask;
      E *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = remaining - 1;
    return slot;
  }

  __forceinline bool insert(E *cells, size_t h, K key, const unsigned &value) {
    if (!cells)
      return false;
    typename E::Mask mask = capacity - 1;
    E *home = cells + (h & mask);
    if (!home->next) {
      new (home) E(key, value, sentinel);
      --freeCount;
      return true;
    }
    E *cur = home;
    do {
      if (cur->key == key) {
        cur->update(value);
        return true;
      }
      cur = cur->next;
    } while (cur != sentinel);
    E *slot = freeSlot(cells, capacity - 1);
    if (!slot)
      return false;
    E *prev = cells + (size_t(hash(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) E(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(E), home, sizeof(E));
      prev->next = slot;
      new (home) E(key, value, sentinel);
    }
    return true;
  }

  __forceinline void add(K key, const unsigned &value) {
    unsigned h = hash(key);
    while (!insert(entries, h, key, value))
      E::rehash(this);
  }
};

// The resize call takes the small array with twelve inline integers.
class IntArraySmall48 {
public:
  struct Storage {
    unsigned capacity;
    union {
      int *heap;
      int local[12];
    };
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Storage buffer;
  };
  BSTArrayBase elements;
  bool SetSize(unsigned aiNewSize);
  int *data() {
    return (buffer.capacity & 0x80000000u) ? buffer.local : buffer.heap;
  }
};

template <class T> static inline T *loadForm(BGSLoadGameBuffer *buffer) {
  unsigned id = 0;
  buffer->LoadFormID(id);
  return dynamic_cast<T *>(FUN_140152c90(id));
}

class QueuedFile;
namespace BGSInventoryListEvent { struct Event; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }

class BSInputEventSingleUser {
public:
  virtual ~BSInputEventSingleUser();
  unsigned char inputState[0x18];
};

class FavoritesManager :
    public BSInputEventSingleUser,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
    public BSTSingletonSDM<FavoritesManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
  TESBoundObject *StoredFavTypes[12];
  QueuedFile *spBufferedFavGeometryA[12];
  struct {
    void *policy;
    FavoriteTable<ModEntry, const BGSConstructibleObject *> table;
  } FavoriteModsA;
  struct {
    void *policy;
    FavoriteTable<ComponentEntry, const TESBoundObject *> table;
  } FavoritedComponents;
  IntArraySmall48 WeaponLoadedAmmo;
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141270af0
void FavoritesManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned mods = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < mods; ++i) {
    BGSConstructibleObject *mod =
        loadForm<BGSConstructibleObject>(apLoadGameBuffer);
    FavoriteModsA.table.add(mod, 0);
  }
  unsigned components = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < components; ++i) {
    unsigned compUseCount;
    BGSComponent *component = loadForm<BGSComponent>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&compUseCount, sizeof(compUseCount),
                                     sizeof(compUseCount));
    FavoritedComponents.table.add(component, compUseCount);
  }
  if (apLoadGameBuffer->GetVersion() >= 62) {
    unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
    WeaponLoadedAmmo.SetSize(count);
    for (unsigned i = 0; i < count; ++i)
      apLoadGameBuffer->LoadDataEndian(WeaponLoadedAmmo.data() + i, 4, 4);
  }
}
}   // namespace f4m_141270af0
