// src/f4staging/f4blk_140dc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x140dc9040
namespace f4m_140dc9040 {
class Actor;
class BGSSoundDescriptorForm;

class BGSEquipIndex {
public:
    uint32_t index;
};

class TESObjectWEAP {
public:
    uint8_t pad00[0x1C8];
    BGSSoundDescriptorForm* idleSound;
};

struct InstanceData {
    uint8_t pad00[0x30];
    BGSSoundDescriptorForm* idleSound;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* form;
    InstanceData* instanceData;
};

class EquippedWeaponData {
public:
    void PreloadWeapon(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& inst);
    void SetupFireSounds(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& inst);
};

namespace ActorSounds {
void PlayWeaponIdleSound(const Actor& actor, BGSEquipIndex idx, const BGSSoundDescriptorForm& sound);
}

struct EquippedItem {
    BGSObjectInstanceT<TESObjectWEAP> instance;
    uint64_t pad10;
    BGSEquipIndex equipIndex;
    uint32_t pad1C;
    EquippedWeaponData* data;
};

struct Visitor {
    Actor* actor;
    const bool* playIdle;
};

uint32_t FUN_140dc9040(Visitor* self, const EquippedItem* item) {
    BGSEquipIndex idx = item->equipIndex;
    item->data->PreloadWeapon(self->actor, item->instance);
    item->data->SetupFireSounds(*self->actor, item->instance);
    if (*self->playIdle) {
        BGSSoundDescriptorForm* snd = item->instance.instanceData
                                          ? item->instance.instanceData->idleSound
                                          : item->instance.form->idleSound;
        if (snd) {
            ActorSounds::PlayWeaponIdleSound(*self->actor, idx, *snd);
        }
    }
    return 1;
}
}   // namespace f4m_140dc9040

// @f4 0x140dc90e0
namespace f4m_140dc90e0 {
struct Actor {
    void* Call510() {
        typedef void* (*Fn)(Actor*);
        return (*(Fn**)(this))[0x510 / 8](this);
    }
    void Call768(void* a, uint32_t b) {
        typedef void (*Fn)(Actor*, void*, uint32_t);
        (*(Fn**)(this))[0x768 / 8](this, a, b);
    }
};

struct Functor {
    Actor* actor;
};

struct Tag4 {
    uint32_t v;
};

extern "C" uint32_t FUN_140dc90e0(const Functor* self, uint32_t kind, uint32_t unused, Tag4 arg4) {
    (void)unused;
    if (kind >= 9 && kind <= 11) {
        typedef void* (*Fn510)(Actor*);
        typedef void (*Fn768)(Actor*, void*, Tag4);
        void** vt = *reinterpret_cast<void***>(self->actor);
        void* p = reinterpret_cast<Fn510>(vt[0x510 / 8])(self->actor);
        reinterpret_cast<Fn768>(vt[0x768 / 8])(self->actor, p, arg4);
    }
    return 1;
}
}   // namespace f4m_140dc90e0

// @f4 0x140dc9140
namespace f4m_140dc9140 {
// Reasoned: passes the owner's value to the target (virtual at 0x168).
class FUN_140dc9140_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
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
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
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
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void Receive(void* value); // 0x168
};

struct FUN_140dc9140_Owner
{
    void* value;
};

int32_t FUN_140dc9140(FUN_140dc9140_Owner* owner, FUN_140dc9140_Target* target)
{
    target->Receive(owner->value);
    return 0;
}
}   // namespace f4m_140dc9140

// @f4 0x140dc9170
namespace f4m_140dc9170 {
struct Object_140dc9170
{
    char pad00[0x18];
    uint16_t low : 3;       // 0x18
    uint16_t busy : 1;
    uint16_t rest : 12;
};

void FUN_141d7f490(Object_140dc9170* object);

int FUN_140dc9170(void* unused, Object_140dc9170* object)
{
    bool wasBusy = object->busy;
    object->busy = 1;
    FUN_141d7f490(object);
    if (wasBusy)
        object->busy = 1;
    else
        object->busy = 0;
    return 0;
}
}   // namespace f4m_140dc9170

// @f4 0x140dc91d0
namespace f4m_140dc91d0 {
extern "C" void FUN_141d7f490();

struct Object
{
    uint8_t unknown000[0x18];
    uint16_t unknown018 : 3;
    uint16_t flag018 : 1;
    uint16_t unknown019 : 12;
};

int FUN_140dc91d0(Object* object)
{
    uint8_t wasSet = object->flag018;
    object->flag018 = 1;
    FUN_141d7f490();
    if (wasSet)
    {
        object->flag018 = 1;
        return 0;
    }
    object->flag018 = 0;
    return 0;
}
}   // namespace f4m_140dc91d0

// @f4 0x140dc9270
namespace f4m_140dc9270 {
extern void* DAT_14382a4d0;

struct ValueArray_140dc9270 {
    uint32_t* items;                 
    int32_t size;                    
    uint32_t sizeAndFlags;           
};

struct SourceInfo_140dc9270 {
    uint32_t flags;                  
};

struct ResultObject_140dc9270 {
    void* unk00;                     
    uint8_t flag08;                  
    uint8_t flag09;                  
    uint16_t unk0a;                  
    uint32_t unk0c;                  
    ValueArray_140dc9270* values;    
};

void FUN_141d7f7c0(void* context, uint32_t* value);
bool FUN_140debcb0(void* handle, uint32_t value);
SourceInfo_140dc9270* FUN_141d80640(void* context, uint32_t* out);
void FUN_1414d7200(void* lock, ValueArray_140dc9270* array, uint32_t itemSize);

int FUN_140dc9270(ResultObject_140dc9270* result, void* context)
{
    uint32_t value;
    uint32_t infoStorage;

    FUN_141d7f7c0(context, &value);
    if (FUN_140debcb0(result->unk00, value))
        return 0;

    SourceInfo_140dc9270* info = FUN_141d80640(context, &infoStorage);
    if (((uint8_t)(info->flags >> 14) & 1) != 0)
        return 0;

    if (result->flag08 || result->flag09) {
        SourceInfo_140dc9270* other = FUN_141d80640(context, &infoStorage);
        if ((other->flags & 0x1f00) == 0x1400)
            return 0;
    }

    ValueArray_140dc9270* array = result->values;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    uint32_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = value;
    ++array->size;

    return 0;
}
}   // namespace f4m_140dc9270

// @f4 0x140dc9340
namespace f4m_140dc9340 {
void FUN_140d5b120(char*, char*, char*, uint32_t, uint8_t);
extern char* DAT_145ac64f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc9340(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value3 = *reinterpret_cast<char**>(arg0);
        char* value4 = DAT_145ac64f0;
        FUN_140d5b120(value4, value3, value1, value2, 0x0);
    }
    return 1;
}
}   // namespace f4m_140dc9340

// @f4 0x140dc9390
namespace f4m_140dc9390 {
// Handles the simple node kinds of an event.  src: reasoned name
extern "C" void FUN_140dbb0d0(void* object, uint32_t value);

// Initialises the node payload from the event.  src: reasoned name
extern "C" void FUN_1402f7b50(void* payload, void* node, void* owner);

// Runs the secondary event step.  src: reasoned name
extern "C" void FUN_14040a190(void* object, uint32_t value);

// A reference-counted object with a deleting slot.  src: reasoned name
struct RefObject {
    virtual void Delete(uint32_t flags);  // 0x00
    volatile long refCount;               // 0x08
};

// The node payload built for the complex case.  src: reasoned name
struct NodePayload {
    void* node;        // 0x00
    RefObject* ref;    // 0x08
};

// The virtual table entry used for the complex case.  src: reasoned name
struct ObjectVTable {
    void* unknown[0xa6];
    void (*Dispatch)(void* object, NodePayload* payload, uint32_t value, bool flag);  // 0x530
};

// The event target object.  src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x00
};

// The event node: its kind byte sits at 0x1a.  src: reasoned name
struct EventNode {
    uint8_t pad00[0x1a];
    uint8_t kind;  // 0x1a
};

// The event being handled.  src: reasoned name
struct Event {
    EventNode* node;     // 0x00
    void* owner;         // 0x08
    uint8_t pad10[0x08];
    uint32_t value;      // 0x18
};

// Runs the event against the target object.  src: reasoned name
int32_t Event_Apply(Object** target, Event* event)
{
    EventNode* node = event->node;
    int32_t kind = node->kind;

    switch (kind) {
    case 0x22:
        FUN_140dbb0d0(*target, event->value);
        break;

    case 0x2b: {
        NodePayload payload;
        FUN_1402f7b50(&payload, node, event->owner);
        (*target)->vtable->Dispatch(*target, &payload, event->value, true);

        RefObject* ref = payload.ref;
        if (ref != NULL) {
            if (_InterlockedDecrement(&ref->refCount) == 0)
                ref->Delete(1);
        }

        FUN_14040a190(*target, event->value);
        break;
    }
    }

    return 1;
}
}   // namespace f4m_140dc9390

// @f4 0x140dc95b0
namespace f4m_140dc95b0 {
class NiNode;
class NiCollisionObject;
class NiExtraData;
class NiTimeController;
class TESObjectREFR;
class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: RTTI
class hknpBSWorld
{
public:
    void FUN_141d6d890();
    void FUN_141d6d8b0();
    void FUN_141d6d8d0();
    void FUN_141d6d8f0();
};

// src: RTTI and modding community
class NiObject
{
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;
};

// src: modding community
class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

// src: modding community
class NiMatrix3
{
public:
    __declspec(align(16)) NiPoint3 m_kRow0;
    __declspec(align(16)) NiPoint3 m_kRow1;
    __declspec(align(16)) NiPoint3 m_kRow2;
};

// src: modding community
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: modding community
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: RTTI and modding community
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer&);
    ~NiPointer();

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

private:
    T* m_pObject;
};

// src: modding community
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uiFlags;
    TESObjectREFR* m_pUserData;
    float m_fFadeAmount;
    uint32_t m_uiLastUpdatedFrameCounter;
};

// src: RTTI and modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    // src: reasoned name for checked slot access
    bool TryGetAt(unsigned int index, const T*& slot) const
    {
        if (index < m_usSize)
        {
            slot = &m_pBase[index];
            return true;
        }
        return false;
    }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: PC_PDB_2019 0x140dc95b0
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: modding community
class BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lockValue;
};

// src: PC_PDB_2019 0x140dc95b0
class bhkWorld : public NiObject
{
public:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    struct
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: reasoned from the collision traversal and its enable flag
struct CollisionEnabledVisitor
{
    bool enabled;
};

void FUN_140dddfc0(NiAVObject* root, const CollisionEnabledVisitor& visitor) throw();

// src: PC_PDB_2019 0x141d8bcd0
namespace bhkUtilFunctions
{
bool RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// src: modding community
namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
};
}

// Set when the current thread can skip marking the physics world.
extern __declspec(thread) bool DAT_146a8d539;

// src: PC_PDB_2019 0x140064d40
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        READ,
        WRITE,
        ALREADY_MARKED,
    };

    bhkAutoWorldMark(const bhkWorld* world, MarkType markType) : m_world(nullptr), m_markType(markType)
    {
        if (!DAT_146a8d539)
        {
            m_world = world ? world->spWorldNP.val() : nullptr;
            if (world && m_world)
            {
                if (m_markType == READ)
                    m_world->FUN_141d6d8d0();
                else
                    m_world->FUN_141d6d890();
            }
        }
        else
        {
            m_markType = ALREADY_MARKED;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (hknpBSWorld* world = m_world)
        {
            if (m_markType == READ)
                world->FUN_141d6d8f0();
            else
                world->FUN_141d6d8b0();
        }
    }

private:
    hknpBSWorld* m_world;
    MarkType m_markType;
};

namespace
{
// src: PC_PDB_2019 0x140dc95b0
bool RemoveCollisionFromChildren(const bhkWorld* apWorld, NiNode& arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    bool removed = false;
    if (aeLimb != BGSBodyPartDefs::LIMB_TORSO)
    {
        const auto& children = arParent.m_kChildren;
        const NiPointer<NiAVObject>* slot;
        for (unsigned int index = 0; children.TryGetAt(index, slot); ++index)
        {
            const NiPointer<NiAVObject>& child = *slot;
            if (child && child->m_spCollisionObject)
            {
                bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
                removed = true;
            }
        }

        bhkAutoWorldMark mark(apWorld, bhkAutoWorldMark::WRITE);
        FUN_140dddfc0(&arParent, CollisionEnabledVisitor());
    }
    return removed;
}
}
}   // namespace f4m_140dc95b0

// @f4 0x140dc96b0
namespace f4m_140dc96b0 {
extern "C" {
    void FUN_141d8bcd0(void* param);
}

struct TargetObject {
    void* vtable;
    uint8_t unk_field_08[248];
    uint64_t unk_field_100;
};

struct FlaggedObject {
    void* vtable;
    uint8_t unk_field_08[8];
    uint8_t flag_10;
};

int32_t FUN_140dc96b0(FlaggedObject* self, TargetObject* target) {
    if (target->unk_field_100 != 0) {
        FUN_141d8bcd0(target);
        uint8_t* vtable_ptr = (uint8_t*)self->vtable;
        vtable_ptr[0] = 1;
    }
    return 1;
}
}   // namespace f4m_140dc96b0

// @f4 0x140dc96f0
namespace f4m_140dc96f0 {
extern "C" void FUN_141d80640(void* self, void* out);

extern "C" int FUN_140dc96f0(void* self, void* obj)
{
    if (obj != nullptr) {
        uint32_t flags;
        FUN_141d80640(obj, &flags);
        void** vtable = *reinterpret_cast<void***>(obj);
        flags |= 0x4000U;
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
        fn(obj, flags);
    }
    return 0;
}
}   // namespace f4m_140dc96f0

// @f4 0x140dc9740
namespace f4m_140dc9740 {
extern "C" void FUN_141d80640(void* self, uint32_t* out);

extern "C" uint32_t FUN_140dc9740(void* self)
{
    if (self != nullptr) {
        uint32_t flags;
        FUN_141d80640(self, &flags);
        flags |= 0x4000U;
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
        fn(self, flags);
    }
    return 0;
}
}   // namespace f4m_140dc9740
