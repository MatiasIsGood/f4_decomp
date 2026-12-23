// src/f4staging/f4blk_141620000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x14162d0e0
namespace f4m_14162d0e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry2d0e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry2d0e0* m_next;     // 10

	ScatterEntry2d0e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry2d0e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141640070(ScatterEntry2d0e0* a_entry, ScatterEntry2d0e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable2d0e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry2d0e0* m_eolPtr;   // 10

	ScatterEntry2d0e0* FUN_141641950(ScatterEntry2d0e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry2d0e0* Find(ScatterEntry2d0e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry2d0e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_14162d0e0(ScatterEntry2d0e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
// src: PC_PDB_2019 0x14162d0e0
bool ScatterTable2d0e0::FUN_14162d0e0(ScatterEntry2d0e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry2d0e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry2d0e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry2d0e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry2d0e0* freeEntry = FUN_141641950(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry2d0e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141640070(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry2d0e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry2d0e0), entry, sizeof(ScatterEntry2d0e0));
						prev->m_next = freeEntry;
						FUN_141640070(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14162d0e0

// @f4 0x14162d250
namespace f4m_14162d250 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct BoneArray {
    void* data[4];
    void FUN_14162a0a0(BoneArray& arDest) const;
};
struct ValueT {
    bool bPrevLookAtTarget;
    bool bTargetOutsideLimits;
    bool bUseCustomRefPose;
    float fRefPoseGain;
    bool bSnapToTarget;
    BoneArray bonesA;
    BoneArray eyeBonesA;
    __forceinline ValueT& operator=(const ValueT& arOther) {
        bPrevLookAtTarget = arOther.bPrevLookAtTarget;
        bTargetOutsideLimits = arOther.bTargetOutsideLimits;
        bUseCustomRefPose = arOther.bUseCustomRefPose;
        fRefPoseGain = arOther.fRefPoseGain;
        bSnapToTarget = arOther.bSnapToTarget;
        arOther.bonesA.FUN_14162a0a0(bonesA);
        arOther.eyeBonesA.FUN_14162a0a0(eyeBonesA);
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void FUN_141631b90(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_1416419b0(HandleEntry* apEntries);
    bool FUN_14162d250(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d250
bool HandleKernel::FUN_14162d250(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->FUN_141631b90(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_1416419b0(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->FUN_141631b90(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->FUN_141631b90(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d250

// @f4 0x14162d3f0
namespace f4m_14162d3f0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct ValueT {
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    unsigned short ActiveTransitionInfoArrayIndex;
    unsigned short NumActiveTransitions;
    __forceinline ValueT& operator=(const ValueT& arOther) {
        CurrentGeneratorName = arOther.CurrentGeneratorName;
        CurrentGeneratorIndex = arOther.CurrentGeneratorIndex;
        ActiveTransitionInfoArrayIndex = arOther.ActiveTransitionInfoArrayIndex;
        NumActiveTransitions = arOther.NumActiveTransitions;
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
};
void FUN_1416400d0(HandleEntry* apEntry, HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_141641a10(HandleEntry* apEntries);
    bool FUN_14162d3f0(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d3f0
bool HandleKernel::FUN_14162d3f0(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* __restrict pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            FUN_1416400d0(pEntry, pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_141641a10(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        FUN_1416400d0(pFree, pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        FUN_1416400d0(pEntry, pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d3f0

// @f4 0x14162d570
namespace f4m_14162d570 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedPoseMatchingGenData: 20 bytes of saved generator state, copied as a plain struct)
struct SavedPoseMatchingGenData
{
    float fData0;
    float fData1;
    float fData2;
    float fData3;
    float fData4;
};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage> >, 8>
    PoseMatchingMapTraits_t;
typedef BSTScatterTableKernel<PoseMatchingMapTraits_t> PoseMatchingMapKernel_t;

// src: PC_PDB_2019 0x14162d570
template bool PoseMatchingMapKernel_t::SetAt<PoseMatchingMapKernel_t::NoOpPreviousValueFunctor>(
    PoseMatchingMapKernel_t::Entry* apTable, unsigned int auiHashValue, const PoseMatchingMapKernel_t::Key& aKey, const PoseMatchingMapKernel_t::Value& aValue,
    PoseMatchingMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162d570

// @f4 0x14162d710
namespace f4m_14162d710 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct ValueT {
    BSFixedString ActiveStateName;
    unsigned __int64 ActiveSubgraphIdentifier;
    int iActiveStateID;
    unsigned short us[4];
    __forceinline ValueT& operator=(const ValueT& arOther) {
        ActiveStateName = arOther.ActiveStateName;
        ActiveSubgraphIdentifier = arOther.ActiveSubgraphIdentifier;
        iActiveStateID = arOther.iActiveStateID;
        us[0] = arOther.us[0];
        us[1] = arOther.us[1];
        us[2] = arOther.us[2];
        us[3] = arOther.us[3];
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    ValueT value;
    HandleEntry* next;
    void FUN_141631ce0(HandleEntry* apNext, const BSFixedString& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_141641ac0(HandleEntry* apEntries);
    bool FUN_14162d710(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d710
bool HandleKernel::FUN_14162d710(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->FUN_141631ce0(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_141641ac0(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->FUN_141631ce0(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->FUN_141631ce0(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14162d710

// @f4 0x14162d8b0
namespace f4m_14162d8b0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedSyncClipGenData, 0x98 bytes of saved generator state, copied as a plain struct)
struct SavedSyncClipGenData
{
    float afData[38];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x141631820
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >, 8>
    SyncClipMapTraits_t;
typedef BSTScatterTableKernel<SyncClipMapTraits_t> SyncClipMapKernel_t;

// src: PC_PDB_2019 0x14162d8b0
template bool SyncClipMapKernel_t::SetAt<SyncClipMapKernel_t::NoOpPreviousValueFunctor>(
    SyncClipMapKernel_t::Entry* apTable, unsigned int auiHashValue, const SyncClipMapKernel_t::Key& aKey, const SyncClipMapKernel_t::Value& aValue,
    SyncClipMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162d8b0

// @f4 0x14162dab0
namespace f4m_14162dab0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransform: translation, rotation, scale as 12 floats)
struct SavedHavokQsTransform
{
    float afData[12];
};

// src: PC_PDB_2019 (BShkbUtils::SavedTweenerModifierData, 0x68 bytes)
struct SavedTweenerModifierData
{
    SavedHavokQsTransform CurrentTransform;   // 0x00
    SavedHavokQsTransform StartTransform;     // 0x30
    float fDuration;                          // 0x60
    float fTime;                              // 0x64
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416318e0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    TweenerMapTraits_t;
typedef BSTScatterTableKernel<TweenerMapTraits_t> TweenerMapKernel_t;

// src: PC_PDB_2019 0x14162dab0
template bool TweenerMapKernel_t::SetAt<TweenerMapKernel_t::NoOpPreviousValueFunctor>(
    TweenerMapKernel_t::Entry* apTable, unsigned int auiHashValue, const TweenerMapKernel_t::Key& aKey, const TweenerMapKernel_t::Value& aValue,
    TweenerMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_14162dab0

// @f4 0x14162dcb0
namespace f4m_14162dcb0 {
struct KeyObj_14162dcb0 { void* pData; };
extern "C" void FUN_141b41d70(KeyObj_14162dcb0* dst, const KeyObj_14162dcb0* src);

struct ScatterEntry_14162dcb0;
extern "C" void FUN_141640230(ScatterEntry_14162dcb0* dst, ScatterEntry_14162dcb0* next, const KeyObj_14162dcb0* key, const uint8_t* value);

struct ScatterEntry_14162dcb0 {
    KeyObj_14162dcb0 key;
    uint8_t value;
    ScatterEntry_14162dcb0* next;
    __forceinline ScatterEntry_14162dcb0(ScatterEntry_14162dcb0* nextEntry, const KeyObj_14162dcb0& newKey, const uint8_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14162dcb0;
extern ScatterEntry_14162dcb0* FUN_141641bd0(ScatterTable_14162dcb0* table, ScatterEntry_14162dcb0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14162dcb0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14162dcb0* sentinel;
    bool FUN_14162dcb0(ScatterEntry_14162dcb0* entries, uint32_t hash, const KeyObj_14162dcb0* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x14162dcb0
bool ScatterTable_14162dcb0::FUN_14162dcb0(ScatterEntry_14162dcb0* entries, uint32_t hash, const KeyObj_14162dcb0* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14162dcb0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14162dcb0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14162dcb0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14162dcb0* freeEntry = FUN_141641bd0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14162dcb0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141640230(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14162dcb0), entry, sizeof(ScatterEntry_14162dcb0));
                        home->next = freeEntry;
                        FUN_141640230(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14162dcb0

// @f4 0x14162de20
namespace f4m_14162de20 {
struct Entry;
struct EntryValue;

struct ShortKeyTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    void FUN_14162de20(const uint16_t& key, const EntryValue& value, bool* inserted);
    bool FUN_14162c790(Entry* storage, uint32_t hash, const uint16_t& key,
                       const EntryValue& value, bool* inserted);
    void FUN_141643870();
};

void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);

void ShortKeyTable::FUN_14162de20(const uint16_t& key, const EntryValue& value, bool* inserted)
{
    uint32_t hashValue;
    FUN_141b107a0(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    while (!FUN_14162c790(entries, hash, key, value, inserted))
    {
        FUN_141643870();
    }
}
}   // namespace f4m_14162de20

// @f4 0x14162deb0
namespace f4m_14162deb0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141643940(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14162c920(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14162deb0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162c920(table, table->entries, keyHash, key, value, extra)) {
        FUN_141643940(table);
    }
}
}   // namespace f4m_14162deb0

// @f4 0x14162df40
namespace f4m_14162df40 {
struct FixedString
{
    const char* data;
};

struct MapEntry
{
    FixedString key;
    uint32_t value;
    MapEntry* next;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct StringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;

    bool FUN_14162ca90(MapEntry* storage, uint32_t hash, const FixedString& key,
                       const uint32_t& value, bool* inserted);
    void FUN_141643a10();
    void FUN_14162df40(const FixedString& key, const uint32_t& value, bool* inserted);
};

void StringTable::FUN_14162df40(const FixedString& key, const uint32_t& value, bool* inserted)
{
    uint32_t hashValue;
    FUN_141b10830(&hashValue, key.data, 0);
    const uint32_t hash = hashValue;
    while (!FUN_14162ca90(entries, hash, key, value, inserted))
    {
        FUN_141643a10();
    }
}
}   // namespace f4m_14162df40

// @f4 0x14162dfd0
namespace f4m_14162dfd0 {
// BSFixedString: a reference-counted string handle; the character data pointer is first.
struct BSFixedString
{
  const char *pData;
};

// The scatter-table base of BSAnimationGraphLoadScrapper's lookup table.
struct ScatterTableBase
{
  char pad_0000[0xd8];
  void *pTable;
};

void FUN_141b10830(unsigned int *crc, const char *data, unsigned int seed);
bool FUN_14162cc00(ScatterTableBase *self, void *pTable, unsigned int hash,
                   const BSFixedString *key, const void *const *value, void *previousValue);
void FUN_141643ae0(ScatterTableBase *self);

bool FUN_14162dfd0(ScatterTableBase *self, const BSFixedString *aKey,
                   const void *const *aValue, void *arPreviousValue)
{
  unsigned int crcValue;
  FUN_141b10830(&crcValue, aKey->pData, 0);
  const unsigned int hash = crcValue;
  bool result = FUN_14162cc00(self, self->pTable, hash, aKey, aValue, arPreviousValue);
  while (!result)
  {
    FUN_141643ae0(self);
    result = FUN_14162cc00(self, self->pTable, hash, aKey, aValue, arPreviousValue);
  }
  return result;
}
}   // namespace f4m_14162dfd0
