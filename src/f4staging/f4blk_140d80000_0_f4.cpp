// src/f4staging/f4blk_140d80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140d80050
namespace f4m_140d80050 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_ACTOR = 0x6d };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class TESForm;
class TESObjectREFR;
class TESBoundObject;

enum PTYPE { PTYPE_USE_WEAPON = 0x10 };
enum PACK_TARG_TYPE { PACK_TARG_TYPE_REF = 0, PACK_TARG_TYPE_OBJECT = 1 };

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR* apRef);

    uint8_t eLocType;
    uint32_t iRadius;
    void* pLocation;
    void* pExtra;
};

class PackageTarget
{
public:
    PackageTarget();
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(TESObjectREFR* apRef);
    void SetTargObject(TESForm* apObject);

    uint8_t eTargType;
    void* pTarget;
    int iValue;
};

class TESUseWeaponPackageData
{
public:
    void SetAttackTarget(PackageTarget* apTarget);

    char pad00[0x18];
    bool bAlwaysHit;
    bool bDoNoDamage;
    bool bCrouch;
    bool bHoldFire;
    uint16_t usVolleyShotsMin;
    uint16_t usVolleyShotsMax;
    uint16_t usNumAttacksMin;
    uint16_t usNumAttacksMax;
};

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void CopyAllFlags(TESPackage* apSource);
    void SetPackageLocation(const PackageLocation* apLoc);
    void SetPackageSecondLocation(PackageLocation* apLoc);
    void SetPackageTarget(PackageTarget* apTarget);
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();

    char pad00[0x20];
    uint32_t uiPackFlags;
    char pad24[0xc0 - 0x24];
    uint32_t uiInterruptFlags;
};

class AIProcess
{
public:
    void ComputeLastTimeProcessed();
};

class TESObjectREFR
{
public:
    virtual void Slot000();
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
    virtual void Slot097(bool abArg);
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
    virtual void Slot192();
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
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);
};

class Actor : public TESObjectREFR
{
public:
    void InitiateUseWeaponPackage(TESBoundObject* apWeap, TESObjectREFR* apLocRef, TESObjectREFR* apTargRef, int aiAttackTimes, TESObjectREFR* apTargetLocRef, bool abCrouch, bool abHoldFire, bool abAlwaysHit, bool abDoNoDamage);
    TESPackage* GetCurrentEditorPackage();

    char pad08[0x300 - 8];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d80050
void Actor::InitiateUseWeaponPackage(TESBoundObject* apWeap, TESObjectREFR* apLocRef, TESObjectREFR* apTargRef, int aiAttackTimes, TESObjectREFR* apTargetLocRef, bool abCrouch, bool abHoldFire, bool abAlwaysHit, bool abDoNoDamage)
{
    AutoMemContext context(MEM_CONTEXT_ACTOR);
    if (currentProcess)
    {
        TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_USE_WEAPON);
        pPackage->SetPackType(PTYPE_USE_WEAPON);
        pPackage->uiPackFlags |= 2;
        pPackage->uiInterruptFlags = 0x2a;
        PackageLocation loc;
        loc.SetLocReference(apLocRef);
        pPackage->SetPackageLocation(&loc);
        PackageTarget target;
        target.SetTargType(PACK_TARG_TYPE_OBJECT);
        target.SetTargObject((TESForm*)apWeap);
        pPackage->SetPackageTarget(&target);
        PackageTarget attackTarget;
        attackTarget.SetTargType(PACK_TARG_TYPE_REF);
        attackTarget.SetTargReference(apTargRef);
        TESPackage* pEditorPackage = GetCurrentEditorPackage();
        if (pEditorPackage)
            pPackage->CopyAllFlags(pEditorPackage);
        if (apTargetLocRef)
        {
            PackageLocation loc2;
            loc2.SetLocReference(apTargetLocRef);
            pPackage->SetPackageSecondLocation(&loc2);
        }
        TESUseWeaponPackageData* pData = pPackage->GetOrCreateUseWeaponPackageData();
        pData->bCrouch = abCrouch;
        pData->bHoldFire = abHoldFire;
        pData->usVolleyShotsMin = 1;
        pData->usVolleyShotsMax = 1;
        pData->bAlwaysHit = abAlwaysHit;
        pData->bDoNoDamage = abDoNoDamage;
        pData->SetAttackTarget(&attackTarget);
        pData->usNumAttacksMin = (uint16_t)aiAttackTimes;
        pData->usNumAttacksMax = (uint16_t)aiAttackTimes;
        currentProcess->ComputeLastTimeProcessed();
        PutCreatedPackage(pPackage, true, true, false);
    }
}
}   // namespace f4m_140d80050

// @f4 0x140d80360
namespace f4m_140d80360 {
class HandleManager;
class Actor;
class TESObjectCELL;
class TESFileArray;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A rotation;               // +00 name is a guess
    NiPoint3A position;               // +10 name is a guess
    TESBoundObject* pUnknown20;       // +20 the base object; real name unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450(), UnknownVirtual458();
    virtual void UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488();
    virtual void UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8();
    virtual void UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8();
    virtual void UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518();
    virtual void UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548();
    virtual void UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578();
    virtual void UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8();
    virtual void UnknownVirtual5B0(), UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8();
    virtual void UnknownVirtual5E0(), UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608();
    virtual void UnknownVirtual610(), UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

// Base form components of an actor base (only their sizes matter here).
class TESObject : public TESForm {};
class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};
class TESBoundAnimObject : public TESBoundObject {};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESActorBaseData : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESContainer : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class TESAIForm : public BaseFormComponent
{
public:
    unsigned int GetAggroRadius(unsigned int auiIndex) const;
};

class TESActorBase : public TESBoundAnimObject,
                     public TESActorBaseData,
                     public TESContainer,
                     public TESSpellList,
                     public TESAIForm
{
};

// The world locations a guard package watches.
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocation : public IAIWorldLocation {};

template <class T, class Base>
class BGSTypedItem : public Base {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>
{
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& arspRef, float afRadius);
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

class PackageLocation : public IAIWorldLocationHandle
{
public:
    PackageLocation();
    virtual ~PackageLocation();

    void SetLocReference(TESObjectREFR* apRef);

    char eLocType;                       // +08
    unsigned int iRad;                   // +0C
    unsigned int uiRefCollectionIndex;   // +10
    TESForm* pObject;                    // +18 (a union in the source)
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0   // name is a guess
};

class PackageTarget
{
public:
    PackageTarget();
    ~PackageTarget();

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
    void SetTargValue(int aiValue);

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

enum PTYPE
{
    PTYPE_GUARD = 14   // name is a guess
};

enum PACKAGE_PROCEDURE_TYPE
{
    PROCEDURE_GUARD = 39   // name is a guess
};

struct PACKAGE_DATA
{
    unsigned int uiFlags;       // name is a guess
    uint32_t uiUnknown04;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
};

struct PackageSchedule
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
};

struct PackageEventAction
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESPackageData;
class BGSIdleCollection;
class TESConditionItem;
class TESCombatStyle;
class TESQuest;

struct TESCondition { TESConditionItem* pHead; };   // member name inferred

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLoc);
    void SetPackageTarget(PackageTarget* apTarget);
    void CopyAllFlags(TESPackage* apSource);

    PACKAGE_DATA PackData;                    // +20
    TESPackageData* pPackData;                // +30
    PackageLocation* pPackLoc;                // +38
    PackageTarget* pPackTarg;                 // +40
    BGSIdleCollection* pIdleCollection;       // +48
    PackageSchedule packSched;                // +50
    TESCondition packConditions;              // +60
    TESCombatStyle* pCombatStyle;             // +68
    TESQuest* pOwnerQuest;                    // +70
    PackageEventAction OnBegin;               // +78
    PackageEventAction OnEnd;                 // +90
    PackageEventAction OnChange;              // +A8
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;   // +C0
    unsigned int uiRefCount;                  // +C4
};

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
};

class GuardActorPackageData : public ActorPackageData
{
public:
    void SetAreas(const IAIWorldLocation* apFirst, const IAIWorldLocation* apSecond, const IAIWorldLocation* apThird);
    void SetWarnedActor(BSPointerHandle<Actor> ahActor);
};

struct ActorPackage
{
    BSSpinLock PackageLock;    // +00
    TESPackage* pPackage;      // +08
    ActorPackageData* pData;   // +10
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;

class AIProcess
{
public:
    void ComputeLastTimeProcessed();
    ActorPackageData* GetRunOncePackageInstanceData();
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    void SetAggroRadiusStarted(bool abStarted);

    MiddleLowProcessData* pMiddleLow;     // +00
    MiddleHighProcessData* pMiddleHigh;   // +08
    HighProcessData* pHigh;               // +10
    ActorPackage CurrentPackage;          // +18
};

template <class T, class Owner>
class NiTFlags
{
public:
    T uFlags;   // name is a guess
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();
    uint64_t uiUnknown08;   // meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    // Placeholders for Actor virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728(), UnknownVirtual730(), UnknownVirtual738(), UnknownVirtual740(), UnknownVirtual748();
    virtual void UnknownVirtual750(), UnknownVirtual758(), UnknownVirtual760(), UnknownVirtual768(), UnknownVirtual770(), UnknownVirtual778();
    virtual void UnknownVirtual780(), UnknownVirtual788(), UnknownVirtual790(), UnknownVirtual798(), UnknownVirtual7A0(), UnknownVirtual7A8();
    virtual void UnknownVirtual7B0(), UnknownVirtual7B8(), UnknownVirtual7C0(), UnknownVirtual7C8();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abUnknown1, bool abUnknown2, bool abUnknown3);

    TESActorBase* GetActorBase() const { return static_cast<TESActorBase*>(data.pUnknown20); }
    bool ShouldRotateToTrack();
    bool RequestRotate(NiPoint3 aTarget, float afUnknown);
    void InitiateAggroRadiusGuardPackage(BSPointerHandle<Actor> ahActorToWarn);

    NiTFlags<unsigned int, Actor> m_uFlags;   // +2D0
    float fUpdateTargetTimer;                 // +2D4
    NiPoint3 EditorLocCoord;                  // +2D8
    NiPoint3 EditorLocRot;                    // +2E4
    TESForm* pEditorLocForm;                  // +2F0
    BGSLocation* pEditorLocation;             // +2F8
    AIProcess* pCurrentProcess;               // +300
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const float DAT_142c9bdc0;   // FLT_MIN (1.17549435e-38) in the image; real name unknown

// src: PC_PDB_2019 0x140d80360
// Gives the actor a guard package around its own position and warns the given actor off.
void Actor::InitiateAggroRadiusGuardPackage(BSPointerHandle<Actor> ahActorToWarn)
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(109), false, 0, 0);
    BSPointerHandle<TESObjectREFR> ahThis = GetHandle();

    TESPackage* package = TESPackage::CreatePackage(PTYPE_GUARD);
    package->SetPackType(PTYPE_GUARD);
    package->PackData.uiFlags &= ~6;

    PackageLocation loc;
    loc.SetLocReference(this);
    package->SetPackageLocation(&loc);

    PackageTarget target;
    package->SetPackageTarget(&target);
    package->ePROCEDURE_TYPE = PROCEDURE_GUARD;
    package->pPackTarg->SetTargType(PACK_TARG_REFERENCE);
    package->pPackTarg->SetTargReference(ahThis);

    if (pCurrentProcess->CurrentPackage.pPackage)
        package->CopyAllFlags(pCurrentProcess->CurrentPackage.pPackage);

    PackageTarget* packageTarget = package->pPackTarg;
    packageTarget->SetTargValue(GetActorBase()->GetAggroRadius(1));
    pCurrentProcess->ComputeLastTimeProcessed();
    PutCreatedPackage(package, true, true, false);

    GuardActorPackageData* guardData = static_cast<GuardActorPackageData*>(pCurrentProcess->GetRunOncePackageInstanceData());
    if (guardData)
    {
        // Three nested areas around this actor, one per aggro radius.
        TESActorBase* actorBase = GetActorBase();
        const BGSAIWorldLocationRefRadius* innerArea = BGSAIWorldLocationRefRadius::Allocate(this, (float)actorBase->GetAggroRadius(0));
        const BGSAIWorldLocationRefRadius* middleArea = BGSAIWorldLocationRefRadius::Allocate(this, (float)actorBase->GetAggroRadius(1));
        const BGSAIWorldLocationRefRadius* outerArea = BGSAIWorldLocationRefRadius::Allocate(this, (float)actorBase->GetAggroRadius(2));
        guardData->SetAreas(innerArea, middleArea, outerArea);
        guardData->SetWarnedActor(ahActorToWarn);

        NiPointer<Actor> spwarn;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActorToWarn, spwarn);
        pCurrentProcess->SetActionHeadTrackTarget(this, spwarn);
        if (ShouldRotateToTrack())
            m_uFlags.uFlags |= 0x400000;
        else
            m_uFlags.uFlags &= ~0x400000;
        const NiPoint3& warnPosition = spwarn->data.position;
        RequestRotate(warnPosition, DAT_142c9bdc0);
    }

    pCurrentProcess->SetAggroRadiusStarted(false);
}
}   // namespace f4m_140d80360

// @f4 0x140d806e0
namespace f4m_140d806e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_AI = 0x6d };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

struct HandleTarget
{
    void* vtable;
    uint32_t uiRefCountAndIndex;
};

struct HandleTableEntry
{
    uint32_t uiState;
    HandleTarget* pObject;
};

extern HandleTableEntry DAT_1438cd030[];

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& aRhs) : Handle(aRhs) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESForm;
class TESNPC;
class TESPackage;
class Actor;

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad008[0x18];
    BSHandleRefObject handleRefObject;
    char pad030[0xb0];
    TESForm* pObjectReference;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->handleRefObject.uiRefCount);
    }
    NiPointer(NiPointer&& aRhs) : m_pObject(aRhs.m_pObject) { aRhs.m_pObject = 0; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

// Looks up the reference a handle names and returns it as an owning smart pointer.
inline NiPointer<TESObjectREFR> GetRefSmartPointer(BSPointerHandle<TESObjectREFR>& ahHandle)
{
    TESObjectREFR* pRef = 0;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *reinterpret_cast<NiPointer<TESObjectREFR>*>(&pRef));
    NiPointer<TESObjectREFR> result;
    result.m_pObject = pRef;
    return result;
}

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    TESObjectREFR* pRef = 0;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *reinterpret_cast<NiPointer<TESObjectREFR>*>(&pRef));
    NiPointer<TESObjectREFR> result;
    result.m_pObject = pRef;
    return result;
}

inline bool IsHandleValid(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    uint32_t uiIndex = ahHandle.uiHandle & 0x1fffff;
    const HandleTableEntry& entry = DAT_1438cd030[uiIndex];
    if ((entry.uiState & 0x04000000) && ((ahHandle.uiHandle ^ entry.uiState) & 0x03e00000) == 0)
        return (entry.pObject->uiRefCountAndIndex >> 11) == uiIndex;
    return false;
}

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void Unk02() const;
    virtual void Unk03() const;
    virtual void Unk04() const;
    virtual void Unk05() const;
    virtual void Unk06() const;
    virtual void Unk07() const;
    virtual TESForm* GetLocationObject() const;
    virtual void Unk09() const;
    virtual void Unk0A() const;
    virtual float GetLocationRadius() const;
    virtual void Unk0C() const;
    virtual void Unk0D() const;
    virtual void Unk0E() const;
    virtual void Unk0F() const;
    virtual void Unk10() const;
    virtual void Unk11() const;
    virtual BSPointerHandle<TESObjectREFR> GetLocationRefHandle() const;
};

enum PTYPE { PTYPE_GUARD_WARN = 0xe, PTYPE_ALARM = 0x12 };
enum PACK_TARG_TYPE { PACK_TARG_REFERENCE = 0 };
enum PACK_INTERRUPT_TARGET { PACK_INTERRUPT_TARGET_TARGET = 2, PACK_INTERRUPT_TARGET_ACTOR = 3 };
enum PACK_INTERRUPT_LOCATION { PACK_INTERRUPT_LOCATION_TARGET = 2, PACK_INTERRUPT_LOCATION_ACTOR = 3 };

class PackageTarget {
public:
    PackageTarget();
    ~PackageTarget();

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
    void SetTargValue(int aiValue);

    uint8_t eTargType;
    uint64_t uTarget;
    int iValue;
};

class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();

    void SetRadius(uint32_t auiRadius);
    void SetLocReference(TESObjectREFR* apRef);
    void FUN_1407268b0(TESForm* apObject);
    void SetLocObject(TESForm* apObject) { FUN_1407268b0(apObject); }

    char pad008[0x18];
};

class BGSPackageDataList {
public:
    void RemapInterruptData(PACK_INTERRUPT_TARGET aeTarget, PACK_INTERRUPT_LOCATION aeLocation, BSPointerHandle<TESObjectREFR> ahRef);
};

class TESPackageData {
public:
    void* vtable;
    BGSPackageDataList DataList;
};

class TESPackage {
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void CopyAllFlags(TESPackage* apOther);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLocation);
    void SetPackageTarget(PackageTarget* apTarget);
    void InitializeChosenPackage(Actor* apActor);

    char pad000[0x20];
    uint32_t uiPackFlags;
    uint8_t ePackType;
    char pad025[0x1b];
    PackageTarget* pPackTarg;
    char pad048[0x78];
    int iProcedureType;
};

class TESNPC {
public:
    TESPackage* ComputeGuardWarnOverrideInteruptPackage(Actor* apActor);
};

class GuardActorPackageData {
public:
    void SetWarnedActor(BSPointerHandle<Actor> ahActor);
    void SetAreas(const IAIWorldLocation* apWarnOnly, const IAIWorldLocation* apWarnAndAttack, const IAIWorldLocation* apImmediateAttack);
    void SetSuspiciousOf(PackageTarget* apTarget);
    void SetWarnFromLoc(const IAIWorldLocation* apLocation);

    void* vtable;
    int iState;
    char pad00c[0x34];
    bool bInitialized;
};

class ActorPackage {
public:
    void* pLock;
    TESPackage* pPackage;
    TESPackageData* pData;
};

class AIProcess {
public:
    void ComputeLastTimeProcessed();
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
    void SetCurrentPackage(TESPackage* apPackage, Actor* apActor);
    ActorPackage* GetActorPackageThatIsRunning();

    char pad000[0x18];
    ActorPackage CurrentPackage;
};

class Actor : public TESObjectREFR {
public:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);

    void EndInterruptPackage(bool abAllowEnd);
    void InitiateImmediateWarningGuardPackage(BSPointerHandle<Actor> ahActorToWarn, const IAIWorldLocation* apWarnAndAttackLocation, BSPointerHandle<TESObjectREFR> ahOptionalTargetRef, PackageTarget* apSuspiciousOf, const IAIWorldLocation* apWarnFromLocation, const IAIWorldLocation* apWarnOnlyLocation, const IAIWorldLocation* apImmediateAttackLocation);

    char pad0e8[0x218];
    AIProcess* pCurrentProcess;
};

void Actor::InitiateImmediateWarningGuardPackage(BSPointerHandle<Actor> ahActorToWarn, const IAIWorldLocation* apWarnAndAttackLocation, BSPointerHandle<TESObjectREFR> ahOptionalTargetRef, PackageTarget* apSuspiciousOf, const IAIWorldLocation* apWarnFromLocation, const IAIWorldLocation* apWarnOnlyLocation, const IAIWorldLocation* apImmediateAttackLocation)
{
    AutoMemContext context(MEM_CONTEXT_AI, false, 0, 0);
    TESNPC* pNPC = (TESNPC*)pObjectReference;
    TESPackage* pOverride;
    if (pNPC && (pOverride = pNPC->ComputeGuardWarnOverrideInteruptPackage(this)) != 0) {
        EndInterruptPackage(false);
        pOverride->InitializeChosenPackage(this);
        pCurrentProcess->SetCurrentPackage(pOverride, this);
        if (pOverride->ePackType == PTYPE_ALARM && pCurrentProcess->CurrentPackage.pData) {
            BGSPackageDataList& list = pCurrentProcess->CurrentPackage.pData->DataList;
            list.RemapInterruptData(PACK_INTERRUPT_TARGET_ACTOR, PACK_INTERRUPT_LOCATION_ACTOR, ahActorToWarn);
            NiPointer<TESObjectREFR> sptarget = GetRefSmartPointer(ahOptionalTargetRef);
            list.RemapInterruptData(PACK_INTERRUPT_TARGET_TARGET, PACK_INTERRUPT_LOCATION_TARGET, sptarget ? ahOptionalTargetRef : GetHandle());
        }
        return;
    }

    TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_GUARD_WARN);
    pPackage->SetPackType(PTYPE_GUARD_WARN);
    pPackage->uiPackFlags &= ~6;
    BSPointerHandle<TESObjectREFR> hTarget = IsHandleValid(ahOptionalTargetRef) ? ahOptionalTargetRef : GetHandle();
    PackageTarget target;
    pPackage->SetPackageTarget(&target);
    pPackage->iProcedureType = 0x27;
    target.SetTargType(PACK_TARG_REFERENCE);
    target.SetTargReference(hTarget);
    if (pCurrentProcess->CurrentPackage.pPackage)
        pPackage->CopyAllFlags(pCurrentProcess->CurrentPackage.pPackage);

    PackageLocation loc;
    if (apWarnAndAttackLocation) {
        NiPointer<TESObjectREFR> splocRef = GetRefSmartPointer(apWarnAndAttackLocation->GetLocationRefHandle());
        if (splocRef)
            loc.SetLocReference(splocRef);
        else
            loc.SetLocObject(apWarnAndAttackLocation->GetLocationObject());
        loc.SetRadius((uint32_t)apWarnAndAttackLocation->GetLocationRadius());
        PackageTarget* pPackTarg = pPackage->pPackTarg;
        pPackTarg->SetTargValue((uint32_t)apWarnAndAttackLocation->GetLocationRadius());
    } else {
        loc.SetLocReference(this);
    }
    pPackage->SetPackageLocation(&loc);
    pCurrentProcess->ComputeLastTimeProcessed();
    PutCreatedPackage(pPackage, true, true, false);

    ActorPackage* pRunning = pCurrentProcess->GetActorPackageThatIsRunning();
    if (pRunning && pRunning->pPackage && pRunning->pPackage->ePackType == PTYPE_GUARD_WARN) {
        GuardActorPackageData* pData = (GuardActorPackageData*)pRunning->pData;
        pData->iState = 1;
        pData->SetWarnedActor(ahActorToWarn);
        pCurrentProcess->SetTarget(this, hTarget);
        const IAIWorldLocation* pWarnOnly = 0;
        if (apWarnOnlyLocation)
            pWarnOnly = apWarnOnlyLocation->Clone();
        const IAIWorldLocation* pWarnAndAttack = 0;
        if (apWarnAndAttackLocation)
            pWarnAndAttack = apWarnAndAttackLocation->Clone();
        const IAIWorldLocation* pImmediateAttack = 0;
        if (apImmediateAttackLocation)
            pImmediateAttack = apImmediateAttackLocation->Clone();
        pData->SetAreas(pWarnOnly, pWarnAndAttack, pImmediateAttack);
        pData->SetSuspiciousOf(apSuspiciousOf);
        pData->SetWarnFromLoc(apWarnFromLocation ? apWarnFromLocation : apWarnAndAttackLocation);
        pData->bInitialized = true;
    } else {
        EndInterruptPackage(false);
    }
}
}   // namespace f4m_140d806e0

// @f4 0x140d80b30
namespace f4m_140d80b30 {
extern __declspec(thread) int DAT_146a8c9c0;

void* FUN_140717660(int packType);
void FUN_140718190(void* package, int packType);
void FUN_1407186e0(void* package, void* location);
void FUN_14071c830(void* package, void* unused);
void FUN_1407264f0(void* location);
void FUN_1407265f0(void* location);
void FUN_140726850(void* location, void* actor);
void* FUN_140dadfb0(void* actor);
void FUN_140f1f820(void* mover);

struct TESPackage {
    char pad[0x20];
    unsigned int iPackFlags;  // src: PDB 1.10.155
};

struct ActorVTable {
    char pad[0x7d0];
    void (*PutCreatedPackage)(void* actor, void* package, bool, bool, bool);  // src: PDB 1.10.155
};

struct ActionScope {
    int previous;
    ActionScope(int value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ActionScope() { DAT_146a8c9c0 = previous; }
};

struct Actor {
    void InitiateSurfacePackage();  // src: PDB 1.10.155
};

void Actor::InitiateSurfacePackage()
{
    ActionScope outer(0x6d);
    void* package = FUN_140717660(0x1d);
    FUN_140718190(package, 0x1d);
    ((TESPackage*)package)->iPackFlags |= 6;
    char loc[0x20];
    FUN_1407264f0(loc);
    FUN_140726850(loc, this);
    FUN_1407186e0(package, loc);
    FUN_14071c830(package, nullptr);
    ((ActorVTable*)*(void**)this)->PutCreatedPackage(this, package, true, true, false);
    {
        ActionScope inner(0x4a);
        void* mover = FUN_140dadfb0(this);
        FUN_140f1f820(mover);
    }
    FUN_1407265f0(loc);
}
}   // namespace f4m_140d80b30

// @f4 0x140d80c20
namespace f4m_140d80c20 {
class Actor;
class TESObjectREFR;

enum MEM_CONTEXT { kActorPackageMemory = 0x6d };

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int)
    {
        previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

enum PACK_TARG_TYPE { kReferenceTarget = 0 };
class PackageTarget {
public:
    PackageTarget();
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);

private:
    char targetData[0x18];
};

class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR*);

private:
    char locationData[0x20];
};

enum PTYPE { kAvoid = 0x1f };
class TESPackage {
public:
    enum { kMustReachLocation = 2, kMustComplete = 4 };
    static TESPackage* CreatePackage(PTYPE);
    void SetPackageLocation(const PackageLocation*);
    void SetPackageTarget(PackageTarget*);
    void CalculateProcedureType(TESObjectREFR*);
    void CopyAllFlags(TESPackage*);

    char formFields[0x20];
    uint32_t packFlags;
    char beforeTarget[0x40 - 0x24];
    PackageTarget* target;
};

struct ActorPackage {
    char beforePackage[8];
    TESPackage* pPackage;
};

class AIProcess {
public:
    bool IsRunningRunOnce() const;
    void SetAvoidWaitTimer(float);

    char beforeCurrentPackage[0x18];
    ActorPackage CurrentPackage;
};

class TESObjectREFR {
public:
    void FUN_1403f4c10(bool);

protected:
    struct VTable {
        void* beforeSetPackage[0x7d0 / sizeof(void*)];
        void (*PutCreatedPackage)(Actor*, TESPackage*, bool, bool, bool);
        void* beforeIsInCombat[3];
        bool (*IsInCombat)(const Actor*);
    };
    const VTable* vtable;
};

class Actor : public TESObjectREFR {
public:
    bool InitiateAvoidPackage(TESObjectREFR*, float);
    void StopMoving(float);

private:
    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d80c20
bool Actor::InitiateAvoidPackage(TESObjectREFR* obstacle, float waitTime)
{
    bool initiated = false;
    AutoMemContext context(kActorPackageMemory, false, __FILE__, __LINE__);
    const bool canAvoid = pCurrentProcess && !pCurrentProcess->IsRunningRunOnce() && !vtable->IsInCombat(this);
    if (canAvoid) {
        StopMoving(1.0f);
        TESPackage* package = TESPackage::CreatePackage(kAvoid);
        package->packFlags |= TESPackage::kMustReachLocation | TESPackage::kMustComplete;
        PackageLocation location;
        location.SetLocReference(this);
        package->SetPackageLocation(&location);
        PackageTarget target;
        package->SetPackageTarget(&target);
        package->target->SetTargType(kReferenceTarget);
        package->target->SetTargReference(obstacle);
        obstacle->FUN_1403f4c10(true);
        package->CalculateProcedureType(nullptr);
        if (TESPackage* currentPackage = pCurrentProcess->CurrentPackage.pPackage)
            package->CopyAllFlags(currentPackage);
        pCurrentProcess->SetAvoidWaitTimer(waitTime);
        vtable->PutCreatedPackage(this, package, true, true, false);
        initiated = true;
    }
    return initiated;
}
}   // namespace f4m_140d80c20

// @f4 0x140d80dc0
namespace f4m_140d80dc0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_ACTOR = 0x6d };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class TESObjectREFR;
class Actor;
class BGSDialogueBranch;
class TESTopic;
class TESTopicInfo;
class BGSKeyword;
class TESIdleForm;

enum PTYPE { PTYPE_BUMP_REACTION = 0x20 };
enum DIALOGUE_TYPE { DIALOGUE_TYPE_MISC = 7 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_BUMP = 0x6c };
enum PACK_TARG_TYPE { PACK_TARG_REFERENCE = 0 };
enum DEFAULT_OBJECT { DEFAULT_OBJECT_BUMP_IDLE = 0x51 };
enum PLAYER_ACTION { PLAYER_ACTION_NONE = 0 };

class PackageTarget
{
public:
    PackageTarget() { FUN_140729200(); }
    ~PackageTarget();

    void FUN_140729200();
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(TESObjectREFR* apRef);

    uint8_t eTargType;
    uint64_t uTarget;
    int iValue;
};

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();

    void SetLocReference(TESObjectREFR* apRef);

    char pad008[0x18];
};

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void CalculateProcedureType(TESObjectREFR* apTarget);
    void CopyAllFlags(TESPackage* apSource);
    void SetPackageLocation(const PackageLocation* apLocation);
    void SetPackageTarget(PackageTarget* apTarget);

    char pad00[0x20];
    uint32_t uiPackFlags;
    uint8_t cPackageType;
    char pad25[0x40 - 0x25];
    PackageTarget* pPackTarg;
};

class AIProcess
{
public:
    TESPackage* FUN_140e72bb0() const;
    void FUN_140e448d0();
    void FUN_140e44900();
    void ClearBumpTimer() { FUN_140e44900(); }
    void SetPickNewIdle(bool abPick);
    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT aeIdle, TESIdleForm* apIdle, bool abForce, TESObjectREFR* apTarget);
    bool ProcessGreet(Actor* apSpeaker, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abComplete, bool abCheckTopics, bool abForce);
    void SetPlayerActionReactionType(PLAYER_ACTION aeAction);

    char pad00[0x20];
    TESPackage* pCurrentPackage;
};

class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

extern BGSStoryTeller* DAT_1458d0778;

class IMovementState
{
public:
    virtual void Unk00();
    virtual float GetSpeed() const;
};

class MovementControllerNPC
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementState* QueryInterface(const void* apID);
};

extern char DAT_146594b18;
extern const float DAT_142c4b1b8;
extern const float DAT_142c48d60;

class TESObjectREFR
{
public:
    virtual void Slot000();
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
    virtual void Slot097(bool abArg);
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
    virtual void Slot192();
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
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);
};

class Actor : public TESObjectREFR
{
public:
    void InitiateBumpReactionPackage(TESObjectREFR* apRef, bool abBigBump, bool abWorkBench);
    bool GetGhost() const;
    void StopMoving(float afDelta);
    bool IsMovingFast() const
    {
        if (spMovementController) {
            IMovementState* pState = spMovementController->QueryInterface(&DAT_146594b18);
            if (pState)
                return pState->GetSpeed() >= DAT_142c4b1b8;
        }
        return false;
    }

    char pad08[0x300 - 8];
    AIProcess* pCurrentProcess;
    char pad308[0x318 - 0x308];
    MovementControllerNPC* spMovementController;
};

// src: PC_PDB_2019 0x140d80dc0
void Actor::InitiateBumpReactionPackage(TESObjectREFR* apRef, bool abBigBump, bool abWorkBench)
{
    AutoMemContext context(MEM_CONTEXT_ACTOR);
    if (!GetGhost() && pCurrentProcess) {
        TESPackage* pRunOnce = pCurrentProcess->FUN_140e72bb0();
        if (!pRunOnce || pRunOnce->cPackageType != PTYPE_BUMP_REACTION) {
            if (IsMovingFast())
                pCurrentProcess->FUN_140e448d0();
            else
                pCurrentProcess->ClearBumpTimer();
            StopMoving(DAT_142c48d60);
            TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_BUMP_REACTION);
            pPackage->uiPackFlags |= 6;
            PackageLocation loc;
            loc.SetLocReference(this);
            pPackage->SetPackageLocation(&loc);
            PackageTarget target;
            pPackage->SetPackageTarget(&target);
            pPackage->pPackTarg->SetTargType(PACK_TARG_REFERENCE);
            pPackage->pPackTarg->SetTargReference(apRef);
            pPackage->CalculateProcedureType(0);
            if (pCurrentProcess->pCurrentPackage)
                pPackage->CopyAllFlags(pCurrentProcess->pCurrentPackage);
            PutCreatedPackage(pPackage, !abWorkBench, true, false);
            if (abBigBump) {
                StopMoving(DAT_142c48d60);
                pCurrentProcess->SetPickNewIdle(true);
                pCurrentProcess->SetupSpecialIdle(*this, DEFAULT_OBJECT_BUMP_IDLE, 0, true, 0);
            }
            if (!abWorkBench && DAT_1458d0778->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_BUMP, this, apRef, 0, 0, 0)) {
                Slot097(false);
                pCurrentProcess->ProcessGreet(this, DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_BUMP, apRef, 0, false, false, false, false);
            }
            pCurrentProcess->SetPlayerActionReactionType(PLAYER_ACTION_NONE);
        }
    }
}
}   // namespace f4m_140d80dc0
