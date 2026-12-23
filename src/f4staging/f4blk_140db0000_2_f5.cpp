// src/f4staging/f4blk_140db0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140db2480
namespace f4m_140db2480 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class BSPathEventManager;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;   // 0x8
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p; }
    BSTSmartPointer& operator=(const BSTSmartPointer& o)
    {
        T* pOld = pPtr;
        if (o.pPtr != pOld)
        {
            if (o.pPtr) _InterlockedIncrement((long*)&o.pPtr->uiRefCount);
            pPtr = o.pPtr;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class MovementParameters : public BSIntrusiveRefCounted
{
public:
    MovementParameters(float afSpeed, float af20, float af24, float af28)
    {
        fSpeed[0] = afSpeed;
        fSpeed[1] = afSpeed;
        fSpeed[2] = afSpeed;
        fSpeed[3] = afSpeed;
        fScale[0] = af20;
        fScale[1] = af24;
        fScale[2] = af28;
    }
    virtual ~MovementParameters();
    unsigned int uiPad0c;
    static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    float fSpeed[4];   // 0x10
    float fScale[3];   // 0x20
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    unsigned char pad_0010[0x100 - 0x10];
    BSTSmartPointer<MovementParameters> spMovementParameters;   // 0x100
    __forceinline void SetMovementParameters(BSTSmartPointer<MovementParameters> aspParams) { spMovementParameters = aspParams; }
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned char pad_0108[0x140 - 0x108];
};

class TESRace
{
public:
    unsigned char pad_0000[0x1a4];
    float f1a4;   // 0x1a4
    float f1a8;   // 0x1a8
    unsigned char pad_01ac[0x1d0 - 0x1ac];
    float f1d0;   // 0x1d0
};

inline float Inv1a4(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->f1a4 != 0.0f) f = 1.0f / apRace->f1a4; return f; }
inline float Inv1a8(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->f1a8 != 0.0f) f = 1.0f / apRace->f1a8; return f; }
inline float Inv1d0(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->f1d0 != 0.0f) f = 1.0f / apRace->f1d0; return f; }

class TESObjectREFR
{
public:
    unsigned char pad_0000[0xb8];
    TESObjectCELL* pParentCell;   // 0xb8
    unsigned char pad_00c0[0x10];
    NiPoint3 kLocation;           // 0xd0
};

class Actor : public TESObjectREFR
{
public:
    unsigned int SetPathfindingGoalWithEvent(TESObjectREFR& arReference, float afSpeedPercent);
    unsigned char pad_00e0[0x418 - 0xe0];
    TESRace* pRace;   // 0x418
};

extern BSPathEventManager* DAT_145aa4700;
extern const float DAT_142c4b1f0;
TESWorldSpace* FUN_14040f290(TESObjectREFR* apThis);
bool FUN_140dae310(Actor* apThis, const BSTSmartPointer<BSPathingRequest>& arspRequest);
void FUN_140daf050(Actor* apThis, const BSTSmartPointer<BSPathingRequest>& arspRequest, const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abFurniture);
unsigned int FUN_142532b80(BSPathEventManager* apThis, const BSPathingRequest* apRequest);

inline float InvScale(float af)
{
    float f = 1.0f;
    if (af != 0.0f)
        f = 1.0f / af;
    return f;
}

// src: PC_PDB_2019 0x140db2480
unsigned int Actor::SetPathfindingGoalWithEvent(TESObjectREFR& arReference, float afSpeedPercent)
{
    unsigned int uiResult = 0xFFFFFFFF;
    BSTSmartPointer<PathingRequest> spRequest(new PathingRequest);
    {
        BSTSmartPointer<BSPathingRequest> spBase(spRequest);
        TESObjectCELL* pCell = arReference.pParentCell;
        FUN_140daf050(this, spBase, arReference.kLocation, pCell, FUN_14040f290(&arReference), DAT_142c4b1f0, 0, false);
    }
    if (afSpeedPercent >= 0.0f && afSpeedPercent <= 1.0f)
    {
        BSTSmartPointer<MovementParameters> spParams(new MovementParameters(afSpeedPercent,
            Inv1a4(pRace), Inv1a8(pRace), Inv1d0(pRace)));
        spRequest->SetMovementParameters(spParams);
        if (FUN_140dae310(this, spRequest))
            uiResult = FUN_142532b80(DAT_145aa4700, spRequest.pPtr);
    }
    return uiResult;
}
}   // namespace f4m_140db2480
