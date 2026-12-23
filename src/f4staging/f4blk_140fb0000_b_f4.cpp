// src/f4staging/f4blk_140fb0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140fbb2f0
namespace f4m_140fbb2f0 {
extern uint32_t DAT_1438cce04;

class BGSHazard;
class TESObjectCELL;
class TESBoundObject;
class NiPoint3;
class NiNode;
class NiLight;
class Actor;

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

template <class T, int Bits1 = 21, int Bits2 = 5>
class BSPointerHandle {
public:
    BSPointerHandle() : handle(0) {}
    uint32_t handle;
};

struct BSSoundHandle {
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), bState(false) {}
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    bool bState;
};

namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {
template <class T, class DB> class Entry {};
template <class DBTraits> class EntryDB {};
template <class DBTraits, class DB> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT, class DB> class RHandleType {
public:
    RHandleType() : data(0) {}
    uint64_t data;
};
}

class ActorCause {
public:
    BSPointerHandle<Actor> hActor;
    float kOrigin[3];
    int iActorCauseID;
    int iRefCount;
};

class BGSHazard {
public:
    char pad00[0xc8];
    float fLifetime;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() {}
    uint64_t pad08;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
};

class TESForm {
public:
    virtual ~TESForm() {}

    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[5];
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner {
public:
    TESObjectREFR();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void SetActorCause(ActorCause* apActorCause);
    void SetLocationOnReference(NiPoint3 const& arLocation);

    char pad60[0x110 - 0x60];
};

class TESObjectCELL {
public:
    void AddReference(TESObjectREFR* apRef, bool abOnTop);
};

class Hazard : public TESObjectREFR {
public:
    Hazard(BGSHazard* apHazard, TESObjectCELL* apCell, NiPoint3 const& arLocation, ActorCause* apActorCause);

    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> > hHazardDBHandle; // 0x110
    BSPointerHandle<Actor> hOwnerActor;                             // 0x118
    float fAge;                                                     // 0x11c
    float fLifetime;                                                // 0x120
    float fTargetTimer;                                             // 0x124
    float fRadius;                                                  // 0x128
    float fMagnitude;                                               // 0x12c
    BGSHazard* pHazard;                                             // 0x130
    NiPointer<NiLight> spLight;                                     // 0x138
    BSSoundHandle hSound;                                           // 0x140
    unsigned int uiFlags;                                           // 0x148
};

// src: PC_PDB_2019 0x140fbb2f0
Hazard::Hazard(BGSHazard* apHazard, TESObjectCELL* apCell, NiPoint3 const& arLocation, ActorCause* apActorCause)
    : TESObjectREFR()
    , hHazardDBHandle()
    , hOwnerActor()
    , fAge(0.0f)
    , fTargetTimer(0.0f)
    , fRadius(0.0f)
    , fMagnitude(0.0f)
    , pHazard(apHazard)
    , spLight(0)
    , hSound()
    , uiFlags(0)
{
    formType = 0x49;
    SetObjectReference(reinterpret_cast<TESBoundObject*>(apHazard));
    SetLocationOnReference(arLocation);
    hOwnerActor.handle = apActorCause ? apActorCause->hActor.handle : DAT_1438cce04;
    SetActorCause(apActorCause);
    if (apCell) {
        apCell->AddReference(this, false);
    }
    fLifetime = apHazard->fLifetime;
}
}   // namespace f4m_140fbb2f0

// @f4 0x140fbb840
namespace f4m_140fbb840 {
// src: PC_PDB_2019 0x140fbb840

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_HAZARD = 0x5B
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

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
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

enum ENUM_LOD_MULT
{
    LOD_MULT_DEFAULT = 0
};

namespace BSModelDB
{
// src: PDB 1.10.155 (the traits and its argument type: members and bit fields)
struct DBTraits
{
    struct ArgsType
    {
        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

namespace BSResource
{
enum ErrorCode
{
    EC_NONE = 0
};

template <class T>
class EntryDB
{
};

template <class Traits, class DB>
class EntryDBTraits
{
public:
    struct CArgs
    {
    };
};

template <class Payload, class Arguments>
class Entry
{
};

template <class E, class DB>
class RHandleType
{
public:
    E* pEntry;
};
}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiNode>,
                      BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSModelDB
{
// src: PDB 1.10.155 (Request with its parameters)
BSResource::ErrorCode Request(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiFlags);
}


// src: PDB 1.10.155 (the model component's virtual slots up to GetModel); the slots before it are named by their offsets
class TESModel
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel() const;
};

// the bases of BGSHazard before its model component, as one gap; the name is ours
class BGSHazardLeadingBases
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x70];
};

// src: PDB 1.10.155 (the base order and the offsets)
class BGSHazard : public BGSHazardLeadingBases, public TESModel
{
};

// src: PDB 1.10.155 (members, Initialize)
class Hazard
{
public:
    void Initialize();

    uint8_t unknown000[0x110];
    ModelHandle hHazardDBHandle;
    uint8_t unknown118[0x18];
    BGSHazard* pHazard;
};

void Hazard::Initialize()
{
    AutoMemContext memContext(MC_GAME_HAZARD, false, __FILE__, __LINE__);
    BSModelDB::DBTraits::ArgsType args;
    args.eLODFadeMult = LOD_MULT_DEFAULT;
    args.uiLoadLevel = 0;
    args.bPrepareAfterLoad = true;
    args.bFaceGenModel = false;
    args.bUseErrorMarker = true;
    args.bPerformProcess = true;
    args.bCreateFadeNode = false;
    args.bLoadTextures = true;
    BSModelDB::Request(pHazard->GetModel(), hHazardDBHandle, args, 0);
}
}   // namespace f4m_140fbb840
