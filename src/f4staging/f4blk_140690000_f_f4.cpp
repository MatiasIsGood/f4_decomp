// src/f4staging/f4blk_140690000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <stdarg.h>
#include <string.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x14069f050
namespace f4m_14069f050 {
class ActorValueOwner;
struct ActorValueInfo;

// Callback that derives one actor value from another.  src: PDB 1.10.155
typedef std::function<float(const ActorValueOwner*, const ActorValueInfo&)> DerivationFunction;

// One registered actor value.  src: PDB 1.10.155
struct ActorValueInfo
{
    char pad00[0x78];                                      // vtable, status flags, caches
    const ActorValueInfo* pDependentActorValues[15];       // +0x78
    DerivationFunction pDerivationFunction;                // +0xf0
    char pad110[0x64];
    uint32_t uiNumDependentActorValues;                    // +0x174
    uint32_t pad178;
    uint32_t iFullCacheIndex;                              // +0x17c
    uint32_t iPermanentCacheIndex;                         // +0x180
    char pad184[4];
    uint32_t uiSortIndex;                                  // +0x188
};

// The array of hard-coded actor values held by the actor value table.
struct ActorValueArray
{
    BSTArrayHeapAllocator allocator;                       // +0x00: data, capacity
    BSTArrayBase base;                                     // +0x10: size
};

// The actor value table singleton.  src: PDB 1.10.155
struct ActorValue
{
    char pad00[0x420];
    ActorValueArray kHardcodedActorValuesA;                // +0x420
    char pad438[0x18];
    int32_t uiAVTypeCounts[1];                             // +0x450

    ActorValueInfo* RegisterActorValue(int aiOldActorValue, const char* apEditorID, int aeAVType, uint32_t auiSortIndex,
                                       uint32_t auFlags, DerivationFunction aDerivationFunction,
                                       uint32_t auiNumDependentActorValues, ...);   // src: PDB 1.10.155
};

extern uint32_t DAT_1438cce00;                             // MemoryManager init state
extern uint8_t DAT_1438cc980[];                            // MemoryManager buffer
extern uint32_t DAT_145a01634;                             // full cache index counter
extern uint32_t DAT_145a01638;                             // permanent cache index counter
extern const uint8_t DAT_142c4a948[];                      // allocator functor vtable

extern void FUN_141b0f450(void* buffer, void* initState);
extern void* FUN_141b0efd0(void* buffer, uint32_t size, uint32_t alignment, bool zeroed);
extern ActorValueInfo* FUN_14069f210(void* memory, int aiOldActorValue, const char* apEditorID, int aeAVType, uint32_t auFlags);
extern void FUN_1406a12b0(void* destination, const void* source);

// ActorValue::RegisterActorValue  src: PDB 1.10.155
ActorValueInfo* ActorValue::RegisterActorValue(int aiOldActorValue, const char* apEditorID, int aeAVType,
                                               uint32_t auiSortIndex, uint32_t auFlags, DerivationFunction aDerivationFunction,
                                               uint32_t auiNumDependentActorValues, ...)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    ActorValueInfo* pMemory = reinterpret_cast<ActorValueInfo*>(FUN_141b0efd0(DAT_1438cc980, 0x190, 0, false));
    ActorValueInfo* info;
    if (pMemory != nullptr)
        info = FUN_14069f210(pMemory, aiOldActorValue, apEditorID, aeAVType, auFlags);
    else
        info = nullptr;

    info->uiSortIndex = auiSortIndex;
    FUN_1406a12b0(&info->pDerivationFunction, &aDerivationFunction);

    uint32_t uiDependentCount = auiNumDependentActorValues < 15 ? auiNumDependentActorValues : 15;
    info->uiNumDependentActorValues = uiDependentCount;

    if (auiNumDependentActorValues > 0)
    {
        va_list ap;
        va_start(ap, auiNumDependentActorValues);
        for (uint32_t i = 0; i < info->uiNumDependentActorValues; ++i)
            info->pDependentActorValues[i] = va_arg(ap, const ActorValueInfo*);
        va_end(ap);
    }

    if ((auFlags & 0x10) != 0)
    {
        info->iFullCacheIndex = DAT_145a01634;
        ++DAT_145a01634;
    }
    if ((auFlags & 0x20) != 0)
    {
        info->iPermanentCacheIndex = DAT_145a01638;
        ++DAT_145a01638;
    }

    ActorValueArray& array = this->kHardcodedActorValuesA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(&array.allocator);
    uint32_t uiIndex = array.base.AddUninitialized(allocatorFunctor, array.allocator.capacity, sizeof(ActorValueInfo*));
    if (uiIndex != 0xFFFFFFFF)
    {
        ActorValueInfo** entry = reinterpret_cast<ActorValueInfo**>(array.allocator.data) + uiIndex;
        if (entry != nullptr)
            *entry = info;
    }

    ++this->uiAVTypeCounts[aeAVType];

    return info;
}
}   // namespace f4m_14069f050

// @f4 0x14069f210
namespace f4m_14069f210 {
class Actor;
class ActorValueOwner;
namespace ActorValue { enum AVType { Attribute }; }
class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    char data[18];
    unsigned char formType;
};
class BGSLocalizedString { public: const char *text; BGSLocalizedString(); };
class TESFullName { public: virtual ~TESFullName(); BGSLocalizedString fullName; };
class TESDescription { public: virtual ~TESDescription(); TESDescription(); char data[16]; };
struct EditorIDString {
    char *text;
    unsigned short length, capacity;
    EditorIDString() : text(0), length(0), capacity(0) {}
};
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription {
    std::function<void(Actor *, const ActorValueInfo &, float, float, Actor *)> pModifiedCallback;
    EditorIDString cFormEditorID;
    const ActorValueInfo *pDependentActorValues[15];
    std::function<float(const ActorValueOwner *, const ActorValueInfo &)> pDerivationFunction;
    const char *sEnumNames[10];
    BGSLocalizedString strAbbreviation;
    int iOldActorValue;
    unsigned uFlags;
    ActorValue::AVType eAVType;
    unsigned uiNumDependentActorValues, uiEnumCount;
    int iFullCacheIndex, iPermanentCacheIndex;
    float fDefaultValue;
    unsigned uiSortIndex;
public:
    virtual ~ActorValueInfo();
    ActorValueInfo(int, const char *, ActorValue::AVType, unsigned);
};
extern void FUN_140154800(TESForm *, unsigned, bool);
extern bool FUN_14069fc30(ActorValueInfo *, const char *);

// src: PC_PDB_2019 0x14069f210
ActorValueInfo::ActorValueInfo(int aiOldActorValue, const char *apEditorID, ActorValue::AVType aeAVType, unsigned auFlags)
    : iOldActorValue(aiOldActorValue), uFlags(auFlags | 0x80000000u), eAVType(aeAVType),
      uiNumDependentActorValues(0), uiEnumCount(0), iFullCacheIndex(-1), iPermanentCacheIndex(-1),
      fDefaultValue(0), uiSortIndex(99) {
    formType = 0x62;
    FUN_140154800(this, aiOldActorValue + 700, false);
    if (apEditorID)
        FUN_14069fc30(this, apEditorID);
    for (unsigned i = 0; i < 15; ++i)
        pDependentActorValues[i] = 0;
    for (unsigned i = 0; i < 10; ++i)
        sEnumNames[i] = 0;
}
}   // namespace f4m_14069f210

// @f4 0x14069f380
namespace f4m_14069f380 {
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

// A form's description.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};

// The heap policy of a string.  src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

class Actor;
class ActorValueOwner;
namespace ActorValue {
    // The kind of an actor value.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum AVType {
        kAVType_8 = 8
    };
}
// An actor value: a statistic of an actor.  src: PC_PDB_2019 (class name, bases and layout)
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription {
public:
    // src: PC_PDB_2019 (bound name)
    ActorValueInfo();
    virtual ~ActorValueInfo();

    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;  // +48
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;                           // +68
    const ActorValueInfo* pDependentActorValues[15];                                        // +78
    std::function<float(const ActorValueOwner*, const ActorValueInfo&)> pDerivationFunction;   // +F0
    const char* sEnumNames[10];                                                             // +110
    BGSLocalizedString strAbbreviation;                                                     // +160
    int32_t iOldActorValue;                                                                 // +168
    uint32_t uFlags;                                                                        // +16C
    ActorValue::AVType eAVType;                                                             // +170
    uint32_t uiNumDependentActorValues;                                                     // +174
    uint32_t uiEnumCount;                                                                   // +178
    int32_t iFullCacheIndex;                                                                // +17C
    int32_t iPermanentCacheIndex;                                                           // +180
    float fDefaultValue;                                                                    // +184
    uint32_t uiSortIndex;                                                                   // +188
};

// Builds an empty actor value.
// src: PC_PDB_2019 0x14069f380
ActorValueInfo::ActorValueInfo()
    : iOldActorValue(-1), uFlags(0), eAVType(ActorValue::kAVType_8), uiNumDependentActorValues(0), uiEnumCount(0),
      iFullCacheIndex(-1), iPermanentCacheIndex(-1), fDefaultValue(0.0f), uiSortIndex(0x63)
{
    formType = 0x62;
    for (int i = 0; i < 15; ++i)
        pDependentActorValues[i] = 0;
    for (int i = 0; i < 10; ++i)
        sEnumNames[i] = 0;
}
}   // namespace f4m_14069f380

// @f4 0x14069fc30
namespace f4m_14069fc30 {
class Actor;
class ActorValueInfo;
class DynamicMemoryManagementPol;

// src: PC_PDB_2019, localized string member of ActorValueInfo
class BGSLocalizedString
{
    BSFixedString text;  // src: reasoned from the localized string handle
};

// src: RTTI, full-name component
class TESFullName : public BaseFormComponent
{
    BGSLocalizedString fullName;  // src: reasoned from the full-name component
};

// src: RTTI, description component
class TESDescription : public BaseFormComponent
{
    TESFile* descriptionFile;  // src: reasoned from the description's file-backed storage
    uint32_t fileOffset;
    uint32_t chunkSize;
};

// src: PC_PDB_2019, editor ID string specialization
template <class CharT, int MaxLength, class MemoryPolicy>
class BSStringT
{
public:
    bool Set(const CharT* text, uint64_t length = 0);  // src: PC_PDB_2019 0x140044040

    // src: PC_PDB_2019 0x1425b19a0
    bool operator!=(const CharT* other) const
    {
        const CharT* currentText = text ? text : "";
        if (other)
        {
            if (_stricmp(currentText, other) != 0)
                return true;
        }
        else if (text)
        {
            return true;
        }
        return false;
    }

private:
    CharT* text;  // src: reasoned from the string buffer load
};

// src: PC_PDB_2019 0x14069fc30
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
public:
    virtual bool SetFormEditorID(const char* apEditorID);

private:
    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
};

// src: PC_PDB_2019 0x14069fc30
bool ActorValueInfo::SetFormEditorID(const char* apEditorID)
{
    if (apEditorID)
    {
        const int length = static_cast<int>(strlen(apEditorID)) + 1;
        MemoryManager::AutoScrapBuffer kbuf(length, 8);
        char* const editorID = static_cast<char*>(kbuf.pPtr);
        strcpy_s(editorID, length, apEditorID);

        if (cFormEditorID != editorID)
        {
            cFormEditorID.Set(editorID);
        }
        else
        {
            return false;
        }
    }
    else
    {
        cFormEditorID.Set(nullptr);
    }

    return true;
}
}   // namespace f4m_14069fc30

// @f4 0x14069ff20
namespace f4m_14069ff20 {
class Actor;
class ActorValueInfo;

void FUN_140df83a0(Actor* actor, const ActorValueInfo& info, float a, float b, Actor* other);

struct Sub_14069ff20
{
    char data[8];
};

typedef std::function<void (Actor*, const ActorValueInfo&, float, float, Actor*)> Callback_14069ff20;

void FUN_1406a1320(Sub_14069ff20* sub, const Callback_14069ff20& cb);

struct Obj_14069ff20
{
    char pad00[0x48];
    Sub_14069ff20 sub;          // 0x48
    char pad50[0x170 - 0x50];
    int type;                   // 0x170
};

int FUN_14069ff20(void* unused, Obj_14069ff20* obj)
{
    if (obj && obj->type == 5)
        FUN_1406a1320(&obj->sub, Callback_14069ff20(FUN_140df83a0));
    return 1;
}
}   // namespace f4m_14069ff20
