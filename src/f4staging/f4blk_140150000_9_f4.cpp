// src/f4staging/f4blk_140150000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401599b0
namespace f4m_1401599b0 {
// src: PC_PDB_2019 0x1401599b0 (TESFullName::GetFullName, Shared/FormComponents/TESFullName.cpp)
// The display name of any form: forms with a TESFullName component answer themselves; any other form is looked up in
// the form -> name map, and an empty string is returned when it has no entry.

namespace detail
{
    // src: PC_PDB_2019 (detail::BSFixedString<char, 1>, reduced)
    template <class T, bool CS>
    class BSFixedString
    {
    public:
        const T* data;
    };
}

// src: PC_PDB_2019 (BSFixedStringCS)
class BSFixedStringCS : public detail::BSFixedString<char, true>
{
public:
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arString);
};

// src: PC_PDB_2019 (BGSLocalizedString::QString; bound under this name)
const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& arString);

// src: PC_PDB_2019 (BGSLocalizedString)
class BGSLocalizedString : public BSFixedStringCS
{
public:
    BGSLocalizedString();

    const char* QString() const { return GetTextAfterLocalizationId_1401b2e10(*this); }
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* apComponent);
    virtual void CopyComponent(BaseFormComponent* apComponent, class TESForm* apForm);
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm : public BaseFormComponent
{
public:
    void* SourceFiles;                  // 08
    unsigned int iFormFlags;            // 10
    unsigned int iFormID;               // 14
    unsigned short sInGameFormFlags;    // 18
    unsigned char cFormType;            // 1A
};

// src: PC_PDB_2019 (BSTScatterTableEntry<const TESForm*, BGSLocalizedString>)
struct FormNameMapEntry
{
    const TESForm* key;             // 00
    BGSLocalizedString value;       // 08
    FormNameMapEntry* next;         // 10
};

// src: PC_PDB_2019 (BSTHashMap<const TESForm*, BGSLocalizedString>, reduced)
struct FormNameMap
{
    bool GetAt(const TESForm* apKey, BGSLocalizedString& arValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)apKey, 0);
        FormNameMapEntry* found = 0;
        if (pEntries)
        {
            FormNameMapEntry* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == apKey)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != pSentinel);
            }
        }
        bool result = found != 0;
        if (result)
            arValue = found->value;
        return result;
    }

    unsigned __int64 uiPad00;       // 00
    unsigned int uiPad08;           // 08
    unsigned int uiCapacity;        // 0C
    unsigned int uiFree;            // 10
    unsigned int uiGood;            // 14
    FormNameMapEntry* pSentinel;    // 18
    unsigned __int64 uiAllocPad;    // 20
    FormNameMapEntry* pEntries;     // 28
};

extern FormNameMap DAT_1436d7888;   // names of forms that have no TESFullName component

// src: PC_PDB_2019 (TESFullName)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    static const char* GetFullName(const TESForm* apObj);

    BGSLocalizedString strFullName;   // 08
};

extern const char DAT_142c4bb83[];   // ""

const char* TESFullName::GetFullName(const TESForm* apObj)
{
    const char* result = DAT_142c4bb83;
    const TESFullName* fullName = dynamic_cast<const TESFullName*>(apObj);
    if (fullName)
    {
        result = fullName->GetFullName();
    }
    else
    {
        BGSLocalizedString temp;
        if (DAT_1436d7888.GetAt(apObj, temp))
            result = temp.QString();
    }
    return result;
}
}   // namespace f4m_1401599b0
