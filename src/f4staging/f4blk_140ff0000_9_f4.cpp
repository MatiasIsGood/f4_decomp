// src/f4staging/f4blk_140ff0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140ff9600
namespace f4m_140ff9600 {
class BGSAction:public TESForm {};class TESIdleForm;
class BSFixedString {public:const char* pString;BSFixedString();~BSFixedString();};
class ActionInput {
public:
    enum ACTIONPRIORITY {CombatPriority=2};
    struct Data {union {float fData;int iData;unsigned int uiData;};};
    virtual ~ActionInput();
    TESObjectREFR* spRef;TESObjectREFR* spTargetRef;BGSAction* pAction;ACTIONPRIORITY ePriority;Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class ActionOutput {
public:BSFixedString AnimEvent,TargetAnimEvent;int iResult;TESIdleForm* pSequence;const TESIdleForm* pAnimObjIdle;unsigned int uiSequenceIndex;
    ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0){}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:unsigned int uiFlags;
    BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data):ActionInput(priority,actor,action,target,data),uiFlags(0){}
};
class TESActionData:public BGSActionData {
public:
    virtual ~TESActionData();
    TESActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data):BGSActionData(priority,actor,action,target,data){}
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:ScrapHeap* pScrapHeap;void* pBuffer;unsigned int uiAllocSize;
    BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0){}
};
void FUN_141b10d00(BSTArrayBase*);
template<class T>class BSScrapArray:public BSScrapArrayAllocator,public BSTArrayBase {
public:BSScrapArray(){FUN_141b10d00(this);}
};
namespace AnimationSystemUtils {class UtilsClipData;}
class BGSDefaultObjectManager {public:unsigned char formState[32];TESForm* pObjectArray[394];};
template<class T>class BSTSingletonImplicit {public:static T& QInstance();};
extern int DAT_1437b45b0[];
class CombatAnimation {
public:
    enum ANIM {UnknownAnimation=0};enum STATE {InitialState=0};
    TESActionData ActionData;BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;STATE eState;
    CombatAnimation(Actor* apActor,ANIM aeAnim,ActionInput::Data aActionData);
};
// src: PC_PDB_2019 0x140ff9600
CombatAnimation::CombatAnimation(Actor* apActor,ANIM aeAnim,ActionInput::Data aActionData):ActionData(ActionInput::CombatPriority,apActor,0,0,aActionData),eState(InitialState) {
    int index=DAT_1437b45b0[aeAnim];
    ActionData.pAction=static_cast<BGSAction*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[index]);
}
}   // namespace f4m_140ff9600

// @f4 0x140ff96c0
namespace f4m_140ff96c0 {
void FUN_141b10d00(BSTArrayBase* base);

class TESObjectREFR;
class BGSAction;
class TESIdleForm;

class BSFixedString
{
public:
    BSFixedString();

    void* pData;
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_DEFAULT
    };

    struct Data
    {
        unsigned int uiData;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData);

public:
    char inputState[0x20];
};

class ActionOutput
{
public:
    ActionOutput() : eResult(0), pSequence(0), pIdleForm(0), uiSequenceIndex(0) {}

    BSFixedString AnimationEvent;
    BSFixedString TargetAnimationEvent;
    int eResult;
    TESIdleForm* pSequence;
    TESIdleForm* pIdleForm;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData), uiFlags(0)
    {
    }
    virtual ~BGSActionData();

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aActionData)
    {
    }
    virtual ~TESActionData();
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), data(0), capacity(0) {}

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() { FUN_141b10d00(&base); }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

namespace AnimationSystemUtils {
struct UtilsClipData;
}

class Actor;

class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE
    };

    CombatAnimation(Actor* apActor, BGSAction* apAction, ActionInput::Data aActionData);

    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
};

// src: PC_PDB_2019 0x140ff96c0
CombatAnimation::CombatAnimation(Actor* apActor, BGSAction* apAction, ActionInput::Data aActionData)
    : ActionData(static_cast<ActionInput::ACTIONPRIORITY>(2), reinterpret_cast<TESObjectREFR*>(apActor), apAction, 0, aActionData),
      eState(STATE_NONE)
{
}
}   // namespace f4m_140ff96c0

// @f4 0x140ff9750
namespace f4m_140ff9750 {
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;};
class BGSAction:public TESForm {};
class TESObjectREFR {public:virtual ~TESObjectREFR();};
class Actor:public TESObjectREFR {};
template<class T> class NiPointer {T* ptr;};
class ActionInput {
public:
    struct Data {union {float fData;int iData;unsigned int uiData;};Data():fData(0) {}};
    enum ACTIONPRIORITY {};
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef,spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class BSFixedString {const char* data;public:BSFixedString();};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent,TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0) {}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:
    unsigned int uiFlags;
    BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data)
        :ActionInput(priority,actor,action,target,data),uiFlags(0) {}
};
class TESActionData:public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data)
        :BGSActionData(priority,actor,action,target,data) {}
    virtual ~TESActionData();
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
    BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0) {}
};
extern "C" void FUN_141b10d00(BSTArrayBase*);
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){FUN_141b10d00(this);}};
template<class T> class BSScrapArray:public BSScrapArrayAllocator,public ArrayBaseConstructor {};
namespace AnimationSystemUtils {class UtilsClipData;}
template<class T> class BSTSingletonImplicit {public:static T& QInstance();};
class BGSDefaultObjectManager:public TESForm {public:TESForm* pObjectArray[394];bool pObjectInitArray[394];};
extern int DAT_1437b45b0[];
class CombatAnimation {
public:
    enum ANIM {};
    enum STATE {};
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
    CombatAnimation(Actor*,TESObjectREFR*,ANIM,ActionInput::Data);
};
// src: PC_PDB_2019 0x140ff9750
CombatAnimation::CombatAnimation(Actor* actor,TESObjectREFR* target,ANIM anim,ActionInput::Data data)
    :ActionData(static_cast<ActionInput::ACTIONPRIORITY>(2),actor,0,target,data),eState(static_cast<STATE>(0)) {
    int index=DAT_1437b45b0[anim];
    BGSDefaultObjectManager& manager=BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    ActionData.pAction=static_cast<BGSAction*>(manager.pObjectArray[index]);
}
}   // namespace f4m_140ff9750

// @f4 0x140ff9810
namespace f4m_140ff9810 {
// src: PC_PDB_2019 0x140ff9810
// CombatAnimation::CombatAnimation: the combat AI's animation request, an action (priority 2) by the actor on the
// target, plus an empty scrap array for the clips it selects.

class TESObjectREFR;
class Actor;
class BGSAction;
class ScrapHeap;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;    // 00
};

void FUN_141b10d00(BSTArrayBase* apArray);  // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
    };

    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

    TESObjectREFR* pSource;         // 08
    TESObjectREFR* pTarget;         // 10
    BGSAction* pAction;             // 18
    ACTIONPRIORITY ePriority;       // 20
    Data kData;                     // 24
};

// Reasoned: the animation events and sequence an action resolved to, as a second base without a vtable (the
// constructor builds these before TESActionData's vtable store); field names describe their roles.
class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimData(0), uiSequenceIndex(0) {}

    BSFixedString strAnimEvent;         // 00
    BSFixedString strTargetAnimEvent;   // 08
    unsigned int uiResult;              // 10
    void* pSequence;                    // 18
    void* pAnimData;                    // 20
    unsigned int uiSequenceIndex;       // 28
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public ActionInput, public ActionOutput
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        ActionInput(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0)
    {
    }
    virtual ~TESActionData();

    unsigned int uiFlags;   // 58
};

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    ScrapHeap* pScrapHeap;      // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSScrapArray<T>: allocator then the element count)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { FUN_141b10d00(this); }
};

namespace AnimationSystemUtils {
    struct UtilsClipData;
}

class CombatAnimation
{
public:
    enum STATE
    {
    };

    CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, BGSAction* apAction, ActionInput::Data aActionData);

    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
    STATE eState;                                                   // 80
};

CombatAnimation::CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, BGSAction* apAction, ActionInput::Data aActionData) :
    ActionData(ActionInput::ACTIONPRIORITY(2), (TESObjectREFR*)apActor, apAction, apTarget, aActionData),
    eState(STATE(0))
{
}
}   // namespace f4m_140ff9810
