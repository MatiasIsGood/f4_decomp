// src/f4staging/f4blk_1406f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include <new>
#include <intrin.h>

// @f4 0x1406ff200
namespace f4m_1406ff200 {
class TESForm;
class TESFile;
class BGSPackageDataValidationContext;
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm* owner) = 0;
    virtual void Load(TESFile* file) = 0;
    virtual void CopyFrom(IPackageData* source) = 0;
    virtual bool Compare(const IPackageData* other) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext& context) const = 0;
};
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
class BGSPackageDataList;

class TESPackage {
public:
    BGSPackageDataList* GetPackageData() const { return packageData; }
private:
    virtual ~TESPackage();
    uint32_t formFlags;
    uint32_t formID;
    BGSPackageDataList* packageData;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base> class BGSTypedItem : public Base {};
template <class T, class RefCount> class BSTSmartPointer { T* object; };
struct BSTSmartPointerIntrusiveRefCount;
class BSPathingRequest;

class BGSProcedureSitSleepExecState : public BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    IAITarget* target;
    IProcedureTreeExecState* subProcedureState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> pathRequest;
    bool sleep;
};

class BGSProcessContext {
public:
    TESPackage* package;
    IProcedureTreeExecState* execState;
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};
class BGSProcedureBase : public IProcedure {
protected:
    template <class T> T* GetParam(BGSProcessContext& context, unsigned int index) const
    {
        return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt_1406c09e0(
            const_cast<ParameterArray*>(&parameters), index, context.package->GetPackageData())));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool usesPackageDataIDs;
    };
    ParameterArray parameters;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];
template <class Base, const BGSProcedureParamInfo* Parameters> class BGSProcedureTyped : public Base {};
class BGSProcedureSit : public BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    virtual void InitExecState(BGSProcessContext& context) const;
};

// src: PC_PDB_2019 0x1406ff200
void BGSProcedureSit::InitExecState(BGSProcessContext& context) const
{
    BGSProcedureSitSleepExecState& state = static_cast<BGSProcedureSitSleepExecState&>(*context.execState);
    if (!state.target) {
        state.target = GetParam<IAITarget>(context, 0);
        state.sleep = false;
    }
}
}   // namespace f4m_1406ff200

// @f4 0x1406ff450
namespace f4m_1406ff450 {
class BGSProcedureSit;

bool FUN_1406ff450(const BGSProcedureSit*)
{
    return true;
}
}   // namespace f4m_1406ff450

// @f4 0x1406ff460
namespace f4m_1406ff460 {
// BGSProcedureSit::Process  // src: PDB 1.10.155
// Resolves the furniture target once, then lets the sleep state's processing level do the work.

// src: PDB 1.10.155
struct IAIWorldLocationHandle
{
    void* __vftable;
};

// src: PDB 1.10.155
struct IPackageData
{
    void* __vftable;
};

// src: PDB 1.10.155
struct IPackageDataAIWorldLocationHandle : IAIWorldLocationHandle, IPackageData
{
};

// src: PDB 1.10.155
struct IAITarget : IPackageDataAIWorldLocationHandle
{
};

struct BGSProcedureActivateExecState;
struct BGSPackageDataList;
struct IProcedureTreeExecState;
struct TESQuest;

// src: PDB 1.10.155
struct BGSProcessParams
{
    Actor* rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList* PackageData;
};

// src: PDB 1.10.155
struct BGSProcessContext
{
    BGSProcessParams* rParams;
    IProcedureTreeExecState* rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// src: PDB 1.10.155
struct BGSProcedureSitSleepExecState
{
    void* __vftable;
    IAITarget* pFurniture;
    BGSProcedureActivateExecState* pActivateExecState;
    void* spPathRequest;
    bool bSleep;
    bool bIgnoreReservations;
};

// src: PDB 1.10.155
struct ParameterArray
{
    void* pArray;
};

// src: PDB 1.10.155
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

// The procedure; only its embedded parameter array is used here.  src: PDB 1.10.155
struct BGSProcedureSit
{
    void* __vftable;
    ParameterArray Parameters;

    void Process(BGSProcessContext* arContext);
};

IPackageData* __fastcall FUN_1406c09e0(ParameterArray* pParameters, unsigned int aiIndex,
                                       BGSPackageDataList* apPackageData); // BGSProcedureBase::ParameterArray::GetParam
PROCESS_TYPE __fastcall FUN_140db8920(Actor* apActor);                 // Actor::GetProcessLevel
void __fastcall FUN_1407003d0(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessHigh
void __fastcall FUN_1407007c0(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessLow

void BGSProcedureSit::Process(BGSProcessContext* arContext)
{
    BGSProcedureSitSleepExecState* rExecState = (BGSProcedureSitSleepExecState*)arContext->rExecState;
    if (rExecState->pFurniture == nullptr)
    {
        BGSProcessParams* rParams = arContext->rParams;
        BGSPackageDataList* pPackageData = rParams->PackageData;
        IPackageData* pParam = FUN_1406c09e0(&this->Parameters, 0, pPackageData);
        rExecState->pFurniture = pParam != nullptr ? (IAITarget*)pParam : nullptr;
        rExecState->bSleep = false;
    }

    Actor* rProcessingActor = arContext->rParams->rProcessingActor;
    if (rProcessingActor->pCurrentProcess != nullptr)
    {
        PROCESS_TYPE eProcessLevel = FUN_140db8920(rProcessingActor);
        if (eProcessLevel >= PROCESS_TYPE_HIGH)
        {
            if (eProcessLevel > PROCESS_TYPE_MIDDLE_HIGH)
            {
                if (eProcessLevel <= PROCESS_TYPE_LOW)
                    FUN_1407007c0(rExecState, arContext);
            }
            else
            {
                FUN_1407003d0(rExecState, arContext);
            }
        }
    }
}
}   // namespace f4m_1406ff460

// @f4 0x1406ff4f0
namespace f4m_1406ff4f0 {
class BGSProcedureSit; // src: RTTI
class IProcedure;      // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureSit, IProcedure>          ProcedureSitCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" const char    DAT_142cdf4f0[];
extern "C" BSFixedString DAT_145a031e8;
extern "C" uint64_t      DAT_145a058a0;
extern "C" uint32_t      DAT_145a058a8;
extern "C" void          DAT_142bbbbe0();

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

void RegisterProcedureSitFactory() // src: RTTI
{
    DAT_145a031e8.Assign( DAT_142cdf4f0 );

    if ( ( DAT_145a058a8 & 1 ) == 0 )
    {
        DAT_145a058a8 |= 1;
        void* self = new ( &DAT_145a058a0 )
            AutoRegisterFactory<ProcedureSitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a031e8.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a031e8, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a058a0 ) AutoRegisterCreator<BGSProcedureSit, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbbbe0 );
    }
}
}   // namespace f4m_1406ff4f0

// @f4 0x1406ff620
namespace f4m_1406ff620 {
// src: RTTI .?AVBGSProcedureSleep@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSleep {
public:
    virtual uint32_t FUN_1406ff620();  // vtable slot 17
    virtual bool FUN_1406ff630();  // vtable slot 21
    virtual bool FUN_1406ffbd0();  // vtable slot 23
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureSleep::FUN_1406ff620()
{
    return 1;
}
}   // namespace f4m_1406ff620

// @f4 0x1406ff630
namespace f4m_1406ff630 {
class BGSProcedureSleep;

bool FUN_1406ff630(const BGSProcedureSleep*)
{
    return true;
}
}   // namespace f4m_1406ff630

// @f4 0x1406ff640
namespace f4m_1406ff640 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void FUN_141b41ca0(void* apString) throw();
// BSFixedString::~BSFixedString
void FUN_141b41e60(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void FUN_140d06d40(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { FUN_141b41ca0(this); }
    ~BSFixedString_1406e8500() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& FUN_1406bf130() throw();

extern BSFixedString_1406e8500 DAT_145a031f8;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406ff640(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406ff640()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a031f8, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406ff640

// @f4 0x1406ff6e0
namespace f4m_1406ff6e0 {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* DAT_145a031f8;

bool FUN_1406ff6e0(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == DAT_145a031f8;
}
}   // namespace f4m_1406ff6e0

// @f4 0x1406ffb30
namespace f4m_1406ffb30 {
// The first base of a procedure object.
struct ProcedureHeader {
    uint64_t unk00;
};

// The tree part of a procedure object, which can produce its counterpart for a target.
struct ProcedureTreeItem {
    ProcedureTreeItem* FUN_1406c09e0(void* parent, void* target);
};

class BGSProcedureSleep;

struct ProcedureState {
    uint64_t unk00;
    BGSProcedureSleep* instance;
    uint64_t unk10;
    uint64_t unk18;
    bool instanceCreated;
};

struct ProcedureOwner {
    uint64_t unk00;
    uint64_t unk08;
    void* target;
};

struct ProcedureContext {
    ProcedureOwner* owner;
    ProcedureState* state;
};

// The sleep procedure.  src: RTTI (the class owning this virtual function)
class BGSProcedureSleep : public ProcedureHeader, public ProcedureTreeItem {
public:
    void FUN_1406ffb30(ProcedureContext* context);
};

// Makes sure the context's state has its procedure instance: creates it for the owner's target when it is missing.
void BGSProcedureSleep::FUN_1406ffb30(ProcedureContext* context)
{
    ProcedureState* state = context->state;
    if (!state->instance) {
        void* target = context->owner->target;
        state->instance = static_cast<BGSProcedureSleep*>(FUN_1406c09e0(0, target));
        state->instanceCreated = true;
    }
}
}   // namespace f4m_1406ffb30

// @f4 0x1406ffb80
namespace f4m_1406ffb80 {
extern "C" void* FUN_1406c09e0(void* self, uint64_t key, void* arg);
extern "C" void FUN_140716f70(void* self, void* arg);

extern "C" void FUN_1406ffb80(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = FUN_1406c09e0(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            FUN_140716f70(out, obj);
        }
    }
}
}   // namespace f4m_1406ffb80

// @f4 0x1406ffbd0
namespace f4m_1406ffbd0 {
class BGSProcedureSleep;

bool FUN_1406ffbd0(const BGSProcedureSleep*)
{
    return true;
}
}   // namespace f4m_1406ffbd0

// @f4 0x1406ffbe0
namespace f4m_1406ffbe0 {
// src: PC_PDB_2019 0x1406ffbe0 (declaration types; members are read and written at byte offsets)

uint64_t FUN_140db8920();
uint8_t* FUN_1406c09e0(uint8_t*, uint32_t, uint8_t*);
void FUN_1407003d0(uint8_t*, uint8_t*);
void FUN_1407007c0(uint8_t*, uint8_t*);

void FUN_1406ffbe0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    uint64_t r4;
    t0 = *(uint64_t*)(a1 + 0x8);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) == (uint64_t)0)) {
        t1 = *(uint64_t*)(a1);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        r3 = FUN_1406c09e0((uint8_t*)((uint64_t)self + (uint64_t)8), 0, (uint8_t*)t2);
        if (((uint64_t)r3 != (uint64_t)0)) {
            v0 = (uint8_t*)((uint64_t)r3 + 0xfffffffffffffff8ull);
        } else {
            v0 = 0;
        }
        *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (uint64_t)v0;
        *(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0x20) = (uint8_t)0x1;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1)) + 0x300) != (uint64_t)0)) {
        r4 = FUN_140db8920();
        if (((int32_t)r4 >= 0)) {
            if (((int32_t)r4 > 1)) {
                if (((int32_t)r4 <= 3)) {
                    FUN_1407007c0((uint8_t*)t0, a1);
                    return;
                } else {
                    return;
                }
            } else {
                FUN_1407003d0((uint8_t*)t0, a1);
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_1406ffbe0

// @f4 0x1406ffc70
namespace f4m_1406ffc70 {
class BGSProcedureSleep; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureSleep, IProcedure>        ProcedureSleepCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a031f0;
extern "C" uint64_t      DAT_145a058b0;
extern "C" uint32_t      DAT_145a058b8;
extern "C" void          DAT_142bbbbf0();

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

void RegisterProcedureSleepFactory() // src: RTTI
{
    DAT_145a031f0.Assign( "Sleep" );

    if ( ( DAT_145a058b8 & 1 ) == 0 )
    {
        DAT_145a058b8 |= 1;
        void* self = new ( &DAT_145a058b0 )
            AutoRegisterFactory<ProcedureSleepCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a031f0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a031f0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a058b0 ) AutoRegisterCreator<BGSProcedureSleep, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbbbf0 );
    }
}
}   // namespace f4m_1406ffc70

// @f4 0x1406ffda0
namespace f4m_1406ffda0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct BGSProcedureSitSleepExecState { virtual ~BGSProcedureSitSleepExecState(); W<unsigned __int64> m8; W<unsigned __int64> m10; W<unsigned __int64> m18; W<unsigned char> m20; W<unsigned char> m21; BGSProcedureSitSleepExecState(); };
// src: RTTI
BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState() : m8(0), m10(0), m18(0), m20(1), m21(0) {}
}   // namespace f4m_1406ffda0

// @f4 0x1406ffdd0
namespace f4m_1406ffdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    Object2* m10; // +0x10
    Object4* m18; // +0x18
    uint8_t m20;
    uint8_t m20_hi; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};


Object3* FUN_1406beae0(void*, void*);
void* FUN_1406bf130();

void FUN_1406ffdd0(Object* apArg1, void* apArg2)
{
    void* value6 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        void* result = apArg1->m10->vf5(apArg2);
        void* result2 = FUN_1406bf130();
        Object3* result3 = (Object3*)(FUN_1406beae0(result2, result));
        if (result3 != 0)
        {
            result3->vf2(value);
        }
        value6 = value;
    }
    apArg1->m8 = apArg2;
    (&apArg1->m10)[0] = 0;
    if (apArg1->m18 != 0)
    {
        Object4* value7 = apArg1->m18;
        apArg1->m18 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf0(1);
            apArg1->m20 = 0x0; apArg1->m20_hi = 0x0;
            return;
        }
    }
    apArg1->m20 = 0x0; apArg1->m20_hi = 0x0;
}
}   // namespace f4m_1406ffdd0

// @f4 0x1406ffe80
namespace f4m_1406ffe80 {
struct Owner_1406beae0;
void* ScatterTableFindValue_1406beae0(Owner_1406beae0* owner, const uint64_t& key);
Owner_1406beae0* FUN_1406bf130();

class KeyedObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual const uint64_t& GetKey();  // slot 5
};

class KeyedHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Release(KeyedObject* object);  // slot 2
};

class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    long refCount;  // 08
};

struct RefPointer
{
    RefCountedObject* object;

    void Reset()
    {
        RefCountedObject* current = object;
        if (current)
        {
            object = 0;
            if (_InterlockedDecrement(&current->refCount) == 0)
                delete current;
        }
    }
};

struct KeyedSlot
{
    void* unk00;              // 00
    void* owner;              // 08
    KeyedObject* object;      // 10
    RefPointer reference;     // 18
    bool unk20;               // 20
    bool unk21;               // 21

    void FUN_1406ffe80(void* newOwner);
};

// Hands the held object back to its handler, then resets the slot for a new owner.
void KeyedSlot::FUN_1406ffe80(void* newOwner)
{
    KeyedObject* current = object;
    if (current)
    {
        const uint64_t& key = current->GetKey();
        KeyedHandler* handler = static_cast<KeyedHandler*>(ScatterTableFindValue_1406beae0(FUN_1406bf130(), key));
        if (handler)
            handler->Release(current);
    }
    owner = newOwner;
    object = 0;
    reference.Reset();
    unk20 = true;
    unk21 = false;
}
}   // namespace f4m_1406ffe80

// @f4 0x1406fff20
namespace f4m_1406fff20 {
extern "C" void FUN_1406c3fd0(void* self, void* arg);
extern "C" void* FUN_1406bf130();
extern "C" void* FUN_1406beae0(void* a, void* b);

struct Cls_1406fff20 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1406fff20(Cls_1406fff20* self, void* arg)
{
    void* rdi = self->unk10;
    self->unk08 = arg;
    if (rdi != nullptr) {
        if (arg != nullptr) {
            FUN_1406c3fd0(rdi, arg);
            return;
        }
        void** vtbl = *reinterpret_cast<void***>(rdi);
        void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[5])(rdi);
        void* rax = FUN_1406beae0(FUN_1406bf130(), rbx);
        if (rax != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(rax);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(rax, rdi);
        }
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1406fff20

// @f4 0x1406fffa0
namespace f4m_1406fffa0 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer& operator=(const SmartPointer& other) {
        T* incoming = other.object;
        T* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct Listener;
void FUN_1406c3fe0(Listener* listener, const SmartPointer<RefCounted>* value);

struct Binding {
    void FUN_1406fffa0(const SmartPointer<RefCounted>* value);

    uint8_t unk00[0x10];
    Listener* listener;
    SmartPointer<RefCounted> value;
};

// Stores value and notifies the listener.
void Binding::FUN_1406fffa0(const SmartPointer<RefCounted>* incoming) {
    value = *incoming;
    if (listener) {
        FUN_1406c3fe0(listener, incoming);
    }
}
}   // namespace f4m_1406fffa0
