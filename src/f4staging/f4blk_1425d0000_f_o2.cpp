// src/f4staging/f4blk_1425d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1425df270
namespace f4m_1425df270 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1425df270(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_1425df270

// @f4 0x1425df280
namespace f4m_1425df280 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425df280(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425df280

// @f4 0x1425df290
namespace f4m_1425df290 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425df290(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425df290

// @f4 0x1425df2a0
namespace f4m_1425df2a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df2a0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df2a0

// @f4 0x1425df2d0
namespace f4m_1425df2d0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df2d0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df2d0

// @f4 0x1425df300
namespace f4m_1425df300 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df300(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df300

// @f4 0x1425df330
namespace f4m_1425df330 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df330(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df330

// @f4 0x1425df360
namespace f4m_1425df360 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df360(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df360

// @f4 0x1425df390
namespace f4m_1425df390 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df390(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df390

// @f4 0x1425df3c0
namespace f4m_1425df3c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425df3c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425df3c0

// @f4 0x1425df400
namespace f4m_1425df400 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425df400(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425df400

// @f4 0x1425df440
namespace f4m_1425df440 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425df440(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425df440

// @f4 0x1425df4a0
namespace f4m_1425df4a0 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425df4a0(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425df4a0

// @f4 0x1425df500
namespace f4m_1425df500 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df500(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df500

// @f4 0x1425df530
namespace f4m_1425df530 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df530(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df530

// @f4 0x1425df560
namespace f4m_1425df560 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint8_t unknown18[72];
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint8_t unknown78[40];
    uint64_t fielda0;
    uint64_t fielda8;
    uint64_t fieldb0;
    uint8_t unknownb8[48];
    uint64_t fielde8;
    uint64_t fieldf0;
    uint64_t fieldf8;
};

void FUN_1425df560(ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->fielde8;
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        typed1->fielde8 = static_cast<uint64_t>(0);
        typed1->fieldf0 = static_cast<uint64_t>(0);
        typed1->fieldf8 = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = typed1->fielda0;
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        typed1->fielda0 = static_cast<uint64_t>(0);
        typed1->fielda8 = static_cast<uint64_t>(0);
        typed1->fieldb0 = static_cast<uint64_t>(0);
    }
    const uint64_t value931 = typed1->field60;
    if (!(value931 == 0)) {
        DAT_1465a34c0(value931);
        typed1->field60 = static_cast<uint64_t>(0);
        typed1->field68 = static_cast<uint64_t>(0);
        typed1->field70 = static_cast<uint64_t>(0);
    }
    const uint64_t value1201 = typed1->field0;
    if (!(value1201 == 0)) {
        DAT_1465a34c0(value1201);
        typed1->field0 = static_cast<uint64_t>(0);
        typed1->field8 = static_cast<uint64_t>(0);
        typed1->field10 = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1425df560

// @f4 0x1425df600
namespace f4m_1425df600 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425df600(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df600

// @f4 0x1425df630
namespace f4m_1425df630 {
struct RefCountBase_1425df630
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long uses;
    volatile long weaks;
};

struct SharedPtr_1425df630
{
    RefCountBase_1425df630* m_rep;
    ~SharedPtr_1425df630()
    {
        RefCountBase_1425df630* rep = m_rep;
        if (rep)
        {
            if (_InterlockedDecrement(&rep->uses) == 0)
            {
                rep->Destroy();
                if (_InterlockedDecrement(&rep->weaks) == 0)
                    rep->DeleteThis();
            }
        }
    }
};

class Object_FUN_1425df630;
void FUN_1425dfd90(Object_FUN_1425df630* self);

class ObjectState_1425df630
{
public:
    ~ObjectState_1425df630() {}

    void* m_field0;
    SharedPtr_1425df630 m_ptr;
};

class Object_FUN_1425df630 : public ObjectState_1425df630
{
public:
    ~Object_FUN_1425df630();
};

Object_FUN_1425df630::~Object_FUN_1425df630()
{
    FUN_1425dfd90(this);
}
}   // namespace f4m_1425df630

// @f4 0x1425df730
namespace f4m_1425df730 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI CallbackWrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteCallbackWrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1425df730

// @f4 0x1425df760
namespace f4m_1425df760 {
struct DispatchReleaser1425df760 { const void* dispatch; };
extern const char DAT_143038348[];
void FUN_140003110(DispatchReleaser1425df760* self);

DispatchReleaser1425df760* FUN_1425df760(DispatchReleaser1425df760* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425df760

// @f4 0x1425df7a0
namespace f4m_1425df7a0 {
// Does nothing (an empty override or callback).
void FUN_1425df7a0()
{
}
}   // namespace f4m_1425df7a0

// @f4 0x1425df7b0
namespace f4m_1425df7b0 {
// Does nothing (an empty override or callback).
void FUN_1425df7b0()
{
}
}   // namespace f4m_1425df7b0

// @f4 0x1425df7c0
namespace f4m_1425df7c0 {
class CallbackWrapper_1425df7c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425df7c0Ptr
{
public:
    ~CallbackWrapper_1425df7c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425df7c0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425df7c0*);
};

CallbackWrapper_1425df7c0Ptr FUN_1425de230(const CallbackWrapper_1425df7c0& source);
FUN_142590ef0 FUN_1425dea10(CallbackWrapper_1425df7c0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425df7c0.
class CallbackWrapper_1425df7c0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1425df7c0
FUN_142590ef0 CallbackWrapper_1425df7c0::Clone() const
{
    return FUN_1425dea10(FUN_1425de230(*this));
}
}   // namespace f4m_1425df7c0

// @f4 0x1425df820
namespace f4m_1425df820 {
class CallbackWrapper_1425df820;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425df820Ptr
{
public:
    ~CallbackWrapper_1425df820Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425df820* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425df820*);
};

CallbackWrapper_1425df820Ptr FUN_1425de3a0(const CallbackWrapper_1425df820& source);
FUN_142590ef0 FUN_1425dea70(CallbackWrapper_1425df820Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425df820.
class CallbackWrapper_1425df820
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1425df820
FUN_142590ef0 CallbackWrapper_1425df820::Clone() const
{
    return FUN_1425dea70(FUN_1425de3a0(*this));
}
}   // namespace f4m_1425df820

// @f4 0x1425df890
namespace f4m_1425df890 {
struct Target_1425df890
{
    uint8_t unk00[0x100];
    uint8_t member; // 0x100
};

struct Object_1425df890
{
    uint8_t* FUN_1425df890() const;

    Target_1425df890* target; // 0x00
};

// The address of the target's member at 0x100.
uint8_t* Object_1425df890::FUN_1425df890() const
{
    return &target->member;
}
}   // namespace f4m_1425df890

// @f4 0x1425df8a0
namespace f4m_1425df8a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425df8a0(Obj* self) { return (Obj*)((char*)self + 0xea8); }
}   // namespace f4m_1425df8a0

// @f4 0x1425df8b0
namespace f4m_1425df8b0 {
struct Target_1425df8b0
{
    uint8_t unk00[0xEA8];
    uint8_t member; // 0xEA8
};

struct Object_1425df8b0
{
    uint8_t* FUN_1425df8b0() const;

    Target_1425df8b0* target; // 0x00
};

// The address of the target's member at 0xEA8.
uint8_t* Object_1425df8b0::FUN_1425df8b0() const
{
    return &target->member;
}
}   // namespace f4m_1425df8b0

// @f4 0x1425df8c0
namespace f4m_1425df8c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425df8c0(Obj* self) { return (Obj*)((char*)self + 0x5a8); }
}   // namespace f4m_1425df8c0

// @f4 0x1425df8d0
namespace f4m_1425df8d0 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x10];
    Item* first;
    char unknown018[0x8];
    Item* other;
    char unknown028[0x8];
    Item storage;

    Item* FUN_1425df8d0();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_1425df8d0()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_1425df8d0

// @f4 0x1425df8e0
namespace f4m_1425df8e0 {
struct Node
{
    void* unk00;
    void* unk08;
    void* current;
    void* unk18;
    void* last;
    void* unk28;
    void* fallback;
};

struct Holder
{
    Node* view;
};

// FUN_1425df8e0: 22 bytes. No name is bound to this address in the symbol map.
void* FUN_1425df8e0(Holder* self){Node* view=self->view; void* cur=view->current; if((char*)view->last-(char*)cur) return cur; return &view->fallback;}
}   // namespace f4m_1425df8e0

// @f4 0x1425df900
namespace f4m_1425df900 {
namespace StringAccess_1425df900
{
    struct StringStorage
    {
        const char* begin;
        const char* end;
        const char* limit;
        void* allocator;
        char inlineText;
    };

    class StringOwner;
    struct StringOwnerHandle
    {
        const StringOwner* owner;
    };

    const size_t TextStorageOffset = 0x15e0;
}

// src: reasoned from selection between the backing range and inline text
const char* FUN_1425df900(const StringAccess_1425df900::StringOwnerHandle& handle)
{
    using namespace StringAccess_1425df900;
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(handle.owner);
    const StringStorage& text = *reinterpret_cast<const StringStorage*>(owner + TextStorageOffset);
    const ptrdiff_t capacity = text.limit - text.begin;
    if (capacity != 0)
        return text.begin;
    return &text.inlineText;
}
}   // namespace f4m_1425df900

// @f4 0x1425df920
namespace f4m_1425df920 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x58];
    Item* first;
    char unknown060[0x8];
    Item* other;
    char unknown070[0x8];
    Item storage;

    Item* FUN_1425df920();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_1425df920()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_1425df920

// @f4 0x1425df930
namespace f4m_1425df930 {
// rewrite: subeq (insights hand-0x140cc8440)

// src: PC_PDB_2019 0x1425df930 (declaration types; members are read and written at byte offsets)

uint64_t FUN_1425df930(uint8_t* a0)
{
    if (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x68) - *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x58) != 0) {
        return *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x58);
    } else {
        return (*(uint64_t*)(a0) + (uint64_t)0x78);
    }
}
}   // namespace f4m_1425df930

// @f4 0x1425df950
namespace f4m_1425df950 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425df950(Obj* self) { return (Obj*)((char*)self + 0x1aae8); }
}   // namespace f4m_1425df950

// @f4 0x1425df960
namespace f4m_1425df960 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425df960(Obj* self) { return (Obj*)((char*)self + 0xd78); }
}   // namespace f4m_1425df960

// @f4 0x1425df970
namespace f4m_1425df970 {
struct Target_1425df970
{
    uint8_t unk00[0xD78];
    uint8_t member; // 0xD78
};

struct Object_1425df970
{
    uint8_t* FUN_1425df970() const;

    Target_1425df970* target; // 0x00
};

// The address of the target's member at 0xD78.
uint8_t* Object_1425df970::FUN_1425df970() const
{
    return &target->member;
}
}   // namespace f4m_1425df970

// @f4 0x1425df980
namespace f4m_1425df980 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x578];
    Item* first;
    char unknown580[0x8];
    Item* other;
    char unknown590[0x8];
    Item storage;

    Item* FUN_1425df980();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_1425df980()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_1425df980

// @f4 0x1425df9a0
namespace f4m_1425df9a0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1425df9a0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425df9a0

// @f4 0x1425df9b0
namespace f4m_1425df9b0 {
namespace StringAccess_1425df9b0
{
    struct StringStorage
    {
        const char* begin;
        const char* end;
        const char* limit;
        void* allocator;
        char inlineText;
    };

    class StringOwner;
    struct StringOwnerHandle
    {
        const StringOwner* owner;
    };

    const size_t TextStorageOffset = 0x578;
}

// src: reasoned from selection between the backing range and inline text
const char* FUN_1425df9b0(const StringAccess_1425df9b0::StringOwnerHandle& handle)
{
    using namespace StringAccess_1425df9b0;
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(handle.owner);
    const StringStorage& text = *reinterpret_cast<const StringStorage*>(owner + TextStorageOffset);
    const ptrdiff_t capacity = text.limit - text.begin;
    if (capacity != 0)
        return text.begin;
    return &text.inlineText;
}
}   // namespace f4m_1425df9b0

// @f4 0x1425df9d0
namespace f4m_1425df9d0 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x15e0];
    Item* first;
    char unknown15e8[0x8];
    Item* other;
    char unknown15f8[0x8];
    Item storage;

    Item* FUN_1425df9d0();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_1425df9d0()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_1425df9d0

// @f4 0x1425df9f0
namespace f4m_1425df9f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425df9f0(Obj* self) { return (Obj*)((char*)self + 0x578); }
}   // namespace f4m_1425df9f0

// @f4 0x1425dfa00
namespace f4m_1425dfa00 {
struct Target_1425dfa00
{
    uint8_t unk00[0x578];
    uint8_t member; // 0x578
};

struct Object_1425dfa00
{
    uint8_t* FUN_1425dfa00() const;

    Target_1425dfa00* target; // 0x00
};

// The address of the target's member at 0x578.
uint8_t* Object_1425dfa00::FUN_1425dfa00() const
{
    return &target->member;
}
}   // namespace f4m_1425dfa00

// @f4 0x1425dfa10
namespace f4m_1425dfa10 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0xa0];
    Item* first;
    char unknown0a8[0x8];
    Item* other;
    char unknown0b8[0x8];
    Item storage;

    Item* FUN_1425dfa10();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_1425dfa10()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_1425dfa10

// @f4 0x1425dfa30
namespace f4m_1425dfa30 {
namespace StringAccess_1425dfa30
{
    struct StringStorage
    {
        const char* begin;
        const char* end;
        const char* limit;
        void* allocator;
        char inlineText;
    };

    class StringOwner;
    struct StringOwnerHandle
    {
        const StringOwner* owner;
    };

    const size_t TextStorageOffset = 0xa0;
}

// src: reasoned from selection between the backing range and inline text
const char* FUN_1425dfa30(const StringAccess_1425dfa30::StringOwnerHandle& handle)
{
    using namespace StringAccess_1425dfa30;
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(handle.owner);
    const StringStorage& text = *reinterpret_cast<const StringStorage*>(owner + TextStorageOffset);
    const ptrdiff_t capacity = text.limit - text.begin;
    if (capacity != 0)
        return text.begin;
    return &text.inlineText;
}
}   // namespace f4m_1425dfa30

// @f4 0x1425dfa50
namespace f4m_1425dfa50 {
struct Object_1425dfa50
{
    bool FUN_1425dfa50() const;

    uint8_t unk00[0x70];
    void* value; // 0x70
};

// Compares the field with zero.
bool Object_1425dfa50::FUN_1425dfa50() const
{
    return value != NULL;
}
}   // namespace f4m_1425dfa50

// @f4 0x1425dfa60
namespace f4m_1425dfa60 {
// An object with a pointer at +0x70.
struct Target_1425dfa60
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* m_pointer;  // 70
};

// An object holding a pointer to such an object at +0.
struct TargetRef_1425dfa60
{
	Target_1425dfa60* m_target;  // 00

	bool FUN_1425dfa60() const;
};

// True when the target's pointer at +0x70 is set.
bool TargetRef_1425dfa60::FUN_1425dfa60() const
{
	return m_target->m_pointer != 0;
}
}   // namespace f4m_1425dfa60

// @f4 0x1425dfa70
namespace f4m_1425dfa70 {
// FUN_1425dfa70: whether the 64-bit count at +0x590 is above zero.
// src: reasoned (name unknown)
struct Object_1425dfa70 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t count;  // 590

    bool FUN_1425dfa70();
};

bool Object_1425dfa70::FUN_1425dfa70()
{
    return count > 0;
}
}   // namespace f4m_1425dfa70

// @f4 0x1425dfa80
namespace f4m_1425dfa80 {
struct FUN_1425dfa80_Data
{
    uint8_t  unk000[0x590];
    uint64_t length; // 0x590
};

// Reasoned: whether the referenced data has a nonzero length.
struct FUN_1425dfa80_Ref
{
    FUN_1425dfa80_Data* data;
    bool FUN_1425dfa80() const;
};

bool FUN_1425dfa80_Ref::FUN_1425dfa80() const
{
    return data->length > 0;
}
}   // namespace f4m_1425dfa80

// @f4 0x1425dfa90
namespace f4m_1425dfa90 {
uint32_t FUN_1425dfa90(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x634);
}
}   // namespace f4m_1425dfa90

// @f4 0x1425dfaa0
namespace f4m_1425dfaa0 {
// Reasoned: atomically reads the flag (0x15d0) and returns whether it is set.
struct FUN_1425dfaa0_Object
{
    bool FUN_1425dfaa0();

    uint8_t       unk00[0x15d0];
    volatile long flag; // 0x15d0
};

bool FUN_1425dfaa0_Object::FUN_1425dfaa0()
{
    return _InterlockedOr(&flag, 0) != 0;
}
}   // namespace f4m_1425dfaa0

// @f4 0x1425dfad0
namespace f4m_1425dfad0 {
// FUN_1425dfad0: whether the 64-bit count at +0x18 is above zero.
// src: reasoned (name unknown)
struct Object_1425dfad0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t count;  // 18

    bool FUN_1425dfad0();
};

bool Object_1425dfad0::FUN_1425dfad0()
{
    return count > 0;
}
}   // namespace f4m_1425dfad0

// @f4 0x1425dfae0
namespace f4m_1425dfae0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1425dfae0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1425dfae0() const
{
    return current - start != 0;
}
}   // namespace f4m_1425dfae0

// @f4 0x1425dfd60
namespace f4m_1425dfd60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_1425dfaf0(unsigned __int64, unsigned __int64, Object*, unsigned __int64, unsigned int);

unsigned __int64 FUN_1425dfd60(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1425dfaf0(apThis->u0, auiArg1, apThis, auiArg2, 0);
	return auiArg1;
}
}   // namespace f4m_1425dfd60

// @f4 0x1425dfe60
namespace f4m_1425dfe60 {
class CallbackWrapper_1425dfe60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425dfe60Ptr
{
public:
    ~CallbackWrapper_1425dfe60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425dfe60* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425dfe60*);
};

CallbackWrapper_1425dfe60Ptr FUN_1425de2d0(CallbackWrapper_1425dfe60& source);
FUN_142590ef0 FUN_1425dea10(CallbackWrapper_1425dfe60Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfe60.
class CallbackWrapper_1425dfe60
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x1425dfe60
FUN_142590ef0 CallbackWrapper_1425dfe60::MakePtr()
{
    return FUN_1425dea10(FUN_1425de2d0(*this));
}
}   // namespace f4m_1425dfe60

// @f4 0x1425dfec0
namespace f4m_1425dfec0 {
class CallbackWrapper_1425dfec0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425dfec0Ptr
{
public:
    ~CallbackWrapper_1425dfec0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425dfec0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425dfec0*);
};

CallbackWrapper_1425dfec0Ptr FUN_1425de440(CallbackWrapper_1425dfec0& source);
FUN_142590ef0 FUN_1425dea70(CallbackWrapper_1425dfec0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfec0.
class CallbackWrapper_1425dfec0
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x1425dfec0
FUN_142590ef0 CallbackWrapper_1425dfec0::MakePtr()
{
    return FUN_1425dea70(FUN_1425de440(*this));
}
}   // namespace f4m_1425dfec0

// @f4 0x1425dfff0
namespace f4m_1425dfff0 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425dfff0(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425dfff0
