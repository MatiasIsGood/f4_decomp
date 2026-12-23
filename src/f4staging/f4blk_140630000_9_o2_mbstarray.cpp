// src/f4staging/f4blk_140630000_9_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1406390e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1406390e0 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& aItem) throw()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        new (static_cast<T*>(this->data) + uiIndex) T(aItem);
    }
};

class hknpShape;

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;                       // bit 0/1: static/dynamic (body in use), bit 3: active (guess)
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint64 uiAabb50;                      // hkAabb16 m_aabb (16 bytes), not used here
    hkUint64 uiAabb58;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    hkBool32 isAddedToWorld() const { return m_broadPhaseId != 0xffffffff; }
};

class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    // other body manager members, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

struct hknpReadAccessScope
{
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck& check) throw() : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() throw() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject
{
public:
    // the caller tests bodyId.isValid() first
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const throw()
    {
        hknpReadAccessScope readScope(m_threadSafetyCheck);
        return bodyId.value() < (hkUint32)m_bodyManager.m_bodies.getCapacity()
            && (m_bodyManager.m_bodies[bodyId.value()].m_flags & 3) != 0;
    }

    hknpBodyManager m_bodyManager;
    // other world members, not used here
    uint64_t uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100;
    uint64_t uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130;
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0;
    uint64_t uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310;
    uint64_t uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340;
    uint64_t uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370;
    uint64_t uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0;
    uint64_t uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0;
    uint64_t uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    uint64_t uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430;
    uint64_t uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460;
    uint64_t uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480, uiUnknown488, uiUnknown490;
    uint64_t uiUnknown498, uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8, uiUnknown4C0;
    uint64_t uiUnknown4C8, uiUnknown4D0, uiUnknown4D8, uiUnknown4E0, uiUnknown4E8, uiUnknown4F0;
    uint64_t uiUnknown4F8, uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518, uiUnknown520;
    uint64_t uiUnknown528, uiUnknown530, uiUnknown538, uiUnknown540, uiUnknown548, uiUnknown550;
    uint64_t uiUnknown558, uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578, uiUnknown580;
    uint64_t uiUnknown588, uiUnknown590, uiUnknown598, uiUnknown5A0, uiUnknown5A8, uiUnknown5B0;
    uint64_t uiUnknown5B8, uiUnknown5C0, uiUnknown5C8, uiUnknown5D0, uiUnknown5D8, uiUnknown5E0;
    uint64_t uiUnknown5E8, uiUnknown5F0, uiUnknown5F8, uiUnknown600, uiUnknown608, uiUnknown610;
    uint64_t uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630, uiUnknown638, uiUnknown640;
    uint64_t uiUnknown648, uiUnknown650, uiUnknown658, uiUnknown660, uiUnknown668, uiUnknown670;
    uint64_t uiUnknown678, uiUnknown680, uiUnknown688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpSolverData;
struct hknpSimulationThreadContext;
struct hkCommand;

struct hknpEventHandlerInput
{
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;                  // hkBlockStream<hkCommand>::Writer*
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};

struct hknpEvent
{
    hkUint16 uiUnknown00;                   // hkCommand header, meaning unknown
    hkUint16 uiUnknown02;
    hkUint16 uiUnknown04;
};

// The contact event the handler receives (type and field names guessed).
struct hknpBodyPairEvent : public hknpEvent
{
    hknpBodyId bodyIds[2];
    hkUint8 uiUnknown10;                    // meaning unknown
    bool bIgnore;                           // name guessed: set, the contact is skipped
};

// One recorded contact: the other body, then the reported body (names guessed).
struct BodyContact
{
    BodyContact(hknpBodyId aOtherBody, hknpBodyId aBody) throw() : otherBody(aOtherBody), body(aBody) {}
    BodyContact(const BodyContact& aOther) throw() : otherBody(aOther.otherBody), body(aOther.body) {}

    hknpBodyId otherBody;
    hknpBodyId body;
};

// Contacts collected for later processing (real name unknown).
extern BSTArray<BodyContact> DAT_1459db768;

class LoadedAreaBound
{
protected:
    static void ContactEvent(hknpEventHandlerInput const& arInput, hknpEvent const& arEvent) throw();
};

// src: PC_PDB_2019 0x1406390e0
void LoadedAreaBound::ContactEvent(hknpEventHandlerInput const& arInput, hknpEvent const& arEvent) throw()
{
    const hknpBodyPairEvent& rEvent = static_cast<const hknpBodyPairEvent&>(arEvent);
    hknpBodyId bodyId = rEvent.bodyIds[arInput.m_bodiesAreReversed];
    hknpBodyId otherId = rEvent.bodyIds[1 - arInput.m_bodiesAreReversed];
    if (!rEvent.bIgnore
        && bodyId.isValid() && arInput.m_world->isBodyValid(bodyId)
        && otherId.isValid() && arInput.m_world->isBodyValid(otherId)) {
        DAT_1459db768.Add(BodyContact(otherId, bodyId));
    }
}
}   // namespace f4m_1406390e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
