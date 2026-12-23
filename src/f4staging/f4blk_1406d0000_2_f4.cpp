// src/f4staging/f4blk_1406d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406d2bb0
namespace f4m_1406d2bb0 {
// src: PC_PDB_2019 0x1406d2bb0

class TESFaction;
class BGSKeyword;
class TBO_InstanceData;
class Actor;
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

extern "C" BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool QueryActorState(bool abFlag) const;  // vtable offset 0x600, name unknown
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual void Slot199();
    virtual void Slot200();
    virtual void Slot201();
    virtual void Slot202();
    virtual void Slot203();
    virtual void Slot204();
    virtual void Slot205();
    virtual void Slot206();
    virtual void Slot207();
    virtual void Slot208();
    virtual void Slot209();
    virtual void Slot210();
    virtual void Slot211();
    virtual void Slot212();
    virtual void Slot213();
    virtual void Slot214();
    virtual void Slot215();
    virtual void Slot216();
    virtual void Slot217();
    virtual void Slot218();
    virtual void Slot219();
    virtual void Slot220();
    virtual void Slot221();
    virtual void Slot222();
    virtual void Slot223();
    virtual void Slot224();
    virtual void Slot225();
    virtual void Slot226();
    virtual void Slot227();
    virtual void Slot228();
    virtual void Slot229();
    virtual void Slot230();
    virtual void Slot231();
    virtual void Slot232();
    virtual void Slot233();
    virtual void Slot234();
    virtual void Slot235();
    virtual void Slot236();
    virtual void Slot237();
    virtual void Slot238();
    virtual void Slot239();
    virtual void Slot240();
    virtual void Slot241();
    virtual void Slot242();
    virtual void Slot243();
    virtual void Slot244();
    virtual void Slot245();
    virtual void Slot246();
    virtual void Slot247();
    virtual void Slot248();
    virtual void Slot249();
    virtual void Slot250();
    virtual void Slot251();
    virtual void Slot252();
    virtual void Slot253();
    virtual void Slot254();
    virtual void Slot255();
    virtual void Slot256();
    virtual void Slot257();
    virtual void Slot258();
    virtual void Slot259();
    virtual void Slot260();
    virtual void Slot261();
    virtual void Slot262();
    virtual void Slot263();
    virtual void Slot264();
    virtual void Slot265();
    virtual bool IsInFaction(const TESFaction* apFaction) const;
    char pad08[0x12];
    uint8_t cFormType;
    char pad1b[0x5];
};

class TESBoundObject : public TESForm {};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

enum { ACHR_ID = 0x41 };

class TESObjectREFR : public TESForm
{
public:
    char pad20[0x8];
    uint32_t uiRefCount;
    char pad2c[0x50 - 0x2C];
    IKeywordFormBase KeywordBase;

    bool IsFurniture() const;
    uint32_t GetFirstFreeMarkerIndex(const Actor* apActor, bool abFlag);
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abFlag1, bool abFlag2) const;
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
    Actor* AsActor() { return cFormType == ACHR_ID ? reinterpret_cast<Actor*>(this) : 0; }
};

class Actor : public TESObjectREFR {};

// TESObjectREFR::HasContainer
void* FUN_1404011f0(TESObjectREFR* apRef);
// TESObjectREFR::GetOwnerAsFaction
TESFaction* FUN_14047ed80(TESObjectREFR* apRef);

enum PACK_TARG_TYPE {
    PACK_TARG_SPECIFIC_OBJECT = 1,
    PACK_TARG_OBJECT_TYPE = 2,
    PACK_TARG_KEYWORD = 7
};
enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_NONE = 0 };

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};
// PackageTarget::GetTargKeyword
BGSKeyword* FUN_140729600(const PackageTarget& arTarget);
// PackageTarget specific-object getter
TESForm* FUN_140729530(const PackageTarget& arTarget);

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
};

class ObjectListItem
{
public:
    ObjectListItem();
    virtual ~ObjectListItem();
    void* pad08;
    BSPointerHandle<TESObjectREFR> hRef;
    TESBoundObject* pObj;
    int iCount;
    int eLocation;
    float fDistance;
};

class BGSPackageDataObjectList
{
public:
    void SortedInsert(ObjectListItem& arItem);
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle
BSPointerHandle<TESObjectREFR> FUN_14000a8a0(TESObjectREFR* apRef);

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3FF) == 0) {
        return DAT_1438cce04;
    }
    return FUN_14000a8a0(apRef);
}

class ValidateAndAddToObjectListFunctor
{
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObj, bool abWorn);

    const Actor& rActor;
    TESObjectREFR* pCandidateRef;
    PackageTarget& rPackTarget;
    BGSPackageDataObjectList& rObjectList;
    bool bStopAfterFirstFind;
};

bool ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectList(TESBoundObject* apObj, bool abWorn)
{
    bool bValid = false;
    switch (rPackTarget.GetTargType()) {
    case PACK_TARG_SPECIFIC_OBJECT:
        if (FUN_140729530(rPackTarget) == apObj) {
            bValid = true;
        }
        break;
    case PACK_TARG_OBJECT_TYPE: {
        PACKAGE_OBJECT_TYPE eType = rPackTarget.GetTargObjectType();
        if (eType == PACKAGE_OBJECT_NONE || TESPackage::FormMatchesPackageObjectType(apObj, eType)) {
            bValid = true;
        }
        break;
    }
    case PACK_TARG_KEYWORD: {
        BGSKeyword* pKeyword = FUN_140729600(rPackTarget);
        if (pKeyword && pCandidateRef->KeywordBase.HasKeyword(pKeyword, 0)) {
            bValid = true;
        } else {
            bValid = false;
        }
        break;
    }
    default:
        bValid = false;
        break;
    }

    if (pCandidateRef->IsFurniture() && pCandidateRef->GetFirstFreeMarkerIndex(&rActor, false) == (uint32_t)-1) {
        bValid = false;
    } else if (bValid && pCandidateRef) {
        ObjectListItem item;
        item.pObj = apObj;
        item.hRef = MakeRefHandle(pCandidateRef);
        item.fDistance = rActor.GetDistanceFromReference(pCandidateRef, false, false);
        if (FUN_1404011f0(pCandidateRef)) {
            item.eLocation = 2;
            item.iCount = pCandidateRef->GetInventoryObjectCount(item.pObj);
        } else {
            item.eLocation = 1;
            item.iCount = 1;
        }
        if (pCandidateRef == &rActor) {
            item.eLocation = 0;
            item.fDistance = 0.0f;
        } else if (pCandidateRef->AsActor()) {
            if (pCandidateRef->QueryActorState(false)) {
                item.eLocation = 2;
            } else {
                item.eLocation = abWorn ? 5 : 4;
            }
        } else if (TESFaction* pFaction = FUN_14047ed80(pCandidateRef)) {
            if (abWorn) {
                item.eLocation = 5;
            } else {
                item.eLocation = rActor.IsInFaction(pFaction) ? 2 : 4;
            }
        }
        rObjectList.SortedInsert(item);
    }
    return bValid;
}
}   // namespace f4m_1406d2bb0
