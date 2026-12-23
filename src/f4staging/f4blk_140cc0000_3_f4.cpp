// src/f4staging/f4blk_140cc0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140cc3120
namespace f4m_140cc3120 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (class BSSoundHandle, 8 bytes)
class BSSoundHandle
{
public:
    bool Release(bool abUnknown);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// BSSoundHandle::GetSoundType (pdb name; the bool result is tested here).
bool FUN_141ac81f0(BSSoundHandle* apHandle);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Field names are guesses from their use; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* GetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& aKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        entry_type* pEntry = BSTScatterTableKernel<Traits>::GetAt(pTable, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace
{
    // Fields named uiUnknown are not used here; the other names are guesses from their use.
    struct ReceiverData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        BSSoundHandle staticSound;
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint32_t uiUnknown58;  // meaning unknown
        bool bActive;
    };
}

// `anonymous namespace'::ReceiverData::SetTunedFreq
void FUN_140cc38c0(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::RecalcTunedFreq
void FUN_140cc3a00(ReceiverData* apReceiver);

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;

extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock
// The receiver table of RadioManager.cpp (its real symbol name is unknown).
extern BSTDefaultScatterTable<ReceiverHandle, ReceiverData*> DAT_143789608;

namespace RadioManager
{
    bool SetReceiverActive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiverRef, bool abActive);
}

// src: PC_PDB_2019 0x140cc3120
bool RadioManager::SetReceiverActive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiverRef, bool abActive)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    ReceiverData* pReceiver = 0;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DAT_145a6d678);

    if (DAT_143789608.GetAt(ahReceiverRef, pReceiver) && abActive != pReceiver->bActive)
    {
        pReceiver->bActive = abActive;
        if (abActive)
            FUN_140cc3a00(pReceiver);
        else
        {
            if (FUN_141ac81f0(&pReceiver->staticSound))
                pReceiver->staticSound.Release(false);
            FUN_140cc38c0(pReceiver, 0.0f);
        }
    }
    return pReceiver != 0;
}
}   // namespace f4m_140cc3120

// @f4 0x140cc3260
namespace f4m_140cc3260 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>)
template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey.iHandle, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

// The per-receiver radio state: only the volume (+0x50) is known.
struct RadioReceiverData_140cc3260
{
	char pad00[0x50];
	float fVolume;   // 0x50
};

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;
typedef BSTScatterTableEntry<ReceiverHandle, RadioReceiverData_140cc3260*, BSTScatterTableDefaultKVStorage> ReceiverEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<ReceiverHandle, RadioReceiverData_140cc3260*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<ReceiverHandle>, BSTScatterTableHeapAllocator<ReceiverEntry>, 8> > ReceiverKernel;

struct ReceiverMap_140cc3260
{
	unsigned __int64 uiPad00;
	ReceiverKernel kMap;   // 08
};

extern ReceiverMap_140cc3260 DAT_143789600;
extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock
extern const float DAT_142c48d60;       // 1.0f

namespace RadioManager
{
	bool SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afVolume);
}

// src: PC_PDB_2019 0x140cc3260
bool RadioManager::SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afVolume)
{
	if (afVolume > DAT_142c48d60)
		afVolume = DAT_142c48d60;
	else if (!(afVolume >= 0.0f))
		afVolume = 0.0f;

	RadioReceiverData_140cc3260* pReceiver = 0;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(DAT_145a6d678);
	if (DAT_143789600.kMap.GetAt(ahReceiverRef, pReceiver))
		pReceiver->fVolume = afVolume;
	return pReceiver != 0;
}
}   // namespace f4m_140cc3260

// @f4 0x140cc3340
namespace f4m_140cc3340 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>)
template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey.iHandle, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

// src: PC_PDB_2019 (`anonymous namespace'::ReceiverData). The anonymous namespace's mangled
// name is unit-specific, so the two callees go by their placeholder names.
class ReceiverData
{
public:
	void FUN_140cc3980(float afFrequency);   // SetCurrFreq
	void FUN_140cc3a00();                    // RecalcTunedFreq

	char pad00[0x5c];
	bool bTuned;   // 5c
};

extern __declspec(thread) int DAT_146a8c9c0;

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
	~AutoMemContext() { DAT_146a8c9c0 = iOld; }
	int iOld;
};

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;
typedef BSTScatterTableEntry<ReceiverHandle, ReceiverData*, BSTScatterTableDefaultKVStorage> ReceiverEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<ReceiverHandle, ReceiverData*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<ReceiverHandle>, BSTScatterTableHeapAllocator<ReceiverEntry>, 8> > ReceiverKernel;

struct ReceiverMap_140cc3340
{
	unsigned __int64 uiPad00;
	ReceiverKernel kMap;   // 08
};

extern ReceiverMap_140cc3340 DAT_143789600;
extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock

namespace RadioManager
{
	bool SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afFrequency);
}

// src: PC_PDB_2019 0x140cc3340
bool RadioManager::SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afFrequency)
{
	AutoMemContext kMemContext(0x2f);
	ReceiverData* pReceiver = 0;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(DAT_145a6d678);
	if (DAT_143789600.kMap.GetAt(ahReceiverRef, pReceiver))
	{
		pReceiver->FUN_140cc3980(afFrequency);
		if (pReceiver->bTuned)
			pReceiver->FUN_140cc3a00();
	}
	return pReceiver != 0;
}
}   // namespace f4m_140cc3340

// @f4 0x140cc3450
namespace f4m_140cc3450 {
enum MEM_CONTEXT { kAudioContext = 47 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct ReceiverData;
struct ReceiverEntry {
    uint32_t handle;
    ReceiverData* value;
    ReceiverEntry* next;
};

struct ReceiverTable {
    class const_iterator {
    public:
        const_iterator(const ReceiverEntry* entries, unsigned capacity, bool atEnd)
            : current(nullptr), limit(nullptr)
        {
            if (entries) {
                limit = entries + capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = entries;
                    const ReceiverEntry* link = nullptr;
                    while (!link && current < limit) {
                        link = current->next;
                        if (!link)
                            ++current;
                    }
                }
            }
        }

        bool operator!=(const const_iterator& rhs) const { return current != rhs.current; }
        const ReceiverEntry* operator->() const { return current; }
        const_iterator& operator++()
        {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }

    private:
        const ReceiverEntry* current;
        const ReceiverEntry* limit;
    };

    const_iterator begin() const { return const_iterator(entries, size, false); }
    const_iterator end() const { return const_iterator(entries, size, true); }

    unsigned allocatorPadding;
    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    const ReceiverEntry* terminator;
    void* allocator;
    ReceiverEntry* entries;
};

struct TransmitterUpdate {};

struct ReceiverUpdate {
    const float& elapsed;

    BSContainer::ForEachResult FUN_140cc7f30(const TransmitterUpdate&, ReceiverData* receiver) const;
};

struct TransmitterTable {
    BSContainer::ForEachResult FUN_140cc9c30(const TransmitterUpdate& update);
};

extern "C" BSReadWriteLock DAT_145a6d678;
extern "C" float DAT_145b5b6d0;
extern "C" uint32_t DAT_145a6be38;
extern "C" ReceiverTable DAT_143789608;
extern "C" TransmitterTable DAT_1437895d8;
extern "C" bool DAT_1437894e8;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc3450
void Update()
{
    AutoMemContext memoryContext(kAudioContext);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(DAT_145a6d678);
    const float elapsed = DAT_145b5b6d0;
    DAT_145a6be38 = 0;
    const ReceiverUpdate receiverUpdate = {elapsed};
    const TransmitterUpdate transmitterUpdate;

    ReceiverTable::const_iterator entry = DAT_143789608.begin();
    const ReceiverTable::const_iterator end = DAT_143789608.end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; entry != end && result == BSContainer::kContinue; ++entry)
        result = receiverUpdate.FUN_140cc7f30(transmitterUpdate, entry->value);

    DAT_1437895d8.FUN_140cc9c30(transmitterUpdate);
    DAT_1437894e8 = false;
}
}
}   // namespace f4m_140cc3450
