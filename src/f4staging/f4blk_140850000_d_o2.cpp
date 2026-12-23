// src/f4staging/f4blk_140850000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14085d200
namespace f4m_14085d200 {
// FUN_14085d200: initialises an entry: marks its handle as unset (0x80000000) and initialises
// the element count of its array.

void FUN_141b10d00(BSTArrayBase* a_base);

struct HandleEntry
{
    HandleEntry* FUN_14085d200();

    unsigned int handle;
    unsigned char pad04[0x34];
    BSTArrayBase base;
};

HandleEntry* HandleEntry::FUN_14085d200()
{
    handle = 0x80000000;
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_14085d200

// @f4 0x14085d480
namespace f4m_14085d480 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* DAT_146a8c8f0;
extern int DAT_145a594e8;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_14086fbb0();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_14085d480(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_14086fbb0;
    FUN_14087a350(context->manager->target, DAT_145a594e8, &request);
    return object;
}
}   // namespace f4m_14085d480

// @f4 0x14085d500
namespace f4m_14085d500 {
// src: PC_PDB_2019 0x14085d500 (CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const>
// constructor, Game/AI/Combat/CombatBehaviorChargingMovement.cpp)

class CombatDelegateBase;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    template <class Behavior, class Event>
    friend class CombatBehaviorEventSink;
};

struct CombatGroup
{
    char pad00[0x68];
    CombatEventSource* pEventSource;  // 68
};

class CombatBehaviorThread
{
public:
    char pad000[0x158];
    CombatGroup* pCombatGroup;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the running combat behavior thread

class CombatPtr
{
public:
    CombatPtr* FUN_1409b3c00(CombatBehaviorThread* thread, void* object);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, Event&);  // 10
};

extern unsigned int DAT_145a594e4;  // CombatActorHitEvent's combat event ID

class CombatActorHitEvent;

template <class Behavior, class Event>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();

    static void EvalBehaviorFunction(const CombatPtr& arPtr, const Event& arEvent);
};

// The context's own state comes first (16 bytes, fields not read here, names unknown); the event sink base sits after it.
class CombatBehaviorContextChargingMovementState
{
public:
    void* pUnknown00;       // 00
    uint64_t uiUnknown08;   // 08
};

class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextChargingMovementState,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>
{
};

template <class Behavior, class Event>
CombatBehaviorEventSink<Behavior, Event>::CombatBehaviorEventSink()
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    CombatDelegate<Event> delegate;
    delegate.Ptr.FUN_1409b3c00(thread, static_cast<Behavior*>(this));
    delegate.pFunction = &EvalBehaviorFunction;
    thread->pCombatGroup->pEventSource->Register(DAT_145a594e4, delegate);
}

template CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>::CombatBehaviorEventSink();
}   // namespace f4m_14085d500

// @f4 0x14085d580
namespace f4m_14085d580 {
// The thread-local block pointer lives at TLS offset 0x8f0.  src: reasoned name from the
// TLS-relative access and the registry walk in the callees.
extern "C" __declspec(thread) struct ThreadState* DAT_146a8c8f0;

extern "C" uint32_t DAT_145a594ec;

struct ThreadStateRegistry {
    char pad[0x68];
    void* handler;                       // 0x68
};

struct ThreadState {
    int32_t baseCount;                   // 0x00
    char pad[0x158 - 4];
    ThreadStateRegistry* registry;       // 0x158
};

struct CallbackContext {
    ThreadState* state;                  // 0x00
    int32_t delta;                       // 0x08
    void* callback;                      // 0x10
};

extern "C" CallbackContext* FUN_1409b3c00(CallbackContext* out, ThreadState* state, intptr_t value);
extern "C" void FUN_14086fc50();
extern "C" void FUN_14087a350(void* target, uint32_t id, CallbackContext* context);

// FUN_14085d580: registers a callback context for the supplied argument.
void* FUN_14085d580(char* arg)
{
    ThreadState* state = DAT_146a8c8f0;
    CallbackContext context;
    char* adjusted = arg ? (arg - 0x11) : nullptr;
    FUN_1409b3c00(&context, state, (intptr_t)adjusted);
    context.callback = (void*)&FUN_14086fc50;
    FUN_14087a350(state->registry->handler, DAT_145a594ec, &context);
    return arg;
}
}   // namespace f4m_14085d580

// @f4 0x14085d600
namespace f4m_14085d600 {
struct WorkQueue;
struct WorkContext;
struct WorkGroup
{
    uint8_t groupState[0x68];
    WorkQueue* queue;
};
struct WorkContext
{
    uint32_t firstIndex;
    uint8_t schedulerState[0x154];
    WorkGroup* group;
};
struct WorkRange
{
    WorkContext* context;
    uint32_t index;
};

typedef void (*WorkCallback)(WorkRange* range);
struct WorkRequest
{
    WorkRange range;
    WorkCallback callback;
};

extern __declspec(thread) WorkContext* DAT_146a8c8f0;
extern uint32_t DAT_145a594e8;
WorkRange* FUN_1409b3c00(WorkRange* range, WorkContext* context, uintptr_t index);
void FUN_14086fca0(WorkRange* range);
void FUN_14087a350(WorkQueue* queue, uint32_t category, WorkRequest* request);

uintptr_t FUN_14085d600(uintptr_t handle)
{
    WorkContext* context = DAT_146a8c8f0;
    WorkRequest request;
    FUN_1409b3c00(&request.range, context, handle ? handle - 1 : 0);
    request.callback = FUN_14086fca0;
    FUN_14087a350(context->group->queue, DAT_145a594e8, &request);
    return handle;
}
}   // namespace f4m_14085d600

// @f4 0x14085d680
namespace f4m_14085d680 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* DAT_146a8c8f0;
extern int DAT_145a594e8;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_14086fcf0();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_14085d680(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_14086fcf0;
    FUN_14087a350(context->manager->target, DAT_145a594e8, &request);
    return object;
}
}   // namespace f4m_14085d680

// @f4 0x14085d700
namespace f4m_14085d700 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* DAT_146a8c8f0;
extern int DAT_145a594e8;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_14086fd40();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_14085d700(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_14086fd40;
    FUN_14087a350(context->manager->target, DAT_145a594e8, &request);
    return object;
}
}   // namespace f4m_14085d700

// @f4 0x14085d780
namespace f4m_14085d780 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* DAT_146a8c8f0;
extern int DAT_145a594e8;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_14086fd90();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_14085d780(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_14086fd90;
    FUN_14087a350(context->manager->target, DAT_145a594e8, &request);
    return object;
}
}   // namespace f4m_14085d780

// @f4 0x14085db40
namespace f4m_14085db40 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d0c178;

struct FUN_14085db40_Struct
{
    uint64_t unk00[5];
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

extern "C" FUN_14085db40_Struct* FUN_14085db40(FUN_14085db40_Struct* self, uint64_t* src, uint8_t flag)
{
    FUN_1410cb900(self);
    self->unk00[0] = (uint64_t)&DAT_142d0c178;
    self->unk28 = src[0];
    self->unk30 = src[1];
    self->unk38 = flag;
    return self;
}
}   // namespace f4m_14085db40

// @f4 0x14085db90
namespace f4m_14085db90 {
extern void* DAT_142d0be68[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 4 words copied into the object.
struct CopiedWords4 {
    void* words[4];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_14085db90 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    void* copied3;  // 40
    bool flag;  // 48
};

void FUN_1410cb900(CombatBehaviorTreeConditionalNodeView_14085db90* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 4 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_14085db90* FUN_14085db90(CombatBehaviorTreeConditionalNodeView_14085db90* object, const CopiedWords4* words, bool flag)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d0be68;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->copied2 = words->words[2];
    object->copied3 = words->words[3];
    object->flag = flag;
    return object;
}
}   // namespace f4m_14085db90

// @f4 0x14085dbf0
namespace f4m_14085dbf0 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

// Template names from RTTI (vtable of the conditional node). The context class has two bases, which gives
// its member-function pointers their 16-byte form.
class ContextBaseA_14085dbf0
{
public:
    void* a;
};

class ContextBaseB_14085dbf0
{
public:
    void* b;
};

class CombatBehaviorContextChargingMovement : public ContextBaseA_14085dbf0, public ContextBaseB_14085dbf0
{
};

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x40
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float),
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, float (CombatBehaviorContextChargingMovement::*)()> > > >
    ChargingExpression_14085dbf0;

template <>
CombatBehaviorTreeConditionalNode<ChargingExpression_14085dbf0>::CombatBehaviorTreeConditionalNode(const ChargingExpression_14085dbf0& expression, bool negate)
    : expression(expression), negate(negate)
{
}
}   // namespace f4m_14085dbf0

// @f4 0x14085dc50
namespace f4m_14085dc50 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d0bda8;

struct FUN_14085dc50_Src
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_14085dc50_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

extern "C" FUN_14085dc50_Struct* FUN_14085dc50(FUN_14085dc50_Struct* self, FUN_14085dc50_Src* src, uint8_t flag)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d0bda8;
    self->unk28 = src->unk00;
    self->unk30 = src->unk08;
    self->unk38 = src->unk10;
    self->unk40 = flag;
    return self;
}
}   // namespace f4m_14085dc50

// @f4 0x14085dcb0
namespace f4m_14085dcb0 {
extern char DAT_142d0ab58;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14085dcb0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0ab58;
    return object;
}
}   // namespace f4m_14085dcb0

// @f4 0x14085dce0
namespace f4m_14085dce0 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d0b228;

struct FUN_14085dce0_Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_14085dce0_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" FUN_14085dce0_Struct* FUN_14085dce0(FUN_14085dce0_Struct* self, FUN_14085dce0_Source* source)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d0b228;
    self->unk28 = source->unk00;
    self->unk30 = source->unk08;
    self->unk38 = source->unk10;
    return self;
}
}   // namespace f4m_14085dce0

// @f4 0x14085dd30
namespace f4m_14085dd30 {
// Giant template vtable via the DAT address form (claim 155/161 rule).
extern char DAT_142d0af88;

extern void FUN_1410cb900(void*, void*);

// Param2: two copied qwords at +0x00/+0x08.
struct P2_178 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
};

// Stand-in (Q5 flagged until include/ has the class).
struct Cls14085dd30 {
    void* vtbl;             // +0x00
    char pad1[0x20];        // Q4 debt (0x08-0x27)
    uint64_t f28;           // +0x28
    uint64_t f30;           // +0x30

    Cls14085dd30* FUN_14085dd30(P2_178* p2);
};

Cls14085dd30* Cls14085dd30::FUN_14085dd30(P2_178* p2)
{
    FUN_1410cb900(this, p2);
    vtbl = &DAT_142d0af88;
    f28 = p2->a;
    f30 = p2->b;
    return this;
}
}   // namespace f4m_14085dd30

// @f4 0x14085dd70
namespace f4m_14085dd70 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d0b5e8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float(CombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d0b5e8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_14085dd70

// @f4 0x14085ddb0
namespace f4m_14085ddb0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* DAT_142d0b708[];
void FUN_1410cb900();

Object* FUN_14085ddb0(Object* apThis, Arg1* apArg1)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d0b708;
	apThis->u28 = (unsigned char)apArg1->u0;
	return apThis;
}
}   // namespace f4m_14085ddb0

// @f4 0x14085ddf0
namespace f4m_14085ddf0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d0b948[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float(CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d0b948;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_14085ddf0

// @f4 0x14085de30
namespace f4m_14085de30 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d0af28;

struct CombatBehaviorTreeNodeObject2_14085de30 {
    void* vtable;
    uint64_t unk08[4];
    void* unk28;
    uint8_t unk30;
};

extern "C" CombatBehaviorTreeNodeObject2_14085de30* FUN_14085de30(CombatBehaviorTreeNodeObject2_14085de30* self, void** flagPtr, uint8_t* boolPtr)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d0af28;
    self->unk28 = *flagPtr;
    self->unk30 = *boolPtr;
    return self;
}
}   // namespace f4m_14085de30

// @f4 0x14085de80
namespace f4m_14085de80 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d0b408;

struct CombatBehaviorTreeNodeObject2_14085de80 {
    void* vtable;
    uint64_t unk08[4];
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" CombatBehaviorTreeNodeObject2_14085de80* FUN_14085de80(CombatBehaviorTreeNodeObject2_14085de80* self, uint32_t* a2, uint32_t* a3)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d0b408;
    self->unk28 = *a2;
    self->unk2c = *a3;
    return self;
}
}   // namespace f4m_14085de80

// @f4 0x14085ded0
namespace f4m_14085ded0 {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned char u0;
};

extern void* DAT_142d0ae68[];
void FUN_1410cb900();

Object* FUN_14085ded0(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d0ae68;
	apThis->u28 = apArg1->u0;
	apThis->u2c = apArg2->u0;
	apThis->u30 = (unsigned char)apArg3->u0;
	return apThis;
}
}   // namespace f4m_14085ded0

// @f4 0x14085df30
namespace f4m_14085df30 {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned char u0;
};

extern void* DAT_142d0b528[];
void FUN_1410cb900();

Object* FUN_14085df30(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d0b528;
	apThis->u28 = apArg1->u0;
	apThis->u2c = apArg2->u0;
	apThis->u30 = (unsigned char)apArg3->u0;
	return apThis;
}
}   // namespace f4m_14085df30

// @f4 0x14085df90
namespace f4m_14085df90 {
extern char DAT_142d0bac8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14085df90(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0bac8;
    return object;
}
}   // namespace f4m_14085df90

// @f4 0x14085dfc0
namespace f4m_14085dfc0 {
extern char DAT_142d0acd8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14085dfc0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0acd8;
    return object;
}
}   // namespace f4m_14085dfc0

// @f4 0x14085dff0
namespace f4m_14085dff0 {
extern char DAT_142d0b108;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14085dff0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0b108;
    return object;
}
}   // namespace f4m_14085dff0
