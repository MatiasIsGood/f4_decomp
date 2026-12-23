// src/f4staging/f4blk_142790000_0_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"

// @f4 0x142790640
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142790640 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x142790640 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41e60; src: PDB 1.10.155 (its member). The kit's BSFixedString.h is flag-only and
// declares no destructor, so this private stand-in carries the PDB's members.
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x141b14580; src: PDB 1.10.155 (class ScrapHeap: Deallocate with its parameter; the size, 0x90)
class ScrapHeap
{
public:
    void Deallocate(void* apMem);

    uint8_t unknown000[0x90];
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor, the
// destructor and Clear; BSScrapArray<T> is BSTArray<T, BSScrapArrayAllocator>)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult: the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct templates: the entry storage with QKey and QValue, the entry with its link and
// destructor, the scrap allocator and the traits; the typedef names are ours)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected storage base, pNext and the destructor)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator: Deallocate and pThreadScrapHeap)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    void Deallocate(TEntry* apBlock) const { pThreadScrapHeap->Deallocate(apBlock); }

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

class lambda_aa2e68666048b4a19d900243b117fde3;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the destructor, the table, ClearEachImpl
// and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

public:
    // The KillTable instance over <lambda_aa2e68666048b4a19d900243b117fde3> that is this unit's target, written
    // as FUN_142790640 below; it reads this table's protected kernel members and private table.
    friend void FUN_142790640(BSTScatterTableBase& arTable, lambda_aa2e68666048b4a19d900243b117fde3& aFunctor, bool abFreeMemory);

protected:
    ~BSTScatterTableBase();

    template <class TFunctor>
    void ClearEachImpl(const TFunctor& aFunctor, bool abFreeMemory)
    {
        KillTable(const_cast<TFunctor&>(aFunctor), abFreeMemory);
    }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
                                       THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScrapScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                      BSTScatterTableScrapAllocator, 8>
{
};

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and ClearEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ClearEach(const TFunctor& aFunctor, bool abFreeMemory)
    {
        this->ClearEachImpl(aFunctor, abFreeMemory);
    }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap over its base, the size, 0x30); the allocation carries its
// heap pointer in the eight bytes before the object, as the game's copies show
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
public:
    // src: PDB 1.10.155 0x14272b000 (the same body on BSScript::UnlinkedTypes::Function's operator delete)
    static void operator delete(void* apMem)
    {
        if (apMem)
        {
            void* pBlock = static_cast<char*>(apMem) - sizeof(void*);
            static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
        }
    }
};

namespace BSScript
{
    // src: PDB 1.10.155 (class IFunction: the nested enumeration and its enumerators)
    class IFunction
    {
    public:
        enum FunctionType
        {
            FT_NORMAL = 0,
            FT_PROPERTY_GETTER = 1,
            FT_PROPERTY_SETTER = 2,
            FT_COUNT = 3
        };
    };

    namespace ByteCode
    {
        class Argument;

        // src: PDB 1.10.155 (class PackedInstructionStream: the nested types this text names; the nested
        // namespace scope only names them, the decorated names are the same)
        namespace PackedInstructionStream
        {
            struct InstructionInfo;
        }
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream: members; the size, 0x48)
        class InstructionStream
        {
        public:
            struct ArgumentSeqElem;

            void AddArgument(const ByteCode::Argument& arArgument);

            ScrapHeap* pScrapHeap;                                                                  // 00
            unsigned int uiNumInstructions;                                                         // 08
            unsigned int uiNumArguments;                                                            // 0c
            unsigned int uiLocalVarBitCount;                                                        // 10
            unsigned int uiMemberVarBitCount;                                                       // 14
            MemoryManager::AutoScrapBuffer ScrapBuffer;                                             // 18
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;                    // 20
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;                // 28
            ArgumentSeqElem* pHead;                                                                 // 30
            ArgumentSeqElem* pCurrent;                                                              // 38
            ArgumentSeqElem** ppTail;                                                               // 40
        };

        // src: PC_PDB_2019 0x1427089f0 (the destructor); src: PDB 1.10.155 0x14272b000 (operator delete)
        // (class Function: members at their offsets; the size, 0xe8)
        class Function
        {
        public:
            ~Function();

            static void operator delete(void* apMem)
            {
                if (apMem)
                {
                    void* pBlock = static_cast<char*>(apMem) - sizeof(void*);
                    static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
                }
            }

            BSFixedString sReturnType;                  // 00
            BSFixedString sDocString;                   // 08
            bool bNative;                               // 10
            bool bStatic;                               // 11
            IFunction::FunctionType eFunctionType;      // 14
            unsigned int uiUserFlags;                   // 18
            BSTArray<BSFixedString, BSScrapArrayAllocator> ArgumentNamesA; // 20
            BSTArray<BSFixedString, BSScrapArrayAllocator> ArgumentTypesA; // 40
            BSTArray<BSFixedString, BSScrapArrayAllocator> LocalNamesA;    // 60
            BSTArray<BSFixedString, BSScrapArrayAllocator> LocalTypesA;    // 80
            InstructionStream FunctionCode;             // a0
        };
    }
}

// src: PDB 1.10.155 (class template BSContainer::HashMapDeleter: operator() with its parameters apItem)
namespace BSContainer
{
    // src: PDB 1.10.155 (class template HashMapDeleter)
    template <class TLookup, class TStored>
    class HashMapDeleter
    {
    public:
        // src: PDB 1.10.155 0x14272b180
        BSContainer::ForEachResult operator()(const TLookup&, TStored apItem)
        {
            delete apItem;
            return BSContainer::Continue;
        }
    };
}

class lambda_aa2e68666048b4a19d900243b117fde3;

typedef BSTScatterTableTraits<BSFixedString,
                              BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>*,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<
                                  BSTScatterTableEntry<BSFixedString,
                                                       BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>*,
                                                       BSTScatterTableDefaultKVStorage> >,
                              8> OuterTraits;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders. It is the captureless lambda of
// Object::ClearClassInfo: it clears the state map it is handed and deletes the map.
// src: PDB 1.10.155 (class lambda_aa2e68666048b4a19d900243b117fde3: size 0x1, no captures)
class lambda_aa2e68666048b4a19d900243b117fde3
{
public:
    // src: PDB 1.10.155 0x14278fec0
    __forceinline BSContainer::ForEachResult operator()(const BSFixedString&,
                                          BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>* apState) const
    {
        if (apState)
        {
            apState->ClearEach(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Function*>(), true);
            delete apState;
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 0x142790640 (BSTScatterTableBase<...>::KillTable<<lambda_aa2e68666048b4a19d900243b117fde3> >:
// the instance this unit defines, written as FUN_142790640 because its map name carries the raw lambda type)
void FUN_142790640(BSTScatterTableBase<OuterTraits>& arTable, lambda_aa2e68666048b4a19d900243b117fde3& aFunctor, bool abFreeMemory)
{
    typedef BSTScatterTableBase<OuterTraits>::EntryType EntryType;

    EntryType* pEntry = arTable.pTable;
    if (pEntry)
    {
        unsigned int uiCount = arTable.uiSize;
        while (uiCount--)
        {
            if (pEntry->pNext)
            {
                aFunctor(pEntry->QKey(), pEntry->QValue());
                pEntry->~EntryType();
            }
            ++pEntry;
        }
        if (abFreeMemory)
        {
            arTable.Deallocate(arTable.pTable);
            arTable.uiSize = 0;
            arTable.pTable = 0;
        }
    }
    else
    {
        arTable.uiSize = 0;
    }
    arTable.uiFree = arTable.uiSize;
    arTable.uiLastFree = arTable.uiSize;
}
}   // namespace f4m_142790640
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
