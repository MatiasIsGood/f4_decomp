// src/f4staging/f4blk_140f20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x140f28070
namespace f4m_140f28070 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_1465946a0;

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class RefObject_140f28070
{
public:
    virtual void DeleteThis(uint32_t flags);   // 0x00
    volatile long refCount;                    // 0x08
};

class Interface_140f28070
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Notify(RefObject_140f28070* object);   // 0x18
};

class Provider_140f28070
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Interface_140f28070* Query(const void* type);   // 0x18
};

RefObject_140f28070* FUN_142537e80(void* memory, uint32_t a, void* b, void* c, void* d) throw();

struct Controller_140f28070
{
    char pad00[0x58];
    RefObject_140f28070* object;    // 0x58
};

void FUN_140f28070(Controller_140f28070* self, uint32_t a, void* b, void* c, void* d)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb8, 0, false);
    RefObject_140f28070* created = memory ? FUN_142537e80(memory, a, b, c, d) : 0;
    RefObject_140f28070* old = self->object;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        self->object = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    Provider_140f28070* base = (Provider_140f28070*)((char*)self - 0x130);
    Interface_140f28070* iface = base->Query(&DAT_1465946a0);
    if (iface)
        iface->Notify(self->object);
}
}   // namespace f4m_140f28070

// @f4 0x140f28260
namespace f4m_140f28260 {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: the referenced object, a value at +0xA0 tested by FUN_141b42170
struct MovementControllerPathTarget {
    DirectControlInterface base;   // 00 (reference counted)
    uint8_t unk10[0x90];
    uint8_t unkA0[8];              // A0
};

// src: reasoned layout from this function: the object the controller's lookup returns (slot 2 is called)
class MovementControllerService {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

// src: RTTI (MovementControllerNPC's base at -0x130 from this interface: slot 3 looks a service up by key)
class MovementControllerNPCLookupView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual MovementControllerService* v03(const void* key);
};

// src: RTTI (MovementControllerNPC's interface at +0x130); fields from this function
struct MovementControllerNPCResetView {
    uint8_t unk00[0x58];
    MovementControllerPathTarget* target;   // 58 (holds a reference)
    void* unk60;                            // 60
};

int32_t FUN_141b42170(void* value);                 // tests the target's value
void FUN_140f92560(void* owner, void* value);       // hands the value to +0x60
extern uint8_t DAT_146594698;                       // the key for the lookup

// src: RTTI (slot 5 of MovementControllerNPC's interface vtable at +0x130); the function's name is not known. Passes
// the target's value to +0x60 when both are set and the value tests non-zero, drops the target reference, then calls
// slot 2 of the service the controller finds for DAT_146594698.
void FUN_140f28260(MovementControllerNPCResetView* view)
{
    if (view->unk60 && view->target && FUN_141b42170(view->target->unkA0)) {
        FUN_140f92560(view->unk60, view->target->unkA0);
    }
    MovementControllerPathTarget* old = view->target;
    if (old) {
        view->target = 0;
        if (_InterlockedDecrement(&old->base.refCount) == 0) {
            old->base.DeletingDestructor(1);
        }
    }
    MovementControllerNPCLookupView* controller =
        reinterpret_cast<MovementControllerNPCLookupView*>(reinterpret_cast<char*>(view) - 0x130);
    MovementControllerService* service = controller->v03(&DAT_146594698);
    if (service) {
        service->v02();
    }
}
}   // namespace f4m_140f28260

// @f4 0x140f28300
namespace f4m_140f28300 {
struct Object;

struct Object
{
	char pad00[0x58];
	unsigned __int64 u58;
	unsigned __int64 u60;
};

unsigned char FUN_140f924d0(unsigned __int64, unsigned __int64);

unsigned char FUN_140f28300(Object* apThis)
{
	unsigned __int64 v0 = apThis->u58;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u60;
	if (v1)
	{
	unsigned char r0 = FUN_140f924d0(v1, v0 + 0xa0);
	unsigned __int64 v2 = r0;
	if ((unsigned char)v2)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f28300

// @f4 0x140f28340
namespace f4m_140f28340 {
bool FUN_140d7d940(void* format);

struct Voice_141afb130 {
    char unk00[0x60];
    void* format;  // 60
};

// src: reasoned; true when the voice has a format and FUN_140d7d940 accepts it. Name unknown.
bool FUN_140f28340(const Voice_141afb130* voice)
{
    void* format = voice->format;
    return format && FUN_140d7d940(format);
}
}   // namespace f4m_140f28340

// @f4 0x140f285a0
namespace f4m_140f285a0 {
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_142936bcc(void* self);
extern "C" uint32_t DAT_145ad3038;
extern "C" uint64_t DAT_145ad3030;
extern "C" uint64_t DAT_142be5170;

struct FUN_140f285a0_Obj {
    virtual void* Unk00();
    virtual void* Unk08();
    virtual void* Unk10();
    virtual void* Unk18(void* name);
};

struct FUN_140f285a0_Result {
    virtual void Unk00();
    virtual void Unk08(uint8_t flag);
};

extern "C" void FUN_140f285a0(FUN_140f285a0_Obj* self, uint8_t flag)
{
    if ((DAT_145ad3038 & 1) == 0) {
        DAT_145ad3038 |= 1;
        FUN_141b41d40(&DAT_145ad3030, "IMovementSetSprinting");
        FUN_142936bcc(&DAT_142be5170);
    }
    FUN_140f285a0_Result* result = static_cast<FUN_140f285a0_Result*>(self->Unk18(&DAT_145ad3030));
    if (result != nullptr) {
        result->Unk08(flag);
    }
}
}   // namespace f4m_140f285a0

// @f4 0x140f28690
namespace f4m_140f28690 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual Object2* vf3(void*);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

extern int DAT_145ad3038;
extern unsigned char DAT_145ad3030[];
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142be5170();

void FUN_140f28690(Object* apArg1, unsigned char apArg2)
{
    if ((DAT_145ad3038 & 1) == 0)
    {
        DAT_145ad3038 = DAT_145ad3038 | 1;
        FUN_141b41d40(DAT_145ad3030, "IMovementSetSprinting");
        FUN_142936bcc(FUN_142be5170);
    }
    Object2* result3 = (Object2*)apArg1->vf3(DAT_145ad3030);
    if (result3 != 0)
    {
        result3->vf3(apArg2);
    }
}
}   // namespace f4m_140f28690

// @f4 0x140f28710
namespace f4m_140f28710 {
// A shared configuration object.  src: reasoned name
struct ProcedureConfiguration {
    char pad00[0x418];  // +0x000
    void* field418;     // +0x418
};

// The shared data block passed to the virtual calls.  src: reasoned name
extern "C" char DAT_1458e1b10[];

// The two candidate procedure names.  src: reasoned name
extern "C" const char* DAT_145ac6118;
extern "C" const char* DAT_145ac6110;

// The process-wide context whose +0x30 sub-object is the second argument.
// src: reasoned name
extern "C" char* DAT_1459da218;

// Tests the configuration's current state.  src: reasoned name
extern "C" bool FUN_140d71a40(ProcedureConfiguration* configuration);

// Looks up a procedure by name.  src: reasoned name
extern "C" bool FUN_1424ecb00(void* self, const char* name);

struct ProcedureExecState;

// The exec state's virtual interface.  src: reasoned name
struct ProcedureExecStateVtable {
    void* slot0;                                                  // +0x00
    void (*slot1)(ProcedureExecState*, void*, void*);             // +0x08
    void (*slot2)();                                              // +0x10
    void* (*slot3)(ProcedureExecState*, void*);                   // +0x18
};

// A procedure execution state.  src: reasoned name
struct ProcedureExecState {
    ProcedureExecStateVtable* vtable;  // +0x000
    char pad08[0x188];                 // +0x008
    ProcedureConfiguration* config;    // +0x190
    char pad198[0xc];                  // +0x198
    bool entered;                      // +0x1a4
    bool started;                      // +0x1a5
};

// Starts the procedure once, then hands control to its first runner.
// src: reasoned name
void StartProcedure(ProcedureExecState* self)
{
    if (self->entered && self->started)
        return;

    ProcedureConfiguration* configuration = self->config;
    const char* name =
        (configuration->field418 != 0 && FUN_140d71a40(configuration))
            ? DAT_145ac6118
            : DAT_145ac6110;

    if (!FUN_1424ecb00(self, name))
        return;

    self->entered = true;
    self->started = true;

    if (DAT_1459da218 == NULL)
        return;

    if (self->vtable->slot3(self, DAT_1458e1b10) != NULL)
        return;

    void* context =
        DAT_1459da218 != NULL ? (void*)(DAT_1459da218 + 0x30) : NULL;

    self->vtable->slot1(self, DAT_1458e1b10, context);
}
}   // namespace f4m_140f28710

// @f4 0x140f287d0
namespace f4m_140f287d0 {
struct RefreshContext {  // src: reasoned name, provides the state used to select a refresh key
    std::aligned_storage<0x418, 8>::type contextStorage;
    void* state;
};

struct RefreshHandler {  // src: reasoned name, processes the refresh after the entry check
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Refresh();
};

struct RefreshKey;
extern RefreshKey DAT_1458e1b10;
extern const RefreshKey* DAT_145ac6120;
extern const RefreshKey* DAT_145ac6128;

struct RefreshableObject {  // src: reasoned name, checks its state and dispatches a refresh
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void* FindEntry(const RefreshKey* key);
    virtual void RefreshEntry(const RefreshKey* key);

    void RefreshState();  // src: reasoned name, updates the entry and dispatches the refresh

    struct RefreshFlags {
        bool initialized;
        bool refreshRequested;
    };

    std::aligned_storage<0x128, 8>::type objectStorage;
    RefreshHandler handler;
    std::aligned_storage<0x58, 8>::type handlerStorage;
    RefreshContext* context;
    std::aligned_storage<0xC, 4>::type stateStorage;
    RefreshFlags flags;
};

bool FUN_140d71a40(RefreshContext* context);
bool FUN_1424ecb00(RefreshableObject* object, const RefreshKey* key);

void RefreshableObject::RefreshState()
{
    if (flags.initialized && !flags.refreshRequested) {
        return;
    }

    const RefreshKey* key = context->state && FUN_140d71a40(context) ? DAT_145ac6128 : DAT_145ac6120;
    if (FUN_1424ecb00(this, key)) {
        flags.initialized = true;
        flags.refreshRequested = false;
        if (FindEntry(&DAT_1458e1b10)) {
            RefreshEntry(&DAT_1458e1b10);
        }
    }

    RefreshHandler& refreshHandler = handler;
    return refreshHandler.Refresh();
}
}   // namespace f4m_140f287d0

// @f4 0x140f28870
namespace f4m_140f28870 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ThreadContext {
  unsigned previous;
  explicit ThreadContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};

struct MovementControllerActiveSetDescription;
extern const MovementControllerActiveSetDescription *DAT_145ac6138;
extern const MovementControllerActiveSetDescription *DAT_145ac61c0;
extern const MovementControllerActiveSetDescription *DAT_145ac61b8;

class Actor {
public:
  bool IsPlayingPathingInterruptibleIdle() const;
};

class MovementControllerAI {
public:
  virtual ~MovementControllerAI();
  bool ActivateSet(const MovementControllerActiveSetDescription &arSetDescription);
  char pad08[0x118];
};

class IMovementMessageInterface { public: virtual ~IMovementMessageInterface(); };
class IMovementMotionDrivenControl {
public:
  virtual ~IMovementMotionDrivenControl();
  virtual void SetMotionDriven() = 0;
};
class IMovementSelectIdle { public: virtual ~IMovementSelectIdle(); };
class IMovementDirectControl { public: virtual ~IMovementDirectControl(); };
class IMovementPlannerDirectControl { public: virtual ~IMovementPlannerDirectControl(); };
class IMovementQueryAnimDeltas { public: virtual ~IMovementQueryAnimDeltas(); };

class MovementControllerNPC : public MovementControllerAI, public IMovementMessageInterface, public IMovementMotionDrivenControl,
    public IMovementSelectIdle, public IMovementDirectControl, public IMovementPlannerDirectControl, public IMovementQueryAnimDeltas {
public:
  char pad150[0x40];
  Actor *pActor;
  int eMovementType;
  int eQueuedChange;
  bool bFlying;
  bool bControlsDriven;
  bool bDirectControl;
  bool bPlannerDirectControl;
  bool bSetLoaded;
  bool bFullSetLoaded;
  bool bStaticPath;
  bool bCurrentlyInSmallDeltaUpdate;

  virtual void SetMotionDriven();
  void DoSetMotionDrivenControlsWithTweener();
private:
  void DoSetMotionDrivenControls();
  void FUN_140f2a900();
  void DoSetPlannerDirectControl();
  void DoSetStaticPathing();
  void FUN_140f2a5d0();
};

// src: PC_PDB_2019 0x140f28870
void MovementControllerNPC::SetMotionDriven()
{
  ThreadContext context(0x4c);
  if (bFullSetLoaded) {
    if (bCurrentlyInSmallDeltaUpdate)
      eQueuedChange = 1;
    else if (bFlying) {
      if (ActivateSet(*DAT_145ac6138))
        eMovementType = 3;
    } else if (bControlsDriven) {
      if (pActor->IsPlayingPathingInterruptibleIdle())
        DoSetMotionDrivenControlsWithTweener();
      else
        DoSetMotionDrivenControls();
    } else if (bDirectControl)
      FUN_140f2a900();
    else if (bPlannerDirectControl)
      DoSetPlannerDirectControl();
    else if (bStaticPath)
      DoSetStaticPathing();
    else
      FUN_140f2a5d0();
  } else if (bFlying) {
    if (ActivateSet(*DAT_145ac61c0))
      eMovementType = 0xb;
  } else if (ActivateSet(*DAT_145ac61b8))
    eMovementType = 0xa;
  context.restore();
}
}   // namespace f4m_140f28870

// @f4 0x140f28aa0
namespace f4m_140f28aa0 {
struct MovementOwner_140f28aa0;

struct MovementState_140f28aa0 {
    unsigned char pad00[0x74];
    uint32_t mode;              // 0x74
    unsigned char pad78;
    bool flag79;
    bool flag7a;
    unsigned char pad7b[2];
    bool flag7d;
    unsigned char pad7e;
    bool flag7f;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_140f2a830(MovementOwner_140f28aa0*) throw();
void FUN_140f2a880(MovementOwner_140f28aa0*) throw();
void FUN_140f2a960(MovementOwner_140f28aa0*) throw();

static MovementOwner_140f28aa0* OwnerOf(MovementState_140f28aa0* state)
{
    return reinterpret_cast<MovementOwner_140f28aa0*>(reinterpret_cast<char*>(state) - 0x128);
}

struct ScopedMemoryContext_140f28aa0
{
    explicit ScopedMemoryContext_140f28aa0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140f28aa0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_140f28aa0(MovementState_140f28aa0* state)
{
    ScopedMemoryContext_140f28aa0 scope(0x4c);
    if (state->flag7d) {
        if (state->flag7f) {
            state->mode = 3;
        } else if (state->flag79) {
            FUN_140f2a880(OwnerOf(state));
        } else if (state->flag7a) {
            FUN_140f2a960(OwnerOf(state));
        } else {
            FUN_140f2a830(OwnerOf(state));
        }
    }
}
}   // namespace f4m_140f28aa0

// @f4 0x140f28b50
namespace f4m_140f28b50 {
struct Object {
    uint8_t pad0[0x70];
    uint32_t type;
};

bool FUN_140f28b50(Object* obj)
{
    uint32_t t = obj->type;
    if (t == 1 || t == 2 || t == 3 || t == 7 || t == 8 || t == 10 || t == 11 || t == 12 || t == 15) {
        return true;
    }
    return false;
}
}   // namespace f4m_140f28b50

// @f4 0x140f28b70
namespace f4m_140f28b70 {
// Reasoned: whether the state at 0x70 is one of a fixed set.
struct FUN_140f28b70_Object
{
    bool FUN_140f28b70() const;

    uint8_t  unk00[0x70];
    uint32_t state; // 0x70
};

bool FUN_140f28b70_Object::FUN_140f28b70() const
{
    switch (state)
    {
    case 0:
    case 4:
    case 5:
    case 9:
        return true;
    }
    return false;
}
}   // namespace f4m_140f28b70

// @f4 0x140f28b90
namespace f4m_140f28b90 {
struct TargetStruct
{
    uint8_t unk00[0x70];
    uint32_t val;
};

extern "C" uint8_t FUN_140f28b90(TargetStruct* self)
{
    uint32_t edx = self->val;
    if (((edx - 4) & ~0x5) == 0)
    {
        if (edx != 8)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace f4m_140f28b90

// @f4 0x140f28bb0
namespace f4m_140f28bb0 {
struct Target_140f28bb0
{
    bool FUN_140d7d780();
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool FUN_140f28bb0();

    char pad08[0x68 - 0x08];
    Target_140f28bb0* target;       // 0x68
};

bool MovementControllerNPC::FUN_140f28bb0()
{
    if (target && target->FUN_140d7d780())
        return true;
    return false;
}
}   // namespace f4m_140f28bb0

// @f4 0x140f28be0
namespace f4m_140f28be0 {
uint64_t FUN_140db79f0(uint64_t, bool);

void FUN_140f28be0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value1 == 0)) {
        FUN_140db79f0(value1, static_cast<uint8_t>(arg2) == 0);
    }
}
}   // namespace f4m_140f28be0

// @f4 0x140f28c00
namespace f4m_140f28c00 {
// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x20];
    bool (*m_pfn20)(void* aSelf);  // 0x20
};

// The object being tested.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
    char pad008[0x60];
    void* m_p68;        // 0x68
};

// Tests the held object.  src: reasoned name
extern "C" bool FUN_140db79c0(void* aObject);

// Reports whether the object is ready.
// src: reasoned name
bool FUN_140f28c00(Self* self)
{
    return self->m_pVtbl->m_pfn20(self)
        || (self->m_p68 != NULL && !FUN_140db79c0(self->m_p68));
}
}   // namespace f4m_140f28c00

// @f4 0x140f28d80
namespace f4m_140f28d80 {
// Reasoned: whether the flag byte at 0x1a1 is clear.
struct FUN_140f28d80_Object
{
    bool FUN_140f28d80() const;

    uint8_t unk000[0x1a1];
    uint8_t flag; // 0x1a1
};

bool FUN_140f28d80_Object::FUN_140f28d80() const
{
    return flag == 0;
}
}   // namespace f4m_140f28d80

// @f4 0x140f28da0
namespace f4m_140f28da0 {
// src: reasoned - read byte at offset 0x1a1
unsigned char FUN_140f28da0(void* self)
{
    return *(unsigned char*)((char*)self + 0x1a1);
}
}   // namespace f4m_140f28da0
