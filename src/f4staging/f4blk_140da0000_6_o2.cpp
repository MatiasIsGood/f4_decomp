// src/f4staging/f4blk_140da0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x140da6090
namespace f4m_140da6090 {
class Actor;
class bhkNPCollisionObject;
struct DamageImpactData;

struct DamageImpactEntry {
    bhkNPCollisionObject* object;
    DamageImpactData* impact;
    DamageImpactEntry* next;
};

struct ImpactIterator {
    DamageImpactEntry* current;
    DamageImpactEntry* end;

    ImpactIterator() : current(0), end(0) {}

    void Start(DamageImpactEntry* first, DamageImpactEntry* last) {
        current = first;
        end = last;
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance() {
        do
            ++current;
        while (current < end && !current->next);
    }
};

struct ProcessDamageImpactsVisitor {
    Actor* actor;
};

int FUN_140de65a0(ProcessDamageImpactsVisitor*, bhkNPCollisionObject*, DamageImpactData*);

struct DamageImpactTable {
    uint32_t unusedHeader;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unusedAlign;
    DamageImpactEntry* sentinel;
    uint64_t allocatorState;
    DamageImpactEntry* entries;
};

class bhkCharacterController {
public:
    struct Dispatch {
        void* slots[64];
        void* (*queryState)(bhkCharacterController*);
    }* dispatch;
    uint8_t controllerState[0x3e8];
    DamageImpactTable damageImpacts;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class Actor {
    uint8_t actorState[0x300];
    AIProcess* pCurrentProcess;
public:
    // src: PDB signature
    void ProcessDamageImpacts();
};

void Actor::ProcessDamageImpacts()
{
    if (!pCurrentProcess)
        return;

    bhkCharacterController* controller = pCurrentProcess->GetCharController();
    if (!controller || !controller->dispatch->queryState(controller))
        return;

    DamageImpactEntry* entries = controller->damageImpacts.entries;
    ProcessDamageImpactsVisitor visitor = { this };
    ImpactIterator it;
    if (entries)
        it.Start(entries, entries + controller->damageImpacts.capacity);

    DamageImpactEntry* stop = 0;
    if (entries)
        stop = entries + controller->damageImpacts.capacity;

    int result = 1;
    for (; it.current != stop && result == 1; it.Advance())
        result = FUN_140de65a0(&visitor, it.current->object, it.current->impact);
}
}   // namespace f4m_140da6090

// @f4 0x140da6200
namespace f4m_140da6200 {
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint32_t writerThread;
    uint32_t lockCount;
};

extern int DAT_1438cce00;
extern uint32_t DAT_1438cce04;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void FUN_141b109b0(BSReadWriteLock* lock);

struct LockGuard {
    explicit LockGuard(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    void Release() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct Extra {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Event {
    uint16_t kind;
    uint32_t id;
    void* target;
    uint8_t flag;
};

struct Owner {
    uint8_t pad00[0x28];
    uint32_t flags;
    uint8_t pad2c[0x19c];
    uint8_t list[0x258];
    Extra* extra;
    uint8_t pad428[0xc];
    BSReadWriteLock lock;
};

void FUN_1400229c0(uint32_t* out, Owner* self);
void FUN_1409c8a00(Extra* extra, Owner* self, void* p, bool flag);
void FUN_140dee080(void* list, Event* e);

void FUN_140da6200(Owner* self, void* p, bool flag)
{
    LockGuard guard(&self->lock);
    if (!self->extra) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        Extra* e = (Extra*)DAT_1438cc980.Allocate(sizeof(Extra), 0, false);
        if (e) {
            e->unk00 = 0;
            e->unk08 = 0;
            e->unk10 = 0;
        } else {
            e = 0;
        }
        self->extra = e;
    }
    FUN_1409c8a00(self->extra, self, p, flag);
    uint32_t id;
    if ((self->flags & 0x3ff) == 0) {
        id = DAT_1438cce04;
    } else {
        uint32_t tmp;
        FUN_1400229c0(&tmp, self);
        id = tmp;
    }
    Event ev;
    ev.kind = 0;
    ev.id = id;
    ev.target = p;
    ev.flag = flag;
    FUN_140dee080(self->list, &ev);
    guard.Release();
}
}   // namespace f4m_140da6200

// @f4 0x140da6310
namespace f4m_140da6310 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Item420_140da6310 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

struct Sub420_140da6310 {
    Item420_140da6310* a;
    Item420_140da6310* b;
    Item420_140da6310* c;
};

struct Msg_140da6310 {
    uint16_t type;
    uint16_t unk02;
    uint32_t id;
    void* arg2;
    uint8_t flag;
    uint8_t unk11[7];
};

extern uint32_t DAT_1438cce04;
extern "C" void FUN_1409c8b30(Sub420_140da6310* s, void* self, void* arg2);
extern "C" void FUN_1400229c0(uint32_t* out, void* self);
extern "C" void FUN_140dee080(void* sub, Msg_140da6310* msg);
extern "C" void FUN_140dba950(void* self);

struct Target_140da6310 {
    uint8_t unk00[0x28];
    uint32_t flags28;
    uint8_t unk2c[0x19c];
    uint8_t unk1c8[0x258];
    Sub420_140da6310* sub420;
    uint8_t unk428[0x0c];
    BSReadWriteLock lock;

    uint32_t GetId() {
        if ((flags28 & 0x3ff) == 0) {
            return DAT_1438cce04;
        }
        uint32_t tmp;
        FUN_1400229c0(&tmp, this);
        return tmp;
    }

    void Fn(void* arg2);
};

void Target_140da6310::Fn(void* arg2) {
    AutoWriteLock guard(&lock);
    Sub420_140da6310* s = sub420;
    if (s) {
        FUN_1409c8b30(s, this, arg2);
        uint32_t id = GetId();
        Msg_140da6310 msg;
        msg.type = 1;
        msg.id = id;
        msg.arg2 = arg2;
        msg.flag = 0;
        FUN_140dee080(unk1c8, &msg);
        Sub420_140da6310* s2 = sub420;
        if ((!s2->a || s2->a->unk10 == 0) &&
            (!s2->b || s2->b->unk10 == 0) &&
            (!s2->c || s2->c->unk10 == 0)) {
            FUN_140dba950(this);
        }
    }
}
}   // namespace f4m_140da6310

// @f4 0x140da6510
namespace f4m_140da6510 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Item420_140da6310 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

struct Sub420_140da6310 {
    Item420_140da6310* a;
    Item420_140da6310* b;
    Item420_140da6310* c;
};

struct Msg_140da6310 {
    uint16_t type;
    uint16_t unk02;
    uint32_t id;
    void* arg2;
    uint8_t flag;
    uint8_t unk11[7];
};

extern uint32_t DAT_1438cce04;
extern "C" void FUN_1409c8cf0(Sub420_140da6310* s, void* self, void* arg2);
extern "C" void FUN_1400229c0(uint32_t* out, void* self);
extern "C" void FUN_140dee080(void* sub, Msg_140da6310* msg);
extern "C" void FUN_140dba950(void* self);

struct Target_140da6310 {
    uint8_t unk00[0x28];
    uint32_t flags28;
    uint8_t unk2c[0x19c];
    uint8_t unk1c8[0x258];
    Sub420_140da6310* sub420;
    uint8_t unk428[0x0c];
    BSReadWriteLock lock;

    uint32_t GetId() {
        if ((flags28 & 0x3ff) == 0) {
            return DAT_1438cce04;
        }
        uint32_t tmp;
        FUN_1400229c0(&tmp, this);
        return tmp;
    }

    void FUN_140da6510(void* arg2);
};

void Target_140da6310::FUN_140da6510(void* arg2) {
    AutoWriteLock guard(&lock);
    Sub420_140da6310* s = sub420;
    if (s) {
        FUN_1409c8cf0(s, this, arg2);
        uint32_t id = GetId();
        Msg_140da6310 msg;
        msg.type = 1;
        msg.id = id;
        msg.arg2 = arg2;
        msg.flag = 0;
        FUN_140dee080(unk1c8, &msg);
        Sub420_140da6310* s2 = sub420;
        if ((!s2->a || s2->a->unk10 == 0) &&
            (!s2->b || s2->b->unk10 == 0) &&
            (!s2->c || s2->c->unk10 == 0)) {
            FUN_140dba950(this);
        }
    }
}
}   // namespace f4m_140da6510

// @f4 0x140da6600
namespace f4m_140da6600 {
uint64_t FUN_140e79760(uint64_t, uint64_t, uint64_t);

uint64_t FUN_140da6600(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_140e79760(value1, arg1, arg2);
        return static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    }
    return value1;
}
}   // namespace f4m_140da6600

// @f4 0x140da6640
namespace f4m_140da6640 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e797c0(Part* part);

// Passes the part on when there is one.
void FUN_140da6640(Owner* owner)
{
    if (owner->part)
        FUN_140e797c0(owner->part);
}
}   // namespace f4m_140da6640

// @f4 0x140da6660
namespace f4m_140da6660 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e79900(Part* part);

// Passes the part on when there is one.
void FUN_140da6660(Owner* owner)
{
    if (owner->part)
        FUN_140e79900(owner->part);
}
}   // namespace f4m_140da6660

// @f4 0x140da6680
namespace f4m_140da6680 {
extern "C" {
    bool FUN_140e799b0(void* param_rcx);
}

bool FUN_140da6680(void* param_rcx)
{
    
    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (FUN_140e799b0(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140da6680

// @f4 0x140da66b0
namespace f4m_140da66b0 {
void FUN_140e799f0(void *nested);

void FUN_140da66b0(void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x300);
  if (nested) {
    FUN_140e799f0(nested);
  }
}
}   // namespace f4m_140da66b0

// @f4 0x140da66d0
namespace f4m_140da66d0 {
// A counted object: the counter at +0x18 is raised while it is in use.
struct Guard140da66d0 {
    char pad00[0x18];
    uint8_t useCount;

    void FUN_140dd2100(uint32_t* result);
};

// A member at +0x110 that hands out the guarded object.
struct Holder140da66d0 {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006();
    virtual struct Guard140da66d0* Get();
};

struct Source140da66d0 {
    char pad00[0xa8];
    void* value;
};

struct Settings140da66d0 {
    char pad00[0x360];
    uint32_t flags;

    bool IsFlag1Set() const { return (flags >> 1) & 1; }
};

struct Queue140da66d0 {
    char pad00[0x1e0];
    uint32_t count;

    bool FUN_142042160(void* key);
};

void FUN_140e25d20(void* target, void* value);
void FUN_1401ac9e0(void* object);
void* FUN_14204aad0();

// The object being reset: two timers at +0x47c/+0x480.
struct Object140da66d0 {
    Source140da66d0* FUN_14006b1f0();
    void FUN_140ca6040();
    void FUN_140db7dd0();
    void FUN_140e147e0(float value);
    void FUN_140da66d0();

    char pad00[0xf8];
    void* unkF8;
    char pad100[0x110 - 0x100];
    Holder140da66d0 holder;
    char pad118[0x338 - 0x118];
    char unk338[0x47c - 0x338];
    float timer47c;
    float timer480;
};

extern Object140da66d0* DAT_1459d6fd0;
extern Settings140da66d0* DAT_145a73360;
extern Queue140da66d0* DAT_1458d0898;

// Resets the timers and dependent state; for the player it also re-applies the guarded object.
void Object140da66d0::FUN_140da66d0()
{
    timer47c = -1.0f;
    timer480 = -1.0f;
    FUN_140e25d20(unk338, FUN_14006b1f0()->value);
    FUN_140ca6040();
    if (unkF8)
        FUN_1401ac9e0(unkF8);
    FUN_140db7dd0();
    if (this == DAT_1459d6fd0 && !DAT_145a73360->IsFlag1Set()) {
        Queue140da66d0* queue = DAT_1458d0898;
        if (queue->count > 0 && !queue->FUN_142042160(FUN_14204aad0())) {
            Guard140da66d0* guard = holder.Get();
            if (guard && !(guard->useCount > 0)) {
                FUN_140e147e0(0.0f);
                Guard140da66d0* used = holder.Get();
                if (used) {
                    uint32_t result;
                    ++used->useCount;
                    used->FUN_140dd2100(&result);
                    --used->useCount;
                }
            }
        }
    }
}
}   // namespace f4m_140da66d0

// @f4 0x140da67e0
namespace f4m_140da67e0 {
void FUN_140e79a30(char*, char*);
void FUN_1409c8d30(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140da67e0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        FUN_140e79a30(value1, arg0);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x420));
    if (value3 != 0) {
        FUN_1409c8d30(value3, arg0);
    }
}
}   // namespace f4m_140da67e0

// @f4 0x140da6850
namespace f4m_140da6850 {
struct Object_140da6850;

extern uint32_t DAT_1438cce04;
void FUN_1409c8e50(void* manager, Object_140da6850* object, void* arg, uint8_t flag);
void FUN_1400229c0(uint32_t* handle, Object_140da6850* object);
void FUN_140dee080(void* queue, void* item);

struct Object_140da6850
{
    uint8_t unk00[0x28];
    uint32_t handleBits;      
    uint8_t unk2c[0x1c8 - 0x2c];
    uint8_t queue;            
    uint8_t unk1c9[0x420 - 0x1c9];
    void* manager;            
};

struct QueueItem_140da6850
{
    uint16_t kind;            
    uint16_t unk02;
    uint32_t handle;          
    void* arg;                
    uint8_t flag;             
};

void FUN_140da6850(Object_140da6850* object, void* arg, uint8_t flag)
{
    void* manager = object->manager;
    if (!manager)
        return;

    FUN_1409c8e50(manager, object, arg, flag);

    uint32_t handle;
    if ((object->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_1400229c0(&resolved, object);
        handle = resolved;
    }

    QueueItem_140da6850 item;
    item.kind = 1;
    item.handle = handle;
    item.arg = arg;
    item.flag = 0;
    FUN_140dee080(&object->queue, &item);
}
}   // namespace f4m_140da6850

// @f4 0x140da68e0
namespace f4m_140da68e0 {
// Registers a transient action-data record with the process-wide action table.
// src: RTTI (TESActionData / BGSActionData vtables)
extern "C" {
void* FUN_14006b2a0(void* self);
void FUN_14016a990(void* self, int a, void* b, void* c, uint64_t d, int e);
void FUN_141b41ca0(void* self);
void FUN_140e20fb0(void* table, void* data);
void FUN_141b41e60(void* self);
void FUN_14016a880(void* self);
extern void* DAT_145aa4710;
}

class TESActionData {
public:
    virtual void vf() {}
};

class BGSActionData {
public:
    virtual void vf() {}
};

struct ActionMember {
    void* data;
};

struct ActionData {
    void* vtable;
    char baseData[0x20];
    ActionMember unk28;
    ActionMember unk30;
    int unk38;
    __m128i unk40;
    int unk50;
    int reserved54;
    int unk58;
};

void FUN_140da68e0(void* self)
{
    void* p = FUN_14006b2a0(self);
    float fz = 0.0f;
    ActionData data;
    int zero = 0;
    FUN_14016a990(&data, zero + 2, self, *(void**)((char*)p + 0x220), zero, *(int*)&fz);
    FUN_141b41ca0(&data.unk28);
    FUN_141b41ca0(&data.unk30);
    TESActionData tes;
    void* tesVt = *(void**)&tes;
    data.unk40 = _mm_setzero_si128();
    data.vtable = tesVt;
    data.unk38 = zero;
    data.unk50 = zero;
    data.unk58 = zero;
    FUN_140e20fb0(DAT_145aa4710, &data);
    BGSActionData bgs;
    data.vtable = *(void**)&bgs;
    FUN_141b41e60(&data.unk30);
    FUN_141b41e60(&data.unk28);
    FUN_14016a880(&data);
}
}   // namespace f4m_140da68e0

// @f4 0x140da69c0
namespace f4m_140da69c0 {
class TESObjectREFR;

class Actor
{
public:
    bool PerformAction(uint32_t auiAction, TESObjectREFR* apTarget);
    void Recoil(bool abLargeRecoil);

    char pad0[0x134];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140da69c0
void Actor::Recoil(bool abLargeRecoil)
{
    if (PerformAction(abLargeRecoil ? 0x43 : 0x42, 0))
    {
        uiFlags &= ~0xC0;
        uiFlags |= ((abLargeRecoil ? 2 : 1) & 3) << 6;
    }
}
}   // namespace f4m_140da69c0

// @f4 0x140da6c90
namespace f4m_140da6c90 {
namespace BGSBodyPartDefs {
enum LIMB_ENUM { kNone = -1 };
}

class NiNode;
class NiAVObject {
public:
    NiNode* AsNode() { return Methods().asNode(this); }

private:
    struct VTable {
        void* earlierMethods[4];
        NiNode* (*asNode)(NiAVObject*);
    };
    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }
};

class BGSBodyPart {
public:
    char precedingHitGraphIndex[0x115];
    uint8_t hitGraphIndex;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class HitData {
public:
    __m128 hitPosition;
    char precedingHitLimb[0xd0 - 0x10];
    BGSBodyPartDefs::LIMB_ENUM hitLimb;
};

class hkSphere {
public:
    hkSphere(__m128 xyz, float radius)
    {
        positionAndRadius = xyz;
        positionAndRadius.m128_f32[3] = radius;
    }

private:
    __m128 positionAndRadius;
};

namespace TESHavokUtilities {
NiAVObject* GetClosestBipedAVObject(NiAVObject*, const hkSphere&, bool);
}

class BSFixedString;
class IAnimationGraphManagerHolder;
extern "C" bool FUN_14081d3f0(IAnimationGraphManagerHolder*, const BSFixedString&, int);
extern const BSFixedString DAT_1458d5300;

struct LOADED_REF_DATA {
    char precedingHavokState[0x20];
    bool havokInitialized : 1;
};

class Actor;
extern Actor* DAT_1459d6fd0;
extern BGSBodyPartData* DAT_1459da308; // Player body part data override.
extern BGSBodyPartData* DAT_1459da300; // Default body part data.
extern bool DAT_143792910; // Enables body-part hit graph updates.
extern const __m128 DAT_145ac67d0; // World-to-Havok scale.
extern const __m128 DAT_142c49380; // XYZ lane mask.
extern const float DAT_145ac66f4; // Scalar world-to-Havok scale.
extern const float DAT_142c5b754; // Search radius in world units.

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class BSHandleRefObject : public NiRefObject {};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
protected:
    NiAVObject* Get3D(bool firstPerson) const { return Methods().get3D(this, firstPerson); }
    TESRace* GetRace() const { return Methods().getRace(this); }
    bool IsHavokInitialized() const { return pLoadedData ? pLoadedData->havokInitialized : false; }

    struct VTable {
        void* earlierMethods[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        void* beforeGetRace[5];
        TESRace* (*getRace)(const TESObjectREFR*);
    };
    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }

    char precedingLoadedData[0xf0 - 0x50];
    LOADED_REF_DATA* pLoadedData;
};

class Actor : public TESObjectREFR {
public:
    void SetBodyPartHitGraphVariable(const HitData* hitData);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode* node);

private:
    BGSBodyPartData* GetBodyPartData() const;
};

inline BGSBodyPartData* Actor::GetBodyPartData() const
{
    BGSBodyPartData* data = nullptr;
    if (DAT_1459da308 && this == DAT_1459d6fd0)
        data = DAT_1459da308;
    const TESRace* race = GetRace();
    if (!data) {
        if (race)
            data = race->GetBodyPartData();
        if (!data)
            data = DAT_1459da300;
    }
    return data;
}

// src: PC_PDB_2019 0x140da6c90
void Actor::SetBodyPartHitGraphVariable(const HitData* hitData)
{
    NiAVObject* root = Get3D(false);
    const BGSBodyPartData* bodyPartData = GetBodyPartData();
    if (root && bodyPartData && hitData && DAT_143792910 && IsHavokInitialized()) {
        BGSBodyPart* part = bodyPartData->GetBodyPart(hitData->hitLimb);
        if (!part) {
            const __m128 center = _mm_and_ps(_mm_mul_ps(hitData->hitPosition, DAT_145ac67d0), DAT_142c49380);
            hkSphere sphere(center, DAT_142c5b754 * DAT_145ac66f4);
            NiAVObject* object = TESHavokUtilities::GetClosestBipedAVObject(root, sphere, false);
            if (object)
                part = bodyPartData->GetBodyPart(GetDamageLocation(object->AsNode()));
        }
        if (part)
            FUN_14081d3f0(this, DAT_1458d5300, part->hitGraphIndex);
    }
}
}   // namespace f4m_140da6c90

// @f4 0x140da6df0
namespace f4m_140da6df0 {
extern float DAT_143719a10;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140da6df0(char* arg0, uint32_t arg1)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x39C)) = arg1;
    float value1 = DAT_143719a10;
    *reinterpret_cast<float*>((arg0 + 0x3A0)) = value1;
}
}   // namespace f4m_140da6df0

// @f4 0x140da6e10
namespace f4m_140da6e10 {
extern "C" {
    void FUN_140088970(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31; 
    void* unk_field_0x100;
};

void FUN_140da6e10(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    FUN_140088970(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_140da6e10

// @f4 0x140da6e40
namespace f4m_140da6e40 {
uint64_t FUN_1400229c0(uint64_t);
uint64_t FUN_140088e30(uint64_t, uint64_t, float);
class DispatchInterface140da6e40_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint32_t DAT_1438cce04;

void FUN_140da6e40(uint64_t arg1, uint64_t arg2, float arg3)
{
    uint32_t outputValue1;
    if (!(arg2 == 0)) {
        const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!((value101 & 0x3ff) != 0)) {
            const uint32_t value301 = DAT_1438cce04;
            outputValue1 = value301;
        } else {
            FUN_1400229c0(reinterpret_cast<uintptr_t>(&outputValue1));
        }
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        FUN_140088e30(value521, reinterpret_cast<uintptr_t>(&outputValue1), arg3);
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface140da6e40_53*>(arg1)->Invoke(0x800);
    }
}
}   // namespace f4m_140da6e40

// @f4 0x140da6eb0
namespace f4m_140da6eb0 {
struct Object_140da6eb0
{
    char pad00[0x28];
    uint32_t bits;              // 0x28
};

extern uint32_t DAT_1438cce04;

void FUN_1400229c0(uint32_t* out, Object_140da6eb0* object);
bool FUN_140089110(void* target, uint32_t* id);

struct Owner_140da6eb0
{
    char pad00[0x100];
    void* target;               // 0x100

    bool FUN_140da6eb0(Object_140da6eb0* object);
};

bool Owner_140da6eb0::FUN_140da6eb0(Object_140da6eb0* object)
{
    if (object)
    {
        uint32_t id;
        if ((object->bits & 0x3ff) == 0)
            id = DAT_1438cce04;
        else
            FUN_1400229c0(&id, object);
        return FUN_140089110(target, &id);
    }
    return false;
}
}   // namespace f4m_140da6eb0
