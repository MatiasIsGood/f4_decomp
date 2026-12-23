// src/f4staging/f4blk_1406c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1406cd010
namespace f4m_1406cd010 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406cd010(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406cd010

// @f4 0x1406cd060
namespace f4m_1406cd060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406cd060(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406cd060

// @f4 0x1406cd0c0
namespace f4m_1406cd0c0 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureEat, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureEat_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406cd0c0

// @f4 0x1406cd110
namespace f4m_1406cd110 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureEat, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureEat
{
public:
	virtual ~BGSProcedureEat() { FUN_140010cf0(this); }

	void* FUN_1406cd110(unsigned int flags);
};

void* BGSProcedureEat::FUN_1406cd110(unsigned int flags)
{
	this->BGSProcedureEat::~BGSProcedureEat();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406cd110

// @f4 0x1406cd210
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406cd210 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406cd210(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406cd210
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406cd230
namespace f4m_1406cd230 {
// src: RTTI .?AVBGSProcedureEat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEat {
public:
    virtual uint32_t FUN_1406cbc10();  // vtable slot 17
    virtual bool FUN_1406cd230();  // vtable slot 21
};

// Always answers false for this class.
bool BGSProcedureEat::FUN_1406cd230()
{
    return false;
}
}   // namespace f4m_1406cd230

// @f4 0x1406cd240
namespace f4m_1406cd240 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* FUN_1406cd240(Obj* self) { return self->m_value; }
}   // namespace f4m_1406cd240

// @f4 0x1406cd250
namespace f4m_1406cd250 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373c8b0[];

uint8_t FUN_1406cd250(const void*, uint32_t index)
{
    return DAT_14373c8b0[index].type;
}
}   // namespace f4m_1406cd250

// @f4 0x1406cd270
namespace f4m_1406cd270 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373c8b0[];

const char* FUN_1406cd270(const void*, uint32_t index)
{
    return DAT_14373c8b0[index].name;
}
}   // namespace f4m_1406cd270

// @f4 0x1406cd290
namespace f4m_1406cd290 {
extern "C" {
    extern void* DAT_14373c8b8[];
}

extern "C" void* FUN_1406cd290(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373c8b8[index];
}
}   // namespace f4m_1406cd290

// @f4 0x1406cd2b0
namespace f4m_1406cd2b0 {
// FUN_1406cd2b0: calls virtual function 1 of the object in entry a_index of the table DAT_14373c8b8.
// src: reasoned (name unknown)
class Inner_1406cd2b0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406cd2b0 {
    Inner_1406cd2b0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406cd2b0 DAT_14373c8b8[];

struct Object_1406cd2b0 {
    uint64_t unk00;  // 00

    void FUN_1406cd2b0(uint32_t a_index);
};

void Object_1406cd2b0::FUN_1406cd2b0(uint32_t a_index)
{
    DAT_14373c8b8[a_index].object->Unk01();
}
}   // namespace f4m_1406cd2b0

// @f4 0x1406cd2d0
namespace f4m_1406cd2d0 {
class BSFixedString;
extern BSFixedString DAT_145a030e0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes> {
public:
    virtual const BSFixedString& FUN_1406cd2d0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::FUN_1406cd2d0() const
{
    return DAT_145a030e0;
}
}   // namespace f4m_1406cd2d0

// @f4 0x1406cd2e0
namespace f4m_1406cd2e0 {
// src: reasoned name

extern unsigned char DAT_145a030e0[];

void* FUN_1406cd2e0()
{
    return DAT_145a030e0;
}
}   // namespace f4m_1406cd2e0

// @f4 0x1406cd2f0
namespace f4m_1406cd2f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406cd2f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406cd2f0

// @f4 0x1406cd310
namespace f4m_1406cd310 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406cd310(void **item);
};

bool HolderStub::FUN_1406cd310(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406cd310

// @f4 0x1406cd350
namespace f4m_1406cd350 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406cd350(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406cd350

// @f4 0x1406cd360
namespace f4m_1406cd360 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406cd360(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406cd360

// @f4 0x1406cd3b0
namespace f4m_1406cd3b0 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406cd3b0(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406cd3b0

// @f4 0x1406cd400
namespace f4m_1406cd400 {
// src: RTTI .?AVBGSProcedureEscort@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEscort {
public:
    virtual uint32_t FUN_1406cd400();  // vtable slot 17
};

// Returns the constant 17 for this class.
uint32_t BGSProcedureEscort::FUN_1406cd400()
{
    return 17;
}
}   // namespace f4m_1406cd400

// @f4 0x1406cd410
namespace f4m_1406cd410 {
class Actor;
class BGSProcedureEscort;

// The escort target as checked here: virtual slot 19 (vtable offset 0x98) says whether it can still be escorted.
class EscortTargetVirtuals19 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual bool IsUsable();  // 19
};

// What runs a procedure: the actor at +0x00 and the package data at +0x10.
struct EscortProcedureOwner {
    Actor* actor;      // 00
    void* unk08;       // 08
    void* package;     // 10
};

// The escort procedure's running state.
struct EscortExecState {
    void* unk00;                     // 00
    EscortTargetVirtuals19* target;  // 08
    char unk10[0x10];                // 10
    uint32_t waypointCount;          // 20
    char unk24[0x54];                // 24
    bool started;                    // 78
    bool unk79;                      // 79
};

// The procedure's execution context.
struct EscortProcedureContext {
    EscortProcedureOwner* owner;  // 00
    EscortExecState* state;       // 08
};

// A package data entry: its flag bits at +0x08.
struct EscortPackageData {
    void* unk00;                 // 00
    bool unkFlag0 : 1;           // 08 bit 0
    bool waitForTarget : 1;      // 08 bit 1
};

// Finds a target for the procedure.
void FUN_1406c0780(BGSProcedureEscort* procedure, EscortProcedureContext* context, uint32_t kind,
                   EscortTargetVirtuals19** target);
EscortPackageData* FUN_1406c09e0(void* data, uint32_t index, void* package);  // a package data entry, or NULL
void FUN_1406cf170(BGSProcedureEscort* procedure, EscortProcedureContext* context);  // starts the escort
void FUN_140717100(EscortProcedureContext* context);                                 // ends the procedure
bool FUN_140daf7c0(Actor* actor);                                                    // whether the actor is moving
void FUN_140daeda0(Actor* actor, float delay);                                       // makes the actor wait

// src: RTTI .?AVBGSProcedureEscort@@, virtual function slot 9; the real name is not known yet.
// Starts an escort once: finds the target when there is no usable one (ending the procedure and making the actor
// wait when there still is none), reads whether to wait for the target from the package data, starts the escort and
// ends the procedure at once when there are no waypoints.
void FUN_1406cd410(BGSProcedureEscort* procedure, EscortProcedureContext* context)
{
    Actor* actor = context->owner->actor;
    if (!*reinterpret_cast<void**>(reinterpret_cast<char*>(actor) + 0x300)) {
        return;
    }
    EscortExecState* state = context->state;
    if (state->started) {
        return;
    }
    if (!state->target || !state->target->IsUsable()) {
        FUN_1406c0780(procedure, context, 2, &state->target);
        if (!state->target || !state->target->IsUsable()) {
            FUN_140717100(context);
            if (!FUN_140daf7c0(actor)) {
                FUN_140daeda0(actor, 1.0f);
            }
            return;
        }
    }
    void* package = context->owner->package;
    EscortPackageData* data = FUN_1406c09e0(reinterpret_cast<char*>(procedure) + 8, 7, package);
    state->unk79 = data ? data->waitForTarget : true;
    FUN_1406cf170(procedure, context);
    state->started = true;
    if (!state->waypointCount) {
        FUN_140717100(context);
    }
}
}   // namespace f4m_1406cd410

// @f4 0x1406cd520
namespace f4m_1406cd520 {
extern "C" void FUN_140716ee0(void* self, void* arg);

struct Cls_1406cd520_Inner {
    void* vtable;
    void* unk08;
};

struct Cls_1406cd520_Arg {
    uint64_t unk00;
    Cls_1406cd520_Inner* inner;
};

extern "C" void FUN_1406cd520(void* self, Cls_1406cd520_Arg* arg, void* out)
{
    Cls_1406cd520_Inner* inner = arg->inner;
    void* obj = inner->unk08;
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn98)(void*);
        if (reinterpret_cast<Fn98>(vt[0x98 / 8])(obj)) {
            goto skip;
        }
    }
    {
        void** vt = *reinterpret_cast<void***>(self);
        typedef void (*Fn48)(void*, Cls_1406cd520_Arg*);
        reinterpret_cast<Fn48>(vt[0x48 / 8])(self, arg);
    }
skip:
    obj = inner->unk08;
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn98)(void*);
        if (reinterpret_cast<Fn98>(vt[0x98 / 8])(obj)) {
            FUN_140716ee0(out, inner->unk08);
        }
    }
}
}   // namespace f4m_1406cd520

// @f4 0x1406cd5a0
namespace f4m_1406cd5a0 {
struct BGSProcessParams1406cd5a0
{
    void* rProcessingActor;
    unsigned int unk08;
    unsigned int unk0c;
    void* PackageData;
};

struct BGSProcessContext
{
    BGSProcessParams1406cd5a0& rParams;
    void* rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct EscortParamEntry
{
    void* VFT;
    volatile unsigned char flag0 : 1;
    volatile unsigned char bCanMount : 1;
};

extern "C" void* FUN_1406c09e0(void* array, unsigned int index, void* paramTypes);
extern "C" bool FUN_140db61a0(void* actor);
extern "C" void FUN_140db50f0(void* actor);

class BGSProcedureEscort
{
public:
    void* Parameters;
    // src: PC_PDB_2019 0x1406cd5a0
    virtual void InitActorAnimPose(BGSProcessContext& arContext) const;
};

unsigned char EscortCanMount(const EscortParamEntry& entry)
{
    unsigned char v = entry.bCanMount;
    return v;
}

void BGSProcedureEscort::InitActorAnimPose(BGSProcessContext& arContext) const
{
    void* packageData = arContext.rParams.PackageData;
    EscortParamEntry* param = (EscortParamEntry*)FUN_1406c09e0((void*)&this->Parameters, 6, packageData);
    if (!param)
        return;
    unsigned char canMount = EscortCanMount(*param);
    if (canMount == 0)
        return;
    void* actor = arContext.rParams.rProcessingActor;
    if (!FUN_140db61a0(actor))
        return;
    FUN_140db50f0(actor);
}
}   // namespace f4m_1406cd5a0

// @f4 0x1406cd600
namespace f4m_1406cd600 {
struct ProcedureEscortTarget
{
    void* actor;
    void* GetActor() const { return actor; }
};

struct ProcedureEscortState
{
    char unk00[0x7c];
    bool done;
};

struct ProcedureEscortContext
{
    ProcedureEscortTarget* target;
    ProcedureEscortState* state;
};

void FUN_1407170e0(ProcedureEscortContext* context);
int FUN_140db8920(void* actor);

class BGSProcedureEscort
{
public:
    void FUN_1406cd7c0(ProcedureEscortContext* context);
    void FUN_1406ce7c0(ProcedureEscortContext* context);
    void FUN_1406cd600(ProcedureEscortContext* context);
};

// src: RTTI BGSProcedureEscort, virtual slot 12
void BGSProcedureEscort::FUN_1406cd600(ProcedureEscortContext* context)
{
    if (context->state->done) {
        FUN_1407170e0(context);
        return;
    }
    switch (FUN_140db8920(context->target->GetActor())) {
    case 0:
        FUN_1406cd7c0(context);
        break;
    case 1:
    case 2:
    case 3:
        FUN_1406ce7c0(context);
        break;
    }
}
}   // namespace f4m_1406cd600

// @f4 0x1406cd680
namespace f4m_1406cd680 {
struct Record_1406cd680
{
    unsigned __int64 field00;
    unsigned char* data;
};

// src: reasoned - returns the data pointer past its 16-byte prefix.
unsigned char* GetDataAfterPrefix(const void*, const Record_1406cd680* record)
{
    return record->data + 16;
}
}   // namespace f4m_1406cd680

// @f4 0x1406cd690
namespace f4m_1406cd690 {
class BGSProcedureEscort; // src: RTTI
class IProcedure;         // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureEscort, IProcedure>       ProcedureEscortCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a030f0;
extern "C" uint64_t      DAT_145a05220;
extern "C" uint32_t      DAT_145a05228;
extern "C" void          DAT_142bb9be0();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureEscortFactory() // src: RTTI
{
    DAT_145a030f0.Assign( "Escort" );

    if ( ( DAT_145a05228 & 1 ) == 0 )
    {
        DAT_145a05228 |= 1;
        void* self = new ( &DAT_145a05220 )
            AutoRegisterFactory<ProcedureEscortCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a030f0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a030f0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05220 ) AutoRegisterCreator<BGSProcedureEscort, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb9be0 );
    }
}
}   // namespace f4m_1406cd690
