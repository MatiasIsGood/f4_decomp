// src/f4staging/f4blk_1406a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406a2040
namespace f4m_1406a2040 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406a2040(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406a2040

// @f4 0x1406a2060
namespace f4m_1406a2060 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406a2060(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a2060

// @f4 0x1406a2100
namespace f4m_1406a2100 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a2100(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2100

// @f4 0x1406a2150
namespace f4m_1406a2150 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406a2150(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a2150

// @f4 0x1406a21a0
namespace f4m_1406a21a0 {
template <class T>
class BSTArrayIterator // src: PC_PDB_2019 0x140343d10
{
public:
    template <class Array>
    BSTArrayIterator(const Array& array, uint32_t index) : item(nullptr)
    {
        if (array.size)
            item = static_cast<T*>(array.data) + index;
    }
    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item; // src: reasoned name for the element being visited
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase // src: PC_PDB_2019 0x1400a3b90
{
public:
    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(*this, 0);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(*this, size);
    }
};

class TESFile;

// src: PC_PDB_2019 0x1406a21a0
struct TESFileContainer
{
    BSTArray<TESFile*>* array; // src: reasoned name for the source file array
};

class BaseFormComponent // src: RTTI
{
public:
    virtual ~BaseFormComponent();
};

// src: modding community (record type IDs)
enum ENUM_FORM_ID : int
{
    kFormType_Keyword = 4,
    kFormType_Faction = 14,
    kFormType_NPC = 45,
    kFormType_List = 94
};

// src: PC_PDB_2019 0x1406a21a0
class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); } // src: modding community

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: RTTI (form classes)
class BGSKeyword : public TESForm {};
class TESFaction : public TESForm {};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESBoundAnimObject : public TESBoundObject {};
class TESActorBase : public TESBoundAnimObject {};
namespace BSContainer
{
    enum class ForEachResult { Continue, Stop }; // src: PC_PDB_2019 0x1406a23e0
}

class BGSListForm : public TESForm
{
public:
    // src: PC_PDB_2019 0x1406a2b30
    template <class Visitor>
    void ForEachInList(Visitor& visitor)
    {
        for (TESForm* form : arrayOfForms)
        {
            if (visitor(form) == BSContainer::ForEachResult::Stop)
                return;
        }
    }

    BSTArray<TESForm*> arrayOfForms; // src: modding community
};

class TBO_InstanceData;

class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const; // src: modding community
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{};

// src: PC_PDB_2019 0x1406a21a0
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const; // src: PC_PDB_2019 0x140d702a0
    int GetFactionRank(const TESFaction* faction, bool isPlayer) const; // src: PC_PDB_2019 0x140da3a30
};

extern Actor* DAT_1459d6fd0;

namespace GuardUtils
{
    bool CheckSuspicionsVsForm(TESForm* apForm, Actor& arActor);

    // src: PC_PDB_2019 0x1406a2b30
    struct CheckSuspicionsVsFormList
    {
        Actor& actor; // src: reasoned name for the actor being checked
        bool matches; // src: reasoned name for the search result

        BSContainer::ForEachResult operator()(TESForm* form)
        {
            if (CheckSuspicionsVsForm(form, actor))
            {
                matches = true;
                return BSContainer::ForEachResult::Stop;
            }
            return BSContainer::ForEachResult::Continue;
        }
    };

    // src: PC_PDB_2019 0x1406a21a0
    bool CheckSuspicionsVsForm(TESForm* apForm, Actor& arActor)
    {
        const ENUM_FORM_ID type = apForm->GetFormType();
        switch (type)
        {
        case kFormType_Keyword:
            return arActor.HasKeyword(static_cast<BGSKeyword*>(apForm), nullptr);
        case kFormType_Faction:
        {
            const int rank = arActor.GetFactionRank(static_cast<TESFaction*>(apForm), &arActor == DAT_1459d6fd0);
            if (rank < 0)
                return false;
            return true;
        }
        case kFormType_NPC:
            if (arActor.GetActorBase() != apForm)
                return false;
            return true;
        default:
            break;
        }

        if (type == kFormType_List)
        {
            BGSListForm* list = static_cast<BGSListForm*>(apForm);
            CheckSuspicionsVsFormList visitor = {arActor, false};
            list->ForEachInList(visitor);
            return visitor.matches;
        }
        return false;
    }
}
}   // namespace f4m_1406a21a0

// @f4 0x1406a22d0
namespace f4m_1406a22d0 {
extern "C" {
bool FUN_1406a21a0(void* node, void* expected);
}

// A matcher that holds a target node at +0 and records a hit at +8.
struct NodeMatcher {
    void* target;
    char matched;
};

int FUN_1406a22d0(NodeMatcher* self, void* node)
{
    if (FUN_1406a21a0(node, self->target)) {
        self->matched = 1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1406a22d0

// @f4 0x1406a2310
namespace f4m_1406a2310 {
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    bool GetHasOwner() const;
    const NiPoint3A& GetLocation() const { return data.Location; }

    uint64_t vtable;
    uint64_t formFlags;
    uint64_t formId;
    uint64_t sourceFiles;
    uint64_t handleRefObject;
    uint64_t extraData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR
{
};

class TESQuest;
class PackageTarget;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone();
    virtual void RecycleChildren();
    virtual bool IsInSameSpaceAs(TESObjectREFR* apRef);
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apRef);
    virtual bool IsRefAt(TESObjectREFR* apRef);
    virtual float GetOrientation();
    virtual const NiPoint3* GetLocationCoord() const;
};

namespace GuardUtils
{
struct FindActorToWarn
{
    FindActorToWarn(Actor& arActor, TESQuest* apQuest, TESObjectREFR* apGuardedRef, PackageTarget* apSuspiciousOf,
                    Actor* apActorAlreadyBeingWarned, IAIWorldLocation const* apWarnLocation,
                    IAIWorldLocation const* apWarnAttackLocation, IAIWorldLocation const* apAttackLocation);

    TESObjectREFR* pGuardedRef;
    Actor& rActor;
    TESQuest* pQuest;
    Actor* pActorToWarn;
    Actor* pActorAlreadyBeingWarned;
    PackageTarget* pSuspiciousOf;
    bool bOwned;
    float fAlreadyWarningActorRadius2;
    IAIWorldLocation const* pWarnLocation;
    IAIWorldLocation const* pWarnAttackLocation;
    IAIWorldLocation const* pAttackLocation;
};
} // namespace GuardUtils

struct NiPoint2
{
    float x;
    float y;

    NiPoint2(float afX, float afY) : x(afX), y(afY) {}
    float SqrDistance(const NiPoint3& arOther) const
    {
        float fDX = x - arOther.x;
        float fDY = y - arOther.y;
        return fDX * fDX + fDY * fDY;
    }
};

// src: PC_PDB_2019 0x1406a2310
GuardUtils::FindActorToWarn::FindActorToWarn(Actor& arActor, TESQuest* apQuest, TESObjectREFR* apGuardedRef,
                                             PackageTarget* apSuspiciousOf, Actor* apActorAlreadyBeingWarned,
                                             IAIWorldLocation const* apWarnLocation,
                                             IAIWorldLocation const* apWarnAttackLocation,
                                             IAIWorldLocation const* apAttackLocation)
    : pGuardedRef(apGuardedRef)
    , rActor(arActor)
    , pQuest(apQuest)
    , pActorAlreadyBeingWarned(apActorAlreadyBeingWarned)
    , pSuspiciousOf(apSuspiciousOf)
{
    this->pActorToWarn = 0;
    this->bOwned = apGuardedRef != 0 && apGuardedRef->GetHasOwner();
    this->pWarnLocation = apWarnLocation;
    this->fAlreadyWarningActorRadius2 = 0.0f;
    this->pWarnAttackLocation = apWarnAttackLocation;
    this->pAttackLocation = apAttackLocation;

    if (apActorAlreadyBeingWarned != 0 && apWarnAttackLocation != 0)
    {
        const NiPoint3* pWarnCoord = apWarnAttackLocation->GetLocationCoord();
        NiPoint2 kWarn2D(pWarnCoord->x, pWarnCoord->y);
        this->fAlreadyWarningActorRadius2 = kWarn2D.SqrDistance(this->pActorAlreadyBeingWarned->GetLocation());
    }
}
}   // namespace f4m_1406a2310

// @f4 0x1406a2610
namespace f4m_1406a2610 {
// src: PC_PDB_2019 0x1406a2610
// GuardUtils::FindActorToWarn::CheckSuspicions(Actor* apSuspect)

class TESObjectREFR;
class TESForm;
class Actor;
class TESQuest;
class PackageTarget;
class IAIWorldLocation;
class HandleManager;

enum PACK_TARG_TYPE {
    PACK_TARG_TYPE_NONE = 0,
    PACK_TARG_TYPE_OBJECT = 1,
    PACK_TARG_TYPE_ACTOR = 2,
    PACK_TARG_TYPE_LOCATION = 3,
    PACK_TARG_TYPE_UNKNOWN4 = 4,
    PACK_TARG_TYPE_UNKNOWN5 = 5,
    PACK_TARG_TYPE_UNKNOWN6 = 6,
    PACK_TARG_TYPE_UNKNOWN7 = 7,
    PACK_TARG_TYPE_UNKNOWN8 = 8
};

template <int N, int M> class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

class AITargetContext {
public:
    Actor* pActor;
    TESQuest* pQuest;
};

struct RefObj {
    void** m_vtable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() {}
    ~NiPointer() throw() { Release(); }
    operator T*() const throw() { return m_pObject; }

    void Release()
    {
        if (!m_pObject)
            return;
        RefObj* rc = (RefObj*)((char*)m_pObject + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            typedef void (*ReleaseFn)(RefObj*) throw();
            ((ReleaseFn)rc->m_vtable[1])(rc);
        }
    }
};

struct SmartPtr_14000ac90 { void* m_pObject; };

bool ResolveHandle_14000ac90(unsigned int const* pHandle, SmartPtr_14000ac90& aOut) throw();

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > const& aHandle,
                                NiPointer<T>& aOut) throw()
    {
        aOut.m_pObject = 0;
        return ResolveHandle_14000ac90(
            (unsigned int const*)&aHandle, *(SmartPtr_14000ac90*)&aOut);
    }
};

class PackageTarget {
public:
    PACK_TARG_TYPE GetTargType() const throw();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
        GetRef(AITargetContext& arContext) const throw();
};

namespace GuardUtils {

bool CheckSuspicionsVsForm(TESForm* pForm, Actor& arActor) throw();

class FindActorToWarn {
public:
    TESObjectREFR* pGuardedRef;
    Actor* pActor;
    TESQuest* pQuest;
    Actor* pActorToWarn;
    Actor* pActorAlreadyBeingWarned;
    PackageTarget* pSuspiciousOf;
    bool bOwned;
    char pad34[3];
    float fAlreadyWarningActorRadius2;
    const IAIWorldLocation* pWarnLocation;
    const IAIWorldLocation* pWarnAttackLocation;
    const IAIWorldLocation* pAttackLocation;

    bool CheckSuspicions(Actor* apSuspect) throw();
};

}

extern "C" void* FUN_140729530(PackageTarget*) throw();
extern "C" void* FUN_140729600(PackageTarget*) throw();

bool GuardUtils::FindActorToWarn::CheckSuspicions(Actor* apSuspect)
{
    bool bResult = true;
    Actor* pActorLocal = pActor;
    TESQuest* pQuestLocal = pQuest;
    PackageTarget* pTarget = pSuspiciousOf;
    if (pTarget) {
        switch (pTarget->GetTargType()) {
        case PACK_TARG_TYPE_NONE:
        case PACK_TARG_TYPE_LOCATION:
        case PACK_TARG_TYPE_UNKNOWN4:
        case PACK_TARG_TYPE_UNKNOWN6:
        case PACK_TARG_TYPE_UNKNOWN8:
            {
                AITargetContext targContext;
                targContext.pActor = pActorLocal;
                targContext.pQuest = pQuestLocal;
                NiPointer<TESObjectREFR> sprefSuspicious;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                    pTarget->GetRef(targContext), sprefSuspicious);
                TESObjectREFR* pSuspicious = sprefSuspicious;
                bResult = (apSuspect == (Actor*)pSuspicious) || (pSuspicious == 0);
            }
            break;

        case PACK_TARG_TYPE_OBJECT:
            bResult = CheckSuspicionsVsForm((TESForm*)FUN_140729530(pTarget), *apSuspect);
            break;

        case PACK_TARG_TYPE_ACTOR:
            break;

        case PACK_TARG_TYPE_UNKNOWN5:
            bResult = false;
            break;

        case PACK_TARG_TYPE_UNKNOWN7:
            bResult = CheckSuspicionsVsForm((TESForm*)FUN_140729600(pTarget), *apSuspect);
            break;

        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_1406a2610

// @f4 0x1406a2750
namespace f4m_1406a2750 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406a2750(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406a2750

// @f4 0x1406a2780
namespace f4m_1406a2780 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406a2780(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406a2780

// @f4 0x1406a27a0
namespace f4m_1406a27a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1406a27a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1406a27a0

// @f4 0x1406a27d0
namespace f4m_1406a27d0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1406a27d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1406a27d0

// @f4 0x1406a2810
namespace f4m_1406a2810 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a2810(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2810

// @f4 0x1406a2890
namespace f4m_1406a2890 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a2890(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2890

// @f4 0x1406a2940
namespace f4m_1406a2940 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406a2940(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406a2940

// @f4 0x1406a2960
namespace f4m_1406a2960 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406a2960(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a2960

// @f4 0x1406a29b0
namespace f4m_1406a29b0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406a29b0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a29b0

// @f4 0x1406a2a00
namespace f4m_1406a2a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406a2a00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406a2a00

// @f4 0x1406a2a80
namespace f4m_1406a2a80 {
class TESForm;
class FormEntryArray;

struct FormEntry1406a2a80 {
    TESForm* form;
};

struct FormTypeCollector1406a2a80 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406a2a80* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406a2a80(FormTypeCollector1406a2a80* collector, const FormEntry1406a2a80& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406a2a80

// @f4 0x1406a2ac0
namespace f4m_1406a2ac0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406a2ac0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406a2ac0

// @f4 0x1406a2b00
namespace f4m_1406a2b00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406a2b00(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406a2b00

// @f4 0x1406a2b30
namespace f4m_1406a2b30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class TESForm;
class Actor;

namespace GuardUtils
{
    bool CheckSuspicionsVsForm(TESForm* form, Actor& actor);

    struct CheckSuspicionsVsFormList
    {
        Actor* actor;
        uint8_t unknown008;
    };
}

class BGSListForm
{
public:
    void FUN_1406a2b30(GuardUtils::CheckSuspicionsVsFormList& arFunc);

    uint8_t unknown000[0x20];
    struct Array
    {
        TESForm** data;
        uint8_t unknown008[0x8];
        uint32_t count;
        uint8_t unknown014[0x4];
    } ArrayOfForms;
};

void BGSListForm::FUN_1406a2b30(GuardUtils::CheckSuspicionsVsFormList& arFunc)
{
    TESForm** begin = ArrayOfForms.count == 0 ? 0 : ArrayOfForms.data;
    TESForm** end = ArrayOfForms.count == 0 ? 0 : ArrayOfForms.data + ArrayOfForms.count;
    for (TESForm** it = begin; it != end; ++it)
    {
        if (GuardUtils::CheckSuspicionsVsForm(*it, *arFunc.actor))
        {
            arFunc.unknown008 = 1;
            break;
        }
    }
}
}   // namespace f4m_1406a2b30

// @f4 0x1406a2c70
namespace f4m_1406a2c70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a2c70(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2c70

// @f4 0x1406a2cc0
namespace f4m_1406a2cc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406a2cc0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a2cc0

// @f4 0x1406a2d10
namespace f4m_1406a2d10 {
extern uint64_t DAT_145a01710;
extern uint32_t DAT_143734d38;
extern uint32_t DAT_143734d68;
extern uint32_t DAT_143734d80;

uint64_t FUN_1406a2d10(uint64_t arg1)
{
    DAT_145a01710 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    const uint32_t value3 = DAT_143734d38;
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0;
    const uint32_t value8 = DAT_143734d68;
    *reinterpret_cast<uint64_t*>(arg1 + 0x24) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value8;
    const uint32_t value11 = DAT_143734d80;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value11;
    *reinterpret_cast<uint64_t*>(arg1 + 0x34) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x3c) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_1406a2d10

// @f4 0x1406a2d60
namespace f4m_1406a2d60 {
extern uint32_t DAT_143734d38;

struct StreamState_1406a2d60
{
    uint32_t unk00;
    uint32_t position;
    uint32_t generation;
    uint32_t pending;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t highWater;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

void FUN_1406a2d60(StreamState_1406a2d60* state)
{
    uint32_t high = state->position;
    if (state->highWater > high)
        high = state->highWater;
    state->highWater = high;

    if (state->pending > 0)
        ++state->generation;
    else
        state->generation = DAT_143734d38;

    state->position = 0;
    state->pending = 0;
    state->unk1c = 0;
    state->unk24 = 0;
    state->unk2c = 0;
}
}   // namespace f4m_1406a2d60

// @f4 0x1406a2db0
namespace f4m_1406a2db0 {
extern "C" void* DAT_145aa4388;
extern "C" bool FUN_140e99520(void* self);

struct FUN_1406a2db0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool FUN_1406a2db0(FUN_1406a2db0_Struct* self)
{
    uint32_t value = self->unk08;
    if (self->unk04 >= value) {
        if (!FUN_140e99520(DAT_145aa4388)) {
            ++self->unk0c;
            ++self->unk14;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1406a2db0

// @f4 0x1406a2df0
namespace f4m_1406a2df0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1406a2df0 {
    uint8_t unknown0[4];
    int value;
};

// Updates the object's field in place.
void FUN_1406a2df0(Owner_1406a2df0* p) { p->value++; }
}   // namespace f4m_1406a2df0

// @f4 0x1406a2e00
namespace f4m_1406a2e00 {
struct Counter {
    uint8_t pad0[0x4];
    uint32_t current;
    uint32_t limit;
    uint32_t overflowA;
    uint8_t pad10[0x4];
    uint32_t overflowB;
};

bool FUN_1406a2e00(Counter* obj)
{
    uint32_t cur = obj->current;
    bool ok = cur < obj->limit;
    if (ok) {
        obj->current = cur + 1;
    } else {
        obj->overflowA++;
        obj->overflowB++;
    }
    return ok;
}
}   // namespace f4m_1406a2e00

// @f4 0x1406a2e20
namespace f4m_1406a2e20 {
struct Counter
{
    uint8_t unknown000[0x1c];
    uint32_t limit;
    uint32_t value;
    uint32_t firstCount;
    uint32_t secondCount;
};

bool FUN_1406a2e20(Counter* counter)
{
    bool limitExceeded = counter->limit < counter->value;
    if (!limitExceeded)
    {
        ++counter->firstCount;
        ++counter->secondCount;
    }
    return limitExceeded;
}
}   // namespace f4m_1406a2e20

// @f4 0x1406a2e40
namespace f4m_1406a2e40 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1406a2e40 {
    uint8_t unknown0[28];
    int value;
};

// Updates the object's field in place.
void FUN_1406a2e40(Owner_1406a2e40* p) { p->value++; }
}   // namespace f4m_1406a2e40

// @f4 0x1406a2e50
namespace f4m_1406a2e50 {
struct Obj
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    unsigned int a1C;
    unsigned int a20;
    int a24;
    int a28;
};

bool FUN_1406a2e50(Obj* self)
{
    bool less = self->a1C < self->a20;
    if (less)
        self->a1C++;
    else
    {
        self->a24++;
        self->a28++;
    }
    return less;
}
}   // namespace f4m_1406a2e50

// @f4 0x1406a2e70
namespace f4m_1406a2e70 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1406a2e70 {
    uint8_t unknown0[44];
    int value;
};

// Updates the object's field in place.
void FUN_1406a2e70(Owner_1406a2e70* p) { p->value++; }
}   // namespace f4m_1406a2e70

// @f4 0x1406a2e80
namespace f4m_1406a2e80 {
bool FUN_1406a2e80(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint32_t value = *reinterpret_cast<const uint32_t *>(bytes + 0x30);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x2c) < value;
}
}   // namespace f4m_1406a2e80

// @f4 0x1406a2e90
namespace f4m_1406a2e90 {
struct TargetStruct {
    uint8_t unk00[0x34];
    uint32_t count;
    uint32_t unk38;
    uint32_t sum;
    uint32_t max_val;
};

extern "C" void FUN_1406a2e90(TargetStruct* self, uint32_t val) {
    self->count++;
    self->sum += val;

    if (val > self->max_val) {
        self->max_val = val;
    }

    if (val * 2 > self->max_val) {
        self->unk38++;
    }
}
}   // namespace f4m_1406a2e90

// @f4 0x1406a2ec0
namespace f4m_1406a2ec0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406a2ec0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406a2ec0

// @f4 0x1406a2ed0
namespace f4m_1406a2ed0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a2ed0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2ed0

// @f4 0x1406a2f50
namespace f4m_1406a2f50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a2f50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2f50

// @f4 0x1406a2fe0
namespace f4m_1406a2fe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406a2fe0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406a2fe0
