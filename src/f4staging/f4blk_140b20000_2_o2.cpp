// src/f4staging/f4blk_140b20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b226c0
namespace f4m_140b226c0 {
// addr: 0x140b226c0
// src: PC_PDB_2019 0x140b226c0
// src: reasoned from the lambda body in ExamineMenu

extern "C" void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" bool FUN_140243fc0(void* self, void* keyword);
extern "C" bool FUN_1400345a0(void* self, void* entries, uint32_t hash,
                              const uint32_t& key, const uint32_t& value,
                              void* functor);
extern "C" void FUN_1400363d0(void* self);

struct KeywordArray_140b226c0
{
    uint8_t data[0x20];
};

struct TESForm_140b226c0
{
    uint8_t   pad00[0x10];
    uint32_t  flags;        // 0x10
    uint32_t  formID;       // 0x14
    uint8_t   pad18[0x02];
    uint8_t   formType;     // 0x1a
    uint8_t   pad1b[0x45];
    TESForm_140b226c0*  keywordForm;  // 0x60
    uint8_t   pad68[0x10];
    KeywordArray_140b226c0 keywords;  // 0x78
};

struct ScatterKernel_140b226c0
{
    uint8_t pad00[0x20];
    void*   entries;        // 0x20
};

struct Manager_140b226c0
{
    uint8_t       pad00[0x400];
    ScatterKernel_140b226c0 table;    // 0x400
};

struct NoOpFunctor_140b226c0
{
};

struct Capture_140b226c0
{
    TESForm_140b226c0** keyword;      // 0x00
    Manager_140b226c0*  manager;      // 0x08
};

int FUN_140b226c0(Capture_140b226c0* self, TESForm_140b226c0* apForm)
{
    if (apForm)
    {
        bool deleted = (apForm->flags >> 5) & 1;
        if (!deleted)
        {
            TESForm_140b226c0* keywordForm = apForm->keywordForm;
            if (keywordForm)
            {
                TESForm_140b226c0* wanted = *self->keyword;
                bool hasKeyword = wanted ? FUN_140243fc0(&apForm->keywords, wanted) : false;
                if (keywordForm->formType == 0x5e && hasKeyword)
                {
                    uint32_t formID = apForm->formID;
                    uint32_t keywordID = keywordForm->formID;
                    ScatterKernel_140b226c0* table = &self->manager->table;

                    uint32_t crcRaw;
                    FUN_141b107a0(crcRaw, keywordID, 0);
                    uint32_t crc = crcRaw;

                    NoOpFunctor_140b226c0 functor;
                    while (!FUN_1400345a0(table, table->entries, crc, keywordID, formID, &functor))
                        FUN_1400363d0(table);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b226c0

// @f4 0x140b22ae0
namespace f4m_140b22ae0 {
uint32_t FUN_140aecaf0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b22ae0(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140aecaf0(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint32_t value3 = *reinterpret_cast<uint32_t*>(value2);
    if (result1 == value3) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>(value4);
        *reinterpret_cast<uint32_t*>(value5) = value6;
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint32_t*>(value9) += 1;
    char* value10 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint32_t value11 = *reinterpret_cast<uint32_t*>(value10);
    bool value12 = value11 == 0xFFFFFFFF;
    return value12;
}
}   // namespace f4m_140b22ae0

// @f4 0x140b22c80
namespace f4m_140b22c80 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

enum
{
    FORM_TYPE_KEYWORD = 4,   // 'KYWD'
};

class BGSKeyword : public TESForm
{
};

// The keyword as a form of that type, or null.
inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->cFormType == FORM_TYPE_KEYWORD ? static_cast<BGSKeyword*>(apForm) : 0;
}

// The list of keywords that gives the display order (its forms at 0x20).  src: offsets this function reads
struct KeywordOrderList
{
    char cData[0x20];
    BSTArray<TESForm*> kForms;
};

extern KeywordOrderList* DAT_1459dde80;   // the keyword order list

// An entry the examine menu sorts (its keyword at 0x8).
struct SortEntry
{
    void* pData;
    BGSKeyword* pKeyword;
};

// Finds the positions of two keywords in the order list.
struct FindKeywordIndicesFunctor
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        BGSKeyword* pKeyword = AsKeyword(apForm);
        if (pKeyword == rEntryA.pKeyword)
            ruiIndexA = ruiIndex;
        if (pKeyword == rEntryB.pKeyword)
            ruiIndexB = ruiIndex;
        ++ruiIndex;
        return ruiIndexA != 0xffffffff && ruiIndexB != 0xffffffff ? BSContainer::Stop : BSContainer::Continue;
    }

    const SortEntry& rEntryA;
    const SortEntry& rEntryB;
    unsigned int& ruiIndexA;
    unsigned int& ruiIndexB;
    unsigned int& ruiIndex;
};

// The sort lambda in ExamineMenu.cpp: orders two entries by where their keywords are in the keyword order list.
struct SortByKeywordOrder
{
    int FUN_140b22c80(const SortEntry& arA, const SortEntry& arB) const;
};

int SortByKeywordOrder::FUN_140b22c80(const SortEntry& arA, const SortEntry& arB) const
{
    unsigned int uiIndexA = 0xffffffff;
    unsigned int uiIndex = 0;
    unsigned int uiIndexB = 0xffffffff;
    KeywordOrderList* pList = DAT_1459dde80;
    if (pList)
    {
        const FindKeywordIndicesFunctor func = { arA, arB, uiIndexA, uiIndexB, uiIndex };
        pList->kForms.ForEach(func);
    }
    if (uiIndexB > uiIndexA)
        return -1;
    if (uiIndexB < uiIndexA)
        return 1;
    return 0;
}
}   // namespace f4m_140b22c80
