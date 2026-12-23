// src/f4staging/f4blk_140710000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140714000
namespace f4m_140714000 {
class AIProcess {
public:
    float GetTimeDelta() const;
};

class Actor;
extern "C" int FUN_140db8920(const Actor* actor);

class Actor {
public:
    AIProcess* GetProcess() const { return currentProcess; }
    int GetProcessLevel() const { return FUN_140db8920(this); }
    bool GetMoving() const;
    void StopMoving(float speed);

private:
    char actorFields[0x300];
    AIProcess* currentProcess;
};

class TESQuest;
class BGSPackageDataList;
class ActorPackage;
class IVisitProcedures;

class BGSProcessParams {
public:
    Actor& actor;
    TESQuest* quest;
    BGSPackageDataList& packageData;
    ActorPackage& actorPackage;
    IVisitProcedures& visitor;
    float deltaTime;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureWaitExecState : public IProcedureTreeExecState {
public:
    float remainingTime;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    const BGSProcessParams& params;
    IProcedureTreeExecState* execState;
};

class IPackageData {
public:
    virtual ~IPackageData();
};

template <class Base> class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData> {
public:
    float GetValue() const { return value; }

private:
    float value;
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};

class BGSProcedureBase : public IProcedure {
protected:
    template <class T> const T* GetParam(const BGSPackageDataList& packageData, unsigned int index) const
    {
        return static_cast<const T*>(static_cast<const IPackageData*>(PackageDataArray_GetAt_1406c09e0(
            const_cast<ParameterArray*>(&parameters), index, const_cast<BGSPackageDataList*>(&packageData))));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool usesPackageDataIDs;
    };
    ParameterArray parameters;
};

class BGSProcedureWait : public BGSProcedureBase {
public:
    virtual void Process(BGSProcessContext& context) const;

private:
    enum { kWaitDuration, kStopMoving };
};

extern "C" const float DAT_142c52e94;
extern "C" const float DAT_142c48d60;

// src: PC_PDB_2019 0x140714000
void BGSProcedureWait::Process(BGSProcessContext& context) const
{
    Actor& actor = context.params.actor;
    AIProcess* process = actor.GetProcess();
    if (process) {
        const float deltaTime = actor.GetProcessLevel() == 0 ? context.params.deltaTime : process->GetTimeDelta();
        BGSProcedureWaitExecState& state = static_cast<BGSProcedureWaitExecState&>(*context.execState);
        if (state.remainingTime < 0.0f) {
            const BGSPackageDataFloat* duration =
                GetParam<BGSPackageDataFloat>(context.params.packageData, kWaitDuration);
            state.remainingTime = duration ? duration->GetValue() : DAT_142c52e94;
        }

        const BGSPackageDataBool* stop = GetParam<BGSPackageDataBool>(context.params.packageData, kStopMoving);
        if (stop && stop->GetValue() && actor.GetMoving())
            actor.StopMoving(DAT_142c48d60);

        if (state.remainingTime > 0.0f) {
            state.remainingTime -= deltaTime;
            if (!(state.remainingTime > 0.0f))
                context.SetNodeSucceeded();
        }
    }
}
}   // namespace f4m_140714000

// @f4 0x140714120
namespace f4m_140714120 {
class BGSProcedureWait; // src: RTTI
class IProcedure;       // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureWait, IProcedure>         ProcedureWaitCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03230;
extern "C" uint64_t      DAT_145a05ae0;
extern "C" uint32_t      DAT_145a05ae8;
extern "C" void          DAT_142bbc520();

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

void RegisterProcedureWaitFactory() // src: RTTI
{
    DAT_145a03230.Assign( "Wait" );

    if ( ( DAT_145a05ae8 & 1 ) == 0 )
    {
        DAT_145a05ae8 |= 1;
        void* self = new ( &DAT_145a05ae0 )
            AutoRegisterFactory<ProcedureWaitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03230.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03230, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05ae0 ) AutoRegisterCreator<BGSProcedureWait, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbc520 );
    }
}
}   // namespace f4m_140714120

// @f4 0x140714250
namespace f4m_140714250 {
extern void* DAT_142c49808[];

void FUN_140714250(void** apObject)
{
	*apObject = DAT_142c49808;
}
}   // namespace f4m_140714250

// @f4 0x140714270
namespace f4m_140714270 {
// src: RTTI .?AVBGSProcedureWaitExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWaitExecState {
public:
    virtual void FUN_140714270();  // vtable slot 2
    virtual void FUN_140714300();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureWaitExecState::FUN_140714270()
{
}
}   // namespace f4m_140714270

// @f4 0x140714280
namespace f4m_140714280 {
struct SaveBuffer;

void FUN_140d0a110(SaveBuffer* buffer, uint32_t size);

// Growable byte buffer that values are appended to.
struct SaveBuffer
{
    void* header;
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14

    template <class T>
    void Write(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity)
            FUN_140d0a110(this, newSize);
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }
};

// Execution state of a procedure's wait step.
struct WaitExecState
{
    void* vtable;
    float remainingTime;  // 0x08

    void FUN_140714280(SaveBuffer* buffer);
};

// Saves the remaining wait time.
void WaitExecState::FUN_140714280(SaveBuffer* buffer)
{
    buffer->Write(remainingTime);
}
}   // namespace f4m_140714280

// @f4 0x1407142e0
namespace f4m_1407142e0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1407142e0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k8, 4, 4);
}
}   // namespace f4m_1407142e0

// @f4 0x140714300
namespace f4m_140714300 {
// src: RTTI .?AVBGSProcedureWaitExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWaitExecState {
public:
    virtual void FUN_140714270();  // vtable slot 2
    virtual void FUN_140714300();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureWaitExecState::FUN_140714300()
{
}
}   // namespace f4m_140714300

// @f4 0x140714310
namespace f4m_140714310 {
void* FUN_140714310(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140714310

// @f4 0x140714320
namespace f4m_140714320 {
void FUN_140011500(void* target);

int32_t FUN_140714320(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140714320

// @f4 0x140714350
namespace f4m_140714350 {
void FUN_1400115b0(void* target);

int32_t FUN_140714350(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140714350

// @f4 0x140714370
namespace f4m_140714370 {
struct BSFixedString_140714370 {
    const char* data;
};

struct _Obj_140714370 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140714370 {
    void** vtbl;
    _Obj_140714370* GetObj() {
        typedef _Obj_140714370* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140714370 {
    const char* key;
    _Val_140714370* val;
    _Entry_140714370* next;
};

extern "C" {
    extern BSFixedString_140714370 DAT_145a03230;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140714370 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140714370* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140714370* entries;

    _Entry_140714370* Find(uint32_t h, const BSFixedString_140714370& key) {
        _Entry_140714370* res = 0;
        if (entries) {
            _Entry_140714370* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_140714370* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140714370() {
    _Table_140714370* tbl = FUN_140012080();
    const BSFixedString_140714370& k = DAT_145a03230;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_140714370* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140714370* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140714370

// @f4 0x140714430
namespace f4m_140714430 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140714430(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140714430

// @f4 0x1407144b0
namespace f4m_1407144b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407144b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407144b0

// @f4 0x140714560
namespace f4m_140714560 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140714560(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140714560

// @f4 0x140714580
namespace f4m_140714580 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140714580(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140714580

// @f4 0x1407145d0
namespace f4m_1407145d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407145d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407145d0

// @f4 0x140714620
namespace f4m_140714620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140714620(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140714620

// @f4 0x1407146a0
namespace f4m_1407146a0 {
// src: modding community (TESForm_1407146a0, formType at 0x1A)
struct TESForm_1407146a0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_1407146a0* const& form);

struct FormTypeFilter_1407146a0
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_1407146a0(const FormTypeFilter_1407146a0* filter, TESForm_1407146a0* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1407146a0

// @f4 0x1407146e0
namespace f4m_1407146e0 {
void FUN_1400115b0(void* apArg1);

int FUN_1407146e0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1407146e0

// @f4 0x140714720
namespace f4m_140714720 {
struct Form_140714720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140714720
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140714720** form);

struct Functor_140714720
{
    const uint8_t* formType;
    Collector_140714720** collector;

    uint32_t operator()(Form_140714720** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140714720(Functor_140714720* self, Form_140714720** form)
{
    return (*self)(form);
}
}   // namespace f4m_140714720

// @f4 0x140714750
namespace f4m_140714750 {
class BGSProcedureWait;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureWait, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_140714750

// @f4 0x1407147a0
namespace f4m_1407147a0 {
class BGSProcedureWait;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    FUN_140012080()->creators.FUN_140012820(key, creator);
}
}   // namespace f4m_1407147a0

// @f4 0x1407147f0
namespace f4m_1407147f0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureWaitParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1407147f0 {
    ParamArray_1407147f0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1407147f0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1407147f0 {
    ParamList_1407147f0() { flag = false; }

    ParamArray_1407147f0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1407147f0  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1407147f0

// @f4 0x140714850
namespace f4m_140714850 {
struct SpinLock { uint32_t owner; uint32_t depth; };
struct ConditionList { void* head; uint32_t count; };
ConditionList* FUN_141b10fd0(ConditionList* conditions);
SpinLock* FUN_141b10d00(SpinLock* lock);
struct ProcedureConditions
{
    ConditionList list;
    SpinLock lock;
    bool active;
    ProcedureConditions()
    {
        FUN_141b10fd0(&list);
        FUN_141b10d00(&lock);
        active = false;
    }
};
class BGSProcedureBase
{
public:
    virtual void Execute();
    BGSProcedureBase() : elapsed(0), target(0) {}

private:
    ProcedureConditions conditions;
    uint32_t elapsed;
    void* target;
};

class BGSProcedureWait : public BGSProcedureBase
{
public:
    virtual void Execute();
    BGSProcedureWait() {}
    BGSProcedureWait* FUN_140714850();
};

BGSProcedureWait* BGSProcedureWait::FUN_140714850()
{
    this->BGSProcedureWait::BGSProcedureWait();
    return this;
}
}   // namespace f4m_140714850

// @f4 0x1407148f0
namespace f4m_1407148f0 {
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
void* FUN_1407148f0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407148f0

// @f4 0x140714940
namespace f4m_140714940 {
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
void* FUN_140714940(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140714940

// @f4 0x140714990
namespace f4m_140714990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140714990(void* apArg1, int apArg2)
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
}   // namespace f4m_140714990

// @f4 0x1407149f0
namespace f4m_1407149f0 {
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
void* FUN_1407149f0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407149f0

// @f4 0x140714a40
namespace f4m_140714a40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureWait, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureWait
{
public:
	virtual ~BGSProcedureWait() { FUN_140010cf0(this); }

	void* FUN_140714a40(unsigned int flags);
};

void* BGSProcedureWait::FUN_140714a40(unsigned int flags)
{
	this->BGSProcedureWait::~BGSProcedureWait();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140714a40

// @f4 0x140714b40
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140714b40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_140714b40(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_140714b40
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140714b60
namespace f4m_140714b60 {
class BGSProcedureWait;

bool FUN_140714b60(const BGSProcedureWait*)
{
    return true;
}
}   // namespace f4m_140714b60

// @f4 0x140714b70
namespace f4m_140714b70 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143742678[];

unsigned char FUN_140714b70(void* apThis, unsigned int auiIndex)
{
	return DAT_143742678[auiIndex].ucValue;
}
}   // namespace f4m_140714b70

// @f4 0x140714b90
namespace f4m_140714b90 {
extern "C" char DAT_143742668[];

void* FUN_140714b90(void* self, unsigned i) { return *(void**)(DAT_143742668 + (unsigned __int64)i * 24); }
}   // namespace f4m_140714b90

// @f4 0x140714bb0
namespace f4m_140714bb0 {
extern "C" char DAT_143742670[];

void* FUN_140714bb0(void* self, unsigned i) { return *(void**)(DAT_143742670 + (unsigned __int64)i * 24); }
}   // namespace f4m_140714bb0

// @f4 0x140714bd0
namespace f4m_140714bd0 {
// FUN_140714bd0: calls virtual function 1 of the object in entry a_index of the table DAT_143742670.
// src: reasoned (name unknown)
class Inner_140714bd0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140714bd0 {
    Inner_140714bd0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140714bd0 DAT_143742670[];

struct Object_140714bd0 {
    uint64_t unk00;  // 00

    void FUN_140714bd0(uint32_t a_index);
};

void Object_140714bd0::FUN_140714bd0(uint32_t a_index)
{
    DAT_143742670[a_index].object->Unk01();
}
}   // namespace f4m_140714bd0

// @f4 0x140714bf0
namespace f4m_140714bf0 {
class BSFixedString;
extern BSFixedString DAT_145a03230;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWaitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes> {
public:
    virtual const BSFixedString& FUN_140714bf0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::FUN_140714bf0() const
{
    return DAT_145a03230;
}
}   // namespace f4m_140714bf0

// @f4 0x140714c00
namespace f4m_140714c00 {
// src: reasoned name

extern unsigned char DAT_145a03230[];

void* FUN_140714c00()
{
    return DAT_145a03230;
}
}   // namespace f4m_140714c00

// @f4 0x140714c10
namespace f4m_140714c10 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140714c10(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140714c10

// @f4 0x140714c30
namespace f4m_140714c30 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140714c30(void **item);
};

bool HolderStub::FUN_140714c30(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140714c30

// @f4 0x140714c70
namespace f4m_140714c70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140714c70(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140714c70

// @f4 0x140714c80
namespace f4m_140714c80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140714c80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140714c80

// @f4 0x140714cd0
namespace f4m_140714cd0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140714cd0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140714cd0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140714cd0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140714cd0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140714cd0(void* context, Entry140714cd0** item)
{
    EntryManager140714cd0* manager = DAT_1458cd0a0;
    Entry140714cd0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140714cd0

// @f4 0x140714d20
namespace f4m_140714d20 {
// src: RTTI .?AVBGSProcedureWander@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWander {
public:
    virtual uint32_t FUN_140714d20();  // vtable slot 17
};

// Returns the constant 4 for this class.
uint32_t BGSProcedureWander::FUN_140714d20()
{
    return 4;
}
}   // namespace f4m_140714d20

// @f4 0x140714d30
namespace f4m_140714d30 {
struct Holder_140714d30;

struct Source_140714d30
{
	virtual void unk00() = 0;
	virtual void unk08() = 0;
	virtual void unk10() = 0;
	virtual void unk18() = 0;
	virtual void unk20() = 0;
	virtual void unk28() = 0;
	virtual void unk30() = 0;
	virtual void unk38() = 0;
	virtual void unk40() = 0;
	virtual void unk48(Holder_140714d30* holder) = 0;
	void* context;                      
};

struct Checker_140714d30
{
	virtual void unk00() = 0;
	virtual void unk08() = 0;
	virtual void unk10() = 0;
	virtual void unk18() = 0;
	virtual void unk20() = 0;
	virtual void unk28() = 0;
	virtual void unk30() = 0;
	virtual void unk38() = 0;
	virtual void unk40() = 0;
	virtual void unk48() = 0;
	virtual void unk50() = 0;
	virtual void unk58() = 0;
	virtual void unk60() = 0;
	virtual void unk68() = 0;
	virtual void unk70() = 0;
	virtual void unk78() = 0;
	virtual void unk80() = 0;
	virtual void unk88() = 0;
	virtual void unk90() = 0;
	virtual bool unk98() = 0;
};

struct Sub_140714d30
{
	uint64_t unk00;                     
	Checker_140714d30* checker;         
};

struct Inner_140714d30
{
	uint64_t* object;                   
	uint64_t unk08;                     
	void* unk10;                        
	uint64_t unk18;                     
	uint64_t unk20;                     
	uint32_t unk28;                     
	uint32_t unk2c;                     
};

struct Holder_140714d30
{
	Inner_140714d30* inner;             
	Sub_140714d30* sub;                 
};

struct Result_140714d30
{
	uint64_t unk00;                     
	uint8_t flags;                      
};

Result_140714d30* FUN_1406c09e0(void* context, int mode, void* extra);
void FUN_140715f20(Sub_140714d30* sub, Holder_140714d30* holder, uint8_t bit);
void FUN_140715650(Sub_140714d30* sub, Holder_140714d30* holder, uint8_t bit);

void FUN_140714d30(Source_140714d30* source, Holder_140714d30* holder)
{
	Inner_140714d30* inner = holder->inner;
	Sub_140714d30* sub = holder->sub;
	void* extra = inner->unk10;

	Result_140714d30* result = FUN_1406c09e0(&source->context, 2, extra);
	uint8_t bit;
	if (result != 0)
		bit = (uint8_t)(result->flags >> 1) & 1;
	else
		bit = 0;

	Checker_140714d30* checker = sub->checker;
	if (checker == 0 || !checker->unk98())
	{
		source->unk48(holder);
		checker = sub->checker;
		if (checker == 0 || !checker->unk98())
			return;
	}

	Inner_140714d30* current = holder->inner;
	if (current->object[96] == 0)
		return;

	uint32_t state = current->unk2c;
	if (state != 0)
	{
		--state;
		if (state <= 2)
			FUN_140715f20(sub, holder, bit);
	}
	else
	{
		FUN_140715650(sub, holder, bit);
	}
}
}   // namespace f4m_140714d30

// @f4 0x140714e10
namespace f4m_140714e10 {
struct Node {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual bool IsValid();
};

struct Link {
    uint64_t unk00;
    Node* node;
};

struct Request {
    uint64_t unk00;
    Link* link;
};

struct Handler {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Reject(Request* request);
};

void FUN_140716ee0(void* target, Node* node);

void FUN_140714e10(Handler* self, Request* request, void* target)
{
    Link* link = request->link;
    if (!(link->node && link->node->IsValid()))
        self->Reject(request);
    if (link->node && link->node->IsValid())
        FUN_140716ee0(target, link->node);
}
}   // namespace f4m_140714e10

// @f4 0x140714e90
namespace f4m_140714e90 {
// addr: 0x140714e90
// src: public symbol name, PC_PDB_2019 0x140714e90
// BGSProcedureWander::InitExecState(arContext)

struct Location_140714e90
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual bool IsValid();
};

struct ExecState_140714e90
{
    void* m_00;
    Location_140714e90* m_location;
    char m_gap10[4];
    float m_wanderDistance;
    char m_gap18[0x10];
    unsigned char m_flag;
};

struct Owner_140714e90
{
    void* m_00;
    void* m_08;
    void* m_package;
};

struct Context_140714e90
{
    Owner_140714e90* m_owner;
    ExecState_140714e90* m_state;
};

extern "C" void* FUN_1406c09e0(void* array, unsigned int index, void* data);
extern "C" float DAT_14371acb8;

struct DataBool_140714e90
{
    void* m_vtbl;
    unsigned char m_flags;
};

struct DataFloat_140714e90
{
    char m_gap00[0x10];
    float m_value;
};

inline unsigned char GetBoolData_140714e90(DataBool_140714e90* data)
{
    if (!data)
        return 0;
    unsigned char bits = data->m_flags;
    bits = (unsigned char)(bits >> 1);
    return (unsigned char)(bits & 1);
}

inline void* GetPackageData_140714e90(void* array, unsigned int index, void* package)
{
    return FUN_1406c09e0(array, index, package);
}

struct Procedure_140714e90
{
    void* m_vtbl;
    char m_data[0x30];

    void FUN_140714e90(Context_140714e90* arContext);
};

extern "C" void* FUN_1406c0780(Procedure_140714e90* self, Context_140714e90* context, unsigned int index, Location_140714e90** location);

void Procedure_140714e90::FUN_140714e90(Context_140714e90* arContext)
{
    ExecState_140714e90* state = arContext->m_state;
    if (!state->m_location || !state->m_location->IsValid())
    {
        FUN_1406c0780(this, arContext, 0, &state->m_location);
        state->m_flag = GetBoolData_140714e90((DataBool_140714e90*)GetPackageData_140714e90(m_data, 1, arContext->m_owner->m_package));
    }
    float fallback = DAT_14371acb8;
    DataFloat_140714e90* dist = (DataFloat_140714e90*)GetPackageData_140714e90(m_data, 3, arContext->m_owner->m_package);
    state->m_wanderDistance = dist ? dist->m_value : fallback;
}
}   // namespace f4m_140714e90

// @f4 0x140714f60
namespace f4m_140714f60 {
class BGSProcedureWander; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureWander, IProcedure>       ProcedureWanderCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03240;
extern "C" uint64_t      DAT_145a05b40;
extern "C" uint32_t      DAT_145a05b48;
extern "C" void          DAT_142bbc6d0();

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

void RegisterProcedureWanderFactory() // src: RTTI
{
    DAT_145a03240.Assign( "Wander" );

    if ( ( DAT_145a05b48 & 1 ) == 0 )
    {
        DAT_145a05b48 |= 1;
        void* self = new ( &DAT_145a05b40 )
            AutoRegisterFactory<ProcedureWanderCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03240.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03240, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05b40 ) AutoRegisterCreator<BGSProcedureWander, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbc6d0 );
    }
}
}   // namespace f4m_140714f60
