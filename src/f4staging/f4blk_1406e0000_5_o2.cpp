// src/f4staging/f4blk_1406e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <new>

// @f4 0x1406e5000
namespace f4m_1406e5000 {
extern "C" {
    extern void* DAT_14373ec68[];
}

extern "C" void* FUN_1406e5000(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373ec68[index];
}
}   // namespace f4m_1406e5000

// @f4 0x1406e5020
namespace f4m_1406e5020 {
// FUN_1406e5020: calls virtual function 1 of the object in entry a_index of the table DAT_14373ec68.
// src: reasoned (name unknown)
class Inner_1406e5020 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e5020 {
    Inner_1406e5020* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e5020 DAT_14373ec68[];

struct Object_1406e5020 {
    uint64_t unk00;  // 00

    void FUN_1406e5020(uint32_t a_index);
};

void Object_1406e5020::FUN_1406e5020(uint32_t a_index)
{
    DAT_14373ec68[a_index].object->Unk01();
}
}   // namespace f4m_1406e5020

// @f4 0x1406e5040
namespace f4m_1406e5040 {
class BSFixedString;
extern BSFixedString DAT_145a03168;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e5040() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::FUN_1406e5040() const
{
    return DAT_145a03168;
}
}   // namespace f4m_1406e5040

// @f4 0x1406e5050
namespace f4m_1406e5050 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a03168;

const char* FUN_1406e5050()
{
    return &DAT_145a03168;
}
}   // namespace f4m_1406e5050

// @f4 0x1406e5060
namespace f4m_1406e5060 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406e5060(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406e5060

// @f4 0x1406e5080
namespace f4m_1406e5080 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406e5080(void **item);
};

bool HolderStub::FUN_1406e5080(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406e5080

// @f4 0x1406e50c0
namespace f4m_1406e50c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406e50c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e50c0

// @f4 0x1406e50d0
namespace f4m_1406e50d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e50d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e50d0

// @f4 0x1406e5120
namespace f4m_1406e5120 {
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
bool FUN_1406e5120(void* unused, Record** recordSlot)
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
}   // namespace f4m_1406e5120

// @f4 0x1406e5170
namespace f4m_1406e5170 {
// src: RTTI .?AVBGSProcedureHover@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHover {
public:
    virtual uint32_t FUN_1406e5170();  // vtable slot 17
    virtual bool FUN_1406e5440();  // vtable slot 23
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureHover::FUN_1406e5170()
{
    return 2;
}
}   // namespace f4m_1406e5170

// @f4 0x1406e5180
namespace f4m_1406e5180 {
extern "C" void FUN_1406c0780(void* self, void* a, uint32_t b, void* c);
extern "C" void FUN_140717100(void* self);

struct Cls_1406e5180 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void FUN_1406e5180(void* self, Cls_1406e5180* obj)
{
    void* rdi = obj->unk08;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    FUN_1406c0780(self, obj, 0, reinterpret_cast<uint8_t*>(rdi) + 8);
    rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    FUN_140717100(obj);
}
}   // namespace f4m_1406e5180

// @f4 0x1406e5200
namespace f4m_1406e5200 {
class TESObjectCELL;
class TESWorldSpace;
class BGSPackageDataList;

enum FLY_STATE {
    FLY_STATE_NONE,
    FLY_STATE_TAKEOFF,
    FLY_STATE_CRUISING,
    FLY_STATE_HOVERING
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
    virtual float GetAngle() const;
    virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual bool HasAngle() const;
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

struct BGSProcedureHoverExecState {
    void *vtable;
    const IAIWorldLocation *pLocation;
    BSTSmartPointer<BSIntrusiveRefCounted> spPath;
};

struct PackageContext {
    Actor *actor;
    void *package;
    BGSPackageDataList *data;
};
class BGSProcessContext {
public:
    PackageContext *package;
    BGSProcedureHoverExecState *state;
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

class BGSProcedureHover : public BGSProcedureBase {
public:
    char pad[0x38 - 0x20];
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406e5200
void BGSProcedureHover::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    if (arVisitor.bStop) {
        arVisitor.bResult = false;
        return;
    }
    BGSProcedureHoverExecState *pState = arContext.state;
    if (!pState->pLocation || !pState->pLocation->IsValid())
        InitExecState(arContext);
    if (pState->pLocation && pState->pLocation->IsValid()) {
        Actor *pActor = arContext.package->actor;
        const IAIWorldLocation *pLocation = pState->pLocation;
        NiPoint3 elevatedPos = pLocation->GetLocation();
        elevatedPos.z += GetFloat(arContext, 1, 0.0f);
        pActor->SetLocationOnReference(elevatedPos);
        TESObjectCELL *pCell = pLocation->GetCell();
        TESWorldSpace *pWorld = pLocation->GetWorldSpace();
        float fHeading = pLocation->HasAngle() ? pLocation->GetAngle() : pActor->vtbl->GetHeading(pActor);
        DAT_145ac64f0->QueueActorSetPosition(pActor, pCell, elevatedPos, fHeading, false, false);
        pActor->StartFlight(FLY_STATE_HOVERING);
        TESObjectREFR::MoveRefToNewSpace(pActor, pCell, pWorld);
        pState->spPath.reset();
    }
}
}   // namespace f4m_1406e5200

// @f4 0x1406e53c0
namespace f4m_1406e53c0 {
uint64_t FUN_140d71a40(uint64_t);
uint64_t FUN_140dac770(uint64_t, uint32_t);
class DispatchInterface1406e53c0_66 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_1406e53c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = FUN_140d71a40(value2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2 + 0x130);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if ((value4 & 0x1c000) != 0xc000) {
        const uint64_t callResult2 = FUN_140dac770(value2, 2);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
        if (value7 == 0) {
            return callResult2;
        }
        *reinterpret_cast<uint64_t*>(value5 + 0x10) = 0;
        const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue9 != 0) {
            return callResult2;
        }
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface1406e53c0_66*>(value7)->Invoke(1);
        return callResult3;
    }
    const uint64_t callResult2 = FUN_140dac770(value2, 3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    if (value7 == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint64_t*>(value5 + 0x10) = 0;
    const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue9 != 0) {
        return callResult2;
    }
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface1406e53c0_66*>(value7)->Invoke(1);
    return callResult3;
}
}   // namespace f4m_1406e53c0

// @f4 0x1406e5440
namespace f4m_1406e5440 {
class BGSProcedureHover;

bool FUN_1406e5440(const BGSProcedureHover*)
{
    return true;
}
}   // namespace f4m_1406e5440

// @f4 0x1406e5450
namespace f4m_1406e5450 {
// The target object, with the state word far into it.
struct Object
{
    unsigned char pad300[0x300];
    void* state;              // 0x300
};

// A helper object exposing a virtual test.
struct Helper
{
    void** vtable;            // 0x00
};

// The parameter pair.
struct Param
{
    Object** target;          // 0x00
    struct Holder* holder;    // 0x08
    unsigned char pad10[0x10];
};

struct Holder
{
    unsigned char pad08[8];
    Helper* helper;           // 0x08
};

// The procedure object.
struct Self
{
    void** vtable;            // 0x00
};

typedef bool (*HelperTest)(Helper* helper);
typedef void (*SelfSlot)(Self* self, Param* param);

extern "C" int32_t FUN_140db8920(Object* object);
extern "C" void FUN_140717100(Param* param);
extern "C" void FUN_1406e5650(Self* self, Param* param);
extern "C" void FUN_1406e5b20(Self* self, Param* param);

// Runs the hover procedure for the current state.
extern "C" void FUN_1406e5450(Self* self, Param* param)
{
    Object* object = *param->target;
    Holder* holder = param->holder;
    void* state = object->state;
    Helper* helper = holder->helper;
    if (helper == 0 || !((HelperTest)helper->vtable[19])(helper))
        ((SelfSlot)self->vtable[9])(self, param);

    helper = holder->helper;
    if (helper == 0 || !((HelperTest)helper->vtable[19])(helper))
    {
        FUN_140717100(param);
        return;
    }

    if (state == 0)
        return;

    int32_t value = FUN_140db8920(object);
    if (value < 0)
        return;
    if (value > 1)
    {
        if (value <= 3)
            FUN_1406e5b20(self, param);
    }
    else
    {
        FUN_1406e5650(self, param);
    }
}
}   // namespace f4m_1406e5450

// @f4 0x1406e5520
namespace f4m_1406e5520 {
class BGSProcedureHover; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureHover, IProcedure>        ProcedureHoverCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03178;
extern "C" uint64_t      DAT_145a05570;
extern "C" uint32_t      DAT_145a05578;
extern "C" void          DAT_142bbaca0();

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

void RegisterProcedureHoverFactory() // src: RTTI
{
    DAT_145a03178.Assign( "Hover" );

    if ( ( DAT_145a05578 & 1 ) == 0 )
    {
        DAT_145a05578 |= 1;
        void* self = new ( &DAT_145a05570 )
            AutoRegisterFactory<ProcedureHoverCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03178.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03178, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05570 ) AutoRegisterCreator<BGSProcedureHover, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbaca0 );
    }
}
}   // namespace f4m_1406e5520

// @f4 0x1406e5f60
namespace f4m_1406e5f60 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned char u18;
};
extern void* DAT_142cf64b8[];

Object* FUN_1406e5f60(Object* apThis)
{
	apThis->pVtable = DAT_142cf64b8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1406e5f60

// @f4 0x1406e5f90
namespace f4m_1406e5f90 {
struct RefObj_1406e5f90 {
    virtual void* Destroy(uint32_t flags) throw();
    volatile long refCount;
    int pad;
};

struct IProcedureTreeExecState {
    virtual ~IProcedureTreeExecState() throw() {}
};

struct BGSProcedureHoverExecState : IProcedureTreeExecState {
    char pad[8];
    RefObj_1406e5f90* ref;

    void FUN_1406e5ff0() throw();
    virtual ~BGSProcedureHoverExecState() throw();
};

BGSProcedureHoverExecState::~BGSProcedureHoverExecState() throw() {
    FUN_1406e5ff0();
    RefObj_1406e5f90* r = ref;
    if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
        r->Destroy(1);
}
}   // namespace f4m_1406e5f90

// @f4 0x1406e5fe0
namespace f4m_1406e5fe0 {
// src: RTTI .?AVBGSProcedureHoverExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoverExecState {
public:
    virtual void FUN_1406e5fe0();  // vtable slot 1
};

// Does nothing in this class.
void BGSProcedureHoverExecState::FUN_1406e5fe0()
{
}
}   // namespace f4m_1406e5fe0

// @f4 0x1406e5ff0
namespace f4m_1406e5ff0 {
extern "C" void* FUN_140005480();
extern "C" void* FUN_140004370(void* a, void* b);

struct Obj_1406e5ff0 {
    uint64_t unk00;
    void* unk08;
};

extern "C" void FUN_1406e5ff0(Obj_1406e5ff0* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = FUN_140005480();
        void* b = FUN_140004370(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->unk08 = nullptr;
    } else {
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1406e5ff0
