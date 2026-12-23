// src/f4staging/f4blk_140da0000_f_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140daff70
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140daff70 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace AnimationSpeedInformationTypes
{
// A requested speed (only the value is read here).
struct RequestedSpeed
{
    float fSpeed;
};
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> AngleSpeed;

// A clip-based speed contour (reference counted); only what this function uses is modelled.
class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();
    virtual void Unk08();
    // the speeds the contour gives for a movement angle (name reasoned)
    virtual bool GetSpeedsForAngle(float afAngle, BSTArray<float, BSScrapArrayAllocator>& arSpeeds) const;   // 0x10

    volatile long iRefCount;                                         // 0x08
    BSTArray<AngleSpeed, BSTArrayHeapAllocator> WalkSpeeds;          // 0x10 (name reasoned)
    BSTArray<AngleSpeed, BSTArrayHeapAllocator> RunSpeeds;           // 0x28 (name reasoned)
};

template<> class BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        AnimationSpeedContour* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }
    AnimationSpeedContour* operator->() const { return pPtr; }

    AnimationSpeedContour* pPtr;
};

namespace Movement
{
// The maximum speeds of a movement type, per direction and speed (layout from PC_PDB_2019: 0x70 bytes).
struct MaxSpeeds
{
    float Speeds[7][4];
};

struct TypeData
{
    BSFixedString TypeName;    // 0x00
    MaxSpeeds DefaultData;     // 0x08
    float fFloatHeight;        // 0x78
    float fFlightAngleGain;    // 0x7C
};
}

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}

// src: PC_PDB_2019 (TESObjectREFR's first bases; IAnimationGraphManagerHolder sits at 0x48)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder
{
};

class Actor : public TESObjectREFR
{
public:
    void ModifyMovementTypeBasedOnAnimationState(Movement::TypeData& arInOutMovementTypeData) const;
};

namespace BGSAnimationSystemUtils
{
bool UseSpeedContoursForMovementCalculations(const Actor& arActor);
}

namespace AnimationSystemUtils
{
bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& arHolder, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& arspContour);
}

// Constants of the direction lookup's angle normalization (roles read from the kept copy 0x140dd1830; values not checked).
extern float DAT_1437925d0;          // the turn used for [0, turn) angles
extern const float DAT_142c49dd8;    // the upper bound of the signed range
extern const float DAT_142c49ddc;    // the lower bound of the signed range
extern const float DAT_142c54430;    // the signed range's width
extern const float DAT_145ac670c;    // the key value that selects the [0, turn) range
extern const float DAT_145ac66e4;    // the match tolerance

// The direction lookup's predicate: an entry whose angle (normalized like the key) is within the tolerance of it.
// src: PC_PDB_2019 (<lambda_8485bb643c65a7f99d9bba635dceec35>)
struct lambda_8485bb643c65a7f99d9bba635dceec35
{
    bool operator()(const AngleSpeed& arEntry, const float& afAngle) const
    {
        float fAngle = arEntry.first;
        if (afAngle == DAT_145ac670c)
        {
            if (DAT_1437925d0 >= 0.0f)
            {
                if (fAngle > DAT_1437925d0)
                    fAngle = fmodf(fAngle, DAT_1437925d0);
                else if (fAngle < 0.0f)
                    fAngle = fmodf(fAngle, DAT_1437925d0) + DAT_1437925d0;
            }
        }
        else if (fAngle > DAT_142c49dd8)
            fAngle = fmodf(fAngle - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
        else if (fAngle < DAT_142c49ddc)
            fAngle = fmodf(fAngle - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
        const float fDiff = fAngle - afAngle;
        return DAT_145ac66e4 > (fDiff < 0.0f ? -fDiff : fDiff);
    }
};

// Find<BSTTuple<float,RequestedSpeed>, <lambda_8485bb643c65a7f99d9bba635dceec35>, BSTArrayHeapAllocator, float>: the
// first entry from auiStart the predicate accepts. Carried under its address: the caller's code depends on its body
// being known (the speed array's buffer stays in a register across the calls).
uint32_t FUN_140dd1830(const BSTArray<AngleSpeed, BSTArrayHeapAllocator>& arArray, const float& afKey, uint32_t auiStart, const lambda_8485bb643c65a7f99d9bba635dceec35& arFunc)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunc(arArray[i], afKey))
            uiIndex = i;
    }
    return uiIndex;
}

extern const float DAT_145ac67e0[4];   // the angle of each movement direction
extern uint32_t DAT_1437925cc;         // the speed array's initial size

// src: PC_PDB_2019 0x140daff70
void Actor::ModifyMovementTypeBasedOnAnimationState(Movement::TypeData& arInOutMovementTypeData) const
{
    BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> spcontour;
    if (BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations(*this)
        && AnimationSystemUtils::GetActiveContourFromHolder(*static_cast<const IAnimationGraphManagerHolder*>(this), spcontour))
    {
        lambda_8485bb643c65a7f99d9bba635dceec35 directionFindFunctor;
        for (uint32_t i = 0; i < 4; ++i)
        {
            float fangleC = DAT_145ac67e0[i];
            float* pfSpeeds = arInOutMovementTypeData.DefaultData.Speeds[i];
            BSTArray<float, BSScrapArrayAllocator> optimalSpeedA(DAT_1437925cc);
            if (spcontour->GetSpeedsForAngle(fangleC, optimalSpeedA) && optimalSpeedA.size)
            {
                pfSpeeds[1] = (!(optimalSpeedA[0] >= pfSpeeds[1]) ? optimalSpeedA[0] : pfSpeeds[1]);
                pfSpeeds[2] = (!(optimalSpeedA[optimalSpeedA.size - 1] >= pfSpeeds[2]) ? optimalSpeedA[optimalSpeedA.size - 1] : pfSpeeds[2]);
            }
            else
            {
                uint32_t uiIndex = FUN_140dd1830(spcontour->WalkSpeeds, fangleC, 0, directionFindFunctor);
                pfSpeeds[1] = uiIndex != 0xFFFFFFFF ? (!(spcontour->WalkSpeeds[uiIndex].second.fSpeed >= pfSpeeds[1]) ? spcontour->WalkSpeeds[uiIndex].second.fSpeed : pfSpeeds[1]) : 0.0f;
                uiIndex = FUN_140dd1830(spcontour->RunSpeeds, fangleC, 0, directionFindFunctor);
                pfSpeeds[2] = uiIndex != 0xFFFFFFFF ? (!(spcontour->RunSpeeds[uiIndex].second.fSpeed >= pfSpeeds[2]) ? spcontour->RunSpeeds[uiIndex].second.fSpeed : pfSpeeds[2]) : 0.0f;
            }
        }
    }
}
}   // namespace f4m_140daff70
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
