// src/f4staging/f4blk_1410b0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1410b67d0
namespace f4m_1410b67d0 {
// Reasoned: the square root of the squared length (FUN_1410b67f0).
struct FUN_1410b67d0_Vector
{
    float FUN_1410b67f0() const; // squared length
    float FUN_1410b67d0() const;
};

float FUN_1410b67d0_Vector::FUN_1410b67d0() const
{
    return sqrtf(FUN_1410b67f0());
}
}   // namespace f4m_1410b67d0

// @f4 0x1410b67f0
namespace f4m_1410b67f0 {
class BSHandleRefObject : public NiRefObject
{
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

enum
{
    kFormType_ACHR = 0x41   // name guess: the form type of an actor reference
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class ExtraDataList;
class BGSInventoryList;
class LOADED_REF_DATA;
class TESObjectCELL;
class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* pPtr;
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class Actor : public TESObjectREFR
{
};

extern SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime;

// CalculateAnticipatedPathLocation (pdb name); not bound in the symbol map.
bool FUN_1410b9200(Actor* apActor, float afTime, NiPoint3& arLocation);

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime);
};

// Same unit as the target (symbol map 0x1410b2710); its body is inlined into the target.
// This form compiles alone to the same bytes as the game copy.
inline void CombatUtilities::CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation)
{
    if (afTime < fCombatAnticipatedLocationMinTime.uValue.f)
    {
        arLocation = apRef->data.Location;
    }
    else
    {
        Actor* pActor = apRef->cFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : 0;
        if (!FUN_1410b9200(pActor, afTime, arLocation))
            CalculateAnticipatedLocationSimple(apRef, afTime, arLocation);
    }
}

// src: PC_PDB_2019 0x1410b67f0
float CombatUtilities::CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime)
{
    float fResult = 0.0f;
    if (apRef1 && apRef2)
    {
        NiPoint3 anticipatedLocation1;
        NiPoint3 anticipatedLocation2;
        CalculateAnticipatedLocation(apRef1, afTime, anticipatedLocation1);
        CalculateAnticipatedLocation(apRef2, afTime, anticipatedLocation2);

        float fDeltaX = anticipatedLocation1.x - anticipatedLocation2.x;
        float fDeltaY = anticipatedLocation1.y - anticipatedLocation2.y;
        float fDeltaZ = anticipatedLocation1.z - anticipatedLocation2.z;
        fResult = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
    }
    return fResult;
}
}   // namespace f4m_1410b67f0

// @f4 0x1410b6b90
namespace f4m_1410b6b90 {
struct PathPoint {
  float x, y, z;
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  PathPoint operator-(const PathPoint &p) const {
    return PathPoint(x - p.x, y - p.y, z - p.z);
  }
  float squaredLength() const { return x * x + y * y + z * z; }
};
struct PathActor;
struct PathSetting {
  const void *vtable;
  float value;
  const char *name;
};
// src: STRING "fCombatPathingHeightOffsetMult",
// "fCombatPathingFloatHeightOffset"
extern const PathSetting DAT_143724300, DAT_143724318;
extern const PathPoint DAT_145c08da0;
extern float FUN_140d86820(PathActor *);
extern bool FUN_140da75d0(PathActor *);
extern float FUN_140d866a0(PathActor *);

float FUN_1410b6b90(PathActor *first, const PathPoint &p, PathActor *second,
                    const PathPoint &q) {
  PathPoint a =
      p - (FUN_140d86820(first) > 0.0f
               ? PathPoint(0, 0, DAT_143724318.value)
               : (FUN_140da75d0(first) ? PathPoint(0, 0, FUN_140d866a0(first))
                                       : DAT_145c08da0));
  PathPoint b =
      q - (FUN_140d86820(second) > 0.0f
               ? PathPoint(0, 0, DAT_143724318.value)
               : (FUN_140da75d0(second) ? PathPoint(0, 0, FUN_140d866a0(second))
                                        : DAT_145c08da0));
  float secondHeight = FUN_140d866a0(second);
  float firstHeight = FUN_140d866a0(first);

  PathPoint delta = a - b;

  if (a.z + firstHeight < b.z)
    delta.z = b.z - a.z - firstHeight;
  else if (b.z + secondHeight < a.z)
    delta.z = a.z - b.z - secondHeight;
  else
    delta.z = 0.0f;
  delta.z = delta.z * DAT_143724300.value;
  return delta.squaredLength();
}
}   // namespace f4m_1410b6b90
