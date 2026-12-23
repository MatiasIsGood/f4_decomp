// src/f4staging/f4blk_141d90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>

// @f4 0x141d96170
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("s_memoryRouter")
namespace f4m_141d96170 {
#define s_memoryRouter DAT_145b02960
#define g_vectorfConstants DAT_143828450
#undef s_memoryRouter
#undef g_vectorfConstants

class NiAVObject;
class bhkWorld;
template <class T> class NiPointer
{
  public:
    __forceinline NiPointer() : m_pObject(0)
    {
    }
    ~NiPointer();
    T *m_pObject;
};
class CFilter
{
  public:
    __forceinline CFilter() : uiFilter(0)
    {
    }
    unsigned int uiFilter;
};
enum MEM_CONTEXT : int
{
};
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
// Temporarily direct allocations to the selected thread memory category.
class AutoMemContext
{
  public:
    __forceinline AutoMemContext(MEM_CONTEXT context) : iOldMemContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    __forceinline ~AutoMemContext()
    {
        DAT_146a8c9c0 = iOldMemContext;
    }
    MEM_CONTEXT iOldMemContext;
};
class hknpCharacterState : public hkReferencedObject
{
  public:
    enum hknpCharacterStateType : int
    {
    };
    __forceinline hknpCharacterState()
    {
    }
    virtual ~hknpCharacterState();
};
class bhkCharacterState : public hknpCharacterState
{
  public:
    __forceinline bhkCharacterState()
    {
    }
    virtual ~bhkCharacterState();
};
class bhkCharacterStateOnGround : public bhkCharacterState
{
  public:
    bhkCharacterStateOnGround();
    virtual ~bhkCharacterStateOnGround();
    bool bKillVelocityOnLaunch;
};
class bhkCharacterStateInAir : public bhkCharacterState
{
  public:
    bhkCharacterStateInAir();
    virtual ~bhkCharacterStateInAir();
    float fMaxVelocityDelta;
};
class bhkCharacterStateJumping : public bhkCharacterState
{
  public:
    bhkCharacterStateJumping();
    virtual ~bhkCharacterStateJumping();
};
class bhkCharacterStateSwimming : public bhkCharacterState
{
  public:
    bhkCharacterStateSwimming();
    virtual ~bhkCharacterStateSwimming();
};
class bhkCharacterStateFloating : public bhkCharacterState
{
  public:
    bhkCharacterStateFloating();
    virtual ~bhkCharacterStateFloating();
};
class bhkCharacterStateClimbing : public bhkCharacterState
{
  public:
    __forceinline bhkCharacterStateClimbing()
    {
    }
    virtual ~bhkCharacterStateClimbing();
};
class bhkCharacterStateFlying : public bhkCharacterState
{
  public:
    __forceinline bhkCharacterStateFlying()
    {
    }
    virtual ~bhkCharacterStateFlying();
};
class hknpCharacterStateManager : public hkReferencedObject
{
  public:
    hknpCharacterStateManager();
    virtual ~hknpCharacterStateManager();
    void registerState(hknpCharacterState *, hknpCharacterState::hknpCharacterStateType);
    hknpCharacterState *m_states[11];
};
// Only the inherited reference interface is needed for shape pointers here.
class hknpShape : public hkReferencedObject
{
};
class hknpCollisionFilter : public hkReferencedObject
{
  public:
    enum Type : int
    {
    };
    hkEnum<Type, unsigned char> m_type;
};
template <class T> struct BSTSingletonSDMOpStaticBuffer
{
};
template <class T, class Ops> struct BSTSDMTraits
{
    typedef Ops Operations;
};
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Operations
{
};
template <class T, template <class> class Ops> struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Ops<T>>>
{
};
// The remaining collision-filter fields are unused by group allocation.
class bhkCollisionFilter : public hknpCollisionFilter,
                           public BSTSingletonSDM<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer>
{
  public:
    unsigned int uiNextGroup;
    __forceinline unsigned int GetNewGroup()
    {
        uiNextGroup = (uiNextGroup + 1) & 0xffff;
        if (uiNextGroup == 0)
            uiNextGroup = 10;
        return uiNextGroup;
    }
};
enum SHAPE_TYPES : int
{
};
class bhkCharacterControllerCinfo
{
  public:
    bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex);
    virtual ~bhkCharacterControllerCinfo();
    void SetManager(hknpCharacterStateManager *);
    NiAVObject *pObject;
    CFilter iColFilter;
    bhkWorld *pWorld;
    float fAcrobatics;
    float fGravity;
    hknpCharacterState::hknpCharacterStateType eStartState;
    NiPointer<NiAVObject> spNiShape;
    hkRefPtr<hknpCharacterStateManager> spManager;
    float fStepHeight;
    float fScale;
    SHAPE_TYPES eShapeType;
    unsigned int iPriority;
    float fCenter;
    float fHeight;
    float fRadius;
    float fDestRadius;
    float fActorHeight;
    unsigned int uiFlags;
    hkVector4f RotCenter;
    hkRefPtr<hknpShape> spShapes[2];
    bool bInit;
    bool bCollisionBox;
    bool bUseDefaultShape;
    bool bHasBumper;
    bool bKeepScaledCharacterStep;
    bool bAllowCustomControllerShapes;
    bool bShrinkConvex;
    bool bCalculateRotationCenter;
    bool bImmobile;
    bool ScaleCustomShape;
};
extern float DAT_1438532c8;
static const float DAT_146543df4 = 1.0f / DAT_1438532c8;
extern bhkCollisionFilter *DAT_1458e0ad8;
extern hknpCharacterStateManager *DAT_146543de0;

// src: PC_PDB_2019 0x141d96170
bhkCharacterControllerCinfo::bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex)
    : pObject(0), pWorld(0), fAcrobatics(0.0f), fGravity(1.0f),
      eStartState(static_cast<hknpCharacterState::hknpCharacterStateType>(0)), fStepHeight(DAT_146543df4 * 31.0f),
      fScale(1.0f), eShapeType(static_cast<SHAPE_TYPES>(1)), iPriority(0), fCenter(0.0f), fHeight(10.0f), fRadius(2.0f),
      fDestRadius(2.0f), fActorHeight(0.0f), uiFlags(0), RotCenter(hkVector4f::getZero()), bInit(false),
      bCollisionBox(false), bUseDefaultShape(false), bHasBumper(false), bKeepScaledCharacterStep(false),
      bAllowCustomControllerShapes(true), bShrinkConvex(abShrinkConvex), bCalculateRotationCenter(true),
      bImmobile(false), ScaleCustomShape(false)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(53));
    iColFilter.uiFilter = (DAT_1458e0ad8->GetNewGroup() << 16) | 30;
    if (abDefaultStates)
    {
        if (!DAT_146543de0)
        {
            DAT_146543de0 = new hknpCharacterStateManager;
            // Registration retains each state; this pointer owns the initial reference.
            hkRefPtr<bhkCharacterState> state;
            state.setAndDontIncrementRefCount(new bhkCharacterStateOnGround);
            DAT_146543de0->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(0));
            state.setAndDontIncrementRefCount(new bhkCharacterStateSwimming);
            DAT_146543de0->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(5));
            state.setAndDontIncrementRefCount(new bhkCharacterStateJumping);
            DAT_146543de0->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(1));
            state.setAndDontIncrementRefCount(new bhkCharacterStateInAir);
            DAT_146543de0->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(2));
            state.setAndDontIncrementRefCount(new bhkCharacterStateClimbing);
            DAT_146543de0->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(3));
            state.setAndDontIncrementRefCount(new bhkCharacterStateFlying);
            DAT_146543de0->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(4));
            state.setAndDontIncrementRefCount(new bhkCharacterStateFloating);
            DAT_146543de0->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(6));
        }
        SetManager(DAT_146543de0);
    }
}

static_assert(sizeof(bhkCharacterControllerCinfo) == 160, "Cinfo size");
static_assert(offsetof(bhkCharacterControllerCinfo, pObject) == 8, "pObject offset");
static_assert(offsetof(bhkCharacterControllerCinfo, iColFilter) == 16, "iColFilter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, pWorld) == 24, "pWorld offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fAcrobatics) == 32, "fAcrobatics offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fGravity) == 36, "fGravity offset");
static_assert(offsetof(bhkCharacterControllerCinfo, eStartState) == 40, "eStartState offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spNiShape) == 48, "spNiShape offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spManager) == 56, "spManager offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fStepHeight) == 64, "fStepHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fScale) == 68, "fScale offset");
static_assert(offsetof(bhkCharacterControllerCinfo, eShapeType) == 72, "eShapeType offset");
static_assert(offsetof(bhkCharacterControllerCinfo, iPriority) == 76, "iPriority offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fCenter) == 80, "fCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fHeight) == 84, "fHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fRadius) == 88, "fRadius offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fDestRadius) == 92, "fDestRadius offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fActorHeight) == 96, "fActorHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, uiFlags) == 100, "uiFlags offset");
static_assert(offsetof(bhkCharacterControllerCinfo, RotCenter) == 112, "RotCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spShapes) == 128, "spShapes offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bInit) == 144, "bInit offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bCollisionBox) == 145, "bCollisionBox offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bUseDefaultShape) == 146, "bUseDefaultShape offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bHasBumper) == 147, "bHasBumper offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bKeepScaledCharacterStep) == 148,
              "bKeepScaledCharacterStep offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bAllowCustomControllerShapes) == 149,
              "bAllowCustomControllerShapes offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bShrinkConvex) == 150, "bShrinkConvex offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bCalculateRotationCenter) == 151,
              "bCalculateRotationCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bImmobile) == 152, "bImmobile offset");
static_assert(offsetof(bhkCharacterControllerCinfo, ScaleCustomShape) == 153, "ScaleCustomShape offset");
static_assert(sizeof(CFilter) == 4, "CFilter size");
static_assert(sizeof(AutoMemContext) == 4, "AutoMemContext size");
static_assert(sizeof(NiPointer<NiAVObject>) == 8, "NiPointer<NiAVObject> size");
static_assert(sizeof(hknpCharacterState) == 16, "hknpCharacterState size");
static_assert(sizeof(bhkCharacterState) == 16, "bhkCharacterState size");
static_assert(sizeof(hknpCharacterStateManager) == 104, "hknpCharacterStateManager size");
static_assert(sizeof(bhkCharacterStateOnGround) == 24, "bhkCharacterStateOnGround size");
static_assert(sizeof(bhkCharacterStateInAir) == 24, "bhkCharacterStateInAir size");
static_assert(sizeof(hknpCollisionFilter) == 24, "hknpCollisionFilter size");
static_assert(offsetof(bhkCollisionFilter, uiNextGroup) == 28, "uiNextGroup offset");
}   // namespace f4m_141d96170
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("s_memoryRouter")

// @f4 0x141d966a0
namespace f4m_141d966a0 {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  void DecRefCount() {
    unsigned int count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

class hknpCharacterStateManager : public hkReferencedObject {};
class hknpShape : public hkReferencedObject {};
class bhkWorld;

class bhkCharacterControllerCinfo {
public:
  virtual ~bhkCharacterControllerCinfo();
  NiAVObject *pObject;
  unsigned iColFilter;
  bhkWorld *pWorld;
  float fAcrobatics, fGravity;
  unsigned eStartState;
  NiPointer<NiAVObject> spNiShape;
  hkRefPtr<hknpCharacterStateManager> spManager;
  float fStepHeight, fScale;
  unsigned eShapeType, iPriority;
  float fCenter, fHeight, fRadius, fDestRadius, fActorHeight;
  unsigned uiFlags;
  hkVector4f RotCenter;
  hkRefPtr<hknpShape> spShapes[2];
  bool bInit, bCollisionBox, bUseDefaultShape, bHasBumper, bKeepScaledCharacterStep, bAllowCustomControllerShapes,
      bShrinkConvex, bCalculateRotationCenter, bImmobile, ScaleCustomShape;
};

// src: PC_PDB_2019 0x141d966a0
bhkCharacterControllerCinfo::~bhkCharacterControllerCinfo() {
  spManager = 0;
  for (int i = 0; i < 2; ++i)
    spShapes[i] = 0;
}
}   // namespace f4m_141d966a0
