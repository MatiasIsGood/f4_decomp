// src/f4staging/f4blk_140300000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1403071f0
namespace f4m_1403071f0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* QString() const;

    const char* data;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
void FUN_141b0f450(MemoryManager*, int*) throw();

struct ScopedMemoryContext_1403071f0
{
    explicit ScopedMemoryContext_1403071f0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1403071f0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BaseFormComponent
{
public:
    void* vtbl;
};

class TESTexture : public BaseFormComponent
{
public:
    TESTexture() throw();
    BSFixedString TextureName;
};

class BGSTerminal
{
public:
    class MenuItem
    {
    public:
        void ClearExistingResult() throw();
        void SetDisplayResult(const TESTexture* apTexture);

        char ItemText[8];
        char ResponseText[8];
        TESTexture* pDisplayTexture;    // 0x10 (USelectionResult)
        char Conditions[8];
        unsigned short usID;
        unsigned char ucFlags;
    };
};

// src: PC_PDB_2019 0x1403071f0
void BGSTerminal::MenuItem::SetDisplayResult(const TESTexture* apTexture)
{
    ClearExistingResult();
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x10, 0, false);
    pDisplayTexture = memory ? new (memory) TESTexture : 0;
    if (apTexture)
    {
        const char* text = apTexture->TextureName.QString();
        TESTexture* pTexture = pDisplayTexture;
        ScopedMemoryContext_1403071f0 scope(0x62);
        pTexture->TextureName = text;
    }
    ucFlags |= 0x10;
    ucFlags &= 0xd3;
}
}   // namespace f4m_1403071f0

// @f4 0x140307480
namespace f4m_140307480 {
// Reference: FNV tesobjectclot.cpp and local task-0981 component adapters. src: this target RTTI/vtables identify TESActorBase and each component.
// Inline constructor adapters invoke the separately verified original component constructors; novtable avoids duplicating their vptr initialization.
struct TESForm;struct BGSKeyword;struct TBO_InstanceData;template<class T>struct BSScrapArray;
struct __declspec(novtable) BaseFormComponent {virtual ~BaseFormComponent();virtual unsigned int GetFormComponentType()const;virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void CopyComponent(BaseFormComponent*,TESForm*);virtual void CopyComponent(BaseFormComponent*);};
struct __declspec(novtable) TESFurniture:BaseFormComponent {virtual ~TESFurniture();unsigned __int64 field8,field10;unsigned short field18;unsigned char formType,field1b;unsigned int field1c;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
};
struct __declspec(novtable) BGSModelMaterialSwap:BaseFormComponent {virtual ~BGSModelMaterialSwap();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
void FUN_140052c50();BGSModelMaterialSwap(){FUN_140052c50();}};
struct __declspec(novtable) TESIcon:BaseFormComponent {virtual ~TESIcon();
unsigned __int64 field8;
void FUN_14015aed0();TESIcon(){FUN_14015aed0();}};
struct __declspec(novtable) BGSMessageIcon:BaseFormComponent {virtual ~BGSMessageIcon();
unsigned __int64 field8;
unsigned __int64 field10;
void FUN_140142540();BGSMessageIcon(){FUN_140142540();}};
struct __declspec(novtable) TESWeightForm:BaseFormComponent {virtual ~TESWeightForm();
unsigned __int64 field8;
void FUN_14016a1e0();TESWeightForm(){FUN_14016a1e0();}};
struct __declspec(novtable) TESValueForm:BaseFormComponent {virtual ~TESValueForm();
unsigned __int64 field8;
void FUN_140169a30();TESValueForm(){FUN_140169a30();}};
struct __declspec(novtable) BGSDestructibleObjectForm:BaseFormComponent {virtual ~BGSDestructibleObjectForm();
unsigned __int64 field8;
void FUN_140139560();BGSDestructibleObjectForm(){FUN_140139560();}};
struct __declspec(novtable) BGSEquipType:BaseFormComponent {virtual ~BGSEquipType();
unsigned __int64 field8;
void FUN_14013f3b0();BGSEquipType(){FUN_14013f3b0();}};
struct BGSPropertySheet:BaseFormComponent {virtual ~BGSPropertySheet();void* field8;BGSPropertySheet():field8(0){}};
struct BGSOpenCloseForm:BaseFormComponent {virtual ~BGSOpenCloseForm();BGSOpenCloseForm(){}};
struct __declspec(novtable) IKeywordFormBase {virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const;virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>&,const TBO_InstanceData*)const;};
// BGSKeywordForm is a vptr-prefix view, not a complete class-size declaration.
// KeywordComponent holds the complete verified 0x20-byte layout and invokes its original constructor.
struct __declspec(novtable) BGSKeywordForm {virtual ~BGSKeywordForm();};
struct __declspec(novtable) KeywordComponent:BGSKeywordForm,IKeywordFormBase {void* keywords;unsigned int numKeywords,field1c;void FUN_140140f00();KeywordComponent(){FUN_140140f00();}};
struct LocalizedString {void* value;void FUN_1401b2cf0();void FUN_1401b2e60(unsigned int);LocalizedString(){FUN_1401b2cf0();}};
struct TESFullName:BaseFormComponent {virtual ~TESFullName();LocalizedString name;TESFullName(){}};
struct __declspec(novtable) TESActorBaseData:BaseFormComponent {virtual ~TESActorBaseData();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
void FUN_1401480f0();TESActorBaseData(){FUN_1401480f0();}};
struct __declspec(novtable) TESContainer:BaseFormComponent {virtual ~TESContainer();
unsigned __int64 field8;
unsigned __int64 field10;
void FUN_14014e520();TESContainer(){FUN_14014e520();}};
struct __declspec(novtable) TESSpellList:BaseFormComponent {virtual ~TESSpellList();
unsigned __int64 field8;
void FUN_1401667d0();TESSpellList(){FUN_1401667d0();}};
struct __declspec(novtable) TESAIForm:BaseFormComponent {virtual ~TESAIForm();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
void FUN_14014c8d0();TESAIForm(){FUN_14014c8d0();}};
struct __declspec(novtable) BGSSkinForm:BaseFormComponent {virtual ~BGSSkinForm();
unsigned __int64 field8;
void FUN_1401471d0();BGSSkinForm(){FUN_1401471d0();}};
struct __declspec(novtable) BGSAttackDataForm:BaseFormComponent {virtual ~BGSAttackDataForm();
unsigned __int64 field8;
void FUN_1401380f0();BGSAttackDataForm(){FUN_1401380f0();}};
struct __declspec(novtable) BGSPerkRankArray:BaseFormComponent {virtual ~BGSPerkRankArray();
unsigned __int64 field8;
unsigned __int64 field10;
void FUN_1401463e0();BGSPerkRankArray(){FUN_1401463e0();}};
struct ActorValueOwner {virtual ~ActorValueOwner();ActorValueOwner(){}};
struct BGSForcedLocRefType:BaseFormComponent {virtual ~BGSForcedLocRefType();void* location;};
struct BGSNativeTerminalForm:BaseFormComponent {virtual ~BGSNativeTerminalForm();void* terminal;};
// TESFurniture above is a primary-prefix view; this adapter stores the complete 0x1a0-byte layout.
// Own target RTTI confirms TESFurniture as direct base. Address suffix binds its verified external destructor.
struct TESFurniture_FUN_1403143b0:TESFurniture,TESFullName,BGSModelMaterialSwap,BGSDestructibleObjectForm,BGSOpenCloseForm,KeywordComponent,BGSPropertySheet,BGSForcedLocRefType,BGSNativeTerminalForm {
unsigned __int64 field120;
unsigned __int64 field128;
unsigned __int64 field130;
unsigned __int64 field138;
unsigned __int64 field140;
unsigned __int64 field148;
unsigned __int64 field150;
unsigned __int64 field158;
unsigned __int64 field160;
unsigned __int64 field168;
unsigned __int64 field170;
unsigned __int64 field178;
unsigned __int64 field180;
unsigned __int64 field188;
unsigned __int64 field190;
unsigned __int64 field198;
virtual ~TESFurniture_FUN_1403143b0();};
struct Member_FUN_140308e60 {void* field0;void* field8;void* field10;~Member_FUN_140308e60();};
struct Member_FUN_140308ed0 {void* field0;void* field8;void* field10;~Member_FUN_140308ed0();};
struct String_FUN_141b427e0 {void* value;~String_FUN_141b427e0();};
struct BGSTerminal:TESFurniture_FUN_1403143b0 {Member_FUN_140308e60 field1a0;Member_FUN_140308ed0 field1b8;String_FUN_141b427e0 field1d0,field1d8;void FUN_140307570();virtual ~BGSTerminal();};
BGSTerminal::~BGSTerminal(){FUN_140307570();}
}   // namespace f4m_140307480

// @f4 0x140307650
namespace f4m_140307650 {
// Partial layouts and member names: src: PDB 1.10.155
enum CHUNK_ID : int {};
struct FORM {
    char recordHeader[0x14];
    uint16_t sFormVersion;
    uint16_t versionControl;
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    void TESRewindChunk();
    bool GetChunkData(void*, unsigned int);

    char fileState[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
};

namespace BGSMod {
namespace Template {
class Items {
public:
    void Load(TESFile*);
};
}
}

class TESForm {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Load(TESFile*);
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void LoadObjectBound(TESFile*);
    virtual void Slot2C();
    virtual void LoadPreviewTransform(TESFile*);
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual bool SetFormEditorID(const char*);
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual BGSMod::Template::Items* GetObjectTemplate();

    void LoadForm(TESFile*);
    void SetInitialized(bool);
    void LoadVMData(TESFile*) const;
    void LoadSoundTagComponent(TESFile*);
};

class TESBoundAnimObject : public TESForm {
    char boundObjectData[0x60];
};

class TESFullName {
public:
    static void LoadFullNameChunk(TESFullName*, TESFile*);
    void* componentVtable;
    void* fullName;
};

class TESModel {
public:
    static void LoadModelChunk(TESModel*, TESFile*);
    char modelData[0x30];
};

class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
    unsigned int modelFlags;
};

class BGSDestructibleObjectForm {
public:
    static void LoadChunk(BGSDestructibleObjectForm*, TESFile*);
    void* componentVtable;
    void* destructibleData;
};

class TESFurniture : public TESBoundAnimObject, public TESFullName,
                     public BGSModelMaterialSwap, public BGSDestructibleObjectForm {
public:
    void LoadFurnitureData(TESFile*);
    char furnitureData[0xd8];
};

class BGSLocalizedString {
public:
    void LoadChunk(TESFile&);
    void* text;
};

class TESCondition {
public:
    void Load(TESFile*);
    void* head;
};

class TESTexture {
public:
    TESTexture();
    virtual ~TESTexture();
    static void LoadTextureChunk(TESTexture*, TESFile*);
    void* fileName;
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t, size_t);
        ~AutoScrapBuffer();
        void* pPtr;
    };
};

bool FUN_141b10f40(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int,
                   unsigned int, unsigned int);

// Vtables of IAllocatorFunctor and its heap-allocator implementation. src: PDB 1.10.155
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c4a948[];

// Heap allocator callback layout, including the base vtable restored at destruction.
struct HeapAllocatorCallback {
    const unsigned char* vftable;
    BSTArrayHeapAllocator* allocator;

    explicit HeapAllocatorCallback(BSTArrayHeapAllocator* allocator)
        : vftable(DAT_142c4a948), allocator(allocator) {}
    ~HeapAllocatorCallback() { vftable = DAT_142c496c8; }
};

template <class Item, class Allocator>
class BSTArray {
public:
    unsigned int Add();

    Item& operator[](unsigned int index) {
        return static_cast<Item*>(allocator.data)[index];
    }

    bool empty() const { return base.size == 0; }
    Item& back() { return (*this)[base.size - 1]; }

    void SetAllocSize(unsigned int count) {
        HeapAllocatorCallback functor(&allocator);
        FUN_141b10f40(&base, reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(functor),
                      allocator.capacity, count, sizeof(Item));
    }

    Allocator allocator;
    BSTArrayBase base;
};

class BGSTerminal : public TESFurniture {
public:
    bool FUN_140307650(TESFile*);

    class BodyTextItem {
    public:
        BGSLocalizedString ItemText;
        TESCondition Conditions;
    };

    class MenuItem {
    public:
        enum Flag {
            TMIFLAG_NONE = -1,
            TMIFLAG_SUBMENU = 2,
            TMIFLAG_TEXT,
            TMIFLAG_IMAGE,
            TMIFLAG_HOLOTAPE
        };

        void SetDisplayResult(BGSTerminal*);
        void SetDisplayResult(const TESTexture*);

        Flag GetResultType() const {
            if (ucFlags & (1 << TMIFLAG_SUBMENU))
                return TMIFLAG_SUBMENU;
            if (ucFlags & (1 << TMIFLAG_TEXT))
                return TMIFLAG_TEXT;
            if (ucFlags & (1 << TMIFLAG_IMAGE))
                return TMIFLAG_IMAGE;
            return ucFlags & (1 << TMIFLAG_HOLOTAPE) ? TMIFLAG_HOLOTAPE : TMIFLAG_NONE;
        }

        BGSLocalizedString ItemText;
        BGSLocalizedString ResponseText;
        void* unSelectionResult;
        TESCondition Conditions;
        uint16_t usID;
        uint8_t ucFlags;

    private:
        friend class BGSTerminal;
        void LoadDisplayResultString(TESFile&);
    };

    BSTArray<BodyTextItem, BSTArrayHeapAllocator> BodyTextItemA;
    BSTArray<MenuItem, BSTArrayHeapAllocator> MenuItemA;
    BGSLocalizedString HeaderTextOverride;
    BGSLocalizedString WelcomeText;
};

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct LoadTagScope {
    int previous;
    explicit LoadTagScope(int tag) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~LoadTagScope() { DAT_146a8c9c0 = previous; }
};

// BGSTerminal::Load. src: PC_PDB_2019 0x140307650
bool BGSTerminal::FUN_140307650(TESFile* apFile)
{
    float colorRemapping;
    struct __declspec(align(8)) ChunkValue {
        unsigned int value;
    } chunkValue;
    bool loadingMenuItem = false;
    LoadForm(apFile);
    SetInitialized(false);

    if (apFile->m_currentform.sFormVersion < 111) {
        unsigned int bodyCount = 0;
        unsigned int menuCount = 0;
        for (int chunk = apFile->GetTESChunk(); chunk; chunk = apFile->GetTESChunk()) {
            if (chunk == 'TXTB')
                ++bodyCount;
            else if (chunk == 'TXTI')
                ++menuCount;
            if (!apFile->NextChunk())
                break;
        }
        apFile->TESRewindChunk();
        BodyTextItemA.SetAllocSize(bodyCount);
        MenuItemA.SetAllocSize(menuCount);
    }

    for (int chunk = apFile->GetTESChunk(); chunk; chunk = apFile->GetTESChunk()) {
        switch (chunk) {
        case 'ADTC':
            if (loadingMenuItem) {
                if (!MenuItemA.empty())
                    MenuItemA.back().Conditions.Load(apFile);
            } else if (!BodyTextItemA.empty()) {
                BodyTextItemA.back().Conditions.Load(apFile);
            }
            break;
        case '0MAN':
            HeaderTextOverride.LoadChunk(*apFile);
            break;
        case 'DIDE': {
            LoadTagScope loadTag(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* editorID = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(editorID, apFile->m_actualChunkSize);
            SetFormEditorID(editorID);
            break;
        }
        case 'DAMV':
            LoadVMData(apFile);
            break;
        case 'DITI':
            if (!MenuItemA.empty())
                apFile->GetChunkData(&MenuItemA.back().usID, sizeof(uint16_t));
            break;
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'ETBO':
        case 'TLBO':
        case 'LMBO':
            if (BGSMod::Template::Items* objectTemplate = GetObjectTemplate())
                objectTemplate->Load(apFile);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANA':
            if (!MenuItemA.empty()) {
                apFile->GetChunkData(&MenuItemA.back().ucFlags, sizeof(uint8_t));
                if (MenuItemA.back().GetResultType() == MenuItem::TMIFLAG_NONE)
                    MenuItemA.back().ucFlags |= 1 << MenuItem::TMIFLAG_SUBMENU;
            }
            break;
        case 'MANU':
            if (!MenuItemA.empty())
                MenuItemA.back().LoadDisplayResultString(*apFile);
            break;
        case 'MANT':
            if (!MenuItemA.empty()) {
                chunkValue.value = 0;
                apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
                MenuItemA.back().SetDisplayResult(
                    reinterpret_cast<BGSTerminal*>(static_cast<uintptr_t>(chunkValue.value)));
            }
            break;
        case 'MANR':
            if (!MenuItemA.empty())
                MenuItemA.back().ResponseText.LoadChunk(*apFile);
            break;
        case 'MANV':
            if (!MenuItemA.empty()) {
                TESTexture displayImage;
                TESTexture::LoadTextureChunk(&displayImage, apFile);
                MenuItemA.back().SetDisplayResult(&displayImage);
            }
            break;
        case 'PCTS':
            LoadSoundTagComponent(apFile);
            break;
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        case 'CSED':
        case 'MANW':
            WelcomeText.LoadChunk(*apFile);
            break;
        case 'SDOM':
            chunkValue.value = 0;
            apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
            static_cast<BGSModelMaterialSwap*>(this)->pSwapForm =
                reinterpret_cast<BGSMaterialSwap*>(static_cast<uintptr_t>(chunkValue.value));
            break;
        case 'CDOM': {
            colorRemapping = 0.0f;
            apFile->GetChunkData(&colorRemapping, sizeof(colorRemapping));
            static_cast<BGSModelMaterialSwap*>(this)->fColorRemappingIndex = colorRemapping;
            break;
        }
        case 'CMAD':
        case 'DTSD':
        case 'TSED':
            BGSDestructibleObjectForm::LoadChunk(this, apFile);
            break;
        case 'DDOM':
        case 'DSOM':
        case 'LDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        case 'TXTB':
            loadingMenuItem = false;
            BodyTextItemA.Add();
            BodyTextItemA.back().ItemText.LoadChunk(*apFile);
            break;
        case 'ZISI':
            chunkValue.value = 0;
            apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
            MenuItemA.SetAllocSize(chunkValue.value);
            break;
        case 'ZISB':
            chunkValue.value = 0;
            apFile->GetChunkData(&chunkValue.value, sizeof(chunkValue.value));
            BodyTextItemA.SetAllocSize(chunkValue.value);
            break;
        case 'TXTI':
            loadingMenuItem = true;
            MenuItemA.Add();
            MenuItemA.back().ItemText.LoadChunk(*apFile);
            break;
        default:
            LoadFurnitureData(apFile);
            break;
        }

        if (!apFile->NextChunk())
            break;
    }
    return true;
}
}   // namespace f4m_140307650
