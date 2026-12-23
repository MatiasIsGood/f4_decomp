// src/f4staging/f4blk_1402d0000_4_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x1402d4650
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1402d4650 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name and parameters)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BGSKeyword;
class TBO_InstanceData;
template <class T> class BSScrapArray;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class BSFixedStringCS: member, the destructor)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class BGSLocalizedString: member, QString)
class BGSLocalizedString
{
public:
    const char* QString() const;

    BSFixedStringCS StringData;
};

// src: PDB 1.10.155 (the keyword-form interface: the destructor, HasKeyword and CollectAllKeywords with their parameters;
// the size, 0x8. The kit's IKeywordFormBase header leaves these slots unresolved, so this stand-in carries them.)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;
};

// src: PDB 1.10.155 (class BGSKeywordForm: bases, the destructor, the overrides and GetDefaultKeyword with their
// parameters, members; the size, 0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual ~BGSKeywordForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* apOwner);
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual BGSKeyword* GetDefaultKeyword() const;
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;       // 10
    unsigned int uiNumKeywords;    // 18
};

// src: PDB 1.10.155 (class BGSInstanceNamingRules: base, member; the size, 0x130)
class BGSInstanceNamingRules : public TESForm
{
public:
    class RuleData
    {
    public:
        enum Operator
        {
            OP_GTE = 0,
            OP_GT = 1,
            OP_LTE = 2,
            OP_LT = 3,
            OP_EQ = 4,
            OP_COUNT = 5
        };

        Operator QOp() const { return Operator(ucOperator); }

        static const unsigned short usDefaultIndexVal;

        BGSLocalizedString strText;                    // 00
        BGSKeywordForm KeywordList;                    // 08
        float fCompareVal;                             // 28
        unsigned char ucPropertyBridgeArrayIndex;      // 2c
        unsigned char ucOperator;                      // 2d
        unsigned short usIndex;                        // 2e
        bool bRevert;                                  // 30
        uint8_t unknown031[0x7];
    };

    ENUM_FORM_ID eType;       // 20
    uint8_t unknown024[0x10c];
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: member, protected constructor, copy constructor, destructor, operator!=, operator*, operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, protected constructor, copy constructor, destructor, operator*, operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

public:
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, RemoveAt, RemoveFast, Remove, ConditionalRemove, private GetIndex, DestructItems and MoveItems with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        const unsigned int uiTail = size - aiIndex - aiHowMany;  // Q14: the tail length, kept for the bytes (the PDB lists no such local; written into uiMoveCount's initializer the target DIFFERS)
        const unsigned int uiMoveCount = uiTail < aiHowMany ? uiTail : aiHowMany;  // Q14: the move count, kept for the bytes (the PDB lists no such local; written out in the call the target DIFFERS)
        DestructItems(aiIndex, aiHowMany);
        MoveItems(aiIndex, size - uiMoveCount, uiMoveCount);
        size -= aiHowMany;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);


private:
    unsigned int GetIndex(BSTArrayIterator<T> aWhere) { return static_cast<unsigned int>(&(*aWhere) - static_cast<T*>(this->QBuffer())); }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pSlot = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            pSlot->~T();
    }

    void MoveItems(unsigned int aiDestIndex, unsigned int aiSrcIndex, unsigned int aiCount)
    {
        BSTArrayBase::MoveItems(this->QBuffer(), aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BGSInstanceNamingRules::Revert. The target is a function-template instance over this lambda type, so it
// stays FUN_1402d4650; the lambda sets arbRemove from the rule's bRevert flag and continues the scan.
// src: PDB 1.10.155 (its class key and size, and the call operator's declaration)
struct lambda_2b4a9a74ecc86f03cf78737459299398
{
    BSContainer::ForEachResult operator()(const BGSInstanceNamingRules::RuleData& arRuleData, bool& arbRemove) const
    {
        arbRemove = arRuleData.bRevert;
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the ConditionalRemove instance over the lambda)
void FUN_1402d4650(BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>* apArray,
                   const lambda_2b4a9a74ecc86f03cf78737459299398& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<BGSInstanceNamingRules::RuleData> iter = apArray->begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != apArray->end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = apArray->RemoveFast(iter);
            else
                iter = apArray->RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace f4m_1402d4650
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
