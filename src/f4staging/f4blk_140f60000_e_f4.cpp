// src/f4staging/f4blk_140f60000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140f6eaf0
namespace f4m_140f6eaf0 {
class BGSAction;
class BSStringPool;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState
BGSAction* FUN_140802c30();

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        AP_QUEUED = 0,
        AP_SCRIPT = 1,
        AP_IMMEDIATE = 2
    };

    struct Data
    {
        Data() : fValue(0.0f) {}

        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                Data aData);

    char pad08[0x20];
};

struct BGSActionDataStrings
{
    BSFixedString strAnimEvent;        // 28
    BSFixedString strTargetAnimEvent;  // 30
};

class BGSActionData : public ActionInput, public BGSActionDataStrings
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                  Data aData)
        : ActionInput(aePriority, apSource, apAction, apTarget, aData), uiFlags(0), pSequence(NULL), pSequenceData(NULL)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiFlags;        // 38
    void* pSequence;         // 40
    void* pSequenceData;     // 48
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                  Data aData)
        : BGSActionData(aePriority, apSource, apAction, apTarget, aData), uiResult(0), uiAnimFlags(0)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();

    uint32_t uiResult;       // 50
    uint32_t pad54;          // 54
    uint32_t uiAnimFlags;    // 58
};

template <class Handler, class Parameter>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();

protected:
    virtual bool executeHandler(Handler& arHandler, const Parameter& arParameter) = 0;

    uint32_t uiRefCount;
};

class ReevaluateGraphStateHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6eaf0
bool ReevaluateGraphStateHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    TESActionData actionData(ActionInput::AP_IMMEDIATE, &arActor, FUN_140802c30(), NULL, ActionInput::Data());
    return actionData.DoIt();
}
}   // namespace f4m_140f6eaf0

// @f4 0x140f6ef40
namespace f4m_140f6ef40 {
class Actor;
class BSFixedString;
class NiAVObject;
class TESObjectREFR;
class TESForm;
class BGSKeyword;
struct FormVirtuals { void* entries[51]; TESObjectREFR* (*asReference)(TESForm*); void* referenceEntries[88]; NiAVObject* (*get3D)(TESObjectREFR*); };
class TESForm { public: FormVirtuals* methods; };
class TESBoundObject : public TESForm {};
enum ENUM_FORM_ID { FormNone };
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); long references; };
class BGSObjectInstance { TESForm* form; TBO_InstanceData* data; public: BGSObjectInstance(TESForm*,TBO_InstanceData*); ~BGSObjectInstance() { TBO_InstanceData* held=data; if(held && !_InterlockedDecrement(&held->references)) delete held; } };
class AIProcess { public: TESForm* GetCurrentRetrieveTarget() const; void SetCurrentRetrieveTarget(TESForm*,Actor*); };
class ExtraDataList { public: TBO_InstanceData* GetInstanceData() const; };
class TESObjectREFR : public TESForm { public:
    TESBoundObject* Base() const { return *reinterpret_cast<TESBoundObject*const*>(reinterpret_cast<const char*>(this)+0xe0); }
    ExtraDataList* Extras() const { return *reinterpret_cast<ExtraDataList*const*>(reinterpret_cast<const char*>(this)+0x100); }
    bool HasInventoryItem(const BGSObjectInstance&) const;
    bool ActivateRef(TESObjectREFR*,TESBoundObject*,int,bool,bool,bool);
};
class Actor : public TESObjectREFR { public: void QueueAttachDogObject(ENUM_FORM_ID,NiAVObject*,TESBoundObject*); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(BGSKeyword*,TBO_InstanceData*) const=0; };
class BGSKeywordForm { public: static BGSKeywordForm* GetFormAsKeywordForm(TESForm*); IKeywordFormBase* Keywords() { return reinterpret_cast<IKeywordFormBase*>(reinterpret_cast<char*>(this)+8); } };
namespace AttachReference { struct Event { Actor* actor; }; void SendEvent(Event&); }
extern BGSKeyword* DAT_1459d71c8;
extern TESObjectREFR* DAT_145aa4388;
extern int GetExtraDataStackCount(const void*);
class AttachReferenceHandler { protected: virtual bool executeHandler(Actor&,const BSFixedString&); };
// src: PC_PDB_2019 0x140f6ef40
bool AttachReferenceHandler::executeHandler(Actor& actor,const BSFixedString&) {
    AIProcess* process=*reinterpret_cast<AIProcess**>(reinterpret_cast<char*>(&actor)+0x300);
    if (process && process->GetCurrentRetrieveTarget()) {
        TESForm* target=process->GetCurrentRetrieveTarget();
        TESObjectREFR* ref=target->methods->asReference(target);
        if (ref) {
            BGSKeyword* keyword=DAT_1459d71c8;
            BGSKeywordForm* keywords=BGSKeywordForm::GetFormAsKeywordForm(ref->Base());
            BGSObjectInstance instance(ref,ref->Extras()->GetInstanceData());
            if (DAT_145aa4388->HasInventoryItem(instance)) { process->SetCurrentRetrieveTarget(0,&actor); return true; }
            if (keyword && keywords) {
                TBO_InstanceData* data=ref->Extras()->GetInstanceData();
                if (keywords->Keywords()->HasKeyword(keyword,data)) return true;
            }
            {
                NiAVObject* model=ref->methods->get3D(ref);
                int count=static_cast<short>(GetExtraDataStackCount(ref->Extras()));
                if (model) {
                    TESBoundObject* base=ref->Base();
                    actor.QueueAttachDogObject(static_cast<ENUM_FORM_ID>(reinterpret_cast<const unsigned char*>(base)[0x1a]),model,base);
                }
                ref->ActivateRef(&actor,0,count,false,false,false);
            }
            return true;
        }
    }
    AttachReference::Event event={&actor};
    AttachReference::SendEvent(event);
    return true;
}
}   // namespace f4m_140f6ef40
