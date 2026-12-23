// src/f4staging/f4blk_142780000_f_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14278f780
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14278f780 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14278f780 (function name, parameter and locals)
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

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

class ScrapHeap;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 0x140036130
template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(const unsigned int& aKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, aKey, 0);
    return uiCRC;
}

// src: PDB 1.10.155 (struct templates: the entry storage with QKey and QValue, the entry and its pNext and
// destructor, the scrap allocator, the traits; the typedef names are ours)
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

// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator: pThreadScrapHeap)
template <class TEntry>
struct BSTScatterTableScrapAllocator
{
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHashValue)];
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

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

private:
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap over its base)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor, the
// destructor and Clear)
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

namespace BSScript
{
    namespace ByteCode
    {
        // src: PDB 1.10.155 (enumeration Opcode: the enumerators)
        enum Opcode
        {
            Noop = 0,
            IAdd = 1,
            FAdd = 2,
            ISubtract = 3,
            FSubtract = 4,
            IMultiply = 5,
            FMultiply = 6,
            IDivide = 7,
            FDivide = 8,
            IMod = 9,
            Not = 10,
            INegate = 11,
            FNegate = 12,
            Assign = 13,
            Cast = 14,
            CompareEQ = 15,
            CompareLT = 0x10,
            CompareLTE = 0x11,
            CompareGT = 0x12,
            CompareGTE = 0x13,
            Jump = 0x14,
            JumpT = 0x15,
            JumpF = 0x16,
            CallMethod = 0x17,
            CallParent = 0x18,
            CallStatic = 0x19,
            Return = 0x1a,
            StrCat = 0x1b,
            PropGet = 0x1c,
            PropSet = 0x1d,
            ArrayCreate = 0x1e,
            ArrayLength = 0x1f,
            ArrayGetElement = 0x20,
            ArraySetElement = 0x21,
            ArrayFindElement = 0x22,
            ArrayRFindElement = 0x23,
            Is = 0x24,
            StructCreate = 0x25,
            StructGet = 0x26,
            StructSet = 0x27,
            ArrayFindStruct = 0x28,
            ArrayRFindStruct = 0x29,
            ArrayAddElements = 0x2a,
            ArrayInsertElement = 0x2b,
            ArrayRemoveLastElement = 0x2c,
            ArrayRemoveElements = 0x2d,
            ArrayClearElements = 0x2e,
            OPCODE_MAX = 0x2f,
            OPCODE_BITS = 6
        };

        // src: PC_PDB_2019 0x142789080 (CreateIntLiteral); src: PDB 1.10.155 (class Argument: the enumeration
        // and its enumerators, members, QStr, DestructSVal, the destructor and CreateIntLiteral's parameter).
        // GetIntLiteral (src: PDB 1.10.155) has no shared-map name, so it is reached through FUN_142788f50.
        class Argument
        {
        public:
            enum Type
            {
                None = 0,
                Var = 1,
                StringLit = 2,
                IntLit = 3,
                FloatLit = 4,
                BoolLit = 5,
                LocalVar = 6,
                MemberVar = 7,
                TypeName = 8,
                TYPE_MAX = 9,
                TYPE_BITS = 4
            };

            // src: PDB 1.10.155 0x14272aca0
            ~Argument()
            {
                if (kType == Var || kType == StringLit || kType == TypeName)
                    DestructSVal();
            }

            BSFixedString& QStr() { return *reinterpret_cast<BSFixedString*>(cValBuffer); }
            const BSFixedString& QStr() const { return *reinterpret_cast<const BSFixedString*>(cValBuffer); }

            // src: PDB 1.10.155 0x14272c6c0
            void DestructSVal() { QStr().~BSFixedString(); }

            void FUN_142788f50(int& aiVal) const;
            static Argument CreateIntLiteral(int aiValue);

            Type kType;           // 00
            char cValBuffer[8];   // 04
        };

        // src: PDB 1.10.155 (class PackedInstructionStream: the nested types this text names; the nested
        // namespace scope only names them, the decorated names are the same)
        namespace PackedInstructionStream
        {
            struct InstructionInfo;

            // src: PDB 1.10.155 (class InstructionFunctor: the virtuals in descending slot order for the
            // overload group, the size, 0x8)
            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor();
                virtual BSContainer::ForEachResult operator()(Opcode, unsigned int, unsigned int) = 0;
                virtual BSContainer::ForEachResult operator()(const Argument&) = 0;
            };
        }
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream: members and AddArgument with its parameter; the size, 0x48)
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

        // src: PDB 1.10.155 (class InstructionBuilder: members and AddArgument with its parameter; the size, 0x38)
        class InstructionBuilder
        {
        public:
            // src: PDB 1.10.155 0x14278c9a0
            void AddArgument(const ByteCode::Argument& arArgument)
            {
                rBuilder.AddArgument(arArgument);
                ++uiNumArguments;
            }

            InstructionStream& rBuilder;                                          // 00
            ByteCode::Opcode eOpcode;                                             // 08
            unsigned int uiNumArguments;                                          // 0c
            ByteCode::PackedInstructionStream::InstructionInfo* pInstruction;     // 10
            bool bAllArgsValid;                                                   // 18
            uint8_t unknown019[7];
            BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> AllArgumentsA;    // 20
        };

        // src: PDB 1.10.155 (`anonymous namespace'::UnpackInstructionsFunctor: the base, members at their
        // offsets and the virtuals; the size, 0x40)
        namespace
        {
            // src: PDB 1.10.155 (class UnpackInstructionsFunctor in the anonymous namespace)
            class UnpackInstructionsFunctor : public ByteCode::PackedInstructionStream::InstructionFunctor
            {
            public:
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int, unsigned int);
                virtual BSContainer::ForEachResult operator()(const ByteCode::Argument& aArgument);

                InstructionStream& rOutputStream;                                 // 08
                const BSTScrapHashMap<unsigned int, unsigned int>& InstructionOffsetMap;  // 10
                const unsigned int uiNumInstructionsC;                            // 18
                uint8_t unknown01c[4];
                ScrapHeap* pScrapHeap;                                            // 20
                InstructionBuilder* pCurrentBuilder;                              // 28
                unsigned int uiNextInstruction;                                   // 30
                ByteCode::Opcode eCurOpcode;                                      // 34
                unsigned int uiCurArgument;                                     // 38
                unsigned int uiNumArguments;                                      // 3c
            };
        }
    }
}

// src: PC_PDB_2019 0x14278f780
BSContainer::ForEachResult BSScript::UnlinkedTypes::UnpackInstructionsFunctor::operator()(const BSScript::ByteCode::Argument& aArgument)
{
    if (pCurrentBuilder)
    {
        if ((eCurOpcode == BSScript::ByteCode::Jump || eCurOpcode == BSScript::ByteCode::JumpT ||
             eCurOpcode == BSScript::ByteCode::JumpF) &&
            uiCurArgument == uiNumArguments - 1)
        {
            int ibitOffset = 0;
            aArgument.FUN_142788f50(ibitOffset);
            unsigned int uiInstructionOffset;
            if (ibitOffset < 0 || !InstructionOffsetMap.GetAt(static_cast<unsigned int>(ibitOffset), uiInstructionOffset))
                uiInstructionOffset = uiNumInstructionsC;
            pCurrentBuilder->AddArgument(
                BSScript::ByteCode::Argument::CreateIntLiteral(static_cast<int>(uiInstructionOffset - uiNextInstruction + 1)));
        }
        else
        {
            pCurrentBuilder->AddArgument(aArgument);
        }
    }
    ++uiCurArgument;
    return BSContainer::Continue;
}
}   // namespace f4m_14278f780
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
