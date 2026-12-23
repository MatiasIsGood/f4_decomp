// src/f4staging/f4blk_141c00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c0d570
namespace f4m_141c0d570 {
struct Arg1;
struct Object;
struct Arg2;
class Type3_0;

void FUN_141b10830(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	FUN_141b10830(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x70];
	HashTable0 k70;
};
#pragma pack(pop)

struct Arg2
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

void FUN_141c0d690(Object*, unsigned __int64, Arg2*);

void FUN_141c0d570(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 hv0;
	bool r0 = Get(apThis->k70, apArg1->u0, hv0);
	if (r0)
	{
	FUN_141c0d690(apThis, hv0, apArg2);
	return;
	}
	Type3_0* v0 = (Type3_0*)apArg2->p0;
	if (v0)
	{
	apArg2->p0 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
}
}   // namespace f4m_141c0d570

// @f4 0x141c0d640
namespace f4m_141c0d640 {
struct NiControllerSequence;

struct NiPointer
{
    NiControllerSequence* m_pObject;
};

struct NiControllerSequence
{
    virtual void vf0();
    virtual void vf1();
    volatile long m_uiRefCount;
};

__declspec(noalias) void FUN_141c0d690(void*, NiControllerSequence*, NiPointer*);

void FUN_141c0d640(void* a1, NiControllerSequence* pkSequence, void* a3)
{
    NiPointer spsequence;
    spsequence.m_pObject = 0;
    FUN_141c0d690(a1, pkSequence, &spsequence);
    if (spsequence.m_pObject)
    {
        if (_InterlockedDecrement(&spsequence.m_pObject->m_uiRefCount) == 0)
        {
            return spsequence.m_pObject->vf1();
        }
    }
}
}   // namespace f4m_141c0d640

// @f4 0x141c0d9a0
namespace f4m_141c0d9a0 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void RemoveAll() {
        for (unsigned short i = 0; i < m_usSize; i++) {
            m_pBase[i] = 0;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveSet {
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pUnknown00;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Called on each entry's key and value as it is cleared.
    static void NoOpFunctor(const key_type& aKey, const mapped_type& aValue);

    void Clear() {
        if (Allocator.pEntries) {
            entry_type* pEntry = Allocator.pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = nullptr;
                    pEntry->key.~key_type();
                }
                ++pEntry;
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    typename Traits::allocator_type Allocator;
};

class NiControllerSequence;
class NiControllerManager;
class BSAnimNoteListener;

typedef BSTScatterTableTraits<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage> >,
                              8>
    SequenceMapTraits;

class NiObject : public NiRefObject {
};

class NiControllerSequence : public NiObject {
public:
    void ClearTargets();
    void SetOwner(NiControllerManager* pkOwner) { m_pkOwner = pkOwner; }

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    NiControllerManager* m_pkOwner;    // +0x60
};

class NiTimeController : public NiObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class NiControllerManager : public NiTimeController {
public:
    void RemoveAllSequences();

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;      // +0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;             // +0x60
    BSTScatterTableKernel<SequenceMapTraits> m_kStringMap;                  // +0x70
    BSAnimNoteListener* pListener;                                         // +0xa0
    bool m_bCumulative;                                                    // +0xa8
};

// src: PC_PDB_2019 0x141c0d9a0
void NiControllerManager::RemoveAllSequences()
{
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence) {
            pkSequence->ClearTargets();
            pkSequence->SetOwner(nullptr);
        }
    }
    m_kSequenceArray.RemoveAll();
    m_kStringMap.Clear();
}
}   // namespace f4m_141c0d9a0

// @f4 0x141c0da90
namespace f4m_141c0da90 {
class NiControllerSequence
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual bool Deactivate(float afEaseOutTime, bool abTransition);
};

template <class T>
class NiTPrimitiveSet
{
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
    unsigned int m_uiGrowBy;

    unsigned int GetSize() const { return m_uiUsed; }
    T GetAt(unsigned int i) const { return m_pBase[i]; }
    void SetAt(unsigned int i, const T& e) { m_pBase[i] = e; }
    void RemoveAtAndFill(unsigned int i)
    {
        --m_uiUsed;
        m_pBase[i] = m_pBase[m_uiUsed];
    }
};

class NiControllerManager
{
public:
    char pad00[0x60];
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;     // 0x60

    bool DeactivateSequenceAndRemoveFromActive(NiControllerSequence* apSequence);
};

// src: PC_PDB_2019 0x141c0da90
bool NiControllerManager::DeactivateSequenceAndRemoveFromActive(NiControllerSequence* apSequence)
{
    bool bRemoved = false;
    if (apSequence->Deactivate(0.0f, false))
    {
        for (unsigned int i = 0; i < m_kActiveSequences.GetSize() && !bRemoved; i++)
        {
            if (m_kActiveSequences.GetAt(i) == apSequence)
            {
                m_kActiveSequences.RemoveAtAndFill(i);
                bRemoved = true;
            }
        }
    }
    return bRemoved;
}
}   // namespace f4m_141c0da90

// @f4 0x141c0db10
namespace f4m_141c0db10 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

class NiObject : public NiRefObject {
};

class NiObjectNET;
class NiControllerSequence;

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    void* m_spNext;
};

// Q14: layout stand-in for NiTObjectArray<NiPointer<NiControllerSequence> > (not used by this function)
struct NiControllerSequenceArray {
    void* vtbl;
    NiControllerSequence** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy. It reads the key object itself as a 64-bit value (not the string's
// member): only this form gives the original's stack slots for the three hash temporaries
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAtImpl(const key_type& arKey, mapped_type& arValue) const
    {
        const entry_type* pEntry = this->GetAt(pEntries, HashKey(arKey), arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    void* unk18;
    entry_type* pEntries;
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    bool CrossFade(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
        bool bStartOver, float fWeight, const BSFixedString& kTimeSyncSeqName);
    bool CrossFade(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
        bool bStartOver, float fWeight, NiControllerSequence* pkTimeSyncSeq);

    NiControllerSequenceArray m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// src: PC_PDB_2019 0x141c0db10
bool NiControllerManager::CrossFade(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
    bool bStartOver, float fWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    if (m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence)) {
        NiControllerSequence* pkDestSequence;
        if (m_kStringMap.GetAt(kDestSequenceName, pkDestSequence)) {
            if (kTimeSyncSeqName.QString()) {
                NiControllerSequence* pkTimeSyncSeq;
                if (!m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
                    return false;
                return CrossFade(pkSourceSequence, pkDestSequence, fDuration, iPriority, bStartOver, fWeight, pkTimeSyncSeq);
            }
            return CrossFade(pkSourceSequence, pkDestSequence, fDuration, iPriority, bStartOver, fWeight, 0);
        }
    }
    return false;
}
}   // namespace f4m_141c0db10

// @f4 0x141c0dd10
namespace f4m_141c0dd10 {
struct NiControllerSequence;
struct Entry;
struct NiControllerManager;

struct NiControllerSequence
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknownVirtual068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140(float, int);

    uint8_t unknown008[0x60];
    int unknown068;
};

struct Entry
{
    uint8_t unknown000[0x68];
    int unknown068;
};

struct NiControllerManager
{
    bool CrossFade(NiControllerSequence*, Entry*, float, int, bool, float, void*);

};

bool FUN_141c15670(Entry*, char, bool, float, float, void*, bool);  // NiControllerSequence::Activate (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
bool NiControllerManager::CrossFade(NiControllerSequence* sourceSequence, Entry* destSequence, float duration, int priority, bool startOver, float weight, void* timeSyncSeq)
{
    bool flag;

    if (sourceSequence->unknown068 != 0 && destSequence->unknown068 == 0)
    {
        sourceSequence->unknown140(duration, 0);
        flag = FUN_141c15670(destSequence, (char)priority, startOver, weight, duration, timeSyncSeq, false);
        return flag;
    }
    return false;
}
}   // namespace f4m_141c0dd10

// @f4 0x141c0dda0
namespace f4m_141c0dda0 {
// src: PC_PDB_2019 0x141c0dda0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// src: PDB 1.10.155 (member, both BlendFromSequence overloads and their parameters)
class NiControllerManager
{
public:
    bool BlendFromSequence(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
        float fDuration, const BSFixedString& kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight,
        const BSFixedString& kTimeSyncSeqName);
    bool BlendFromSequence(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence,
        float fDuration, const BSFixedString& kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight,
        NiControllerSequence* pkTimeSyncSeq);

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from one sequence to another, both named; the sequence to keep time with is optional (an empty name).
// Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromSequence(const BSFixedString& kSourceSequenceName,
    const BSFixedString& kDestSequenceName, float fDuration, const BSFixedString& kDestTextKey, int iPriority,
    float fSourceWeight, float fDestWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence) ||
        !m_kStringMap.GetAt(kDestSequenceName, pkDestSequence))
        return false;

    NiControllerSequence* pkTimeSyncSeq = 0;
    if (kTimeSyncSeqName.QString() && !m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
        return false;

    return BlendFromSequence(pkSourceSequence, pkDestSequence, fDuration, kDestTextKey, iPriority, fSourceWeight,
        fDestWeight, pkTimeSyncSeq);
}
}   // namespace f4m_141c0dda0
