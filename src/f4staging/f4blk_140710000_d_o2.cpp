// src/f4staging/f4blk_140710000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14071d430
namespace f4m_14071d430 {
// The escort package's value at +0x10 of its data, or 256 for a package of another type (type 2 is escort).
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    uint32_t unknown010;   // 10
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    uint32_t FUN_14071d430() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

uint32_t TESPackage::FUN_14071d430() const
{
    if (data.packType != 2)
        return 256;
    return static_cast<TESEscortPackageData*>(packData)->unknown010;
}
}   // namespace f4m_14071d430

// @f4 0x14071d450
namespace f4m_14071d450 {
class TESBoundObject;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual void vf1e();
    virtual void vf1f();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2a();
    virtual void vf2b();
    virtual void vf2c();
    virtual void vf2d();
    // src: reasoned name (slot 46, whether the form is a bound object)
    virtual bool IsBoundObject();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm
{
public:

    virtual void vfa02f();
    virtual void vfa030();
    virtual void vfa031();
    virtual void vfa032();
    virtual void vfa033();
    virtual void vfa034();
    virtual void vfa035();
    virtual void vfa036();
    virtual void vfa037();
    virtual void vfa038();
    virtual void vfa039();
    virtual void vfa03a();
    virtual void vfa03b();
    virtual void vfa03c();
    virtual void vfa03d();
    virtual void vfa03e();
    virtual void vfa03f();
    virtual void vfa040();
    virtual void vfa041();
    virtual void vfa042();
    virtual void vfa043();
    virtual void vfa044();
    virtual void vfa045();
    virtual void vfa046();
    virtual void vfa047();
    virtual void vfa048();
    virtual void vfa049();
    virtual void vfa04a();
    virtual void vfa04b();
    virtual void vfa04c();
    virtual void vfa04d();
    virtual void vfa04e();
    virtual void vfa04f();
    virtual void vfa050();
    virtual void vfa051();
    virtual void vfa052();
    virtual void vfa053();
    virtual void vfa054();
    virtual void vfa055();
    virtual void vfa056();
    virtual void vfa057();
    virtual void vfa058();
    virtual void vfa059();
    virtual void vfa05a();
    virtual void vfa05b();
    virtual void vfa05c();
    virtual void vfa05d();
    virtual void vfa05e();
    virtual void vfa05f();
    virtual void vfa060();
    virtual void vfa061();
    virtual void vfa062();
    virtual void vfa063();
    virtual void vfa064();
    virtual void vfa065();
    virtual void vfa066();
    virtual void vfa067();
    virtual void vfa068();
    virtual void vfa069();
    virtual void vfa06a();
    virtual void vfa06b();
    virtual void vfa06c();
    virtual void vfa06d();
    virtual void vfa06e();
    virtual void vfa06f();
    virtual void vfa070();
    virtual void vfa071();
    virtual void vfa072();
    virtual void vfa073();
    virtual void vfa074();
    virtual void vfa075();
    virtual void vfa076();
    virtual void vfa077();
    virtual void vfa078();
    virtual void vfa079();
    virtual void vfa07a();
    virtual void vfa07b();
    virtual void vfa07c();
    virtual void vfa07d();
    virtual void vfa07e();
    virtual void vfa07f();
    virtual void vfa080();
    virtual void vfa081();
    virtual void vfa082();
    virtual void vfa083();
    virtual void vfa084();
    virtual void vfa085();
    virtual void vfa086();
    virtual void vfa087();
    virtual void vfa088();
    virtual void vfa089();
    virtual void vfa08a();
    virtual void vfa08b();
    virtual void vfa08c();
    virtual void vfa08d();
    virtual void vfa08e();
    virtual void vfa08f();
    virtual void vfa090();
    virtual void vfa091();
    virtual void vfa092();
    virtual void vfa093();
    virtual void vfa094();
    virtual void vfa095();
    virtual void vfa096();
    virtual void vfa097();
    virtual void vfa098();
    virtual void vfa099();
    virtual void vfa09a();
    virtual void vfa09b();
    virtual void vfa09c();
    virtual void vfa09d();
    virtual void vfa09e();
    virtual void vfa09f();
    virtual void vfa0a0();
    virtual void vfa0a1();
    virtual void vfa0a2();
    virtual void vfa0a3();
    virtual void vfa0a4();
    virtual void vfa0a5();
    virtual void vfa0a6();
    virtual void vfa0a7();
    virtual void vfa0a8();
    virtual void vfa0a9();
    virtual void vfa0aa();
    virtual void vfa0ab();
    virtual void vfa0ac();
    virtual void vfa0ad();
    virtual void vfa0ae();
    virtual void vfa0af();
    virtual void vfa0b0();
    virtual void vfa0b1();
    virtual void vfa0b2();
    virtual void vfa0b3();
    virtual void vfa0b4();
    virtual void vfa0b5();
    virtual void vfa0b6();
    virtual void vfa0b7();
    virtual void vfa0b8();
    virtual void vfa0b9();
    virtual void vfa0ba();
    virtual void vfa0bb();
    virtual void vfa0bc();
    virtual void vfa0bd();
    virtual void vfa0be();
    virtual void vfa0bf();
    // src: reasoned name (slot 192, whether the actor is dead)
    virtual bool IsDead(bool abNotEssential);

    bool GetIsOfType(TESBoundObject* apObject);
};

class TESPackage;

class Actor : public TESObjectREFR
{
public:
    TESPackage* GetCurrentPackage() const;
    bool HasFollower(Actor* apFollower);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: reasoned name (the escort reference search passes this through aiEnumData)
struct EscortReferenceSearch
{
    TESBoundObject* pObject;    // 00
    Actor* pEscorter;           // 08
    bool bCheckFollowers;       // 10
};

// src: reasoned name (the reference the escort search found)
extern TESObjectREFR* DAT_145a05b90;

class TESPackage : public TESForm
{
public:
    static bool EvaluateEscortReference(TESObjectREFR* apRef, __int64 aiEnumData);

    PACKAGE_DATA PackData;              // 20
};

// src: PC_PDB_2019 0x14071d450
bool TESPackage::EvaluateEscortReference(TESObjectREFR* apRef, __int64 aiEnumData)
{
    EscortReferenceSearch* search = (EscortReferenceSearch*)aiEnumData;
    if (!search)
        return false;
    TESBoundObject* object = search->pObject;
    const bool checkFollowers = search->bCheckFollowers;
    Actor* escorter = search->pEscorter;
    if (object->IsBoundObject() && apRef->GetIsOfType(object) && !apRef->IsDeleted()) {
        Actor* actor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
        if (actor) {
            if (actor == escorter || actor->IsDead(true))
                return false;
            if (checkFollowers) {
                TESPackage* package = actor->GetCurrentPackage();
                if (package && package->PackData.cPackType == 1)
                    return false;
                if (escorter->HasFollower(actor))
                    return false;
            }
        }
        DAT_145a05b90 = apRef;
        return true;
    }
    return false;
}
}   // namespace f4m_14071d450

// @f4 0x14071d5b0
namespace f4m_14071d5b0 {
struct PackageSchedule
{
    signed char month;       // 0x00: 0 is any
    signed char dayOfWeek;   // 0x01: -1 is any
    signed char date;        // 0x02
    signed char hour;        // 0x03: -1 is any
};

class TESPackage : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48;
    PackageSchedule schedule;   // 0x50
};

// src: reasoned name (sorts the array of TESPackage pointers in AIProcess::UpdateMissedPackages)
// Orders the packages by the start in their schedule; a package that starts at any time goes last.
int ComparePackageSchedules(TESPackage* left, TESPackage* right)
{
    int result = 0;
    if (left && right) {
        if ((left->schedule.month == 0 && right->schedule.month == 0) || left->schedule.month == right->schedule.month) {
            if ((left->schedule.date == 0 && right->schedule.date == -1) || left->schedule.date == right->schedule.date) {
                if ((left->schedule.dayOfWeek == -1 && right->schedule.dayOfWeek == -1) || left->schedule.dayOfWeek == right->schedule.dayOfWeek) {
                    if (!((left->schedule.hour == -1 && right->schedule.hour == -1) || left->schedule.hour == right->schedule.hour))
                        result = (left->schedule.hour != -1 && (right->schedule.hour == -1 || left->schedule.hour < right->schedule.hour)) ? -1 : 1;
                } else {
                    result = (left->schedule.dayOfWeek != -1 && (right->schedule.dayOfWeek == -1 || left->schedule.dayOfWeek < right->schedule.dayOfWeek)) ? -1 : 1;
                }
            } else {
                result = (left->schedule.date != -1 && (right->schedule.date == -1 || left->schedule.date < right->schedule.date)) ? -1 : 1;
            }
        } else {
            result = (left->schedule.month != 0 && (right->schedule.month == 0 || left->schedule.month < right->schedule.month)) ? -1 : 1;
        }
    }
    return result;
}
}   // namespace f4m_14071d5b0

// @f4 0x14071d660
namespace f4m_14071d660 {
struct Object
{
    uint8_t unknown000[0xc0];
    int32_t unknown0c0;
};

bool FUN_14071d660(const Object* object)
{
    int64_t index = object->unknown0c0;
    return (uint32_t)index <= 0x31 &&
           (0x340000100003cULL & (1ULL << index)) != 0;
}
}   // namespace f4m_14071d660

// @f4 0x14071d690
namespace f4m_14071d690 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    uint8_t GetFormType() const { return cFormType; }

    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

class Actor : public TESObjectREFR
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: symbol map (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;

public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    // src: reasoned name (PackageTarget::GetTargObject, out of line)
    TESForm* FUN_140729530() const;
};

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    bool IsTargetAnActor(Actor* apActor);

    uint8_t pad20[0x40 - 0x20];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x14071d690
bool TESPackage::IsTargetAnActor(Actor* apActor)
{
    bool result = false;
    PackageTarget* target = pPackTarg;
    if (!target)
        return false;
    switch (target->GetTargType()) {
        case 3:
            if (apActor->GetLinkedRef(0)) {
                TESObjectREFR* linked = apActor->GetLinkedRef(0);
                result = (linked->GetFormType() == 0x41 ? static_cast<Actor*>(linked) : 0) != 0;
            }
            break;
        case 2:
            target->GetTargObjectType();
        case 6:
            result = true;
            break;
        case 1:
            if (target->FUN_140729530()->GetFormType() == 0x2d)
                result = true;
            break;
        case 0: {
            NiPointer<TESObjectREFR> sptarg = GetRefFromHandle(target->GetTargReference());
            TESObjectREFR* ref = sptarg.m_pObject;
            if (ref) {
                if ((ref->GetFormType() == 0x41 ? static_cast<Actor*>(ref) : 0) != 0)
                    result = true;
                ref->DecRefHandle();
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14071d690

// @f4 0x14071d7f0
namespace f4m_14071d7f0 {
// src: PC_PDB_2019 (DAYS_OF_THE_WEEK)
enum DAYS_OF_THE_WEEK
{
    DAY_SUNDAY = 0,
    DAY_MONDAY = 1,
    DAY_TUESDAY = 2,
    DAY_WEDNESDAY = 3,
    DAY_THURSDAY = 4,
    DAY_FRIDAY = 5,
    DAY_SATURDAY = 6
};

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    DAYS_OF_THE_WEEK GetDayOfTheWeek() const;
};

// src: symbol map (Calendar::pinstanceS)
extern Calendar* DAT_1458d0ac0;

// src: reasoned name (the package schedule's day field values)
enum PACKAGE_SCHEDULE_DAY
{
    SCHED_SUNDAY = 0,
    SCHED_MONDAY = 1,
    SCHED_TUESDAY = 2,
    SCHED_WEDNESDAY = 3,
    SCHED_THURSDAY = 4,
    SCHED_FRIDAY = 5,
    SCHED_SATURDAY = 6,
    SCHED_WEEKDAYS = 7,
    SCHED_WEEKENDS = 8,
    SCHED_MWF = 9,
    SCHED_TT = 10
};

// src: PC_PDB_2019 (PACK_SCHED_DATA)
struct PACK_SCHED_DATA
{
    char cMonth;        // 00
    char cDayOfWeek;    // 01
    char cDate;         // 02
    char cTime;         // 03
    char cMinute;       // 04
    uint8_t pad05[3];
    int32_t iDuration;  // 08
    uint8_t pad0c[4];
};

// src: PC_PDB_2019 (PackageSchedule)
class PackageSchedule
{
public:
    PACK_SCHED_DATA SchedData;  // 00
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESPackage : public TESForm
{
public:
    bool IsitDayofTheWeek(bool bTestPreviousDay);

    uint8_t pad20[0x50 - 0x20];
    PackageSchedule packSched;  // 50
};

// src: PC_PDB_2019 0x14071d7f0
bool TESPackage::IsitDayofTheWeek(bool bTestPreviousDay)
{
    char cDay = (char)DAT_1458d0ac0->GetDayOfTheWeek();
    if (bTestPreviousDay) {
        --cDay;
        if (cDay < 0)
            cDay = DAY_SATURDAY;
    }
    bool bResult = false;
    switch (packSched.SchedData.cDayOfWeek) {
        case SCHED_SUNDAY:
            if (cDay == DAY_SUNDAY)
                bResult = true;
            break;
        case SCHED_MONDAY:
            if (cDay == DAY_MONDAY)
                bResult = true;
            break;
        case SCHED_TUESDAY:
            if (cDay == DAY_TUESDAY)
                bResult = true;
            break;
        case SCHED_WEDNESDAY:
            if (cDay == DAY_WEDNESDAY)
                bResult = true;
            break;
        case SCHED_THURSDAY:
            if (cDay == DAY_THURSDAY)
                bResult = true;
            break;
        case SCHED_FRIDAY:
            if (cDay == DAY_FRIDAY)
                bResult = true;
            break;
        case SCHED_SATURDAY:
            if (cDay == DAY_SATURDAY)
                bResult = true;
            break;
        case SCHED_WEEKDAYS:
            bResult = true;
            if (cDay == DAY_SUNDAY || cDay == DAY_SATURDAY)
                bResult = false;
            break;
        case SCHED_WEEKENDS:
            if (cDay == DAY_SUNDAY || cDay == DAY_SATURDAY)
                bResult = true;
            break;
        case SCHED_MWF:
            if (cDay == DAY_MONDAY || cDay == DAY_WEDNESDAY || cDay == DAY_FRIDAY)
                bResult = true;
            break;
        case SCHED_TT:
            if (cDay == DAY_TUESDAY || cDay == DAY_THURSDAY)
                bResult = true;
            break;
    }
    return bResult;
}
}   // namespace f4m_14071d7f0

// @f4 0x14071d990
namespace f4m_14071d990 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;   // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t formID);
};

// src: symbol map (TESDataHandler::pinstanceS)
extern TESDataHandler* DAT_1458cf080;


// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value)
    {
        if (sizeof(T) > 8) {
            SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
        } else {
            const T copy = value;
            const uint32_t size = m_size + sizeof(T);
            if (size > m_capacity)
                ExpandBuffer(size);
            *(T*)(m_buffer + m_size) = copy;
            m_size = size;
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    // src: reasoned name (slot 4, writes the data to the save)
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071d990
void TESPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (!DAT_1458cf080->IsFormIDCreated(iFormID))
        return;
    apSaveGameBuffer->SaveDataEndian(&PackData, 12, 1, 0);
    char csavedDataFlags = 0;
    if (pPackLoc)
        csavedDataFlags = 1;
    if (pPackTarg)
        csavedDataFlags |= 2;
    if (pPackData)
        csavedDataFlags |= 4;
    apSaveGameBuffer->Write(csavedDataFlags);
    if (pPackLoc)
        pPackLoc->SaveGame(apSaveGameBuffer);
    if (pPackTarg)
        pPackTarg->SaveGame(apSaveGameBuffer);
    if (pPackData)
        pPackData->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&ePROCEDURE_TYPE, 4, 4, 0);
}
}   // namespace f4m_14071d990

// @f4 0x14071dab0
namespace f4m_14071dab0 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void FUN_141b0f450(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}


class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;   // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t formID);
};

// src: symbol map (TESDataHandler::pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    bool GetChangeFlag30() const { return (uiChangeFlags >> 30) & 1; }

    uint8_t pad08[0x40 - 0x08];
    uint32_t uiChangeFlags;     // 40
    uint8_t pad44[0x50 - 0x44];
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* FUN_1407264f0();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: symbol map (PackageTarget::PackageTarget); out of line
    PackageTarget* FUN_140729200();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    // src: reasoned name (slot 5, reads the data from the save)
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071dab0
void TESPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!DAT_1458cf080->IsFormIDCreated(iFormID)) {
        if (apLoadGameBuffer->uiChangeFlags & 0x80000000)
            PackData.iPackFlags |= 0x8000;
        if (apLoadGameBuffer->GetChangeFlag30())
            PackData.iPackFlags |= 0x10000;
    } else {
        apLoadGameBuffer->LoadDataEndian(&PackData, 12, 1);
        char csavedDataFlags = 0;
        apLoadGameBuffer->LoadDataEndian(&csavedDataFlags, 1, 1);
        if (csavedDataFlags & 1) {
            void* memory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
            pPackLoc = memory ? static_cast<PackageLocation*>(memory)->FUN_1407264f0() : 0;
            pPackLoc->LoadGame(apLoadGameBuffer);
        }
        if (csavedDataFlags & 2) {
            void* memory = GetMemoryManager().Allocate(sizeof(PackageTarget), 0, false);
            pPackTarg = memory ? static_cast<PackageTarget*>(memory)->FUN_140729200() : 0;
            pPackTarg->LoadGame(apLoadGameBuffer);
        }
        if (csavedDataFlags & 4)
            pPackData->LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&ePROCEDURE_TYPE, 4, 4);
    }
}
}   // namespace f4m_14071dab0

// @f4 0x14071dc40
namespace f4m_14071dc40 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x8];
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x44];
	unsigned int u44;
};

extern unsigned __int64 DAT_1458cf080;
unsigned char FUN_14011b060(unsigned __int64, unsigned int);

void FUN_14071dc40(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_14011b060(DAT_1458cf080, apThis->u14);
	if (!(unsigned char)r0)
	{
	if ((apArg1->u44 & 0x80000000))
	{
	apThis->u20 = apThis->u20 & 0xffff7fff;
	}
	unsigned int v0 = apArg1->u44 >> 0x1e;
	if (((unsigned char)(v0) & 1))
	{
	apThis->u20 = apThis->u20 & 0xfffeffff;
	}
	}
}
}   // namespace f4m_14071dc40

// @f4 0x14071dfa0
namespace f4m_14071dfa0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void RemoveFollower(BSPointerHandle<Actor> ahFollower);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);

    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetIdleTarget)
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;
    void ChangePackage(Actor* apActor, TESPackage* apPackage);
    void SetPackageDoneOnce(bool abDone);
};

class Actor : public TESObjectREFR
{
public:
    TESPackage* GetCurrentPackage() const;
    BSPointerHandle<Actor> GetActorHandle();

    uint8_t pad108[0x300 - 0x108];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    FUN_14000ac90(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    void CalculateProcedureType(TESObjectREFR* apRef);
    void InitializeChosenPackage(Actor* apActor);

    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0xc0 - 0x30];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071dfa0
void TESPackage::InitializeChosenPackage(Actor* apActor)
{
    TESPackage* pCurrent;
    NiPointer<TESObjectREFR> spref;
    TESObjectREFR* ref;
    Actor* pLeader;
    ExtraDataList* pList;
    if (ePROCEDURE_TYPE == (uint32_t)-1)
        CalculateProcedureType(apActor->GetLinkedRef(0));
    if (apActor) {
        pCurrent = apActor->GetCurrentPackage();
        if (pCurrent && pCurrent != this) {
            if (pCurrent->PackData.cPackType == 1) {
                spref = GetRefFromHandle(apActor->pCurrentProcess->FUN_140e2a230());
                ref = spref.m_pObject;
                if (ref) {
                    pLeader = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
                    if (pLeader) {
                        pList = pLeader->pExtraList;
                        pList->RemoveFollower(apActor->GetActorHandle());
                    }
                    ref->DecRefHandle();
                }
            }
            apActor->pCurrentProcess->ChangePackage(apActor, pCurrent);
            apActor->pCurrentProcess->SetPackageDoneOnce(false);
        }
    }
}
}   // namespace f4m_14071dfa0
