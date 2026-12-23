// src/f4staging/f4blk_1412c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x1412c4ab0
namespace f4m_1412c4ab0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412c4ab0HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class ScrapHeap;
class BGSKeyword;
class TBO_InstanceData;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1412c4ab0ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's heap string.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
class Unknown1412c4ab0String {
public:
    explicit Unknown1412c4ab0String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { FUN_140044040(apString, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set.  src: f4decomp_symbols.json 0x140044040
    bool FUN_140044040(const char* apString, size_t auiLength);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The button texts: a BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol>>.
class Unknown1412c4ab0StringArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::Add<const char*>.
    // src: f4decomp_symbols.json 0x140b74ec0
    uint32_t FUN_140b74ec0(const char* apString);

    void AddText(const char* apString)
    {
        Unknown1412c4ab0ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown1412c4ab0String));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1412c4ab0String* slot = static_cast<Unknown1412c4ab0String*>(pBuffer) + index;
            if (slot) {
                new (slot) Unknown1412c4ab0String(apString);
            }
        }
    }
};

// The handle-counted part of a reference: the count is the low ten bits.  src: PC_PDB_2019 BSHandleRefObject
class Unknown1412c4ab0HandleObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// The keyword interface of a reference.  src: PC_PDB_2019 IKeywordFormBase
class Unknown1412c4ab0KeywordForm {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

// src: f4decomp_symbols.json (ExtraDataList::GetInstanceData)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 TESObjectREFR, Actor (the members this function reads)
class Unknown1412c4ab0Form {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual bool Unk600(bool abArg);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412c4ab0HandleObject handleObject;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
};

// The reference: the form part, then its keyword interface at 0x50.
class TESObjectREFR : public Unknown1412c4ab0Form, public Unknown1412c4ab0KeywordForm {
public:
    const char* GetDisplayFullName();

    bool HasKeywordWithInstance(const BGSKeyword* apKeyword)
    {
        const TBO_InstanceData* pData = extraList->GetInstanceData();
        return HasKeyword(apKeyword, pData);
    }

    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    ExtraDataList* extraList;
};

namespace ActorUtils {
// src: f4decomp_symbols.json
bool IsRobot(const TESObjectREFR& arRef);
}

// NiPointer<Actor>.
class Unknown1412c4ab0ActorPtr {
public:
    Unknown1412c4ab0ActorPtr() : m_pObject(nullptr) {}
    Unknown1412c4ab0ActorPtr(const Unknown1412c4ab0ActorPtr& arPtr) : m_pObject(arPtr.m_pObject)
    {
        TESObjectREFR* pObject = arPtr.m_pObject;
        if (pObject) {
            pObject->handleObject.IncRefCount();
        }
        m_pObject = pObject;
    }
    ~Unknown1412c4ab0ActorPtr()
    {
        if (m_pObject) {
            m_pObject->handleObject.DecRefCount();
        }
    }

    Unknown1412c4ab0ActorPtr& operator=(const Unknown1412c4ab0ActorPtr& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            TESObjectREFR* pOld = m_pObject;
            if (arPtr.m_pObject) {
                arPtr.m_pObject->handleObject.IncRefCount();
            }
            m_pObject = arPtr.m_pObject;
            if (pOld) {
                pOld->handleObject.DecRefCount();
            }
        }
        return *this;
    }

    TESObjectREFR* operator->() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

// BSPointerHandle<Actor>.
struct Unknown1412c4ab0Handle {
    uint32_t iHandle;
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer.  src: f4decomp_symbols.json 0x140023870
bool FUN_140023870(const Unknown1412c4ab0Handle& arHandle, Unknown1412c4ab0ActorPtr& arPtr);

// The actor a handle refers to, if any.
inline Unknown1412c4ab0ActorPtr Unknown1412c4ab0GetActor(const Unknown1412c4ab0Handle& arHandle)
{
    Unknown1412c4ab0ActorPtr spActor;
    FUN_140023870(arHandle, spActor);
    return spActor;
}

// The game's process lists; the high actors' handles lie at 0x40.  src: PC_PDB_2019 (ProcessLists)
struct Unknown1412c4ab0ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown1412c4ab0Handle* highActorHandles;
    uint32_t highActorCapacity;
    uint32_t highActorPad;
    uint32_t highActorCount;
};

extern Unknown1412c4ab0ProcessLists* DAT_1458cee98;

// The keyword the bots to list must have.
extern BGSKeyword* DAT_1459dcb40;

// The base bot and cancel button texts.  src: f4decomp_symbols.json
extern SettingT<GameSettingCollection> sBaseBot;
extern SettingT<GameSettingCollection> sCancel;

// A BSTArray<NiPointer<Actor>>.
class Unknown1412c4ab0BotArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1412c4ab0ActorPtr& arBot)
    {
        Unknown1412c4ab0HeapFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1412c4ab0ActorPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1412c4ab0ActorPtr* slot = static_cast<Unknown1412c4ab0ActorPtr*>(data) + index;
            if (slot) {
                new (slot) Unknown1412c4ab0ActorPtr(arBot);
            }
        }
    }
};

namespace {
// src: PC_PDB_2019 `anonymous namespace'::RobotSelectionCallback
class RobotSelectionCallback {
public:
    virtual ~RobotSelectionCallback();

    void BuildBotList(Unknown1412c4ab0StringArray& ButtonA);

    uint64_t unk08;
    Unknown1412c4ab0BotArray Bots;
};
}

// Lists the robots among the high actors that carry the keyword, with a button for each, then the base bot and
// cancel buttons.
// src: PC_PDB_2019 0x1412c4ab0
void RobotSelectionCallback::BuildBotList(Unknown1412c4ab0StringArray& ButtonA)
{
    BGSKeyword* pKeyword = DAT_1459dcb40;
    Unknown1412c4ab0ActorPtr spActor;
    for (uint32_t i = 0; i < DAT_1458cee98->highActorCount; ++i) {
        spActor = Unknown1412c4ab0GetActor(DAT_1458cee98->highActorHandles[i]);
        if (spActor.m_pObject && !spActor->Unk600(false) && ActorUtils::IsRobot(*spActor.m_pObject) && pKeyword
            && spActor->HasKeywordWithInstance(pKeyword)) {
            Bots.Add(spActor);
            ButtonA.FUN_140b74ec0(spActor->GetDisplayFullName());
        }
    }
    ButtonA.AddText(sBaseBot.uValue.str);
    ButtonA.AddText(sCancel.uValue.str);
}




}   // namespace f4m_1412c4ab0
