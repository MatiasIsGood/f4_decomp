// src/f4staging/f4blk_142650000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x142653000
namespace f4m_142653000 {
// src: PDB 1.10.155

struct UniquePtr_142653000 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142653000() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142653000& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142653000() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142653000 {
    uint8_t data[0x428];
};

struct BaseA_142653000 { int a; };
struct BaseB_142653000 { int b; };
struct TargetObj_142653000 : BaseA_142653000, BaseB_142653000 {};

struct CallbackBind_142653000 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142653000 up;
    void* arg2;
    Arg3_142653000 arg3;
    TargetObj_142653000* obj;
    void (TargetObj_142653000::*fn)(void*, UniquePtr_142653000&, void*, const Arg3_142653000&);

    void Call();
};

void CallbackBind_142653000::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142653000 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142653000

// @f4 0x142653090
namespace f4m_142653090 {
// src: PDB 1.10.155

struct UniquePtr_142653090 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142653090() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142653090& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142653090() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142653090 {
    uint8_t data[0x428];
};

struct BaseA_142653090 { int a; };
struct BaseB_142653090 { int b; };
struct TargetObj_142653090 : BaseA_142653090, BaseB_142653090 {};

struct CallbackBind_142653090 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142653090 up;
    void* arg2;
    Arg3_142653090 arg3;
    TargetObj_142653090* obj;
    void (TargetObj_142653090::*fn)(void*, UniquePtr_142653090&, void*, const Arg3_142653090&);

    void Call();
};

void CallbackBind_142653090::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142653090 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142653090

// @f4 0x142653120
namespace f4m_142653120 {
extern "C" void FUN_142652be0(void* self);

struct Cls_142653120 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x108];
};

extern "C" void FUN_142653120(Cls_142653120* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            FUN_142652be0(p);
            ++i;
            p += 0x128;
        } while (i < self->count);
    }
}
}   // namespace f4m_142653120

// @f4 0x142653170
namespace f4m_142653170 {
class CallbackBind_142653170;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142653170Ptr
{
public:
    ~CallbackBind_142653170Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653170* m_ptr;
    void (*m_deleter)(CallbackBind_142653170*);
};

CallbackBind_142653170Ptr FUN_1426512d0(const CallbackBind_142653170& source);
FUN_1425bdce0 FUN_142651c10(CallbackBind_142653170Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142653170.
class CallbackBind_142653170
{
public:
    virtual FUN_1425bdce0 Clone() const;
};

// src: PDB 1.10.155 0x142653170
FUN_1425bdce0 CallbackBind_142653170::Clone() const
{
    return FUN_142651c10(FUN_1426512d0(*this));
}
}   // namespace f4m_142653170

// @f4 0x1426531d0
namespace f4m_1426531d0 {
class CallbackBind_1426531d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142652910
{
public:
    ~FUN_142652910();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426531d0Ptr
{
public:
    ~CallbackBind_1426531d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426531d0* m_ptr;
    void (*m_deleter)(CallbackBind_1426531d0*);
};

CallbackBind_1426531d0Ptr FUN_142651360(const CallbackBind_1426531d0& source);
FUN_142652910 FUN_142651c70(CallbackBind_1426531d0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426531d0.
class CallbackBind_1426531d0
{
public:
    virtual FUN_142652910 Clone() const;
};

// src: PDB 1.10.155 0x1426531d0
FUN_142652910 CallbackBind_1426531d0::Clone() const
{
    return FUN_142651c70(FUN_142651360(*this));
}
}   // namespace f4m_1426531d0

// @f4 0x142653240
namespace f4m_142653240 {
// A block whose fifth pointer slot sits at offset 0x28.
struct OwnedBlockH {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the block's pointer field at 0x28.
void* FUN_142653240(OwnedBlockH* self)
{
    return self->unk28;
}
}   // namespace f4m_142653240

// @f4 0x142653250
namespace f4m_142653250 {
// Answers the block's secondary link.
void* FUN_142653250(void** block)
{
    return block[1];
}
}   // namespace f4m_142653250

// @f4 0x142653260
namespace f4m_142653260 {
extern float DAT_142c48d60;
extern float DAT_14305a600;
extern float DAT_142c81a7c;
float FUN_1426c0000(void *self);

float FUN_142653260(void *self)
{
    char *base = static_cast<char *>(self);
    void *sub = base - 0x120;
    void **vtbl = *static_cast<void ***>(sub);
    typedef bool (*Slot5)(void *);
    if (reinterpret_cast<Slot5>(vtbl[5])(sub))
        return DAT_142c48d60;
    float f = *reinterpret_cast<float *>(base + 0x64);
    if (f >= DAT_14305a600)
        f = FUN_1426c0000(self) * DAT_142c81a7c + *reinterpret_cast<float *>(base + 0x64);
    return f;
}
}   // namespace f4m_142653260

// @f4 0x142653310
namespace f4m_142653310 {
struct QueryResult;
struct QueryRequest;
struct QueryOptions;

struct QueryProvider
{
    virtual void Destroy();
    virtual void Start();
    virtual void Cancel();
    virtual void Reset();
    virtual void Query(QueryResult* result, const QueryRequest& request,
                       const QueryOptions& options, uint32_t flags);

    QueryResult* FUN_142653310(QueryResult* result, const QueryRequest& request, const QueryOptions& options);
};

QueryResult* QueryProvider::FUN_142653310(QueryResult* result, const QueryRequest& request, const QueryOptions& options)
{
    Query(result, request, options, 0);
    return result;
}
}   // namespace f4m_142653310

// @f4 0x142653330
namespace f4m_142653330 {
class CallbackBind_142653330;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142653330Ptr
{
public:
    ~CallbackBind_142653330Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653330* m_ptr;
    void (*m_deleter)(CallbackBind_142653330*);
};

CallbackBind_142653330Ptr FUN_142651300(CallbackBind_142653330& source);
FUN_1425bdce0 FUN_142651c10(CallbackBind_142653330Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653330.
class CallbackBind_142653330
{
public:
    virtual FUN_1425bdce0 MakePtr();
};

// src: PDB 1.10.155 0x142653330
FUN_1425bdce0 CallbackBind_142653330::MakePtr()
{
    return FUN_142651c10(FUN_142651300(*this));
}
}   // namespace f4m_142653330

// @f4 0x142653390
namespace f4m_142653390 {
class CallbackBind_142653390;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142652910
{
public:
    ~FUN_142652910();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142653390Ptr
{
public:
    ~CallbackBind_142653390Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653390* m_ptr;
    void (*m_deleter)(CallbackBind_142653390*);
};

CallbackBind_142653390Ptr FUN_142651390(CallbackBind_142653390& source);
FUN_142652910 FUN_142651c70(CallbackBind_142653390Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653390.
class CallbackBind_142653390
{
public:
    virtual FUN_142652910 MakePtr();
};

// src: PDB 1.10.155 0x142653390
FUN_142652910 CallbackBind_142653390::MakePtr()
{
    return FUN_142651c70(FUN_142651390(*this));
}
}   // namespace f4m_142653390

// @f4 0x1426533f0
namespace f4m_1426533f0 {
// src: placeholder name FUN_1426533f0 (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1426533f0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1426533f0

// @f4 0x142653450
namespace f4m_142653450 {
struct _FUN_1426513f0 {
    void* ptr;
    void (*deleter)(void*);

    _FUN_1426513f0(void* p);
    ~_FUN_1426513f0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

extern "C" void* FUN_142651a20(void* a, void* b);
void FUN_1426c04a0(void* self, void* arg2, _FUN_1426513f0* pair, uint64_t arg4, void* arg5);

struct AuthFlowState {
    uint8_t pad0[0x128];
    void* field_128;
    uint8_t pad130[0x54];
    float fWeight;
    uint8_t pad188[8];
    uint8_t field_190[0x10];
    uint8_t field_1a0[8];

    void StartAuthStep(void* unused, void* arg3, uint64_t arg4);
};

// src: reasoned name 0x142653450
void AuthFlowState::StartAuthStep(void* unused, void* arg3, uint64_t arg4) {
    (void)unused;
    _FUN_1426513f0 pair(FUN_142651a20(field_190, arg3));
    if (!arg4) {
        fWeight = 0.67f;
        FUN_1426c04a0(this, field_128, &pair, 0x4000000000001ULL, field_1a0);
    } else {
        fWeight = 1.0f;
        FUN_1426c04a0(this, field_128, &pair, arg4, field_1a0);
    }
}
}   // namespace f4m_142653450

// @f4 0x142653880
namespace f4m_142653880 {
struct Element_142691c20 {
    char data[0x128];
};
void FUN_142652be0(Element_142691c20* element);

// Destroys the element (when there is one).
inline void Destroy_142691c20(Element_142691c20* element)
{
    if (element) {
        FUN_142652be0(element);
    }
}

// Destroys the elements of [first, last).
void FUN_142653880(void* allocator, Element_142691c20* first, Element_142691c20* last)
{
    for (; first != last; ++first) {
        Destroy_142691c20(first);
    }
}
}   // namespace f4m_142653880

// @f4 0x1426538d0
namespace f4m_1426538d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426538d0 {
    uint64_t raw[0x128 / 8];
};

struct Vec_1426538d0 {
    Elem_1426538d0* first;
    Elem_1426538d0* last;
    Elem_1426538d0* end;

    void FUN_1426538d0();
};

void FUN_142652be0(Elem_1426538d0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426538d0::FUN_1426538d0() {
    Elem_1426538d0* p = first;
    if (p) {
        for (Elem_1426538d0* q = last; p != q; ++p) {
            if (p) {
                FUN_142652be0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426538d0

// @f4 0x142653940
namespace f4m_142653940 {
struct Entry_142653940 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

struct ElementArray_1426539c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    Entry_142653940 entries[1];
};

void FUN_142652be0(Entry_142653940* entry);
void FUN_1426539c0(ElementArray_1426539c0* table);

void FUN_142653940(ElementArray_1426539c0* table)
{
    if (table->unk00 == table->unk08) {
        for (uint64_t i = 0; i < table->count; ++i)
            FUN_142652be0(&table->entries[i]);
    } else {
        FUN_1426539c0(table);
    }
    table->count = 0;
}
}   // namespace f4m_142653940

// @f4 0x1426539c0
namespace f4m_1426539c0 {
struct ElementArray_1426539c0 {
    uint8_t* begin;
    uint8_t* end;
};

void FUN_142652be0(void* element);

void FUN_1426539c0(ElementArray_1426539c0* array)
{
    uint8_t* end = array->end;
    uint8_t* element = array->begin;

    if (element != end) {
        do {
            if (element != 0)
                FUN_142652be0(element);
            element += 0x128;
        } while (element != end);
    }

    array->end = array->begin;
}
}   // namespace f4m_1426539c0

// @f4 0x142653a70
namespace f4m_142653a70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142653a70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142653a70

// @f4 0x142653ab0
namespace f4m_142653ab0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142653ab0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142653ab0

// @f4 0x142653af0
namespace f4m_142653af0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142653af0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142653af0

// @f4 0x142653b30
namespace f4m_142653b30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142653b30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142653b30

// @f4 0x142653b70
namespace f4m_142653b70 {
struct ManagedResource
{
    void* resource;
    void (*release)(void*);
};

void FUN_142653b70(ManagedResource* owner)
{
    if (owner->release)
        owner->release(owner->resource);
    owner->resource = 0;
}
}   // namespace f4m_142653b70

// @f4 0x142653bb0
namespace f4m_142653bb0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142653bb0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142653bb0

// @f4 0x142653c30
namespace f4m_142653c30 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142653db0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142653c30(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142653db0);
}
}   // namespace f4m_142653c30

// @f4 0x142653c60
namespace f4m_142653c60 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* FUN_142654180(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_142653c30(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_142653c60(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_142654180(memory, source) : nullptr;
    FUN_142653c30(result, created);
    return result;
}
}   // namespace f4m_142653c60

// @f4 0x142653cc0
namespace f4m_142653cc0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_142653cc0;
void FUN_1425fdff0(BaseCb_142653cc0* self, const BaseCb_142653cc0* other);

struct __declspec(novtable) BaseCb_142653cc0 {
    virtual ~BaseCb_142653cc0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142653cc0(const BaseCb_142653cc0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class AnonymousAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142653cc0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142653cc0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::AnonymousAuthenticationFlow> BindT_142653cc0;

struct SharedPtr_142653cc0;
void FUN_142653c30(SharedPtr_142653cc0* self, BindT_142653cc0* ptr);

struct SharedPtr_142653cc0 {
    void* p;
    SharedPtr_142653cc0(BindT_142653cc0* ptr) { FUN_142653c30(this, ptr); }
    ~SharedPtr_142653cc0();
};

SharedPtr_142653cc0 Create_142653cc0(const BindT_142653cc0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_142653cc0));
    return SharedPtr_142653cc0(new (mem) BindT_142653cc0(src));
}
}   // namespace f4m_142653cc0

// @f4 0x142653d80
namespace f4m_142653d80 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142653d80(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142653d80

// @f4 0x142653db0
namespace f4m_142653db0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142653db0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142653db0

// @f4 0x142653de0
namespace f4m_142653de0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305a7f8[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_142653de0 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142653de0 {
    uint8_t buf[0xA28];
    InnerObj_142653de0() { FUN_1425fea60(this); }
    ~InnerObj_142653de0();
};

struct SubA_142653de0 {
    uint64_t f0;
    uint64_t f8;
    SubA_142653de0() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142653de0 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142653de0() : ptr(0), flag(0) {}
};

struct CallbackBase_142653de0 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142653de0 inner;
    SubA_142653de0 subA;
    SubBuf_142653de0 subB;
    SubBuf_142653de0 subC;

    CallbackBase_142653de0()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142653de0();
};

struct CallbackBind_142653de0 : CallbackBase_142653de0 {
    void* target;
    MemFnPtr_142653de0 fn;

    CallbackBind_142653de0(void* t, MemFnPtr_142653de0 f) : CallbackBase_142653de0(), target(t), fn(f) {
        vftable = DAT_14305a7f8;
    }
};

CallbackBind_142653de0 FUN_142653de0(void* target, MemFnPtr_142653de0 fn) {
    return CallbackBind_142653de0(target, fn);
}
}   // namespace f4m_142653de0

// @f4 0x142653e90
namespace f4m_142653e90 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_142654180(void*, void*);

void FUN_142653e90(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_142654180(result, apArg1);
    }
}
}   // namespace f4m_142653e90

// @f4 0x142653ec0
namespace f4m_142653ec0 {
// Copies a bnet session-auth callback binding into a new heap block (AnonymousAuthenticationFlow).
// Reasoned: allocates sizeof(CallbackBind) through the bnet allocator and copy-constructs it.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
	class SessionAuthResult;
	class HttpResponseInfo;
	class __multiple_inheritance AnonymousAuthenticationFlow;
}

void* FUN_1425fdff0(void* callback, const void* other);

namespace bnet
{
	template <class R, class I>
	class __declspec(novtable) Callback
	{
	public:
		Callback(const Callback& other) { FUN_1425fdff0(this, &other); }
		virtual ~Callback();

		char m_body[0xe68];
	};

	template <class C, class L>
	class CallbackBind : public C
	{
	public:
		CallbackBind(const CallbackBind& other) : C(other), m_listener(other.m_listener), m_fct(other.m_fct) {}

		L* m_listener;
		void (L::*m_fct)();
	};

	typedef CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>, AnonymousAuthenticationFlow> SessionAuthBind;
}

bnet::SessionAuthBind* FUN_142653ec0(const bnet::SessionAuthBind& other)
{
	return new (DAT_1465a34b8(sizeof(bnet::SessionAuthBind))) bnet::SessionAuthBind(other);
}
}   // namespace f4m_142653ec0

// @f4 0x142653f50
namespace f4m_142653f50 {
class Obj_FUN_1426c2530
{
public:
    Obj_FUN_1426c2530(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22670];
};

extern void* (*DAT_1465a34b8)(size_t);

Obj_FUN_1426c2530* FUN_142653f50(void* a1, void* const& a2, void* const& a3, const uint32_t& a4, void* a5)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_1426c2530))) Obj_FUN_1426c2530(a1, a2, a3, a4, a5);
}
}   // namespace f4m_142653f50

// @f4 0x142653fe0
namespace f4m_142653fe0 {
namespace bnet {

class BaseTarget_142653fe0 {};
class DerivedSource_142653fe0 : public BaseTarget_142653fe0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142653fe0> FUN_142653fe0(
    bnet::UniquePtr<bnet::DerivedSource_142653fe0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142653fe0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142653fe0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142653fe0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142653fe0>(static_cast<bnet::BaseTarget_142653fe0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142653fe0
