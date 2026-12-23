// src/f4staging/f4blk_1405e0000_7_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405e7880
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405e7880 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one TESQuest::ForEachTopicInfo passes to this ForEach instance (inside its lambda over the branch
// map) and the one TESQuest::FreeAllChildData passes to ForEachTopicInfo, which it calls.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closures'
// members, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (enumerators)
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
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor);
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESTopicInfo : public TESForm
{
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

// src: PDB 1.10.155 (UnloadForm with its parameters); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);
};

// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* DAT_145a73360;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// FreeAllChildData's lambda, which unloads each topic info's saved changes
struct TopicInfoUnloader
{
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        DAT_145a73360->UnloadForm(apInfo, false);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
struct TopicInfoVisitor
{
    TopicInfoVisitor(BSContainer::ForEachResult& eresult, const TopicInfoUnloader& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const TopicInfoUnloader& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach<TopicInfoVisitor>(
    const TopicInfoVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayIterator<TESTopic*> it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace f4m_1405e7880
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
