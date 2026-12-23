// src/f4staging/f4blk_140700000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>

// @f4 0x14070cc60
namespace f4m_14070cc60 {
class BSFixedString {
public:
  const char *data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

class IAIWorldLocation {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual bool v3(Actor *apActor);
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual bool v19();
};

class BGSProcessContext;

class BGSProcedureTravelExecState {
public:
  void Init(const IAIWorldLocation *apDestination);
  void Process(BGSProcessContext &arContext, bool abRideHorse);
};

class IProcedureTreeExecState {
public:
  virtual void v0();
  virtual void v1();
};

struct ExecStateCreator {
  virtual void dummy();
  virtual IProcedureTreeExecState *Create();
};

template <class T> struct Entry {
  const char *key;
  T *value;
  Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  Entry<T> *sentinel;
  Entry<T> local[N];
  Entry<T> *entries;

  __forceinline Entry<T> *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.data) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != sentinel);
      }
    }
    return found;
  }
};
extern FactoryManager<ExecStateCreator, 256> &FUN_1406bf130();
extern BSFixedString DAT_1458ceba8;

class BGSProcedureUseMagicExecState {
public:
  void *vtbl;
  void *sink;
  char pad[0x10];
  IAIWorldLocation *pLocation;
  char pad28[8];
  BGSProcedureTravelExecState *pTravelExecState;
};

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  BGSProcedureUseMagicExecState *pExecState;
  void SetNodeFailed();
};

class BGSProcedureUseMagic {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9(BGSProcessContext &arContext);
protected:
  void ProcessLow(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x14070cc60
void BGSProcedureUseMagic::ProcessLow(BGSProcessContext &arContext) const {
  Actor *pActor = arContext.pData->pActor;
  if (!pActor->pCurrentProcess)
    return;
  BGSProcedureUseMagicExecState *pState = arContext.pExecState;
  IAIWorldLocation *pLocation = pState->pLocation;
  if (!pLocation || !pLocation->v19()) {
    const_cast<BGSProcedureUseMagic *>(this)->v9(arContext);
    pLocation = pState->pLocation;
  }
  if (pLocation && pLocation->v19()) {
    if (!pLocation->v3(pActor)) {
      if (!pState->pTravelExecState) {
        IProcedureTreeExecState *state = 0;
        Entry<ExecStateCreator> *it = FUN_1406bf130().Find(DAT_1458ceba8);
        if (it && it->value)
          state = it->value->Create();
        pState->pTravelExecState = static_cast<BGSProcedureTravelExecState *>(static_cast<void *>(state));
        pState->pTravelExecState->Init(pLocation);
      }
      if (pState->pTravelExecState)
        pState->pTravelExecState->Process(arContext, false);
    }
  } else {
    arContext.SetNodeFailed();
  }
}
}   // namespace f4m_14070cc60

// @f4 0x14070cdd0
namespace f4m_14070cdd0 {
class IProcedureTreeExecState {public:virtual ~IProcedureTreeExecState();};
template<class T,class B> class BGSTypedItem:public B {};
template<class T> class BSTEventSink {public:virtual ~BSTEventSink();};
struct TESSpellCastEvent;
class TESObjectREFR;
class IAIWorldLocation;
class BGSProcedureTravelExecState;
class MagicItem;
extern unsigned int DAT_1438cce04;
template<unsigned IndexBits,unsigned AgeBits> class BSUntypedPointerHandle {
public:unsigned int uiHandle;BSUntypedPointerHandle():uiHandle(DAT_1438cce04) {}
};
template<class T,class H> class BSPointerHandle:public H {};
namespace MagicSystem {enum CastingSource {};}
extern "C" void FUN_140437750(BSTEventSink<TESSpellCastEvent>* sink);
class BGSProcedureUseMagicExecState:public BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>,public BSTEventSink<TESSpellCastEvent> {
public:
    enum USEMAGIC_MOVEMENT_STATE {};
    enum USEMAGIC_CASTING_STATE {};
    enum USEMAGIC_FAILURE_REASON {};
    USEMAGIC_MOVEMENT_STATE eMovementState;
    USEMAGIC_CASTING_STATE eCastingState;
    USEMAGIC_FAILURE_REASON eCastFailureInfo;
    const IAIWorldLocation* pLocation;
    const IAIWorldLocation* pTargetLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    MagicItem* pMagic;
    unsigned int uiSpellType;
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hCaster,hTarget;
    MagicSystem::CastingSource eCastingSource;
    short sSpellsToCast;
    float fTimer,fMaxRange;
    BGSProcedureUseMagicExecState();
    virtual ~BGSProcedureUseMagicExecState();
};
// src: PC_PDB_2019 0x14070cdd0
BGSProcedureUseMagicExecState::BGSProcedureUseMagicExecState()
    :eMovementState(static_cast<USEMAGIC_MOVEMENT_STATE>(3)),eCastingState(static_cast<USEMAGIC_CASTING_STATE>(2)),eCastFailureInfo(static_cast<USEMAGIC_FAILURE_REASON>(0)),
    pLocation(0),pTargetLocation(0),pTravelExecState(0),pMagic(0),uiSpellType(0),eCastingSource(static_cast<MagicSystem::CastingSource>(1)),sSpellsToCast(0),fTimer(0),fMaxRange(0) {
    FUN_140437750(this);
}
}   // namespace f4m_14070cdd0

// @f4 0x14070ce50
namespace f4m_14070ce50 {
extern const void* DAT_142cfa188[];
extern const void* DAT_142cfa1d8[];
extern const void* DAT_142cfa168[];
extern const void* DAT_142c49808[];

struct SpellCastSink
{
    const void* dispatch;
};

struct UseMagicExecutionState
{
    const void* dispatch;
    SpellCastSink spellCastSink;

    void FUN_14070ce50();
};

void FUN_14070d000(UseMagicExecutionState* state);
void FUN_140437780(SpellCastSink* sink);

void UseMagicExecutionState::FUN_14070ce50()
{
    dispatch = DAT_142cfa188;
    spellCastSink.dispatch = DAT_142cfa1d8;
    FUN_14070d000(this);
    FUN_140437780(&spellCastSink);
    spellCastSink.dispatch = DAT_142cfa168;
    dispatch = DAT_142c49808;
}
}   // namespace f4m_14070ce50

// @f4 0x14070ceb0
namespace f4m_14070ceb0 {
// src: RTTI (BGSProcedureUseMagicExecState). Virtual slot 1, an event handler: resolves the procedure's target
// handle (+0x3c); when the event is about that target and the procedure's spell (+0x30, id at +0x14) and the
// state is 6 (casting), one cast is used up (+0x48) and the state becomes 5. Always continues (returns 0).

// src: modding community (BSHandleRefObject: reference count in the low 10 bits)
class BSHandleRefObject14070ceb0
{
public:
    virtual ~BSHandleRefObject14070ceb0();
    virtual void DeleteThis();

    void DecRefHandle() throw()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject, ...)
struct TESObjectREFR14070ceb0
{
    char formPart[0x20];
    BSHandleRefObject14070ceb0 handleRefObject;   // 20
};

// src: Gamebryo (NiPointer<T>), with the reference's handle count
struct RefPtr14070ceb0
{
    RefPtr14070ceb0() : object(0) {}
    ~RefPtr14070ceb0() throw()
    {
        if (object)
            object->handleRefObject.DecRefHandle();
    }

    TESObjectREFR14070ceb0* object;
};

bool FUN_14000ab60(const uint32_t* handle, RefPtr14070ceb0& out) throw();   // look up a reference by handle

struct MagicItem14070ceb0
{
    char unk00[0x14];
    uint32_t id;   // 14
};

struct SpellEvent14070ceb0
{
    TESObjectREFR14070ceb0* caster;   // 00
    uint32_t spellID;                 // 08
};

// src: RTTI (BGSProcedureUseMagicExecState)
class BGSProcedureUseMagicExecState
{
public:
    virtual ~BGSProcedureUseMagicExecState();
    virtual int ProcessEvent(const SpellEvent14070ceb0& event, void* source);   // slot 1

    char unk08[0x0c - 0x08];
    int32_t state;                 // 0c
    char unk10[0x30 - 0x10];
    MagicItem14070ceb0* spell;     // 30
    char unk38[0x3c - 0x38];
    uint32_t targetHandle;         // 3c
    char unk40[0x48 - 0x40];
    int16_t castsLeft;             // 48
};

int BGSProcedureUseMagicExecState::ProcessEvent(const SpellEvent14070ceb0& event, void* source)
{
    RefPtr14070ceb0 target;
    FUN_14000ab60(&targetHandle, target);
    if (target.object) {
        if (spell && target.object == event.caster && event.spellID == spell->id && state == 6) {
            --castsLeft;
            state = 5;
        }
    }
    return 0;
}
}   // namespace f4m_14070ceb0

// @f4 0x14070cf40
namespace f4m_14070cf40 {
struct ActorStuff_14070cf40;

struct Ref_14070cf40 {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24(void* p);
};

struct Process_14070cf40 {
	uint8_t pad[0x300];
	void* high;
};

struct Actor_14070cf40 : Ref_14070cf40 {
	uint8_t pad[0x130 - sizeof(void*)];
	uint32_t flags;
	uint8_t pad2[0x300 - 0x134];
	void* high;
};

struct Exec_14070cf40 {
	virtual void v0();
	uint8_t pad[0x38 - 8];
	void* item;
	uint8_t pad2[0x4c - 0x40];
	uint32_t index;
	void FUN_14070cf40(Actor_14070cf40** pActor);
};

void FUN_140dafed0(Actor_14070cf40* a);
void FUN_140d982c0(Actor_14070cf40* a, float f);
Ref_14070cf40* FUN_140e117f0(Actor_14070cf40* a, uint32_t idx);
void FUN_140c63910(Ref_14070cf40* r, int z);
void FUN_140e45650(void* h, Actor_14070cf40* a, bool b);
void FUN_140e79380(void* h, int z);
void FUN_140e793c0(void* h, int z);
void FUN_140e378f0(void* h, int z);
void FUN_140e47490(void* h, int z);

void Exec_14070cf40::FUN_14070cf40(Actor_14070cf40** pActor)
{
	Actor_14070cf40* actor = *pActor;
	FUN_140dafed0(actor);
	FUN_140d982c0(actor, 0.0f);
	actor->flags &= 0xbfffffff;
	if (item) {
		Ref_14070cf40* r = FUN_140e117f0(actor, index);
		if (r) {
			FUN_140c63910(r, 0);
			r->v24(0);
		}
	}
	void* h = actor->high;
	if (h) {
		FUN_140e45650(h, actor, true);
		FUN_140e79380(h, 0);
		FUN_140e793c0(h, 0);
		FUN_140e378f0(h, 0);
		FUN_140e47490(h, 0);
	}
}
}   // namespace f4m_14070cf40
