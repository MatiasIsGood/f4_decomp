// src/f4staging/f4blk_1411b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1411bd3b0
namespace f4m_1411bd3b0 {
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* old = m_pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatPath : public NiRefObject
{
public:
    void Fail();
};

class CombatCoverSearch : public NiRefObject {};
class CombatCoverSearchResult : public NiRefObject {};
class CombatCoverLocation : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }
};
class CombatSuppressiveFireBehavior : public NiRefObject {};

extern const float DAT_142c4b1f4;
extern float DAT_145ac7a08;

class AITimer
{
public:
    float fStartTime;
    float fDuration;
};

class AITimeStamp
{
public:
    AITimeStamp() : fTime(DAT_142c4b1f4) {}
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(DAT_145ac7a08); }

    float fTime;
};

class CombatBehaviorContextCover
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorTreeNode;

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

struct StackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;
    uint32_t pad04;
    Frame* pHeap;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            CombatBehaviorThread* pT = pThread;
            uint64_t ullFrame = uiFrame;
            return (T*)(pT->Stack.pBuffer + pT->StackFrameArray.GetData()[static_cast<uint32_t>(ullFrame)].second);
        }

        CombatBehaviorThread* pThread;
        uint64_t uiFrame;
    };

    CombatBehaviorStack Stack;
    StackFrameArray StackFrameArray;
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;
    char pad138[0x148 - 0x138];
    int eState;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class Context>
class CombatBehaviorContextAction
{
};

class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Exit();

    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CheckCoverLocationTimer;
    float fSearchRadius;
};

// src: PC_PDB_2019 0x1411bd3b0
void CombatBehaviorFindCover::Exit()
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    if (thread->eState == 0)
    {
        CombatCoverLocation* pCover = spCoverLocation;
        CombatBehaviorContextCover* context = thread->ContextPtr.Get<CombatBehaviorContextCover>();
        context->spCoverLocation = pCover;
        context->fAttackedFromCoverTimeStamp = AITimeStamp();
        context->fEnteredCoverTimeStamp = AITimeStamp::Now();
        context->ucAttackFromCoverFailedCount = 0;
    }
    else if (spPath)
    {
        spPath->Fail();
    }
}
}   // namespace f4m_1411bd3b0

// @f4 0x1411bd490
namespace f4m_1411bd490 {
uint64_t FUN_14108bbf0(uint64_t, uint64_t);
uint64_t FUN_14108bd10(uint64_t, uint64_t);
uint64_t FUN_140e8f060(uint64_t, uint64_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_1411bd490(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14108bbf0(arg2, value131);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_14108bbf0(arg2, value321);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_14108bbf0(arg2, value441);
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    FUN_14108bbf0(arg2, value561);
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    FUN_14108bd10(arg2, value681);
    FUN_140e8f060(arg1 + 0x28, arg2);
    const float value921 = *reinterpret_cast<const float*>(arg1 + 0x30);
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value1031 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value971 + 4) <= value1031)) {
        FUN_140d0a110(arg2, (value971 + 4));
    }
    const uint32_t value1181 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value1211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value1181) + value1211) = value921;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value971 + 4);
    return value1211;
}
}   // namespace f4m_1411bd490

// @f4 0x1411bd530
namespace f4m_1411bd530 {
// src: PC_PDB_2019 0x1411bd530 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_14108b190(uint8_t*);
uint8_t* FUN_14108b310(uint8_t*);
void FUN_140d06e20(uint8_t*, uint8_t*, uint32_t, uint32_t);
void FUN_140e8f110(uint8_t*, uint8_t*);

void FUN_1411bd530(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint8_t* r6;
    uint64_t t7;
    int32_t r8;
    uint8_t* r9;
    uint64_t t10;
    int32_t r11;
    uint8_t* r12;
    uint64_t t13;
    int32_t r14;
    r0 = FUN_14108b190(a1);
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = FUN_14108b190(a1);
    t4 = *(uint64_t*)(self + 0x8);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x8) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    r6 = FUN_14108b190(a1);
    t7 = *(uint64_t*)(self + 0x10);
    if ((t7 != (uint64_t)r6)) {
        if (((uint64_t)r6 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r6 + 0x8));
            v2 = r6;
        } else {
            v2 = 0;
        }
        *(uint64_t*)(self + 0x10) = (uint64_t)v2;
        if ((t7 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    r9 = FUN_14108b190(a1);
    t10 = *(uint64_t*)(self + 0x18);
    if ((t10 != (uint64_t)r9)) {
        if (((uint64_t)r9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r9 + 0x8));
            v3 = r9;
        } else {
            v3 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v3;
        if ((t10 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
    r12 = FUN_14108b310(a1);
    t13 = *(uint64_t*)(self + 0x20);
    if ((t13 != (uint64_t)r12)) {
        if (((uint64_t)r12 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r12 + 0x8));
            v4 = r12;
        } else {
            v4 = 0;
        }
        *(uint64_t*)(self + 0x20) = (uint64_t)v4;
        if ((t13 != (uint64_t)0)) {
            r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            if ((r14 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
            }
        }
    }
    FUN_140e8f110((self + 0x28), a1);
    FUN_140d06e20(a1, (self + 0x30), 4, 4);
}
}   // namespace f4m_1411bd530
