// src/f4staging/f4blk_140db0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x140dbc770
namespace f4m_140dbc770 {
// src: reasoned name (a flag test: bit 8 of the uint32_t at offset 0x3F4; its real name is not known yet).
uint8_t FUN_140dbc770(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x3F4) & 0x100) != 0;
}
}   // namespace f4m_140dbc770

// @f4 0x140dbc790
namespace f4m_140dbc790 {
class TESObjectCELL;
class Actor;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual2A();
    virtual void Virtual2B();
    virtual void Virtual2C();
    virtual void Virtual2D();
    virtual void Virtual2E();
    virtual void Virtual2F();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual void Virtual39();
    virtual void Virtual3A();
    virtual void Virtual3B();
    virtual void Virtual3C();
    virtual void Virtual3D();
    virtual void Virtual3E();
    virtual void Virtual3F();
    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual4A();
    virtual void Virtual4B();
    virtual void Virtual4C();
    virtual void Virtual4D();
    virtual void Virtual4E();
    virtual void Virtual4F();
    virtual void Virtual50();
    virtual void Virtual51();
    virtual void Virtual52();
    virtual void Virtual53();
    virtual void Virtual54();
    virtual void Virtual55();
    virtual void Virtual56();
    virtual void Virtual57();
    virtual void Virtual58();
    virtual void Virtual59();
    virtual void Virtual5A();
    virtual void Virtual5B();
    virtual void Virtual5C();
    virtual void Virtual5D();
    virtual void Virtual5E();
    virtual void Virtual5F();
    virtual void Virtual60();
    virtual void Virtual61();
    virtual void Virtual62();
    virtual void Virtual63();
    virtual void Virtual64();
    virtual void Virtual65();
    virtual void Virtual66();
    virtual void Virtual67();
    virtual void Virtual68();
    virtual void Virtual69();
    virtual void Virtual6A();
    virtual void Virtual6B();
    virtual void Virtual6C();
    virtual void Virtual6D();
    virtual void Virtual6E();
    virtual void Virtual6F();
    virtual void Virtual70();
    virtual void Virtual71();
    virtual void Virtual72();
    virtual void Virtual73();
    virtual void Virtual74();
    virtual void Virtual75();
    virtual void Virtual76();
    virtual void Virtual77();
    virtual void Virtual78();
    virtual void Virtual79();
    virtual void Virtual7A();
    virtual void Virtual7B();
    virtual void Virtual7C();
    virtual void Virtual7D();
    virtual void Virtual7E();
    virtual void Virtual7F();
    virtual void Virtual80();
    virtual void Virtual81();
    virtual void Virtual82();
    virtual void Virtual83();
    virtual void Virtual84();
    virtual void Virtual85();
    virtual void Virtual86();
    virtual void Virtual87();
    virtual void Virtual88();
    virtual void Virtual89();
    virtual void Virtual8A();
    virtual void Virtual8B();
    virtual void Virtual8C();
    virtual void Virtual8D();
    virtual void Virtual8E();
    virtual void Virtual8F();
    virtual void Virtual90();
    virtual void Virtual91();
    virtual void Virtual92();
    virtual void Virtual93();
    virtual void Virtual94();
    virtual void Virtual95();
    virtual void Virtual96();
    virtual void Virtual97();
    virtual void Virtual98();
    virtual void Virtual99();
    virtual void Virtual9A();
    virtual void Virtual9B();
    virtual void Virtual9C();
    virtual void Virtual9D();
    virtual void Virtual9E();
    virtual void Virtual9F();
    virtual void VirtualA0();
    virtual void VirtualA1();
    virtual void VirtualA2();
    virtual void VirtualA3();
    virtual void VirtualA4();
    virtual void VirtualA5();
    virtual void VirtualA6();
    virtual void VirtualA7();
    virtual void VirtualA8();
    virtual void VirtualA9();
    virtual void VirtualAA();
    virtual void VirtualAB();
    virtual void VirtualAC();
    virtual void VirtualAD();
    virtual void VirtualAE();
    virtual void VirtualAF();
    virtual void VirtualB0();
    virtual void VirtualB1();
    virtual void VirtualB2();
    virtual void VirtualB3();
    virtual void VirtualB4();
    virtual void VirtualB5();
    virtual void VirtualB6();
    virtual void VirtualB7();
    virtual void VirtualB8();
    virtual void VirtualB9();
    virtual void VirtualBA();
    virtual void VirtualBB();
    virtual void VirtualBC();
    virtual void VirtualBD();
    virtual void VirtualBE();
    virtual void VirtualBF();
    virtual bool VirtualC0(bool abArg);   // vtable +0x600

    void*    pSourceFiles;      // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t  cFormType;         // 1a
};

class BSHandleRefObject : public NiRefObject
{
};

class BSActiveGraphIfInactiveEventSink
{
public:
    virtual ~BSActiveGraphIfInactiveEventSink();
};

class BSAnimationGraphEventSink
{
public:
    virtual ~BSAnimationGraphEventSink();
};

class BGSInventoryListEventSink
{
public:
    virtual ~BGSInventoryListEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
protected:
    virtual void ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC);
public:
    bool HasAnimationGraphManager() const;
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

// Stand-in for BSTEventSource<ActorValueEvents::ActorValueChangedEvent> (0x58 bytes).
struct ActorValueChangedEventSource
{
    void*    pSinks;               // 00
    uint64_t uiSinksCap;           // 08
    uint64_t uiSinksSize;          // 10
    void*    pPendingRegisters;    // 18
    uint64_t uiPendingRegCap;      // 20
    uint64_t uiPendingRegSize;     // 28
    void*    pPendingUnregisters;  // 30
    uint64_t uiPendingUnregCap;    // 38
    uint64_t uiPendingUnregSize;   // 40
    uint64_t uiLock;               // 48
    bool     bNotifying;           // 50
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSActiveGraphIfInactiveEventSink,
                      public BSAnimationGraphEventSink,
                      public BGSInventoryListEventSink,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    bool GetEditorDead() const;

    ActorValueChangedEventSource avChangedSource;  // 60
    TESObjectCELL* parentCell;                     // b8
};

class AIProcess
{
public:
    bool FUN_140e729d0() const;  // PDB: AIProcess::GetAvoidPlayer (body shared by folded functions)
    void InitActorAnimPose(Actor* apActor);
    void ClearQueuedModifyInitialAnimationPose() const;
};

class BGSSaveLoadGame
{
public:
    bool HasLoadFormBuffer(uint32_t aiFormID) const;
    bool IsLoading() const { return (uiGlobalFlags >> 1) & 1; }

    uint8_t  unk000[0x360];
    uint32_t uiGlobalFlags;  // 360
};

class ProcessLists
{
public:
    uint8_t unk000[0x217];
    bool    bAIDisabled;  // 217
};

class Actor : public TESObjectREFR
{
public:
    struct RagdollInstantData
    {
        void* pHitData;       // 00
        bool  bForceRagdoll;  // 08
        bool  bNoImpulse;     // 09
        bool  bHasGraph;      // 0a
    };

    bool ShouldBeRagdolled() const;
    bool GetQueuedModifyInitialAnimationReset() const { return (uiFlags >> 28) & 1; }
    bool GetQueuedModifyInitialAnimationPose() const { return (uiFlags >> 25) & 1; }
    void SetQueuedModifyInitialAnimationPose(bool abSet)
    {
        if (abSet)
            uiFlags |= 0x2000000u;
        else
            uiFlags &= ~0x2000000u;
    }
    void RagdollInstant(const RagdollInstantData& arData);

protected:
    virtual void ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC);

public:
    uint8_t    unkC0[0x240];
    AIProcess* pCurrentProcess;  // 300
    uint8_t    unk308[0x134];
    uint32_t   uiFlags;          // 43c
};

namespace BGSAnimationSystemUtils
{
    bool InitializeActorInstant(Actor& arActor, bool abForce);
}

extern BGSSaveLoadGame* DAT_145a73360;  // save/load manager singleton
extern Actor* DAT_145aa4388;            // player singleton
extern bool DAT_1458d08b3;
extern ProcessLists* DAT_1458cee98;     // ProcessLists::pinstanceS

// src: PC_PDB_2019 0x140dbc790
void Actor::ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC)
{
    if (abAllowWhileLoadingC || !DAT_145a73360 || !DAT_145a73360->IsLoading() ||
        !DAT_145a73360->HasLoadFormBuffer(iFormID) ||
        (pCurrentProcess && pCurrentProcess->FUN_140e729d0()))
    {
        if (!ShouldBeRagdolled())
            BGSAnimationSystemUtils::InitializeActorInstant(*this, true);
    }

    if (pCurrentProcess && !(DAT_145a73360 && DAT_145a73360->IsLoading()))
    {
        if (GetQueuedModifyInitialAnimationReset() ||
            ((!GetQueuedModifyInitialAnimationPose() || DAT_1458d08b3) && !VirtualC0(false) &&
             (!parentCell || parentCell != DAT_145aa4388->parentCell || DAT_1458d08b3) &&
             !DAT_1458cee98->bAIDisabled))
        {
            pCurrentProcess->InitActorAnimPose(this);
        }
    }

    if (GetEditorDead() && ShouldBeRagdolled())
    {
        RagdollInstantData data;
        data.pHitData = 0;
        data.bForceRagdoll = true;
        data.bNoImpulse = false;
        data.bHasGraph = HasAnimationGraphManager();
        RagdollInstant(data);
    }

    SetQueuedModifyInitialAnimationPose(false);
    if (pCurrentProcess)
        pCurrentProcess->ClearQueuedModifyInitialAnimationPose();
}
}   // namespace f4m_140dbc790

// @f4 0x140dbc900
namespace f4m_140dbc900 {
typedef __int64 (*Callback)(__int64, int);
extern __int64 DAT_1459db6a8;
void FUN_1404311a0();
void FUN_140ddfc90(__int64, __int64);
void FUN_140e717f0(__int64);
void FUN_140f9bdc0(__int64);
void FUN_1416a6890(__int64, __int64);

void FUN_140dbc900(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = obj;
    FUN_1404311a0();
    if (*(__int64*)obj2 == 0) {
        value = *(__int64*)obj3;
        if (value == 0) goto done;
        ptr2 = ptr + -72;
        value2 = (__int64)&value3;
        value3 = ptr2;
        FUN_140ddfc90(value, value2);
        value4 = *(__int64*)((char*)ptr + 0x2b8);
        if (value4 != 0) {
            FUN_140e717f0(value4);
        }
        FUN_140f9bdc0(((Callback)*(__int64*)((char*)*(__int64*)ptr2 + 0x458))(ptr2, 0));
    }
    if (*(__int64*)obj3 != 0) {
        FUN_1416a6890(DAT_1459db6a8, obj3);
    }
    done:
    return;
}
}   // namespace f4m_140dbc900

// @f4 0x140dbc990
namespace f4m_140dbc990 {
class Actor;

// src: RTTI (slot 2 of Actor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140dbc990(Actor* object)
{
}
}   // namespace f4m_140dbc990

// @f4 0x140dbc9a0
namespace f4m_140dbc9a0 {
class TESObjectCELL {
public:
  unsigned char pad_0000[0x44];
  unsigned char cCellState;
};

class BGSSaveLoadGame {
public:
  unsigned char pad_0000[0x360];
  unsigned int uiFlags;
  bool HasFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class NiCamera {
public:
  unsigned char pad_0000[0xa0];
  NiPoint3 kWorldTranslate;
};

class TESForm {
public:
  virtual ~TESForm();
  unsigned char pad_0008[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned int uiRefCount;
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void ModifyInitialAnimationStateImpl(bool abFlag);
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual bool SetupAnimEventSinks(const void *aspGraph);
  virtual void unresolved_vfunc_7();
  virtual bool InitializeAnimationGraphVariables(const void *aspGraph) const;
  virtual bool CreateAnimationChannels(void *arChannels);
  virtual void DoFailedToLoadGraph() const;
  virtual void PostCreateAnimationGraphManager(void *aspManager);
  virtual bool ShouldUpdateAnimation() const;
  virtual void PostChangeAnimationManager(const void *aspOld, const void *aspNew);
  virtual unsigned int GetGraphVariableCacheSize() const;
  virtual void unresolved_vfunc_15();
  virtual void PostUpdateAnimationGraphManager(const void *aspManager) const;
  virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const;
};

class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};

class MagicTarget {
public:
  virtual ~MagicTarget();
  unsigned char pad_0008[0x10];
};

class ActorState {
public:
  virtual ~ActorState();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17();
  virtual void unresolved_vfunc_18();
  virtual void unresolved_vfunc_19();
  virtual void unresolved_vfunc_20();
  virtual void unresolved_vfunc_21();
  virtual void unresolved_vfunc_22();
  virtual void unresolved_vfunc_23();
  virtual void unresolved_vfunc_24();
  virtual void unresolved_vfunc_25();
  virtual void unresolved_vfunc_26();
  virtual void unresolved_vfunc_27();
  virtual void unresolved_vfunc_28();
  virtual void unresolved_vfunc_29();
  virtual void unresolved_vfunc_30();
  virtual void unresolved_vfunc_31();
  virtual void unresolved_vfunc_32();
  virtual void unresolved_vfunc_33();
  virtual void unresolved_vfunc_34();
  virtual void unresolved_vfunc_35();
  virtual int unresolved_vfunc_36() const;
  unsigned int uiState[2];
};

struct __declspec(align(16)) OBJ_REFR {
  NiPoint3 Angle;
  unsigned int pad_000c;
  NiPoint3 Location;
  unsigned int pad_001c;
  void *pObjectReference;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<int>,
                      public BSTEventSink<char>,
                      public BSTEventSink<short>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  unsigned char pad_0060[0x58];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  unsigned char pad_00f0[0x20];
};

class PlayerCharacterRef : public TESObjectREFR {};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  bool GetAnimationCanBeInterpolated() const;
};

extern bool DAT_143792a48;
extern BGSSaveLoadGame *DAT_145a73360;
extern TESObjectREFR *DAT_145aa4388;
extern NiCamera *FUN_140d3c6b0();
namespace BShkbAnimationGraphHelpers {
float GetMinimumInterpolationDistance();
}

// src: PC_PDB_2019 0x140dbc9a0
bool Actor::GetAnimationCanBeInterpolated() const {
  if (!DAT_143792a48)
    return false;
  if (unresolved_vfunc_36() != 0)
    return false;
  if (DAT_145a73360 && DAT_145a73360->HasFlag(1))
    return false;
  if (!FUN_140d3c6b0())
    return false;
  TESObjectCELL *pCell = DAT_145aa4388->pParentCell;
  if (!pCell || pCell->cCellState != 8)
    return false;
  NiCamera *pCamera = FUN_140d3c6b0();
  float fDX = pCamera->kWorldTranslate.x - data.Location.x;
  float fDY = pCamera->kWorldTranslate.y - data.Location.y;
  float fDZ = pCamera->kWorldTranslate.z - data.Location.z;
  float fMinDist = BShkbAnimationGraphHelpers::GetMinimumInterpolationDistance();
  bool bResult = fDX * fDX + fDY * fDY + fDZ * fDZ > fMinDist * fMinDist;
  if (bResult) {
    bool bcanNotBeInterpolated = false;
    GetGraphVariableImpl(7, bcanNotBeInterpolated);
    if (!bcanNotBeInterpolated) {
      GetGraphVariableImpl(9, bcanNotBeInterpolated);
      if (!bcanNotBeInterpolated)
        GetGraphVariableImpl(0x23, bcanNotBeInterpolated);
    }
    bResult = !bcanNotBeInterpolated;
  }
  return bResult;
}
}   // namespace f4m_140dbc9a0

// @f4 0x140dbcb20
namespace f4m_140dbcb20 {
extern char DAT_1458d5110;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140dbcb20() const;
};

const void* BGSProcedureRangeExecState::FUN_140dbcb20() const
{
    return &DAT_1458d5110;
}
}   // namespace f4m_140dbcb20

// @f4 0x140dbcb30
namespace f4m_140dbcb30 {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float pointX, float pointY, float pointZ) : x(pointX), y(pointY), z(pointZ) {}
    Point3(const __m128& value)
        : x(_mm_cvtss_f32(value)),
          y(_mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)))),
          z(_mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2))))
    {
    }
};

__declspec(align(16)) struct Point3A
{
    union {
        __m128 q;
        struct { float x, y, z, w; };
    };

    Point3A() {}
    Point3A(const __m128& value) : q(value) {}
};

inline Point3A operator+(const Point3A& left, const Point3A& right)
{
    return Point3A(_mm_add_ps(_mm_load_ps(&left.x), _mm_load_ps(&right.x)));
}

struct Matrix3
{
    __m128 rows[3];
};

inline Point3A operator*(const Matrix3& matrix, Point3A vector)
{
    const __m128 value = _mm_load_ps(&vector.x);
    const __m128 x = _mm_shuffle_ps(value, value, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2));
    return Point3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(y, matrix.rows[1]), _mm_mul_ps(x, matrix.rows[0])),
                              _mm_mul_ps(z, matrix.rows[2])));
}

inline void StorePoint(Point3& destination, const Point3A& source)
{
    const __m128 value = _mm_load_ps(&source.x);
    _mm_store_ss(&destination.x, value);
    _mm_store_ss(&destination.y, _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)));
    _mm_store_ss(&destination.z, _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2)));
}

inline Point3 operator-(const Point3& left, const Point3& right)
{
    Point3 difference(left);
    difference.x -= right.x;
    difference.y -= right.y;
    difference.z -= right.z;
    return difference;
}

struct MotionRecord;
inline void FillRecord(MotionRecord& record, const Matrix3& orientation, const Point3A& translation, float speed, float turnSpeed);

struct MovementListener
{
    const void* methods;

    void OnMove(const Point3A& translation)
    {
        typedef void (*Method)(MovementListener*, const Point3A&);
        static_cast<const Method*>(methods)[1](this, translation);
    }
};

struct InterfaceOwner
{
    const void* methods;

    MovementListener* QueryInterface(const void* identifier)
    {
        typedef MovementListener* (*Method)(InterfaceOwner*, const void*);
        return static_cast<const Method*>(methods)[3](this, identifier);
    }
};

struct ParentCell
{
    const void* methods;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint32_t unknown40;
    uint8_t cellState;
};

struct StateFlags
{
    uint32_t lowFlags : 6;
    uint32_t acceptsRotation : 1;
};

struct CharacterState
{
    StateFlags& Flags()
    {
        const size_t flagsOffset = 0x300;
        return *reinterpret_cast<StateFlags*>(reinterpret_cast<uint8_t*>(this) + flagsOffset);
    }

    bool AcceptsRotation()
    {
        return Flags().acceptsRotation;
    }

    float& PendingPitch()
    {
        const size_t pitchOffset = 0x334;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + pitchOffset);
    }

    float& PendingRoll()
    {
        const size_t rollOffset = 0x338;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + rollOffset);
    }
};

struct ActorProcess;
struct GameState;

struct MotionRecord
{
    Point3 rotatedTranslation;
    Point3 positionChange;
    float speed;
    float turnSpeed;
    float heading;
};

inline void FillRecord(MotionRecord& record, const Matrix3& orientation, const Point3A& translation, float speed, float turnSpeed)
{
    StorePoint(record.rotatedTranslation, orientation * translation);
    record.speed = speed;
    record.turnSpeed = turnSpeed;
}
struct Actor;

extern const uint8_t DAT_146594b20;
extern GameState* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;
extern bool DAT_1458d08b0;
extern bool DAT_1438532f0;
extern const __m128 DAT_142c5af30;
extern const __m128 DAT_142c5aed0;

bool FUN_140e99520(GameState* state);
bool FUN_140ead9f0(GameState* state);
void FUN_140d720c0(Actor* actor, float heading);
CharacterState* FUN_140e72d50(ActorProcess* process);
void FUN_140d982c0(Actor* actor, float pitch);
void FUN_140d98520(Actor* actor, float roll);
bool FUN_1403edf10(Actor* actor);
void FUN_140d8cd80(Actor* actor, float deltaTime, const Point3A& translation, bool notify);
float FUN_140d98240(Actor* actor);
void FUN_141b92840(Matrix3* matrix, float heading, float pitch, float roll);
void FUN_140da8ba0(Actor* actor, const Point3& angles);
float FUN_140e73a10(ActorProcess* process);
float FUN_140e73970(ActorProcess* process);
void FUN_14018a1b0(float* sine, float* cosine, float angle);
void FUN_14040c060(Actor* actor, const Point3A& position);

struct Actor
{
    const void* methods;

    float GetHeading()
    {
        typedef float (*Method)(Actor*);
        return static_cast<const Method*>(methods)[0x638 / sizeof(Method)](this);
    }

    void SetPosition(const Point3A& position, bool notify)
    {
        typedef void (*Method)(Actor*, const Point3A&, bool);
        static_cast<const Method*>(methods)[0x650 / sizeof(Method)](this, position, notify);
    }

    bool UsesAngleUpdate()
    {
        typedef bool (*Method)(Actor*);
        return static_cast<const Method*>(methods)[0x2d0 / sizeof(Method)](this);
    }

    bool BuildMotionResult(const MotionRecord* record, float deltaTime, uint64_t* result)
    {
        typedef bool (*Method)(Actor*, const MotionRecord*, float, uint64_t*);
        return static_cast<const Method*>(methods)[0x940 / sizeof(Method)](this, record, deltaTime, result);
    }

    void ApplyMotionResult(uint64_t* result)
    {
        typedef void (*Method)(Actor*, uint64_t*);
        static_cast<const Method*>(methods)[0x948 / sizeof(Method)](this, result);
    }

    ParentCell* GetParentCell()
    {
        const size_t parentCellOffset = 0xb8;
        return *reinterpret_cast<ParentCell**>(reinterpret_cast<uint8_t*>(this) + parentCellOffset);
    }

    float GetPitch()
    {
        const size_t pitchOffset = 0xc0;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + pitchOffset);
    }

    const Point3A& GetPosition()
    {
        const size_t positionOffset = 0xd0;
        return *reinterpret_cast<const Point3A*>(reinterpret_cast<uint8_t*>(this) + positionOffset);
    }

    const Point3& GetPositionPoint()
    {
        const size_t positionOffset = 0xd0;
        return *reinterpret_cast<const Point3*>(reinterpret_cast<uint8_t*>(this) + positionOffset);
    }

    uint32_t GetLifeState()
    {
        const size_t stateOffset = 0x130;
        return (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + stateOffset) >> 14) & 7;
    }

    ActorProcess* GetProcess()
    {
        const size_t processOffset = 0x300;
        return *reinterpret_cast<ActorProcess**>(reinterpret_cast<uint8_t*>(this) + processOffset);
    }

    InterfaceOwner* GetInterfaceOwner()
    {
        const size_t ownerOffset = 0x318;
        return *reinterpret_cast<InterfaceOwner**>(reinterpret_cast<uint8_t*>(this) + ownerOffset);
    }

    Matrix3 FUN_140408790();
    void FUN_140dbcb30(float deltaTime, const Point3A& translation, const Point3& rotation);
};

// Applies one step of animation-driven translation and rotation to the actor.
void Actor::FUN_140dbcb30(float deltaTime, const Point3A& translation, const Point3& rotation)
{
    InterfaceOwner* owner = GetInterfaceOwner();
    if (owner)
    {
        MovementListener* listener = owner->QueryInterface(&DAT_146594b20);
        if (listener)
            listener->OnMove(translation);
    }

    ParentCell* cell = GetParentCell();
    if (cell && cell->cellState == 8 && !FUN_140e99520(DAT_145aa4388))
    {
        const float headingChange = rotation.z;
        FUN_140d720c0(this, GetHeading() + headingChange);

        CharacterState* state;
        if (GetProcess() && (state = FUN_140e72d50(GetProcess())) != 0 && state->AcceptsRotation())
        {
            state->PendingPitch() = rotation.x + state->PendingPitch();
            state->PendingRoll() = rotation.y + state->PendingRoll();
            state->Flags().acceptsRotation = false;
        }
        else
        {
            const uint32_t lifeState = GetLifeState();
            if (lifeState != 0 && lifeState != 5)
            {
                FUN_140d982c0(this, GetPitch() + rotation.x);
                FUN_140d98520(this, rotation.y);
            }
            else if (this == DAT_1459d6fd0)
            {
                const float reversedPitch = -rotation.x;
                FUN_140d982c0(this, reversedPitch + GetPitch());
            }
        }

        const Point3 previousPosition = GetPositionPoint();
        if (!FUN_1403edf10(this) && (this != DAT_1459d6fd0 || !DAT_1458d08b0))
        {
            FUN_140d8cd80(this, deltaTime, translation, true);
        }
        else
        {
            const float heading = GetHeading();
            float pitch = FUN_140d98240(this);
            if (this == DAT_1459d6fd0 && FUN_140ead9f0(DAT_145aa4388))
                pitch = 0.0f;
            Matrix3 orientation;
            FUN_141b92840(&orientation, heading, pitch, 0.0f);
            SetPosition(GetPosition() + orientation * translation, true);
            if (UsesAngleUpdate())
            {
                FUN_140da8ba0(this, Point3(pitch, 0.0f, heading));
            }
        }

        const uint32_t lifeState = GetLifeState();
        if ((lifeState == 0 || lifeState == 5) && !DAT_1438532f0 && GetProcess())
        {
            const float turnSpeed = FUN_140e73a10(GetProcess());
            const float speed = FUN_140e73970(GetProcess());
            MotionRecord record;
            FillRecord(record, FUN_140408790(), translation, speed, turnSpeed);
            record.positionChange = GetPositionPoint() - previousPosition;
            record.heading = GetHeading();
            uint64_t result = 0;
            if (BuildMotionResult(&record, deltaTime, &result))
                ApplyMotionResult(&result);
        }
    }
    else
    {
        float sine;
        float cosine;
        FUN_14018a1b0(&sine, &cosine, -GetHeading());
        Matrix3 orientation;
        const __m128 cosineLane = _mm_set_ss(cosine);
        const __m128 sineLane = _mm_set_ss(sine);
        orientation.rows[0] = _mm_unpacklo_ps(cosineLane, sineLane);
        orientation.rows[1] = _mm_mul_ps(_mm_shuffle_ps(orientation.rows[0], orientation.rows[0], 0xe1), DAT_142c5af30);
        orientation.rows[2] = DAT_142c5aed0;
        FUN_14040c060(this, GetPosition() + orientation * translation);
    }
}
}   // namespace f4m_140dbcb30
