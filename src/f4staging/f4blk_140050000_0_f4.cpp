// src/f4staging/f4blk_140050000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140050720
namespace f4m_140050720 {
// src: PC_PDB_2019 0x140050720
// Shared/FormComponents/BGSMod_Template.cpp

// The memory context an item copy runs in.
const uint32_t kContextItemCopy = 0x62;

class BGSKeyword;
class Items;

class BGSLocalizedString
{
public:
    BGSLocalizedString();
    void SetString(const char* apString);

    const char* pString; // 0x00
};

class BaseFormComponent;

class TESFullName
{
public:
    TESFullName() {}
    virtual ~TESFullName();
    virtual bool v01() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void v04();
    virtual void v05();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BGSLocalizedString cName; // 0x08
};

namespace BGSMod
{
    class Container
    {
    public:
        struct Data
        {
            uint64_t unk00;  // 0x00
            uint64_t unk08;  // 0x08
            uint32_t unk10;  // 0x10
            uint32_t unk14;  // 0x14
        };

        Container(const Container& arCopy, const Data& arData);
        void GetData(Data& arData) const;
        void Set(const Data& arData);

        uint64_t unk00; // 0x00
        uint32_t unk08; // 0x08
        uint32_t unk0C; // 0x0C
    };

    class Template
    {
    public:
        class Item : public TESFullName, public Container
        {
        public:
            struct Data : Container::Data
            {
                BGSKeyword** pNameKeywordA;      // 0x18
                unsigned short usLevelMin;       // 0x20
                unsigned short usLevelMax;       // 0x22
                unsigned short usParent;         // 0x24
                unsigned char cTierStartLevel;   // 0x26
                unsigned char cAltLevelsPerTier; // 0x27
                unsigned char cKeywords;         // 0x28
                bool bDefault;                   // 0x29
                bool bFullNameEditorOnly;        // 0x2A
            };

            Item(const Item& arItem, Data& arData);
            void SetName(Data& arData);

            Items* pParentTemplate;          // 0x20
            BGSKeyword** pNameKeywordA;      // 0x28
            unsigned short usParent;         // 0x30
            unsigned char cLevelMin;         // 0x32
            unsigned char cLevelMax;         // 0x33
            unsigned char cKeywords;         // 0x34
            unsigned char cTierStartLevel;   // 0x35
            unsigned char cAltLevelsPerTier; // 0x36
            bool bDefault : 1;               // 0x37
            bool bFullNameEditorOnly : 1;
        };
    };
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

BGSMod::Template::Item::Item(const Item& arItem, Data& arData)
    : TESFullName(), Container(arItem, arData)
{
    pParentTemplate = arItem.pParentTemplate;
    usParent = arItem.usParent;
    cLevelMin = arItem.cLevelMin;
    cLevelMax = arItem.cLevelMax;
    bDefault = false;
    cKeywords = 0;
    pNameKeywordA = 0;

    SetName(arData);

    const char* pFullName = arItem.GetFullName();

    BSMemoryContext context(kContextItemCopy);
    cName.SetString(pFullName);
}
}   // namespace f4m_140050720
