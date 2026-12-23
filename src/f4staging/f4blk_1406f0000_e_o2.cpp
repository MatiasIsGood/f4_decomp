// src/f4staging/f4blk_1406f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1406fe100
namespace f4m_1406fe100 {
class BGSProcedureSay; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureSay, IProcedure>          ProcedureSayCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" const char    DAT_142cb0dcc[];
extern "C" BSFixedString DAT_145a031d8;
extern "C" uint64_t      DAT_145a05840;
extern "C" uint32_t      DAT_145a05848;
extern "C" void          DAT_142bbba00();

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

void RegisterProcedureSayFactory() // src: RTTI
{
    DAT_145a031d8.Assign( DAT_142cb0dcc );

    if ( ( DAT_145a05848 & 1 ) == 0 )
    {
        DAT_145a05848 |= 1;
        void* self = new ( &DAT_145a05840 )
            AutoRegisterFactory<ProcedureSayCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a031d8.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a031d8, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05840 ) AutoRegisterCreator<BGSProcedureSay, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbba00 );
    }
}
}   // namespace f4m_1406fe100

// @f4 0x1406fe230
namespace f4m_1406fe230 {
// The destructor of IProcedureTreeExecState: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

IProcedureTreeExecState::~IProcedureTreeExecState()
{
}
}   // namespace f4m_1406fe230

// @f4 0x1406fe250
namespace f4m_1406fe250 {
// src: RTTI .?AVBGSProcedureSayExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSayExecState {
public:
    virtual void FUN_1406fe250();  // vtable slot 2
    virtual void FUN_1406fe2d0();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureSayExecState::FUN_1406fe250()
{
}
}   // namespace f4m_1406fe250

// @f4 0x1406fe260
namespace f4m_1406fe260 {
struct BoolSource {
    void* unk00;
    uint8_t value;
};

struct ByteBufferWriter {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

void FUN_140d0a110(ByteBufferWriter* buffer, uint32_t newSize);

void FUN_1406fe260(BoolSource* source, ByteBufferWriter* buffer)
{
    uint32_t newPosition = buffer->position + 1;
    uint8_t value = source->value;
    if (newPosition > buffer->size)
        FUN_140d0a110(buffer, newPosition);
    buffer->data[buffer->position] = value;
    buffer->position = newPosition;
}
}   // namespace f4m_1406fe260

// @f4 0x1406fe2b0
namespace f4m_1406fe2b0 {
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

void FUN_1406fe2b0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace f4m_1406fe2b0

// @f4 0x1406fe2d0
namespace f4m_1406fe2d0 {
// src: RTTI .?AVBGSProcedureSayExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSayExecState {
public:
    virtual void FUN_1406fe250();  // vtable slot 2
    virtual void FUN_1406fe2d0();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureSayExecState::FUN_1406fe2d0()
{
}
}   // namespace f4m_1406fe2d0

// @f4 0x1406fe2e0
namespace f4m_1406fe2e0 {
void* FUN_1406fe2e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406fe2e0

// @f4 0x1406fe2f0
namespace f4m_1406fe2f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406fe2f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406fe2f0

// @f4 0x1406fe320
namespace f4m_1406fe320 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406fe320(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406fe320

// @f4 0x1406fe340
namespace f4m_1406fe340 {
struct BSFixedString_1406fe340 {
    const char* data;
};

struct _Obj_1406fe340 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406fe340 {
    void** vtbl;
    _Obj_1406fe340* GetObj() {
        typedef _Obj_1406fe340* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406fe340 {
    const char* key;
    _Val_1406fe340* val;
    _Entry_1406fe340* next;
};

extern "C" {
    extern BSFixedString_1406fe340 DAT_145a031d8;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406fe340 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406fe340* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406fe340* entries;

    _Entry_1406fe340* Find(uint32_t h, const BSFixedString_1406fe340& key) {
        _Entry_1406fe340* res = 0;
        if (entries) {
            _Entry_1406fe340* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406fe340* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406fe340() {
    _Table_1406fe340* tbl = FUN_140012080();
    const BSFixedString_1406fe340& k = DAT_145a031d8;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406fe340* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406fe340* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406fe340

// @f4 0x1406fe400
namespace f4m_1406fe400 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406fe400(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fe400

// @f4 0x1406fe480
namespace f4m_1406fe480 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406fe480(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fe480

// @f4 0x1406fe530
namespace f4m_1406fe530 {
// Global manager object passed to the handler below.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* arg);

// Forwards the argument to the global manager's handler and reports success.
bool FUN_1406fe530(void* unused, void* arg)
{
    FUN_140004050(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_1406fe530

// @f4 0x1406fe550
namespace f4m_1406fe550 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406fe550(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406fe550

// @f4 0x1406fe5a0
namespace f4m_1406fe5a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406fe5a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406fe5a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406fe5a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1406fe5a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1406fe5a0(void* context, Entry1406fe5a0** item)
{
    EntryManager1406fe5a0* manager = DAT_1438ccfd0;
    Entry1406fe5a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406fe5a0

// @f4 0x1406fe5f0
namespace f4m_1406fe5f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406fe5f0(ManagedObject* const& object)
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
}   // namespace f4m_1406fe5f0

// @f4 0x1406fe670
namespace f4m_1406fe670 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406fe670(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fe670

// @f4 0x1406fe6b0
namespace f4m_1406fe6b0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406fe6b0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406fe6b0

// @f4 0x1406fe6f0
namespace f4m_1406fe6f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406fe6f0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fe6f0

// @f4 0x1406fe720
namespace f4m_1406fe720 {
class BGSProcedureSay;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSay, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406fe720

// @f4 0x1406fe770
namespace f4m_1406fe770 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf8940;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406fe770(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf8940;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406fe770

// @f4 0x1406fe7c0
namespace f4m_1406fe7c0 {
struct ProcedureCondition;
struct ProcedureParameter;

struct ConditionList
{
    ProcedureCondition* entries;
    uint32_t count;

    ConditionList();
};

struct ConditionLock
{
    uint32_t state;
    uint32_t ownerThread;

    ConditionLock();
};

void FUN_141b10fd0(ConditionList* conditions);
void FUN_141b10d00(ConditionLock* lock);

inline ConditionList::ConditionList()
{
    FUN_141b10fd0(this);
}

inline ConditionLock::ConditionLock()
{
    FUN_141b10d00(this);
}

struct ProcedureConditions
{
    ConditionList list;
    ConditionLock lock;
    bool enabled;

    ProcedureConditions() : enabled(false) {}
};

class BGSProcedureBase
{
public:
    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t parameterCount;
    ProcedureParameter* parameters;

    BGSProcedureBase() : parameterCount(0), parameters(0) {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSayParamTypes[];

template <class Base, const BGSProcedureParamInfo* ParameterTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* FUN_1406fe7c0();
};

template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::FUN_1406fe7c0()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace f4m_1406fe7c0

// @f4 0x1406fe820
namespace f4m_1406fe820 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSay)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSay : public BGSProcedureBase
{
public:
    BGSProcedureSay();
};

BGSProcedureSay::BGSProcedureSay()
{
}
}   // namespace f4m_1406fe820

// @f4 0x1406fe8c0
namespace f4m_1406fe8c0 {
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
void* FUN_1406fe8c0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406fe8c0

// @f4 0x1406fe910
namespace f4m_1406fe910 {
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
void* FUN_1406fe910(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406fe910

// @f4 0x1406fe960
namespace f4m_1406fe960 {
// FUN_1406fe960: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* FUN_1406fe960(unsigned int a_flags);

    void FUN_140010cf0();
};

CombatValueNode* CombatValueNode::FUN_1406fe960(unsigned int a_flags)
{
    FUN_140010cf0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1406fe960

// @f4 0x1406fe9c0
namespace f4m_1406fe9c0 {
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
//   BSTDerivedCreator<BGSProcedureSay, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSay_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406fe9c0

// @f4 0x1406fea10
namespace f4m_1406fea10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureSay, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSay
{
public:
	virtual ~BGSProcedureSay() { FUN_140010cf0(this); }

	void* FUN_1406fea10(unsigned int flags);
};

void* BGSProcedureSay::FUN_1406fea10(unsigned int flags)
{
	this->BGSProcedureSay::~BGSProcedureSay();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406fea10

// @f4 0x1406feb10
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406feb10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406feb10(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406feb10
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406feb30
namespace f4m_1406feb30 {
class BGSProcedureSay;

bool FUN_1406feb30(const BGSProcedureSay*)
{
    return true;
}
}   // namespace f4m_1406feb30

// @f4 0x1406feb40
namespace f4m_1406feb40 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_143740a70[];

uint8_t FUN_1406feb40(const void*, uint32_t index)
{
    return DAT_143740a70[index].type;
}
}   // namespace f4m_1406feb40

// @f4 0x1406feb60
namespace f4m_1406feb60 {
// FUN_1406feb60: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_1406feb60 {
    uint64_t unk00;  // 00

    void FUN_140094050();
};

struct Object_1406feb60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_1406feb60* inner;  // 100

    void FUN_1406feb60();
};

void Object_1406feb60::FUN_1406feb60()
{
    inner->FUN_140094050();
}
}   // namespace f4m_1406feb60

// @f4 0x1406feb70
namespace f4m_1406feb70 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_143740a70[];

const char* FUN_1406feb70(const void*, uint32_t index)
{
    return DAT_143740a70[index].name;
}
}   // namespace f4m_1406feb70

// @f4 0x1406feb90
namespace f4m_1406feb90 {
extern "C" {
    extern void* DAT_143740a78[];
}

extern "C" void* FUN_1406feb90(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143740a78[index];
}
}   // namespace f4m_1406feb90

// @f4 0x1406febb0
namespace f4m_1406febb0 {
class BGSProcedureBase;

class ProcedureParameter
{
public:
    virtual ~ProcedureParameter();
    virtual uint32_t GetType() const;
};

struct ProcedureParameterInfo
{
    const ProcedureParameter* parameter;
    const char* name;
    const char* description;
};

extern const ProcedureParameterInfo DAT_143740a78[];

uint32_t FUN_1406febb0(const BGSProcedureBase*, uint32_t parameterIndex)
{
    return DAT_143740a78[parameterIndex].parameter->GetType();
}
}   // namespace f4m_1406febb0

// @f4 0x1406febd0
namespace f4m_1406febd0 {
class BSFixedString;
extern BSFixedString DAT_145a031d8;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSayParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes> {
public:
    virtual const BSFixedString& FUN_1406febd0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::FUN_1406febd0() const
{
    return DAT_145a031d8;
}
}   // namespace f4m_1406febd0

// @f4 0x1406febe0
namespace f4m_1406febe0 {
// src: reasoned name

extern unsigned char DAT_145a031d8[];

void* FUN_1406febe0()
{
    return DAT_145a031d8;
}
}   // namespace f4m_1406febe0

// @f4 0x1406febf0
namespace f4m_1406febf0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406febf0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406febf0

// @f4 0x1406fec10
namespace f4m_1406fec10 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406fec10(void **item);
};

bool HolderStub::FUN_1406fec10(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406fec10

// @f4 0x1406fec50
namespace f4m_1406fec50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406fec50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406fec50

// @f4 0x1406fec60
namespace f4m_1406fec60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406fec60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fec60

// @f4 0x1406fecb0
namespace f4m_1406fecb0 {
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
bool FUN_1406fecb0(void* unused, Record** recordSlot)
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
}   // namespace f4m_1406fecb0

// @f4 0x1406fed00
namespace f4m_1406fed00 {
// src: RTTI .?AVBGSProcedureSit@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSit {
public:
    virtual uint32_t FUN_1406fed00();  // vtable slot 17
    virtual bool FUN_1406fed10();  // vtable slot 21
    virtual bool FUN_1406ff450();  // vtable slot 23
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureSit::FUN_1406fed00()
{
    return 1;
}
}   // namespace f4m_1406fed00

// @f4 0x1406fed10
namespace f4m_1406fed10 {
class BGSProcedureSit;

bool FUN_1406fed10(const BGSProcedureSit*)
{
    return true;
}
}   // namespace f4m_1406fed10

// @f4 0x1406fed20
namespace f4m_1406fed20 {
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

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406fed20(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406fed20()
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
}   // namespace f4m_1406fed20

// @f4 0x1406fedc0
namespace f4m_1406fedc0 {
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

bool FUN_1406fedc0(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == DAT_145a031f8;
}
}   // namespace f4m_1406fedc0
