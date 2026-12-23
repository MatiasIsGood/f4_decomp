// src/f4staging/f4blk_1406b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>

// @f4 0x1406b2020
namespace f4m_1406b2020 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406b1df0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406b2020(void* object, uint32_t flags)
{
    FUN_1406b1df0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b2020

// @f4 0x1406b2080
namespace f4m_1406b2080 {
// src: PC_PDB_2019 0x1406b2080

// The interface every piece of package data implements.
class IPackageData
{
public:
	virtual ~IPackageData();
	virtual bool Compare(const IPackageData* apCompare) const;
};

// A resolved package target: what the package acts on.
class PackageTarget
{
public:
	bool Compare(PackageTarget* apTarget);
};

// The AI side a package data is built for.
class IAITarget : public IPackageData
{
public:
	virtual ~IAITarget();

	void* m_pOwner;   // 0x08
};

// The name of the package-data type this selector stores.
extern const BSFixedString kPackageDataRef2TypeName;

// Package data that carries an interned name; the low two bits of the name are flags.
template <class T>
class BGSNamedPackageData : public T
{
public:
	uintptr_t m_name;   // 0x10
};

// Package data holding a pointer to a package target.
template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<Base>
{
public:
	virtual bool Compare(const IPackageData* apCompare) const;

	Target* m_pPointer;   // 0x18
};

// How this selector's own storage is laid out: its name, then the target pointer.
struct PointerDataStorage
{
	void* m_pVtable;            // 0x00
	uintptr_t m_name;           // 0x08
	PackageTarget* m_pPointer;  // 0x10
};

// Tells whether this package data differs from apCompare: another name, or another target.
template <class Base, class Target, const BSFixedString& TypeName>
bool BGSPackageDataPointerTemplate<Base, Target, TypeName>::Compare(const IPackageData* apCompare) const
{
	const PointerDataStorage* pSelf = (const PointerDataStorage*)this;
	const BGSNamedPackageData<Base>* pNamed = dynamic_cast<const BGSNamedPackageData<Base>*>(apCompare);
	bool bDiffers = pNamed == 0 || ((pNamed->m_name ^ pSelf->m_name) & ~(uintptr_t)3) != 0;
	if (bDiffers << 1)
		return bDiffers;

	const BGSPackageDataPointerTemplate* pOther = dynamic_cast<const BGSPackageDataPointerTemplate*>(apCompare);
	if (pOther == 0 || pSelf->m_pPointer->Compare(pOther->m_pPointer))
		return true;
	return false;
}

template class BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>;
}   // namespace f4m_1406b2080

// @f4 0x1406b2120
namespace f4m_1406b2120 {
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void FUN_1407293e0(void* self);
extern "C" void FUN_141b0f450(void* lock, void* a);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool b, bool c);
extern "C" uint8_t* FUN_140729200(uint8_t* self);
extern "C" void FUN_1407297d0(void* self, void* src);
extern "C" void* DAT_143736360;
extern "C" void* DAT_143734e60;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1406b2120 {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void FUN_1406b2120(Cls_1406b2120* self, void* obj)
{
    void* casted = FUN_142936c62(obj, nullptr, &DAT_143734e60, &DAT_143736360, 0);
    if (casted == nullptr) {
        return;
    }
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(casted) + 0x18);
    if (rsi == nullptr) {
        return;
    }
    void* rdi = self->unk10;
    if (rdi != nullptr) {
        FUN_1407293e0(rdi);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, false, false);
    void* rbx = nullptr;
    if (mem != nullptr) {
        rbx = FUN_140729200(static_cast<uint8_t*>(mem));
    }
    self->unk10 = rbx;
    FUN_1407297d0(rbx, rsi);
}
}   // namespace f4m_1406b2120

// @f4 0x1406b2220
namespace f4m_1406b2220 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSPackageDataRef@@6B@
extern const void* const DAT_142cef2d8[];
// src: RTTI vtable ??_7BGSPackageDataRef@@6BIPackageData@@@
extern const void* const DAT_142cef348[];

// BGSPackageDataRef (src: RTTI), 0x20 bytes
struct BGSPackageDataRef {
    const void* const* vtable;
    const void* const* vtableIPackageData;
    char unknown10[0x10];
};

// base class constructor
void FUN_1406b1ce0(BGSPackageDataRef* object);

// src: RTTI (allocates and constructs a BGSPackageDataRef)
void* CreateBGSPackageDataRef()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    BGSPackageDataRef* object = static_cast<BGSPackageDataRef*>(FUN_141b0efd0(DAT_1438cc980, sizeof(BGSPackageDataRef), 0, false));
    if (object) {
        FUN_1406b1ce0(object);
        object->vtable = DAT_142cef2d8;
        object->vtableIPackageData = DAT_142cef348;
        return &object->vtableIPackageData;
    }
    return 0;
}
}   // namespace f4m_1406b2220

// @f4 0x1406b2290
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406b2290 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406b2290(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406b2290
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b22b0
namespace f4m_1406b22b0 {
struct Part;
void FUN_140729a00(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_1406b22b0();
};

// Hands the part on when there is one.
void Owner::FUN_1406b22b0()
{
    if (part)
        FUN_140729a00(part);
}
}   // namespace f4m_1406b22b0

// @f4 0x1406b22c0
namespace f4m_1406b22c0 {
extern "C" {
    void FUN_1406adc00(void* param);
}

struct TargetObject {
    const void* vtable;
};

void FUN_1406b22c0(void* param_rcx, void* param_rdx) {
    FUN_1406adc00(param_rcx);

    void* rbx = param_rcx;
    void* rdi = param_rdx;

    void* vtable_ptr_addr = (uint8_t*)rbx - 8;
    void* vtable_ptr = *(void**)vtable_ptr_addr;

    typedef void (*VirtualFuncPtr)(void*, void*);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(*(void**)((uintptr_t)vtable_ptr + 0x60));

    func(vtable_ptr_addr, rdi);
}
}   // namespace f4m_1406b22c0

// @f4 0x1406b2320
namespace f4m_1406b2320 {
class BSFixedString;
extern const BSFixedString DAT_145a03020;

class IAITarget;
class PackageTarget;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IAITarget, PackageTarget, DAT_145a03020> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IAITarget, PackageTarget, DAT_145a03020>::GetTypeName() const
{
    return DAT_145a03020;
}
}   // namespace f4m_1406b2320

// @f4 0x1406b2330
namespace f4m_1406b2330 {
// Returns the pointer stored first in the given object.
// src: reasoned name from the field read
void* FUN_1406b2330(void** object)
{
    return *object;
}
}   // namespace f4m_1406b2330

// @f4 0x1406b2340
namespace f4m_1406b2340 {
// Always true (a trivial override).
bool FUN_1406b2340()
{
    return true;
}
}   // namespace f4m_1406b2340

// @f4 0x1406b2350
namespace f4m_1406b2350 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406b2350(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406b2350

// @f4 0x1406b2370
namespace f4m_1406b2370 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406b2370(void **item);
};

bool HolderStub::FUN_1406b2370(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406b2370

// @f4 0x1406b23b0
namespace f4m_1406b23b0 {
extern "C" void* DAT_1437365a0;
extern "C" void* DAT_143734e60;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flag);
extern "C" void FUN_1405a10a0(void* dst, void* src);

extern "C" void FUN_1406b23b0(void* self, void* obj)
{
    void* result = FUN_142936c62(obj, nullptr, &DAT_143734e60, &DAT_1437365a0, 0);
    if (result != nullptr) {
        FUN_1405a10a0(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(result) + 0x10);
    }
}
}   // namespace f4m_1406b23b0

// @f4 0x1406b2400
namespace f4m_1406b2400 {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    bool Compare(const BGSTopicSubtypeUnion* apCompare) const;

    void* pData;
};

// src: PC_PDB_2019 (BGSPackageDataTopic: Data at 0x10, 24 bytes)
class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    BGSTopicSubtypeUnion Data;
};

// Whether the other package data differs from this one (in name, type or topic).
// src: PC_PDB_2019 0x1406b2400
bool BGSPackageDataTopic::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataTopic* pOther = dynamic_cast<const BGSPackageDataTopic*>(apCompare);
        bDiffers = pOther == 0;
        if (pOther)
            bDiffers = Data.Compare(&pOther->Data);
    }
    return bDiffers;
}
}   // namespace f4m_1406b2400

// @f4 0x1406b24b0
namespace f4m_1406b24b0 {
// Looks up the topic's package data.  src: traced callee
extern "C" void* FUN_1405a0f30(void* pField);

// The topic package data object.  src: RTTI (BGSPackageDataTopic)
struct BGSPackageDataTopic {
    uint8_t m_pad00[0x10];
    int32_t m_iField10;   // +0x10
    int32_t m_iField14;   // +0x14
};

// Tells whether the topic is valid.  src: RTTI (BGSPackageDataTopic,
// virtual function slot 5)
//
// The goto form makes cl lay out the false block before the shared true
// block, which is the game's order.
bool FUN_1406b24b0(BGSPackageDataTopic* self)
{
    int32_t* pField = &self->m_iField10;

    if (FUN_1405a0f30(pField))
        goto true_;
    if (pField[0] != 1)
        goto false_;
    if (pField[1] < 0x7d)
        goto true_;

false_:
    return false;
true_:
    return true;
}
}   // namespace f4m_1406b24b0

// @f4 0x1406b24f0
namespace f4m_1406b24f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1405a0e70(void*);

void FUN_1406b24f0(Object* apArg1)
{
    FUN_1405a0e70(&apArg1->m10);
}
}   // namespace f4m_1406b24f0

// @f4 0x1406b2500
namespace f4m_1406b2500 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1405a1010(void*);

void FUN_1406b2500(Object* apArg1)
{
    FUN_1405a1010(&apArg1->m10);
}
}   // namespace f4m_1406b2500

// @f4 0x1406b2510
namespace f4m_1406b2510 {
uint64_t FUN_1406adce0();
uint64_t FUN_1401316e0(uint64_t);
uint64_t FUN_1405a1020(uint64_t, uint64_t);
uint64_t FUN_140131730(uint64_t);
uint64_t FUN_1401317f0(uint64_t, uint64_t, uint32_t);
uint64_t FUN_1405a0f50(uint64_t, uint32_t);

uint64_t FUN_1406b2510(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_1406adce0();
    const uint64_t callResult2 = FUN_1401316e0(arg2);
    if (!(static_cast<uint32_t>(callResult2) != 0x43495054)) {
        outputValue1 = 0;
        const uint64_t callResult3 = FUN_1401317f0(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4);
        const uint64_t callResult4 = FUN_140131730(arg2);
        const uint32_t value6 = outputValue1;
        const uint64_t callResult5 = FUN_1405a0f50(arg1 + 0x10, value6);
        return callResult5;
    }
    if (!(static_cast<uint32_t>(callResult2) != 0x4f544450)) {
        const uint64_t callResult3 = FUN_1405a1020(arg1 + 0x10, arg2);
        const uint64_t callResult4 = FUN_140131730(arg2);
        return callResult4;
    }
    return callResult2;
}
}   // namespace f4m_1406b2510

// @f4 0x1406b25a0
namespace f4m_1406b25a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1405a0f80(void*);

void FUN_1406b25a0(Object* apArg1)
{
    FUN_1405a0f80(&apArg1->m10);
}
}   // namespace f4m_1406b25a0

// @f4 0x1406b25b0
namespace f4m_1406b25b0 {
class BGSPackageDataTopic; // src: RTTI
class IPackageData;        // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct PackageDataFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_1406aa990(
    PackageDataFactoryTable* table,
    void*                    entries,
    uint32_t                 hash,
    const BSFixedString*     key,
    void* const*             value,
    bool*                    existingOut );
extern "C" void FUN_1406ae060( PackageDataFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct PackageDataFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t                headerWord00;
    PackageDataFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IPackageData, 256> PackageDataFactoryManager;
typedef BSTDerivedCreator<BGSPackageDataTopic, IPackageData>      PackageDataTopicCreator;

extern "C" PackageDataFactoryManager* FUN_1406a90b0();

extern "C" BSFixedString DAT_145a03030;
extern "C" uint64_t      DAT_145a03038;
extern "C" uint32_t      DAT_145a03040;
extern "C" void          DAT_142bb87e0();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IPackageData>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterPackageDataTopicFactory() // src: RTTI
{
    DAT_145a03030.Assign( "Topic" );

    if ( ( DAT_145a03040 & 1 ) == 0 )
    {
        DAT_145a03040 |= 1;
        void* self = new ( &DAT_145a03038 )
            AutoRegisterFactory<PackageDataTopicCreator, PackageDataFactoryManager>();
        PackageDataFactoryTable* table = &FUN_1406a90b0()->table;
        uint32_t                 crc;
        FUN_141b10830( &crc, DAT_145a03030.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_1406aa990( table, table->entries, hash, &DAT_145a03030, &self, &existing ) )
        {
            FUN_1406ae060( table );
        }
        new ( &DAT_145a03038 ) AutoRegisterCreator<BGSPackageDataTopic, PackageDataFactoryManager>();
        FUN_142936bcc( &DAT_142bb87e0 );
    }
}
}   // namespace f4m_1406b25b0

// @f4 0x1406b27c0
namespace f4m_1406b27c0 {
struct ItemQueueOwner1406b27c0 {
    uint8_t unk000[0x200];
    uint8_t queue[0x10]; // 200
};

extern ItemQueueOwner1406b27c0* DAT_1438ccfd0;

void FUN_140006a20(void* queue, void* item, uint32_t flags);

// Visitor that queues each visited item with a fixed flag value.
struct QueueItemVisitor1406b27c0 {
    bool Visit(void* const* item);

    uint32_t flags; // 00
};

// src: reasoned name (queues one visited item; returns false so the visit continues)
bool QueueItemVisitor1406b27c0::Visit(void* const* item)
{
    if (*item)
        FUN_140006a20(DAT_1438ccfd0->queue, *item, flags);
    return false;
}
}   // namespace f4m_1406b27c0

// @f4 0x1406b2840
namespace f4m_1406b2840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406b2840(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b2840

// @f4 0x1406b28d0
namespace f4m_1406b28d0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406b28d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b28d0

// @f4 0x1406b2920
namespace f4m_1406b2920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406b2920(ManagedObject* const& object)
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
}   // namespace f4m_1406b2920

// @f4 0x1406b29a0
namespace f4m_1406b29a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406b29a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406b29a0

// @f4 0x1406b29c0
namespace f4m_1406b29c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406b29c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406b29c0

// @f4 0x1406b29f0
namespace f4m_1406b29f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4b8;
// vtable of AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4d8;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataTopic(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef4b8;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    *creator = &DAT_142cef4d8;
    return creator;
}
}   // namespace f4m_1406b29f0

// @f4 0x1406b2a40
namespace f4m_1406b2a40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const DAT_142cef4b8;

class BSFixedString;

void* FUN_1406a90b0();
void FUN_1406ae290(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataTopic(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cef4b8;
    const void* self = creator;
    FUN_1406ae290(static_cast<char*>(FUN_1406a90b0()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b2a40

// @f4 0x1406b2aa0
namespace f4m_1406b2aa0 {
extern "C" void FUN_141b41ca0(void* member);
extern "C" void FUN_1405a0e50(void* member);

// The base and derived class virtual tables.  src: RTTI (class key)
extern "C" uint8_t DAT_142cee258[];
extern "C" uint8_t DAT_142cef428[];

// An eight-byte payload that also exposes its address for the null test.  src: reasoned name
union Payload8 {
    uint64_t value;
    char bytes[8];
};

// The package data base: vtable first, then the eight-byte payload.  src: reasoned name
struct PackageDataBase {
    void* vtable;    // 0x00
    Payload8 payload;  // 0x08
    char field10[1]; // 0x10
};

// Initializes the base payload and the derived state.  src: reasoned name
PackageDataBase* PackageDataTopic_Init(PackageDataBase* self)
{
    *(void**)self = DAT_142cee258;
    self->payload.value = 1;

    char* payload = self->payload.bytes;
    if (payload != NULL)
        FUN_141b41ca0(payload);

    *(void**)self = DAT_142cef428;
    FUN_1405a0e50(self->field10);
    return self;
}
}   // namespace f4m_1406b2aa0

// @f4 0x1406b2b20
namespace f4m_1406b2b20 {
extern "C" void FUN_1405a0e60(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142cee258;
extern "C" void* DAT_142cee048;

struct BGSNamedPackageData_1406b2b20 {
    void* vtable;
    uint64_t flags;
    uint64_t unk10;
};

extern "C" void FUN_1406b2b20(BGSNamedPackageData_1406b2b20* self)
{
    FUN_1405a0e60(&self->unk10);
    self->flags &= 0xFFFFFFFFFFFFFFFCULL;
    self->vtable = &DAT_142cee258;
    FUN_141b41e60(&self->flags);
    self->vtable = &DAT_142cee048;
}
}   // namespace f4m_1406b2b20

// @f4 0x1406b2b60
namespace f4m_1406b2b60 {
class IPackageData;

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
//   AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataTopic_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b2b60

// @f4 0x1406b2bb0
namespace f4m_1406b2bb0 {
class IPackageData;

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
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b2bb0

// @f4 0x1406b2c00
namespace f4m_1406b2c00 {
class IPackageData;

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

// src: RTTI (BSTDerivedCreator<BGSPackageDataTopic, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataTopic_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b2c00

// @f4 0x1406b2c50
namespace f4m_1406b2c50 {
extern "C" void FUN_1405a0e60(void* base);
extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_141b0f450(void* manager, void* state);
extern "C" void FUN_141b0f2e0(void* manager, void* object, bool unk);

extern "C" uint8_t DAT_142cee258[];
extern "C" uint8_t DAT_142cee048[];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The package-data object.  src: reasoned name
struct PackageData
{
    void* m_pVtable;      // 0x00
    uint64_t m_uField08;  // 0x08
    uint8_t m_auBase10[0x8];  // 0x10
};

// src: reasoned name — the deleting destructor for the package data.
void* FUN_1406b2c50(PackageData* self, uint32_t flags)
{
    FUN_1405a0e60(self->m_auBase10);

    self->m_uField08 &= ~(uint64_t)3;
    void* string = &self->m_uField08;

    self->m_pVtable = DAT_142cee258;
    FUN_141b41e60(string);

    self->m_pVtable = DAT_142cee048;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1406b2c50

// @f4 0x1406b2cd0
namespace f4m_1406b2cd0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void FUN_141b41ca0(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { FUN_141b41ca0(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSTopicSubtypeUnion;
extern void FUN_1405a0e50(BGSTopicSubtypeUnion*) throw();
class BGSTopicSubtypeUnion {
    int mode;
    union { unsigned generalTopicSubtype; unsigned specificTopicID; };
public:
    BGSTopicSubtypeUnion() { FUN_1405a0e50(this); }
};

class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData> {
public:
    virtual ~BGSPackageDataTopic();
private:
    BGSTopicSubtypeUnion Data;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406b2cd0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Create() const;
}   // namespace f4m_1406b2cd0

// @f4 0x1406b2d60
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406b2d60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406b2d60(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406b2d60
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b2d80
namespace f4m_1406b2d80 {
class BSFixedString;
extern const BSFixedString DAT_145a03030;

class BGSPackageDataTopic {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataTopic::GetTypeName() const
{
    return DAT_145a03030;
}
}   // namespace f4m_1406b2d80

// @f4 0x1406b2d90
namespace f4m_1406b2d90 {
extern void* DAT_145a03030;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03030.
void* FUN_1406b2d90()
{
    return &DAT_145a03030;
}
}   // namespace f4m_1406b2d90

// @f4 0x1406b2da0
namespace f4m_1406b2da0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406b2da0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406b2da0

// @f4 0x1406b2dc0
namespace f4m_1406b2dc0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406b2dc0(void **item);
};

bool HolderStub::FUN_1406b2dc0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406b2dc0

// @f4 0x1406b2e00
namespace f4m_1406b2e00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406b2e00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406b2e00

// @f4 0x1406b2e10
namespace f4m_1406b2e10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406b2e10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b2e10

// @f4 0x1406b2e60
namespace f4m_1406b2e60 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406b2e60(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b2e60

// @f4 0x1406b2eb0
namespace f4m_1406b2eb0 {
struct FixedString { const char* text; };
struct Creator { const void* dispatch; };
struct Entry { FixedString key; Creator* creator; Entry* next; };
struct KeyPolicy {};
template <size_t Count> struct FactoryMap {
    uint32_t allocationFlags, capacity, freeCount, freeHint;
    const Entry* sentinel;
    Entry inlineEntries[Count];
    Entry* entries;
};
template <size_t Count> struct FactoryRegistry {
    const void* dispatch;
    FactoryMap<Count> factories;
};
extern bool DAT_145a03050;
FixedString* FUN_141b41d40(FixedString*, const char*);
void FUN_141b41ed0(FixedString*, const FixedString*);
void FUN_141b41e60(FixedString*);
void FUN_141b10830(uint32_t*, const char*, uint32_t);
int FUN_142936bcc(void (*)());

inline void SetName(FixedString& name, const char* text) {
    FixedString temporary;
    FUN_141b41ed0(&name, FUN_141b41d40(&temporary, text));
    FUN_141b41e60(&temporary);
}
extern FixedString DAT_1458cd050;
extern uint32_t DAT_145a03258;
extern Creator DAT_145a03250;
void DAT_142bb8df0();
extern const void* const DAT_142cf05b0[]; // BGSAIWorldLocationRefRadius
extern const void* const DAT_142cf05d0[]; // BGSAIWorldLocationRefRadius
FactoryRegistry<16>* FUN_140005480();
bool FUN_1406b5a30(FactoryMap<16>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void FUN_1406bf980(FactoryMap<16>*);
extern FixedString DAT_1438cd008;
extern Creator DAT_145a03260;
void DAT_142bb8dd0();
extern const void* const DAT_142cf0618[]; // BGSAIWorldLocationPointRadius
extern const void* const DAT_142cf0638[]; // BGSAIWorldLocationPointRadius
extern FixedString DAT_1438ccff0;
extern Creator DAT_145a03268;
void DAT_142bb8dc0();
extern const void* const DAT_142cf0680[]; // BGSAIWorldLocationInteriorCell
extern const void* const DAT_142cf06a0[]; // BGSAIWorldLocationInteriorCell
extern FixedString DAT_1458cd030;
extern Creator DAT_145a03270;
void DAT_142bb8de0();
extern const void* const DAT_142cf06e8[]; // BGSAIWorldLocationPrimitive
extern const void* const DAT_142cf0708[]; // BGSAIWorldLocationPrimitive
extern Creator* DAT_1458cd040;
extern Creator* DAT_1438ccff8;
extern Creator* DAT_1438ccfe0;
extern Creator* DAT_1438cd010;
void RegisterPackageDataTopicFactory();
extern FixedString DAT_1458cd130;
extern Creator DAT_145a03278;
void DAT_142bb8fa0();
extern const void* const DAT_142cf0778[]; // BGSProcedureTreeProcedure
extern const void* const DAT_142cf0798[]; // BGSProcedureTreeProcedure
FactoryRegistry<32>* FUN_1406bf210();
bool FUN_1406b5d10(FactoryMap<32>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void FUN_1406bfae0(FactoryMap<32>*);
extern FixedString DAT_1458cd138;
extern Creator DAT_145a03280;
void DAT_142bb8fd0();
extern const void* const DAT_142cf07e8[]; // BGSProcedureTreeSequence
extern const void* const DAT_142cf0808[]; // BGSProcedureTreeSequence
extern FixedString DAT_1458cd148;
extern Creator DAT_145a03288;
void DAT_142bb9010();
extern const void* const DAT_142cf0850[]; // BGSProcedureTreeStacked
extern const void* const DAT_142cf0870[]; // BGSProcedureTreeStacked
extern FixedString DAT_1458cd158;
extern Creator DAT_145a03290;
void DAT_142bb8ff0();
extern const void* const DAT_142cf08c0[]; // BGSProcedureTreeSimultaneous
extern const void* const DAT_142cf08e0[]; // BGSProcedureTreeSimultaneous
extern FixedString DAT_1458cd168;
extern Creator DAT_145a03298;
void DAT_142bb8fb0();
extern const void* const DAT_142cf0928[]; // BGSProcedureTreeRandom
extern const void* const DAT_142cf0948[]; // BGSProcedureTreeRandom
void RegisterProcedureAcquireFactory();
void RegisterProcedureActivateFactory();
void RegisterProcedureDialogueFactory();
void RegisterProcedureDialogueActivateFactory();
void RegisterProcedureDoneFactory();
void RegisterProcedureEatFactory();
void RegisterProcedureEscortFactory();
void RegisterProcedureFindFactory();
void RegisterProcedureFleeFactory();
void RegisterProcedureFlightGrabFactory();
void RegisterProcedureFollowFactory();
void RegisterProcedureFollowToFactory();
void RegisterProcedureForceGreetFactory();
void RegisterProcedureGuardFactory();
void RegisterProcedureGuardAreaFactory();
void RegisterProcedureHeadtrackFactory();
void RegisterProcedureHoldPositionFactory();
void RegisterProcedureHoverFactory();
void RegisterProcedureKeepAnEyeOnFactory();
void RegisterProcedureLockFactory();
void RegisterProcedureOrbitFactory();
void RegisterProcedurePatrolFactory();
void RegisterProcedurePlayIdleFactory();
void FUN_1406f25b0();
void RegisterProcedureSandboxFactory();
void RegisterProcedureSayFactory();
void RegisterProcedureSitFactory();
void RegisterProcedureSleepFactory();
void RegisterProcedureStayAwayFactory();
void RegisterProcedureTravelFactory();
void RegisterProcedureUnlockFactory();
void RegisterProcedureUseIdleMarkerFactory();
void RegisterProcedureUseMagicFactory();
void RegisterProcedureUseWeaponFactory();
void RegisterProcedureWanderFactory();
void RegisterProcedureWaitFactory();
void RegisterProcedureRangeFactory();
extern FixedString DAT_1458cd140;
extern Creator DAT_145a032a0;
void DAT_142bb8fe0();
extern const void* const DAT_142cf09a8[]; // BGSProcedureTreeSequenceExecState
extern const void* const DAT_142cf09c8[]; // BGSProcedureTreeSequenceExecState
FactoryRegistry<256>* FUN_1406bf130();
bool FUN_1406b5ba0(FactoryMap<256>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void FUN_1406bfa30(FactoryMap<256>*);
extern FixedString DAT_1458cd150;
extern Creator DAT_145a032a8;
void DAT_142bb9020();
extern const void* const DAT_142cf0a08[]; // BGSProcedureTreeStackedExecState
extern const void* const DAT_142cf0a28[]; // BGSProcedureTreeStackedExecState
extern FixedString DAT_1458cd160;
extern Creator DAT_145a032b0;
void DAT_142bb9000();
extern const void* const DAT_142cf0a68[]; // BGSProcedureTreeSimultaneousExecState
extern const void* const DAT_142cf0a88[]; // BGSProcedureTreeSimultaneousExecState
extern FixedString DAT_1458cd170;
extern Creator DAT_145a032b8;
void DAT_142bb8fc0();
extern const void* const DAT_142cf0ac8[]; // BGSProcedureTreeRandomExecState
extern const void* const DAT_142cf0ae8[]; // BGSProcedureTreeRandomExecState
extern FixedString DAT_145a030a8;
extern Creator DAT_145a032c0;
void DAT_142bb8e00();
extern const void* const DAT_142cf0b30[]; // BGSProcedureAcquireExecState
extern const void* const DAT_142cf0b50[]; // BGSProcedureAcquireExecState
extern FixedString DAT_145a030b8;
extern Creator DAT_145a032c8;
void DAT_142bb8e10();
extern const void* const DAT_142cf0b90[]; // BGSProcedureActivateExecState
extern const void* const DAT_142cf0bb0[]; // BGSProcedureActivateExecState
extern FixedString DAT_145a030d8;
extern Creator DAT_145a032d0;
void DAT_142bb8e20();
extern const void* const DAT_142cf0c08[]; // BGSProcedureDialogueActivateExecState
extern const void* const DAT_142cf0c28[]; // BGSProcedureDialogueActivateExecState
extern FixedString DAT_145a030c8;
extern Creator DAT_145a032d8;
void DAT_142bb8e30();
extern const void* const DAT_142cf0c78[]; // BGSProcedureDialogueExecState
extern const void* const DAT_142cf0c98[]; // BGSProcedureDialogueExecState
extern FixedString DAT_1458cd120;
extern Creator DAT_145a032e0;
void DAT_142bb8e40();
extern const void* const DAT_142cf0cd8[]; // BGSProcedureDoneExecState
extern const void* const DAT_142cf0cf8[]; // BGSProcedureDoneExecState
extern FixedString DAT_145a030e8;
extern Creator DAT_145a032e8;
void DAT_142bb8e50();
extern const void* const DAT_142cf0d40[]; // BGSProcedureEatExecState
extern const void* const DAT_142cf0d60[]; // BGSProcedureEatExecState
extern FixedString DAT_145a030f8;
extern Creator DAT_145a032f0;
void DAT_142bb8e60();
extern const void* const DAT_142cf0da8[]; // BGSProcedureEscortExecState
extern const void* const DAT_142cf0dc8[]; // BGSProcedureEscortExecState
extern FixedString DAT_145a03108;
extern Creator DAT_145a032f8;
void DAT_142bb8e70();
extern const void* const DAT_142cf0e10[]; // BGSProcedureFindExecState
extern const void* const DAT_142cf0e30[]; // BGSProcedureFindExecState
extern FixedString DAT_145a03118;
extern Creator DAT_145a03300;
void DAT_142bb8e80();
extern const void* const DAT_142cf0e70[]; // BGSProcedureFleeExecState
extern const void* const DAT_142cf0e90[]; // BGSProcedureFleeExecState
extern FixedString DAT_145a03128;
extern Creator DAT_145a03308;
void DAT_142bb8e90();
extern const void* const DAT_142cf0ee0[]; // BGSProcedureFlightGrabExecState
extern const void* const DAT_142cf0f00[]; // BGSProcedureFlightGrabExecState
extern FixedString DAT_145a03140;
extern Creator DAT_145a03310;
void DAT_142bb8ea0();
extern const void* const DAT_142cf0f40[]; // BGSProcedureFollowExecState
extern const void* const DAT_142cf0f60[]; // BGSProcedureFollowExecState
extern FixedString DAT_145a03160;
extern Creator DAT_145a03318;
void DAT_142bb8eb0();
extern const void* const DAT_142cf0fa8[]; // BGSProcedureGuardExecState
extern const void* const DAT_142cf0fc8[]; // BGSProcedureGuardExecState
extern FixedString DAT_1458cd180;
extern Creator DAT_145a03320;
void DAT_142bb8ec0();
extern const void* const DAT_142cf1008[]; // BGSProcedureHeadtrackExecState
extern const void* const DAT_142cf1028[]; // BGSProcedureHeadtrackExecState
extern FixedString DAT_145a03170;
extern Creator DAT_145a03328;
void DAT_142bb8ed0();
extern const void* const DAT_142cf1078[]; // BGSProcedureHoldPositionExecState
extern const void* const DAT_142cf1098[]; // BGSProcedureHoldPositionExecState
extern FixedString DAT_145a03180;
extern Creator DAT_145a03330;
void DAT_142bb8ee0();
extern const void* const DAT_142cf10e0[]; // BGSProcedureHoverExecState
extern const void* const DAT_142cf1100[]; // BGSProcedureHoverExecState
extern FixedString DAT_145a03190;
extern Creator DAT_145a03338;
void DAT_142bb8ef0();
extern const void* const DAT_142cf1150[]; // BGSProcedureKeepAnEyeOnExecState
extern const void* const DAT_142cf1170[]; // BGSProcedureKeepAnEyeOnExecState
extern FixedString DAT_145a031a8;
extern Creator DAT_145a03340;
void DAT_142bb8f00();
extern const void* const DAT_142cf11c0[]; // BGSProcedureLockUnlockExecState
extern const void* const DAT_142cf11e0[]; // BGSProcedureLockUnlockExecState
void FUN_1406c0040(FactoryMap<256>*, const FixedString&, Creator* const&);
extern FixedString DAT_145a031b8;
extern Creator DAT_145a03348;
void DAT_142bb8f10();
extern const void* const DAT_142cf1228[]; // BGSProcedureOrbitExecState
extern const void* const DAT_142cf1248[]; // BGSProcedureOrbitExecState
extern FixedString DAT_145a031c8;
extern Creator DAT_145a03350;
void DAT_142bb8f20();
extern const void* const DAT_142cf1290[]; // BGSProcedurePatrolExecState
extern const void* const DAT_142cf12b0[]; // BGSProcedurePatrolExecState
extern FixedString DAT_1458cea68;
extern uint32_t DAT_145a03360;
extern Creator DAT_145a03358;
void DAT_142bb8f30();
extern const void* const DAT_142cf12f0[]; // BGSProcedurePlayIdleExecState
extern const void* const DAT_142cf1310[]; // BGSProcedurePlayIdleExecState
extern FixedString DAT_1459da1c8;
extern Creator DAT_145a03368;
void DAT_142bb8f50();
extern const void* const DAT_142cf1358[]; // BGSProcedureSandboxExecState
extern const void* const DAT_142cf1378[]; // BGSProcedureSandboxExecState
extern FixedString DAT_145a031e0;
extern Creator DAT_145a03370;
void DAT_142bb8f60();
extern const void* const DAT_142cf13b8[]; // BGSProcedureSayExecState
extern const void* const DAT_142cf13d8[]; // BGSProcedureSayExecState
extern FixedString DAT_145a031f8;
extern Creator DAT_145a03378;
void DAT_142bb8f70();
extern const void* const DAT_142cf1428[]; // BGSProcedureSitSleepExecState
extern const void* const DAT_142cf1448[]; // BGSProcedureSitSleepExecState
extern FixedString DAT_1458ceb98;
extern Creator DAT_145a03380;
void DAT_142bb8f80();
extern const void* const DAT_142cf1488[]; // BGSProcedureStayAwayExecState
extern const void* const DAT_142cf14a8[]; // BGSProcedureStayAwayExecState
extern FixedString DAT_1458ceba8;
extern Creator DAT_145a03388;
void DAT_142bb8f90();
extern const void* const DAT_142cf14e8[]; // BGSProcedureTravelExecState
extern const void* const DAT_142cf1508[]; // BGSProcedureTravelExecState
extern FixedString DAT_145a03208;
extern Creator DAT_145a03390;
void DAT_142bb9030();
extern const void* const DAT_142cf1558[]; // BGSProcedureUseIdleMarkerExecState
extern const void* const DAT_142cf1578[]; // BGSProcedureUseIdleMarkerExecState
extern FixedString DAT_145a03218;
extern Creator DAT_145a03398;
void DAT_142bb9040();
extern const void* const DAT_142cf15c8[]; // BGSProcedureUseMagicExecState
extern const void* const DAT_142cf15e8[]; // BGSProcedureUseMagicExecState
extern FixedString DAT_145a03228;
extern Creator DAT_145a033a0;
void DAT_142bb9050();
extern const void* const DAT_142cf1628[]; // BGSProcedureUseWeaponExecState
extern const void* const DAT_142cf1648[]; // BGSProcedureUseWeaponExecState
extern FixedString DAT_145a03238;
extern Creator DAT_145a033a8;
void DAT_142bb9060();
extern const void* const DAT_142cf1688[]; // BGSProcedureWaitExecState
extern const void* const DAT_142cf16a8[]; // BGSProcedureWaitExecState
extern FixedString DAT_145a03248;
extern Creator DAT_145a033b0;
void DAT_142bb9070();
extern const void* const DAT_142cf16f0[]; // BGSProcedureWanderExecState
extern const void* const DAT_142cf1710[]; // BGSProcedureWanderExecState
extern FixedString DAT_1458ceae8;
extern Creator DAT_145a033b8;
void DAT_142bb8f40();
extern const void* const DAT_142cf1750[]; // BGSProcedureRangeExecState
extern const void* const DAT_142cf1770[]; // BGSProcedureRangeExecState

void FUN_1406b2eb0() {
    if (!DAT_145a03050) {
        SetName(DAT_1458cd050, "LocRef");
        if (!(DAT_145a03258 & 0x1u)) {
            DAT_145a03258 |= 0x1u;
            DAT_145a03250.dispatch = DAT_142cf05b0;
            Creator* creator = &DAT_145a03250;
            FactoryMap<16>* map = &FUN_140005480()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd050.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5a30(map, map->entries, keyHash, DAT_1458cd050, creator, policy))
                FUN_1406bf980(map);
            DAT_145a03250.dispatch = DAT_142cf05d0;
            FUN_142936bcc(DAT_142bb8df0);
        }
        SetName(DAT_1438cd008, "LocPt");
        if (!(DAT_145a03258 & 0x2u)) {
            DAT_145a03258 |= 0x2u;
            DAT_145a03260.dispatch = DAT_142cf0618;
            Creator* creator = &DAT_145a03260;
            FactoryMap<16>* map = &FUN_140005480()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1438cd008.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5a30(map, map->entries, keyHash, DAT_1438cd008, creator, policy))
                FUN_1406bf980(map);
            DAT_145a03260.dispatch = DAT_142cf0638;
            FUN_142936bcc(DAT_142bb8dd0);
        }
        SetName(DAT_1438ccff0, "LocCell");
        if (!(DAT_145a03258 & 0x4u)) {
            DAT_145a03258 |= 0x4u;
            DAT_145a03268.dispatch = DAT_142cf0680;
            Creator* creator = &DAT_145a03268;
            FactoryMap<16>* map = &FUN_140005480()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1438ccff0.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5a30(map, map->entries, keyHash, DAT_1438ccff0, creator, policy))
                FUN_1406bf980(map);
            DAT_145a03268.dispatch = DAT_142cf06a0;
            FUN_142936bcc(DAT_142bb8dc0);
        }
        SetName(DAT_1458cd030, "Prim");
        if (!(DAT_145a03258 & 0x8u)) {
            DAT_145a03258 |= 0x8u;
            DAT_145a03270.dispatch = DAT_142cf06e8;
            Creator* creator = &DAT_145a03270;
            FactoryMap<16>* map = &FUN_140005480()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd030.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5a30(map, map->entries, keyHash, DAT_1458cd030, creator, policy))
                FUN_1406bf980(map);
            DAT_145a03270.dispatch = DAT_142cf0708;
            FUN_142936bcc(DAT_142bb8de0);
        }
        DAT_1458cd040 = &DAT_145a03250;
        DAT_1438ccff8 = &DAT_145a03260;
        DAT_1438ccfe0 = &DAT_145a03268;
        DAT_1438cd010 = &DAT_145a03270;
        RegisterPackageDataTopicFactory();
        SetName(DAT_1458cd130, "Procedure");
        if (!(DAT_145a03258 & 0x10u)) {
            DAT_145a03258 |= 0x10u;
            DAT_145a03278.dispatch = DAT_142cf0778;
            Creator* creator = &DAT_145a03278;
            FactoryMap<32>* map = &FUN_1406bf210()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd130.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5d10(map, map->entries, keyHash, DAT_1458cd130, creator, policy))
                FUN_1406bfae0(map);
            DAT_145a03278.dispatch = DAT_142cf0798;
            FUN_142936bcc(DAT_142bb8fa0);
        }
        SetName(DAT_1458cd138, "Sequence");
        if (!(DAT_145a03258 & 0x20u)) {
            DAT_145a03258 |= 0x20u;
            DAT_145a03280.dispatch = DAT_142cf07e8;
            Creator* creator = &DAT_145a03280;
            FactoryMap<32>* map = &FUN_1406bf210()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd138.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5d10(map, map->entries, keyHash, DAT_1458cd138, creator, policy))
                FUN_1406bfae0(map);
            DAT_145a03280.dispatch = DAT_142cf0808;
            FUN_142936bcc(DAT_142bb8fd0);
        }
        SetName(DAT_1458cd148, "Stacked");
        if (!(DAT_145a03258 & 0x40u)) {
            DAT_145a03258 |= 0x40u;
            DAT_145a03288.dispatch = DAT_142cf0850;
            Creator* creator = &DAT_145a03288;
            FactoryMap<32>* map = &FUN_1406bf210()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd148.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5d10(map, map->entries, keyHash, DAT_1458cd148, creator, policy))
                FUN_1406bfae0(map);
            DAT_145a03288.dispatch = DAT_142cf0870;
            FUN_142936bcc(DAT_142bb9010);
        }
        SetName(DAT_1458cd158, "Simultaneous");
        if (!(DAT_145a03258 & 0x80u)) {
            DAT_145a03258 |= 0x80u;
            DAT_145a03290.dispatch = DAT_142cf08c0;
            Creator* creator = &DAT_145a03290;
            FactoryMap<32>* map = &FUN_1406bf210()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd158.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5d10(map, map->entries, keyHash, DAT_1458cd158, creator, policy))
                FUN_1406bfae0(map);
            DAT_145a03290.dispatch = DAT_142cf08e0;
            FUN_142936bcc(DAT_142bb8ff0);
        }
        SetName(DAT_1458cd168, "Random");
        if (!(DAT_145a03258 & 0x100u)) {
            DAT_145a03258 |= 0x100u;
            DAT_145a03298.dispatch = DAT_142cf0928;
            Creator* creator = &DAT_145a03298;
            FactoryMap<32>* map = &FUN_1406bf210()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd168.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5d10(map, map->entries, keyHash, DAT_1458cd168, creator, policy))
                FUN_1406bfae0(map);
            DAT_145a03298.dispatch = DAT_142cf0948;
            FUN_142936bcc(DAT_142bb8fb0);
        }
        RegisterProcedureAcquireFactory();
        RegisterProcedureActivateFactory();
        RegisterProcedureDialogueFactory();
        RegisterProcedureDialogueActivateFactory();
        RegisterProcedureDoneFactory();
        RegisterProcedureEatFactory();
        RegisterProcedureEscortFactory();
        RegisterProcedureFindFactory();
        RegisterProcedureFleeFactory();
        RegisterProcedureFlightGrabFactory();
        RegisterProcedureFollowFactory();
        RegisterProcedureFollowToFactory();
        RegisterProcedureForceGreetFactory();
        RegisterProcedureGuardFactory();
        RegisterProcedureGuardAreaFactory();
        RegisterProcedureHeadtrackFactory();
        RegisterProcedureHoldPositionFactory();
        RegisterProcedureHoverFactory();
        RegisterProcedureKeepAnEyeOnFactory();
        RegisterProcedureLockFactory();
        RegisterProcedureOrbitFactory();
        RegisterProcedurePatrolFactory();
        RegisterProcedurePlayIdleFactory();
        FUN_1406f25b0();
        RegisterProcedureSandboxFactory();
        RegisterProcedureSayFactory();
        RegisterProcedureSitFactory();
        RegisterProcedureSleepFactory();
        RegisterProcedureStayAwayFactory();
        RegisterProcedureTravelFactory();
        RegisterProcedureUnlockFactory();
        RegisterProcedureUseIdleMarkerFactory();
        RegisterProcedureUseMagicFactory();
        RegisterProcedureUseWeaponFactory();
        RegisterProcedureWanderFactory();
        RegisterProcedureWaitFactory();
        RegisterProcedureRangeFactory();
        SetName(DAT_1458cd140, "Sequence");
        if (!(DAT_145a03258 & 0x200u)) {
            DAT_145a03258 |= 0x200u;
            DAT_145a032a0.dispatch = DAT_142cf09a8;
            Creator* creator = &DAT_145a032a0;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd140.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_1458cd140, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032a0.dispatch = DAT_142cf09c8;
            FUN_142936bcc(DAT_142bb8fe0);
        }
        SetName(DAT_1458cd150, "Stacked");
        if (!(DAT_145a03258 & 0x400u)) {
            DAT_145a03258 |= 0x400u;
            DAT_145a032a8.dispatch = DAT_142cf0a08;
            Creator* creator = &DAT_145a032a8;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd150.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_1458cd150, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032a8.dispatch = DAT_142cf0a28;
            FUN_142936bcc(DAT_142bb9020);
        }
        SetName(DAT_1458cd160, "Simultaneous");
        if (!(DAT_145a03258 & 0x800u)) {
            DAT_145a03258 |= 0x800u;
            DAT_145a032b0.dispatch = DAT_142cf0a68;
            Creator* creator = &DAT_145a032b0;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd160.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_1458cd160, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032b0.dispatch = DAT_142cf0a88;
            FUN_142936bcc(DAT_142bb9000);
        }
        SetName(DAT_1458cd170, "Random");
        if (!(DAT_145a03258 & 0x1000u)) {
            DAT_145a03258 |= 0x1000u;
            DAT_145a032b8.dispatch = DAT_142cf0ac8;
            Creator* creator = &DAT_145a032b8;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd170.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_1458cd170, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032b8.dispatch = DAT_142cf0ae8;
            FUN_142936bcc(DAT_142bb8fc0);
        }
        SetName(DAT_145a030a8, "Acquire");
        if (!(DAT_145a03258 & 0x2000u)) {
            DAT_145a03258 |= 0x2000u;
            DAT_145a032c0.dispatch = DAT_142cf0b30;
            Creator* creator = &DAT_145a032c0;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a030a8.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a030a8, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032c0.dispatch = DAT_142cf0b50;
            FUN_142936bcc(DAT_142bb8e00);
        }
        SetName(DAT_145a030b8, "Activate");
        if (!(DAT_145a03258 & 0x4000u)) {
            DAT_145a03258 |= 0x4000u;
            DAT_145a032c8.dispatch = DAT_142cf0b90;
            Creator* creator = &DAT_145a032c8;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a030b8.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a030b8, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032c8.dispatch = DAT_142cf0bb0;
            FUN_142936bcc(DAT_142bb8e10);
        }
        SetName(DAT_145a030d8, "DialogueActivate");
        if (!(DAT_145a03258 & 0x8000u)) {
            DAT_145a03258 |= 0x8000u;
            DAT_145a032d0.dispatch = DAT_142cf0c08;
            Creator* creator = &DAT_145a032d0;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a030d8.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a030d8, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032d0.dispatch = DAT_142cf0c28;
            FUN_142936bcc(DAT_142bb8e20);
        }
        SetName(DAT_145a030c8, "Dialogue");
        if (!(DAT_145a03258 & 0x10000u)) {
            DAT_145a03258 |= 0x10000u;
            DAT_145a032d8.dispatch = DAT_142cf0c78;
            Creator* creator = &DAT_145a032d8;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a030c8.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a030c8, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032d8.dispatch = DAT_142cf0c98;
            FUN_142936bcc(DAT_142bb8e30);
        }
        SetName(DAT_1458cd120, "Done");
        if (!(DAT_145a03258 & 0x20000u)) {
            DAT_145a03258 |= 0x20000u;
            DAT_145a032e0.dispatch = DAT_142cf0cd8;
            Creator* creator = &DAT_145a032e0;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd120.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_1458cd120, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032e0.dispatch = DAT_142cf0cf8;
            FUN_142936bcc(DAT_142bb8e40);
        }
        SetName(DAT_145a030e8, "Eat");
        if (!(DAT_145a03258 & 0x40000u)) {
            DAT_145a03258 |= 0x40000u;
            DAT_145a032e8.dispatch = DAT_142cf0d40;
            Creator* creator = &DAT_145a032e8;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a030e8.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a030e8, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032e8.dispatch = DAT_142cf0d60;
            FUN_142936bcc(DAT_142bb8e50);
        }
        SetName(DAT_145a030f8, "Escort");
        if (!(DAT_145a03258 & 0x80000u)) {
            DAT_145a03258 |= 0x80000u;
            DAT_145a032f0.dispatch = DAT_142cf0da8;
            Creator* creator = &DAT_145a032f0;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a030f8.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a030f8, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032f0.dispatch = DAT_142cf0dc8;
            FUN_142936bcc(DAT_142bb8e60);
        }
        SetName(DAT_145a03108, "Find");
        if (!(DAT_145a03258 & 0x100000u)) {
            DAT_145a03258 |= 0x100000u;
            DAT_145a032f8.dispatch = DAT_142cf0e10;
            Creator* creator = &DAT_145a032f8;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03108.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03108, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a032f8.dispatch = DAT_142cf0e30;
            FUN_142936bcc(DAT_142bb8e70);
        }
        SetName(DAT_145a03118, "Flee");
        if (!(DAT_145a03258 & 0x200000u)) {
            DAT_145a03258 |= 0x200000u;
            DAT_145a03300.dispatch = DAT_142cf0e70;
            Creator* creator = &DAT_145a03300;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03118.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03118, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03300.dispatch = DAT_142cf0e90;
            FUN_142936bcc(DAT_142bb8e80);
        }
        SetName(DAT_145a03128, "FlightGrab");
        if (!(DAT_145a03258 & 0x400000u)) {
            DAT_145a03258 |= 0x400000u;
            DAT_145a03308.dispatch = DAT_142cf0ee0;
            Creator* creator = &DAT_145a03308;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03128.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03128, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03308.dispatch = DAT_142cf0f00;
            FUN_142936bcc(DAT_142bb8e90);
        }
        SetName(DAT_145a03140, "Follow");
        if (!(DAT_145a03258 & 0x800000u)) {
            DAT_145a03258 |= 0x800000u;
            DAT_145a03310.dispatch = DAT_142cf0f40;
            Creator* creator = &DAT_145a03310;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03140.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03140, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03310.dispatch = DAT_142cf0f60;
            FUN_142936bcc(DAT_142bb8ea0);
        }
        SetName(DAT_145a03160, "Guard");
        if (!(DAT_145a03258 & 0x1000000u)) {
            DAT_145a03258 |= 0x1000000u;
            DAT_145a03318.dispatch = DAT_142cf0fa8;
            Creator* creator = &DAT_145a03318;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03160.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03160, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03318.dispatch = DAT_142cf0fc8;
            FUN_142936bcc(DAT_142bb8eb0);
        }
        SetName(DAT_1458cd180, "Headtrack");
        if (!(DAT_145a03258 & 0x2000000u)) {
            DAT_145a03258 |= 0x2000000u;
            DAT_145a03320.dispatch = DAT_142cf1008;
            Creator* creator = &DAT_145a03320;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_1458cd180.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_1458cd180, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03320.dispatch = DAT_142cf1028;
            FUN_142936bcc(DAT_142bb8ec0);
        }
        SetName(DAT_145a03170, "HoldPosition");
        if (!(DAT_145a03258 & 0x4000000u)) {
            DAT_145a03258 |= 0x4000000u;
            DAT_145a03328.dispatch = DAT_142cf1078;
            Creator* creator = &DAT_145a03328;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03170.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03170, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03328.dispatch = DAT_142cf1098;
            FUN_142936bcc(DAT_142bb8ed0);
        }
        SetName(DAT_145a03180, "Hover");
        if (!(DAT_145a03258 & 0x8000000u)) {
            DAT_145a03258 |= 0x8000000u;
            DAT_145a03330.dispatch = DAT_142cf10e0;
            Creator* creator = &DAT_145a03330;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03180.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03180, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03330.dispatch = DAT_142cf1100;
            FUN_142936bcc(DAT_142bb8ee0);
        }
        SetName(DAT_145a03190, "KeepAnEyeOn");
        if (!(DAT_145a03258 & 0x10000000u)) {
            DAT_145a03258 |= 0x10000000u;
            DAT_145a03338.dispatch = DAT_142cf1150;
            Creator* creator = &DAT_145a03338;
            FactoryMap<256>* map = &FUN_1406bf130()->factories;
            uint32_t hash;
            FUN_141b10830(&hash, DAT_145a03190.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!FUN_1406b5ba0(map, map->entries, keyHash, DAT_145a03190, creator, policy))
                FUN_1406bfa30(map);
            DAT_145a03338.dispatch = DAT_142cf1170;
            FUN_142936bcc(DAT_142bb8ef0);
        }
        SetName(DAT_145a031a8, "LockUnlock");
        if (!(DAT_145a03258 & 0x20000000u)) {
            DAT_145a03258 |= 0x20000000u;
            DAT_145a03340.dispatch = DAT_142cf11c0;
            Creator* creator = &DAT_145a03340;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a031a8, creator);
            DAT_145a03340.dispatch = DAT_142cf11e0;
            FUN_142936bcc(DAT_142bb8f00);
        }
        SetName(DAT_145a031b8, "Orbit");
        if (!(DAT_145a03258 & 0x40000000u)) {
            DAT_145a03258 |= 0x40000000u;
            DAT_145a03348.dispatch = DAT_142cf1228;
            Creator* creator = &DAT_145a03348;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a031b8, creator);
            DAT_145a03348.dispatch = DAT_142cf1248;
            FUN_142936bcc(DAT_142bb8f10);
        }
        SetName(DAT_145a031c8, "Patrol");
        if (!(DAT_145a03258 & 0x80000000u)) {
            DAT_145a03258 |= 0x80000000u;
            DAT_145a03350.dispatch = DAT_142cf1290;
            Creator* creator = &DAT_145a03350;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a031c8, creator);
            DAT_145a03350.dispatch = DAT_142cf12b0;
            FUN_142936bcc(DAT_142bb8f20);
        }
        SetName(DAT_1458cea68, "PlayIdle");
        if (!(DAT_145a03360 & 0x1u)) {
            DAT_145a03360 |= 0x1u;
            DAT_145a03358.dispatch = DAT_142cf12f0;
            Creator* creator = &DAT_145a03358;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_1458cea68, creator);
            DAT_145a03358.dispatch = DAT_142cf1310;
            FUN_142936bcc(DAT_142bb8f30);
        }
        SetName(DAT_1459da1c8, "Sandbox");
        if (!(DAT_145a03360 & 0x2u)) {
            DAT_145a03360 |= 0x2u;
            DAT_145a03368.dispatch = DAT_142cf1358;
            Creator* creator = &DAT_145a03368;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_1459da1c8, creator);
            DAT_145a03368.dispatch = DAT_142cf1378;
            FUN_142936bcc(DAT_142bb8f50);
        }
        SetName(DAT_145a031e0, "Say");
        if (!(DAT_145a03360 & 0x4u)) {
            DAT_145a03360 |= 0x4u;
            DAT_145a03370.dispatch = DAT_142cf13b8;
            Creator* creator = &DAT_145a03370;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a031e0, creator);
            DAT_145a03370.dispatch = DAT_142cf13d8;
            FUN_142936bcc(DAT_142bb8f60);
        }
        SetName(DAT_145a031f8, "SitSleep");
        if (!(DAT_145a03360 & 0x8u)) {
            DAT_145a03360 |= 0x8u;
            DAT_145a03378.dispatch = DAT_142cf1428;
            Creator* creator = &DAT_145a03378;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a031f8, creator);
            DAT_145a03378.dispatch = DAT_142cf1448;
            FUN_142936bcc(DAT_142bb8f70);
        }
        SetName(DAT_1458ceb98, "StayAway");
        if (!(DAT_145a03360 & 0x10u)) {
            DAT_145a03360 |= 0x10u;
            DAT_145a03380.dispatch = DAT_142cf1488;
            Creator* creator = &DAT_145a03380;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_1458ceb98, creator);
            DAT_145a03380.dispatch = DAT_142cf14a8;
            FUN_142936bcc(DAT_142bb8f80);
        }
        SetName(DAT_1458ceba8, "Travel");
        if (!(DAT_145a03360 & 0x20u)) {
            DAT_145a03360 |= 0x20u;
            DAT_145a03388.dispatch = DAT_142cf14e8;
            Creator* creator = &DAT_145a03388;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_1458ceba8, creator);
            DAT_145a03388.dispatch = DAT_142cf1508;
            FUN_142936bcc(DAT_142bb8f90);
        }
        SetName(DAT_145a03208, "UseIdleMarker");
        if (!(DAT_145a03360 & 0x40u)) {
            DAT_145a03360 |= 0x40u;
            DAT_145a03390.dispatch = DAT_142cf1558;
            Creator* creator = &DAT_145a03390;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a03208, creator);
            DAT_145a03390.dispatch = DAT_142cf1578;
            FUN_142936bcc(DAT_142bb9030);
        }
        SetName(DAT_145a03218, "UseMagic");
        if (!(DAT_145a03360 & 0x80u)) {
            DAT_145a03360 |= 0x80u;
            DAT_145a03398.dispatch = DAT_142cf15c8;
            Creator* creator = &DAT_145a03398;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a03218, creator);
            DAT_145a03398.dispatch = DAT_142cf15e8;
            FUN_142936bcc(DAT_142bb9040);
        }
        SetName(DAT_145a03228, "UseWeapon");
        if (!(DAT_145a03360 & 0x100u)) {
            DAT_145a03360 |= 0x100u;
            DAT_145a033a0.dispatch = DAT_142cf1628;
            Creator* creator = &DAT_145a033a0;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a03228, creator);
            DAT_145a033a0.dispatch = DAT_142cf1648;
            FUN_142936bcc(DAT_142bb9050);
        }
        SetName(DAT_145a03238, "Wait");
        if (!(DAT_145a03360 & 0x200u)) {
            DAT_145a03360 |= 0x200u;
            DAT_145a033a8.dispatch = DAT_142cf1688;
            Creator* creator = &DAT_145a033a8;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a03238, creator);
            DAT_145a033a8.dispatch = DAT_142cf16a8;
            FUN_142936bcc(DAT_142bb9060);
        }
        SetName(DAT_145a03248, "Wander");
        if (!(DAT_145a03360 & 0x400u)) {
            DAT_145a03360 |= 0x400u;
            DAT_145a033b0.dispatch = DAT_142cf16f0;
            Creator* creator = &DAT_145a033b0;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_145a03248, creator);
            DAT_145a033b0.dispatch = DAT_142cf1710;
            FUN_142936bcc(DAT_142bb9070);
        }
        SetName(DAT_1458ceae8, "Range");
        if (!(DAT_145a03360 & 0x800u)) {
            DAT_145a03360 |= 0x800u;
            DAT_145a033b8.dispatch = DAT_142cf1750;
            Creator* creator = &DAT_145a033b8;
            FUN_1406c0040(&FUN_1406bf130()->factories, DAT_1458ceae8, creator);
            DAT_145a033b8.dispatch = DAT_142cf1770;
            FUN_142936bcc(DAT_142bb8f40);
        }
        DAT_145a03050 = true;
    }
}
}   // namespace f4m_1406b2eb0
