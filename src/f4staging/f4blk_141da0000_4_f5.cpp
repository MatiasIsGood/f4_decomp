// src/f4staging/f4blk_141da0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141da44e0
namespace f4m_141da44e0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const char DAT_142e42c18[];
class MemoryContextTracker {
    unsigned previous;
public:
    MemoryContextTracker(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextTracker() { DAT_146a8c9c0 = previous; }
};
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) { x=p.x; y=p.y; z=p.z; return *this; }
    bool operator==(const NiPoint3 &p) const { return x==p.x && y==p.y && z==p.z; }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSReadWriteLock {
    unsigned m_writerThread, m_lockCount;
public:
    void LockForRead(); void UnlockRead();
    void LockForWrite(); void UnlockWrite();
};
class BSReadLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSReadLockGuard(BSReadWriteLock *lock) : m_lock(lock) { m_lock->LockForRead(); }
    ~BSReadLockGuard() { if (m_lock) m_lock->UnlockRead(); }
};
class BSWriteLockGuard {
    BSReadWriteLock *m_lock;
public:
    BSWriteLockGuard(BSReadWriteLock *lock) : m_lock(lock) { m_lock->LockForWrite(); }
    ~BSWriteLockGuard() { if (m_lock) m_lock->UnlockWrite(); }
};
class hknpConvexShape : public hkReferencedObject {};
class bhkCharacterControllerShapeManager {
    struct ConvexKey {
        NiPoint3 Top, Bottom;
        float fRadius, fStepHeight;
        bool bShrinkConvex;
        bool operator==(const ConvexKey &rhs) const {
            return Top == rhs.Top && Bottom == rhs.Bottom && fRadius == rhs.fRadius &&
                fStepHeight == rhs.fStepHeight && bShrinkConvex == rhs.bShrinkConvex;
        }
    };
    char m_singleton;
    ConvexKey ConvexShapeIndicesA[10];
    hkRefPtr<hknpConvexShape> ConvexShapesA[10];
    unsigned uiCurrentConvexSlot;
    char CapsuleShapeIndicesA[280];
    hkRefPtr<hkReferencedObject> CapsuleShapesA[10];
    unsigned uiCurrentCapsuleSlot;
    BSReadWriteLock Lock;
    hknpConvexShape *CreatePencilShape(const NiPoint3A &, const NiPoint3A &, float, float, bool);
public:
    hknpConvexShape *GetPencilShape(const NiPoint3A &, const NiPoint3A &, float, float, bool);
};
// src: PC_PDB_2019 0x141da44e0
hknpConvexShape *bhkCharacterControllerShapeManager::GetPencilShape(const NiPoint3A &arTop,
        const NiPoint3A &arBottom, float afRadius, float afStepHeight, bool abShrinkConvex) {
    MemoryContextTracker context(55);
    hkMonitorStream &stream = hkMonitorStream::getInstance();
    stream.timer(DAT_142e42c18);
    ConvexKey key = { arTop, arBottom, afRadius, afStepHeight, abShrinkConvex };
    hknpConvexShape *shape = 0;
    {
        BSReadLockGuard read(&Lock);
        int found = -1;
        for (int i=0; i<10; ++i) {
            if (ConvexShapeIndicesA[i] == key) { found = i; break; }
        }
        if (found != -1) {
            shape = ConvexShapesA[found];
            shape->addReference();
        }
    }
    if (!shape) {
        shape = CreatePencilShape(arTop, arBottom, afRadius, afStepHeight, abShrinkConvex);
        BSWriteLockGuard write(&Lock);
        ConvexShapeIndicesA[uiCurrentConvexSlot] = key;
        ConvexShapesA[uiCurrentConvexSlot] = shape;
        uiCurrentConvexSlot = (uiCurrentConvexSlot + 1) % 10;
    }
    stream.timer(DAT_142c630d0);
    return shape;
}
}   // namespace f4m_141da44e0
