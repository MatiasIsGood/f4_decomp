// src/f4staging/f4blk_140c10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c13930
namespace f4m_140c13930 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
    void* SourceFiles;  // TESFileContainer in the pdb; only its size matters here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class BGSLocalizedString {
    const char* pData;
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString cFullName;
};

class TESObject : public TESForm
{
};

class BGSTransform;
class BGSKeyword;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

class EffectItem;
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    BSTArray<EffectItem*> listOfEffects;
};

class EnchantmentItem : public MagicItem {};
class PipboyInventoryData;
class PipboyArray;

// The capture names are inferred from the item-card callback.
struct lambda_9f7090dd335f61535d6a9f8f8742851e {
    PipboyInventoryData* inventory;
    PipboyArray& entries;
    BSContainer::ForEachResult operator()(const EnchantmentItem* apEnch) const;
};

struct lambda_2be16369557feea04d819a563e5dfc49;
BSContainer::ForEachResult FUN_140c140a0(const lambda_2be16369557feea04d819a563e5dfc49*, EffectItem*);

struct lambda_2be16369557feea04d819a563e5dfc49 {
    PipboyArray& entries;
    const lambda_9f7090dd335f61535d6a9f8f8742851e* enclosure;
    BSContainer::ForEachResult operator()(EffectItem* item) const { return FUN_140c140a0(this, item); }
};

// src: PC_PDB_2019 0x140c13930
BSContainer::ForEachResult lambda_9f7090dd335f61535d6a9f8f8742851e::operator()(const EnchantmentItem* apEnch) const
{
    if (apEnch) {
        lambda_2be16369557feea04d819a563e5dfc49 visitor = { entries, this };
        apEnch->listOfEffects.ForEach(visitor);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c13930
