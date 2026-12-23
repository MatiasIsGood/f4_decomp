// src/f4staging/f4blk_141730000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141737040
namespace f4m_141737040 {
struct BitField_141737040 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t* bits;
};

bool FUN_141737040(BitField_141737040* field, int index)
{
    return (field->bits[index >> 5] >> (index & 0x1f)) & 1;
}
}   // namespace f4m_141737040

// @f4 0x141737070
namespace f4m_141737070 {
struct hkBitField
{
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual bool isAnyRigidBodyDisabled() const;

    void* m_physicsInterface;
    void* m_ragdoll;
    char m_scaled[16];
    char m_handles[16];
    hkBitField m_disabledRigidBodies;
};

// src: PC_PDB_2019 0x141737070
bool hkbnpRagdollInterface::isAnyRigidBodyDisabled() const
{
    int numWords = m_disabledRigidBodies.m_size;
    unsigned int mask = (~(~0u << ((m_disabledRigidBodies.m_numBits - 1) & 31)) << 1) | 1;
    int i = numWords - 1;
    while (i >= 0)
    {
        if (m_disabledRigidBodies.m_data[i] & mask)
            return true;
        --i;
        mask = ~0u;
    }
    return false;
}
}   // namespace f4m_141737070

// @f4 0x1417370c0
namespace f4m_1417370c0 {
struct hknpBodyIdDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;                 // +0x04
    hkRefPtr<hkReferencedObject> m_data;  // +0x08
    hknpConstraintId m_id;                // +0x10
    hkUint16 m_immediateId;               // +0x14
    hkUint8 m_flags;                      // +0x16
    hkUint8 m_type;                       // +0x17
    const void* m_atoms;                  // +0x18
    hkUint16 m_sizeOfAtoms;               // +0x20
    hkUint16 m_sizeOfSchemas;             // +0x22
    hkUint8 m_numSolverResults;           // +0x24
    hkUint8 m_numSolverElemTemps;         // +0x25
    hkUint16 m_runtimeSize;               // +0x26
    void* m_runtime;                      // +0x28
    hkUint64 m_userData;                  // +0x30
};

class hknpWorld;

class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;   // +0x08
    hkUint32 m_capacity;                  // +0x10
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED = 0, ACTIVATE = 1 };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    enum AdditionMode { ADD_BODIES_NOW = 0, ADD_BODIES_LATER = 1 };
    enum AdditionFlagsEnum { NO_FLAGS = 0 };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode mode, AdditionFlags flags);
    void enableConstraint(hknpConstraintId id, hknpActivationMode::Enum activation);

    // Only the members this function reads; their offsets come from the game (the rest of the class is not declared).
    __forceinline const hknpConstraintManager& constraintManager() const
    {
        return *reinterpret_cast<const hknpConstraintManager*>(reinterpret_cast<const char*>(this) + 0x120);
    }

    __forceinline hknpThreadSafetyCheck& threadSafetyCheck() const
    {
        return *reinterpret_cast<hknpThreadSafetyCheck*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x690);
    }
};

struct hkArrayBodyIds
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                 // +0x10
    hkArray<hkInt16> m_parentIndices;   // +0x18
    hkArray<hkaBone*> m_bones;          // +0x28
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hknpWorld::AdditionFlags flags, hknpActivationMode::Enum activation);

    hkReferencedObject* m_data;               // +0x10
    hknpWorld* m_world;                       // +0x18
    hkArrayBodyIds m_bodyIds;                 // +0x20
    hkArray<hknpConstraintId> m_constraintIds; // +0x30
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hkaSkeleton* m_skeleton;                  // +0x40
};

struct hkBitFieldStorage
{
    unsigned int* m_data;   // +0
    int m_size;             // +8
    int m_capacity;         // +0xc
    int m_numBits;          // +0x10
};

struct hkbPhysicsInterface;

class hkbRagdollInterface : public hkReferencedObject
{
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    void* m_physicsInterface;                 // +0x10
    hknpRagdoll* m_ragdoll;                   // +0x18
    hkArray<hkReferencedObject*> m_scaledObjects;                     // +0x20
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;        // +0x30
    hkBitFieldStorage m_disabledRigidBodies;  // +0x40
    unsigned char m_addedToWorld;             // +0x58

    virtual hkResult addRagdollToWorld(hkbPhysicsInterface* physicsInterface); // src: PC_PDB_2019 0x1417370c0
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;
};

struct hkLocalArrayBodyId
{
    hknpBodyId* m_data;          // +0
    int m_size;                  // +8
    int m_capacityAndFlags;      // +0xc
    hknpBodyId* m_localMemory;   // +0x10
    int m_initialCapacity;       // +0x18
};

// hkbnpRagdollInterface::addRagdollToWorld  // src: PC_PDB_2019 0x1417370c0
hkResult hkbnpRagdollInterface::addRagdollToWorld(hkbPhysicsInterface* physicsInterface)
{
    hkResult result(HK_FAILURE);
    hknpRagdoll* ragdoll = m_ragdoll;
    if (ragdoll == nullptr || ragdoll->m_world == nullptr)
        return result;

    unsigned int mask = (2 * ~(0xffffffffu << ((m_disabledRigidBodies.m_numBits - 1) & 0x1F))) | 1;
    bool anySet = false;
    int k = m_disabledRigidBodies.m_size - 1;
    while (k >= 0)
    {
        if (m_disabledRigidBodies.m_data[k] & mask) { anySet = true; break; }
        k--;
        mask = 0xffffffffu;
    }
    if (!anySet)
    {
        ragdoll->addToWorld(hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0), hknpActivationMode::ACTIVATE);
    }
    else
    {
        int bonesSize = ragdoll->m_skeleton->m_bones.getSize();
        hkLocalArrayBodyId addBodyA;
        addBodyA.m_data = nullptr;
        int count = 0;
        addBodyA.m_size = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
        addBodyA.m_initialCapacity = bonesSize;
        hknpBodyId* localMemory;
        if (bonesSize != 0)
        {
            hkLifoAllocator* allocator = &hkMemoryRouter::getInstance().stack();
            localMemory = (hknpBodyId*)allocator->fastBlockAlloc((4 * bonesSize + 127) & ~127);
            count = addBodyA.m_size;
            addBodyA.m_data = localMemory;
        }
        else
        {
            localMemory = nullptr;
            addBodyA.m_data = nullptr;
        }
        hknpRagdoll* bodyOwner = m_ragdoll;
        addBodyA.m_localMemory = localMemory;
        addBodyA.m_capacityAndFlags = bonesSize | 0x80000000;
        for (int i = 0; i < bodyOwner->m_bodyIds.m_size; ++i)
        {
            hknpBodyId bodyId = bodyOwner->m_bodyIds.m_data[i];
            if (!isRigidBodyDisabled(bodyId))
            {
                if (count == (addBodyA.m_capacityAndFlags & 0x3FFFFFFF))
                {
                    hkArrayUtil::_reserveMore(hkContainerHeapAllocator::s_alloc, &addBodyA, 4);
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                hknpBodyId* slot = &localMemory[count];
                if (slot != nullptr)
                {
                    slot->m_value = bodyId.m_value;
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                addBodyA.m_size = ++count;
            }
        }
        m_ragdoll->m_world->addBodies(localMemory, count, hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0));
        const hkArray<hknpConstraintId>& constraintIds = m_ragdoll->m_constraintIds;
        for (int j = 0; j < constraintIds.getSize(); ++j)
        {
            hkUint32 id = constraintIds[j].value();
            hknpWorld* world = m_ragdoll->m_world;
            if (id != hknpConstraintId::InvalidValue && id < world->constraintManager().m_capacity &&
                world->constraintManager().m_constraintBuffer[id].m_bodyIdA.isValid())
            {
                // Same steps as hknpWorld::getConstraint (read access held while the entry is looked up).
                hkUint32 constraintIndex = constraintIds[j].value();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().releaseReadAccess();
                const hknpConstraint* constraint = &world->constraintManager().m_constraintBuffer[constraintIndex];
                world->threadSafetyCheck().releaseReadAccess();
                if (constraint != nullptr &&
                    !isRigidBodyDisabled(constraint->m_bodyIdA) &&
                    !isRigidBodyDisabled(constraint->m_bodyIdB))
                {
                    m_ragdoll->m_world->enableConstraint(constraintIds[j], hknpActivationMode::ACTIVATE);
                }
            }
        }
        hknpBodyId* localMemoryToFree = addBodyA.m_localMemory;
        if (localMemoryToFree == addBodyA.m_data)
        {
            addBodyA.m_size = 0;
        }
        hkDeallocateStack<hknpBodyId>(localMemoryToFree, addBodyA.m_initialCapacity);
        addBodyA.m_size = 0;
        if ((addBodyA.m_capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator.bufFree(addBodyA.m_data, (addBodyA.m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        addBodyA.m_data = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
    }
    m_addedToWorld = 1;
    result.m_enum = HK_SUCCESS;
    return result;
}
}   // namespace f4m_1417370c0

// @f4 0x141737430
namespace f4m_141737430 {
void FUN_140fa0db0(void* obj, int a, int b, int c);

void FUN_141737430(void* obj, int16_t value)
{
	FUN_140fa0db0((char*)obj + 0x40, 0, (int)value, 0);
}
}   // namespace f4m_141737430

// @f4 0x141737450
namespace f4m_141737450 {
// src: PC_PDB_2019 0x141737450  virtual int hkbnpRagdollInterface::getDisabledRigidBodySize() const
struct FUN_141737450
{
    uint8_t pad0[0x50];   // 0x00
    int value;                // 0x50
    int get() const;
};

int FUN_141737450::get() const
{
    return value;
}
}   // namespace f4m_141737450

// @f4 0x141737460
namespace f4m_141737460 {
// src: reasoned 0x141737460
struct Body96_x { char pad[0xc]; int motionId; char pad2[0x60 - 0x10]; };
struct Motion112_x { float pad0; float invMass; char pad2[0x70 - 8]; };
struct World_x {
    char pad[0x30];
    Motion112_x* motions;
    char pad1[0x40 - 0x38];
    Body96_x* bodies;
    int numBodies;
};
struct Ids_x {
    char pad[0x10];
    World_x* world;
    char pad1[0x20 - 0x18];
    int* ids;
    int numIds;
};
struct Ragdoll_x { char pad[0x18]; Ids_x* ids; };
float FUN_141737460(Ragdoll_x* self, int bodyId)
{
    float result = 0.0f;
    Ids_x* d = self->ids;
    if (d) {
        int idx = 0;
        long long n = d->numIds;
        long long j = 0;
        bool hit = false;
        if (n > 0) {
            int* p = d->ids;
            for (; j < n; ++j, ++idx, ++p) {
                if (*p == bodyId) {
                    hit = true;
                    break;
                }
            }
        }
        if (!hit)
            idx = -1;
        World_x* w = d->world;
        if (w && idx < w->numBodies) {
            float m = w->motions[w->bodies[idx].motionId].invMass;
            if (m > 0.0f)
                result = 1.0f / m;
        }
    }
    return result;
}
}   // namespace f4m_141737460

// @f4 0x1417374e0
namespace f4m_1417374e0 {
// src: PC_PDB_2019 0x1417374e0  hkbnpRagdollInterface::setAddedToWorld
struct hkbnpRagdollInterface
{
    uint8_t pad0[0x58];       // 0x00
    bool addedToWorld;        // 0x58
    void setAddedToWorld(bool addedToWorld);
};

void hkbnpRagdollInterface::setAddedToWorld(bool addedToWorld)
{
    this->addedToWorld = addedToWorld;
}
}   // namespace f4m_1417374e0
