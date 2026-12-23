// src/f4staging/f4blk_1401f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "BSSimpleList.h"

// @f4 0x1401fb040
namespace f4m_1401fb040 {
struct Ref_1401fb040
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

bool FUN_140da75a0(Ref_1401fb040* object);
bool FUN_1401eecf0(Ref_1401fb040* object);

Ref_1401fb040* FUN_1401fb040(Ref_1401fb040* object)
{
    Ref_1401fb040* candidate = 0;

    if (object != 0) {
        candidate = object->formType == 0x41 ? object : 0;
        if (candidate != 0 && FUN_140da75a0(candidate) && !FUN_1401eecf0(object))
            return candidate;
    }
    return 0;
}
}   // namespace f4m_1401fb040

// @f4 0x1401fb0a0
namespace f4m_1401fb0a0 {
struct Data_1401fb0a0
{
    uint8_t unk00[0xd8];
    void*   key; // 0xd8
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator_1401fb0a0
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object_1401fb0a0
{
    uint8_t             unk00[0x58];
    Evaluator_1401fb0a0 evaluator; // 0x58
};

Object_1401fb0a0* FUN_1401eec50();
Data_1401fb0a0*   FUN_14006b1f0();

// True when the current object's evaluated value is not positive.
bool FUN_1401fb0a0()
{
    Object_1401fb0a0* object = FUN_1401eec50();
    if (object)
    {
        Data_1401fb0a0* data = FUN_14006b1f0();
        if (!(object->evaluator.Evaluate(data->key) > 0.0f))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401fb0a0

// @f4 0x1401fb180
namespace f4m_1401fb180 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    template <class T> const T* As() const {
        return formType == T::FORM_ID ? static_cast<const T*>(this) : 0;
    }
};
class BSHandleRefObject : public NiRefObject {};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size ? static_cast<const T*>(data) : 0; }
    const T* end() const { return size ? static_cast<const T*>(data) + size : 0; }
};
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    uint8_t notifying;
};
class TESObjectCELL;
class TESBoundObject;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList {
public:
    bool HasAlias() const;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;

    bool HasAliasedObject() const;
    bool IsDead(bool notEssential) const {
        typedef bool (*IsDeadMethod)(const TESObjectREFR*, bool);
        enum { kIsDeadSlot = 0xc0 };
        return (*reinterpret_cast<const IsDeadMethod* const*>(this))[kIsDeadSlot](this, notEssential);
    }
};
class Actor : public TESObjectREFR { public: enum { FORM_ID = 0x41 }; };
namespace Workshop {
const Actor* IsTurret(const TESObjectREFR*);
Actor* GetAshpileActor(TESObjectREFR*);

// src: PC_PDB_2019 0x1401fb180
bool IsDeadActor(const TESObjectREFR* ref)
{
    bool dead = ref && ref->As<Actor>() && ref->IsDead(true) && !IsTurret(ref) &&
        !ref->spExtraList->HasAlias() && !ref->HasAliasedObject();
    if (!dead && ref)
        dead = GetAshpileActor(const_cast<TESObjectREFR*>(ref)) != 0;
    return dead;
}
}
}   // namespace f4m_1401fb180

// @f4 0x1401fb210
namespace f4m_1401fb210 {
extern "C" {
void* FUN_14008c660(void* aExtraList);
bool FUN_14000ac90(void* aHandle, void* aSmartPtrOut);
void* FUN_141b97e00(void* aObject, const void* aRTTI);
void FUN_141b906a0(const void* aMatrix, float* aX, float* aY, float* aZ);
void FUN_14040bd70(void* aRef, const void* aAngle);
void FUN_14040c060(void* aRef, const void* aPos);
void FUN_141ba3be0(void* aObject, void* aUpdateData);
}
extern "C" { extern unsigned char DAT_1458d4be0[]; }

struct NiAVObject {
    unsigned char pad[0x30];
    float rotation[9];
    unsigned char pad2[0xc];
    float position[3];
};

// src: PDB 1.10.155 (TESObjectREFR: vtable slots before Get3D, then the handle ref object at +0x20)
struct RefCountBase {
    virtual void Slot000();
    virtual void DeleteThis();
    volatile long refCount;

    long Decrement() { return _InterlockedDecrement(&refCount); }
};

class TESObjectREFR {
public:
    virtual void Slot000(); virtual void Slot001(); virtual void Slot002(); virtual void Slot003(); virtual void Slot004(); virtual void Slot005(); virtual void Slot006(); virtual void Slot007(); virtual void Slot008(); virtual void Slot009();
    virtual void Slot010(); virtual void Slot011(); virtual void Slot012(); virtual void Slot013(); virtual void Slot014(); virtual void Slot015(); virtual void Slot016(); virtual void Slot017(); virtual void Slot018(); virtual void Slot019();
    virtual void Slot020(); virtual void Slot021(); virtual void Slot022(); virtual void Slot023(); virtual void Slot024(); virtual void Slot025(); virtual void Slot026(); virtual void Slot027(); virtual void Slot028(); virtual void Slot029();
    virtual void Slot030(); virtual void Slot031(); virtual void Slot032(); virtual void Slot033(); virtual void Slot034(); virtual void Slot035(); virtual void Slot036(); virtual void Slot037(); virtual void Slot038(); virtual void Slot039();
    virtual void Slot040(); virtual void Slot041(); virtual void Slot042(); virtual void Slot043(); virtual void Slot044(); virtual void Slot045(); virtual void Slot046(); virtual void Slot047(); virtual void Slot048(); virtual void Slot049();
    virtual void Slot050(); virtual void Slot051(); virtual void Slot052(); virtual void Slot053(); virtual void Slot054(); virtual void Slot055(); virtual void Slot056(); virtual void Slot057(); virtual void Slot058(); virtual void Slot059();
    virtual void Slot060(); virtual void Slot061(); virtual void Slot062(); virtual void Slot063(); virtual void Slot064(); virtual void Slot065(); virtual void Slot066(); virtual void Slot067(); virtual void Slot068(); virtual void Slot069();
    virtual void Slot070(); virtual void Slot071(); virtual void Slot072(); virtual void Slot073(); virtual void Slot074(); virtual void Slot075(); virtual void Slot076(); virtual void Slot077(); virtual void Slot078(); virtual void Slot079();
    virtual void Slot080(); virtual void Slot081(); virtual void Slot082(); virtual void Slot083(); virtual void Slot084(); virtual void Slot085(); virtual void Slot086(); virtual void Slot087(); virtual void Slot088(); virtual void Slot089();
    virtual void Slot090(); virtual void Slot091(); virtual void Slot092(); virtual void Slot093(); virtual void Slot094(); virtual void Slot095(); virtual void Slot096(); virtual void Slot097(); virtual void Slot098(); virtual void Slot099();
    virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103(); virtual void Slot104(); virtual void Slot105(); virtual void Slot106(); virtual void Slot107(); virtual void Slot108(); virtual void Slot109();
    virtual void Slot110(); virtual void Slot111(); virtual void Slot112(); virtual void Slot113(); virtual void Slot114(); virtual void Slot115(); virtual void Slot116(); virtual void Slot117(); virtual void Slot118(); virtual void Slot119();
    virtual void Slot120(); virtual void Slot121(); virtual void Slot122(); virtual void Slot123(); virtual void Slot124(); virtual void Slot125(); virtual void Slot126(); virtual void Slot127(); virtual void Slot128(); virtual void Slot129();
    virtual void Slot130(); virtual void Slot131(); virtual void Slot132(); virtual void Slot133(); virtual void Slot134(); virtual void Slot135(); virtual void Slot136(); virtual void Slot137(); virtual void Slot138(); virtual void Slot139();
    virtual NiAVObject* Get3D();

    unsigned char pad[0x18];
    RefCountBase handleRef;
    unsigned char pad2[0xd0];
    void* spExtraList;
};

struct RefHandle { void* value; };
typedef BSSimpleList<RefHandle> RefNode;

struct RefSmartPtr { TESObjectREFR* m_pObject; };

struct NiUpdateData {
    float fTime;
    float pad;
    unsigned long long camA;
    unsigned long long camB;
    unsigned int camC;
};

namespace Workshop {
void UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr);
}

// src: PC_PDB_2019 0x1401fb210
void Workshop::UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr)
{
    RefNode* children = (RefNode*)FUN_14008c660(apRefr->spExtraList);
    if (children == nullptr)
        return;

    RefNode* node = children;
    while (node != nullptr) {
        RefSmartPtr spchild;
        spchild.m_pObject = nullptr;
        FUN_14000ac90(&node->m_item, &spchild);
        TESObjectREFR* child = spchild.m_pObject;
        if (child != nullptr) {
            NiAVObject* av = child->Get3D();
            if (av != nullptr) {
                NiUpdateData updateData;
                updateData.fTime = 0.0f;
                updateData.camA = 0;
                updateData.camB = 0;
                updateData.camC = 0;
                void* controller = FUN_141b97e00(av, DAT_1458d4be0);
                if (controller != nullptr) {
                    void** controllerVtable = *(void***)controller;
                    ((void (*)(void*, NiUpdateData*))controllerVtable[0x150 / 8])(controller, &updateData);
                }
                FUN_141ba3be0(av, &updateData);

                NiPoint3 newangle;
                FUN_141b906a0(&av->rotation, &newangle.x, &newangle.y, &newangle.z);
                FUN_14040bd70(child, &newangle);
                FUN_14040c060(child, &av->position);
                Workshop::UpdateAttachRefChildrenTransform(child);
            }
        }
        node = node->m_pkNext;
        if (child != nullptr) {
            RefCountBase* ref = &child->handleRef;
            if ((ref->Decrement() & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1401fb210

// @f4 0x1401fb340
namespace f4m_1401fb340 {
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void FUN_14021f080(void* a, void* b);
extern "C" void* DAT_1458df758;
extern "C" void* DAT_1458df740;

extern "C" void FUN_1401fb340(void* self, uint8_t flag)
{
    char out;
    if (flag) {
        void* r = FUN_140411410(self, &out);
        FUN_14021f080(&DAT_1458df758, r);
    } else {
        void* r = FUN_140411410(self, &out);
        FUN_14021f080(&DAT_1458df740, r);
    }
}
}   // namespace f4m_1401fb340

// @f4 0x1401fb730
namespace f4m_1401fb730 {
struct Actor;
struct ActorValueInfo;

// ActorValueOwner exposes GetActorValue in virtual slot 1. // src: PDB 1.10.155
struct ActorValueOwner
{
    virtual ~ActorValueOwner() {}
    virtual float GetActorValue(const ActorValueInfo* apValue) { return 0.0f; }
};

// ActorValue singleton holds a pointer to each named value. // src: PDB 1.10.155
struct ActorValue
{
    char pad0[0xd8];
    const ActorValueInfo* pHEALTH;
};

// IsDead lives at slot 0x600/8 of the Actor vtable. // src: reasoned
struct ActorVtbl
{
    char pad0[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

struct Actor
{
    ActorVtbl* vtbl;                    // 0x00
    char pad8[8];                       // 0x08
    uint32_t iFormFlags;                // 0x10
    char pad14[0x58 - 0x14];            // 0x14
    ActorValueOwner actorValueOwner;    // 0x58
};

extern "C"
{
    ActorValue* FUN_14006b1f0(void);
    Actor* FUN_1401eec50(Actor* apItem);
    bool FUN_1401f49d0(Actor* apItem);
}

// Workshop::ItemNeedsRepair // src: PDB 1.10.155
bool FUN_1401fb730(Actor* apItem)
{
    Actor* turret = FUN_1401eec50(apItem);
    bool needsRepair;
    if (turret == nullptr)
        goto notNeeded;
    ActorValue* values = FUN_14006b1f0();
    if (turret->actorValueOwner.GetActorValue(values->pHEALTH) > 0.0f)
        goto notNeeded;
    needsRepair = true;
    goto ready;
notNeeded:
    needsRepair = false;
ready:

    return apItem != nullptr
        && (((unsigned char)(apItem->iFormFlags >> 0x17) & 1) != 0
            || apItem->vtbl->IsDead(apItem, false)
            || needsRepair)
        && FUN_1401f49d0(apItem) != 0;
}
}   // namespace f4m_1401fb730
