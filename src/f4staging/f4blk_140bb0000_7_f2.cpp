// src/f4staging/f4blk_140bb0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"

// @f4 0x140bb76f0
namespace f4m_140bb76f0 {
// src: PC_PDB_2019 0x140bb76f0 (function name, parameters and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class BSFixedString;
class ButtonEvent;
class UIMessage;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
enum MENU_RENDER_CONTEXT
{
};
enum UI_MESSAGE_RESULTS
{
};
template <class T> class NiRect;

namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum DIALOGUE_SUBTYPE
{
    DST_MISC_BREATH_EXIT_BOW_ZOOM_SOUND = 0x6b
};

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum ACTOR_VALUE_MODIFIER
{
    AVM_DAMAGE = 2
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
            };

        public:
            enum ValueType
            {
                VT_DisplayObject = 0x0a
            };

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18, members and QPriority; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

    unsigned char QPriority() const { return ucDepthPriority; }

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x20];       // 40
    bool bPassesTopMenuTest;        // 60
    bool bMenuCanBeVisible;         // 61
    bool bHasQuadsForCumstomRenderer;  // 62
    bool bHasDoneFirstAdvanceMovie;    // 63
    unsigned char ucDepthPriority;     // 64
    uint8_t unknown065[0xb];           // 65
};

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void unknown098();

public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base; the size, 0x100)
class ScopeMenu : public GameMenuBase
{
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    uint8_t unknown0e0[0x20];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

class ActorValueInfo;

// src: PDB 1.10.155 (class, virtual slots 0 to 10; the size, 0x8)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
    virtual void RestoreActorValue(const ActorValueInfo&, float);
    virtual void SetActorValue(const ActorValueInfo&, float);
    virtual bool GetIsPlayerOwner() const;
};

// src: PDB 1.10.155 (the first eight bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    uint8_t unknown060[0xb0];
};

// src: PDB 1.10.155 (base, the two members the code calls; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    void HeavyBreath(DIALOGUE_SUBTYPE, bool);
    const ActorValueInfo& GetActionCostActorValue() const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base, the bit fields at the end and the two accessors the code uses; the size, 0xE10)
class PlayerCharacter : public Actor
{
public:
    bool QSteadyingWeapon() const { return bSteadyingWeapon; }
    void SetSteadyingWeapon(bool abSteadyingWeapon) { bSteadyingWeapon = abSteadyingWeapon; }

    uint8_t unknown490[0x970];
    uint8_t unknown0e00[0x1];
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    uint8_t unknown0e02[0xe];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// a .data float with no name in the shared map, read as the second argument of the scope drain calculation
extern float DAT_145b5b6d0;

// src: PC_PDB_2019 0x140661be0
class CombatFormulas
{
public:
    static float CalcScopeSteadyActionPointDrain(Actor& arActor, float afValue);
};

void ScopeMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    GameMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (DAT_145aa4388->QSteadyingWeapon())
    {
        DAT_145aa4388->ModActorValue(AVM_DAMAGE, DAT_145aa4388->GetActionCostActorValue(),
            CombatFormulas::CalcScopeSteadyActionPointDrain(*DAT_145aa4388, DAT_145b5b6d0));
        if (DAT_145aa4388->GetActorValue(DAT_145aa4388->GetActionCostActorValue()) <= 0.0f)
        {
            DAT_145aa4388->HeavyBreath(DST_MISC_BREATH_EXIT_BOW_ZOOM_SOUND, false);
            DAT_145aa4388->SetSteadyingWeapon(false);
        }
    }
}
}   // namespace f4m_140bb76f0
