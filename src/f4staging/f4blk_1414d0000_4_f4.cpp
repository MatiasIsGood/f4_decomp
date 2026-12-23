// src/f4staging/f4blk_1414d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414d4200
namespace f4m_1414d4200 {
struct hknpMotionId {
    uint32_t m_value;
};

struct hknpMotionCinfo;

struct hknpMotionManager {
    void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfoOut) const;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpWorldReadLock {
    hknpThreadSafetyCheck* m_check;
    explicit hknpWorldReadLock(hknpThreadSafetyCheck* check) : m_check(check) {
        m_check->acquireReadAccess();
    }
    ~hknpWorldReadLock() {
        m_check->releaseReadAccess();
    }
};

class hknpWorld {
public:
    uint8_t pad_00[0xd8];
    hknpMotionManager m_motionManager;
    uint8_t pad_d9[0x690 - 0xd8 - sizeof(hknpMotionManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfoOut) const;
};

// src: PC_PDB_2019 0x1414d4200
void hknpWorld::getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfoOut) const {
    hknpWorldReadLock lock(&m_threadSafetyCheck);
    m_motionManager.getMotionCinfo(motionId, motionCinfoOut);
}
}   // namespace f4m_1414d4200

// @f4 0x1414d4f30
namespace f4m_1414d4f30 {
// src: PC_PDB_2019 0x1414d4f30

class hknpActionManager;
class hknpWorld;

// anonymous namespace'::hknpActionManagerEx::unsubscribeFromWorld
extern "C" void FUN_1414d5830(hknpActionManager* manager);

class hkSignal
{
public:
    ~hkSignal() { destroy(); }

    void destroy();

private:
    void* m_slots;
};

template <typename T>
class hkSignal1 : public hkSignal
{
public:
    void fire(T value);
};

class hknpAction : public hkReferencedObject
{
public:
    virtual void getWorld();
    virtual void getBody();
    virtual void apply();
    virtual void step();
    virtual void detachFromManager(hknpActionManager* manager);
};

// The bitset of body ids the manager keeps: an array of 32-bit words.
class hkBitField
{
private:
    hkArray<unsigned int, hkContainerHeapAllocator> m_words;   // 0x28
    int m_numBits;                                             // 0x38
};

class hknpActionManager : public hkReferencedObject
{
public:
    struct Signals
    {
        hkSignal1<hknpAction*> m_actionAdded;      // 0x40
        hkSignal1<hknpAction*> m_actionRemoved;    // 0x48
    };

    virtual ~hknpActionManager();

private:
    hknpWorld* m_world;                                                     // 0x10
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> m_actions;      // 0x18
    hkBitField m_bodies;                                                    // 0x28
    Signals m_signals;                                                      // 0x40
};

hknpActionManager::~hknpActionManager()
{
    FUN_1414d5830(this);

    for (int i = 0; i < m_actions.getSize(); ++i)
    {
        m_signals.m_actionRemoved.fire(m_actions[i].val());
        m_actions[i]->detachFromManager(this);
    }
}
}   // namespace f4m_1414d4f30
