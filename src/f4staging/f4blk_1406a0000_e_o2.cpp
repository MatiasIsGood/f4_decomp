// src/f4staging/f4blk_1406a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1406ae000
namespace f4m_1406ae000 {
class BSFixedString;
extern const BSFixedString DAT_145a02fd0;

class IPackageData;
class PackageTarget;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageData, PackageTarget, DAT_145a02fd0> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IPackageData, PackageTarget, DAT_145a02fd0>::GetTypeName() const
{
    return DAT_145a02fd0;
}
}   // namespace f4m_1406ae000

// @f4 0x1406ae010
namespace f4m_1406ae010 {
class BSFixedString;
extern const BSFixedString DAT_145a02fc8;

class IPackageDataAIWorldLocationHandle;
class PackageLocation;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, DAT_145a02fc8> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, DAT_145a02fc8>::GetTypeName() const
{
    return DAT_145a02fc8;
}
}   // namespace f4m_1406ae010

// @f4 0x1406ae020
namespace f4m_1406ae020 {
extern void* DAT_145a02fa8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fa8.
void* FUN_1406ae020()
{
    return &DAT_145a02fa8;
}
}   // namespace f4m_1406ae020

// @f4 0x1406ae030
namespace f4m_1406ae030 {
extern void* DAT_145a02fc8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fc8.
void* FUN_1406ae030()
{
    return &DAT_145a02fc8;
}
}   // namespace f4m_1406ae030

// @f4 0x1406ae040
namespace f4m_1406ae040 {
struct Obj { void* f0; void* f8; };
void FUN_1406ae290(void* slot, void* b, void* pc);
// Forwards the slot and the by-reference argument to the handler.
bool FUN_1406ae040(Obj* a, void* b, void* c)
{
    FUN_1406ae290(&a->f8, b, &c);
    return true;
}
}   // namespace f4m_1406ae040

// @f4 0x1406ae060
namespace f4m_1406ae060 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1406ae140(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1406ae060(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1406ae140(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406ae060

// @f4 0x1406ae110
namespace f4m_1406ae110 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void FUN_1406ae110();  // vtable slot 6
    virtual void FUN_1406ae120();  // vtable slot 7
    virtual void FUN_1406adf90();  // vtable slot 8
    virtual void FUN_1406adb10();  // vtable slot 9
    virtual bool FUN_1406adfc0();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::FUN_1406ae110()
{
}
}   // namespace f4m_1406ae110

// @f4 0x1406ae120
namespace f4m_1406ae120 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void FUN_1406ae110();  // vtable slot 6
    virtual void FUN_1406ae120();  // vtable slot 7
    virtual void FUN_1406adf90();  // vtable slot 8
    virtual void FUN_1406adb10();  // vtable slot 9
    virtual bool FUN_1406adfc0();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::FUN_1406ae120()
{
}
}   // namespace f4m_1406ae120

// @f4 0x1406ae130
namespace f4m_1406ae130 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1406ae290(void*);

void FUN_1406ae130(Object* apArg1)
{
    FUN_1406ae290(&apArg1->m8);
}
}   // namespace f4m_1406ae130

// @f4 0x1406ae140
namespace f4m_1406ae140 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1406ada40(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1406ae140(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1406ada40(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406ae140

// @f4 0x1406ae290
namespace f4m_1406ae290 {
// Hash table with 256 entries of inline storage; each entry is key, value, next.
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1406aa990(FixedScatterTable* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void FUN_1406ae060(FixedScatterTable* table);

// Inserts key/value, growing the table until the insert succeeds.
void FUN_1406ae290(FixedScatterTable* table, void** key, void* value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1406aa990(table, table->entries, keyHash, key, value, &result))
    {
        FUN_1406ae060(table);
    }
}
}   // namespace f4m_1406ae290

// @f4 0x1406ae370
namespace f4m_1406ae370 {
class IAITarget;
class TESObjectREFR;
class BSFixedString;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle;

template <class Object, class Handle>
class BSPointerHandle;

template <class Interface, class Value, const BSFixedString& TypeName, unsigned Flags>
class BGSPackageDataBasicTemplate;

extern const BSFixedString kPackageDataRefTypeName;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
typedef BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, kPackageDataRefTypeName, 0> ReferencePackageData;

bool FUN_1406ae370(const ReferencePackageData*)
{
    return true;
}
}   // namespace f4m_1406ae370

// @f4 0x1406ae380
namespace f4m_1406ae380 {
bool FUN_1406ae380(const void* /*packageData*/)
{
    return true;
}
}   // namespace f4m_1406ae380

// @f4 0x1406ae390
namespace f4m_1406ae390 {
class IPackageData;
class BSFixedString;
extern const BSFixedString kPackageDataFloatTypeName;
extern const float fPackageDataFloatDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

typedef BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName,
                                    &fPackageDataFloatDefault> BGSPackageDataFloat;

bool FUN_1406ae390(const BGSPackageDataFloat*)
{
    return true;
}
}   // namespace f4m_1406ae390

// @f4 0x1406ae3a0
namespace f4m_1406ae3a0 {
class BSFixedString;
class IPackageData;
class PackageTarget;
extern const BSFixedString kPackageDataTargetSelectorTypeName;

template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName> {
public:
    virtual bool FUN_1406ae3a0() const;
};

bool BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::FUN_1406ae3a0() const
{
    return true;
}
}   // namespace f4m_1406ae3a0

// @f4 0x1406ae3b0
namespace f4m_1406ae3b0 {
// Always true (a trivial override).
bool FUN_1406ae3b0()
{
    return true;
}
}   // namespace f4m_1406ae3b0

// @f4 0x1406ae3c0
namespace f4m_1406ae3c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406ae3c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406ae3c0

// @f4 0x1406ae3e0
namespace f4m_1406ae3e0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406ae3e0(void **item);
};

bool HolderStub::FUN_1406ae3e0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406ae3e0

// @f4 0x1406ae420
namespace f4m_1406ae420 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406ae420(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406ae420

// @f4 0x1406ae430
namespace f4m_1406ae430 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406ae430(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406ae430

// @f4 0x1406ae480
namespace f4m_1406ae480 {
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

bool FUN_1406ae480(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406ae480

// @f4 0x1406ae4e0
namespace f4m_1406ae4e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406ae4e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406ae4e0

// @f4 0x1406ae510
namespace f4m_1406ae510 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406ae510(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406ae510

// @f4 0x1406ae530
namespace f4m_1406ae530 {
extern float DAT_14371b438;

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle() {}
};

class IPackageData {
public:
    virtual ~IPackageData() {}
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};
struct ObjectHandle {
    unsigned int handle;
    ObjectHandle &operator=(const ObjectHandle &rhs) { handle = rhs.handle; return *this; }
};
extern ObjectHandle DAT_1438cce04;
class ObjectListItem : public IAITarget {
public:
    ObjectHandle hRef;
    void *pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
    virtual ~ObjectListItem();
};

// src: PC_PDB_2019 0x1406ae530
ObjectListItem::~ObjectListItem()
{
    hRef = DAT_1438cce04;
    pObject = 0;
    iAmount = 0;
    uiAcquireType = 0xffffffff;
    fSortDist = 0.0f;
    fRadius = DAT_14371b438;
}
}   // namespace f4m_1406ae530

// @f4 0x1406ae6c0
namespace f4m_1406ae6c0 {
// src: PC_PDB_2019 0x1406ae6c0
// ObjectListItem::IsRefAtLocation, virtual slot 3.

class TESObjectREFR;
class AIWorldLocationContext;

struct BSHandleRefObject {
    void** m_vtable;          // +0x00
    volatile long m_refCount; // +0x08
};

struct RefHolder {
    char pad0[0x20];
    BSHandleRefObject m_refObject; // +0x20
    char pad1[0xF6];
    unsigned char eModelState;     // +0x116
    char pad2[0xA0];
};

struct SmartPtr_14000ac90 {
    RefHolder* m_pObject;
    SmartPtr_14000ac90() : m_pObject(0) {}
    ~SmartPtr_14000ac90() throw() {}
    operator RefHolder*() const throw() { return m_pObject; }
};

static inline void releaseRefr(RefHolder* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& out);

class TESObjectREFR {
public:
    float GetRadius() const throw();
};
namespace BGSAIWorldLocationUtils {
    bool IsRefAtLocationRef(TESObjectREFR& arTestRef, TESObjectREFR& arLocRef, float afRadius) throw();
}

class ObjectListItem {
public:
    char pad0[8];              // implicit vptr occupies 0..8
    unsigned int hRef;         // +0x10
    char pad1[4];
    void* pObject;             // +0x18
    int iAmount;               // +0x20
    unsigned int uiAcquireType;
    float fSortDist;           // +0x28
    float fRadius;             // +0x2c
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const throw();
};

class AIWorldLocationContext {
public:
    TESObjectREFR* rUser;      // +0
    char pad0[0x10 - 8];
};

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" { extern const float DAT_14371b438; }

struct RefGuard {
    RefHolder* p;
    explicit RefGuard(RefHolder* r) : p(r) {}
    ~RefGuard() throw() { if (p) releaseRefr(p); }
};

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = DAT_146a8c9c0; DAT_146a8c9c0 = 0x70; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

// src: PC_PDB_2019 0x1406ae6c0
bool ObjectListItem::IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const throw()
{
    AutoAllocContext ctx;

    SmartPtr_14000ac90 spref;
    ResolveHandle_14000ac90(&hRef, spref);

    if (!spref.m_pObject) {
        RefHolder* user = (RefHolder*)arContext.rUser;
        if (user) {
            _InterlockedIncrement(&user->m_refObject.m_refCount);
            spref.m_pObject = user;
        } else {
            return false;
        }
    }

    RefGuard guard(spref.m_pObject);

    float radius = fRadius;
    if (!(radius > 0.0f)) {
        radius = DAT_14371b438;
        RefHolder* cond = (*(unsigned char*)((char*)guard.p + 0x1a) == 0x41) ? guard.p : 0;
        if (cond)
            radius += ((TESObjectREFR*)guard.p)->GetRadius();
    }

    return BGSAIWorldLocationUtils::IsRefAtLocationRef(*(TESObjectREFR*)guard.p, *apThatRef, radius);
}
}   // namespace f4m_1406ae6c0

// @f4 0x1406ae7e0
namespace f4m_1406ae7e0 {
// FUN_1406ae7e0: returns the 32-bit handle at +0x10 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406ae7e0 {
    Handle_1406ae7e0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406ae7e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t handle;  // 10

    Handle_1406ae7e0 FUN_1406ae7e0();
};

Handle_1406ae7e0 Object_1406ae7e0::FUN_1406ae7e0()
{
    return Handle_1406ae7e0(handle);
}
}   // namespace f4m_1406ae7e0

// @f4 0x1406ae7f0
namespace f4m_1406ae7f0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    __declspec(nothrow) virtual void DeleteThis();

    volatile long m_uiRefCount;  // 08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: modding community (TESObjectREFR::baseForm at +0xE0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char unk030[0xE0 - 0x30];
    TESForm* baseForm;  // E0
};

// src: modding community (ObjectRefHandle, a 32-bit handle into the reference table)
class ObjectRefHandle
{
public:
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

void FUN_14000ac90(const ObjectRefHandle& a_handle, NiPointer<TESObjectREFR>& a_refOut) throw();  // LookupReferenceByHandle

// src: RTTI (ObjectListItem : IAITarget, IPackageData); slot 4 gives the target's handle, slot 5 its base object
class ObjectListItem
{
public:
    virtual ~ObjectListItem();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual const ObjectRefHandle& GetTargetHandle(ObjectRefHandle& a_handleOut, void* a_context);
    virtual TESForm* GetTargetBaseObject(void* a_context);

    void* packageData;          // 08
    void* list;                 // 10
    TESForm* baseObject;        // 18
};

// reasoned name: returns the cached base object, else the base form of the target reference
TESForm* ObjectListItem::GetTargetBaseObject(void* a_context)
{
    TESForm* base = baseObject;
    if (!base) {
        ObjectRefHandle handle;
        const ObjectRefHandle& target = GetTargetHandle(handle, a_context);
        NiPointer<TESObjectREFR> ref;
        FUN_14000ac90(target, ref);
        if (ref) {
            base = ref->baseForm;
        }
    }
    return base;
}
}   // namespace f4m_1406ae7f0

// @f4 0x1406ae860
namespace f4m_1406ae860 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1406ae860 {
    uint8_t unknown0[36];
    int value;
};

// Reads the value through argument 1.
int FUN_1406ae860(Owner_1406ae860* p) { return p->value; }
}   // namespace f4m_1406ae860

// @f4 0x1406ae870
namespace f4m_1406ae870 {
class DispatchInterface1406ae870_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

bool FUN_1406ae870(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3 + 0xe0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1406ae870_10*>(arg1)->Invoke();
    return value2 == callResult1;
}
}   // namespace f4m_1406ae870

// @f4 0x1406ae8a0
namespace f4m_1406ae8a0 {
// Always false (a trivial override).
bool FUN_1406ae8a0()
{
    return false;
}
}   // namespace f4m_1406ae8a0

// @f4 0x1406ae8b0
namespace f4m_1406ae8b0 {
// Does nothing (an empty override or callback).
void FUN_1406ae8b0()
{
}
}   // namespace f4m_1406ae8b0

// @f4 0x1406ae8c0
namespace f4m_1406ae8c0 {
struct Object_1406ae8c0
{
    uint8_t unk00[0x20];
    uint32_t value; // 0x20
};

// Returns the 32-bit field at offset 0x20.
uint32_t FUN_1406ae8c0(const Object_1406ae8c0* object)
{
    return object->value;
}
}   // namespace f4m_1406ae8c0

// @f4 0x1406ae8d0
namespace f4m_1406ae8d0 {
class TESForm;
class TESObjectREFR;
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

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    enum { kIndexMask = (1u << IndexBits) - 1, kAgeMask = ((1u << AgeBits) - 1) << IndexBits,
           kInUse = 1u << (IndexBits + AgeBits) };
    uint32_t value;
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class Object, class Handle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    UntypedHandle handle;
    BSHandleRefObject* object;
};
extern "C" HandleEntry DAT_1438cd030[];

class HandleManager;
template <class Object, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<Object, UntypedHandle>& handle)
    {
        const uint32_t index = handle.value & UntypedHandle::kIndexMask;
        const HandleEntry& entry = DAT_1438cd030[index];
        if ((entry.handle.value & UntypedHandle::kInUse) &&
            ((handle.value ^ entry.handle.value) & UntypedHandle::kAgeMask) == 0)
            return entry.object->HandleIndex() == index;
        return false;
    }
};

class ObjectListItem : public IAITarget {
public:
    virtual bool Validate(BGSPackageDataValidationContext& context) const;
private:
    BSPointerHandle<TESObjectREFR, UntypedHandle> reference;
    TESForm* baseObject;
    int count;
    uint32_t priority;
    float sortValue;
    float radius;
};

// src: PC_PDB_2019 0x1406ae8d0
bool ObjectListItem::Validate(BGSPackageDataValidationContext&) const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(reference);
}
}   // namespace f4m_1406ae8d0

// @f4 0x1406ae920
namespace f4m_1406ae920 {
extern void* DAT_145a03000;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03000.
void* FUN_1406ae920()
{
    return &DAT_145a03000;
}
}   // namespace f4m_1406ae920

// @f4 0x1406ae930
namespace f4m_1406ae930 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t DAT_1438cce04;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(DAT_1438cce04) {}

    uint32_t handle;
};

// The default search radius.  src: reasoned (.data)
extern float DAT_14371b438;

// A place an AI package can go to.  src: modding community (Buffout 4 PDB, name)
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

// The data of an AI package.  src: modding community (Buffout 4 PDB, name)
class IPackageData {
public:
    virtual ~IPackageData();
};

// One object an actor package can pick from a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ObjectListItem : public IAIWorldLocationHandle, public IPackageData {
public:
    ObjectListItem();

    ~ObjectListItem();
    ObjectRefHandle ref;
    void* form;
    uint32_t count;
    int32_t index;
    uint32_t flags;
    float radius;
};

// src: modding community (Buffout 4 PDB)
ObjectListItem::ObjectListItem() : form(0), count(1), index(-1), flags(0), radius(DAT_14371b438)
{
}
}   // namespace f4m_1406ae930

// @f4 0x1406ae980
namespace f4m_1406ae980 {
struct Value
{
    char reserved1[36];
    uint32_t component1;
    float component2;
};

bool FUN_1406ae980(const Value& left, const Value& right)
{
    if (left.component1 != right.component1)
        return left.component1 < right.component1;
    return !(left.component2 >= right.component2);
}
}   // namespace f4m_1406ae980

// @f4 0x1406ae9b0
namespace f4m_1406ae9b0 {
struct Value
{
    char reserved1[36];
    uint32_t component1;
    float component2;
};

bool FUN_1406ae9b0(const Value& left, const Value& right)
{
    if (left.component1 != right.component1)
        return left.component1 <= right.component1;
    return !(left.component2 > right.component2);
}
}   // namespace f4m_1406ae9b0

// @f4 0x1406aeb60
namespace f4m_1406aeb60 {
class HandleManager;
class ObjectListItem;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

private:
    friend class ObjectListItem;

    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class TESBoundObject : public TESForm {};

template <class T>
class NiPointer {
public:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BGSSaveLoadBuffer {
    friend class ObjectListItem;
    uint8_t* data;
};

class BGSSaveGameBuffer {
    friend class ObjectListItem;

public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

class ObjectListItem : public IAITarget {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const override;

private:
    BSPointerHandle<TESObjectREFR> hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

static_assert(sizeof(ObjectListItem) == 0x28, "Object list item layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "Save buffer layout");

// src: PC_PDB_2019 0x1406aeb60
void ObjectListItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    {
        __declspec(align(16)) NiPointer<TESObjectREFR> spRef = { nullptr };
        BSPointerHandle<TESObjectREFR> handle = hRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spRef);

        TESObjectREFR* reference = spRef.object;
        apSaveGameBuffer->SaveFormID(reference, 0);
        if (reference) {
            BSHandleRefObject* referencedObject = reference;
            if (((_InterlockedExchangeAdd(&referencedObject->refCountAndHandle, -1) - 1) & 0x3ff) == 0)
                referencedObject->DeleteThis();
        }
    }

    apSaveGameBuffer->SaveFormID(pObject, 0);

    {
        const int value = iAmount;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned int*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const unsigned int value = uiAcquireType;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned unsigned int*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fSortDist;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fRadius;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }
}
}   // namespace f4m_1406aeb60

// @f4 0x1406aec90
namespace f4m_1406aec90 {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct SaveStream;
void FUN_140009f10(SaveStream* stream, void* header);
void FUN_140d06bc0(SaveStream* stream, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_140d06e20(SaveStream* stream, void* value, uint32_t size, uint32_t alignment);

struct PlacedObjectData {
    void FUN_1406aec90(SaveStream* stream);

    uint64_t unk00;
    uint8_t header[8];
    TESBoundObject* object;
    float values[4];
};

// Loads the object reference and its four values from a save.
void PlacedObjectData::FUN_1406aec90(SaveStream* stream) {
    FUN_140009f10(stream, header);
    {
        uint32_t formID = 0;
        FUN_140d06bc0(stream, &formID);
        object = dynamic_cast<TESBoundObject*>(FUN_140152c90(formID));
    }
    FUN_140d06e20(stream, &values[0], 4, 4);
    FUN_140d06e20(stream, &values[1], 4, 4);
    FUN_140d06e20(stream, &values[2], 4, 4);
    FUN_140d06e20(stream, &values[3], 4, 4);
}
}   // namespace f4m_1406aec90

// @f4 0x1406aed60
namespace f4m_1406aed60 {
// Does nothing (an empty override or callback).
void FUN_1406aed60()
{
}
}   // namespace f4m_1406aed60

// @f4 0x1406aed70
namespace f4m_1406aed70 {
struct SourceObject
{
    uint8_t unk00[0x20];
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct ContainerObject
{
    void* vtable;
    uint8_t unk08[0x28];
    uint32_t unk30;
};

extern "C" uint64_t* FUN_1406aed70(ContainerObject* self, uint64_t* dest)
{
    ContainerObject* pSelf = self;
    SourceObject* pObj = (SourceObject*)*(void**)pSelf;

    if (pObj->unk30 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t val = pObj->unk20;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1406aed70

// @f4 0x1406aeda0
namespace f4m_1406aeda0 {
struct Object;
struct Type1_0;
struct Arg1;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	unsigned __int64 u20;
	char pad28[0x8];
	unsigned int u30;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* FUN_1406aeda0(Object* apThis, Arg1* apArg1)
{
	if (!apThis->p0->u30)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = (((unsigned __int64)apThis->p0->u30 * 3) << 4) + apThis->p0->u20;
	return apArg1;
}
}   // namespace f4m_1406aeda0

// @f4 0x1406aedd0
namespace f4m_1406aedd0 {
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143736150[];

struct BGSPackageDataObjectList;
struct IPackageData;

extern "C" {
    BGSPackageDataObjectList* FUN_142936c62(const IPackageData* apSource, int vfDelta, const void* pSrcType, const void* pTargetType, int isReference);
    void FUN_1406afeb0(void* pSrcArray, void* pDstArray);
}

// Layout of BGSPackageDataObjectList
struct BGSPackageDataObjectList {
    void* vtblLocation;               // 0x00
    void* vtblPackage;                // 0x08
    uint64_t nameAndFlags;            // 0x10
    void* iterInterface;              // 0x18
    BSTArrayHeapAllocator arrayAlloc; // 0x20
    BSTArrayBase arrayBase;           // 0x30
    uint32_t pad34;                   // 0x34
    float fRadius;                    // 0x38
};

// Layout from IPackageData subobject (+8)
struct IPackageData {
    void* vtblPackage;                // 0x00 (+0x08)
    uint64_t nameAndFlags;            // 0x08 (+0x10)
    void* iterInterface;              // 0x10 (+0x18)
    BSTArrayHeapAllocator arrayAlloc; // 0x18 (+0x20)
    BSTArrayBase arrayBase;           // 0x28 (+0x30)
    uint32_t pad2C;                   // 0x2C (+0x34)
    float fRadius;                    // 0x30 (+0x38)
};

// src: PDB 1.10.155  BGSPackageDataObjectList::Copy
void FUN_1406aedd0(IPackageData* thisPtr, const IPackageData* apSource)
{
    BGSPackageDataObjectList* source = FUN_142936c62(apSource, 0, DAT_143734e60, DAT_143736150, 0);
    if (source != nullptr)
    {
        FUN_1406afeb0(&source->arrayAlloc, &thisPtr->arrayAlloc);
        thisPtr->fRadius = source->fRadius;
    }
}
}   // namespace f4m_1406aedd0

// @f4 0x1406aeee0
namespace f4m_1406aeee0 {
enum CHUNK_ID { kCNAM = 'MANC' };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* data, unsigned int size);
    bool NextChunk();
};

class IAITarget
{
public:
    virtual ~IAITarget();
};

class IPackageData
{
public:
    virtual void Load(TESFile* file) = 0;
};

template <class T>
class BGSNamedPackageData : public T, public IPackageData
{
public:
    void Load(TESFile* file) override;

private:
    const char* name;
};

struct ObjectListItem;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget>
{
public:
    void Load(TESFile* file) override;

private:
    void* typeCheck;
    BSTArray<ObjectListItem> objects;
    float value;
};

// src: PC_PDB_2019 0x1406aeee0
void BGSPackageDataObjectList::Load(TESFile* file)
{
    BGSNamedPackageData<IAITarget>::Load(file);
    if (file->GetTESChunk() == kCNAM) {
        float chunkValue;
        memset(&chunkValue, 0, sizeof(chunkValue));
        file->GetChunkData(&chunkValue, sizeof(chunkValue));
        file->NextChunk();
        value = chunkValue;
    }
}
}   // namespace f4m_1406aeee0

// @f4 0x1406aef40
namespace f4m_1406aef40 {
// src: RTTI .?AVBGSPackageDataObjectList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataObjectList {
public:
    virtual void FUN_1406aef40();  // vtable slot 1
    virtual void FUN_1406af7c0();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataObjectList::FUN_1406aef40()
{
}
}   // namespace f4m_1406aef40
