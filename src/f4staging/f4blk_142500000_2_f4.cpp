// src/f4staging/f4blk_142500000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x142502030
namespace f4m_142502030 {
struct ElementBody
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned long long m_unk20;

	void FUN_142488da0();
};

// The flag byte.
struct ElementFlags
{
	unsigned char m_bits;

	void SetDirty() { m_bits |= 2; }
};

// The state block after the body.
struct ElementState
{
	unsigned short m_unk00;
	ElementFlags m_flags;
	unsigned char m_unk03;
	unsigned int m_unk04;
	unsigned int m_counter;

	void Reset()
	{
		m_counter = 0;
		m_flags.SetDirty();
	}
};

// A 64-byte record: an id, a body built by FUN_142488da0 and a state block.
struct Element
{
	unsigned int m_id;
	unsigned int m_pad04;
	ElementBody m_body;
	ElementState m_state;
	unsigned int m_unk3C;

	Element()
	{
		m_id = 0;
		m_body.FUN_142488da0();
		m_state.Reset();
	}
};

struct ElementArray
{
	void* m_allocator;
	Element* m_data;
	unsigned int m_capacity;
	unsigned int m_size;

	void FUN_142502030(unsigned int a_index, unsigned int a_count);
};

void ElementArray::FUN_142502030(unsigned int a_index, unsigned int a_count)
{
	Element* element = m_data + a_index;
	for (unsigned int i = 0; i < a_count; ++i, ++element)
		new (element) Element();
}
}   // namespace f4m_142502030

// @f4 0x142502b90
namespace f4m_142502b90 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

template <class LockType> struct BSAutoLockWritePolicy {
    static void Lock(LockType& lock) { lock.LockForWrite(); }
    static void Unlock(LockType& lock) { lock.UnlockWrite(); }
};

struct BSPathingFaceTarget {
    bool HasFaceTarget() const;

    BSPathingFaceTarget& operator=(const BSPathingFaceTarget& target)
    {
        type = target.type;
        angle = target.angle;
        position = target.position;
        angleTolerance = target.angleTolerance;
        distanceTolerance = target.distanceTolerance;
        return *this;
    }

    unsigned int type;
    NiPoint3 position;
    float angle;
    float angleTolerance;
    float distanceTolerance;
};

struct MovementActorStateData {
    unsigned char beforeRotationSpeed[0x10];
    NiPoint3 rotationSpeed;
    unsigned char beforeRotationTolerance[0xc];
    float rotationTolerance;
};

class MovementAgentActorState {
public:
    virtual void SetFaceTarget(const BSPathingFaceTarget& target, float speed, float tolerance);

private:
    enum FaceTargetState { kClearTarget = 1, kIgnoreClearTarget = 2 };
    unsigned char beforeFaceTarget[0x8];
    BSPathingFaceTarget faceTarget;
    unsigned char beforeFaceTargetState[0xc];
    FaceTargetState faceTargetState;
    MovementActorStateData* stateData;
    BSReadWriteLock stateLock;
};

// src: PC_PDB_2019 0x142502b90
void MovementAgentActorState::SetFaceTarget(const BSPathingFaceTarget& target, float speed, float tolerance)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWritePolicy> guard(stateLock);
    faceTarget = target;
    stateData->rotationSpeed.x = speed;
    stateData->rotationSpeed.y = speed;
    stateData->rotationSpeed.z = speed;
    stateData->rotationTolerance = tolerance;
    if (faceTargetState != kIgnoreClearTarget && !faceTarget.HasFaceTarget())
        faceTargetState = kClearTarget;
}
}   // namespace f4m_142502b90
