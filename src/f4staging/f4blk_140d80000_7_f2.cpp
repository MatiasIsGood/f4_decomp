// src/f4staging/f4blk_140d80000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140d872f0
namespace f4m_140d872f0 {
void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    void Free()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    void Release()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();
    virtual void Unk01();
    virtual bool GetOptimalSpeeds(float afDefault, BSScrapArray<float>& arSpeeds) const;

    uint32_t uiRefCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

namespace AnimationSystemUtils
{
    bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& arHolder, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& arContour);
}

class IMovementState
{
public:
    virtual ~IMovementState();
    float NormalizeSpeed(float afSpeed) const;
};

class ActorState : public IMovementState
{
protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;

public:
    bool IsRunning() const { return DoGetMoveModeBits(0x2000); }
    bool IsWalking() const { return DoGetMoveModeBits(0x1000); }
    bool IsSprinting() const { return DoGetMoveModeBits(0x80); }

    uint64_t unk08;
};

class TESRace
{
public:
    bool UseSpeedContours() const { return (uiFlags >> 17) & 1; }

    uint8_t unk000[0x1d8];
    uint32_t uiFlags;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint8_t unk008[0x40];
    IAnimationGraphManagerHolder AnimGraphHolder;
    uint8_t unk050[0xd8];
};

class Actor;

namespace BGSAnimationSystemUtils
{
    bool UseSpeedContoursForMovementCalculations(const Actor& arActor);
}

class Actor : public TESObjectREFR, public ActorState
{
public:
    float GetNormalizedSpeedFromMoveMode(bool abForceFast, bool abForceSlow) const;

    uint8_t unk138[0x2e0];
    TESRace* pRace;
};

extern SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun;
extern SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun;
extern uint32_t DAT_1437925cc;

// src: PC_PDB_2019 0x140d872f0
float Actor::GetNormalizedSpeedFromMoveMode(bool abForceFast, bool abForceSlow) const
{
    float fresult = 0.0f;
    if (abForceFast)
        return 2.0f;
    if (abForceSlow)
        return 1.0f;

    if (pRace && pRace->UseSpeedContours() && (IsRunning() || IsWalking()))
    {
        BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> spcontour;
        if (BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations(*this) && AnimationSystemUtils::GetActiveContourFromHolder(AnimGraphHolder, spcontour))
        {
            BSScrapArray<float> optimalSpeedA(DAT_1437925cc);
            if (spcontour->GetOptimalSpeeds(0.0f, optimalSpeedA) && optimalSpeedA.QSize() == 4)
            {
                if (IsRunning())
                    fresult = NormalizeSpeed(optimalSpeedA[1]);
                else if (IsWalking())
                    fresult = NormalizeSpeed(optimalSpeedA[2]);
            }
            optimalSpeedA.Free();
        }
        spcontour.Release();
        if (fresult != 0.0f)
            return fresult;
    }

    if (IsSprinting())
        return 2.0f;
    if (IsWalking())
        return fJogInterpolationBetweenWalkAndRun.uValue.f + 1.0f;
    if (IsRunning())
        return fFastWalkInterpolationBetweenWalkAndRun.uValue.f + 1.0f;
    return 1.0f;
}
}   // namespace f4m_140d872f0

// @f4 0x140d87570
namespace f4m_140d87570 {
extern float DAT_142c48d60;

struct Target
{
    uint8_t unknown000[0x1a4];
    float unknown1a4;
};

struct Object
{
    uint8_t unknown000[0x418];
    Target* unknown418;
};

float FUN_140d87570(Object* object)
{
    float result = DAT_142c48d60;
    Target* target = object->unknown418;
    if (target != nullptr)
    {
        if (target->unknown1a4 != 0.0f)
        {
            result = result / target->unknown1a4;
        }
    }
    return result;
}
}   // namespace f4m_140d87570

// @f4 0x140d875a0
namespace f4m_140d875a0 {
struct Child
{
    uint8_t unknown000[0x1a8];
    float unknown1a8;
};

struct Object
{
    uint8_t unknown000[0x418];
    Child* unknown418;
};

extern float DAT_142c48d60;

float FUN_140d875a0(Object* object)
{
    float result = DAT_142c48d60;
    Child* child = object->unknown418;
    if (child != nullptr && child->unknown1a8 != 0.0f)
    {
        result /= child->unknown1a8;
    }
    return result;
}
}   // namespace f4m_140d875a0

// @f4 0x140d875d0
namespace f4m_140d875d0 {
struct Value
{
    uint8_t unknown000[0x1d0];
    float unknown1d0;
};

struct Object
{
    uint8_t unknown000[0x418];
    Value* unknown418;
};

extern float DAT_142c48d60;

float FUN_140d875d0(Object* object)
{
    float result = DAT_142c48d60;
    Value* value = object->unknown418;
    if (value != NULL)
    {
        float divisor = value->unknown1d0;
        if (divisor != 0.0f)
        {
            result = result / divisor;
        }
    }
    return result;
}
}   // namespace f4m_140d875d0
