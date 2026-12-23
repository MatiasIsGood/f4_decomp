// src/f4staging/f4blk_1405e0000_a_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405ea860
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405ea860 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESQuest::LoadAllChildDataForAllQuests passes to this ForEachScene instance.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure,
// layouts)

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
class BGSScene : public TESForm
{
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

// src: PDB 1.10.155 (member, the member template ForEachScene with its parameter); a private stand-in until include/
// has it
class TESQuest
{
public:
    template <class SceneFunctor>
    void ForEachScene(const SceneFunctor& arkFunctor);

    uint8_t unknown000[0x290];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 290
    uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// LoadAllChildDataForAllQuests' lambda, which loads each scene's saved changes and clears one of its form flags
struct AllQuestsSceneChangesLoader
{
    BSContainer::ForEachResult operator()(BGSScene* apScene) const
    {
        DAT_145a73360->LoadForm(apScene);
        apScene->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: every scene of the quest is
// passed to the functor.
template <>
void TESQuest::ForEachScene<AllQuestsSceneChangesLoader>(const AllQuestsSceneChangesLoader& arkFunctor)
{
    ScenesA.ForEach(arkFunctor);
}
}   // namespace f4m_1405ea860
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ea930
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405ea930 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESQuest::LoadAllChildData passes to this ForEachScene instance.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure,
// layouts)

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
class BGSScene : public TESForm
{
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

// src: PDB 1.10.155 (member, the member template ForEachScene with its parameter); a private stand-in until include/
// has it
class TESQuest
{
public:
    template <class SceneFunctor>
    void ForEachScene(const SceneFunctor& arkFunctor);

    uint8_t unknown000[0x290];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 290
    uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// LoadAllChildData's lambda, which loads each scene's saved changes and clears one of its form flags
struct SceneChangesLoader
{
    BSContainer::ForEachResult operator()(BGSScene* apScene) const
    {
        DAT_145a73360->LoadForm(apScene);
        apScene->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: every scene of the quest is
// passed to the functor.
template <>
void TESQuest::ForEachScene<SceneChangesLoader>(const SceneChangesLoader& arkFunctor)
{
    ScenesA.ForEach(arkFunctor);
}
}   // namespace f4m_1405ea930
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
