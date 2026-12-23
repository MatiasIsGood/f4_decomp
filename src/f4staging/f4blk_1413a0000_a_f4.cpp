// src/f4staging/f4blk_1413a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <stdint.h>

// @f4 0x1413aa0a0
namespace f4m_1413aa0a0 {
// The object the native function is bound to.
struct Self_1413aa0a0;
// The object the native function returns.
struct Return_1413aa0a0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413aa0a0;
struct VirtualMachine_1413aa0a0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413aa0a0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413aa0a0
{
	~Variable_1413aa0a0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413aa0a0& operator=(Variable_1413aa0a0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413aa0a0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* FUN_1413aa320(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_1413a99f0(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413aa0a0(Variable_1413aa0a0& arSelf,
	Return_1413aa0a0* (*apStub)(IVirtualMachine_1413aa0a0*, unsigned int, Self_1413aa0a0*), VirtualMachine_1413aa0a0* apVM,
	unsigned int auiStackID, Variable_1413aa0a0& arRetValue)
{
	Self_1413aa0a0* pSelf = static_cast<Self_1413aa0a0*>(FUN_1413aa320(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413aa0a0 kResult;
		FUN_1413a99f0(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413aa0a0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413aa0a0

// @f4 0x1413aa900
namespace f4m_1413aa900 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class BGSLocationRefType;

struct SpecialRefMetaData
{
    enum FLAG
    {
        kDead = 0
    };
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation
{
public:
    unsigned int GetRefTypeFlagValueCount(BGSLocationRefType* apRefType, SpecialRefMetaData::FLAG aeFlag, bool abValue, unsigned int* apTotal, bool abIncludeChildren);
};

extern const char DAT_142d99690[];

// GameScript::`anonymous namespace'::mem_Location_GetRefTypeDeadCount
// src: PC_PDB_2019 0x1413aa900
unsigned int FUN_1413aa900(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf, BGSLocationRefType* arg1)
{
    unsigned int uiResult = 0;
    if (arg1)
    {
        uiResult = apSelf->GetRefTypeFlagValueCount(arg1, SpecialRefMetaData::kDead, true, 0, true);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d99690), auiStackID, BSScript::Severity_Error);
    }
    return uiResult;
}
}   // namespace f4m_1413aa900

// @f4 0x1413aa9c0
namespace f4m_1413aa9c0 {
// src: PC_PDB_2019 0x1413aa9c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)

class BGSKeyword;
class BGSKeywordForm;
class BGSLocation;
class BSTArrayHeapAllocator;
struct SpecialRefMetaData;
class TBO_InstanceData;
class TESFullName;
class TESObjectREFR;
template <class T0, class T1> class BSPointerHandle;
template <class T0> class BSScrapArray;
template <class T0, class T1> class BSTArray;
template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;
template <class T0, class T1> struct BSTTuple;
template <int I0, int I1> class BSUntypedPointerHandle;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash; its parameter name is ours)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue; the game
// keeps the destructor out of line, so the text declares it where the PDB lists none)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }
    void Set(const TLookupKey& aKey, const TMappedValue& aValue) { Key = aKey; Value = aValue; }
private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    void Construct(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
    {
        TStorage<TLookup, TStored>::Set(aKey, aValue);
        pNext = apNext;
    }
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator; the 8-byte storage is sized so the entries pointer lands at its offset in the table)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    unsigned char unknown000[0x8];
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// The scatter tables' shared empty terminator entry, kept at this address (no map name; the PDB's QTerminatorAddr returns it).
extern unsigned int DAT_143817fe4;

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the hash-policy base, the nested functor, the constructor,
// HashToIndex, HashToEntry and GetAt; SetAt is declared only, where the game's copy is; the single base puts the
// terminator and entries offsets where the game's stores put them)
template <class TTraits>
class BSTScatterTableKernel : public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&DAT_143817fe4))
    {
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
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

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, ResolveImpl forms SetAtImpl, QContainsKeyImpl and
// QSizeImpl, the table; Rehash and the destructor are declared only, where the game's copies are; the Entries,
// Capacity, FreeCount and Sentinel accessors and the Insert and Find forms are ours, built over those members)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

protected:
    ~BSTScatterTableBase();

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            Rehash();
        }
        return true;
    }

    bool QContainsKeyImpl(const KeyType& aKey) const
    {
        return this->GetAt(pTable, this->Hash(aKey), aKey) != 0;
    }

    unsigned int QSizeImpl() const { return uiSize - uiFree; }

public:
    EntryType* Entries() const { return pTable; }
    unsigned int Capacity() const { return uiSize; }
    unsigned int FreeCount() const { return uiFree; }
    EntryType* Sentinel() const { return pTerminator; }

    void Insert(EntryType* apEntries, const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        if (!this->SetAt(apEntries, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            do
            {
                Rehash();
            } while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler));
        }
    }

    EntryType* Find(EntryType* apEntries, unsigned int auiCapacity, EntryType* apSentinel, const KeyType& aKey) const
    {
        unsigned int auiHashValue = this->Hash(aKey);
        EntryType* pFound = 0;
        if (apEntries)
        {
            EntryType* pEntry = &apEntries[auiHashValue & (auiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != apSentinel);
            }
        }
        return pFound;
    }

private:
    void Rehash();

protected:
    EntryType* pTable;
};


// @f4-second-body 0x1413abef0
template <class TTraits>
template <class TPrevFunc>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey,
    const ValueType& aValue, TPrevFunc& arPreviousValueHandler)
{
    if (!apTable)
        return false;
    EntryType* pEntry = HashToEntry(apTable, auiHashValue);
    if (!pEntry->pNext)
    {
        pEntry->Construct(aKey, aValue, pTerminator);
        --uiFree;
        return true;
    }
    EntryType* pCurrent = pEntry;
    do
    {
        if (pCurrent->QKey() == aKey)
        {
            pCurrent->Construct(aKey, aValue, pCurrent->pNext);
            return true;
        }
        pCurrent = pCurrent->pNext;
    } while (pCurrent != pTerminator);
    if (!uiFree)
        return false;
    EntryType* pFree = 0;
    do
    {
        uiLastFree = (uiLastFree - 1) & (uiSize - 1);
        if (!apTable[uiLastFree].pNext)
            pFree = &apTable[uiLastFree];
    } while (!pFree);
    --uiFree;
    EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
    if (pHome == pEntry)
    {
        pFree->Construct(aKey, aValue, pEntry->pNext);
        pEntry->pNext = pFree;
    }
    else
    {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        *pFree = *pEntry;
        pHome->pNext = pFree;
        pEntry->Construct(aKey, aValue, pTerminator);
    }
    return true;
}

// @f4-second-body 0x1413aeb50
template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    unsigned int uiOldSize = this->uiSize;
    EntryType* pOld = pTable;
    unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    EntryType* pNew = static_cast<EntryType*>(MemoryManager::Instance().Allocate(uiNewSize * sizeof(EntryType), 0, false));
    for (unsigned int i = 0; i < uiNewSize; ++i)
        pNew[i].pNext = 0;
    pTable = pNew;
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    if (pOld)
    {
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor kFunctor;
        for (unsigned int i = 0; i < uiOldSize; ++i)
        {
            if (pOld[i].pNext)
                this->SetAt(pTable, this->Hash(pOld[i].QKey()), pOld[i].QKey(), pOld[i].QValue(), kFunctor);
        }
        MemoryManager::Instance().Deallocate(pOld, false);
    }
}

// @f4-second-body 0x1413acdc0
template <class TTraits>
BSTScatterTableBase<TTraits>::~BSTScatterTableBase()
{
    if (pTable)
    {
        EntryType* pEntry = pTable;
        for (unsigned int i = this->uiSize; i; --i, ++pEntry)
        {
            if (pEntry->pNext)
                pEntry->pNext = 0;
        }
        MemoryManager::Instance().Deallocate(pTable, false);
        pTable = 0;
        this->uiSize = 0;
        this->uiFree = 0;
    }
    this->uiLastFree = 0;
}

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, SetAt, QContainsKey and QSize; the Entries, Capacity,
// FreeCount, Sentinel, Insert and Find forwarders are ours)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        return TTraits::TableType::SetAtImpl(aKey, aValue);
    }

    bool QContainsKey(const typename TTraits::KeyType& aKey) const
    {
        return TTraits::TableType::QContainsKeyImpl(aKey);
    }

    unsigned int QSize() const { return TTraits::TableType::QSizeImpl(); }

    typename TTraits::TableType::EntryType* Entries() const { return TTraits::TableType::Entries(); }
    unsigned int Capacity() const { return TTraits::TableType::Capacity(); }
    unsigned int FreeCount() const { return TTraits::TableType::FreeCount(); }
    typename TTraits::TableType::EntryType* Sentinel() const { return TTraits::TableType::Sentinel(); }

    void Insert(typename TTraits::TableType::EntryType* apEntries, const typename TTraits::KeyType& aKey,
        const typename TTraits::ValueType& aValue)
    {
        TTraits::TableType::Insert(apEntries, aKey, aValue);
    }

    typename TTraits::TableType::EntryType* Find(typename TTraits::TableType::EntryType* apEntries,
        unsigned int auiCapacity, typename TTraits::TableType::EntryType* apSentinel,
        const typename TTraits::KeyType& aKey) const
    {
        return TTraits::TableType::Find(apEntries, auiCapacity, apSentinel, aKey);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (base, virtual slots 7 to 8 (overload groups in descending slot order), the overrides declared, static members, the size, 0x10, gaps named by their offset)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, virtual slot 7, the overrides declared, static members, the size, 0x20, gaps named by their offset)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeywordForm();

    virtual ~BGSKeywordForm();
    virtual BGSKeyword* GetDefaultKeyword() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual bool HasKeyword(const BGSKeyword* arg2, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    static const unsigned int uiComponentType;

    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (bases, the constructor, methods FindLocationWithKeyword, parameter names, the members used, at their offsets, static members, the size, 0x140, gaps named by their offset)
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
{
public:
    struct EnableParentData;

    BGSLocation();

    BGSLocation* FindLocationWithKeyword(const BGSKeyword* arg2);

    static const unsigned int uiTypeID;
    static BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> PluginLocData;
    static BSTHashMap<unsigned int, BGSLocation::EnableParentData, BSTDefaultScatterTable> EnableParentMap;
    static BSTHashMap<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> LocLinkMap;
    static BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> InitDisableMap;
    static BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> MetaDataMap;

    BGSLocation* pParentLoc;
    unsigned char unknown058[0xe8];
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted();
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;
};

struct BSTObjectArenaScrapAlloc;
namespace BSContainer
{
    enum ForEachResult;
}
namespace BSJobs
{
    class JobList;
}
template <class T0> class BSTEventSink;
template <class T0, class T1> class BSTScrapHashMap;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <class T0> class BSTThreadScrapFunction;
namespace BSScript
{
    class Array;
    class BoundScript;
    class ErrorLogger;
    class ICachedErrorMessage;
    class IFunction;
    struct ILoader;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class ITypeLinkedCallback;
    class IVirtualMachine;
    struct LogEvent;
    class Object;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;
    class TypeInfo;
    class Variable;
}
template <class T0, class T1, int I2> class BSTObjectArena;
template <class T0, template <class> class T1> class BSTSet;

// src: PDB 1.10.155 (classes BSScript::ErrorLogger and BSScript::TypeInfo, nested enumerations)
namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };
    };
}

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 61 (overload groups in descending slot order), parameter names, the size, 0x10)
namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(BSScript::ILoader*) = 0;
        virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, BSScript::Variable>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(BSScript::TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const BSScript::TypeInfo&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(BSScript::IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl (BSScript::Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool GetVariableValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, const BSScript::Variable&) = 0;
        virtual BSScript::ErrorLogger& GetErrorLogger() const = 0;
        virtual const BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const BSScript::ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual BSScript::ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage& aErrorFunctor, BSScript::ErrorLogger::Severity aSeverity) const = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage& aErrorFunctor, unsigned int aStackID, BSScript::ErrorLogger::Severity aSeverity) const = 0;
    };
}

// src: PDB 1.10.155 (class, the constructors, the destructor, virtual slot 1, the size, 0x8)
namespace BSScript
{
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const BSScript::ICachedErrorMessage& arOther);
        ICachedErrorMessage();
        BSScript::ICachedErrorMessage& operator=(const BSScript::ICachedErrorMessage& arOther);

        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
    };
}

// src: PDB 1.10.155 (class template, from its instance for const char *; base, the constructor, the
// virtual override and the members at their offsets, the size, 0x18; the constructor's parameter is ours)
namespace BSScript { namespace Internal
{
    template <class T>
    class CachedErrorMessageImpl : public BSScript::ICachedErrorMessage
    {
    public:
        CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}

        virtual void GetErrorMsg(BSFixedString& arMsg) const;

        T Message;
        BSFixedString sCachedValue;
    };
}}

// src: PC_PDB_2019 0x1413aa9c0
namespace GameScript
{
    namespace
    {
        bool mem_Location_HasCommonParent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf,
            BGSLocation* arg1, BGSKeyword* arg2)
        {
            bool bResult = false;
            if (arg1)
            {
                BSTHashMap<BGSLocation*, bool, BSTDefaultScatterTable> kotherParents;
                BGSLocation* pcurParent = arg1->pParentLoc;
                while (pcurParent)
                {
                    pcurParent = pcurParent->FindLocationWithKeyword(arg2);
                    if (!pcurParent)
                        break;
                    kotherParents.SetAt(pcurParent, false);
                    pcurParent = pcurParent->pParentLoc;
                }
                if (kotherParents.QSize())
                {
                    pcurParent = apSelf->pParentLoc;
                    while (pcurParent && !bResult)
                    {
                        pcurParent = pcurParent->FindLocationWithKeyword(arg2);
                        if (!pcurParent)
                            break;
                        bResult = kotherParents.QContainsKey(pcurParent);
                        pcurParent = pcurParent->pParentLoc;
                    }
                }
            }
            else
            {
                apVM->PostCachedErrorToLogger(
                    BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check location against a None location"),
                    auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1413aa9c0

// @f4 0x1413aac00
namespace f4m_1413aac00 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString() throw() { FUN_141b41ca0(this); }
    ~BSFixedString() throw();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage;

} // namespace BSScript

void FUN_14270a120(BSScript::ICachedErrorMessage* message) throw();
void FUN_14270a140(BSScript::ICachedErrorMessage* message) throw();

namespace BSScript {

// An error message that is only put into words when somebody asks for it.  src: RTTI
// Its own constructor and destructor are out of line in the game; here each is the one call.
class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage() throw() { FUN_14270a120(this); }
    ~ICachedErrorMessage() throw() { FUN_14270a140(this); }

    virtual void GetErrorMessage(BSFixedString& message) const throw() = 0;
};

namespace Internal {

// The message kept as given, with the string made from it on demand.  src: RTTI
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T message) throw() : message(message) {}

    virtual void GetErrorMessage(BSFixedString& message) const throw();

    T message;
    BSFixedString cached;
};

} // namespace Internal

} // namespace BSScript

// "Cannot check location against a None location"
extern const char DAT_142d996c8[];

// The script machine; slot 60 reports an error on a stack.
class VirtualMachine {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual void Slot21() throw();
    virtual void Slot22() throw();
    virtual void Slot23() throw();
    virtual void Slot24() throw();
    virtual void Slot25() throw();
    virtual void Slot26() throw();
    virtual void Slot27() throw();
    virtual void Slot28() throw();
    virtual void Slot29() throw();
    virtual void Slot30() throw();
    virtual void Slot31() throw();
    virtual void Slot32() throw();
    virtual void Slot33() throw();
    virtual void Slot34() throw();
    virtual void Slot35() throw();
    virtual void Slot36() throw();
    virtual void Slot37() throw();
    virtual void Slot38() throw();
    virtual void Slot39() throw();
    virtual void Slot40() throw();
    virtual void Slot41() throw();
    virtual void Slot42() throw();
    virtual void Slot43() throw();
    virtual void Slot44() throw();
    virtual void Slot45() throw();
    virtual void Slot46() throw();
    virtual void Slot47() throw();
    virtual void Slot48() throw();
    virtual void Slot49() throw();
    virtual void Slot50() throw();
    virtual void Slot51() throw();
    virtual void Slot52() throw();
    virtual void Slot53() throw();
    virtual void Slot54() throw();
    virtual void Slot55() throw();
    virtual void Slot56() throw();
    virtual void Slot57() throw();
    virtual void Slot58() throw();
    virtual void Slot59() throw();
    virtual void TraceStack(const BSScript::ICachedErrorMessage& message, uint32_t stackId, uint32_t severity) throw();
};

// A location inside another location.
struct BGSLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BGSLocation* parent;
};

// Script function: whether the location is one of the other location's parents; reports an error for a missing one.
// src: STRING "Cannot check location against a None location" (reasoned name)
bool FUN_1413aac00(VirtualMachine* machine, uint32_t stackId, BGSLocation* location, BGSLocation* other)
{
    bool result = false;
    if (other) {
        do {
            other = other->parent;
            if (other == location) {
                result = true;
            }
        } while (other && !result);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message(DAT_142d996c8);
        machine->TraceStack(message, stackId, 2);
    }
    return result;
}
}   // namespace f4m_1413aac00

// @f4 0x1413aad90
namespace f4m_1413aad90 {
// The engine's interned string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

class BGSKeyword : public TESForm {};

// src: PC_PDB_2019
class BGSLocation : public TESForm {
public:
    static void RemoveLocationLink(const BGSLocation& arLocation, const BGSLocation& arLinkedLocation, const BGSKeyword& arKeyword);
};

namespace BSScript {

namespace ErrorLogger {
enum Severity { Severity_Info, Severity_Warning, Severity_Error, Severity_Fatal };
}

// An error message whose text is built only when the logger needs it.  src: PC_PDB_2019
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aValue) : Value(aValue) {}

    T Value;                         // 08
    mutable BSFixedString Message;   // 10
};

}

// src: PC_PDB_2019 (PostCachedErrorToLogger is the 61st virtual function)
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40();
    virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45();
    virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

    template <class T>
    void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

    uint64_t unk08;
};

}

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413aad90
void mem_Location_RemoveLinkedLocation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf, BGSLocation* arg1, BGSKeyword* arg2)
{
    if (!arg1 || !apSelf) {
        apVM->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot unlink from None Location"), auiStackID, BSScript::ErrorLogger::Severity_Error);
    } else if (!arg2) {
        apVM->PostErrorToLogger("Cannot unlink locations with None Keyword", auiStackID, BSScript::ErrorLogger::Severity_Error);
    } else {
        BGSLocation::RemoveLocationLink(*apSelf, *arg1, *arg2);
    }
}

}

void (*const RemoveLinkedLocationBinding)(BSScript::IVirtualMachine*, unsigned int, BGSLocation*, BGSLocation*, BGSKeyword*) = mem_Location_RemoveLinkedLocation;

}
}   // namespace f4m_1413aad90
