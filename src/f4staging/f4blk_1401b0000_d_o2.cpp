// src/f4staging/f4blk_1401b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>

// @f4 0x1401bd020
namespace f4m_1401bd020 {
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
RefCell42a* FUN_1401bd020(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1401bd020

// @f4 0x1401bd090
namespace f4m_1401bd090 {
extern const unsigned char DAT_142c5d288[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);
void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned);

// BSFadeNode reference-counted base from the PDB type layout. // src: PDB 1.10.155
struct BSFadeNode
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // +0x08
};

// BGSPrimitive from the PDB class layout. // src: PDB 1.10.155
struct BGSPrimitive
{
    const unsigned char* vftable; // +0x00
    int eType;                    // +0x08
    float Radii[3];               // +0x0C
    BSFadeNode* spNode;           // +0x18
};

// BGSPrimitive::`scalar deleting destructor' // src: PDB 1.10.155
BGSPrimitive* FUN_1401bd090(BGSPrimitive* thisObj, int flags)
{
    thisObj->vftable = DAT_142c5d288;

    BSFadeNode* node = thisObj->spNode;
    if (node != nullptr && _InterlockedDecrement(&node->m_uiRefCount) == 0)
        node->DeleteThis();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisObj, false);
    }

    return thisObj;
}
}   // namespace f4m_1401bd090

// @f4 0x1401bd100
namespace f4m_1401bd100 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
extern const void* const DAT_142c5d288[];

struct SceneObject
{
    virtual ~SceneObject();
    virtual void DeleteThis();

    long references;
};

struct Primitive
{
    const void* const* dispatch;
    float halfExtents[3];
    uint32_t type;
    SceneObject* geometry;
};

Primitive* FUN_1401bd100(Primitive* primitive, uint32_t deleteFlags)
{
    primitive->dispatch = DAT_142c5d288;
    SceneObject* geometry = primitive->geometry;
    if (geometry && !_InterlockedDecrement(&geometry->references))
        geometry->DeleteThis();

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, primitive, false);
    }
    return primitive;
}
}   // namespace f4m_1401bd100

// @f4 0x1401bd170
namespace f4m_1401bd170 {
extern "C" void* DAT_142c5d288;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* FUN_1401bd170(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd170

// @f4 0x1401bd1e0
namespace f4m_1401bd1e0 {
extern "C" void* DAT_142c5d288;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* FUN_1401bd1e0(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd1e0

// @f4 0x1401bd250
namespace f4m_1401bd250 {
extern "C" void* DAT_142c5d288;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* FUN_1401bd250(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd250

// @f4 0x1401bd2c0
namespace f4m_1401bd2c0 {
extern "C" void* DAT_142c5d288;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefObj_1401bd170 {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive_1401bd170 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefObj_1401bd170* refObj;
};

extern "C" BGSPrimitive_1401bd170* FUN_1401bd2c0(BGSPrimitive_1401bd170* self, int flags)
{
    self->vtable = &DAT_142c5d288;
    RefObj_1401bd170* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bd2c0

// @f4 0x1401bd330
namespace f4m_1401bd330 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1401bd330 {
public:
    void* vtbl;         // +0x00

    Cls1401bd330* FUN_1401bd330(int flags);
};

Cls1401bd330* Cls1401bd330::FUN_1401bd330(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401bd330

// @f4 0x1401bd390
namespace f4m_1401bd390 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long DAT_145c08e70;   // live NiRefObject count

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, true);
    }

    volatile long refCount;   // 0x08
};

struct NiPointer_1401bd390
{
    ~NiPointer_1401bd390() throw()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    NiRefObject* object;
};

// src: RTTI (BSPortal, virtual slot 0: deleting destructor)
class BSPortal : public NiRefObject
{
public:
    void* FUN_1401bd390(uint32_t flags);

    char pad10[0x140 - 0x10];
    NiPointer_1401bd390 shared;   // 0x140
};

void* BSPortal::FUN_1401bd390(uint32_t flags)
{
    this->BSPortal::~BSPortal();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1401bd390

// @f4 0x1401bd420
namespace f4m_1401bd420 {
struct NiRTTI;
extern const NiRTTI DAT_146098d90;

class BSMultiBoundSphere {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundSphere::GetRTTI() const
{
    return &DAT_146098d90;
}
}   // namespace f4m_1401bd420

// @f4 0x1401bd430
namespace f4m_1401bd430 {
struct NiRTTI;
extern const NiRTTI DAT_146098dc0;

class BSPortal {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPortal::GetRTTI() const
{
    return &DAT_146098dc0;
}
}   // namespace f4m_1401bd430

// @f4 0x1401bd440
namespace f4m_1401bd440 {
class BGSPrimitive;

int FUN_1401bd440(const BGSPrimitive*)
{
    return 0;
}
}   // namespace f4m_1401bd440

// @f4 0x1401bd450
namespace f4m_1401bd450 {
// Owner of a float at 0x24; the class is not identified yet.
class Unknown1401bd450 {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    float unk24;

    float FUN_1401bd450() const;
};

// Returns the float stored at 0x24.
float Unknown1401bd450::FUN_1401bd450() const
{
    return unk24;
}
}   // namespace f4m_1401bd450

// @f4 0x1401bd460
namespace f4m_1401bd460 {
// FUN_1401bd460: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401bd460 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401bd460 {
    uint64_t unk00;  // 00

    void FUN_1401bd460(Inner_1401bd460* a_object);
};

void Object_1401bd460::FUN_1401bd460(Inner_1401bd460* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401bd460

// @f4 0x1401bd4a0
namespace f4m_1401bd4a0 {
// src: the BuildMachine string literal returned by this getter.
const char* GetBuildMachine()
{
    return "\"RKVBGSBUILD08\"";
}
}   // namespace f4m_1401bd4a0

// @f4 0x1401bd4b0
namespace f4m_1401bd4b0 {
// src: the BuildConfiguration string literal returned by this getter.
const char* GetBuildConfiguration()
{
    return "\"Release Final\"";
}
}   // namespace f4m_1401bd4b0

// @f4 0x1401bd4c0
namespace f4m_1401bd4c0 {
// src: the BuildVersion string literal returned by this getter.
const char* GetBuildVersion()
{
    return "1.10.163.0";
}
}   // namespace f4m_1401bd4c0

// @f4 0x1401bd4d0
namespace f4m_1401bd4d0 {
const char* FUN_1401bd4d0()
{
    return "Target File Unknown";
}
}   // namespace f4m_1401bd4d0

// @f4 0x1401bd4e0
namespace f4m_1401bd4e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401bd4e0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401bd4e0

// @f4 0x1401bd500
namespace f4m_1401bd500 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401bd500(void **item);
};

bool HolderStub::FUN_1401bd500(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401bd500

// @f4 0x1401bd540
namespace f4m_1401bd540 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1401bd540(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401bd540

// @f4 0x1401bd550
namespace f4m_1401bd550 {
struct Form;
struct FormIndex;

struct FormRegistry
{
    FormIndex* GetFormIndex()
    {
        return reinterpret_cast<FormIndex*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }
};

struct FormVisitor
{
    uint32_t mode;
};

extern FormRegistry* DAT_1458cd0a0;

void FUN_14000eea0(FormIndex* index, Form* form, uint32_t mode);

bool FUN_1401bd550(const FormVisitor* visitor, Form* const& entry)
{
    Form* form = entry;
    if (form)
        FUN_14000eea0(DAT_1458cd0a0->GetFormIndex(), form, visitor->mode);
    return false;
}
}   // namespace f4m_1401bd550

// @f4 0x1401bd5a0
namespace f4m_1401bd5a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401bd5a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401bd5a0

// @f4 0x1401bd610
namespace f4m_1401bd610 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1401bd610(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401bd610

// @f4 0x1401bd670
namespace f4m_1401bd670 {
// FUN_1401bd670: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401bd670;

class Checker_1401bd670 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401bd670* a_item);  // 20
};

struct Callback_1401bd670 {
    bool*              result;   // 00
    Checker_1401bd670* checker;  // 08

    uint32_t FUN_1401bd670(void* a_key, Item_1401bd670* a_item);
};

uint32_t Callback_1401bd670::FUN_1401bd670(void* a_key, Item_1401bd670* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401bd670

// @f4 0x1401bd6b0
namespace f4m_1401bd6b0 {
extern "C" void FUN_1402f7b50(void* self, uint32_t a, uint32_t b);

struct Cls_1401bd6b0 {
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
    uint8_t unk50;
};

extern "C" Cls_1401bd6b0* FUN_1401bd6b0(Cls_1401bd6b0* self)
{
    FUN_1402f7b50(self, 0, 0);
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    self->unk50 = 0;
    return self;
}
}   // namespace f4m_1401bd6b0

// @f4 0x1401bd8b0
namespace f4m_1401bd8b0 {
extern "C" void* FUN_14003c970(void* param);

struct FUN_1401bd8b0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_1401bd8b0(FUN_1401bd8b0_Struct* self, void* param)
{
    void* obj = self->unk10;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
        release(obj, 1);
        self->unk10 = nullptr;
    }
    if (param != nullptr) {
        void* result = FUN_14003c970(param);
        self->unk10 = result;
    }
}
}   // namespace f4m_1401bd8b0

// @f4 0x1401bd900
namespace f4m_1401bd900 {
// src: PC_PDB_2019 0x1401bd900 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_14003c970(uint8_t*);
uint8_t* FUN_1402f7c20(uint8_t*, uint8_t*);

uint8_t* FUN_1401bd900(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    uint64_t t3;
    int32_t r4;
    uint64_t t5;
    uint64_t t6;
    int32_t r7;
    uint64_t t8;
    uint64_t t9;
    int32_t r10;
    uint64_t t11;
    t0 = *(uint64_t*)(a1 + 0x10);
    if ((*(uint64_t*)(self + 0x10) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10))))(*(uint64_t*)(self + 0x10), 1);
        *(uint64_t*)(self + 0x10) = (uint64_t)0;
    }
    if ((t0 != (uint64_t)0)) {
        r1 = FUN_14003c970((uint8_t*)t0);
        *(uint64_t*)(self + 0x10) = (uint64_t)r1;
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    FUN_1402f7c20(self, a1);
    *(uint64_t*)(self + 0x18) = *(uint64_t*)(a1 + 0x18);
    *(uint64_t*)(self + 0x20) = *(uint64_t*)(a1 + 0x20);
    *(uint64_t*)(self + 0x28) = *(uint64_t*)(a1 + 0x28);
    t2 = ((uint64_t*)(self + 0x30))[0];
    t3 = *(uint64_t*)(a1 + 0x30);
    if ((t2 != t3)) {
        if ((t3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            v1 = t3;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x30) = v1;
        if ((t2 != (uint64_t)0)) {
            r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r4 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    t5 = *(uint64_t*)(a1 + 0x40);
    t6 = *(uint64_t*)(self + 0x40);
    if ((t5 != t6)) {
        if ((t5 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t5 + 0x10));
            v2 = t5;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x40) = v2;
        if ((t6 != (uint64_t)0)) {
            r7 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t6 + 0x10));
            if ((r7 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t6)))(t6, 1);
            }
        }
    }
    t8 = *(uint64_t*)(self + 0x48);
    t9 = *(uint64_t*)(a1 + 0x48);
    if ((t8 != t9)) {
        if ((t9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
            v3 = t9;
        } else {
            v3 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x48) = v3;
        if ((t8 != (uint64_t)0)) {
            r10 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t8 + 0x8));
            if ((r10 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t8) + 0x8))();
            }
        }
    }
    *(uint8_t*)(self + 0x50) = (uint8_t)*(uint8_t*)(a1 + 0x50);
    t11 = *(uint64_t*)(a1 + 0x38);
    *(uint64_t*)(a1 + 0x38) = *(uint64_t*)(self + 0x38);
    *(uint64_t*)(self + 0x38) = t11;
    return self;
}
}   // namespace f4m_1401bd900

// @f4 0x1401bda20
namespace f4m_1401bda20 {
void* FUN_1401bda20(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1401bda20

// @f4 0x1401bda30
namespace f4m_1401bda30 {
void FUN_140822500(void* target, void* value);

struct FUN_1401bda30_Context
{
    uint8_t unk00[0x40];
    void*   target; // 0x40
};

// Reasoned: a visitor callback; hands the value to the context's target when there is one.
bool FUN_1401bda30(void* const* value, void* unused, FUN_1401bda30_Context* context)
{
    if (context->target)
        FUN_140822500(context->target, *value);
    return true;
}
}   // namespace f4m_1401bda30

// @f4 0x1401bda60
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace f4m_1401bda60 {
class TESForm;
class TBO_InstanceData;
class NiNode;
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};
class BIPOBJECT {
public:
  BGSObjectInstance parent;
  void *modExtra;
  void *armorAddon;
  void *part;
  void *skinTexture;
  void *partClone;
  void *handleList;
  void *spare40;
  void *spare48;
  bool skinned;
  BIPOBJECT()
      : parent(0, 0), modExtra(0), armorAddon(0), part(0), skinTexture(0),
        partClone(0), handleList(0), spare40(0), spare48(0), skinned(false) {}
  void Clear() throw();
};
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
};
extern NiRTTI DAT_145c08ec0;
#define V1(n) virtual void v##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)
class TESObjectREFR {
public:
  V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9)
  V10(10) V10(11) V10(12)
  V1(130) V1(131) V1(132) V1(133) V1(134) V1(135) V1(136) V1(137) V1(138)
  virtual NiAVObject *Get3D(bool abFirstPerson) const;
  char formData[0x12];
  unsigned char formType;
  char handleData[0xd];
  unsigned int uiRefCount;
};
class Actor : public TESObjectREFR {};
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() : value(0) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apPtr);
};
static __forceinline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apRef) {
  if (apRef && (apRef->uiRefCount & 0x3ff) == 0) {
    BSPointerHandle<TESObjectREFR> null;
    null.value = DAT_1438cce04;
    return null;
  }
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_NONE = -1 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor, NiAVObject &ar3D,
                          const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abTarget);
}
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BipedAnim : public BSIntrusiveRefCounted {
public:
  NiNode *pRoot;
  BIPOBJECT object[44];
  BIPOBJECT bufferedObjects[44];
  BSPointerHandle<TESObjectREFR> hActorRef;
  BipedAnim(TESObjectREFR *apRef, bool abFirst);
};

// src: PC_PDB_2019 0x1401bda60
BipedAnim::BipedAnim(TESObjectREFR *apRef, bool abFirst) : pRoot(0) {
  for (int i = 0; i < 44; ++i) {
    bufferedObjects[i].Clear();
    object[i].Clear();
  }
  hActorRef = GetHandle(apRef);
  if (apRef) {
    NiAVObject *p3D = apRef->Get3D(abFirst);
    if (p3D) {
      Actor *pActor = apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
      if (pActor) {
        NiAVObject *pRootObj = ActorUtils::GetBodyPart3D(
            *pActor, *p3D, BGSBodyPartDefs::LIMB_ENUM(0x12), false);
        if (pRootObj && pRootObj->IsKindOf(&DAT_145c08ec0))
          pRoot = reinterpret_cast<NiNode *>(pRootObj);
      }
    }
  }
}
}   // namespace f4m_1401bda60
#pragma pop_macro("V1")
#pragma pop_macro("V10")

// @f4 0x1401bdc10
namespace f4m_1401bdc10 {
extern "C" void FUN_1401bdd80(void* self);
extern "C" void FUN_1401bd700(void* self);

struct Cls_1401bdc10 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void FUN_1401bdc10(Cls_1401bdc10* self)
{
    self->unk08 = nullptr;
    FUN_1401bdd80(self);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1e50;
    int esi = 0x2b;
    do {
        rbx -= 0x58;
        FUN_1401bd700(rbx);
        --esi;
    } while (esi >= 0);
    rbx = reinterpret_cast<uint8_t*>(self) + 0xf30;
    int edi = 0x2b;
    do {
        rbx -= 0x58;
        FUN_1401bd700(rbx);
        --edi;
    } while (edi >= 0);
}
}   // namespace f4m_1401bdc10

// @f4 0x1401bdc90
namespace f4m_1401bdc90 {
extern unsigned char DAT_145c08ec0[];  // NiNode::ms_RTTI  // src: PDB 1.10.155

struct NiRTTI
{
    const char* m_pcName;
    NiRTTI* m_pkBaseRTTI;
};

struct NiNode;

struct NiAVObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual NiRTTI* GetRTTI();
};

enum LIMB_ENUM : int
{
    LIMB_BODY = 18
};

NiAVObject* FUN_140ca5b30(const Actor* apActor, NiAVObject* apRoot, const LIMB_ENUM* apLimb, bool abSkip);

struct BipedAnim
{
    unsigned int uiRefCount;
    unsigned char pad[4];
    NiNode* pRoot;  // src: PDB 1.10.155

    void InitRoot(const Actor* apRefr, NiAVObject* apRoot);  // src: PDB 1.10.155
};

// src: PDB 1.10.155
void BipedAnim::InitRoot(const Actor* apRefr, NiAVObject* apRoot)
{
    const Actor* actor = (apRefr->cFormType == 65) ? apRefr : nullptr;
    if (actor == nullptr)
        return;

    LIMB_ENUM limb = LIMB_BODY;
    NiAVObject* bodyPart = FUN_140ca5b30(actor, apRoot, &limb, false);
    if (bodyPart == nullptr)
        return;

    NiRTTI* rtti = bodyPart->GetRTTI();
    if (rtti != nullptr)
    {
        NiRTTI* nodeRTTI = reinterpret_cast<NiRTTI*>(DAT_145c08ec0);
        do
        {
            if (rtti == nodeRTTI)
            {
                pRoot = reinterpret_cast<NiNode*>(bodyPart);
                break;
            }
            rtti = rtti->m_pkBaseRTTI;
        } while (rtti != nullptr);
    }
}
}   // namespace f4m_1401bdc90

// @f4 0x1401bdd20
namespace f4m_1401bdd20 {
// BipedAnim::RemoveClothingAndArmor: strip every clothing/armor part from the object slots. // src: PDB 1.10.155

struct BIPOBJECT  // src: PDB 1.10.155
{
    unsigned char data[0x58];
};

struct BipedAnim  // src: PDB 1.10.155
{
    unsigned int refCount;
    unsigned int pad;
    void* pRoot;
    BIPOBJECT object[44];
};

extern unsigned char DAT_1459d6ee1;  // bSkipRemovePart // src: PDB 1.10.155

void FUN_1401bdf50(BipedAnim* pAnim, BIPOBJECT* pObject, bool bRemove);  // BipedAnim::RemovePart // src: PDB 1.10.155

void FUN_1401bdd20(BipedAnim* pAnim)
{
    BIPOBJECT* object = pAnim->object;
    for (__int64 i = 44; i != 0; --i)
    {
        if (!DAT_1459d6ee1)
            FUN_1401bdf50(pAnim, object, true);
        ++object;
    }
}
}   // namespace f4m_1401bdd20

// @f4 0x1401bdd80
namespace f4m_1401bdd80 {
struct SceneNode;
struct EquipmentForm;
struct EquipmentAttachment;
struct EquipmentEffect;

struct EquipmentSlot
{
    EquipmentForm* form;
    EquipmentForm* replacement;
    EquipmentAttachment* attachment;
    uint64_t attachmentHandle;
    uint64_t attachmentFlags;
    uint64_t modelState;
    SceneNode* model;
    SceneNode* parent;
    SceneNode* overlay;
    EquipmentEffect* effect;
    uint64_t effectFlags;
};

struct EquipmentModel
{
    void* dispatch;
    void* owner;

    enum { SlotCount = 44 };
    EquipmentSlot slots[2 * SlotCount];
};

struct EquipmentLock
{
    uint32_t ownerThread;
    volatile long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

extern EquipmentLock DAT_1458d4b30;
extern bool DAT_1459d6ee1;

void FUN_1400244d0(EquipmentLock* lock, uint32_t retries);
void FUN_1401bdf50(EquipmentModel* model, EquipmentSlot* slot, bool reset);

void FUN_1401bdd80(EquipmentModel* model)
{
    FUN_1400244d0(&DAT_1458d4b30, 0);

    EquipmentSlot* slot = model->slots + EquipmentModel::SlotCount;
    size_t remaining = EquipmentModel::SlotCount;
    do
    {
        if (!DAT_1459d6ee1)
            FUN_1401bdf50(model, slot - EquipmentModel::SlotCount, true);
        FUN_1401bdf50(model, slot, true);
        ++slot;
    } while (--remaining);

    DAT_1458d4b30.Release();
}
}   // namespace f4m_1401bdd80
