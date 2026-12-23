// src/f4staging/f4blk_140710000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14071dca0
namespace f4m_14071dca0 {
class HandleManager;
class BGSKeyword;
class TESObjectCELL;
class TESPackage;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool IsInRunOnceDayPackageList(TESPackage* apPackage);   // src: PC_PDB_2019 0x14008be50
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);   // src: PC_PDB_2019 0x140481000

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a block of 0x30 bytes: a 16-byte rotation, a 16-byte
    // position, the base object and 8 more bytes)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>, the last one written as the pointer it holds)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (owns the reference a handle lookup adds and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the list of package location types in the editor)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
};

// src: PC_PDB_2019 (PackageTarget; GetTargReference is a private member, so TESPackage is named a friend)
class PackageTarget
{
    friend class TESPackage;

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const;   // src: PC_PDB_2019 0x14072a210
};

// src: PC_PDB_2019 (CALENDAR_MONTH, the type Calendar::GetMonth answers with)
// src: reasoned name (the enumerators: the function below takes the month before month 1 to be month 12)
enum CALENDAR_MONTH
{
    CALENDAR_MONTH_FIRST = 1,
    CALENDAR_MONTH_LAST = 12
};

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    CALENDAR_MONTH GetMonth() const;    // src: PC_PDB_2019 0x140d1daa0
    // src: reasoned name (0x140d1dac0 answers the day of the month: it reads the calendar member between the
    // ones GetMonth and GetHour read, and its answer is compared with the date of a package schedule)
    char FUN_140d1dac0() const;
    // src: PC_PDB_2019 0x140d1dae0 (Calendar::GetHour, a name not bound to its address yet)
    float FUN_140d1dae0() const;
};

// src: PC_PDB_2019 0x1458d0ac0 (pinstanceS, the pointer to the game's calendar)
extern Calendar* DAT_1458d0ac0;

// src: PC_PDB_2019 0x1401ce7c0 (Date::GetDaysBeforeMonth, a name not bound to its address yet)
uint16_t FUN_1401ce7c0(int aiMonth);

// src: PC_PDB_2019 0x14071ec30
bool TestHour(float afStartTime, int aiDuration, float afHour);

// src: PC_PDB_2019 (ConditionCheckParams)
// src: reasoned name (the members: the constructor takes the reference the conditions run on and the reference
// they are aimed at, and the function below stores the second one at 08; its stack frame keeps 0x70 bytes for
// the object)
struct ConditionCheckParams
{
    // src: PC_PDB_2019 0x14072a770
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);

    TESObjectREFR* pActionRef;  // 00
    TESObjectREFR* pTargetRef;  // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;   // src: PC_PDB_2019 0x14072afe0

    void* pHead;                // 00  first condition of the list
};

// src: PC_PDB_2019 (PackageSchedule)
// src: modding-community layout (the members)
class PackageSchedule
{
public:
    float GetPackageStartTime();    // src: PC_PDB_2019 0x140728f00

    // src: reasoned name (plain readers of the members below)
    // Q14: GetMonth answers with the calendar's month type, not with the member's own type. Answering with a
    // char, the month is widened for the comparison with the calendar's month after the calendar is asked
    // instead of before.
    CALENDAR_MONTH GetMonth() const { return (CALENDAR_MONTH)cMonth; }
    char GetDayOfWeek() const { return cDayOfWeek; }
    char GetDate() const { return cDate; }
    char GetHour() const { return cHour; }
    int GetDuration() const { return iDuration; }

    char cMonth;                // 00
    char cDayOfWeek;            // 01
    char cDate;                 // 02
    char cHour;                 // 03
    char cMinute;               // 04
    int iDuration;              // 08  in minutes
};

// src: modding-community facts (the values of the package types the function below tells apart; the names are
// reasoned)
enum PACKAGE_TYPE
{
    PACKAGE_TYPE_TRAVEL = 6,
    PACKAGE_TYPE_SANDBOX = 12,
    PACKAGE_TYPE_PATROL = 13,
    PACKAGE_TYPE_PACKAGE = 18,
    PACKAGE_TYPE_PACKAGE_TEMPLATE = 19
};

// src: modding-community facts (bit 10 of the package flags is the once per day flag of the editor; the names are
// reasoned)
enum PACKAGE_FLAG
{
    PACKAGE_FLAG_ONCE_PER_DAY = 0x400,
    PACKAGE_FLAG_BIT15 = 0x8000
};

// src: PC_PDB_2019 (PACKAGE_DATA)
// src: modding-community layout (the members)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;                // 00
    char cPackType;                     // 04
    char cInterruptOverrideType;        // 05
    char cPreferredSpeed;               // 06
    uint16_t iInterruptFlags;           // 08
    uint16_t iPackageSpecificFlags;     // 0a
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESCustomPackageData: TESPackageData at 0)
// src: reasoned name (the members: the function below reads a package at 30 and runs its conditions)
class TESCustomPackageData : public TESPackageData
{
public:
    uint64_t unk08;                 // 08
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    TESPackage* pTemplateParent;    // 30
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0)
class TESPackage : public TESForm
{
public:
    bool QualifyAsCurrentPackage(Actor* apActor);
    bool IsitDayofTheWeek(bool abYesterday);   // src: PC_PDB_2019 0x14071d7f0

    // src: reasoned name (bit 6 of the package specific flags: the function below ties a sandbox package with
    // this bit set to the actor's linked reference)
    bool GetSandboxLinkedRefFlag() const { return (PackData.iPackageSpecificFlags & 0x40) != 0; }

    // src: PC_PDB_2019 (the members)
    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    void* pIdleCollection;              // 48  BGSIdleCollection
    PackageSchedule packSched;          // 50
    TESCondition packConditions;        // 60
};

// src: PC_PDB_2019 0x14071dca0
bool TESPackage::QualifyAsCurrentPackage(Actor* apActor)
{
    bool bQualify = false;

    // A travel or patrol package whose location is near the linked reference is tied to the actor's linked
    // reference, and so is a sandbox package that has bit 6 of its package specific flags set or such a location.
    // Q14: the linked reference is asked for in each of the three places. Asked for once behind the switch, or
    // in two places with the two sandbox tests joined into one condition, the same instructions come out with
    // the actor and the date flag in other saved registers.
    bool bUsesLinkedRef = false;
    TESObjectREFR* pLinkedRef = 0;
    switch (PackData.cPackType) {
    case PACKAGE_TYPE_TRAVEL:
    case PACKAGE_TYPE_PATROL:
        if (pPackLoc->GetLocType() == PACK_LOC_NEAR_LINKED_REFERENCE) {
            bUsesLinkedRef = true;
            pLinkedRef = apActor->GetLinkedRef(0);
        }
        break;
    case PACKAGE_TYPE_SANDBOX:
        if (GetSandboxLinkedRefFlag()) {
            bUsesLinkedRef = true;
            pLinkedRef = apActor->GetLinkedRef(0);
        } else if (pPackLoc && pPackLoc->GetLocType() == PACK_LOC_NEAR_LINKED_REFERENCE) {
            bUsesLinkedRef = true;
            pLinkedRef = apActor->GetLinkedRef(0);
        }
        break;
    }

    // The schedule and the conditions are looked at when a linked reference the package is tied to exists and
    // neither flag bit 15 nor the once per day flag is set, or when it is a once per day package that is not in
    // the actor's list of once per day packages already run.
    if (((!bUsesLinkedRef || pLinkedRef) && !(PackData.iPackFlags & PACKAGE_FLAG_BIT15) &&
         !(PackData.iPackFlags & PACKAGE_FLAG_ONCE_PER_DAY)) ||
        ((PackData.iPackFlags & PACKAGE_FLAG_ONCE_PER_DAY) &&
         !apActor->spExtraList->IsInRunOnceDayPackageList(this))) {
        // Q14: the day flag is declared before the month flag. With the month flag declared first the three
        // flags are cleared in another order.
        bool bDayYesterday = false;
        bool bMonthYesterday = false;
        bool bDateYesterday = false;

        // When the start time plus the duration (minutes, turned into hours) lies beyond 24, the package runs
        // past midnight. Then note whether the day of the week fitted yesterday, whether the scheduled month is
        // the month before the calendar's (the last month when that falls below the first), and whether the
        // scheduled date is the day before the calendar's (the value Date::GetDaysBeforeMonth gives for that
        // month when it falls below 1).
        if (packSched.GetPackageStartTime() + (float)packSched.GetDuration() / 60.0f > 24.0f) {
            bDayYesterday = IsitDayofTheWeek(true);
            int iMonth = DAT_1458d0ac0->GetMonth() - 1;
            if (iMonth < CALENDAR_MONTH_FIRST)
                iMonth = CALENDAR_MONTH_LAST;
            if (packSched.GetMonth() == iMonth)
                bMonthYesterday = true;
            int iDate = DAT_1458d0ac0->FUN_140d1dac0() - 1;
            if (iDate < 1)
                iDate = FUN_1401ce7c0(iMonth);
            if (packSched.GetDate() == iDate)
                bDateYesterday = true;
        }

        // The schedule fits when its month, its date and its day of the week each are unset (0 for the month and
        // the date, -1 for the day of the week), fit the calendar now or were noted above, and its hour is unset
        // (-1) or TestHour accepts the start time, the duration and the calendar's hour.
        if ((!packSched.GetMonth() || packSched.GetMonth() == DAT_1458d0ac0->GetMonth() || bMonthYesterday) &&
            (!packSched.GetDate() || packSched.GetDate() == DAT_1458d0ac0->FUN_140d1dac0() || bDateYesterday) &&
            (packSched.GetDayOfWeek() == -1 || IsitDayofTheWeek(false) || bDayYesterday) &&
            (packSched.GetHour() == -1 ||
             TestHour(packSched.GetPackageStartTime(), packSched.GetDuration(), DAT_1458d0ac0->FUN_140d1dae0()))) {
            // The conditions of the package run on the actor; the reference of the package target, when there
            // is a target, is what they are aimed at. The looked-up reference is dropped again at once.
            ConditionCheckParams paramdata(apActor, 0, this);
            if (pPackTarg) {
                BSScopedHandleRef<TESObjectREFR> sptempref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                    pPackTarg->GetTargReference(), sptempref);
                paramdata.pTargetRef = sptempref;
            }
            if (packConditions.IsTrue(paramdata)) {
                bQualify = true;
                // A package of the package or package template type whose data names a template package must
                // pass the conditions of that package as well.
                if (PackData.cPackType == PACKAGE_TYPE_PACKAGE ||
                    PackData.cPackType == PACKAGE_TYPE_PACKAGE_TEMPLATE) {
                    TESCustomPackageData* pCustomData = static_cast<TESCustomPackageData*>(pPackData);
                    if (pCustomData && pCustomData->pTemplateParent) {
                        if (!pCustomData->pTemplateParent->packConditions.IsTrue(paramdata))
                            bQualify = false;
                    }
                }
            }
        }
    }
    return bQualify;
}
}   // namespace f4m_14071dca0
