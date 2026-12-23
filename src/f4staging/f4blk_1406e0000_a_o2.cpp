// src/f4staging/f4blk_1406e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>

// @f4 0x1406ea010
namespace f4m_1406ea010 {
extern "C" {
    extern void* DAT_14373f548[];
}

extern "C" void* FUN_1406ea010(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373f548[index];
}
}   // namespace f4m_1406ea010

// @f4 0x1406ea030
namespace f4m_1406ea030 {
extern "C" {
    extern void* DAT_14373f578[];
}

extern "C" void* FUN_1406ea030(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373f578[index];
}
}   // namespace f4m_1406ea030

// @f4 0x1406ea050
namespace f4m_1406ea050 {
// FUN_1406ea050: calls virtual function 1 of the object in entry a_index of the table DAT_14373f548.
// src: reasoned (name unknown)
class Inner_1406ea050 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406ea050 {
    Inner_1406ea050* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406ea050 DAT_14373f548[];

struct Object_1406ea050 {
    uint64_t unk00;  // 00

    void FUN_1406ea050(uint32_t a_index);
};

void Object_1406ea050::FUN_1406ea050(uint32_t a_index)
{
    DAT_14373f548[a_index].object->Unk01();
}
}   // namespace f4m_1406ea050

// @f4 0x1406ea070
namespace f4m_1406ea070 {
// FUN_1406ea070: calls virtual function 1 of the object in entry a_index of the table DAT_14373f578.
// src: reasoned (name unknown)
class Inner_1406ea070 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406ea070 {
    Inner_1406ea070* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406ea070 DAT_14373f578[];

struct Object_1406ea070 {
    uint64_t unk00;  // 00

    void FUN_1406ea070(uint32_t a_index);
};

void Object_1406ea070::FUN_1406ea070(uint32_t a_index)
{
    DAT_14373f578[a_index].object->Unk01();
}
}   // namespace f4m_1406ea070

// @f4 0x1406ea090
namespace f4m_1406ea090 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_1406ea090(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406ea090

// @f4 0x1406ea0a0
namespace f4m_1406ea0a0 {
class BSFixedString;
extern BSFixedString DAT_145a03198;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureLockParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes> {
public:
    virtual const BSFixedString& FUN_1406ea0a0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::FUN_1406ea0a0() const
{
    return DAT_145a03198;
}
}   // namespace f4m_1406ea0a0

// @f4 0x1406ea0b0
namespace f4m_1406ea0b0 {
class BSFixedString;
extern BSFixedString DAT_145a031a0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes> {
public:
    virtual const BSFixedString& FUN_1406ea0b0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::FUN_1406ea0b0() const
{
    return DAT_145a031a0;
}
}   // namespace f4m_1406ea0b0

// @f4 0x1406ea0c0
namespace f4m_1406ea0c0 {
class BSFixedString;
extern BSFixedString DAT_145a031a8;

class BGSProcedureLockUnlockExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406ea0c0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>::FUN_1406ea0c0() const
{
    return DAT_145a031a8;
}
}   // namespace f4m_1406ea0c0

// @f4 0x1406ea0d0
namespace f4m_1406ea0d0 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a03198;

const char* FUN_1406ea0d0()
{
    return &DAT_145a03198;
}
}   // namespace f4m_1406ea0d0

// @f4 0x1406ea0e0
namespace f4m_1406ea0e0 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a031a0;

const char* FUN_1406ea0e0()
{
    return &DAT_145a031a0;
}
}   // namespace f4m_1406ea0e0

// @f4 0x1406ea0f0
namespace f4m_1406ea0f0 {
// Stores a byte into the object at offset 0x1c.
// src: reasoned name from the stored field offset
void FUN_1406ea0f0(unsigned char* object, unsigned char value)
{
    object[0x1c] = value;
}
}   // namespace f4m_1406ea0f0

// @f4 0x1406ea100
namespace f4m_1406ea100 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406ea100(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406ea100

// @f4 0x1406ea120
namespace f4m_1406ea120 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406ea120(void **item);
};

bool HolderStub::FUN_1406ea120(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406ea120

// @f4 0x1406ea160
namespace f4m_1406ea160 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406ea160(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406ea160

// @f4 0x1406ea170
namespace f4m_1406ea170 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406ea170(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406ea170

// @f4 0x1406ea1c0
namespace f4m_1406ea1c0 {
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
bool FUN_1406ea1c0(void* unused, Record** recordSlot)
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
}   // namespace f4m_1406ea1c0

// @f4 0x1406ea210
namespace f4m_1406ea210 {
// src: RTTI .?AVBGSProcedureOrbit@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureOrbit {
public:
    virtual uint32_t FUN_1406ea210();  // vtable slot 17
    virtual bool FUN_1406ea4f0();  // vtable slot 23
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureOrbit::FUN_1406ea210()
{
    return 5;
}
}   // namespace f4m_1406ea210

// @f4 0x1406ea220
namespace f4m_1406ea220 {
class Mover {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual bool IsActive();
};

struct Inner {
    uint64_t unk00;
    Mover* mover;
};

struct ActionData {
    __forceinline bool IsQueued() const {
        return ((flags >> 13) & 1) != 0;
    }
    __forceinline uint8_t GetSlot() const {
        return slot;
    }
    uint8_t unk00[0x24];
    uint32_t flags;
    uint8_t unk28[3];
    uint8_t slot;
};

struct Actor {
    uint8_t unk000[0x128];
    struct Equipment {
        uint16_t FUN_140e22e60(uint8_t slot);
        void FUN_140e22fe0(uint16_t index);
    } equipment;
};

int32_t FUN_140db8920(Actor* actor);

struct ActionInfo {
    Actor* actor;
    uint8_t unk08[0x10];
    ActionData* data;
};

struct ActionContext {
    ActionInfo* info;
    Inner* inner;
};

void FUN_140717100(ActionContext* context);

struct Handler {
    void FUN_1406c0780(ActionContext* context, void* unused, Mover** mover);
    void FUN_1406ea220(ActionContext* context);
};

// Starts the mover if needed and queues the equipment change.
void Handler::FUN_1406ea220(ActionContext* context) {
    Inner* inner = context->inner;
    if (inner->mover && inner->mover->IsActive()) {
        return;
    }
    FUN_1406c0780(context, 0, &inner->mover);
    if (inner->mover && inner->mover->IsActive()) {
        Actor* actor = context->info->actor;
        int32_t state = FUN_140db8920(actor);
        if (state != 2 && state != 3) {
            return;
        }
        ActionData* data = context->info->data;
        if (!data->IsQueued()) {
            return;
        }
        uint16_t index = actor->equipment.FUN_140e22e60(data->GetSlot());
        if (index != 0x40) {
            actor->equipment.FUN_140e22fe0(index);
        }
    } else {
        FUN_140717100(context);
    }
}
}   // namespace f4m_1406ea220

// @f4 0x1406ea300
namespace f4m_1406ea300 {
class TESObjectCELL;
class TESWorldSpace;
class BGSPackageDataList;

enum FLY_STATE {
    FLY_STATE_NONE,
    FLY_STATE_TAKEOFF,
    FLY_STATE_CRUISING
};

class Actor;
struct ActorVtbl {
    void *pad0[0x460 / 8];
    void *(*GetFlightController)(Actor *);
    void *pad1[(0x638 - 0x468) / 8];
    float (*GetHeading)(const Actor *);
};

class TESObjectREFR {
public:
    void SetLocationOnReference(const NiPoint3 &arPoint);
    static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior, TESWorldSpace *apWorld);
};
class Actor : public TESObjectREFR {
public:
    ActorVtbl *vtbl;
    void StartFlight(FLY_STATE aeState);
};

class TaskQueueInterface {
public:
    void QueueActorSetPosition(Actor *apActor, TESObjectCELL *apCell, const NiPoint3 &aLocation, float afHeading, bool abUpdatePitchRoll, bool aUpdate3dPosition);
};
extern TaskQueueInterface *DAT_145ac64f0;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool IsValid() const;
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    long uiRefCount;
};

template <class T> class BSTSmartPointer {
public:
    T *pObject;
    void reset() {
        T *pOld = pObject;
        if (pOld) {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
};

class IPackageData {
public:
    virtual ~IPackageData();
    unsigned char flags;
};
class BGSPackageDataFloat : public IPackageData {
public:
    float fData;
};

struct BGSProcedureOrbitExecState {
    void *vtable;
    const IAIWorldLocation *pLocation;
    BSTSmartPointer<BSIntrusiveRefCounted> spPath;
    bool bLanded;
};

struct PackageContext {
    Actor *actor;
    void *package;
    BGSPackageDataList *data;
};
class BGSProcessContext {
public:
    PackageContext *package;
    BGSProcedureOrbitExecState *state;
    BGSPackageDataList &Data() const { return *package->data; }
};

class BGSVisitProceduresInitActorLocation {
public:
    char pad[0x1f];
    bool bStop;
    bool bResult;
};

class BGSProcedureBase {
public:
    struct ParameterArray {
        void *entries;
        unsigned capacity;
        unsigned size;
        bool bPointerMode;
        IPackageData *FUN_1406c09e0(unsigned aiIndex, BGSPackageDataList &aPackageDataList) const;
    };
    virtual ~BGSProcedureBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void InitExecState(BGSProcessContext &arContext) const;
    ParameterArray Parameters;
    float GetFloat(const BGSProcessContext &arContext, unsigned aiIndex, float afDefault) const {
        BGSPackageDataFloat *pParam = static_cast<BGSPackageDataFloat *>(Parameters.FUN_1406c09e0(aiIndex, arContext.Data()));
        return pParam ? pParam->fData : afDefault;
    }
};

class BGSProcedureOrbit : public BGSProcedureBase {
public:
    char pad[0x38 - 0x20];
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406ea300
void BGSProcedureOrbit::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    if (arVisitor.bStop) {
        arVisitor.bResult = false;
        return;
    }
    BGSProcedureOrbitExecState *pState = arContext.state;
    if (!pState->pLocation || !pState->pLocation->IsValid())
        InitExecState(arContext);
    if (pState->pLocation && pState->pLocation->IsValid()) {
        Actor *pActor = arContext.package->actor;
        const IAIWorldLocation *pLocation = pState->pLocation;
        NiPoint3 elevatedPos = pLocation->GetLocation();
        elevatedPos.z += GetFloat(arContext, 3, 1000.0f);
        pActor->SetLocationOnReference(elevatedPos);
        TESObjectCELL *pCell = pLocation->GetCell();
        TESWorldSpace *pWorld = pLocation->GetWorldSpace();
        TaskQueueInterface *pQueue = DAT_145ac64f0;
        pQueue->QueueActorSetPosition(pActor, pCell, elevatedPos, pActor->vtbl->GetHeading(pActor), false, false);
        if (pActor->vtbl->GetFlightController(pActor))
            pActor->StartFlight(FLY_STATE_CRUISING);
        else
            pState->bLanded = true;
        TESObjectREFR::MoveRefToNewSpace(pActor, pCell, pWorld);
        pState->spPath.reset();
    }
}
}   // namespace f4m_1406ea300

// @f4 0x1406ea4c0
namespace f4m_1406ea4c0 {
extern "C" {
    bool FUN_140d71a40(void* param1);
}

void FUN_1406ea4c0(void* param1, void** param2) {
    void* arg_rax_ptr = *param2;
    void* arg_rbx_ptr = param2;

    void* arg_rcx_ptr = *(void**)arg_rax_ptr;
    if (FUN_140d71a40(arg_rcx_ptr)) {
        void* arg_rax_offset8 = *(void**)((uint8_t*)arg_rbx_ptr + 8);
        ((uint8_t*)arg_rax_offset8)[0x18] = 1;
    }
}
}   // namespace f4m_1406ea4c0

// @f4 0x1406ea4f0
namespace f4m_1406ea4f0 {
class BGSProcedureOrbit;

bool FUN_1406ea4f0(const BGSProcedureOrbit*)
{
    return true;
}
}   // namespace f4m_1406ea4f0

// @f4 0x1406ea500
namespace f4m_1406ea500 {
struct ActorProcess;
struct OrbitContext;
struct OrbitController;
class BGSProcedureOrbit;

struct OrbitControllerDispatch
{
    void (*baseMethods[19])();
    bool (*isActive)(OrbitController*);
};

struct OrbitController
{
    OrbitControllerDispatch* methods;

    bool IsActive() { return methods->isActive(this); }
};

struct OrbitActor
{
    uint8_t actorState[0x300];
    ActorProcess* process;
};

struct OrbitSubject
{
    OrbitActor* actor;
};

struct OrbitState
{
    void* movementData;
    OrbitController* controller;
};

struct OrbitContext
{
    OrbitSubject* subject;
    OrbitState* state;
};

struct OrbitProcedureDispatch
{
    void (*baseMethods[9])();
    void (*initialize)(BGSProcedureOrbit*, OrbitContext&);
};

int32_t FUN_140db8920(OrbitActor* actor);
void FUN_1406ea6d0(BGSProcedureOrbit* procedure, OrbitContext& context);
void FUN_1406eab80(BGSProcedureOrbit* procedure, OrbitContext& context);

class BGSProcedureOrbit
{
    OrbitProcedureDispatch* methods;

public:
    void FUN_1406ea500(OrbitContext& context);
};

void BGSProcedureOrbit::FUN_1406ea500(OrbitContext& context)
{
    OrbitActor* actor = context.subject->actor;
    ActorProcess* process = actor->process;
    OrbitController* controller = context.state->controller;

    if (!controller || !controller->IsActive())
        methods->initialize(this, context);

    if (process)
    {
        switch (FUN_140db8920(actor))
        {
        case 0:
        case 1:
            FUN_1406ea6d0(this, context);
            break;
        case 2:
        case 3:
            FUN_1406eab80(this, context);
            break;
        }
    }
}
}   // namespace f4m_1406ea500

// @f4 0x1406ea5a0
namespace f4m_1406ea5a0 {
class BGSProcedureOrbit; // src: RTTI
class IProcedure;        // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureOrbit, IProcedure>        ProcedureOrbitCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a031b0;
extern "C" uint64_t      DAT_145a056a0;
extern "C" uint32_t      DAT_145a056a8;
extern "C" void          DAT_142bbb190();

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

void RegisterProcedureOrbitFactory() // src: RTTI
{
    DAT_145a031b0.Assign( "Orbit" );

    if ( ( DAT_145a056a8 & 1 ) == 0 )
    {
        DAT_145a056a8 |= 1;
        void* self = new ( &DAT_145a056a0 )
            AutoRegisterFactory<ProcedureOrbitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a031b0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a031b0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a056a0 ) AutoRegisterCreator<BGSProcedureOrbit, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbb190 );
    }
}
}   // namespace f4m_1406ea5a0

// @f4 0x1406eab80
namespace f4m_1406eab80 {
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
struct Handle {
  unsigned value;
  Handle(const Handle &h) : value(h.value) {}
};
class PathingRequestFly : public BSPathingRequest {
public:
  char requestData[0x140 - 0x10];
  Handle actor;
  char flightData[0x1c];
  PathingRequestFly() throw();
};
extern void *FUN_1400030d0(size_t) throw();
template <class T> struct RequestPtr {
  T *ptr;
  RequestPtr() : ptr(0) {}
  RequestPtr(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  RequestPtr(const RequestPtr &o) : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  operator bool() const { return ptr != 0; }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
struct MovementPathing {
  virtual void reserved();
  virtual void GetCurrentRequest(RequestPtr<BSPathingRequest> &);
  virtual void reserved2();
  virtual unsigned GoalReached(const RequestPtr<BSPathingRequest> &);
  virtual unsigned GoalFailed(const RequestPtr<BSPathingRequest> &);
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void reserved1();
  virtual void reserved2();
  virtual MovementPathing *QueryInterface(const void *);
  long refCount;
};
extern char DAT_146594838;
class TESObjectCELL;
class TESWorldSpace;
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual const NiPoint3 &GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
};
enum FLY_STATE { FLY_STATE_CRUISING = 2 };
struct ActorMethods;
class Actor {
public:
  ActorMethods *methods;
  char referenceData[0x130 - 8];
  unsigned state;
  char actorData[0x300 - 0x134];
  void *process;
  Handle FUN_140411410() throw();
  bool FUN_140d71a40() const throw();
  bool SetFlyState(FLY_STATE) throw();
  const RequestPtr<MovementControllerNPC> &FUN_140dadbf0() const throw();
  void FUN_140daf050(const RequestPtr<BSPathingRequest> &, const NiPoint3 &,
                     TESObjectCELL *, TESWorldSpace *, float, void *,
                     bool) throw();
  bool FUN_140dae310(const RequestPtr<BSPathingRequest> &) throw();
};
struct OrbitState {
  void *methods;
  IAIWorldLocation *location;
  RequestPtr<BSPathingRequest> request;
  bool startFlight;
};
struct BGSPackageDataList;
class BGSProcessContext {
public:
  struct Data {
    Actor *actor;
    void *package;
    BGSPackageDataList *parameters;
  } *data;
  OrbitState *state;
  BGSPackageDataList &Data() const { return *data->parameters; }
  void FUN_1407170e0() throw();
  void FUN_140717100() throw();
};
struct IPackageData {
  char header[16];
  float value;
  float GetValue() const { return value; }
};
struct ParameterArray {
  IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const throw();
};
class BGSProcedureOrbit {
public:
  virtual ~BGSProcedureOrbit();
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual void reserved7();
  virtual void reserved8();
  virtual void InitExecState(BGSProcessContext &) const;
  ParameterArray Parameters;
  void ProcessLow(BGSProcessContext &) const throw();
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryTag {
  unsigned saved;
  ScopedMemoryTag() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
  ~ScopedMemoryTag() { DAT_146a8c9c0 = saved; }
};
namespace BSRandom {
float Float(float, float) throw();
}

extern void *FUN_1406d13a0(RequestPtr<BSPathingRequest> *, BSPathingRequest *) throw();

// src: PC_PDB_2019 0x1406eab80
void BGSProcedureOrbit::ProcessLow(BGSProcessContext &arContext) const
    throw() {
  Actor *actor = arContext.data->actor;
  OrbitState *state = arContext.state;
  if (!actor->process)
    return;
  InitExecState(arContext);
  if (!actor->FUN_140d71a40())
    return;
  if ((actor->state & 0x1c000) == 0x8000) {
    bool needsPath = true;
    if (state->request.ptr) {
      RequestPtr<MovementControllerNPC> controller(actor->FUN_140dadbf0());
      if (controller) {
        MovementPathing *pathing =
            controller.ptr->QueryInterface(&DAT_146594838);
        if (pathing) {
          RequestPtr<BSPathingRequest> current;
          pathing->GetCurrentRequest(current);
          if (current.ptr && state->request.ptr == current.ptr) {
            if (pathing->GoalReached(current) == 1) {
              needsPath = false;
              arContext.FUN_1407170e0();
            } else
              needsPath = pathing->GoalFailed(current) == 1;
          }
        }
      }
    }
    if (!needsPath)
      return;
    ScopedMemoryTag tag;
    IPackageData *maxData = Parameters.FUN_1406c09e0(2, arContext.Data());
    IPackageData *minData = Parameters.FUN_1406c09e0(1, arContext.Data());
    float hi = maxData ? maxData->GetValue() : 3500.0f;
    float lo = minData ? minData->GetValue() : 3000.0f;
    if (lo > hi) {
      float t = hi;
      hi = lo;
      lo = t;
    }
    IAIWorldLocation *location = state->location;
    if (location) {
      const NiPoint3 &center = location->GetLocation();
      NiPoint3 centerPos = {center.x, center.y, center.z};
      float radius = BSRandom::Float(lo, hi);
      IPackageData *height = Parameters.FUN_1406c09e0(3, arContext.Data());
      centerPos.z += height ? height->GetValue() : 1000.0f;
      RequestPtr<PathingRequestFly> sprequest(new (FUN_1400030d0(
          sizeof(PathingRequestFly))) PathingRequestFly());
      sprequest.ptr->actor = actor->FUN_140411410();
      actor->FUN_140daf050(sprequest, centerPos, location->GetCell(),
                           location->GetWorldSpace(), radius, 0, false);
      if (actor->FUN_140dae310(sprequest))
        FUN_1406d13a0(&state->request, sprequest.ptr);
    } else
      arContext.FUN_140717100();
  } else
    actor->SetFlyState(FLY_STATE_CRUISING);
}
}   // namespace f4m_1406eab80

// @f4 0x1406eaf80
namespace f4m_1406eaf80 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned short u18;
};
extern void* DAT_142cf74d8[];

Object* FUN_1406eaf80(Object* apThis)
{
	apThis->pVtable = DAT_142cf74d8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1406eaf80

// @f4 0x1406eafb0
namespace f4m_1406eafb0 {
extern "C" void FUN_1406eb000(void* self);
extern "C" void* DAT_142cf74d8;
extern "C" void* DAT_142c49808;

struct RefCounted_1406eafb0 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Obj_1406eafb0 {
    void* vtable;
    uint64_t unk08;
    RefCounted_1406eafb0* ref;
};

extern "C" void FUN_1406eafb0(Obj_1406eafb0* self)
{
    self->vtable = &DAT_142cf74d8;
    FUN_1406eb000(self);
    RefCounted_1406eafb0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &DAT_142c49808;
}
}   // namespace f4m_1406eafb0
