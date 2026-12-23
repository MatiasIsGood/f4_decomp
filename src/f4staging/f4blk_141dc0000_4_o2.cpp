// src/f4staging/f4blk_141dc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x141dc4000
namespace f4m_141dc4000 {
struct UnknownBlock_141dc4000
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
};

struct Object_141dc4000
{
    UnknownBlock_141dc4000 unk000; 
    UnknownBlock_141dc4000 unk040; 
    UnknownBlock_141dc4000 unk080; 
    UnknownBlock_141dc4000 unk0c0; 
    UnknownBlock_141dc4000 unk100; 
    UnknownBlock_141dc4000 unk140; 
    UnknownBlock_141dc4000 unk180; 
    UnknownBlock_141dc4000 unk1c0; 
    UnknownBlock_141dc4000 unk200; 
    UnknownBlock_141dc4000 unk240; 
    UnknownBlock_141dc4000 unk280; 
    UnknownBlock_141dc4000 unk2c0; 
    UnknownBlock_141dc4000 unk300; 
    UnknownBlock_141dc4000 unk340; 
    UnknownBlock_141dc4000 unk380; 
    UnknownBlock_141dc4000 unk3c0; 
    UnknownBlock_141dc4000 unk400; 
    uint32_t unk440; 
    uint32_t count; 
    uint32_t other; 
};

struct Handle_141dc4000
{
    uint32_t kind : 7;    
    uint32_t unk07 : 9;   
    uint32_t index : 16;  
};

struct Argument_141dc4000
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint32_t unk30; 
    Handle_141dc4000 handle; 
};

void FUN_141dc4000(Object_141dc4000* object, void* unused, Argument_141dc4000* arg)
{
    Handle_141dc4000 handle = arg->handle;
    uint32_t count = object->count;

    if (count == 0)
        return;

    if (handle.kind != 0x1e)
        return;

    uint32_t other = object->other;
    if (other != 0 && handle.index != other)
        return;

    object->count = count - 1;
}
}   // namespace f4m_141dc4000

// @f4 0x141dc4040
namespace f4m_141dc4040 {
void FUN_141d9c330(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_141dc4040(unsigned __int64 auiArg0, void*, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_141d9c330(auiArg0 + 0x10, auiArg2, auiArg3);
}
}   // namespace f4m_141dc4040

// @f4 0x141dc4060
namespace f4m_141dc4060 {
// src: RTTI
class hknpBSWorld;
// src: symbol map
struct hknpBodyId {
    uint32_t serialAndIndex;
};

// src: PC_PDB_2019 0x141dc4060
class hkContactPoint {
public:
    __m128 m_position;
    __m128 m_separatingNormal;
};

// src: RTTI
class hknpCharacterProxy {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    hknpBodyId m_bodyId;
    uint32_t m_collisionFilterInfo;
    hknpBSWorld* m_world;
};

// src: PC_PDB_2019 0x141d9b700
class bhkCharacterController {
public:
    static void* FindBSReference(unsigned int filter, const hknpBSWorld* world, const hknpBodyId& bodyId);  // src: PC_PDB_2019 0x141d9b700
    void HandleBumpedCharacter(bhkCharacterController& other, const hkContactPoint& contact);  // src: PC_PDB_2019 0x141d9c080

    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448;
};

// Heap block of an array whose items are 16-byte aligned.  src: PC_PDB_2019 0x1402be080
template <unsigned int ALIGN>
struct BSTAlignedHeapArrayAllocator : public BSTArrayHeapAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };
};

// One bump between two characters, kept for later.
struct DeferredBump_141dc4060 {
    DeferredBump_141dc4060(__m128 position, __m128 separatingNormal, bhkCharacterController* controller, void* otherRef)
        : position(position), separatingNormal(separatingNormal), controller(controller), otherRef(otherRef) {}

    __m128 position;
    __m128 separatingNormal;
    bhkCharacterController* controller;
    void* otherRef;
};

// The deferred commands of one thread: an aligned array of bumps.
struct DeferredCommands_141dc4060 {
    BSTAlignedHeapArrayAllocator<16> allocator;
    BSTArrayBase base;
};

// src: RTTI
class hknpCharacterProxyListener {
public:
    virtual ~hknpCharacterProxyListener();
    uint64_t pad8;
};

class CollisionHandler_141dc4060 {
public:
    virtual ~CollisionHandler_141dc4060();
    virtual void OnBump(bhkCharacterController* controller, void* otherRef);
};

extern CollisionHandler_141dc4060* DAT_145ad2f70;

// src: RTTI
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    virtual void characterInteractionCallback(hknpCharacterProxy*, hknpCharacterProxy* apOtherProxy, const hkContactPoint& arContact);

    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8, unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778, unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8, unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0;
    DeferredCommands_141dc4060* pDeferredCommands;
};

// src: PC_PDB_2019 0x141dc4060
void bhkCharProxyController::characterInteractionCallback(hknpCharacterProxy*, hknpCharacterProxy* apOtherProxy, const hkContactPoint& arContact)
{
    hknpBodyId bodyId = apOtherProxy->m_bodyId;
    void* otherRef = bhkCharacterController::FindBSReference(1001, apOtherProxy->m_world, bodyId);
    DeferredCommands_141dc4060* commands = pDeferredCommands;
    if (commands) {
        DeferredBump_141dc4060 bump(arContact.m_position, arContact.m_separatingNormal, this, otherRef);
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&commands->allocator);
        uint32_t index = commands->base.AddUninitialized(functor, commands->allocator.capacity, sizeof(DeferredBump_141dc4060));
        if (index != 0xFFFFFFFF) {
            new (&static_cast<DeferredBump_141dc4060*>(commands->allocator.data)[index]) DeferredBump_141dc4060(bump.position, bump.separatingNormal, bump.controller, bump.otherRef);
        }
    } else {
        HandleBumpedCharacter(*static_cast<bhkCharacterController*>(otherRef), arContact);
        if (DAT_145ad2f70) {
            DAT_145ad2f70->OnBump(this, otherRef);
        }
    }
}
}   // namespace f4m_141dc4060

// @f4 0x141dc4160
namespace f4m_141dc4160 {
// Types and callees used by bhkCharProxyController::triggerVolumeInteractionCallback.
// The shared headers do not define them yet, so only what this function needs is declared.

class hknpWorld;
class hknpCharacterProxy;
class hknpEventSignal;
class hknpEventHandlerInput;
class hknpEvent;
class hknpThreadSafetyCheck;

struct hknpBodyIdBaseDiscriminant;

// hknpBodyId: hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant> (PDB 1.10.155)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    hknpBodyId(int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
};

hknpWorld* FUN_141d7f880(void* collisionObject);                                         // bhkNPCollisionObject::AccessWorld
void FUN_1414b2500(hknpThreadSafetyCheck* check);                                        // hknpThreadSafetyCheck::acquireReadAccess
void FUN_1414b2640(hknpThreadSafetyCheck* check);                                        // hknpThreadSafetyCheck::releaseReadAccess
hknpEventSignal* FUN_1414c1bb0(hknpWorld* world, int eventType, hknpBodyId bodyId);      // hknpWorld::getEventSignal
void FUN_141774420(hknpEventSignal* signal, const hknpEventHandlerInput* input, const hknpEvent* event);
unsigned int FUN_141dc7690(void* array, const void* item);

// hknpCharacterProxy: only the body handle is read.
class hknpCharacterProxy
{
public:
    char pad0[0x30];
    hknpBodyId m_bodyId;   // 0x30
};

class hknpThreadSafetyCheck
{
public:
    char pad0[0x18];
};

typedef hkFlags<unsigned char, unsigned char> hknpBodyFlags;

// hknpBody: the element stride (0x90) and the flags byte (0x40) are what the code reads.
class hknpBody
{
public:
    char pad0[0x40];
    hknpBodyFlags m_flags;   // 0x40
    char pad1[0x90 - 0x41];
};

class hknpBodyManager
{
public:
    hkArray<hknpBody> m_bodies;   // 0
};

class hknpWorld
{
public:
    char pad0[0x20];
    hknpBodyManager m_bodyManager;                      // 0x20
    char pad1[0x690 - 0x20 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;          // 0x690

    struct ReadAccessGuard
    {
        hknpThreadSafetyCheck* m_check;
        explicit ReadAccessGuard(hknpThreadSafetyCheck* check) : m_check(check) { FUN_1414b2500(m_check); }
        ~ReadAccessGuard() { FUN_1414b2640(m_check); }
    };

    inline hkBool32 isBodyValid(hknpBodyId id)
    {
        ReadAccessGuard guard(&m_threadSafetyCheck);
        return id.isValid()
            && id.value() < static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity())
            && m_bodyManager.m_bodies[id.value()].m_flags.get(3) != 0;
    }
};

class hknpEventSignal
{
public:
    struct
    {
        unsigned __int64 m_ptrAndInt;
    } m_slots;
    bool hasSlots() const { return (m_slots.m_ptrAndInt & ~3) != 0; }
    void fire(const hknpEventHandlerInput& input, const hknpEvent& ev) { FUN_141774420(this, &input, &ev); }
};

// hknpEvent : hkCommand (PDB 1.10.155 layout)
class hknpEvent
{
public:
    unsigned short m_sizePaddedTo16;    // 0x00
    unsigned char m_filterBits;         // 0x02
    unsigned char m_primaryType;        // 0x03
    unsigned short m_secondaryType;     // 0x04
};

class hknpBinaryBodyEvent : public hknpEvent
{
public:
    hknpBodyId m_bodyIds[2];            // 0x08
};

class hknpTriggerEvent : public hknpBinaryBodyEvent
{
public:
    enum Source
    {
        SOURCE_CHARACTER = 1   // src: reasoned (the stored value)
    };
    enum Status
    {
        STATUS_UNKNOWN = 0
    };

    hkEnum<Source, unsigned char> m_source;    // 0x10
    hkEnum<Status, unsigned char> m_status;    // 0x11
    unsigned int m_shapeKeys[2];
    hknpTriggerEvent(hknpBodyId body0, hknpBodyId body1, Source src, Status st)
    {
        m_sizePaddedTo16 = 32;
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = 0;
        m_bodyIds[0] = body0;
        m_bodyIds[1] = body1;
        m_source = src;
        m_status = st;
        m_shapeKeys[0] = 0xffffffff;
        m_shapeKeys[1] = 0xffffffff;
    }               // 0x14
};

class hknpEventHandlerInput
{
public:
    hknpWorld* m_world;                                  // 0x00
    void* m_solverData;                                  // 0x08
    void* m_commandWriter;                               // 0x10
    void* m_simulationThreadContext;                     // 0x18
    unsigned int m_bodiesAreReversed;
    hknpEventHandlerInput(hknpWorld* w) : m_world(w), m_bodiesAreReversed(0) {}                    // 0x20
};

namespace bhkCharProxyManager
{
    class TriggerVolumeEventCmd
    {
    public:
        hknpBodyId triggerBodyId;       // 0x00
        hknpBodyId characterBodyId;     // 0x04
        unsigned int status;           // 0x08
        hknpWorld* world;              // 0x10
    };

    class ThreadLocalCharRBDeferredCmds
    {
    public:
        class DeferredCmdArray
        {
        public:
            char pad0[8];
        };
        char pad0[0x30];
        DeferredCmdArray TriggerVolumeEventCmdA;   // 0x30
    };
}

// bhkCharacterController is reached at offset 0x10 of the controller; only its
// address is passed on.
class bhkCharacterController
{
public:
    char pad0[0x10];
};

// bhkCharacterProxy: the smart pointer to the Havok proxy at offset 0x10.
class bhkCharacterProxy
{
public:
    char pad0[0x10];
    hknpCharacterProxy* spProxyNP;   // 0x10
};

class bhkCharProxyController
{
public:
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxy* proxy, hknpBodyId triggerBodyId,
                                                  unsigned int status, hknpTriggerEvent::Status cmd);

    char pad0[0x10 - sizeof(void*)];    // vtable pointer, then the listener data
    bhkCharacterController controller; // 0x10
    char pad1[0x470 - 0x10 - sizeof(bhkCharacterController)];
    bhkCharacterProxy Proxy;           // 0x470
    char pad2[0x8b8 - 0x470 - sizeof(bhkCharacterProxy)];
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;   // 0x8b8
};

// src: PC_PDB_2019 0x141dc4160
void bhkCharProxyController::triggerVolumeInteractionCallback(const hknpCharacterProxy* proxy, hknpBodyId triggerBodyId,
                                                              unsigned int status, hknpTriggerEvent::Status cmd)
{
    if (hknpWorld* world = FUN_141d7f880(&this->controller))
    {
        hknpBodyId characterBodyId = this->Proxy.spProxyNP ? this->Proxy.spProxyNP->m_bodyId : hknpBodyId(0x7fffffff);
        if (characterBodyId.isValid() && world->isBodyValid(characterBodyId) &&
            triggerBodyId.isValid() && world->isBodyValid(triggerBodyId))
        {
            if (bhkCharProxyManager::ThreadLocalCharRBDeferredCmds* deferredCommands = this->pDeferredCommands)
            {
                bhkCharProxyManager::TriggerVolumeEventCmd event = { triggerBodyId, characterBodyId, static_cast<unsigned int>(cmd), world };
                FUN_141dc7690(&deferredCommands->TriggerVolumeEventCmdA, &event);
            }
            else
            {
                hknpEventSignal* eventSignal = FUN_1414c1bb0(world, 0, triggerBodyId);
                if (eventSignal->hasSlots())
                {
                    hknpTriggerEvent event(triggerBodyId, characterBodyId, hknpTriggerEvent::SOURCE_CHARACTER, cmd);
                    hknpEventHandlerInput input(world);
                    eventSignal->fire(input, event);
                }
            }
        }
    }
}
}   // namespace f4m_141dc4160

// @f4 0x141dc4890
namespace f4m_141dc4890 {
// src: PC_PDB_2019 0x141dc4890

struct bhkCharacterController;
struct bhkCharRigidBodyController;
struct hknpCharacterProxy;
struct hknpObjectInteraction;
struct hknpWorld;

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline hknpBodyId(const hknpBodyId& other) : m_value(other.m_value) {}
    __forceinline explicit hknpBodyId(unsigned int i) : m_value(i) {}
    unsigned int m_value;
};

struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpCharacterRigidBodyContactPointInfo
{
    hkContactPoint m_contactPoint;
    hknpBodyId m_otherBodyId;
    unsigned int m_characterShapeKey;
    float m_stickyFactor;
    unsigned int m_otherBodyShapeKey;
    unsigned char m_contactType;
    unsigned char m_debugWasOtherBodyRemoved;
};

// The command an event is replayed as, and the trigger event itself.  src: PDB 1.10.155
enum hkCommandPrimaryType
{
    TYPE_DEBUG_DISPLAY = 0,
    TYPE_PHYSICS_API = 1,
    TYPE_PHYSICS_INTERNAL = 2,
    TYPE_PHYSICS_EVENTS = 3,
    TYPE_DESTRUCTION_API = 4,
    TYPE_DESTRUCTION_INTERNAL = 5,
    TYPE_DESTRUCTION_EVENTS = 6,
};

struct hkCommand
{
    __forceinline hkCommand(hkCommandPrimaryType type, unsigned short subType, int sizeInBytes)
    {
        m_sizePaddedTo16 = (unsigned short)((sizeInBytes + 15) & ~15);
        m_filterBits = 0;
        m_primaryType = type;
        m_secondaryType = subType;
    }
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<hkCommandPrimaryType, unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};

struct __declspec(align(8)) hknpEvent : hkCommand
{
    __forceinline hknpEvent(int subType, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, (unsigned short)subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : hknpEvent
{
    __forceinline hknpBinaryBodyEvent(int subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB) : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpTriggerEvent : hknpBinaryBodyEvent
{
    enum Source
    {
        SOURCE_BROAD_PHASE = 0,
        SOURCE_NARROW_PHASE = 1,
        SOURCE_CONTACT_SOLVER = 2,
    };

    enum Status
    {
        STATUS_ENTERED = 0,
        STATUS_EXITED = 1,
        STATUS_UPDATED = 2,
    };

    __forceinline hknpTriggerEvent(const hknpBodyId& bodyIdA, unsigned int shapeKeyA, const hknpBodyId& bodyIdB, unsigned int shapeKeyB, Status status)
        : hknpBinaryBodyEvent(0, sizeof(hknpTriggerEvent), bodyIdA, bodyIdB)
    {
        m_source = SOURCE_NARROW_PHASE;
        m_status = status;
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }

    hkEnum<Source, unsigned char> m_source;
    hkEnum<Status, unsigned char> m_status;
    unsigned int m_shapeKeys[2];
};

struct hknpEventHandlerInput
{
    hknpWorld* m_world;
    void* m_solverData;
    void* m_commandWriter;
    void* m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};

struct hkSlot;
struct hkPtrAndInt
{
    unsigned __int64 m_ptrAndInt;

    const hkSlot* qSlot() const { return reinterpret_cast<const hkSlot*>(~(unsigned __int64)3 & m_ptrAndInt); }
};

struct hkSignal
{
    hkPtrAndInt m_slots;
};

struct hknpEventSignal : hkSignal
{
};

// One command array per deferred command type, and the set of arrays of one thread.
template <class T>
struct DeferredCmdArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const T* begin() const
    {
        if (!size)
            return nullptr;

        return static_cast<const T*>(data);
    }

    const T* end() const
    {
        if (0 == size)
            return nullptr;

        return static_cast<const T*>(data) + size;
    }
};

struct HandleBumpedCharacterCmd
{
    hkContactPoint ContactPoint;
    bhkCharacterController* pMyController;
    bhkCharacterController* pOtherController;
};

struct __declspec(align(16)) AddDynamicBodyContactCmd
{
    hknpCharacterRigidBodyContactPointInfo ContactPoint;
    bhkCharRigidBodyController* pOtherController;
};

struct TriggerVolumeEventCmd
{
    hknpBodyId TriggerBodyId;
    hknpBodyId OtherBodyId;
    hknpTriggerEvent::Status eStatus;
    hknpWorld* pPhysicsWorld;
};

struct DeferredHkObjectInteractionsCmd
{
    hknpCharacterProxy* pHkCharacterProxy;
    hkArray<hknpObjectInteraction, hkContainerHeapAllocator> ObjectInteractionsA;
};

struct ThreadLocalCharRBDeferredCmds
{
    DeferredCmdArray<HandleBumpedCharacterCmd> HandleBumpedCharacterCmdA;
    DeferredCmdArray<AddDynamicBodyContactCmd> AddDynamicBodyContactCmdA;
    DeferredCmdArray<TriggerVolumeEventCmd> TriggerVolumeEventCmdA;
    DeferredCmdArray<DeferredHkObjectInteractionsCmd> DeferredHkObjectInteractionsCmdA;
};

class bhkCharacterCollisionHandler
{
public:
    virtual void sub_0();
    virtual void HandleCharacterCollision(bhkCharacterController* apController, bhkCharacterController* apOther);
};

extern "C" bhkCharacterCollisionHandler* DAT_145ad2f70;

void FUN_141d9c080(bhkCharacterController* apController, bhkCharacterController* apOther, const hkContactPoint* apContactPoint);
void FUN_141dca470(bhkCharRigidBodyController* apController, const hknpCharacterRigidBodyContactPointInfo* apContactPoint);
hknpEventSignal* FUN_1414c1bb0(hknpWorld* apWorld, int aeEventType, unsigned int aBodyId);
void FUN_141774420(hknpEventSignal* apSignal, const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
void FUN_141a6dfc0(hknpCharacterProxy* apProxy, const hkArray<hknpObjectInteraction, hkContainerHeapAllocator>* apInteractions);

void FUN_141dc4890(const DeferredCmdArray<ThreadLocalCharRBDeferredCmds>* apDeferredCommandsA)
{
    for (const ThreadLocalCharRBDeferredCmds& rCmd : *apDeferredCommandsA)
    {
        for (const HandleBumpedCharacterCmd& rBumped : rCmd.HandleBumpedCharacterCmdA)
        {
            FUN_141d9c080(rBumped.pMyController, rBumped.pOtherController, &rBumped.ContactPoint);

            if (DAT_145ad2f70)
                DAT_145ad2f70->HandleCharacterCollision(rBumped.pMyController, rBumped.pOtherController);
        }

        for (const AddDynamicBodyContactCmd& rBodyContact : rCmd.AddDynamicBodyContactCmdA)
            FUN_141dca470(rBodyContact.pOtherController, &rBodyContact.ContactPoint);

        for (const TriggerVolumeEventCmd& rTrigger : rCmd.TriggerVolumeEventCmdA)
        {
            hknpEventSignal* pEventSignal = FUN_1414c1bb0(rTrigger.pPhysicsWorld, 0, rTrigger.TriggerBodyId.m_value);

            if (pEventSignal->m_slots.qSlot())
            {
                hknpTriggerEvent event(rTrigger.TriggerBodyId, 0xFFFFFFFF, rTrigger.OtherBodyId, 0xFFFFFFFF, rTrigger.eStatus);

                hknpEventHandlerInput input;
                input.m_world = rTrigger.pPhysicsWorld;
                input.m_bodiesAreReversed = 0;

                FUN_141774420(pEventSignal, input, event);
            }
        }

        for (const DeferredHkObjectInteractionsCmd& rInteraction : rCmd.DeferredHkObjectInteractionsCmdA)
            FUN_141a6dfc0(rInteraction.pHkCharacterProxy, &rInteraction.ObjectInteractionsA);
    }
}
}   // namespace f4m_141dc4890

// @f4 0x141dc4d50
namespace f4m_141dc4d50 {
// src: RTTI
class hknpBSCharacterProxy {
public:
    // hknpBSCharacterProxy::clearOverlappingTriggers(void)  // src: modding community (Buffout 4 PDB)
    void FUN_141dc8c90();
};

// src: RTTI
class bhkCharProxyController {
public:
    void ClearOverlappingTriggers();

    uint8_t pad000[0x480];
    hknpBSCharacterProxy* hknpBSCharacterProxy;
};

// Forwards to the hknpBSCharacterProxy when there is one.  src: modding community (Buffout 4 PDB)
void bhkCharProxyController::ClearOverlappingTriggers()
{
    if (hknpBSCharacterProxy) {
        hknpBSCharacterProxy->FUN_141dc8c90();
    }
}
}   // namespace f4m_141dc4d50

// @f4 0x141dc4d70
namespace f4m_141dc4d70 {
// NiPointer<T>: a single pointer to a reference-counted object.
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// The engine's array of pointers on the scrap heap: the allocator, then the count.
template <class T>
class BSScrapArray
{
public:
    BSScrapArrayAllocator alloc;    // +0x00 heap, +0x08 data, +0x10 capacity
    uint32_t size;                  // +0x18
};

class bhkCharProxyController
{
public:
    static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxyA);

    // The proxy's reference-counted base sits at +0x10.
    uint8_t pad_0000[0x10];
    NiRefObject ref;                // +0x10
};

extern BSSpinLock DAT_1465653f8;
extern uint32_t DAT_143855000;      // the small array's flags
extern uint64_t DAT_143855008;      // its first entry: the inline buffer, or the heap pointer
extern uint32_t DAT_1438550a8;      // its size

extern "C" void FUN_141dc8860(BSScrapArray<NiPointer<bhkCharProxyController> >* ar, uint32_t count);

// src: PC_PDB_2019 0x141dc4d70
void bhkCharProxyController::GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxyA)
{
    DAT_1465653f8.Lock();

    bhkCharProxyController** items = (bhkCharProxyController**)arProxyA.alloc.data;
    if (items)
    {
        uint32_t count = arProxyA.size;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                bhkCharProxyController* proxy = *items;
                if (proxy)
                    proxy->ref.DecRefCount();
                ++items;
            } while (--remaining);
        }

        arProxyA.size = 0;
    }

    FUN_141dc8860(&arProxyA, DAT_1438550a8);

    bhkCharProxyController** const inlineBase = (bhkCharProxyController**)&DAT_143855008;
    for (uint32_t i = 0; i < DAT_1438550a8; ++i)
    {
        bhkCharProxyController** source = (DAT_143855000 & 0x80000000u) ? inlineBase : (bhkCharProxyController**)inlineBase[0];
        bhkCharProxyController* incoming = source[i];
        bhkCharProxyController** slot = &((bhkCharProxyController**)arProxyA.alloc.data)[i];
        bhkCharProxyController* previous = *slot;
        if (previous == incoming)
            continue;
        if (incoming)
            incoming->ref.IncRefCount();
        *slot = incoming;
        if (previous)
            previous->ref.DecRefCount();
    }

    DAT_1465653f8.Unlock();
}
}   // namespace f4m_141dc4d70

// @f4 0x141dc4eb0
namespace f4m_141dc4eb0 {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  virtual int getType() const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompositeShape : public hknpShape {
public:
  __declspec(align(16)) char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
};


class bhkWorld;
class hknpBSWorld;
struct hknpBodyId { unsigned m_value; };
class hknpCharacterProxy { public:
    char contactsAndListeners[0x30];
    hknpBodyId m_bodyId;
    void addListener(class hknpCharacterProxyListener*);
};
class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
    void setWorld(hknpBSWorld*);
    void syncBody();
};
struct hknpCharacterProxyCinfo {
    char motionAndFriction[0x60];
    const hknpShape* m_shape;
};
class bhkCharacterControllerCinfo {
public:
    virtual ~bhkCharacterControllerCinfo();
    void* pObject;
    unsigned iColFilter;
    bhkWorld* pWorld;
    char characterProperties[0xa0 - 0x20];
};
class bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
public:
    hknpCharacterProxyCinfo ProxyInfo;
};
class bhkCharacterProxy {
public:
    char niObject[0x10];
    hknpBSCharacterProxy* spProxyNP;
    char m_ignoredCollisionStartCollector[0x440 - 0x18];
    void Init(const hknpCharacterProxyCinfo&);
};
class hknpCharacterProxyListener : public hkReferencedObject {};
class bhkNPCollisionObject {
public:
    struct Dispatch {
        void (*baseMethods[65])();
        hknpBodyId* (*getBodyId)(const bhkNPCollisionObject*, hknpBodyId*);
    } *dispatch;
    hknpBSWorld* AccessWorld() const;
    hknpBodyId GetBodyId() const {
        hknpBodyId id;
        dispatch->getBodyId(this, &id);
        return id;
    }
};
extern hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject const*);
inline hknpBSWorld* bhkNPCollisionObject::AccessWorld() const { return FUN_141d7f880(this); }
class bhkCharacterController : public bhkNPCollisionObject {
public:
    char characterState[0x450 - 8];
protected:
    void Init(const bhkCharacterControllerCinfo&);
public:
    hknpShape* GetShape() const;
    void SetBSReference(unsigned, void*);
};
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    unsigned NoSupportShapeKey;
private:
    void Init(bhkCharProxyControllerCinfo&);
};
extern unsigned DAT_146565410;
extern bool DAT_146565414;
namespace BSCRC32 {
    enum ForceCaseMode { PreserveCase, ForceCase = 1 };
    unsigned GenerateCRC(unsigned&, const char* __restrict, ForceCaseMode, unsigned);
}

// src: PC_PDB_2019 0x141dc4eb0
void bhkCharProxyController::Init(bhkCharProxyControllerCinfo& arInfo) {
    bhkCharacterController::Init(arInfo);
    hknpShape* shape = GetShape();
    arInfo.ProxyInfo.m_shape = shape;
    if (shape->getType() == 8) {
        const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(shape);
        hknpCompoundShape::Iterator iter(compound->m_instances);
        if (iter.valid()) {
            bool crcReady = DAT_146565414;
            do {
                const hknpShapeInstance& instance = iter.element();
                if (!crcReady) {
                    BSCRC32::GenerateCRC(DAT_146565410, "NoSupport", BSCRC32::ForceCase, 0);
                    DAT_146565414 = crcReady = true;
                }
                if (instance.m_shape && instance.m_shape->m_userData == DAT_146565410)
                    NoSupportShapeKey = (unsigned(iter.id().value() + 1)
                                         << static_cast<unsigned char>(32 - compound->m_numShapeKeyBits)) - 1;
                iter.next();
            } while (iter.valid());
        }
    }
    Proxy.Init(arInfo.ProxyInfo);
    if (arInfo.pWorld) {
        hknpBSCharacterProxy* proxy = Proxy.spProxyNP;
        proxy->setWorld(AccessWorld());
        Proxy.spProxyNP->m_bodyId = GetBodyId();
        Proxy.spProxyNP->syncBody();
    }
    if (Proxy.spProxyNP)
        Proxy.spProxyNP->addListener(this);
    SetBSReference(1001, &static_cast<bhkCharacterController&>(*this));
}
}   // namespace f4m_141dc4eb0
