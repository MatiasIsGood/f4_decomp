// src/f4staging/f4blk_1405e0000_9_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405e9750
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405e9750 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the ones TESQuest::ForEachTopicInfo passes to this ForEachImpl instance (inside its lambda over the branch
// map) and the one TESQuest::LoadAllChildData passes to ForEachTopicInfo, which it calls.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the function-template instance, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;  // 10
    uint8_t unknown014[0xC];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESTopicInfo : public TESForm
{
public:
    uint8_t unknown020[0x30];
};

// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};

// src: PDB 1.10.155 (LoadForm with its parameter); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* DAT_145a73360;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter):
// LoadAllChildData's lambda, which loads each topic info's saved changes and clears one of its form flags
class lambda_58211eaf473454fd99244719eee1abb8
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        DAT_145a73360->LoadForm(apInfo);
        apInfo->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
class lambda_72ddcbe0fd2e21d08bdaec2030b3af98
{
public:
    lambda_72ddcbe0fd2e21d08bdaec2030b3af98(BSContainer::ForEachResult& eresult, const lambda_58211eaf473454fd99244719eee1abb8& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_58211eaf473454fd99244719eee1abb8& arFunctor;
};

class BGSDialogueBranch;

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameters): ForEachTopicInfo's lambda over the branch map, which passes every topic of a branch to the visitor
// while the branch has topics, and answers with the caller's result
class lambda_2506c8c69bbaf7a62872b932d7dc615d
{
public:
    BSContainer::ForEachResult operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* apArray) const
    {
        if (apArray)
            apArray->ForEach(lambda_72ddcbe0fd2e21d08bdaec2030b3af98(eresult, arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_58211eaf473454fd99244719eee1abb8& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                             BSTScatterTableDefaultKVStorage>
    TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<TopicEntry>, 8>
    TopicTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over ForEachTopicInfo's lambda (src: PDB 1.10.155): the one instance this
    // unit defines; it has no shared-map name of its own.
    void FUN_1405e9750(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::FUN_1405e9750(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<TopicTraits>::FUN_1405e9750(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const;
}   // namespace f4m_1405e9750
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e9ad0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405e9ad0 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the ones TESQuest::ForEachTopicInfo passes to this ForEachImpl instance (inside its lambda over the branch
// map) and the one TESQuest::LoadAllChildDataForAllQuests passes to ForEachTopicInfo, which it calls.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the function-template instance, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;  // 10
    uint8_t unknown014[0xC];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESTopicInfo : public TESForm
{
public:
    uint8_t unknown020[0x30];
};

// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};

// src: PDB 1.10.155 (LoadForm with its parameter); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* DAT_145a73360;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter):
// LoadAllChildDataForAllQuests' lambda, which loads each topic info's saved changes and clears one of its form flags
class lambda_7d47fbdd9a8504bed856d3d07d0aebe7
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        DAT_145a73360->LoadForm(apInfo);
        apInfo->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
class lambda_2c8a76c0508413733b2b83d458e91fdf
{
public:
    lambda_2c8a76c0508413733b2b83d458e91fdf(BSContainer::ForEachResult& eresult, const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor;
};

class BGSDialogueBranch;

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameters): ForEachTopicInfo's lambda over the branch map, which passes every topic of a branch to the visitor
// while the branch has topics, and answers with the caller's result
class lambda_bc51f26d83b2a5ee53f5343caef3bc4f
{
public:
    BSContainer::ForEachResult operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* apArray) const
    {
        if (apArray)
            apArray->ForEach(lambda_2c8a76c0508413733b2b83d458e91fdf(eresult, arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                             BSTScatterTableDefaultKVStorage>
    TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<TopicEntry>, 8>
    TopicTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over ForEachTopicInfo's lambda (src: PDB 1.10.155): the one instance this
    // unit defines; it has no shared-map name of its own.
    void FUN_1405e9ad0(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::FUN_1405e9ad0(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<TopicTraits>::FUN_1405e9ad0(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const;
}   // namespace f4m_1405e9ad0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
