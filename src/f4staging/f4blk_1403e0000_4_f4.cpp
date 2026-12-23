// src/f4staging/f4blk_1403e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403e4090
namespace f4m_1403e4090 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct RefTarget {
    virtual void f0();
    virtual void f1();
    long refs;
};

class SmartPtr {
public:
    SmartPtr() : p(0) {}
    ~SmartPtr()
    {
        if (p != 0)
        {
            long n = _InterlockedDecrement(&p->refs);
            if (n == 0)
            {
                p->f1();
            }
        }
    }
    RefTarget* p;
};

void FUN_1403e4940(void* apManager, void* apChildRef, SmartPtr* apOut);

void FUN_1403e4090(void* apManager, void* apChildRef)
{
    SmartPtr spoldParentDummy;
    long* pLock = (long*)((uint8_t*)apManager + 0x50);
    unsigned int spins = 0;
    if (_InterlockedCompareExchange(pLock, 1, 0) != 0)
    {
        do
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        while (_InterlockedCompareExchange(pLock, 1, 0) != 0);
    }
    _mm_mfence();
    FUN_1403e4940(apManager, apChildRef, &spoldParentDummy);
    if (pLock != 0)
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
}
}   // namespace f4m_1403e4090

// @f4 0x1403e4d60
namespace f4m_1403e4d60 {
// Set while this thread already holds the physics world's lock.
extern __declspec(thread) bool DAT_146a8d539;

class hkVector4f;

class hknpBSWorld {
public:
    void FUN_141d6d890();  // markForWrite
    void FUN_141d6d8b0();  // unmarkForWrite
    void FUN_141d6d8f0();  // unmarkForRead
};

class bhkNPCollisionObject {
public:
    bool IsBodyStaticOrKeyframed() const;
    bool IsBodyStatic() const;
    hknpBSWorld* FUN_141d7f860();  // AccessWorld
    bool SetVelocity(const hkVector4f& arLinear, const hkVector4f& arAngular);

    uint8_t objectData[0x18];
    uint16_t usFlags;
};

// The zero vector.
extern const hkVector4f DAT_143828470;

// Holds a read or write lock on a physics world.
struct bhkWorldLock {
    enum Mode { kRead, kWrite, kNone };

    bhkWorldLock(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(kWrite)
    {
        if (!DAT_146a8d539) {
            if (pWorld)
                pWorld->FUN_141d6d890();
        } else {
            pWorld = 0;
            eMode = kNone;
        }
    }
    ~bhkWorldLock() { Release(); }

    void Release()
    {
        if (pWorld) {
            if (eMode == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    bhkWorldLock& operator=(bhkWorldLock&& arOther)
    {
        if (pWorld != arOther.pWorld) {
            if (pWorld) {
                Release();
                pWorld = 0;
                eMode = kNone;
            }
            pWorld = arOther.pWorld;
            eMode = arOther.eMode;
            arOther.pWorld = 0;
        }
        return *this;
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

enum BSEventNotifyControl { kContinue, kStop };

// Stops a keyframed body, locking its world for writing unless it is the world already locked (a cell-reference lambda).
struct StopKeyframedBody {
    BSEventNotifyControl FUN_1403e4d60(bhkNPCollisionObject* apObject) const;

    bhkWorldLock* pLock;
    hknpBSWorld* pLockedWorld;
};

// src: PC_PDB_2019 0x1403e4d60 (lambda in TESObjectCELL_Reference.cpp)
BSEventNotifyControl StopKeyframedBody::FUN_1403e4d60(bhkNPCollisionObject* apObject) const
{
    if (apObject && apObject->IsBodyStaticOrKeyframed() && !apObject->IsBodyStatic()) {
        if (pLockedWorld != apObject->FUN_141d7f860())
            *pLock = bhkWorldLock(apObject->FUN_141d7f860());
        apObject->usFlags |= 0x40;
        apObject->SetVelocity(DAT_143828470, DAT_143828470);
    }
    return kContinue;
}
}   // namespace f4m_1403e4d60
