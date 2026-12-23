// src/f4staging/f4blk_140820000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1408220e0
namespace f4m_1408220e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x2b0];
	unsigned __int64 u318;
};

extern void* DAT_142d06018[];
extern void* DAT_142d060e0[];
void FUN_14081e840(Object*, unsigned __int64, unsigned int);

Object* FUN_1408220e0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	FUN_14081e840(apThis, auiArg2, (unsigned int)auiArg3);
	apThis->u318 = auiArg1;
	apThis->pVtable = DAT_142d06018;
	apThis->pVtable60 = DAT_142d060e0;
	return apThis;
}
}   // namespace f4m_1408220e0

// @f4 0x140822150
namespace f4m_140822150 {
extern "C" void* DAT_142d06018;
extern "C" void* DAT_142d060e0;
extern "C" void FUN_14081e770(void* self);
extern "C" void FUN_14081e2e0(void* self);

extern "C" void FUN_140822150(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int32_t state = *reinterpret_cast<int32_t*>(p + 0x34);
    *reinterpret_cast<void**>(p) = &DAT_142d06018;
    *reinterpret_cast<void**>(p + 0x60) = &DAT_142d060e0;
    if (state < 4) {
        FUN_14081e770(self);
    }
    FUN_14081e2e0(self);
}
}   // namespace f4m_140822150

// @f4 0x140822190
namespace f4m_140822190 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140822190(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140822190

// @f4 0x140822200
namespace f4m_140822200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140821720(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140822200(void* apArg1, int apArg2)
{
    FUN_140821720(apArg1, apArg2);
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
}   // namespace f4m_140822200

// @f4 0x140822260
namespace f4m_140822260 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2c];
    int m34; // +0x34
    uint8_t pad38[0x28];
    void* m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d06018[];
extern unsigned char DAT_142d060e0[];
extern unsigned char DAT_1438cc980[];
void* FUN_14081e2e0(Object*);
void* FUN_14081e770(Object*, int);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);

Object* FUN_140822260(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d06018;
    apArg1->m60 = DAT_142d060e0;
    if (apArg1->m34 < 4)
    {
        FUN_14081e770(apArg1, apArg2);
    }
    FUN_14081e2e0(apArg1);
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
}   // namespace f4m_140822260

// @f4 0x1408222f0
namespace f4m_1408222f0 {
// src: reasoned name. An object with a void* field at +0x318.
struct FieldHolder_ptr_318 {
    char unk00[0x318];
    void* field;  // 318
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408222f0(const FieldHolder_ptr_318* holder)
{
    return holder->field;
}
}   // namespace f4m_1408222f0

// @f4 0x140822300
namespace f4m_140822300 {
// src: unknown; tests whether the state value at +0x34 has reached 4.
struct StateRecord_140822300
{
    uint8_t header[0x34];
    int32_t state;      // +0x34
};

bool FUN_140822300(const StateRecord_140822300* record)
{
    return record->state >= 4;
}
}   // namespace f4m_140822300

// @f4 0x140822310
namespace f4m_140822310 {
bool FUN_140822310(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x310) == 0x4u;
}
}   // namespace f4m_140822310

// @f4 0x140822320
namespace f4m_140822320 {
bool FUN_140822320(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x310) == 0x3u;
}
}   // namespace f4m_140822320

// @f4 0x140822330
namespace f4m_140822330 {
// src: reasoned name. A counted object (count at +0x30, deleted through its virtual destructor at zero).
class CountedAt30 {
public:
    virtual ~CountedAt30();

    char unk08[0x28];  // 08
    long refCount;     // 30
};

// src: reasoned name (one instance of a release template; the first parameter is the unused owner). Drops one
// reference and deletes the object at zero.
void FUN_140822330(void* owner, CountedAt30* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
}
}   // namespace f4m_140822330

// @f4 0x140822350
namespace f4m_140822350 {
extern "C" bool FUN_14081cdb0(void* self);

struct Cls_140822350 {
    uint8_t unk00[0x318];
    void* ptr318;
};

extern "C" void FUN_140822350(Cls_140822350* self)
{
    if (FUN_14081cdb0(self->ptr318)) {
        void* p = self->ptr318;
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[3])(p, 0);
    }
    void* p = self->ptr318;
    void** vt = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*)>(vt[0x1a])(p);
}
}   // namespace f4m_140822350

// @f4 0x1408223f0
namespace f4m_1408223f0 {
struct WeaponAnimationGraphManagerHolder;

struct WeaponAnimationGraphManagerHolder
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[4];
    void* __restrict m18; // +0x18
    int m20; // +0x20
};

extern uint8_t DAT_142d06108[];
extern unsigned char DAT_142d061f0[];
void FUN_14081d460(void*);

void* FUN_1408223f0(WeaponAnimationGraphManagerHolder* apThis)
{
    FUN_14081d460(apThis);
    apThis->m10 = 0;
    (&apThis->m0)[0] = DAT_142d06108;
    apThis->m8 = DAT_142d061f0;
    (&apThis->m18)[0] = 0;
    (&apThis->m20)[0] = 0;
    return apThis;
}
}   // namespace f4m_1408223f0

// @f4 0x140822430
namespace f4m_140822430 {
extern "C" void* DAT_142d06108;
extern "C" void* DAT_142d061f0;
extern "C" void* DAT_142c879f0;
extern "C" void FUN_14081d480(void* self);

struct RefCounted_140822430 {
    void* vtable;
    volatile long refCount;
    uint32_t pad0c;
};

struct WeaponAnimationGraphManagerHolder_140822430 {
    void* vtable;
    void* vtable08;
    uint64_t unk10;
    RefCounted_140822430* ptr18;
};

extern "C" void FUN_140822430(WeaponAnimationGraphManagerHolder_140822430* self)
{
    self->vtable = &DAT_142d06108;
    self->vtable08 = &DAT_142d061f0;
    RefCounted_140822430* p = self->ptr18;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*DtorFn)(void*, int);
            DtorFn fn = reinterpret_cast<DtorFn>(vt[0]);
            fn(p, 1);
        }
    }
    self->vtable08 = &DAT_142c879f0;
    FUN_14081d480(self);
}
}   // namespace f4m_140822430

// @f4 0x140822490
namespace f4m_140822490 {
extern "C" bool FUN_14081d5f0(void* self, void* arg);

struct Cls_140822490 {
    void* vtable;
    uint8_t unk08[0x18];
    uint32_t field20;
};

extern "C" bool FUN_140822490(Cls_140822490* self, void* arg2, void* arg3, uint32_t* arg4)
{
    self->field20 = *arg4;
    if (arg2 != nullptr) {
        if (FUN_14081d5f0(self, arg2)) {
            void* vtable = self->vtable;
            typedef bool (*Fn)(Cls_140822490*, void*);
            Fn fn = *reinterpret_cast<Fn*>(reinterpret_cast<uint8_t*>(vtable) + 0xd0);
            fn(self, arg3);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140822490

// @f4 0x1408224f0
namespace f4m_1408224f0 {
void FUN_14081dbb0(void*, void*, unsigned char);

void FUN_1408224f0(void* apArg1, void* apArg2)
{
    FUN_14081dbb0(apArg1, apArg2, 1);
}
}   // namespace f4m_1408224f0

// @f4 0x140822500
namespace f4m_140822500 {
void FUN_14081cf50();

void FUN_140822500(void)
{
    FUN_14081cf50();
    return;
}
}   // namespace f4m_140822500

// @f4 0x140822670
namespace f4m_140822670 {
// src: reasoned name. A counted object (count at +8).
class OutCountedD {
public:
    virtual ~OutCountedD();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. A counted smart pointer.
struct OutCountedDPointer {
    OutCountedD* object;  // 00
};

// src: reasoned name. An owner with a counted member at +0x18.
struct OutCountedDOwner18 {
    char unk00[0x18];
    OutCountedD* member;  // 18
};

// src: reasoned name (one instance of a getter template). Copies the owner's member into the smart pointer (taking a
// reference, dropping the old one) and says whether there is one.
bool FUN_140822670(OutCountedDOwner18* owner, OutCountedDPointer* result)
{
    OutCountedD* object = owner->member;
    OutCountedD* old = result->object;
    if (object != old) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old) {
            old->DecRef();
        }
    }
    return result->object != 0;
}
}   // namespace f4m_140822670

// @f4 0x1408226c0
namespace f4m_1408226c0 {
struct AnimationGraphManager_1408226c0 {
    virtual ~AnimationGraphManager_1408226c0();
    volatile long refCount;
};

struct WeaponAnimationGraphManagerHolder {
    char unknown[0x18];
    AnimationGraphManager_1408226c0* manager;

    bool FUN_1408226c0(AnimationGraphManager_1408226c0* const& value);
};

bool WeaponAnimationGraphManagerHolder::FUN_1408226c0(AnimationGraphManager_1408226c0* const& value)
{
    AnimationGraphManager_1408226c0* next = value;
    AnimationGraphManager_1408226c0* previous = manager;
    if (next != previous) {
        if (next) {
            _InterlockedIncrement(&next->refCount);
        }
        manager = next;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            delete previous;
        }
    }
    return true;
}
}   // namespace f4m_1408226c0

// @f4 0x140822710
namespace f4m_140822710 {
struct AnimationGraph
{
    virtual void Destroy(uint32_t deletionFlags);

    volatile long references;
};

struct AnimationGraphPtr
{
    AnimationGraph* graph;

    void Assign(AnimationGraph* replacement)
    {
        AnimationGraph* previous = graph;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            graph = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                previous->Destroy(1);
        }
    }
};

struct MemoryManager;
struct WeaponAnimationGraphManagerHolder;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
AnimationGraph* FUN_14161b790(void* storage, void* behavior, void* project);

bool FUN_140822710(WeaponAnimationGraphManagerHolder*, AnimationGraphPtr& output)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x3d0, 16, true);
    output.Assign(storage ? FUN_14161b790(storage, 0, 0) : 0);
    return output.graph != 0;
}
}   // namespace f4m_140822710

// @f4 0x1408227b0
namespace f4m_1408227b0 {
struct GraphUpdateState {
    char reserved[8];
};

struct AnimationGraph {
    char reserved[0x68];
    GraphUpdateState update;
};

struct WeaponAnimationGraphManagerHolder {
    char reserved[8];
    GraphUpdateState update;
    char reserved10[0x10];
    unsigned int context;
};

extern unsigned int DAT_1438cce04;
void FUN_1404338f0(GraphUpdateState* graphState, GraphUpdateState* managerState);

bool FUN_1408227b0(WeaponAnimationGraphManagerHolder* holder, AnimationGraph* const* graph) {
    if (*graph && holder->context != DAT_1438cce04) {
        FUN_1404338f0(&(*graph)->update, &holder->update);
    }
    return *graph != 0;
}
}   // namespace f4m_1408227b0

// @f4 0x1408227f0
namespace f4m_1408227f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Obj1408227f0 {
public:
    virtual void Slot0(int);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4(void*);
};

class Rel1408227f0 {
public:
    virtual void Slot0(int);
    virtual void Slot1();
    long refc;          // +0x08
};

extern void FUN_141608a80(void*, void*, bool);

void FUN_1408227f0(Obj1408227f0* p1, Obj1408227f0* p2)
{
    void* out1 = 0;
    void* out2 = 0;
    if (p2->Slot4(&out1)) {
        if (p1->Slot4(&out2)) {
            FUN_141608a80(out1, &out2, true);
        }
    }
    void* a = out2;
    if (a != 0) {
        if (_InterlockedDecrement(&((Rel1408227f0*)a)->refc) == 0) {
            ((Rel1408227f0*)a)->Slot0(1);
        }
    }
    void* b = out1;
    if (b != 0) {
        if (_InterlockedDecrement(&((Rel1408227f0*)b)->refc) == 0) {
            ((Rel1408227f0*)b)->Slot0(1);
        }
    }
}
}   // namespace f4m_1408227f0

// @f4 0x140822880
namespace f4m_140822880 {
extern "C" void FUN_141608ce0(void* a, void** b);

struct Cls_140822880 {
    void** vtbl;
};

struct RefCounted_140822880 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void FUN_140822880(Cls_140822880* self, Cls_140822880* other)
{
    void* local40 = nullptr;
    void* local38 = nullptr;
    void** vtbl = other->vtbl;
    if (reinterpret_cast<bool(*)(void*, void**)>(vtbl[4])(other, &local40)) {
        void** vtbl2 = self->vtbl;
        if (reinterpret_cast<bool(*)(void*, void**)>(vtbl2[4])(self, &local38)) {
            FUN_141608ce0(local40, &local38);
        }
    }
    if (local38 != nullptr) {
        RefCounted_140822880* rc = reinterpret_cast<RefCounted_140822880*>(local38);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    if (local40 != nullptr) {
        RefCounted_140822880* rc = reinterpret_cast<RefCounted_140822880*>(local40);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
}
}   // namespace f4m_140822880

// @f4 0x140822920
namespace f4m_140822920 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140822920(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140822920

// @f4 0x1408229a0
namespace f4m_1408229a0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408229a0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408229a0

// @f4 0x140822a30
namespace f4m_140822a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140822a30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140822a30

// @f4 0x140822a80
namespace f4m_140822a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140822a80(ManagedObject* const& object)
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
}   // namespace f4m_140822a80

// @f4 0x140822b00
namespace f4m_140822b00 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140822b00(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140822b00

// @f4 0x140822b20
namespace f4m_140822b20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140822b20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140822b20

// @f4 0x140822b60
namespace f4m_140822b60 {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-member/base/delete workflow; target's secondary event-sink vptr transitions independently resolved.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_142d06108[],DAT_142d061f0[],DAT_142c879f0[];
// src: original RTTI WeaponAnimationGraphManagerHolder and BSTEventSink<BSAnimationGraphEvent>.
struct WeaponAnimationGraphManagerHolder {const void* vtable0;const void* vtable8;void* field10;Child* child;void FUN_14081d480();WeaponAnimationGraphManagerHolder* FUN_140822b60(unsigned);};
WeaponAnimationGraphManagerHolder* WeaponAnimationGraphManagerHolder::FUN_140822b60(unsigned flags){vtable0=DAT_142d06108;vtable8=DAT_142d061f0;Release(child);vtable8=DAT_142c879f0;FUN_14081d480();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140822b60

// @f4 0x140822cf0
namespace f4m_140822cf0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140822cf0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140822cf0

// @f4 0x140822d40
namespace f4m_140822d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140822d40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140822d40
