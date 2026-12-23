// src/f4staging/f4blk_140800000_7_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <string.h>

// @f4 0x140807ca0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140807ca0 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class hkbCharacter;
class TESObjectREFR;
class bhkWorld;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern BSSpinLock DAT_145a58808;
extern const ObjectRefHandle DAT_1438cce04;

class hkbSpatialQueryInterface {
public:
    void** methods;
};

class CachedRaycastData : public hkbSpatialQueryInterface {
public:
    ObjectRefHandle hRefr;
    bhkWorld* pWorld;
    unsigned uiGroup;
    bool bUseWorldRaycast, bFree, bGraphSynced, bGraphCastResults, bGraphFootIKEnable;

    void Reset() {
        bUseWorldRaycast = true;
        bFree = false;
        hRefr = DAT_1438cce04;
        bhkWorld*& world = pWorld;
        world = 0;
        uiGroup = 0;
    }
};

typedef BSTArray<CachedRaycastData, BSTArrayHeapAllocator> RaycastArray;
extern bool FUN_14080ac10(RaycastArray* self, unsigned aiNewSize);
// ExtractCastInfo takes the address of a distinct four-byte copy of the handle.
extern void FUN_1408082d0(CachedRaycastData* self, const ObjectRefHandle& ahRefr);

namespace BSCRC32 {
    void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple& operator=(const BSTTuple& rhs) {
        if (&rhs != this) {
            first = rhs.first;
            second = rhs.second;
        }
        return *this;
    }
};
typedef BSTTuple<ObjectRefHandle, int> RaycastIndex;
typedef const hkbCharacter* CharacterKey;

struct CharacterCastTable {
    struct Entry {
        CharacterKey key;
        RaycastIndex value;
        Entry* next;

        void Construct(const CharacterKey& aKey, const RaycastIndex& aValue, Entry* link) {
            key = aKey;
            RaycastIndex& target = value;
            target.first = aValue.first;
            target.second = aValue.second;
            next = link;
        }
    };
    struct NoOpPreviousValueFunctor {};
    unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;

    bool FUN_140808dc0(Entry* apTable, unsigned auiHashValue, const CharacterKey& aKey,
                       const RaycastIndex& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
    void FUN_14080a7c0();

    static unsigned Hash(CharacterKey key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }

    __forceinline bool GetAt(const CharacterKey& key, RaycastIndex& value) const {
        unsigned hash = Hash(key);
        Entry* found = 0;
        if (pEntries) {
            Entry* entry = pEntries + (hash & (uiCapacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        bool present = found != 0;
        if (present)
            value = found->value;
        return present;
    }

    __forceinline void SetAt(const CharacterKey& key, const RaycastIndex& value) {
        NoOpPreviousValueFunctor handler;
        unsigned hash = Hash(key);
        while (!FUN_140808dc0(pEntries, hash, key, value, handler))
            FUN_14080a7c0();
    }
};

extern CharacterCastTable::Entry* FUN_14080a540(CharacterCastTable* self, CharacterCastTable::Entry* apTable);

// @f4-second-body 0x140808dc0
bool CharacterCastTable::FUN_140808dc0(Entry* apTable, unsigned auiHashValue, const CharacterKey& aKey,
                                        const RaycastIndex& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        Entry* bucket = apTable + (auiHashValue & (uiCapacity - 1));
        if (!bucket->next) {
            bucket->Construct(aKey, aValue, pSentinel);
            --uiFreeCount;
            inserted = true;
        } else {
            Entry* entry = bucket;
            do {
                if (entry->key == aKey) {
                    entry->value = aValue;
                    inserted = true;
                    break;
                }
                entry = entry->next;
            } while (entry != pSentinel);
            if (!inserted) {
                Entry* freeEntry = FUN_14080a540(this, apTable);
                if (freeEntry) {
                    unsigned hash = Hash(bucket->key);
                    Entry* parent = apTable + (hash & (uiCapacity - 1));
                    if (bucket == parent) {
                        freeEntry->Construct(aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (parent->next != bucket)
                            parent = parent->next;
                        memcpy_s(freeEntry, sizeof(Entry), bucket, sizeof(Entry));
                        parent->next = freeEntry;
                        bucket->Construct(aKey, aValue, pSentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

struct CharacterCastMap {
    void* hashPolicy;
    CharacterCastTable table;
};

class BSIFootIkRaycastInterfaceDB {
    virtual hkbSpatialQueryInterface* RequestImpl(const hkbCharacter*) = 0;
};
class BGSFootIkRaycastInterfaceDB : public BSIFootIkRaycastInterfaceDB,
                                  public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer> {
    CharacterCastMap CharacterCastM;
    RaycastArray CachedRaycastA;

    CachedRaycastData& Cached(unsigned index) {
        return static_cast<CachedRaycastData*>(CachedRaycastA.data)[index];
    }
    virtual hkbSpatialQueryInterface* RequestImpl(const hkbCharacter* apCharacterC);
};

// src: PC_PDB_2019 0x140807ca0
hkbSpatialQueryInterface* BGSFootIkRaycastInterfaceDB::RequestImpl(const hkbCharacter* apCharacterC) {
    DAT_145a58808.Lock();
    RaycastIndex refrAndCastInterfIdx;
    hkbSpatialQueryInterface* result = 0;
    if (CharacterCastM.table.GetAt(apCharacterC, refrAndCastInterfIdx)) {
        if (refrAndCastInterfIdx.second != -1) {
            result = &Cached(refrAndCastInterfIdx.second);
        } else {
            unsigned index = 0;
            bool found = false;
            for (unsigned i = 0; i < CachedRaycastA.size && !found; ++i) {
                if (Cached(i).bFree) {
                    found = true;
                    index = i;
                }
            }
            if (!found) {
                index = CachedRaycastA.size;
                FUN_14080ac10(&CachedRaycastA, index + 50);
            }
            Cached(index).Reset();
            FUN_1408082d0(&Cached(index), ObjectRefHandle(refrAndCastInterfIdx.first));
            refrAndCastInterfIdx.second = index;
            CharacterCastM.table.SetAt(apCharacterC, refrAndCastInterfIdx);
            result = &Cached(index);
        }
    }
    DAT_145a58808.Unlock();
    return result;
}
}   // namespace f4m_140807ca0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
