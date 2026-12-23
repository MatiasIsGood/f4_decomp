// src/f4staging/f4blk_1409d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Actor.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1409d20a0
namespace f4m_1409d20a0 {
// src: PC_PDB_2019 0x1409d20a0

class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;
class ActorValue;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue {
public:
    char reserved[0x190];
    uint64_t index;
};

class BGSInventoryList {
public:
    char reserved[0x68];
    uint32_t count;
};

class TESObjectREFR {
public:
    char reserved[0xf8];
    BGSInventoryList* pInventoryList;
};

class TESBoundObject {
};

extern float DAT_14372a848;
extern const float DAT_142c4b1f0;

class ExtraDataList {
public:
    float GetHealthPerc() const;
};

class TESForm {
public:
    virtual ~TESForm();
    char reserved[0x50];
};

class ActorValueOwner {
public:
    virtual void unknown0() = 0;
    virtual void unknown1() = 0;
    virtual void unknown2() = 0;
    virtual void unknown3() = 0;
    virtual void unknown4() = 0;
    virtual void unknown5() = 0;
    virtual void ModActorValue(int aMode, uint64_t aIndex, float aValue) = 0;
    virtual void unknown7() = 0;
    virtual void unknown8() = 0;
    virtual void SetActorValue(uint64_t aIndex, float aValue) = 0;
};

class Actor : public TESForm, public ActorValueOwner {
};

namespace PowerArmor {
    TESBoundObject* GetBatteryObject(TESObjectREFR& aRef);
    const ExtraDataList* GetInventoryObjectFirstStackExtra(TESObjectREFR& aRef, TESBoundObject& aObject);

    void InitializeBatteryValue(Actor& arActor, TESObjectREFR* apArmorFurniture)
    {
        TESBoundObject* pBattery = apArmorFurniture ? GetBatteryObject(*apArmorFurniture) : nullptr;
        float fHealth = 0.0f;
        float fFull = DAT_14372a848;
        ActorValue& rValue = BSTSingletonImplicit<ActorValue>::QInstance();
        arActor.SetActorValue(rValue.index, fFull);
        if (pBattery) {
            BGSInventoryList* pList = apArmorFurniture->pInventoryList;
            if (pList && pList->count) {
                const ExtraDataList* pExtra = GetInventoryObjectFirstStackExtra(*apArmorFurniture, *pBattery);
                if (pExtra) {
                    fHealth = pExtra->GetHealthPerc();
                    if (fHealth >= 0.0f) {
                        fFull = DAT_14372a848;
                        ActorValue& rValue2 = BSTSingletonImplicit<ActorValue>::QInstance();
                        arActor.ModActorValue(2, rValue2.index, fFull * fHealth - fFull);
                    }
                }
            }
        } else if (apArmorFurniture) {
            ActorValue& rValue3 = BSTSingletonImplicit<ActorValue>::QInstance();
            arActor.SetActorValue(rValue3.index, DAT_142c4b1f0);
        }
    }
}
}   // namespace f4m_1409d20a0

// @f4 0x1409d2880
namespace f4m_1409d2880 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xe5];
    void* extraList;
};

struct Actor : TESForm {
};

inline Actor* AsActor(TESForm* form) { return form->formType == 0x41 ? static_cast<Actor*>(form) : 0; }

class ConditionCheck {
public:
    virtual void Unk00();
    virtual bool Evaluate(void* context, void* unused);
};

struct ConditionOwner {
    uint8_t unk00[0x50];
    ConditionCheck check;
};

struct ConditionPair {
    ConditionOwner* owner;
    TESForm* target;
};

void* FUN_1401e2a90();
bool FUN_1409cc980(Actor* actor);
void FUN_140099d20(void* extraList, void* unused);

// Visitor: refreshes the target actor when the owner's condition passes; always continues.
uint32_t FUN_1409d2880(void* unused, ConditionPair* pair) {
    ConditionOwner* owner = pair->owner;
    if (owner && pair->target) {
        if (owner->check.Evaluate(FUN_1401e2a90(), 0)) {
            if (AsActor(pair->target) && FUN_1409cc980(AsActor(pair->target))) {
                FUN_140099d20(pair->target->extraList, 0);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1409d2880

// @f4 0x1409d2910
namespace f4m_1409d2910 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class TBO_InstanceData;

// src: PC_PDB_2019 (ExtraDataList::SetCanExitPowerArmor)
class ExtraDataList {
public:
    void SetCanExitPowerArmor(bool abCanExit);
};

// The form part of a reference: the form type lies at 0x1a.  src: PC_PDB_2019 (TESForm)
class Unknown1409d2910Form {
public:
    virtual ~Unknown1409d2910Form();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// The keyword interface of a reference.  src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};


// src: PC_PDB_2019 (TESObjectREFR); only the members this function reads
class TESObjectREFR : public Unknown1409d2910Form, public IKeywordFormBase {
public:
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
    ExtraDataList* pExtraList;

    // The reference as an actor (form type 0x41), or null.
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : nullptr; }
};

// A reference-counted pointer.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a reference leaves a trigger.  src: PC_PDB_2019 (TESTriggerLeaveEvent)
struct TESTriggerLeaveEvent {
    NiPointer<TESObjectREFR> hTrigger;
    NiPointer<TESObjectREFR> hActionRef;
};

// The keyword the trigger must carry.
const BGSKeyword* FUN_1401e2a90();

namespace PowerArmor {

bool QActorInPowerArmor(const Actor& arActor);  // src: PC_PDB_2019 0x1409cc980

// src: PC_PDB_2019 (PowerArmor::EventHandler); only the sink this function belongs to is modelled
class EventHandler : public BSTEventSink<TESTriggerLeaveEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent& arEvent, BSTEventSource<TESTriggerLeaveEvent>*);
};

// Lets an actor in power armor exit it again when it leaves a trigger that carries the keyword.
// src: PC_PDB_2019 0x1409d2910
BSEventNotifyControl EventHandler::ProcessEvent(const TESTriggerLeaveEvent& arEvent, BSTEventSource<TESTriggerLeaveEvent>*)
{
    TESObjectREFR* pTrigger = arEvent.hTrigger.get();
    if (pTrigger && arEvent.hActionRef.get() && pTrigger->HasKeyword(FUN_1401e2a90(), nullptr)
        && arEvent.hActionRef->AsActor() && QActorInPowerArmor(*arEvent.hActionRef->AsActor())) {
        arEvent.hActionRef->pExtraList->SetCanExitPowerArmor(true);
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_1409d2910

// @f4 0x1409d29a0
namespace f4m_1409d29a0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1409d29a0 {
    uint8_t sub00[8];
    uint8_t sub08[8];
    uint8_t sub10[8];
    BSSpinLock lock;
    int32_t count;
};

extern "C" {
void FUN_140436010(void* p);
void FUN_140437cc0(void* p);
void FUN_140437dc0(void* p);
}

void FUN_1409d29a0(Obj_1409d29a0* self) {
    LockGuard guard(&self->lock);
    if (self->count == 0) {
        FUN_140436010(self->sub00);
        FUN_140437cc0(self->sub08);
        FUN_140437dc0(self->sub10);
    }
    ++self->count;
}
}   // namespace f4m_1409d29a0

// @f4 0x1409d2a20
namespace f4m_1409d2a20 {
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t flag);
extern "C" void FUN_140436040(void* self);
extern "C" void FUN_140437cf0(void* self);
extern "C" void FUN_140437df0(void* self);

struct Cls_1409d2a20 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    BSSpinLock lock;
    uint32_t unk20;
};

struct RefCount_1409d2a20 {
    volatile long unk00;
    volatile long refCount;
};

extern "C" void FUN_1409d2a20(Cls_1409d2a20* self)
{
    BSSpinLock* lock = &self->lock;
    FUN_1400244d0(lock, 0);
    if (self->unk20 == 1) {
        FUN_140436040(self);
        FUN_140437cf0(&self->unk08);
        FUN_140437df0(&self->unk10);
    }
    --self->unk20;
    if (lock != nullptr) {
        RefCount_1409d2a20* rc = reinterpret_cast<RefCount_1409d2a20*>(lock);
        long val = rc->refCount;
        long next = val - 1;
        if (next == 0) {
            rc->unk00 = next;
            _mm_mfence();
            _InterlockedCompareExchange(&rc->refCount, next, val);
        } else {
            _InterlockedDecrement(&rc->refCount);
        }
    }
}
}   // namespace f4m_1409d2a20

// @f4 0x1409d2aa0
namespace f4m_1409d2aa0 {
// addr: 0x1409d2aa0
// src: public symbol PC_PDB_2019 0x1409d2aa0
// PowerArmor::ApplyDamageToBatteryItem(arArmorFurniture, afBatteryHealth)

class TESBoundObject_1409d2aa0;
class TESObjectREFR_1409d2aa0;

extern TESBoundObject_1409d2aa0* FUN_1409d18c0(TESObjectREFR_1409d2aa0* refr) throw();
extern bool FUN_1403fc990(TESObjectREFR_1409d2aa0* refr) throw();
extern void FUN_1403fb430(TESObjectREFR_1409d2aa0* refr, TESBoundObject_1409d2aa0* item, void* cmp, void* wr, bool (*fn)(void*, void*), bool split) throw();
extern bool DAT_1409d04c0(void*, void*);

extern const char DAT_142c5c928;
extern const char DAT_142d11050;

class CheckStackIDFunctor_1409d2aa0 {
public:
    const void* vptr;
    uint32_t stackID;
};

class SetHealthFunctor_1409d2aa0 {
public:
    const void* vptr;
    bool shouldModify;
    bool shouldSplit;
    uint8_t pad0c[4];
    float health;
};

class BGSInventoryList_1409d2aa0 {
public:
    uint8_t pad00[0x68];
    uint32_t count;
};

class TESObjectREFR_1409d2aa0 {
public:
    uint8_t pad00[0xf8];
    BGSInventoryList_1409d2aa0* list;
};

void FUN_1409d2aa0(TESObjectREFR_1409d2aa0* arArmorFurniture, float afBatteryHealth) throw()
{
    TESBoundObject_1409d2aa0* battery = FUN_1409d18c0(arArmorFurniture);
    BGSInventoryList_1409d2aa0* list = arArmorFurniture->list;
    if (list && list->count != 0 && battery) {
        if (FUN_1403fc990(arArmorFurniture)) {
            CheckStackIDFunctor_1409d2aa0 findFirstStack;
            SetHealthFunctor_1409d2aa0 setHealthFunctor;
            setHealthFunctor.health = afBatteryHealth;
            findFirstStack.vptr = &DAT_142c5c928;
            setHealthFunctor.vptr = &DAT_142d11050;
            findFirstStack.stackID = 0;
            setHealthFunctor.shouldModify = true;
            setHealthFunctor.shouldSplit = true;
            FUN_1403fb430(arArmorFurniture, battery, &findFirstStack, &setHealthFunctor, DAT_1409d04c0, true);
        }
    }
}
}   // namespace f4m_1409d2aa0

// @f4 0x1409d2b50
namespace f4m_1409d2b50 {
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void FUN_1401a33e0(void* out, void* a, void* b);
extern "C" void* FUN_1401a3650(void* self, void* key);
extern "C" void FUN_1401a96e0(void* self, void* out);
extern "C" void FUN_1401a3530(void* self);
extern "C" void* DAT_1458d4980;

struct Cls_1409d2b50 {
    uint8_t unk00[0x18];
    void* unk18;
};

struct Key_1409d2b50 {
    void* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    void* unk10;
    void* unk18;
};

extern "C" void* FUN_1409d2b50(void* self, void* arg)
{
    void* result = nullptr;
    if (arg != nullptr) {
        uint8_t buf60[8];
        void* rax = FUN_140411410(self, buf60);
        uint8_t key58[8];
        FUN_1401a33e0(key58, rax, arg);
        void* found = FUN_1401a3650(DAT_1458d4980, key58);
        Key_1409d2b50 key;
        key.unk00 = nullptr;
        key.unk08 = 0;
        key.unk10 = arg;
        key.unk18 = nullptr;
        if (found != nullptr) {
            FUN_1401a96e0(found, &key);
            void* p = key.unk00;
            if (p != nullptr) {
                result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18);
            }
        }
        FUN_1401a3530(key58);
    }
    return result;
}
}   // namespace f4m_1409d2b50

// @f4 0x1409d2bf0
namespace f4m_1409d2bf0 {
struct BSReadWriteLock_1409d2bf0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1409d2bf0
{
    explicit BSAutoWriteLock_1409d2bf0(BSReadWriteLock_1409d2bf0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1409d2bf0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1409d2bf0* lock;
};

struct Result_1409d2bf0;

struct Inner_1409d2bf0
{
    Result_1409d2bf0* FUN_140080680(uint8_t id) throw();
};

struct Data_1409d2bf0
{
    char pad00[8];
    Inner_1409d2bf0 inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock_1409d2bf0 lock;   // 0x20
};

Data_1409d2bf0* FUN_1409d2b50() throw();

Result_1409d2bf0* FUN_1409d2bf0()
{
    Data_1409d2bf0* d = FUN_1409d2b50();
    if (d)
    {
        Result_1409d2bf0* result;
        {
            BSAutoWriteLock_1409d2bf0 guard(&d->lock);
            result = d->inner.FUN_140080680(0x35);
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_1409d2bf0

// @f4 0x1409d2d80
namespace f4m_1409d2d80 {
extern "C" bool FUN_140332ea0(void* a, void* b, uint32_t c);
extern "C" void* FUN_1401414d0(void* self);
extern "C" void* FUN_1401e2a10();
extern "C" bool FUN_1401a5980(void* a, void* b, void* c);

struct Cls_1409d2d80 {
    void** unk00;
    uint32_t* unk08;
    uint8_t* unk10;
};

struct Sub_1409d2d80 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" int FUN_1409d2d80(Cls_1409d2d80* self, Sub_1409d2d80** value)
{
    Sub_1409d2d80* ptr = *value;
    if (ptr != nullptr && ptr->unk1a == 0x1d) {
        void** v = self->unk00;
        if (FUN_140332ea0(ptr, *v, 0)) {
            if (*self->unk08 == 1U) {
                Sub_1409d2d80* p = *value;
                void* rsi;
                if (p != nullptr) {
                    rsi = FUN_1401414d0(p);
                } else {
                    rsi = nullptr;
                }
                void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(value) + 8);
                void* rax = FUN_1401e2a10();
                bool r = FUN_1401a5980(rbx, rax, rsi);
                *self->unk10 = r;
                return 0;
            }
            *self->unk10 = 1;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1409d2d80

// @f4 0x1409d2e30
namespace f4m_1409d2e30 {
struct Matrix { float v0; float v1; float v2; float v3; float v4; float v5; float v6; float v7; float v8; float v9; float v10; float v11; };
struct Object { void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; Matrix matrix; };
struct Owner {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void Method29();
    virtual void Method30();
    virtual void Method31();
    virtual void Method32();
    virtual void Method33();
    virtual void Method34();
    virtual void Method35();
    virtual void Method36();
    virtual void Method37();
    virtual void Method38();
    virtual void Method39();
    virtual void Method40();
    virtual void Method41();
    virtual void Method42();
    virtual void Method43();
    virtual void Method44();
    virtual void Method45();
    virtual void Method46();
    virtual void Method47();
    virtual void Method48();
    virtual void Method49();
    virtual void Method50();
    virtual void Method51();
    virtual void Method52();
    virtual void Method53();
    virtual void Method54();
    virtual void Method55();
    virtual void Method56();
    virtual void Method57();
    virtual void Method58();
    virtual void Method59();
    virtual void Method60();
    virtual void Method61();
    virtual void Method62();
    virtual void Method63();
    virtual void Method64();
    virtual void Method65();
    virtual void Method66();
    virtual void Method67();
    virtual void Method68();
    virtual void Method69();
    virtual void Method70();
    virtual void Method71();
    virtual void Method72();
    virtual void Method73();
    virtual void Method74();
    virtual void Method75();
    virtual void Method76();
    virtual void Method77();
    virtual void Method78();
    virtual void Method79();
    virtual void Method80();
    virtual void Method81();
    virtual void Method82();
    virtual void Method83();
    virtual void Method84();
    virtual void Method85();
    virtual void Method86();
    virtual void Method87();
    virtual void Method88();
    virtual void Method89();
    virtual void Method90();
    virtual void Method91();
    virtual void Method92();
    virtual void Method93();
    virtual void Method94();
    virtual void Method95();
    virtual void Method96();
    virtual void Method97();
    virtual void Method98();
    virtual void Method99();
    virtual void Method100();
    virtual void Method101();
    virtual void Method102();
    virtual void Method103();
    virtual void Method104();
    virtual void Method105();
    virtual void Method106();
    virtual void Method107();
    virtual void Method108();
    virtual void Method109();
    virtual void Method110();
    virtual void Method111();
    virtual void Method112();
    virtual void Method113();
    virtual void Method114();
    virtual void Method115();
    virtual void Method116();
    virtual void Method117();
    virtual void Method118();
    virtual void Method119();
    virtual void Method120();
    virtual void Method121();
    virtual void Method122();
    virtual void Method123();
    virtual void Method124();
    virtual void Method125();
    virtual void Method126();
    virtual void Method127();
    virtual void Method128();
    virtual void Method129();
    virtual void Method130();
    virtual void Method131();
    virtual void Method132();
    virtual void Method133();
    virtual void Method134();
    virtual void Method135();
    virtual void Method136();
    virtual void Method137();
    virtual void Method138();
    virtual void Method139();
    virtual Object* GetObject();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    void* fieldB8;
    void* fieldC0;
    float angle;
};
void FUN_141b92840(Matrix*, float, float, float);
void FUN_140408700(Owner*, Matrix*);
void FUN_1409d2e30(Owner* owner)
{
    Object* object = owner->GetObject();
    if (object) {
        Matrix matrix;
        FUN_141b92840(&matrix, owner->angle, 0.0f, 0.0f);
        object->matrix.v0 = matrix.v0;
        object->matrix.v1 = matrix.v1;
        object->matrix.v2 = matrix.v2;
        object->matrix.v3 = matrix.v3;
        object->matrix.v4 = matrix.v4;
        object->matrix.v5 = matrix.v5;
        object->matrix.v6 = matrix.v6;
        object->matrix.v7 = matrix.v7;
        object->matrix.v8 = matrix.v8;
        object->matrix.v9 = matrix.v9;
        object->matrix.v10 = matrix.v10;
        object->matrix.v11 = matrix.v11;
        FUN_140408700(owner, &matrix);
    }
}
}   // namespace f4m_1409d2e30

// @f4 0x1409d2f10
namespace f4m_1409d2f10 {
class TESObjectREFR;
class TESBoundObject;

// ITEM_ACQUIRE_TYPE  // src: PDB 1.10.155
enum ITEM_ACQUIRE_TYPE
{
    AQUIRE_TYPE_CONTAINER = 5
};

// ITEM_REMOVE_REASON  // src: PDB 1.10.155
enum ITEM_REMOVE_REASON
{
    IRR_STORE_IN_CONTAINER = 4
};

// BSPointerHandle<TESObjectREFR>  // src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int uiHandle;
};

// TESObjectREFR::RemoveItemData  // src: PDB 1.10.155
struct RemoveItemData
{
    // BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
    struct StackData
    {
        unsigned int uiCapacity : 31;            // 0x00
        unsigned int uiUsingInternalBuffer : 1;  // 0x00:31
        union
        {
            void* pExternal;                     // 0x08
            unsigned int uiStack[4];
        };
        BSTArrayBase base;                       // 0x18
    } stackData;                                 // 0x00

    TESBoundObject* pObject;                     // 0x20
    int iNumber;                                 // 0x28
    int eReason;                                 // 0x2c
    TESObjectREFR* pOtherContainer;              // 0x30
    void* pDropLoc;                              // 0x38
    void* pRotate;                               // 0x40
};

struct ScopedInventoryChangeMessageContext;

// PlayerCharacter::ScopedInventoryChangeMessageContext::ScopedInventoryChangeMessageContext
// src: PDB 1.10.155
void FUN_140ec2130(ScopedInventoryChangeMessageContext* apThis, bool abFlag, bool abOther);

// PlayerCharacter::ScopedInventoryChangeMessageContext  // src: PDB 1.10.155
struct ScopedInventoryChangeMessageContext
{
    bool bSuppressMessages;
    bool bSuppressAudio;

    ScopedInventoryChangeMessageContext(bool abMessages, bool abAudio)
    {
        FUN_140ec2130(this, abMessages, abAudio);
    }
};

// TESObjectREFR  // src: PDB 1.10.155
class TESObjectREFR
{
public:
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void RemoveItem(BSPointerHandle* apOutHandle, RemoveItemData* apData);  // src: PDB 1.10.155
};

// TESBoundObject  // src: PDB 1.10.155
class TESBoundObject
{
public:
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void HandleRemoveItemFromContainer(TESObjectREFR* apFromContainer);  // src: PDB 1.10.155
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
struct ItemStackAllocatorFunctor
{
    const void* pVftable;
    RemoveItemData::StackData* pAllocator;
};

extern const unsigned char DAT_142c52e70[];  // ItemStackAllocatorFunctor vftable  // src: PDB 1.10.155
extern TESObjectREFR* DAT_145aa4388;         // pPlayer.m_pObject  // src: PDB 1.10.155
extern bool DAT_145adc590;                   // InventoryUpdateData::bSuppressInventoryUpdateMessages
                                             // src: PDB 1.10.155

// PlayerCharacter::ScopedInventoryChangeMessageContext::~ScopedInventoryChangeMessageContext
// src: PDB 1.10.155
void FUN_140ec2180(ScopedInventoryChangeMessageContext* apThis);

// PlayerCharacter::AddPlayerAddItemEvent  // src: PDB 1.10.155
void FUN_140e9f220(TESObjectREFR* apPlayer, TESBoundObject* apItem, TESObjectREFR* apPlayerAgain,
                   TESObjectREFR* apFromContainer, ITEM_ACQUIRE_TYPE aeAcquireType);

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* apBase);

// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10fc0(BSTArrayBase* apBase);

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
void FUN_141b11be0(RemoveItemData::StackData* apAllocator);

// MoveItemToPlayerInventory: takes one item out of a container reference and hands it to the player.
// src: PDB 1.10.155
void FUN_1409d2f10(TESObjectREFR* arFromContainerRef, TESBoundObject* arItem, unsigned int auiStackID)
{
    TESObjectREFR* arFromContainerRefa;
    ScopedInventoryChangeMessageContext scopedMessageContext(true, false);

    DAT_145adc590 = true;
    FUN_140e9f220(DAT_145aa4388, arItem, DAT_145aa4388, arFromContainerRef, AQUIRE_TYPE_CONTAINER);

    TESObjectREFR* pPlayer = DAT_145aa4388;   // pPlayer.m_pObject
    RemoveItemData data;

    data.stackData.uiCapacity = 0;
    data.stackData.uiUsingInternalBuffer |= 1;
    FUN_141b10d00(&data.stackData.base);
    data.pOtherContainer = pPlayer;
    data.pObject = arItem;
    data.iNumber = 1;
    data.eReason = IRR_STORE_IN_CONTAINER;
    data.pDropLoc = nullptr;
    data.pRotate = nullptr;

    if (auiStackID != 0xFFFFFFFFu)
    {
        ItemStackAllocatorFunctor arFunctor;
        arFunctor.pVftable = DAT_142c52e70;
        arFunctor.pAllocator = &data.stackData;

        unsigned int uiIndex = data.stackData.base.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
            data.stackData.uiCapacity, sizeof(unsigned int));
        if (uiIndex != 0xFFFFFFFFu)
        {
            unsigned int* pElement = (data.stackData.uiUsingInternalBuffer ? data.stackData.uiStack
                                                                           : static_cast<unsigned int*>(data.stackData.pExternal)) + uiIndex;
            if (pElement != nullptr)
                *pElement = auiStackID;
        }
    }

    arFromContainerRef->RemoveItem(reinterpret_cast<BSPointerHandle*>(&arFromContainerRefa), &data);
    arItem->HandleRemoveItemFromContainer(arFromContainerRef);

    DAT_145adc590 = false;
    if (data.stackData.uiUsingInternalBuffer != 0 || data.stackData.pExternal != nullptr)
    {
        FUN_141b11be0(&data.stackData);
        data.stackData.base.size = 0;
    }
    FUN_141b10fc0(&data.stackData.base);
    FUN_140ec2180(&scopedMessageContext);
}
}   // namespace f4m_1409d2f10
