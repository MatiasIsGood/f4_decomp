// src/f4staging/f4blk_140e90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140e93100
namespace f4m_140e93100 {
extern "C" void FUN_140e92d30(void* self);
extern "C" void FUN_141bc4b70(void* self, void* other);
extern "C" void FUN_140f07000(void* self, void* obj);
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_140e93520(void* self, void** out);
extern "C" void FUN_141b10bf0(void* self);
extern "C" void* DAT_1458cee98;
extern "C" void* DAT_1459d64c8;

struct Cls_140e93100 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x18];
    void* unk28;
    uint8_t unk30[0x110];
    void* unk140;
};

extern "C" void FUN_140e93100(Cls_140e93100* self, uint8_t* arg)
{
    if (self->unk140 == nullptr) {
        FUN_140e92d30(self);
    } else {
        self->unk28 = arg;
        FUN_141bc4b70(&self->unk10, arg + 0x160);
    }
    FUN_140f07000(DAT_1458cee98, self);
    void* obj = self;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(DAT_1459d64c8) + 0xe0;
    FUN_141b10930(rbx);
    void* out = &obj;
    FUN_140e93520(rbx + 0x10, &out);
    if (rbx != nullptr) {
        FUN_141b10bf0(rbx);
    }
}
}   // namespace f4m_140e93100

// @f4 0x140e931a0
namespace f4m_140e931a0 {
extern "C" bool FUN_1403f3ae0(void* self);

struct Cls_140e931a0 {
    void* unk00;
};

extern "C" int FUN_140e931a0(Cls_140e931a0* self, void* obj)
{
    void* target = nullptr;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1a) == 0x41) {
        target = obj;
    }
    if (FUN_1403f3ae0(target)) {
        void* v = self->unk00;
        void** vtbl = *reinterpret_cast<void***>(v);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(v, target);
    }
    return 1;
}
}   // namespace f4m_140e931a0

// @f4 0x140e93200
namespace f4m_140e93200 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e93200(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e93200

// @f4 0x140e93280
namespace f4m_140e93280 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e93280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e93280

// @f4 0x140e93310
namespace f4m_140e93310 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140e93310(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e93310

// @f4 0x140e93330
namespace f4m_140e93330 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e93330(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e93330

// @f4 0x140e93380
namespace f4m_140e93380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e93380(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e93380

// @f4 0x140e933d0
namespace f4m_140e933d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e933d0(ManagedObject* const& object)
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
}   // namespace f4m_140e933d0

// @f4 0x140e93630
namespace f4m_140e93630 {
class LockedKeyCollection;
class KeyTable140e93630;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_140e93520(KeyTable140e93630* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140e93630(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable140e93630* table = reinterpret_cast<KeyTable140e93630*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_140e93520(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_140e93630

// @f4 0x140e936a0
namespace f4m_140e936a0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140e936a0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e936a0

// @f4 0x140e93710
namespace f4m_140e93710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class HighActorCuller;

void FUN_140e92c00(HighActorCuller* object);  // HighActorCuller's destructor

// src: RTTI (slot 0 of HighActorCuller's vtable, .?AVHighActorCuller@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HighActorCuller* object, unsigned int flags)
{
    FUN_140e92c00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e93710

// @f4 0x140e93870
namespace f4m_140e93870 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e93870(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e93870

// @f4 0x140e938c0
namespace f4m_140e938c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e938c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e938c0

// @f4 0x140e93910
namespace f4m_140e93910 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142d43498[];
void FUN_140f1c610(void*);
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);

void* FUN_140e93910(Object* apArg1)
{
    StackObj20 tmp;
    FUN_140f1c610(apArg1);
    apArg1->m0 = DAT_142d43498;
    FUN_141b10fd0(&apArg1->m20);
    Object2* sub = (Object2*)&apArg1->m20;
    FUN_141b10d00(&sub->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub;
    FUN_141b10d50(&sub->m10, &tmp, 8 - 6, 8);
    return apArg1;
}
}   // namespace f4m_140e93910

// @f4 0x140e93990
namespace f4m_140e93990 {
// The vtable of MountInteraction.  src: symbol map
extern "C" char DAT_142d43498[];

// Constructs the base interaction from its two handles.  src: reasoned name
extern "C" void FUN_140f1c650(void* aSelf, void* aHandle, void* aOther);

// Constructs the array's allocator.  src: reasoned name
extern "C" void* FUN_141b10fd0(void* aAllocator);

// Constructs the array's base.  src: reasoned name
extern "C" void* FUN_141b10d00(void* aBase);

// Allocates the array's initial capacity.  src: reasoned name
extern "C" bool FUN_141b10d50(void* aBase, void* aFunctor, unsigned int aCount, unsigned int aItemSize);

// The interaction's element array.  src: reasoned name
struct ElementArray
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The interaction object.  src: reasoned name
struct MountInteraction
{
    void* m_pVtable;         // 0x00
    char pad008[0x18];
    ElementArray m_array;    // 0x20
};

// Constructs a mount interaction.
// src: reasoned name
void* FUN_140e93990(MountInteraction* self, void* aHandle, void* aOther)
{
    FUN_140f1c650(self, aHandle, aOther);
    self->m_pVtable = DAT_142d43498;

    ElementArray* array = &self->m_array;
    FUN_141b10fd0(&array->alloc);
    FUN_141b10d00(&array->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->alloc);
    FUN_141b10d50(&array->base, &functor, 2, 8);

    return self;
}
}   // namespace f4m_140e93990

// @f4 0x140e93a10
namespace f4m_140e93a10 {
class MountInteraction;

int FUN_140e93a10(const MountInteraction*)
{
    return 0;
}
}   // namespace f4m_140e93a10

// @f4 0x140e93a20
namespace f4m_140e93a20 {
class MountInteraction;

// src: RTTI (slot 4 of MountInteraction's vtable); the function's name is not known. It returns true.
bool FUN_140e93a20(MountInteraction* object)
{
    return true;
}
}   // namespace f4m_140e93a20

// @f4 0x140e93a30
namespace f4m_140e93a30 {
class MountInteraction;

unsigned int FUN_140e93a30(const MountInteraction*)
{
    return 0x2u;
}
}   // namespace f4m_140e93a30

// @f4 0x140e93a40
namespace f4m_140e93a40 {
struct Self140e93a40 {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned — copies the field at 0x14 through an out pointer
int* FUN_140e93a40(Self140e93a40* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace f4m_140e93a40

// @f4 0x140e93a50
namespace f4m_140e93a50 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class MountHandleRefObject {
public:
    virtual ~MountHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (Actor, a TESObjectREFR: its BSHandleRefObject base at +0x20, flags at +0x43C; slot 192 used here)
class MountActor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool Slot192(int unk);  // slot 192

    uint8_t unk008[0x18];
    MountHandleRefObject handleRef;  // 20
    uint8_t unk030[0x43c - 0x30];
    uint32_t flags43C;               // 43C

    bool IsFlag2() const
    {
        return ((flags43C >> 1) & 1) != 0;
    }
};

// src: modding community (an NiPointer to the actor: releasing it drops the handle reference count)
struct MountActorPointer {
    MountActor* object;

    void Release()
    {
        if (object) {
            MountHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class MountInteraction;
bool FUN_140f1c960(MountInteraction* interaction, MountActorPointer& actor) throw();  // the interaction's actor

// src: RTTI (slot 8 of MountInteraction's vtable); the function's name is not known. True when the interaction has an
// actor whose flag bit 1 (+0x43C) is set and whose slot 192 (with 0) answers false.
bool FUN_140e93a50(MountInteraction* interaction, void* unused)
{
    MountActorPointer actor;
    actor.object = 0;
    bool result = FUN_140f1c960(interaction, actor) && actor.object->IsFlag2() && !actor.object->Slot192(0);
    actor.Release();
    return result;
}
}   // namespace f4m_140e93a50

// @f4 0x140e93e90
namespace f4m_140e93e90 {
void FUN_140e949a0();

void FUN_140e93e90(void)
{
    FUN_140e949a0();
    return;
}
}   // namespace f4m_140e93e90

// @f4 0x140e93ea0
namespace f4m_140e93ea0 {
struct PackedReference
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long references;

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SceneObject
{
    void* vtable;
    void* owner;
    void* baseObject;
    void* state;
    PackedReference reference;
};

struct ScenePointer
{
    SceneObject* object;

    ScenePointer() : object(0) {}
    bool IsPresent() const { return object ? true : false; }

    void Release()
    {
        if (object)
            object->reference.Release();
    }
};

struct Request;
struct RequestPointer
{
    Request* request;
    explicit RequestPointer(Request* value);
    void Release(unsigned flags);
};

struct Request
{
    virtual void Destroy(unsigned flags);
    long references;
    uint32_t state;
    void* subject;

    unsigned FUN_140e93ea0();
};

RequestPointer::RequestPointer(Request* value) : request(value)
{
    if (request)
        _InterlockedIncrement(&request->references);
}

void RequestPointer::Release(unsigned flags)
{
    Request* value = request;
    if (value && _InterlockedDecrement(&value->references) == 0)
        value->Destroy(flags);
}

struct RequestQueue;
extern RequestQueue* DAT_1458cee98;

void FUN_140023740(void** subject, ScenePointer* output);
bool FUN_140f1c960(Request* request, ScenePointer* output);
bool FUN_140f1d730(Request* request);
void FUN_140f11100(RequestQueue* queue, RequestPointer* request);
unsigned FUN_140e94430(Request* request, const ScenePointer* subject, const ScenePointer* target);

// src: PC_PDB_2019 0x140e93ea0
unsigned Request::FUN_140e93ea0()
{
    unsigned result = 2;
    ScenePointer subjectReference;
    FUN_140023740(&subject, &subjectReference);
    ScenePointer targetReference;
    if (subjectReference.IsPresent())
    {
        if (FUN_140f1c960(this, &targetReference))
        {
            if (!FUN_140f1d730(this))
            {
                RequestPointer queued(this);
                FUN_140f11100(DAT_1458cee98, &queued);
                result = 1;
                queued.Release(result);
            }
            else
            {
                result = FUN_140e94430(this, &subjectReference, &targetReference);
            }
        }
        targetReference.Release();
        subjectReference.object->reference.Release();
    }
    return result;
}
}   // namespace f4m_140e93ea0
