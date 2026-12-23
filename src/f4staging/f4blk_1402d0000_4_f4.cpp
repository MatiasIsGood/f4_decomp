// src/f4staging/f4blk_1402d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1402d47d0
namespace f4m_1402d47d0 {
class TESFile;
class BGSKeyword;

struct BGSLocalizedString {
    const char* StringData;
};

struct BGSKeywordForm {
    void* formComponentVtable;
    void* keywordBaseVtable;
    BGSKeyword** keywords;
    unsigned numKeywords;
};

extern void FUN_1401b2cf0(BGSLocalizedString*);
extern void FUN_140140f00(BGSKeywordForm*);
extern void FUN_1401b30b0(BGSLocalizedString*, TESFile&);

class BGSInstanceNamingRules {
public:
    class RuleData {
    public:
        BGSLocalizedString text;
        BGSKeywordForm keywords;
        float compareVal;
        signed char propertyBridgeArrayIndex;
        signed char operatorType;
        unsigned short index;
        bool revert;

        explicit RuleData(TESFile& file)
        {
            FUN_1401b2cf0(&text);
            FUN_140140f00(&keywords);
            propertyBridgeArrayIndex = -1;
            operatorType = 0;
            index = 10000;
            revert = false;
            compareVal = 0.0f;
            FUN_1401b30b0(&text, file);
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402d47d0
void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::ConstructItems<TESFile&>(
    unsigned aiStartIndex, unsigned aiCount, TESFile& aP0)
{
    typedef BGSInstanceNamingRules::RuleData RuleData;
    RuleData* next = static_cast<RuleData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) RuleData(aP0);
}
}   // namespace f4m_1402d47d0

// @f4 0x1402d4860
namespace f4m_1402d4860 {
class BGSKeyword;

struct BGSLocalizedString {
    const char* StringData;
};

class TESForm;
class __declspec(novtable) BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(const BaseFormComponent*);
    virtual void CopyComponent(const BaseFormComponent*, TESForm*);
};
class __declspec(novtable) BGSKeywordForm : public BaseFormComponent {
public:
    void* keywordBaseVtable;
    BGSKeyword** keywords;
    unsigned numKeywords;
};

extern void FUN_141b42770(BGSLocalizedString*, const BGSLocalizedString*);
extern void FUN_140140f00(BGSKeywordForm*);


class BGSInstanceNamingRules {
public:
    class RuleData {
    public:
        BGSLocalizedString text;
        BGSKeywordForm keywords;
        float compareVal;
        signed char propertyBridgeArrayIndex;
        signed char operatorType;
        unsigned short index;
        bool revert;

        RuleData(const RuleData& other)
        {
            FUN_141b42770(&text, &other.text);
            FUN_140140f00(&keywords);
            compareVal = other.compareVal;
            propertyBridgeArrayIndex = other.propertyBridgeArrayIndex;
            operatorType = other.operatorType;
            index = other.index;
            revert = other.revert;
            keywords.CopyComponent(&other.keywords);
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402d4860
void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::ConstructItems<const BGSInstanceNamingRules::RuleData&>(
    unsigned aiStartIndex, unsigned aiCount, const BGSInstanceNamingRules::RuleData& aP0)
{
    typedef BGSInstanceNamingRules::RuleData RuleData;
    RuleData* next = static_cast<RuleData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) RuleData(aP0);
}
}   // namespace f4m_1402d4860

// @f4 0x1402d4f00
namespace f4m_1402d4f00 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Only Remove is a symbol name here; ConditionalRemove, iterator, GetData, begin, end, IteratorAt and RemoveAt are reasoned names.
// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor);
};

template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
            iter = RemoveAt(iter);
        else
            ++iter;
    }
}

class TESForm
{
public:
    virtual ~TESForm();
    void* pSourceFiles;               // +08
    uint32_t iFormFlags;              // +10
    uint32_t iFormID;                 // +14
    uint16_t sInGameFormFlags;        // +18
    uint8_t cFormType;                // +1A
    uint32_t uiUnknown1C;             // meaning unknown
};

class BGSInstanceNamingRules : public TESForm
{
public:
    class RuleData
    {
    public:
        uint64_t uiUnknown00; // meaning unknown
        uint64_t uiUnknown08; // meaning unknown
        uint64_t uiUnknown10; // meaning unknown
        uint64_t uiUnknown18; // meaning unknown
        uint64_t uiUnknown20; // meaning unknown
        uint64_t uiUnknown28; // meaning unknown
        uint8_t ucRemove;     // +30, entries with it set are dropped (reasoned name)
    };

    class RuleSet
    {
    public:
        BSTArray<RuleData, BSTArrayHeapAllocator> Rules;
    };

    uint32_t eType;                   // +20
    uint32_t uiUnknown24;             // meaning unknown
    RuleSet pRuleSetA[10];

    template <class Functor>
    void ForEachRuleSet(const Functor& arFunctor);
};

namespace
{
    // Reasoned stand-in for the code the lambda calls: marks every flagged rule for removal and never stops the walk.
    struct RemoveFlaggedRules
    {
        BSContainer::ForEachResult operator()(BGSInstanceNamingRules::RuleData& arRule, bool& abRemove) const
        {
            abRemove = arRule.ucRemove != 0;
            return BSContainer::Continue;
        }
    };

    struct lambda_915ea2a94c5821c3c3831bc98b3d0a1c
    {
        BSContainer::ForEachResult operator()(BGSInstanceNamingRules::RuleSet& arRuleSet) const
        {
            arRuleSet.Rules.ConditionalRemove(RemoveFlaggedRules());
            return BSContainer::Continue;
        }
    };
}

// src: PC_PDB_2019 0x1402d4f00
template <class Functor>
void BGSInstanceNamingRules::ForEachRuleSet(const Functor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (uint32_t i = 0; eResult == BSContainer::Continue && i < 10; ++i)
        eResult = arFunctor(pRuleSetA[i]);
}

template void BGSInstanceNamingRules::ForEachRuleSet(const lambda_915ea2a94c5821c3c3831bc98b3d0a1c&);
}   // namespace f4m_1402d4f00
