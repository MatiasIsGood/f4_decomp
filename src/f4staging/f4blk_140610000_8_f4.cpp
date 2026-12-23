// src/f4staging/f4blk_140610000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1406189c0
namespace f4m_1406189c0 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// The kinds of dialogue topic.  src: PC_PDB_2019 (enum name); values src: reasoned
enum DIALOGUE_TYPE {
    DIALOGUE_TYPE_0 = 0
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BGSDialogueBranch;
class TESQuest;
class BGSKeyword;
class TESTopicInfo;

// A dialogue topic: the lines an actor can say about one subject.  src: PC_PDB_2019 (class name, field names)
class TESTopic : public TESForm, public TESFullName {
public:
    // src: PC_PDB_2019 (bound name)
    TESTopic(DIALOGUE_TYPE type);
    virtual ~TESTopic();
    // src: PC_PDB_2019 (class name)
    class InfoTree;
    // The topic's flags and type.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct DIALOGUE_DATA {
        uint8_t ucFlags;
        uint8_t ucType;
        uint16_t usSubtype;
    } m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerBranch;
    TESQuest* pOwnerQuest;
    BGSKeyword* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    InfoTree* pInfoTree;
    unsigned int uiNumTopicInfos;
    unsigned int uiTopicInfoAllocSize;
    unsigned int uiFirstFileOffset;
    BSFixedString cFormEditorID;
};

TESTopic::TESTopic(DIALOGUE_TYPE type)
    : pOwnerBranch(0), pOwnerQuest(0), pSubtypeKeyword(0), pTopicInfosA(0), pInfoTree(0), uiNumTopicInfos(0),
      uiTopicInfoAllocSize(0), uiFirstFileOffset(0)
{
    memset(&m_Data, 0, sizeof(m_Data));
    m_Data.ucType = (uint8_t)type;
    m_uiPriorityAndJournalIndex = 0x32000000;
    formType = 0x4e;
}
}   // namespace f4m_1406189c0

// @f4 0x140618a50
namespace f4m_140618a50 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    void* pData;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
};

class __declspec(novtable) TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName() {}
    BSFixedStringCS sFullName;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();
    char pad08[0x18];
};

class TESTopic;

class TESTopicInfo
{
public:
    virtual ~TESTopicInfo();
    void SetInfoIndex(unsigned short ausIndex);
};

class TESQuest
{
public:
    void RemoveTopic(TESTopic* apTopic);
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    void EraseEntry(Entry* apEntry, const Key& arKey)
    {
        if (apEntry->pNext)
        {
            Entry* pPrev = 0;
            do
            {
                if (apEntry->key == arKey)
                {
                    Entry* pNext = apEntry->pNext;
                    if (pNext == pSentinel)
                    {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        apEntry->pNext = 0;
                    }
                    else
                    {
                        apEntry->pNext = 0;
                        memcpy_s(apEntry, sizeof(Entry), pNext, sizeof(Entry));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                    return;
                }
                pPrev = apEntry;
                apEntry = apEntry->pNext;
            } while (apEntry != pSentinel);
        }
    }

    void EraseCRC(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        if (pEntries)
            EraseEntry(&pEntries[uiHash & (uiCapacity - 1)], arKey);
    }

    void ErasePointer(const Key& arKey)
    {
        if (pEntries)
            EraseEntry(&pEntries[(unsigned int)((unsigned __int64)arKey >> 3) & (uiCapacity - 1)], arKey);
    }

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    unsigned int uiCapacity;  // 0c
    unsigned int uiFree;      // 10
    unsigned int uiGood;      // 14
    Entry* pSentinel;         // 18
    void* pAllocator;         // 20
    Entry* pEntries;          // 28
};

extern BSTHashMap<TESTopic*, void*> DAT_1437178c0;
extern BSTHashMap<TESTopic*, void*> DAT_1437177c0;
extern TESTopic* DAT_1459db480;

class TESTopic : public TESForm, public TESFullName
{
public:
    virtual ~TESTopic();

    struct InfoTree
    {
        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }
    };

    unsigned int m_Data;                     // 30
    unsigned int m_uiPriorityAndJournalIndex;  // 34
    void* pOwnerBranch;                      // 38
    TESQuest* pOwnerQuest;                   // 40
    void* pSubtypeKeyword;                   // 48
    TESTopicInfo** pTopicInfosA;             // 50
    InfoTree* pInfoTree;                     // 58
    unsigned int uiNumTopicInfos;            // 60
    unsigned int uiTopicInfoAllocSize;       // 64
    unsigned int uiFirstFileOffset;          // 68
    BSFixedString cFormEditorID;             // 70
};

// src: PC_PDB_2019 0x140618a50
TESTopic::~TESTopic()
{
    DAT_1437178c0.EraseCRC(this);
    if (pOwnerQuest)
    {
        pOwnerQuest->RemoveTopic(this);
    }
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i)
    {
        TESTopicInfo* pInfo = pTopicInfosA[i];
        if (pInfo)
        {
            pInfo->SetInfoIndex(0xFFFF);
            delete pInfo;
        }
    }
    TESTopicInfo** ppInfos = pTopicInfosA;
    MemoryManager::GetSingleton().Deallocate(ppInfos, false);
    pTopicInfosA = 0;
    uiNumTopicInfos = 0;
    uiTopicInfoAllocSize = 0;
    DAT_1437177c0.ErasePointer(this);
    if (pInfoTree)
    {
        delete pInfoTree;
    }
    ClearData();
    DAT_1459db480 = (this == DAT_1459db480) ? 0 : DAT_1459db480;
}
}   // namespace f4m_140618a50
