// src/f4staging/f4blk_1416a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

// @f4 0x1416ad070
namespace f4m_1416ad070 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_1416ad070(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_1416ad070(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_1416ad070

// @f4 0x1416ad1e0
namespace f4m_1416ad1e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02fb8;
extern SingletonSource DAT_145b030c0;
Singleton* FUN_1416ac220(SingletonSource* source);

// Creates the global object on first use.
void FUN_1416ad1e0()
{
    if (!DAT_145b02fb8)
        DAT_145b02fb8 = FUN_1416ac220(&DAT_145b030c0);
}
}   // namespace f4m_1416ad1e0

// @f4 0x1416ad210
namespace f4m_1416ad210 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02fb8;
extern SingletonSource DAT_145b030c0;
Singleton* FUN_1416ac220(SingletonSource* source);

// Creates the global object on first use.
void FUN_1416ad210()
{
    if (!DAT_145b02fb8)
        DAT_145b02fb8 = FUN_1416ac220(&DAT_145b030c0);
}
}   // namespace f4m_1416ad210

// @f4 0x1416ad260
namespace f4m_1416ad260 {
extern char* DAT_145b02fb8;
extern char DAT_1416ad4e0;

void FUN_1416abad0(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global (a second copy). Name unknown.
void FUN_1416ad260()
{
    if (DAT_145b02fb8) {
        FUN_1416abad0(DAT_145b02fb8 + 0x10, &DAT_1416ad4e0, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ad260

// @f4 0x1416ad2a0
namespace f4m_1416ad2a0 {
struct Holder_1416ad2a0
{
    char pad[0x10];
    char member[8];
};

extern Holder_1416ad2a0* DAT_145b02fb8;
extern char DAT_1416ad4e0;

void FUN_1416abad0(void* member, void* arg, bool flag);

void FUN_1416ad2a0()
{
    if (DAT_145b02fb8)
    {
        FUN_1416abad0(DAT_145b02fb8->member, &DAT_1416ad4e0, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ad2a0

// @f4 0x1416ad2e0
namespace f4m_1416ad2e0 {
// ---------------------------------------------------------------------------
// Types used by the animation stance data loading code.
// ---------------------------------------------------------------------------

namespace BSStringPool {
	struct Entry;
}

// A string with its own fixed-size buffer.  src: PDB 1.10.155
template <unsigned short N>
class BSStaticStringT
{
public:
	char pMemberString[N];
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

// A node of the animation graph; the value that names a subgraph.  src: PDB 1.10.155
struct SubgraphIdentifier
{
	SubgraphIdentifier(unsigned __int64 aulIdentifier);

	unsigned __int64 ulIdentifier;
};

namespace BSResource {
	class Stream;
}

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155
template <class T, template <class> class RefPolicy>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// src: PDB 1.10.155
class NiBinaryStream
{
public:
	void* pVtbl;
	unsigned __int64 m_uiAbsoluteCurrentPos;
};

// A stream over a resource file; its storage sits at 0x10.  src: PDB 1.10.155
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
	BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
	void* pBuffer;
	unsigned __int64 uiStreamPos;
	int eLastError;
};

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

class AnimationBoneTransformData;
class NiAVObject;

// src: PDB 1.10.155
class IAnimationStanceData : public BSIntrusiveRefCounted
{
public:
	virtual ~IAnimationStanceData();
	virtual void AddNodeLocationData(unsigned int auiNodeIndex, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(unsigned int auiNodeIndex, const void* apLocationPoint, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(const void* apTransformData, unsigned int auiNodeIndex, const void* apLocationPoint, const void* apLocationPoint2);
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apRoot, void* apOut);
	virtual void GenerateFireLocationDataArray(unsigned int auiNodeIndex, const NiAVObject* apRoot, const void* apLocationPoint, void* apOut);
	virtual const BSFixedString* GetType();
	virtual bool LoadBinary(NiBinaryStream* apStream);
};

// src: PDB 1.10.155
template <class T>
struct IBSTCreator
{
	virtual ~IBSTCreator();
	virtual T* Create();
	virtual void Destroy(const T* apObject);
};

// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableDefaultKVStorage
{
	KeyT Key;
	ValueT Value;
};

// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<KeyT, ValueT>
{
	BSTScatterTableEntry* pNext;
};

// The open-addressing table that backs a static hash map.  src: PDB 1.10.155
template <class EntryT>
struct BSTScatterTableKernel
{
	unsigned char pAllocatorStorage[0xc];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	EntryT* pTerminator;
	unsigned char pTableStorage[0xc0];
	EntryT* pTable;
};

// src: PDB 1.10.155
template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

// src: PDB 1.10.155
template <class KeyT, class ValueT, unsigned int N, template <class> class SingletonPolicy>
class BSTFactoryManager : public BSTSingletonImplicit<BSTFactoryManager<KeyT, ValueT, N, SingletonPolicy> >
{
public:
	typedef BSTScatterTableEntry<KeyT, ValueT*> TableEntry;

	BSTScatterTableKernel<TableEntry> Factories;
};

// src: PDB 1.10.155
class AnimationStanceDataHelperSingleton
{
public:
	bool AddStanceDataForSubgraph(const SubgraphIdentifier& arIdentifier, const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arStanceData);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit> AnimationStanceDataFactoryManager;
typedef AnimationStanceDataFactoryManager::TableEntry AnimationStanceDataFactoryEntry;

// src: PDB 1.10.155
class BSAnimationDBData
{
public:
	virtual ~BSAnimationDBData();          // vtable slot 0
	virtual bool GetDBDataTypeImpl();      // vtable slot 1
};

// src: PDB 1.10.155
struct AnimationStanceDataSingletonDBData : BSAnimationDBData
{
private:
	virtual bool LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream);  // vtable slot 2

public:
	SubgraphIdentifier IdentifierForData;
};

// ---------------------------------------------------------------------------
// External routines and data.  The constructors and destructors below keep the
// names the executable binds them to; the two objects they build are released
// by explicit calls, so the function carries no exception cleanup for them.
// ---------------------------------------------------------------------------

void FUN_141b93840(BSResourceNiBinaryStream* apStream, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abTakeOwnership, bool abSync);
void FUN_141b93a00(BSResourceNiBinaryStream* apStream);
void FUN_141b41ca0(BSFixedString* apString);   // BSFixedString::BSFixedString  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* apString);   // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void FUN_1416ebde0(BSResourceNiBinaryStream& arStream, BSFixedString& arString);  // SaveLoadBinaryHelpers  // src: PDB 1.10.155

namespace BSCRC32 {
	void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aullData, unsigned int auiLen);
}

namespace FilePathUtilities {
	bool SplitPath(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
	bool SplitExt(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
}

extern "C" {
extern unsigned __int64 DAT_145b02fb8;
extern const char DAT_142c4bb83[];
extern unsigned __int64 (*DAT_142c17970)(const char* apString, char** appEnd, int aiRadix);
}

// The lookup of the factory table: the entry whose key matches, or null.
inline AnimationStanceDataFactoryEntry* FindStanceDataFactory(const BSTScatterTableKernel<AnimationStanceDataFactoryEntry>& arTable, unsigned int auiCRC, const BSFixedString& arKey)
{
	if (arTable.pTable == nullptr)
	{
		return nullptr;
	}

	AnimationStanceDataFactoryEntry* pEntry = &arTable.pTable[auiCRC & (arTable.uiSize - 1)];
	if (pEntry == nullptr || pEntry->pNext == nullptr)
	{
		return nullptr;
	}

	for (; pEntry->Key.pData != arKey.pData; pEntry = pEntry->pNext)
	{
		AnimationStanceDataFactoryEntry* pNext = pEntry->pNext;
		if (pNext == nullptr || pNext == arTable.pTerminator)
		{
			return nullptr;
		}
	}

	return pEntry;
}

// ---------------------------------------------------------------------------
// AnimationStanceDataSingletonDBData::LoadImpl
// ---------------------------------------------------------------------------

// src: PC_PDB_2019 0x1416ad2e0
bool AnimationStanceDataSingletonDBData::LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream)
{
	bool result = false;

	BSResourceNiBinaryStream stanceDataFile;
	FUN_141b93840(&stanceDataFile, arpStream, true, false);

	BSFixedString stanceDataType;
	FUN_141b41ca0(&stanceDataType);
	FUN_1416ebde0(stanceDataFile, stanceDataType);

	IAnimationStanceData* pStanceData = nullptr;

	AnimationStanceDataFactoryManager* pFactoryManager = &AnimationStanceDataFactoryManager::QInstance();

	unsigned int aiCRC;
	BSCRC32::GenerateCRC(aiCRC, reinterpret_cast<unsigned __int64>(stanceDataType.pData), 0);

	AnimationStanceDataFactoryEntry* pEntry = nullptr;
	if (pFactoryManager->Factories.pTable != nullptr)
	{
		AnimationStanceDataFactoryEntry* pCursor = &pFactoryManager->Factories.pTable[aiCRC & (pFactoryManager->Factories.uiSize - 1)];
		if (pCursor != nullptr && pCursor->pNext != nullptr)
		{
			while (pCursor->Key.pData != stanceDataType.pData)
			{
				pCursor = pCursor->pNext;
				if (pCursor != nullptr && pCursor != pFactoryManager->Factories.pTerminator) continue;
				pCursor = nullptr;
				break;
			}
			pEntry = pCursor;
		}
	}

	if (pEntry != nullptr)
	{
		IBSTCreator<IAnimationStanceData>* pCreator = pEntry->Value;
		if (pCreator != nullptr)
		{
			pStanceData = pCreator->Create();
		}
	}

	BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spstanceData;
	spstanceData.pPtr = pStanceData;

	if (pStanceData != nullptr)
	{
		_InterlockedIncrement(reinterpret_cast<long*>(&pStanceData->uiRefCount));

		if (pStanceData->LoadBinary(&stanceDataFile))
		{
			BSStaticStringT<260> identifier;
			BSStaticStringT<260> unusedPath;
			BSStaticStringT<260> unusedExt;

			unusedPath.pString = nullptr;
			unusedPath.sLen = 0;
			unusedPath.sMaxLen = 0;
			identifier.pString = nullptr;
			identifier.sLen = 0;
			identifier.sMaxLen = 0;
			unusedExt.pString = nullptr;
			unusedExt.sLen = 0;
			unusedExt.sMaxLen = 0;

			FilePathUtilities::SplitPath(apAssetName, unusedPath, identifier);

			const char* pIdentifier = identifier.pString != nullptr ? identifier.pString : DAT_142c4bb83;
			FilePathUtilities::SplitExt(pIdentifier, identifier, unusedExt);

			const char* pNumber = identifier.pString != nullptr ? identifier.pString : DAT_142c4bb83;
			unsigned __int64 uiIdentifier = DAT_142c17970(pNumber, nullptr, 10);

			this->IdentifierForData = SubgraphIdentifier(uiIdentifier);

			AnimationStanceDataHelperSingleton* pHelper = reinterpret_cast<AnimationStanceDataHelperSingleton*>(DAT_145b02fb8);
			result = pHelper->AddStanceDataForSubgraph(this->IdentifierForData, spstanceData);
		}

		if (_InterlockedDecrement(reinterpret_cast<long*>(&pStanceData->uiRefCount)) == 0)
		{
			delete pStanceData;
		}
	}

	FUN_141b41e60(&stanceDataType);
	FUN_141b93a00(&stanceDataFile);

	return result;
}
}   // namespace f4m_1416ad2e0

// @f4 0x1416ad4e0
namespace f4m_1416ad4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1416ad4e0()
{
}
}   // namespace f4m_1416ad4e0

// @f4 0x1416ad4f0
namespace f4m_1416ad4f0 {
// Does nothing (an empty override or callback).
void FUN_1416ad4f0()
{
}
}   // namespace f4m_1416ad4f0

// @f4 0x1416ad500
namespace f4m_1416ad500 {
extern char DAT_145b030c0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416ad500() const;
};

const void* BGSProcedureRangeExecState::FUN_1416ad500() const
{
    return &DAT_145b030c0;
}
}   // namespace f4m_1416ad500

// @f4 0x1416ad510
namespace f4m_1416ad510 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1416ad590(void*);

void FUN_1416ad510(Object* apArg1)
{
    FUN_1416ad590(&apArg1->m8);
}
}   // namespace f4m_1416ad510

// @f4 0x1416ad520
namespace f4m_1416ad520 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1416ad520
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1416ad520(HashTableHeader_1416ad520* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1416ad520

// @f4 0x1416ad590
namespace f4m_1416ad590 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1416ad590 { uint64_t key; void* value; ScatterEntry_1416ad590* next; };

struct ScatterTable_1416ad590 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1416ad590* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1416ad590* entries;

    __forceinline ScatterEntry_1416ad590* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_1416ad590* result = 0;
        if (entries) {
            ScatterEntry_1416ad590* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_1416ad590(ScatterTable_1416ad590* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_1416ad590

// @f4 0x1416ad630
namespace f4m_1416ad630 {
// src: PC_PDB_2019 0x1416ad630
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAnimationStanceData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IAnimationStanceData;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14382c0cc;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14382c0cc), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145b02fc0;
extern uint32_t DAT_145b030b8;
extern FactoryInstance DAT_145b02fd0;
void FUN_142bfc690();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145b02fc0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145b02fc0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145b02fc0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145b030b8 & 1))
    {
        DAT_145b030b8 |= 1;
        new (&DAT_145b02fd0) FactoryInstance;
        atexit(FUN_142bfc690);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145b02fc0 = 2;
    }
    return DAT_145b02fd0;
}
}   // namespace f4m_1416ad630

// @f4 0x1416ad7e0
namespace f4m_1416ad7e0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1416ada80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1416ad7e0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1416ada80(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1416ad7e0

// @f4 0x1416ad8f0
namespace f4m_1416ad8f0 {
// FUN_1416ad8f0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1416ad8f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1416ab7f0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1416ad8f0
{
	void*           vtbl;   // 00
	Table_1416ad8f0 table;  // 08

	void FUN_1416ad8f0(void* const& a_key, void* a_value);
};
void Owner_1416ad8f0::FUN_1416ad8f0(void* const& a_key, void* a_value)
{
	Table_1416ad8f0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1416ab7f0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1416ad8f0

// @f4 0x1416ad950
namespace f4m_1416ad950 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1416ab7f0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1416ad950(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1416ab7f0(a, b, c, d, &value);
}
}   // namespace f4m_1416ad950

// @f4 0x1416ad980
namespace f4m_1416ad980 {
struct FUN_1416ad980_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_1416ad980_Hash {
    uint32_t value;
};

void FUN_141b10830(FUN_1416ad980_Hash* result, uint64_t key, int seed);
void* FUN_1416ab7f0(FUN_1416ad980_Table* table, void* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);

// Hashes the key and looks it up in the table's entry storage together with the supplied value.
void* FUN_1416ad980(FUN_1416ad980_Table* table, const uint64_t* key, uint64_t value)
{
    FUN_1416ad980_Hash hash;
    FUN_141b10830(&hash, *key, 0);
    uint64_t pending = value;
    return FUN_1416ab7f0(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_1416ad980

// @f4 0x1416ada80
namespace f4m_1416ada80 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1416ad070(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1416ada80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1416ad070(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416ada80

// @f4 0x1416adbd0
namespace f4m_1416adbd0 {
struct HashMap_1416adbd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1416abc60(HashMap_1416adbd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1416ad7e0(HashMap_1416adbd0* map);

void FUN_1416adbd0(HashMap_1416adbd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416abc60(map, map->entries, keyHash, key, value, &result))
        FUN_1416ad7e0(map);
}
}   // namespace f4m_1416adbd0

// @f4 0x1416adcf0
namespace f4m_1416adcf0 {
extern "C" unsigned int DAT_145b03118;
extern "C" void* DAT_145b03110;
extern "C" void* DAT_145b03120;
extern "C" char DAT_145b03100;
extern "C" char DAT_145b03108;
extern "C" char DAT_142dc0bc0;
extern "C" char DAT_142dc0be0;
extern "C" char DAT_142dc0c20;
extern "C" char DAT_142dc0c40;
extern "C" char DAT_142bfc6e0;
extern "C" char DAT_142bfc6d0;
extern "C" void FUN_142936bcc(void (*fn)());
extern "C" void* FUN_1416ad630();
extern "C" void FUN_141b10830(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool FUN_1416af420(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void FUN_1416b2510(void* table);

// src: PC_PDB_2019 0x1416adcf0
void FUN_1416adcf0()
{
    unsigned int guard = DAT_145b03118;
    if ((guard & 1) == 0)
    {
        DAT_145b03118 = guard | 1;
        void* factory = &DAT_142dc0bc0;
        DAT_145b03110 = factory;
        {
            void* factoryObj = &DAT_145b03110;
            void* table;
            {
                void* mgr = FUN_1416ad630();
                table = (char*)mgr + 8;
            }
            unsigned int crc;
            FUN_141b10830(&crc, *(unsigned __int64*)&DAT_145b03100, 0);
            unsigned int crcVal = crc;
            char functor;
            void** valueSlot = &factoryObj;
            while (!FUN_1416af420(table, *(void**)((char*)table + 0xd8), crcVal, &DAT_145b03100, valueSlot, &functor))
                FUN_1416b2510(table);
        }
        void* vt2 = &DAT_142dc0be0;
        DAT_145b03110 = vt2;
        FUN_142936bcc((void (*)())&DAT_142bfc6e0);
    }

    unsigned int guard2 = DAT_145b03118;
    if ((guard2 & 2) == 0)
    {
        DAT_145b03118 = guard2 | 2;
        void* factory = &DAT_142dc0c20;
        DAT_145b03120 = factory;
        {
            void* factoryObj = &DAT_145b03120;
            void* table;
            {
                void* mgr = FUN_1416ad630();
                table = (char*)mgr + 8;
            }
            unsigned int crc;
            FUN_141b10830(&crc, *(unsigned __int64*)&DAT_145b03108, 0);
            unsigned int crcVal = crc;
            char functor;
            void** valueSlot = &factoryObj;
            while (!FUN_1416af420(table, *(void**)((char*)table + 0xd8), crcVal, &DAT_145b03108, valueSlot, &functor))
                FUN_1416b2510(table);
        }
        void* vt2 = &DAT_142dc0c40;
        DAT_145b03120 = vt2;
        FUN_142936bcc((void (*)())&DAT_142bfc6d0);
    }
}
}   // namespace f4m_1416adcf0
