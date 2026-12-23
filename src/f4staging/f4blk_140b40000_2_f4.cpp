// src/f4staging/f4blk_140b40000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "IMovementState.h"
#include "MagicTarget.h"
#include "Setting.h"
#include "TESFileContainer.h"

// @f4 0x140b42670
namespace f4m_140b42670 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(Number) { data.number = number; }
    ~Value()
    {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = Undefined;
    }

    bool Invoke(const char* name, Value* result, const Value* args, size_t argCount)
    {
        return objectInterface->Invoke(data.object, result, name, args, argCount, (type & TypeMask) == DisplayObject);
    }

private:
    bool IsManaged() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }
    enum { Undefined = 0, Number = 5, DisplayObject = 10, Managed = 0x40, TypeMask = 0x8F };
    class ObjectInterface {
    public:
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool);
        void ObjectRelease(Value*, void*);
    };
    ObjectInterface* objectInterface;
    unsigned type;
    union {
        double number;
        void* object;
    } data;
    void* auxiliaryData;
};
}
}

class NiPoint2 {
public:
    float x, y;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;

public:
    void operator*=(float scale) { _mm_store_ps(&x, _mm_mul_ps(_mm_set1_ps(scale), _mm_load_ps(&x))); }
};
struct TrianglePoint : NiPoint2 {};
struct BarycentricWeights : NiPoint3A {};
bool ComputeEquilateralTriangleWeights(BarycentricWeights&, const TrianglePoint&);

class BGSChargenUtils {
public:
    static bool ConvertWeightToTriangleCoord(NiPoint2&, const NiPoint3&);
    void SetWeight(const NiPoint3&);
};
extern "C" BGSChargenUtils* DAT_145a67420[];
extern "C" unsigned DAT_145a67440;

class IMenu {
protected:
    unsigned char menuState[0x20];
    Scaleform::GFx::Value menuObject;
};
class LooksMenu : public IMenu {
protected:
    void ComputeWeightPoint(const NiPoint2&);
};

inline float ClampWeight(float weight)
{
    return weight > 1.0f ? 1.0f : (weight >= 0.0f ? weight : 0.0f);
}

// src: PC_PDB_2019 0x140b42670
void LooksMenu::ComputeWeightPoint(const NiPoint2& point)
{
    BarycentricWeights weights;
    ComputeEquilateralTriangleWeights(weights, reinterpret_cast<const TrianglePoint&>(point));
    weights.x = ClampWeight(weights.x);
    weights.y = ClampWeight(weights.y);
    weights.z = ClampWeight(weights.z);
    const float sum = weights.x + weights.y + weights.z;
    if (sum > 1.0f)
        weights *= 1.0f / sum;

    NiPoint2 clampedPoint;
    BGSChargenUtils::ConvertWeightToTriangleCoord(clampedPoint, weights);
    Scaleform::GFx::Value args[] = { clampedPoint.x, clampedPoint.y };
    menuObject.Invoke("SetWeightPoint", nullptr, args, 2);
    DAT_145a67420[DAT_145a67440]->SetWeight(weights);
}
}   // namespace f4m_140b42670

// @f4 0x140b42910
namespace f4m_140b42910 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(kNumber) { data.number = number; }
    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = kUndefined;
    }

    bool Invoke(const char* method, Value* result, const Value* args, size_t count)
    {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

private:
    enum ValueType : unsigned {
        kUndefined = 0,
        kNumber = 5,
        kDisplayObject = 10,
        kTypeMask = 0x8f,
    };
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, size_t count,
                    bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        void* object;
        double number;
    } data;
    uintptr_t auxiliaryData;
};
}
}

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    unsigned refCount;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    bool inputEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;

private:
    unsigned char menuState[0x70];
};

class GameMenuBase : public IMenu {
    unsigned char gameMenuState[0x30];
};

struct ChargenCharacterUpdateEvent;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
protected:
    void MoveSculptCursor(float x, float y);
};

class TaskQueueInterface {
public:
    void QueueLooksMenuPick();
};

extern TaskQueueInterface* DAT_145ac64f0;
extern unsigned int DAT_146541f68;
extern unsigned int DAT_146541f6c;
extern float DAT_14377e198;
extern float DAT_14377e19c;
extern const float DAT_14377e168;

// src: PC_PDB_2019 0x140b42910
void LooksMenu::MoveSculptCursor(float x, float y)
{
    DAT_14377e198 = x;
    DAT_14377e19c = y;

    const float margin = DAT_14377e168;
    const float width = static_cast<float>(DAT_146541f68);
    const float maxX = width - margin - 1.0f;
    if (DAT_14377e198 > maxX)
        DAT_14377e198 = maxX;
    else if (!(DAT_14377e198 >= margin))
        DAT_14377e198 = margin;

    const float height = static_cast<float>(DAT_146541f6c);
    const float maxY = height - margin - 1.0f;
    if (DAT_14377e19c > maxY)
        DAT_14377e19c = maxY;
    else if (!(DAT_14377e19c >= margin))
        DAT_14377e19c = margin;

    Scaleform::GFx::Value args[] = {DAT_14377e198 / width, DAT_14377e19c / height};
    menuObj.Invoke("SetCursorPosition", nullptr, args, 2);
    DAT_145ac64f0->QueueLooksMenuPick();
}
}   // namespace f4m_140b42910

// @f4 0x140b42c40
namespace f4m_140b42c40 {
// src: PC_PDB_2019 0x140b42c40 (function name, the parameters apTarget, aMode, apFemaleSpouse, apMaleSpouse and apVendor)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names, the layouts of the
// stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

class Actor;
class PlayerCharacter;
class UIMessageQueue;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x141b41d40, 0x141b41e60 (the constructor from a C string and the destructor); src: PDB 1.10.155 (its
// member)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template, member, the conversion and the member access)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class, base, the destructor, IsActor, the members): the shared header's TESForm declares no
// IsActor; the form type 0x41 is the PDB's ACHR_ID. Actor is only declared here, so the pointer is converted as it is.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class TESObjectREFR : public TESForm
{
protected:
    virtual ~TESObjectREFR();

    unsigned char unknown020[0xf0];
};

// src: PDB 1.10.155 (enumeration INTERACTING_STATE, its enumerators)
enum INTERACTING_STATE
{
    IS_NOT_INTERACTING = 0,
    IS_WAITING_TO_INTERACT = 1,
    IS_INTERACTING = 2,
    IS_WAITING_TO_STOP_INTERACTING = 3,
    IS_COUNT = 4
};

// src: PDB 1.10.155 (class, base, the destructor, QInteractingState, the members): the shared header's ActorState
// declares no QInteractingState
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();

    INTERACTING_STATE QInteractingState() const { return static_cast<INTERACTING_STATE>(nInteractingState); }

protected:
    unsigned int nMoveMode : 14;            // 08
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;          // 0c
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (class, the first three bases, the destructor)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual ~Actor();

protected:
    unsigned char unknown138[0x358];
};

// src: PDB 1.10.155 (class, the first base, the destructor, SetInLooksMenu with its parameter abMenu, the members)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();

    void SetInLooksMenu(bool abMenu) { bInLooksMenu = abMenu; }

protected:
    unsigned char unknown490[0x972];
    bool bIdleChatter : 1;                  // e02
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;
    bool bInLooksMenu : 1;
};

// src: PDB 1.10.155 (class, the nested enumeration EditMode and its enumerators)
class BGSChargenUtils
{
public:
    enum EditMode
    {
        Mode_Chargen = 0,
        Mode_Remake = 1,
        Mode_Haircut = 2,
        Mode_BodyMod = 3
    };
};

// src: PDB 1.10.155 (enumeration UI_MESSAGE_TYPE, the enumerator the code sends)
enum UI_MESSAGE_TYPE
{
    UIMT_SHOW = 1
};

// The function-local static the shared map does not name (src: PDB 1.10.155 for its name)
extern UIMessageQueue* DAT_1458d0ac8;   // QInstancePtr's pinstanceS, UIMessageQueue's singleton

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names
// are ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base,
// QInitialized, QInstance and QInstancePtr). QInstancePtr's function-local static pinstanceS has no map name: the one
// instance this text uses (UIMessageQueue's) is read through its address (the human form's failed test is kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    static bool QInitialized() { return QInstancePtr() != 0; }
    static ObjectType& QInstance() { return *QInstancePtr(); }

private:
    static ObjectType*& QInstancePtr() { return DAT_1458d0ac8; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PC_PDB_2019 0x14204cb90 (AddMessage); src: PDB 1.10.155 (class, base, AddMessage's parameters arMenu and aeType)
class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

// Globals the shared map does not name (src: PDB 1.10.155 for their names)
extern NiPointer<PlayerCharacter> DAT_145aa4388;   // pPlayer
extern bool DAT_145a5d210;                         // EyeTrackingService::bLookAtCamera
extern TESObjectREFR* DAT_145a67400;               // LooksMenuUtils::pTarget1
extern TESObjectREFR* DAT_145a67408;               // LooksMenuUtils::pTarget2
extern TESObjectREFR* DAT_145a67410;               // LooksMenuUtils::pSwapTarget
extern TESObjectREFR* DAT_145a67418;               // LooksMenuUtils::pVendor
extern BGSChargenUtils::EditMode DAT_145a67430;    // LooksMenuUtils::EditMode

namespace LooksMenuUtils
{
    void ShowLooksMenu(TESObjectREFR* apTarget, unsigned int aMode, TESObjectREFR* apFemaleSpouse,
                       TESObjectREFR* apMaleSpouse, TESObjectREFR* apVendor);
}

// src: PC_PDB_2019 0x140b42c40
void LooksMenuUtils::ShowLooksMenu(TESObjectREFR* apTarget, unsigned int aMode, TESObjectREFR* apFemaleSpouse,
                                   TESObjectREFR* apMaleSpouse, TESObjectREFR* apVendor)
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);

    DAT_145a5d210 = true;
    DAT_145a67400 = (apTarget && apTarget->IsActor()) ? apTarget : DAT_145aa4388;

    if (aMode >= BGSChargenUtils::Mode_Haircut && DAT_145a67400->IsActor()->QInteractingState() != IS_INTERACTING)
        return;

    DAT_145a67408 = (apFemaleSpouse && apFemaleSpouse->IsActor()) ? apFemaleSpouse : 0;
    DAT_145a67410 = (apMaleSpouse && apMaleSpouse->IsActor()) ? apMaleSpouse : 0;
    DAT_145a67418 = apVendor;
    DAT_145a67430 = static_cast<BGSChargenUtils::EditMode>(aMode);

    DAT_145aa4388->SetInLooksMenu(true);

    if (UIMessageQueue::QInitialized())
        UIMessageQueue::QInstance().AddMessage(BSFixedString("LooksMenu"), UIMT_SHOW);
}
}   // namespace f4m_140b42c40
