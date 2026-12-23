// src/f4staging/f4blk_1413a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413a4010
namespace f4m_1413a4010 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4010(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 14, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4010

// @f4 0x1413a4090
namespace f4m_1413a4090 {
class ScriptObjectType {
public:
    virtual ~ScriptObjectType();
    volatile long referenceCount;
};

class ScriptVirtualMachine;

union ScriptTypeInfo {
    uintptr_t value;
    uint32_t primitive;
};

ScriptTypeInfo* FUN_1426fcb40(ScriptTypeInfo* result, ScriptObjectType** type, bool isArray);

// src: reasoned name from looking up an object type for form type 0x51.
ScriptTypeInfo* ResolveScriptObjectType51(ScriptTypeInfo* result, ScriptVirtualMachine* machine)
{
    ScriptObjectType* objectType = nullptr;
    typedef bool (*GetObjectType)(ScriptVirtualMachine*, uint32_t, ScriptObjectType**);
    GetObjectType* dispatch = *reinterpret_cast<GetObjectType**>(machine);

    ScriptTypeInfo objectInfo;
    ScriptTypeInfo fallback;
    const ScriptTypeInfo* info;
    if (dispatch[9](machine, 0x51, &objectType)) {
        info = FUN_1426fcb40(&objectInfo, &objectType, false);
    } else {
        fallback.value = 0;
        fallback.primitive = 1;
        info = &fallback;
    }

    ScriptObjectType* reference = objectType;
    *result = *info;
    if (reference && _InterlockedDecrement(&reference->referenceCount) == 0) {
        delete reference;
    }
    return result;
}
}   // namespace f4m_1413a4090

// @f4 0x1413a4110
namespace f4m_1413a4110 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4110(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 45, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4110

// @f4 0x1413a4190
namespace f4m_1413a4190 {
struct ObjectType
{
    virtual void Destroy(uint32_t flags);
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            Destroy(1);
    }
};

struct ObjectTypePtr
{
    ObjectType* pointer;

    void Release()
    {
        ObjectType* type = pointer;
        if (type)
            type->Release();
    }
};

struct ScriptType
{
    union
    {
        uint64_t value;
        uint32_t primitive;
    };

    explicit ScriptType(uint32_t kind) : value(0)
    {
        primitive = kind;
    }
};

struct TypeRegistry
{
    typedef bool (*FindType)(TypeRegistry*, uint32_t, ObjectTypePtr*);
    static const size_t FindTypeSlot = 0x48 / sizeof(FindType);
    const FindType* vtable;

    bool Find(uint32_t formType, ObjectTypePtr* result)
    {
        return vtable[FindTypeSlot](this, formType, result);
    }
};

ScriptType FUN_1426fcb40(const ObjectTypePtr& type, bool isArray);

ScriptType FUN_1413a4190(TypeRegistry* registry)
{
    ObjectTypePtr registeredType = { 0 };
    ScriptType result = registry->Find(0x1d, &registeredType)
        ? FUN_1426fcb40(registeredType, false)
        : ScriptType(1);
    registeredType.Release();
    return result;
}
}   // namespace f4m_1413a4190

// @f4 0x1413a4210
namespace f4m_1413a4210 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4210(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 43, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4210

// @f4 0x1413a4290
namespace f4m_1413a4290 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4290(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 82, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4290

// @f4 0x1413a4310
namespace f4m_1413a4310 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4310(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 17, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4310

// @f4 0x1413a4390
namespace f4m_1413a4390 {
struct ObjectType
{
    virtual void Destroy(uint32_t flags);
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            Destroy(1);
    }
};

struct ObjectTypePtr
{
    ObjectType* pointer;

    void Release()
    {
        ObjectType* type = pointer;
        if (type)
            type->Release();
    }
};

struct ScriptType
{
    union
    {
        uint64_t value;
        uint32_t primitive;
    };

    explicit ScriptType(uint32_t kind) : value(0)
    {
        primitive = kind;
    }
};

struct TypeRegistry
{
    typedef bool (*FindType)(TypeRegistry*, uint32_t, ObjectTypePtr*);
    static const size_t FindTypeSlot = 0x48 / sizeof(FindType);
    const FindType* vtable;

    bool Find(uint32_t formType, ObjectTypePtr* result)
    {
        return vtable[FindTypeSlot](this, formType, result);
    }
};

ScriptType FUN_1426fcb40(const ObjectTypePtr& type, bool isArray);

ScriptType FUN_1413a4390(TypeRegistry* registry)
{
    ObjectTypePtr registeredType = { 0 };
    ScriptType result = registry->Find(0x19, &registeredType)
        ? FUN_1426fcb40(registeredType, false)
        : ScriptType(1);
    registeredType.Release();
    return result;
}
}   // namespace f4m_1413a4390

// @f4 0x1413a4410
namespace f4m_1413a4410 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4410(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 14, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4410

// @f4 0x1413a4490
namespace f4m_1413a4490 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4490(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 45, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4490

// @f4 0x1413a4510
namespace f4m_1413a4510 {
struct ReadObject
{
    virtual ~ReadObject();
    long references;
};

struct ObjectSource
{
    enum { kReadSlot = 9 };
    void** dispatch;

    bool Read(unsigned property, ReadObject*& object)
    {
        typedef bool (*ReadFunction)(ObjectSource*, unsigned, ReadObject*&);
        return reinterpret_cast<ReadFunction>(dispatch[kReadSlot])(this, property, object);
    }
};

struct PropertyValue
{
    struct EmptyValue
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t taggedObject;
        EmptyValue empty;
    };

    void SetEmpty()
    {
        taggedObject = 0;
        empty.kind = 1;
    }
};

PropertyValue* FUN_1426fcb40(PropertyValue* result, ReadObject* const& object, bool useAlternateType);

PropertyValue* FUN_1413a4510(PropertyValue* result, ObjectSource* source)
{
    ReadObject* object = 0;
    PropertyValue value;
    PropertyValue emptyValue;
    PropertyValue* selected;
    if (source->Read(0x1d, object))
    {
        selected = FUN_1426fcb40(&value, object, false);
    }
    else
    {
        emptyValue.SetEmpty();
        selected = &emptyValue;
    }

    ReadObject* retainedObject = object;
    *result = *selected;
    if (retainedObject && _InterlockedDecrement(&retainedObject->references) == 0)
        delete retainedObject;
    return result;
}
}   // namespace f4m_1413a4510

// @f4 0x1413a4590
namespace f4m_1413a4590 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4590(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 43, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4590

// @f4 0x1413a4610
namespace f4m_1413a4610 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a4610(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 17, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a4610

// @f4 0x1413a4690
namespace f4m_1413a4690 {
void FUN_1413a39d0(void* apThis);

void* FUN_1413a4690(void* apThis)
{
	FUN_1413a39d0(apThis);
	return apThis;
}
}   // namespace f4m_1413a4690

// @f4 0x1413a46b0
namespace f4m_1413a46b0 {
void FUN_1426f0fb0(void* a, void* b);

struct Entry
{
    uint64_t unk00;   
    uint64_t unk08;   
};

Entry* FUN_1413a46b0(void* self, Entry* entry)
{
    entry->unk00 = 0;
    *(uint32_t*)&entry->unk00 = 0;
    entry->unk08 = 0;
    FUN_1426f0fb0(entry, self);
    return entry;
}
}   // namespace f4m_1413a46b0

// @f4 0x1413a4700
namespace f4m_1413a4700 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4700_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4700_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4700(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x19, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4700

// @f4 0x1413a4760
namespace f4m_1413a4760 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4760_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4760_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4760(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x41, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4760

// @f4 0x1413a47c0
namespace f4m_1413a47c0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a47c0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a47c0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a47c0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x6, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a47c0

// @f4 0x1413a4820
namespace f4m_1413a4820 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4820_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4820_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4820(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x7f, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4820

// @f4 0x1413a4880
namespace f4m_1413a4880 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4880_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4880_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4880(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0xf, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4880

// @f4 0x1413a48e0
namespace f4m_1413a48e0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a48e0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a48e0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a48e0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x4, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a48e0

// @f4 0x1413a4940
namespace f4m_1413a4940 {
struct Self_1413a4940;

int FUN_1404de1a0(Self_1413a4940* self);
void** FUN_1426ef0f0(Self_1413a4940* self);
void* FUN_1426ec110(void* object);

class Service_1413a4940
{
public:
    virtual void v0();
    virtual bool Query(uint32_t flags, void* arg);
};

extern Service_1413a4940* DAT_14671e578;

bool FUN_1413a4940(Self_1413a4940* self)
{
    bool ready = FUN_1404de1a0(self) == 1;
    if (ready) {
        void* object = *FUN_1426ef0f0(self);
        ready = object && DAT_14671e578->Query(0x80, FUN_1426ec110(object));
    }
    if (ready)
        return true;
    return false;
}
}   // namespace f4m_1413a4940

// @f4 0x1413a49a0
namespace f4m_1413a49a0 {
struct Requester;
struct Holder;
struct Item;
struct Handler;

extern "C" {
int FUN_1404de1a0(Requester* requester);
Holder* FUN_1426ef0f0(Requester* requester);
Item* FUN_1426ec110(Item* item);
extern Handler* DAT_14671e578;
}

struct Holder {
    Item* item;
};

typedef bool (*HandlerFn)(Handler* handler, int index, Item* item);

struct HandlerVtable {
    HandlerFn reserved;
    HandlerFn handle;
};

struct Handler {
    HandlerVtable* vtable;
};

// FUN_1413a49a0: checks whether the requester may dispatch an item to the handler.
bool FUN_1413a49a0(Requester* requester) {
    bool permitted = FUN_1404de1a0(requester) == 1;
    const bool* flag = &permitted;
    if (*flag) {
        Holder* holder = FUN_1426ef0f0(requester);
        Item* item = holder->item;
        if (item != nullptr) {
            HandlerVtable* vtable = DAT_14671e578->vtable;
            Item* found = FUN_1426ec110(item);
            if (vtable->handle(DAT_14671e578, 0x5f, found)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1413a49a0

// @f4 0x1413a4a00
namespace f4m_1413a4a00 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4a00_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4a00_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4a00(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x9, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4a00

// @f4 0x1413a4a60
namespace f4m_1413a4a60 {
struct ScriptValue;
struct ScriptObject;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t type, ScriptObjectType* objectType);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* DAT_14671e578;
uint32_t FUN_1404de1a0(const ScriptValue* value);
ScriptObject* const* FUN_1426ef0f0(const ScriptValue* value);
ScriptObjectType* FUN_1426ec110(ScriptObject* object);

inline bool IsObject(const ScriptValue* value)
{
    return FUN_1404de1a0(value) == 1 ? true : false;
}

bool FUN_1413a4a60(const ScriptValue* value)
{
    const bool isObject = IsObject(value);
    if (!isObject)
        return isObject;

    ScriptObject* object = *FUN_1426ef0f0(value);
    if (object)
    {
        const ScriptRegistryDispatch* dispatch = DAT_14671e578->dispatch;
        ScriptObjectType* type = FUN_1426ec110(object);
        if (dispatch->hasType(DAT_14671e578, 0x65, type))
            return true;
    }
    return false;
}
}   // namespace f4m_1413a4a60

// @f4 0x1413a4ac0
namespace f4m_1413a4ac0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4ac0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4ac0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4ac0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x15, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4ac0

// @f4 0x1413a4b20
namespace f4m_1413a4b20 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4b20_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4b20_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4b20(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x19, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4b20

// @f4 0x1413a4b80
namespace f4m_1413a4b80 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4b80_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4b80_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4b80(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x53, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4b80

// @f4 0x1413a4be0
namespace f4m_1413a4be0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4be0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4be0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4be0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0xe, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4be0

// @f4 0x1413a4c40
namespace f4m_1413a4c40 {
struct ScriptObject;

struct ScriptVM
{
    virtual void Unk00();
    virtual bool Call(int unk, uint64_t handle);
};

extern ScriptVM* DAT_14671e578;

int FUN_1404de1a0();
ScriptObject** FUN_1426ef0f0(void* a1);
uint64_t FUN_1426ec110(ScriptObject* object);

// Checks a VM flag, then asks the VM to validate the handle of the script object.
bool FUN_1413a4c40(void* a1)
{
    bool result = (FUN_1404de1a0() == 1);
    if (result)
    {
        ScriptObject* object = *FUN_1426ef0f0(a1);
        result = object && DAT_14671e578->Call(0, FUN_1426ec110(object));
    }
    if (!result)
        return false;
    return true;
}
}   // namespace f4m_1413a4c40

// @f4 0x1413a4ca0
namespace f4m_1413a4ca0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4ca0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4ca0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4ca0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x51, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4ca0

// @f4 0x1413a4d00
namespace f4m_1413a4d00 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a4d00_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a4d00_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a4d00(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x40, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a4d00

// @f4 0x1413a4d60
namespace f4m_1413a4d60 {
class Service_1413a4d60
{
public:
    virtual void Unknown00();
    virtual bool Handle(uint32_t id, void* arg);    // slot 1
};

extern Service_1413a4d60* DAT_14671e578;

struct Item_1413a4d60;

struct Owner_1413a4d60
{
    bool FUN_1413a4d60();
    bool IsReady();
};

int FUN_1404de1a0(Owner_1413a4d60* self);
Item_1413a4d60** FUN_1426ef0f0(Owner_1413a4d60* self);
void* FUN_1426ec110(Item_1413a4d60* item);

bool Owner_1413a4d60::IsReady() { return FUN_1404de1a0(this) == 1; }
bool Owner_1413a4d60::FUN_1413a4d60()
{
    bool ready = FUN_1404de1a0(this) == 1;
    Item_1413a4d60** slot = ready ? FUN_1426ef0f0(this) : 0;
    if (ready && *slot && DAT_14671e578->Handle(0x11, FUN_1426ec110(*slot)))
        return true;
    return false;
}
}   // namespace f4m_1413a4d60

// @f4 0x1413a4e20
namespace f4m_1413a4e20 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 98 as "ActorValue".  src: STRING "ActorValue"
void FUN_1413a4e20(Holder* holder)
{
    holder->sink->Report(98, "ActorValue");
}
}   // namespace f4m_1413a4e20

// @f4 0x1413a4e40
namespace f4m_1413a4e40 {
// Does nothing (an empty override or callback).
void FUN_1413a4e40()
{
}
}   // namespace f4m_1413a4e40

// @f4 0x1413a4e50
namespace f4m_1413a4e50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1413a4e50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413a4e50

// @f4 0x1413a4e60
namespace f4m_1413a4e60 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413a4e60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a4e60

// @f4 0x1413a4ef0
namespace f4m_1413a4ef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413a4ef0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413a4ef0

// @f4 0x1413a4f10
namespace f4m_1413a4f10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413a4f10(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413a4f10

// @f4 0x1413a4f40
namespace f4m_1413a4f40 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 48 as "Potion".  src: STRING "Potion"
void FUN_1413a4f40(Holder* holder)
{
    holder->sink->Report(48, "Potion");
}
}   // namespace f4m_1413a4f40
