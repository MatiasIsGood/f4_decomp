// src/f4staging/f4blk_1406e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1406e1020
namespace f4m_1406e1020 {
class BGSProcedureForceGreet; // src: RTTI
class IProcedure;             // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>   ProcedureForceGreetCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03148;
extern "C" uint64_t      DAT_145a05440;
extern "C" uint32_t      DAT_145a05448;
extern "C" void          DAT_142bba7c0();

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

void RegisterProcedureForceGreetFactory() // src: RTTI
{
    DAT_145a03148.Assign( "ForceGreet" );

    if ( ( DAT_145a05448 & 1 ) == 0 )
    {
        DAT_145a05448 |= 1;
        void* self = new ( &DAT_145a05440 )
            AutoRegisterFactory<ProcedureForceGreetCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03148.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03148, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05440 )
            AutoRegisterCreator<BGSProcedureForceGreet, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bba7c0 );
    }
}
}   // namespace f4m_1406e1020

// @f4 0x1406e1160
namespace f4m_1406e1160 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e1160(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406e1160

// @f4 0x1406e1190
namespace f4m_1406e1190 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e1190(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406e1190

// @f4 0x1406e11b0
namespace f4m_1406e11b0 {
struct BSFixedString_1406e11b0 {
    const char* data;
};

struct _Obj_1406e11b0 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e11b0 {
    void** vtbl;
    _Obj_1406e11b0* GetObj() {
        typedef _Obj_1406e11b0* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e11b0 {
    const char* key;
    _Val_1406e11b0* val;
    _Entry_1406e11b0* next;
};

extern "C" {
    extern BSFixedString_1406e11b0 DAT_145a03148;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e11b0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e11b0* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e11b0* entries;

    _Entry_1406e11b0* Find(uint32_t h, const BSFixedString_1406e11b0& key) {
        _Entry_1406e11b0* res = 0;
        if (entries) {
            _Entry_1406e11b0* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406e11b0* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e11b0() {
    _Table_1406e11b0* tbl = FUN_140012080();
    const BSFixedString_1406e11b0& k = DAT_145a03148;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406e11b0* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e11b0* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e11b0

// @f4 0x1406e1270
namespace f4m_1406e1270 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e1270(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e1270

// @f4 0x1406e12f0
namespace f4m_1406e12f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e12f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e12f0

// @f4 0x1406e13a0
namespace f4m_1406e13a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406e13a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e13a0

// @f4 0x1406e13c0
namespace f4m_1406e13c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406e13c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e13c0

// @f4 0x1406e1410
namespace f4m_1406e1410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e1410(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e1410

// @f4 0x1406e1460
namespace f4m_1406e1460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e1460(ManagedObject* const& object)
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
}   // namespace f4m_1406e1460

// @f4 0x1406e14e0
namespace f4m_1406e14e0 {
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
int FUN_1406e14e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e14e0

// @f4 0x1406e1520
namespace f4m_1406e1520 {
void FUN_1400115b0(void* apArg1);

int FUN_1406e1520(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406e1520

// @f4 0x1406e1560
namespace f4m_1406e1560 {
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
int FUN_1406e1560(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e1560

// @f4 0x1406e15a0
namespace f4m_1406e15a0 {
class BGSProcedureForceGreet;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureForceGreet, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e15a0

// @f4 0x1406e15f0
namespace f4m_1406e15f0 {
class BSFixedString;
class IProcedure;
class BGSProcedureForceGreet;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    struct FactoryMap
    {
        void FUN_140012820(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140012080();
    void* dispatch;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::FUN_140012080()->factories.FUN_140012820(key, factory);
    }

    AutoRegisterFactory* FUN_1406e15f0(const BSFixedString& key);
};

typedef AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > ForceGreetFactory;

template <>
ForceGreetFactory* ForceGreetFactory::FUN_1406e15f0(const BSFixedString& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_1406e15f0

// @f4 0x1406e1640
namespace f4m_1406e1640 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e1640 {
    ParamArray_1406e1640()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406e1640();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e1640 {
    ParamList_1406e1640() { flag = false; }

    ParamArray_1406e1640 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e1640  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e1640

// @f4 0x1406e16a0
namespace f4m_1406e16a0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureForceGreet)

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
class BGSProcedureForceGreet : public BGSProcedureBase
{
public:
    BGSProcedureForceGreet();
};

BGSProcedureForceGreet::BGSProcedureForceGreet()
{
}
}   // namespace f4m_1406e16a0

// @f4 0x1406e1740
namespace f4m_1406e1740 {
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
//   AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureForceGreet_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e1740

// @f4 0x1406e1790
namespace f4m_1406e1790 {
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
void* FUN_1406e1790(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e1790

// @f4 0x1406e17e0
namespace f4m_1406e17e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e17e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1406e17e0

// @f4 0x1406e1840
namespace f4m_1406e1840 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureForceGreet_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406e1840

// @f4 0x1406e1890
namespace f4m_1406e1890 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureForceGreet, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureForceGreet
{
public:
	virtual ~BGSProcedureForceGreet() { FUN_140010cf0(this); }

	void* FUN_1406e1890(unsigned int flags);
};

void* BGSProcedureForceGreet::FUN_1406e1890(unsigned int flags)
{
	this->BGSProcedureForceGreet::~BGSProcedureForceGreet();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e1890

// @f4 0x1406e1990
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e1990 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e1990(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e1990
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e19b0
namespace f4m_1406e19b0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373e330[];

uint8_t FUN_1406e19b0(const void*, uint32_t index)
{
    return DAT_14373e330[index].type;
}
}   // namespace f4m_1406e19b0

// @f4 0x1406e19d0
namespace f4m_1406e19d0 {
// src: RTTI .?AVBGSProcedureForceGreet@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureForceGreet {
public:
    virtual uint32_t FUN_1406e0d20();  // vtable slot 17
    virtual bool FUN_1406e19d0();  // vtable slot 26
};

// Always answers true for this class.
bool BGSProcedureForceGreet::FUN_1406e19d0()
{
    return true;
}
}   // namespace f4m_1406e19d0

// @f4 0x1406e19e0
namespace f4m_1406e19e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1406e19e0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1406e19e0

// @f4 0x1406e19f0
namespace f4m_1406e19f0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373e330[];

const char* FUN_1406e19f0(const void*, uint32_t index)
{
    return DAT_14373e330[index].name;
}
}   // namespace f4m_1406e19f0

// @f4 0x1406e1a10
namespace f4m_1406e1a10 {
extern "C" {
    extern void* DAT_14373e338[];
}

extern "C" void* FUN_1406e1a10(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373e338[index];
}
}   // namespace f4m_1406e1a10

// @f4 0x1406e1a30
namespace f4m_1406e1a30 {
// FUN_1406e1a30: calls virtual function 1 of the object in entry a_index of the table DAT_14373e338.
// src: reasoned (name unknown)
class Inner_1406e1a30 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e1a30 {
    Inner_1406e1a30* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e1a30 DAT_14373e338[];

struct Object_1406e1a30 {
    uint64_t unk00;  // 00

    void FUN_1406e1a30(uint32_t a_index);
};

void Object_1406e1a30::FUN_1406e1a30(uint32_t a_index)
{
    DAT_14373e338[a_index].object->Unk01();
}
}   // namespace f4m_1406e1a30

// @f4 0x1406e1a50
namespace f4m_1406e1a50 {
class BSFixedString;
extern BSFixedString DAT_145a03148;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e1a50() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::FUN_1406e1a50() const
{
    return DAT_145a03148;
}
}   // namespace f4m_1406e1a50

// @f4 0x1406e1a60
namespace f4m_1406e1a60 {
// src: reasoned name

extern unsigned char DAT_145a03148[];

void* FUN_1406e1a60()
{
    return DAT_145a03148;
}
}   // namespace f4m_1406e1a60

// @f4 0x1406e1a70
namespace f4m_1406e1a70 {
// An object with a byte field at 0x5a; the words below it are not read here.
struct FlagSetter
{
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
    uint16_t unk58;
    uint8_t value;   // 0x5a
};

// Stores a byte into the object's field at 0x5a.
void FUN_1406e1a70(FlagSetter* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406e1a70

// @f4 0x1406e1a80
namespace f4m_1406e1a80 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406e1a80(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406e1a80

// @f4 0x1406e1aa0
namespace f4m_1406e1aa0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406e1aa0(void **item);
};

bool HolderStub::FUN_1406e1aa0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406e1aa0

// @f4 0x1406e1ae0
namespace f4m_1406e1ae0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406e1ae0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e1ae0

// @f4 0x1406e1af0
namespace f4m_1406e1af0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e1af0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e1af0

// @f4 0x1406e1b40
namespace f4m_1406e1b40 {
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
bool FUN_1406e1b40(void* unused, Record** recordSlot)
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
}   // namespace f4m_1406e1b40

// @f4 0x1406e1b90
namespace f4m_1406e1b90 {
// src: RTTI .?AVBGSProcedureGuard@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuard {
public:
    virtual uint32_t FUN_1406e1b90();  // vtable slot 17
    virtual bool FUN_1406e3c20();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureGuard::FUN_1406e1b90()
{
    return 5;
}
}   // namespace f4m_1406e1b90

// @f4 0x1406e1ba0
namespace f4m_1406e1ba0 {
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

extern BSFixedString_1406e8500 DAT_145a03160;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406e1ba0(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406e1ba0()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a03160, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e1ba0

// @f4 0x1406e1c40
namespace f4m_1406e1c40 {
extern "C" {
void* FUN_1406c0780(const void*, void*, uint32_t, void**);
void* FUN_1406c09e0(const void*, uint32_t, void*);
void FUN_140717100(void*);
}

struct WorldLoc {
    void** vtbl;
    WorldLoc* Clone() {
        typedef WorldLoc* (*Fn)(WorldLoc*);
        return ((Fn)vtbl[1])(this);
    }
    float GetRadius() {
        typedef float (*Fn)(WorldLoc*);
        return ((Fn)vtbl[0x50 / 8])(this);
    }
    bool IsValid() {
        typedef bool (*Fn)(WorldLoc*);
        return ((Fn)vtbl[0x98 / 8])(this);
    }
    void SetRadius(float r) {
        typedef void (*Fn)(WorldLoc*, float);
        ((Fn)vtbl[0xb0 / 8])(this, r);
    }
};

struct FloatParam {
    uint8_t pad0[0x10];
    float value;
};

struct ProcData {
    uint64_t pad0;
    WorldLoc* loc8;
    WorldLoc* loc10;
    WorldLoc* loc18;
    WorldLoc* loc20;
};

struct CtxInner {
    uint8_t pad0[0x10];
    void* pkgData;
};

struct ProcessCtx {
    CtxInner* inner;
    ProcData* data;
    void* GetPkg() const { return inner->pkgData; }
};

struct ProcBase {
    uint64_t pad0;
    uint64_t arr8;
};

extern "C" void FUN_1406e1c40(const ProcBase* self, ProcessCtx* ctx) {
    ProcData* data = ctx->data;
    if (data->loc10 && data->loc10->IsValid()) {
        return;
    }

    FUN_1406c0780(self, ctx, 0, (void**)&data->loc10);
    if (data->loc10) {
        WorldLoc* loc1 = data->loc10->Clone();
        WorldLoc* loc2 = data->loc10->Clone();
        float r1 = data->loc10->GetRadius();

        FloatParam* fp2 = (FloatParam*)FUN_1406c09e0(&self->arr8, 2, ctx->GetPkg());
        if (fp2) {
            r1 = fp2->value;
        }
        FloatParam* fp3 = (FloatParam*)FUN_1406c09e0(&self->arr8, 3, ctx->GetPkg());
        float r2 = fp3 ? fp3->value : 0.0f;

        loc1->SetRadius(r1);
        loc2->SetRadius(r2);
        data->loc8 = loc1;
        data->loc18 = loc2;

        FUN_1406c0780(self, ctx, 4, (void**)&data->loc20);
        if (!data->loc20) {
            data->loc20 = data->loc10;
        }
    } else {
        FUN_140717100(ctx);
    }
}
}   // namespace f4m_1406e1c40

// @f4 0x1406e1da0
namespace f4m_1406e1da0 {
extern "C" int DAT_145aa4258;
extern "C" void FUN_1406e1fd0(void* self, void* arg);

struct VTable_1406e1da0 {
    uint64_t unk_field_1[9];
    void (*func48)(void*, void*);
    uint64_t unk_field_2[9];
    bool (*func98)(void*);
};

struct Obj_1406e1da0 {
    VTable_1406e1da0* vtable;
};

struct Inner_1406e1da0 {
    uint64_t unk_field_3[2];
    Obj_1406e1da0* obj10;
};

struct Arg_1406e1da0 {
    uint64_t unk_field_4;
    Inner_1406e1da0* inner08;
};

struct ArgVTable_1406e1da0 {
    uint64_t unk_field_5[5];
    uint32_t unk_field_6;
    uint32_t field2c;
};

struct ArgObj_1406e1da0 {
    ArgVTable_1406e1da0* vtable;
};

extern "C" void FUN_1406e1da0(Obj_1406e1da0* self, ArgObj_1406e1da0* arg)
{
    if (DAT_145aa4258 != 0) {
        return;
    }

    Arg_1406e1da0* a = reinterpret_cast<Arg_1406e1da0*>(arg);
    Inner_1406e1da0* inner = a->inner08;
    Obj_1406e1da0* obj = inner->obj10;

    bool flag = false;
    if (obj != nullptr) {
        flag = obj->vtable->func98(obj);
    }

    if (!flag) {
        self->vtable->func48(self, arg);
        obj = inner->obj10;
        if (obj == nullptr) {
            return;
        }
        if (!obj->vtable->func98(obj)) {
            return;
        }
    }

    if (arg->vtable->field2c > 1) {
        return;
    }

    FUN_1406e1fd0(self, arg);
}
}   // namespace f4m_1406e1da0

// @f4 0x1406e1e30
namespace f4m_1406e1e30 {
class Checkable
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual bool unknown098();
};

struct Node
{
    uint8_t unknown000[0x10];
    Checkable* unknown010;
};

struct Source
{
    uint8_t unknown000[8];
    Node* unknown008;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048(Source* source);
};

bool FUN_1406e2c20(Node* node, Source* source, void* data);

bool FUN_1406e1e30(Object* object, Source* source, void* data)
{
    Node* node = source->unknown008;
    Checkable* checkable = node->unknown010;
    if (!checkable || !checkable->unknown098())
        object->unknown048(source);
    return FUN_1406e2c20(node, source, data);
}
}   // namespace f4m_1406e1e30

// @f4 0x1406e1ea0
namespace f4m_1406e1ea0 {
class BGSProcedureGuard; // src: RTTI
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
typedef BSTDerivedCreator<BGSProcedureGuard, IProcedure>        ProcedureGuardCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03150;
extern "C" uint64_t      DAT_145a054a0;
extern "C" uint32_t      DAT_145a054a8;
extern "C" void          DAT_142bba980();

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

void RegisterProcedureGuardFactory() // src: RTTI
{
    DAT_145a03150.Assign( "Guard" );

    if ( ( DAT_145a054a8 & 1 ) == 0 )
    {
        DAT_145a054a8 |= 1;
        void* self = new ( &DAT_145a054a0 )
            AutoRegisterFactory<ProcedureGuardCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03150.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03150, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a054a0 ) AutoRegisterCreator<BGSProcedureGuard, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bba980 );
    }
}
}   // namespace f4m_1406e1ea0

// @f4 0x1406e1fd0
namespace f4m_1406e1fd0 {
void* FUN_1406c09e0(void** object, int index, void* value);
void FUN_1406e2450(void* object, void* source);

struct Node
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x10];
    void* unknown028;
};

void FUN_1406e1fd0(void** object, Node** source)
{
    Node* first = *source;
    Node* second = source[1];
    void* value = first->unknown010;
    void* result = FUN_1406c09e0(object + 1, 1, value);
    if (result != nullptr)
        result = ((Node*)result)->unknown010;
    second->unknown028 = result;
    FUN_1406e2450(second, source);
}
}   // namespace f4m_1406e1fd0
