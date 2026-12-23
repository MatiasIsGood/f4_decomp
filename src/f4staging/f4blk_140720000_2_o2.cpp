// src/f4staging/f4blk_140720000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x140722050
namespace f4m_140722050 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140722050(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140722050

// @f4 0x140722070
namespace f4m_140722070 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140722070(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140722070

// @f4 0x1407220c0
namespace f4m_1407220c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407220c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407220c0

// @f4 0x140722110
namespace f4m_140722110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140722110(ManagedObject* const& object)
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
}   // namespace f4m_140722110

// @f4 0x140722190
namespace f4m_140722190 {
// Base of every game form; the form type is at 0x1a.
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct FormList;

void FUN_140011500(FormList* list, TESForm* const* form);

// Visitor result: keep going.
enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

// Visitor that collects the forms of one type into a list.
struct CollectFormsOfType
{
    const uint8_t* formType;
    FormList** list;  // 0x08

    VisitResult FUN_140722190(TESForm* const* form);
};

// Adds the form to the list when its type matches.
VisitResult CollectFormsOfType::FUN_140722190(TESForm* const* form)
{
    if ((*form)->formType == *formType)
        FUN_140011500(*list, form);
    return kContinue;
}
}   // namespace f4m_140722190

// @f4 0x1407221d0
namespace f4m_1407221d0 {
void FUN_1400115b0(void* apArg1);

int FUN_1407221d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1407221d0

// @f4 0x140722210
namespace f4m_140722210 {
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
int FUN_140722210(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140722210

// @f4 0x140722240
namespace f4m_140722240 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140722240(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140722240

// @f4 0x140722270
namespace f4m_140722270 {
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

// The names of a package's data, by index.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSPackageDataNameMap {
public:
    BGSPackageDataNameMap();

    uint32_t count;
    BSTArray names;
};

// src: modding community (Buffout 4 PDB)
BGSPackageDataNameMap::BGSPackageDataNameMap() : count(0)
{
}
}   // namespace f4m_140722270

// @f4 0x1407222e0
namespace f4m_1407222e0 {
extern void FUN_141b41e60(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1407222e0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1407222e0

// @f4 0x140722350
namespace f4m_140722350 {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_1407223b0(RefCountedBlock* object);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_140722350(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1407223b0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
}
}   // namespace f4m_140722350

// @f4 0x1407223b0
namespace f4m_1407223b0 {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct NameMapData_1407223b0
{
    BSFixedString name;
    uint64_t value;
};

class NameMapArray_1407223b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~NameMapArray_1407223b0() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                NameMapData_1407223b0* e = (NameMapData_1407223b0*)data;
                uint64_t i = n;
                do {
                    e->name.~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BGSPackageDataNameMap
{
public:
    ~BGSPackageDataNameMap() throw();

    uint64_t refCount;                 // 0x00
    NameMapArray_1407223b0 NameMap;    // 0x08
};

// src: PC_PDB_2019 0x1407223b0
BGSPackageDataNameMap::~BGSPackageDataNameMap() throw()
{
}
}   // namespace f4m_1407223b0

// @f4 0x140722420
namespace f4m_140722420 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1407223b0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_140722420(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1407223b0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140722420

// @f4 0x1407224a0
namespace f4m_1407224a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1407223b0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_1407224a0(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_1407223b0(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1407224a0

// @f4 0x140722560
namespace f4m_140722560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407223b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140722560(void* apArg1, int apArg2)
{
    FUN_1407223b0(apArg1, apArg2);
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
}   // namespace f4m_140722560

// @f4 0x1407225c0
namespace f4m_1407225c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140720130(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407225c0(void* apArg1, int apArg2)
{
    FUN_140720130(apArg1, apArg2);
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
}   // namespace f4m_1407225c0

// @f4 0x140722630
namespace f4m_140722630 {
// Does nothing (an empty override or callback).
void FUN_140722630()
{
}
}   // namespace f4m_140722630

// @f4 0x140722640
namespace f4m_140722640 {
struct Obj {
    char m_pad_0[0x28];
    char m_arr[1];
};

extern "C" void FUN_140722420(unsigned __int64, void*);
void FUN_140722640(Obj* self, unsigned __int64 a) { FUN_140722420(a, self->m_arr); }
}   // namespace f4m_140722640

// @f4 0x140722650
namespace f4m_140722650 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_140722650(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140722650

// @f4 0x140722660
namespace f4m_140722660 {
class IProcedureTreeVisitor;

bool FUN_140722660(const IProcedureTreeVisitor*)
{
    return false;
}
}   // namespace f4m_140722660

// @f4 0x140722670
namespace f4m_140722670 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140722670(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140722670

// @f4 0x140722680
namespace f4m_140722680 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140722680(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140722680

// @f4 0x140722690
namespace f4m_140722690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_140722690(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140722690

// @f4 0x1407226a0
namespace f4m_1407226a0 {
struct SharedData
{
    volatile long referenceCount;
};

struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1407223b0(SharedData* data);
void FUN_141b0f450(HeapManager* heap, int32_t* state);
void FUN_141b0f2e0(HeapManager* heap, void* allocation, bool aligned);

void FUN_1407226a0(SharedData* data)
{
    if (data && _InterlockedDecrement(&data->referenceCount) == 0)
    {
        FUN_1407223b0(data);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, data, false);
    }
}
}   // namespace f4m_1407226a0

// @f4 0x140722720
namespace f4m_140722720 {
class DispatchInterface140722720_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140722720(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140722720_f*>(arg2)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_140722720

// @f4 0x140722740
namespace f4m_140722740 {
// src: RTTI .?AVIProcedureTreeVisitor@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IProcedureTreeVisitor {
public:
    virtual void FUN_140722740();  // vtable slot 2
    virtual bool FUN_140722660();  // vtable slot 3
};

// Does nothing in this class.
void IProcedureTreeVisitor::FUN_140722740()
{
}
}   // namespace f4m_140722740

// @f4 0x140722750
namespace f4m_140722750 {
// Does nothing (an empty override or callback).
void FUN_140722750()
{
}
}   // namespace f4m_140722750

// @f4 0x140722760
namespace f4m_140722760 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x2];
	unsigned int u24;
	unsigned char u28;
	char pad29[0x3];
	unsigned int u2c;
};
extern void* DAT_142cfc260[];

Object* FUN_140722760(Object* apThis)
{
	apThis->u8 = 0x42c80000;
	apThis->pVtable = DAT_142cfc260;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_140722760

// @f4 0x1407227a0
namespace f4m_1407227a0 {
extern void* const DAT_142cfc260[];

struct TESDialoguePackageDataSrc_1407227a0
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint8_t unk08;       
    uint8_t unk09;       
    uint8_t unk0a;       
    uint8_t unk0b;       
    uint32_t unk0c;      
    uint8_t unk10;       
    uint8_t unk11;       
    uint8_t unk12;       
    uint8_t unk13;       
    uint32_t unk14;      
};

// src: RTTI
struct TESDialoguePackageData
{
    void* vfptr;         
    uint32_t unk08;      
    uint32_t unk0c;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint8_t unk20;       
    uint8_t unk21;       
    uint8_t unk22;       
    uint8_t unk23;       
    uint32_t unk24;      
    uint8_t unk28;       
    uint8_t unk29;       
    uint8_t unk2a;       
    uint8_t unk2b;       
    uint32_t unk2c;      
};

TESDialoguePackageData* FUN_1407227a0(TESDialoguePackageData* self, TESDialoguePackageDataSrc_1407227a0* src)
{
    self->vfptr = (void*)DAT_142cfc260;
    self->unk08 = src->unk00;
    self->unk20 = src->unk08;
    self->unk10 = src->unk04;
    self->unk24 = src->unk0c;
    self->unk18 = 0;
    self->unk21 = src->unk09;
    self->unk28 = src->unk10;
    self->unk2c = src->unk14;
    return self;
}
}   // namespace f4m_1407227a0

// @f4 0x1407227f0
namespace f4m_1407227f0 {
extern "C" void* DAT_142cfc260;
extern "C" void* DAT_142cfc048;

struct TESDialoguePackageData_1407227f0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_1407227f0(TESDialoguePackageData_1407227f0* self)
{
    self->vtable = &DAT_142cfc260;
    void* p = self->unk18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142cfc048;
}
}   // namespace f4m_1407227f0

// @f4 0x140722830
namespace f4m_140722830 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    int m2c; // +0x2c
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    Object3* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    int m2c; // +0x2c
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_143743128[];
extern unsigned char DAT_143743250[];
extern unsigned char DAT_1438cc980[];
void* FUN_1407264f0(void*);
void* FUN_140726960(void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
Object* FUN_142936c62(void*, int, void*, void*, int);

void FUN_140722830(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(FUN_142936c62(apArg2, 0, DAT_143743128, DAT_143743250, 0));
    void* value10 = 0;
    if (result != 0)
    {
        apArg1->m8 = result->m8;
        apArg1->m24 = result->m24;
        apArg1->m20 = result->m20;
        if (apArg1->m18 != 0)
        {
            apArg1->m18->vf0(0 + 1);
            apArg1->m18 = 0;
        }
        void* value9 = 0;
        if (result->m18 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value7 = 0;
            if (result4 != 0)
            {
                void* result5 = FUN_1407264f0(result4);
                value7 = result5;
            }
            apArg1->m18 = (Object3*)value7;
            FUN_140726960(value7, result->m18, 0);
            value9 = value7;
        }
        apArg1->m10 = result->m10;
        apArg1->m21 = result->m21;
        apArg1->m28 = result->m28;
        apArg1->m2c = result->m2c;
        value10 = value9;
    }
}
}   // namespace f4m_140722830

// @f4 0x140722a00
namespace f4m_140722a00 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d1468[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_140722a00(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    outputValue1 = value61;
    const uint64_t callResult251 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult251);
    const uint32_t value431 = outputValue1;
    const uint64_t callResult471 = FUN_140152c90(value431);
    const uint64_t callResult791 = FUN_142936c62(callResult471, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d1468), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult791;
    return callResult791;
}
}   // namespace f4m_140722a00

// @f4 0x140722a70
namespace f4m_140722a70 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESTopic : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 4
};

// src: PC_PDB_2019 (PDIAL_TRIGGER_TYPE)
enum PDIAL_TRIGGER_TYPE
{
};

// src: PC_PDB_2019 (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    float fFov;                         // 08
    TESTopic* ptopic;                   // 10
    PackageLocation* pTargetLocation;   // 18
    bool bNOHeadtracking;               // 20
    bool bDoNotControlTarget;           // 21
    bool bSpeakerMoveTalk;              // 22
    float fDistanceStartTalking;        // 24
    bool bSayTo;                        // 28
    PDIAL_TRIGGER_TYPE eTriggerType;    // 2c
};

// src: PC_PDB_2019 0x140722a70
void TESDialoguePackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(fFov);
    apSaveGameBuffer->Write(bNOHeadtracking);
    apSaveGameBuffer->Write(bDoNotControlTarget);
    apSaveGameBuffer->Write(bSpeakerMoveTalk);
    apSaveGameBuffer->Write(fDistanceStartTalking);
    apSaveGameBuffer->Write(bSayTo);
    apSaveGameBuffer->SaveDataEndian(&eTriggerType, 4, 4, 0);
    apSaveGameBuffer->SaveFormID(ptopic, 0);
    bool bhasLocation = pTargetLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation)
        pTargetLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140722a70

// @f4 0x140722d70
namespace f4m_140722d70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct DialogueCondition
{
    virtual ~DialogueCondition() throw();
};

class TESPackageData
{
public:
    virtual ~TESPackageData() throw() {}
    void* package;
    void* location;
};

class TESDialoguePackageData : public TESPackageData
{
public:
    virtual __forceinline ~TESDialoguePackageData() throw()
    {
        delete condition;
    }

    TESDialoguePackageData* FUN_140722d70(uint32_t flags);
    DialogueCondition* condition;
};

TESDialoguePackageData* TESDialoguePackageData::FUN_140722d70(uint32_t flags)
{
    this->TESDialoguePackageData::~TESDialoguePackageData();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_140722d70

// @f4 0x140722df0
namespace f4m_140722df0 {
extern void* DAT_142cfc298[];

void** FUN_140722df0(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cfc298;
	return apThis;
}
}   // namespace f4m_140722df0

// @f4 0x140722e50
namespace f4m_140722e50 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// A heap-allocated record with a virtual destructor.
class EatRecord
{
public:
    virtual ~EatRecord();
};

EatRecord* FUN_1407264f0(void* memory);
void FUN_140726960(EatRecord* record, EatRecord* source, int32_t flags);

class TESPackageData
{
public:
    virtual ~TESPackageData();
};

class TESEatPackageData : public TESPackageData
{
public:
    EatRecord* record;
};

class PackageHolder
{
public:
    void* unk00;
    EatRecord* record;

    void FUN_140722e50(TESPackageData* source);
};

inline void* AllocateRecord(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Copies the eat-package record of the source into this holder, replacing any record held.
void PackageHolder::FUN_140722e50(TESPackageData* source)
{
    TESEatPackageData* eat = dynamic_cast<TESEatPackageData*>(source);
    if (eat)
    {
        if (record)
        {
            delete record;
            record = 0;
        }
        if (eat->record)
        {
            void* memory = AllocateRecord(0x20);
            record = memory ? FUN_1407264f0(memory) : 0;
            FUN_140726960(record, eat->record, 0);
        }
    }
}
}   // namespace f4m_140722e50

// @f4 0x140722f20
namespace f4m_140722f20 {
// src: New Vegas reference; FO4 target uses its address-specific name.
class AF50Location
{
  public:
    bool FUN_140726b70(AF50Location* pkOther);
};

class TESPackageData
{
  public:
    virtual ~TESPackageData();
};

class TESEatPackageData : public TESPackageData
{
  public:
    virtual ~TESEatPackageData();
    bool FUN_140722f20(TESPackageData* pkOtherData);

    AF50Location* m_pkLocation;
};


bool TESEatPackageData::FUN_140722f20(TESPackageData* pkOtherData)
{
    TESEatPackageData* pkOther = dynamic_cast<TESEatPackageData*>(pkOtherData);
    if (!pkOther)
        return true;

    if (m_pkLocation)
    {
        if (m_pkLocation->FUN_140726b70(pkOther->m_pkLocation))
            return true;
    }
    else if (pkOther->m_pkLocation)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140722f20

// @f4 0x140722f90
namespace f4m_140722f90 {
// src: RTTI .?AVTESEatPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESEatPackageData {
public:
    virtual void FUN_140722f90();  // vtable slot 3
};

// Does nothing in this class.
void TESEatPackageData::FUN_140722f90()
{
}
}   // namespace f4m_140722f90

// @f4 0x140722fa0
namespace f4m_140722fa0 {
class TESForm;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy(TESPackageData* apSource, TESForm* apOwner);
    virtual bool Compare(TESPackageData* apOther);
    virtual void InitItem(TESForm* apForm);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESEatPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pSearchLocation;
};

// src: PC_PDB_2019 0x140722fa0
void TESEatPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140722fa0
