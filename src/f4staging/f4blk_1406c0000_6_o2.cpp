// src/f4staging/f4blk_1406c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406c6cf0
#pragma push_macro("BSHandleRefObject_1406c6cf0")
namespace f4m_1406c6cf0 {
// addr: 0x1406c6cf0
// src: Fallout BGSProcedureActivateExecState::ActivationCompletionInfo::SaveGame (PC_PDB_2019 0x1406c6cf0)

#define BSHandleRefObject_1406c6cf0 BSHandleRefObject

class TESForm_1406c6cf0;
class BGSSaveGameBuffer_1406c6cf0;

class BSHandleRefObject_1406c6cf0
{
public:
    virtual ~BSHandleRefObject_1406c6cf0();
    volatile long uiRefCountAndHandle;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }
    virtual void DeleteThis();
};

class TESObjectREFR_1406c6cf0
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject_1406c6cf0 kHandleRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ab60(const uint32_t& handle, TESObjectREFR_1406c6cf0*& out) throw();
// BGSSaveGameBuffer::SaveFormID
void FUN_140d09aa0(BGSSaveGameBuffer_1406c6cf0* buffer, const TESForm_1406c6cf0* apForm, uint32_t auiFlags);
// BGSSaveGameBuffer::SaveDataEndian
void FUN_140d09eb0(BGSSaveGameBuffer_1406c6cf0* buffer, const void* apData, uint32_t auiSize, uint32_t auiCount, uint32_t auiFlags);

struct ObjectRefHandle_1406c6cf0
{
    uint32_t uiHandle;
};

struct SP_1406c6cf0 { TESObjectREFR_1406c6cf0* p; };
inline SP_1406c6cf0 GetSmartPointer_1406c6cf0(ObjectRefHandle_1406c6cf0 aHandle)
{
    SP_1406c6cf0 spResult;
    spResult.p = 0;
    FUN_14000ab60(aHandle.uiHandle, spResult.p);
    return spResult;
}

struct ActivationCompletionInfo_1406c6cf0
{
    ObjectRefHandle_1406c6cf0 hActor;
    ObjectRefHandle_1406c6cf0 hTarget;
    uint32_t eType;
    void Save_1406c6cf0(BGSSaveGameBuffer_1406c6cf0* apSaveGameBuffer);
};

void ActivationCompletionInfo_1406c6cf0::Save_1406c6cf0(BGSSaveGameBuffer_1406c6cf0* apSaveGameBuffer)
{
    SP_1406c6cf0 spActor = GetSmartPointer_1406c6cf0(hActor);
    FUN_140d09aa0(apSaveGameBuffer, (const TESForm_1406c6cf0*)spActor.p, 0);
    if (spActor.p)
        spActor.p->kHandleRef.DecRefCount();
    SP_1406c6cf0 spTarget = GetSmartPointer_1406c6cf0(hTarget);
    FUN_140d09aa0(apSaveGameBuffer, (const TESForm_1406c6cf0*)spTarget.p, 0);
    if (spTarget.p)
        spTarget.p->kHandleRef.DecRefCount();
    FUN_140d09eb0(apSaveGameBuffer, &eType, 4, 4, 0);
}
}   // namespace f4m_1406c6cf0
#pragma pop_macro("BSHandleRefObject_1406c6cf0")

// @f4 0x1406c6de0
namespace f4m_1406c6de0 {
extern "C" void FUN_140009f10(void* self, void* src);
extern "C" void FUN_140d06e20(void* self, void* src, uint32_t size, uint32_t count);

extern "C" void FUN_1406c6de0(void* self, void* writer)
{
    FUN_140009f10(writer, self);
    FUN_140009f10(writer, reinterpret_cast<uint8_t*>(self) + 4);
    FUN_140d06e20(writer, reinterpret_cast<uint8_t*>(self) + 8, 4, 4);
}
}   // namespace f4m_1406c6de0

// @f4 0x1406c6e40
namespace f4m_1406c6e40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c6e40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406c6e40

// @f4 0x1406c6e70
namespace f4m_1406c6e70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406c6e70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406c6e70

// @f4 0x1406c6e90
namespace f4m_1406c6e90 {
extern "C" int FUN_1403fb480(void* self, void* ptr);

extern "C" int FUN_1406c6e90(void* self, void* ptr, int count)
{
    int result;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xE0) == ptr) {
        result = 1;
    } else {
        result = FUN_1403fb480(self, ptr);
    }
    if (result < count) {
        count = result;
    }
    return count;
}
}   // namespace f4m_1406c6e90

// @f4 0x1406c6ed0
namespace f4m_1406c6ed0 {
class BGSKeyword;
class TBO_InstanceData;
class TESObjectREFR;

enum ENUM_FORM_ID : int
{
    kMISC = 0x1f,
    kNPC = 0x2d
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x1a - 0x08];
    unsigned char cFormType;

    ENUM_FORM_ID GetFormType() const
    {
        return static_cast<ENUM_FORM_ID>(cFormType);
    }
};

class TESBoundObject : public TESForm
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

struct OBJ_REFR
{
    unsigned char pad00[0x20];
    TESBoundObject* objectReference;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual91();
    virtual void UnknownVirtual92();
    virtual void UnknownVirtual93();
    virtual void UnknownVirtual94();
    virtual void UnknownVirtual95();
    virtual void UnknownVirtual96();
    virtual void UnknownVirtual97();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtual99();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void UnknownVirtual136();
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual139();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual141();
    virtual void UnknownVirtual142();
    virtual void UnknownVirtual143();
    virtual void UnknownVirtual144();
    virtual void UnknownVirtual145();
    virtual void UnknownVirtual146();
    virtual void UnknownVirtual147();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual149();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual151();
    virtual void UnknownVirtual152();
    virtual void UnknownVirtual153();
    virtual void UnknownVirtual154();
    virtual void UnknownVirtual155();
    virtual void UnknownVirtual156();
    virtual void UnknownVirtual157();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual159();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual161();
    virtual void UnknownVirtual162();
    virtual void UnknownVirtual163();
    virtual void UnknownVirtual164();
    virtual void UnknownVirtual165();
    virtual void UnknownVirtual166();
    virtual void UnknownVirtual167();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual169();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual171();
    virtual void UnknownVirtual172();
    virtual void UnknownVirtual173();
    virtual void UnknownVirtual174();
    virtual void UnknownVirtual175();
    virtual void UnknownVirtual176();
    virtual void UnknownVirtual177();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual179();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual181();
    virtual void UnknownVirtual182();
    virtual void UnknownVirtual183();
    virtual void UnknownVirtual184();
    virtual void UnknownVirtual185();
    virtual void UnknownVirtual186();
    virtual void UnknownVirtual187();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual189();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual191();
    virtual bool IsDead(bool abNotEssential) const;

    unsigned char pad08[0x50 - 0x08];
    IKeywordFormBase keywordForm; // IKeywordFormBase subobject at +0x50.
    unsigned char pad58[0xc0 - 0x58];
    OBJ_REFR data;
    unsigned char padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList; // Stored pointer of the extra-list smart pointer.

    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class Actor : public TESObjectREFR
{
};

extern BGSKeyword* DAT_1459d7190;
extern BGSKeyword* DAT_1459d7200;

namespace
{
// Whether sending Dogmeat to this target counts as a fetch: the object is a misc item, a dead actor or something a
// container can hold, exactly one is wanted, the dog has the fetch keyword and the target is not marked against it.
// src: PC_PDB_2019 0x1406c6ed0
bool IsDogmeatFetching(Actor& arActor, TESObjectREFR* apTarget, TESBoundObject* apActivateObject, int auiNumToActivate)
{
    bool bResult = false;
    if (apActivateObject)
    {
        const ENUM_FORM_ID formType = apActivateObject->GetFormType();
        if (formType == kMISC || (formType == kNPC && apTarget->IsDead(false)) || TESContainer::ContainerCanHoldType(formType))
        {
            const int count = apTarget->data.objectReference == apActivateObject
                ? 1 : static_cast<int>(apTarget->GetInventoryObjectCount(apActivateObject));
            const BGSKeyword* fetchKeyword = DAT_1459d7190;
            const BGSKeyword* noFetchKeyword = DAT_1459d7200;
            const BGSKeywordForm* targetKeywords = BGSKeywordForm::GetFormAsKeywordForm(apTarget->data.objectReference);
            if (count < auiNumToActivate)
                auiNumToActivate = count;
            if (auiNumToActivate == 1 && fetchKeyword)
            {
                const TBO_InstanceData* actorData = arActor.spExtraList->GetInstanceData();
                const IKeywordFormBase& actorKeywords = arActor.keywordForm;
                if (actorKeywords.HasKeyword(fetchKeyword, actorData))
                {
                    if (noFetchKeyword && targetKeywords)
                    {
                        const TBO_InstanceData* targetData = apTarget->spExtraList->GetInstanceData();
                        const IKeywordFormBase& targetKeywordForm = *targetKeywords;
                        if (!targetKeywordForm.HasKeyword(noFetchKeyword, targetData))
                            bResult = true;
                    }
                    else
                        bResult = true;
                }
            }
        }
    }
    return bResult;
}
}
}   // namespace f4m_1406c6ed0
