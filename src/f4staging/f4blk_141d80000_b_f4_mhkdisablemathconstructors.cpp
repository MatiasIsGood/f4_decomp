// src/f4staging/f4blk_141d80000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d8bcd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d8bcd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern __declspec(thread) bool DAT_146a8d539;

class NiAVObject;
class bhkWorld;
class hknpBSWorld;

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        T* pMem = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = pMem;
        m_localMemory = pMem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class bhkPhysicsSystem {
public:
    virtual ~bhkPhysicsSystem();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void RemoveBodiesFromWorld(const hkArrayBase<hknpBodyId>& arBodyIds);
};

class bhkNPCollisionObject {
public:
    void* pVftable;
    void* pPad08;
    void* pPad10;
    void* pPad18;
    bhkPhysicsSystem* pSystem;
};

class hknpWorld {
public:
    void* pPad00;
    void* pPad08;
    void* pPad10;
    void* pPad18;
    void* pPad20;
    void* pPad28;
    void* pPad30;
    void* pPad38;
    void* pPad40;
    void* pPad48;
    void* pPad50;
    void* pPad58;
    hknpBSWorld* pBSWorld;
};

struct bhkWorldBlock64 {
    hkUint64 q0, q1, q2, q3, q4, q5, q6, q7;
};

class bhkWorld {
public:
    bhkWorldBlock64 kBlk00, kBlk01, kBlk02, kBlk03, kBlk04, kBlk05, kBlk06, kBlk07;
    bhkWorldBlock64 kBlk08, kBlk09, kBlk10, kBlk11, kBlk12, kBlk13, kBlk14, kBlk15;
    bhkWorldBlock64 kBlk16, kBlk17, kBlk18, kBlk19, kBlk20, kBlk21, kBlk22, kBlk23;
    bhkWorldBlock64 kBlk24, kBlk25, kBlk26;
    hkUint64 uiPad6c0;
    hkUint64 uiPad6c8;
    hknpWorld* pNpWorld;
};

int FUN_141d84030(bhkPhysicsSystem* apSystem);
bhkWorld* FUN_141d7f860(bhkNPCollisionObject* apCollisionObj);
void FUN_141d6d890(hknpBSWorld* apWorld);
void FUN_141d6d8b0(hknpBSWorld* apWorld);
void FUN_141d6d8f0(hknpBSWorld* apWorld);

struct FindCollisionClosure {
    bhkNPCollisionObject** ppResult;
};

struct CollectBodiesClosure {
    hkLocalArray<hknpBodyId>* pBodyIds;
    bhkPhysicsSystem* pSystem;
};

void FUN_141d92a50(NiAVObject& ar3d, FindCollisionClosure& arClosure);
void FUN_141d92dd0(NiAVObject& ar3d, CollectBodiesClosure& arClosure);

class bhkWorldLockGuard {
public:
    bhkWorldLockGuard(hknpWorld* apNpWorld, int aeMode)
        : eMode(aeMode)
    {
        if (!DAT_146a8d539) {
            if (apNpWorld) {
                pBSWorld = apNpWorld->pBSWorld;
                if (pBSWorld) {
                    if (eMode == 0) {
                    } else {
                        FUN_141d6d890(pBSWorld);
                    }
                }
            } else {
                pBSWorld = 0;
            }
        } else {
            eMode = 2;
            pBSWorld = 0;
        }
    }

    ~bhkWorldLockGuard()
    {
        if (pBSWorld) {
            if (eMode == 0) {
                FUN_141d6d8f0(pBSWorld);
            } else {
                FUN_141d6d8b0(pBSWorld);
            }
        }
    }

private:
    hknpBSWorld* pBSWorld;
    int eMode;
};

namespace bhkUtilFunctions {
    bool RemovePhysicsSubSystemFromWorld(NiAVObject& ar3d);
}

// src: PC_PDB_2019 0x141d8bcd0
bool bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = 0;
    FindCollisionClosure kFindClosure;
    kFindClosure.ppResult = &pFound;
    FUN_141d92a50(ar3d, kFindClosure);

    bool bResult = false;
    bhkNPCollisionObject* pCollisionObj = pFound;
    if (pCollisionObj) {
        bhkPhysicsSystem* pSystem = pCollisionObj->pSystem;
        if (pSystem) {
            hkLocalArray<hknpBodyId> bodyIdA(FUN_141d84030(pSystem));
            CollectBodiesClosure kCollectClosure;
            kCollectClosure.pBodyIds = &bodyIdA;
            kCollectClosure.pSystem = pSystem;
            FUN_141d92dd0(ar3d, kCollectClosure);

            if (bodyIdA.getSize() != 0) {
                bhkWorld* pWorld = FUN_141d7f860(pCollisionObj);
                hknpWorld* pNpWorld = pWorld ? pWorld->pNpWorld : 0;
                bhkWorldLockGuard kLock(pNpWorld, 1);
                pCollisionObj->pSystem->RemoveBodiesFromWorld(bodyIdA);
            }

            bResult = true;
        }
    }

    return bResult;
}
}   // namespace f4m_141d8bcd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
