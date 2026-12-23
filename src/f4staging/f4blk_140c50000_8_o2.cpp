// src/f4staging/f4blk_140c50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140c58020
namespace f4m_140c58020 {
extern void* DAT_142d2dd58[];
void FUN_140c50020(void* apThis);
void FUN_140c4e550(void* apThis);

void FUN_140c58020(void** apThis)
{
	*apThis = DAT_142d2dd58;
	FUN_140c50020(apThis);
	FUN_140c4e550(apThis);
}
}   // namespace f4m_140c58020

// @f4 0x140c58140
namespace f4m_140c58140 {
template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class Actor
{
public:
    char pad0[0x28];
    uint32_t uiRefCount;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

extern uint32_t DAT_1438cce04;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect
{
public:
    virtual void OnAdd(MagicTarget* apOriginalTarget);
};

class CommandEffect : public ActiveEffect
{
public:
    virtual void OnAdd(MagicTarget* apOriginalTarget);

    char pad8[0x98 - 8];
    BSPointerHandle<Actor> hCommandedActor;
};

// src: PC_PDB_2019 0x140c58140
void CommandEffect::OnAdd(MagicTarget* apOriginalTarget)
{
    Actor* pActor = apOriginalTarget->GetTargetAsActor();
    uint32_t uiHandle;
    if (pActor && (pActor->uiRefCount & 0x3FF) == 0)
        uiHandle = DAT_1438cce04;
    else
    {
        BSPointerHandle<Actor> h = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(pActor);
        uiHandle = h.handle.uiHandle;
    }
    hCommandedActor.handle.uiHandle = uiHandle;
    ActiveEffect::OnAdd(apOriginalTarget);
}
}   // namespace f4m_140c58140

// @f4 0x140c581a0
namespace f4m_140c581a0 {
struct Object
{
    uint8_t unknown000[8];
};

struct Container
{
    uint8_t unknown000[0x98];
    Object unknown098;
};

struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefCounted
{
    uint8_t unknown000[0x20];
    Counted counted;
};

void FUN_140023870(Object* object, RefCounted** result);

RefCounted* FUN_140c581a0(Container* container)
{
    RefCounted* reference = NULL;
    FUN_140023870(&container->unknown098, &reference);
    if (reference != NULL)
    {
        Counted* counted = &reference->counted;
        long newCount = _InterlockedDecrement(&counted->refCount);
        if ((newCount & 0x3ff) == 0)
            counted->unknown008();
    }
    return reference;
}
}   // namespace f4m_140c581a0

// @f4 0x140c58310
namespace f4m_140c58310 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class CommandHandleRefObject {
public:
    virtual ~CommandHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct CommandedReference {
    uint8_t unk00[0x20];
    CommandHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct CommandedReferencePointer {
    CommandedReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct CommandRefHandle {
    uint32_t value;

    CommandRefHandle(const CommandRefHandle& other) : value(other.value) {}
};

class CommandSaveBuffer;
bool FUN_140023740(const CommandRefHandle& handle, CommandedReferencePointer& reference) throw();  // looks the handle up
void FUN_140d09aa0(CommandSaveBuffer* buffer, CommandedReference* reference, int unk) throw();      // writes a reference

// src: RTTI (.?AVCommandEffect@@, an ActiveEffect); the commanded reference's handle at +0x98
struct CommandEffectSaveView {
    uint8_t unk00[0x98];
    CommandRefHandle commanded;  // 98
};

void FUN_140c4f3d0(CommandEffectSaveView* effect, CommandSaveBuffer* buffer);  // ActiveEffect's save

// src: RTTI (slot 11 of CommandEffect's vtable); the function's name is not known. Writes the commanded reference
// (looked up from its handle), then saves the base effect.
void FUN_140c58310(CommandEffectSaveView* effect, CommandSaveBuffer* buffer)
{
    {
        CommandedReferencePointer commanded;
        commanded.object = 0;
        FUN_140023740(CommandRefHandle(effect->commanded), commanded);
        CommandedReference* reference = commanded.object;
        FUN_140d09aa0(buffer, reference, 0);
        // the NiPointer's release
        if (reference) {
            CommandHandleRefObject* ref = &reference->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
    FUN_140c4f3d0(effect, buffer);
}
}   // namespace f4m_140c58310

// @f4 0x140c583a0
namespace f4m_140c583a0 {
void FUN_14001de60(void*, char*);
void FUN_140c4f660(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c583a0(char* arg0, void* arg1)
{
    FUN_14001de60(arg1, (arg0 + 0x98));
    FUN_140c4f660(arg0, arg1);
}
}   // namespace f4m_140c583a0

// @f4 0x140c583e0
namespace f4m_140c583e0 {
struct CommandEffect;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct CommandEffect
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x5c];
    unsigned char m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_140023740(void*, void*);
void* FUN_140023870(void*, void*);
void* FUN_140c4fa00(void*, void*);
void* FUN_140e14eb0(void*, void*, void*);

void FUN_140c583e0(CommandEffect* apThis, void* apLoadGameBuffer)
{
    void* tmp;
    void* tmp2;
    int tmp3;
    tmp = 0;
    FUN_140023740(&apThis->m98, &tmp);
    tmp3 = apThis->m38;
    tmp2 = 0;
    FUN_140023870(&tmp3, &tmp2);
    void* value7 = tmp;
    Object2* value8 = (Object2*)tmp2;
    if ((tmp != 0 && tmp2 != 0) && (void*)tmp != (void*)tmp2)
    {
        void* value4 = tmp;
        void* value5 = tmp2;
        FUN_140e14eb0(tmp, tmp2, apThis);
        value7 = value4;
        value8 = (Object2*)value5;
    }
    FUN_140c4fa00(apThis, apLoadGameBuffer);
    Object4* value13 = (Object4*)value7;
    if (value8 != 0)
    {
        Object3* sub = (Object3*)&value8->m20;
        long result5 = _InterlockedDecrement((long*)&sub->m8);
        if (((result5) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value13 = (Object4*)tmp;
    }
    int value17 = -1;
    if (value13 != 0)
    {
        Object5* sub2 = (Object5*)&value13->m20;
        long result7 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result7) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
        value17 = result7;
    }
}
}   // namespace f4m_140c583e0

// @f4 0x140c58650
namespace f4m_140c58650 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c58650(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58650

// @f4 0x140c586d0
namespace f4m_140c586d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c586d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c586d0

// @f4 0x140c58760
namespace f4m_140c58760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c58760(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c58760

// @f4 0x140c58780
namespace f4m_140c58780 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c58780(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c58780

// @f4 0x140c587d0
namespace f4m_140c587d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c587d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c587d0

// @f4 0x140c58820
namespace f4m_140c58820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c58820(ManagedObject* const& object)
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
}   // namespace f4m_140c58820

// @f4 0x140c58890
namespace f4m_140c58890 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142d2dd58[];
void FUN_140c50020(Object* apThis);
void FUN_140c4e550(Object* apThis);

Object* FUN_140c58890(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d2dd58;
	FUN_140c50020(apThis);
	FUN_140c4e550(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140c58890

// @f4 0x140c58970
namespace f4m_140c58970 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c58970(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58970

// @f4 0x140c589c0
namespace f4m_140c589c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c589c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c589c0

// @f4 0x140c58a10
namespace f4m_140c58a10 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140c4e360(ConstructedObject* object);

extern const char DAT_142d2df58;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140c58a10(ConstructedObject* object)
{
    FUN_140c4e360(object);
    object->vtable = &DAT_142d2df58;
    return object;
}
}   // namespace f4m_140c58a10

// @f4 0x140c58a40
namespace f4m_140c58a40 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2df58[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c58a40_Tls {
    uint32_t prev;
    _140c58a40_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c58a40_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c58a40_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c58a40(void* a, void* b, void* c) {
    _140c58a40_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c58a40_Obj* obj = (_140c58a40_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d2df58;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c58a40

// @f4 0x140c58b00
namespace f4m_140c58b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x1c];
    void* m58; // +0x58
    void FUN_140c58b00();
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void* FUN_140023870(void*, void*);
void* FUN_140c6cc60(void*);
void* FUN_140e15250(void*, void*);

void Object::FUN_140c58b00()
{
    Object2* __restrict value4;
    {
        void* tmp;
        int tmp2;
        tmp = 0;
        tmp2 = (this->m38);
        FUN_140023870(&tmp2, &tmp);
        void* result2 = FUN_140c6cc60(this->m58);
        value4 = (Object2*)tmp;
        FUN_140e15250(result2, tmp);
    }
    if (value4)
    {
        Object3* sub = (Object3*)&value4->m20;
        if ((((_InterlockedExchangeAdd((long*)&sub->m8, -1)) - 1) & 0x3ff) == 0)
        {
            sub->vf1();
            return;
        }
    }
}
}   // namespace f4m_140c58b00

// @f4 0x140c58c50
namespace f4m_140c58c50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c58c50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58c50

// @f4 0x140c58cd0
namespace f4m_140c58cd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c58cd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58cd0

// @f4 0x140c58d60
namespace f4m_140c58d60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c58d60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c58d60

// @f4 0x140c58d80
namespace f4m_140c58d80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c58d80(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c58d80

// @f4 0x140c58dd0
namespace f4m_140c58dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c58dd0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c58dd0

// @f4 0x140c58e20
namespace f4m_140c58e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c58e20(ManagedObject* const& object)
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
}   // namespace f4m_140c58e20

// @f4 0x140c58e90
namespace f4m_140c58e90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CommandSummonedEffect;

void FUN_140c4e550(CommandSummonedEffect* object);  // CommandSummonedEffect's destructor

// src: RTTI (slot 0 of CommandSummonedEffect's vtable, .?AVCommandSummonedEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CommandSummonedEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c58e90

// @f4 0x140c58f60
namespace f4m_140c58f60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c58f60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58f60

// @f4 0x140c58fb0
namespace f4m_140c58fb0 {
struct FormTrackingRecord {
    void* dispatch;
    uint32_t unknown08;
    volatile uint32_t flags;
};

class FormTrackingRegistry;
class TrackedFormSet;

extern FormTrackingRegistry* DAT_1458cd0a0;
void FUN_14000e040(TrackedFormSet* set, FormTrackingRecord* record);

// src: reasoned name from filtering two form flag categories before adding the record.
bool TrackSelectedFormCategories(void*, FormTrackingRecord* const& source)
{
    FormTrackingRecord* record = source;
    FormTrackingRegistry* registry = DAT_1458cd0a0;
    const uint32_t category = record->flags & 0x70000000u;
    if (((category - 0x10000000u) & 0xefffffffu) == 0) {
        TrackedFormSet* tracked = reinterpret_cast<TrackedFormSet*>(
            reinterpret_cast<unsigned char*>(registry) + 0x100);
        FUN_14000e040(tracked, record);
        (void)record->flags;
    }
    return true;
}
}   // namespace f4m_140c58fb0
