// src/f4staging/f4blk_1414b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414b7050
namespace f4m_1414b7050 {
struct hknpBodyId1414b7050 {
    uint32_t value;
};

struct hknpMotion1414b7050 {
    uint8_t data[128];
};

struct hknpBody1414b7050 {
    uint8_t pad00[0x64];
    int32_t nextBodyId;
    uint8_t pad68[0x0a];
    uint8_t qualityIndex;
    uint8_t pad73[0x1d];
};

struct hknpWorld1414b7050 {
    uint8_t pad00[0x20];
    hknpBody1414b7050* bodies;
    uint8_t pad28[0x158];
    uint8_t field180;
    uint8_t pad181[0x5f];
    uint8_t field1e0;
    uint8_t pad1e1[0x14f];
    uint8_t field330;
    uint8_t pad331[0x2a7];
    void* qualityTable;
    uint8_t pad5e0[0xb0];
    uint8_t field690;
    uint8_t pad691[0x14f];
};

void FUN_1414b2500(void* state, int32_t index, void* arg);
void FUN_1414b2640(void* state);
void FUN_141751150(hknpBody1414b7050* body, hknpMotion1414b7050 const* motion, void* quality, void* tolerance, void* solverInfo, void* intSpaceUtil);

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld1414b7050* world, hknpBodyId1414b7050 bodyId, hknpMotion1414b7050 const& motion)
{
    FUN_1414b2500(&world->field690, (int32_t)bodyId.value, (void*)&motion);
    void* qualityTable = world->qualityTable;
    FUN_1414b2640(&world->field690);

    int32_t current = (int32_t)bodyId.value;
    do {
        hknpBody1414b7050* body = &world->bodies[current];
        FUN_141751150(body, &motion, (uint8_t*)qualityTable + ((uint64_t)body->qualityIndex + 2) * 16,
                      &world->field1e0, &world->field330, &world->field180);
        current = body->nextBodyId;
    } while (current != (int32_t)bodyId.value);
}
}   // namespace f4m_1414b7050

// @f4 0x1414b7ad0
namespace f4m_1414b7ad0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_1414b7ad0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414b7ad0

// @f4 0x1414b7c40
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414b7c40 {
#define g_vectorfConstants DAT_143828450

class hknpMotion
{
public:
    void _applyAngularImpulse(const hkVector4f& angImpulseWorld);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174eeb0
void hknpMotion::_applyAngularImpulse(const hkVector4f& angImpulseWorld)
{
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f localImpulse;
    localImpulse._setRotatedInverseDir(m_orientation, angImpulseWorld);
    localImpulse.mul(invInertia);
    m_angularVelocity.add(localImpulse);
}
}   // namespace f4m_1414b7c40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b7d00
namespace f4m_1414b7d00 {
extern "C" {
extern const __m128 DAT_143828570;
}

class hknpMotion {
public:
    void _applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    uint8_t m_pad28[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x1414b7d00
void hknpMotion::_applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position) {
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f relPos;
    relPos.setSub(position, m_centerOfMassAndMassFactor);

    hkVector4f angImp;
    angImp.setCross(relPos, impulse);

    hkVector4f q = m_orientation.m_vec;
    hkSimdFloat32 qReal = q.getComponent<3>();
    hkVector4f qImag2;
    qImag2.m_quad = _mm_sub_ps(_mm_mul_ps(qReal.m_real, qReal.m_real), DAT_143828570);

    hkSimdFloat32 dot = q.dot<3>(angImp);
    hkVector4f crossVQ;
    crossVQ.setCross(angImp, q);

    hkVector4f localAngImp;
    localAngImp.setMul(dot, q);
    localAngImp.addMul(qImag2, angImp);
    localAngImp.addMul(crossVQ, qReal);
    localAngImp.add(localAngImp);

    hkSimdFloat32 invMass = invInertia.getComponent<3>();
    hkVector4f newLinVel;
    newLinVel.setAddMul(m_linearVelocity, impulse, invMass);

    hkVector4f newAngVel;
    newAngVel.setAddMul(m_angularVelocity, localAngImp, invInertia);

    newLinVel.zeroComponent<3>();
    newAngVel.zeroComponent<3>();

    m_linearVelocity = newLinVel;
    m_angularVelocity = newAngVel;
}
}   // namespace f4m_1414b7d00

// @f4 0x1414b7df0
namespace f4m_1414b7df0 {
struct Element_1414b7df0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Object_1414b7df0
{
    Element_1414b7df0* data;
    int32_t size;
    uint32_t flags;
};

void FUN_1414d7200(void* lockBase, Object_1414b7df0* array, uint32_t allocatorTag);

Element_1414b7df0* FUN_1414b7df0(Object_1414b7df0* array, void* lockBase)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lockBase, array, 0xc);

    int64_t index = array->size;
    Element_1414b7df0* element = array->data + index;
    ++array->size;
    return element;
}
}   // namespace f4m_1414b7df0

// @f4 0x1414b7e40
namespace f4m_1414b7e40 {
class hknpWorld;

struct hknpBodyId {
    uint32_t m_serial;
};

class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void Slot1();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void _fire(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414b7e40
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::_fire(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414b7e40

// @f4 0x1414b7f20
namespace f4m_1414b7f20 {
class hknpWorld;
class hknpShape;
template <class T> class hkRefPtr { public: T* m_pntr; };
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void _fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414b7f20
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hkRefPtr<hknpShape const>&>::_fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414b7f20
