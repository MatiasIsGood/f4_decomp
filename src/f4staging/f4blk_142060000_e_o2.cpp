// src/f4staging/f4blk_142060000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14206e0b0
namespace f4m_14206e0b0 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_14206e0b0(void* self) {
    void* ptr1 = *(void**)((uint8_t*)self + 0x20);
    if (ptr1 != nullptr) {
        FUN_14210ec90(ptr1);
    }
    void* ptr2 = *(void**)((uint8_t*)self + 0x18);
    if (ptr2 != nullptr) {
        FUN_14210ec90(ptr2);
    }
}
}   // namespace f4m_14206e0b0

// @f4 0x14206e100
namespace f4m_14206e100 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142eaf9d0;
extern uint8_t DAT_142eafb20;
extern int64_t * DAT_146577eb0;
void FUN_14208f620(uint8_t *, uint64_t);
void FUN_1420c6790(uint8_t *);

void FUN_14206e100(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *v2;
    uint64_t v3;
    uint8_t *this_00;
    uint8_t *v4;
    uint64_t v5;
    uint64_t *v6;
    int64_t v7;

    v1 = self + 0x108;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142eafb20);
    v4 = *(uint8_t **)(self + 0x110);
    while (v4 != v1) {
        v2 = *(uint8_t **)(v4 + 8);
        *(uint8_t **)(*(int64_t *)v4 + 8) = v2;
        **(int64_t **)(v4 + 8) = *(int64_t *)v4;
        *(int64_t *)v4 = -1;
        *(int64_t *)(v4 + 8) = -1;
        (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0);
        v4 = v2;
    }
    *(uint8_t **)v1 = v1;
    *(uint8_t **)(v1 + 8) = v1;
    v3 = *(uint64_t *)(self + 0xf0);
    v5 = 0;
    if (v3 != 0) {
        do {
            v7 = *(int64_t *)(*(int64_t *)(self + 0xe8) + v5 * 8);
            if (v7 != 0) {
                (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(v7 + 0x78));
                FUN_14208f620(*(uint8_t **)(v7 + 0x58),*(uint64_t *)(v7 + 0x60));
                (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(v7 + 0x58));
                FUN_14208f620(*(uint8_t **)(v7 + 0x38),*(uint64_t *)(v7 + 0x40));
                (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(v7 + 0x38));
                FUN_14208f620(*(uint8_t **)(v7 + 0x18),*(uint64_t *)(v7 + 0x20));
                (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(v7 + 0x18));
                (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,v7);
            }
            v5 = v5 + 1;
        } while (v5 < v3);
    }
    v7 = *(int64_t *)(self + 0x120);
    v6 = (uint64_t *)(*(int64_t *)(self + 0x118) + (v7 + -1) * 8);
    for (; v7 != 0; v7 = v7 + -1) {
        this_00 = (uint8_t *)*v6;
        if (this_00 != (uint8_t *)0x0) {
            if (((uint64_t)this_00 & 1) != 0) {
                *v6 = (uint64_t)(this_00 + -1);
            }
            else {
                if ((*(uint32_t *)(this_00 + 0x20) & 0x3fffff) != 0) {
                    *(uint32_t *)(this_00 + 0x20) = *(uint32_t *)(this_00 + 0x20) - 1;
                    FUN_1420c6790(this_00);
                }
            }
        }
        v6 = v6 + -1;
    }
    (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(self + 0x118));
    (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(self + 0xe8));
    (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(self + 200));
    (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(self + 0xa8));
    (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(self + 0x88));
    (*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x60)))(DAT_146577eb0,*(uint64_t *)(self + 0x68));
    *(uint8_t ***)self = (uint8_t **)(&DAT_142eaf9d0);
    return;
}
}   // namespace f4m_14206e100

// @f4 0x14206e340
namespace f4m_14206e340 {
extern "C" void* DAT_146577eb0;

struct Cls_14206e340 {
    void** data;
    uint64_t count;
};

struct Vtbl_14206e340 {
    uint8_t unk00[0x60];
    void (*func60)(void* self, void* arg);
};

extern "C" void FUN_14206e340(Cls_14206e340* self)
{
    uint64_t i = 0;
    if (self->count > i) {
        do {
            void* rsi = self->data[i];
            if (rsi != nullptr) {
                void* mgr = DAT_146577eb0;
                void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x18);
                Vtbl_14206e340* vtbl = *reinterpret_cast<Vtbl_14206e340**>(mgr);
                vtbl->func60(mgr, arg);
                mgr = DAT_146577eb0;
                vtbl = *reinterpret_cast<Vtbl_14206e340**>(mgr);
                vtbl->func60(mgr, rsi);
            }
            ++i;
        } while (i < self->count);
    }
    void* mgr = DAT_146577eb0;
    void* arg = self->data;
    Vtbl_14206e340* vtbl = *reinterpret_cast<Vtbl_14206e340**>(mgr);
    vtbl->func60(mgr, arg);
}
}   // namespace f4m_14206e340

// @f4 0x14206e3c0
namespace f4m_14206e3c0 {
struct GcObject {
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void FUN_1420c6790(GcObject* object);

struct GcPointer {
    uintptr_t taggedObject;

    void Release()
    {
        const uintptr_t value = taggedObject;
        if (value) {
            if (value & 1) {
                taggedObject = value - 1;
            } else {
                GcObject* object = reinterpret_cast<GcObject*>(value);
                const uint32_t state = object->referenceState;
                if (state & 0x3fffff) {
                    object->referenceState = state - 1;
                    FUN_1420c6790(object);
                }
            }
        }
    }
};

struct ScaleformHeap {
    const void* const* dispatch;
    void Free(void* memory)
    {
        enum { FreeSlot = 12 };
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[FreeSlot])(this, memory);
    }
};

struct MemberValue;
struct PropertyRecord;
struct PropertyArray {
    PropertyRecord* entries;
    size_t size;
    size_t capacity;
};
struct PropertyTable {
    void* storage;
};
struct MemberOwner {
    void* resource;
    bool ownsResource;
};

void FUN_14208f620(MemberValue* values, size_t count);
struct MemberValues {
    MemberValue* values;
    size_t count;
    void Destroy()
    {
        FUN_14208f620(values, count);
    }
};

struct ScriptObject {
    const void* dispatch;
    std::aligned_storage<0x30, 8>::type objectState;
    PropertyArray properties;
    PropertyTable propertyIndex;
    std::aligned_storage<0x30, 8>::type memberState;
    GcPointer objectLink;
    GcPointer ownerLink;
    MemberOwner memberOwner;
    MemberValues members;
};

extern const void* const DAT_142eaf570[];
extern ScaleformHeap* DAT_146577eb0;
void FUN_14208f620(MemberValue* values, size_t count);
void FUN_142068680(MemberOwner* owner);
void FUN_142069560(PropertyTable* table);
void FUN_142067450(PropertyArray* array);
void FUN_14206bfe0(ScriptObject* object);

void FUN_14206e3c0(ScriptObject* object)
{
    object->dispatch = DAT_142eaf570;
    object->members.Destroy();
    DAT_146577eb0->Free(object->members.values);
    FUN_142068680(&object->memberOwner);
    object->ownerLink.Release();
    object->objectLink.Release();
    FUN_142069560(&object->propertyIndex);
    FUN_142067450(&object->properties);
    return FUN_14206bfe0(object);
}
}   // namespace f4m_14206e3c0

// @f4 0x14206e490
namespace f4m_14206e490 {
struct SharedRef
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

struct Holder
{
    uint8_t unknown000[0xc8];
    SharedRef* reference;
};

void FUN_14206e3c0(Holder* holder);
void FUN_1420c6790(SharedRef* reference);

void FUN_14206e490(Holder* holder)
{
    SharedRef* reference = holder->reference;
    if (reference != NULL)
    {
        if (((uintptr_t)reference & 1) != 0)
        {
            holder->reference = (SharedRef*)((uintptr_t)reference - 1);
        }
        else
        {
            uint32_t count = reference->count;
            if ((count & 0x3fffff) != 0)
            {
                reference->count = count - 1;
                FUN_1420c6790(reference);
            }
        }
    }
    FUN_14206e3c0(holder);
}
}   // namespace f4m_14206e490

// @f4 0x14206e4f0
namespace f4m_14206e4f0 {
extern "C" void* DAT_142eaf630;
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* self);

struct Cls_14206e4f0 {
    void* vtable;
    uint8_t unk08[0xc0];
    void* ref0c8;
};

extern "C" void FUN_14206e4f0(Cls_14206e4f0* self)
{
    self->vtable = &DAT_142eaf630;
    void* p = self->ref0c8;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ref0c8 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            FUN_14206e3c0(self);
            return;
        }
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((count & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = count - 1;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_14206e4f0

// @f4 0x14206e550
namespace f4m_14206e550 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern char DAT_142eb3fd0[];
void FUN_14208f7d0(unsigned __int64, Object*);
void FUN_14206bcd0(Object*);

void FUN_14206e550(Object* apThis)
{
	apThis->p0 = DAT_142eb3fd0;
	FUN_14208f7d0(apThis->u28 & 0xfffffffffffffffe, apThis);
	FUN_14206bcd0(apThis);
}
}   // namespace f4m_14206e550

// @f4 0x14206e590
namespace f4m_14206e590 {
// An object with a member pointer at +0x48.  src: reasoned name
struct Owner {
    char pad00[0x48];
    void* member;  // +0x48
};

extern "C" void FUN_14210ec90(void* member);
extern "C" void FUN_14216ae10(Owner* self);

// Releases the member and then tears down the owner.  src: reasoned name
extern "C" void FUN_14206e590(Owner* self)
{
    if (self->member != NULL)
        FUN_14210ec90(self->member);
    FUN_14216ae10(self);
}
}   // namespace f4m_14206e590

// @f4 0x14206e5c0
namespace f4m_14206e5c0 {
struct Heap {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *p) throw();
};
extern Heap *DAT_146577eb0;
extern const void *DAT_142eafb18[];

extern void FUN_1420c6890(void *self) throw();

namespace Scaleform {
class AmpStats;
template<class T, int Shift, int PageSize, class Alloc> class ArrayPagedBase {
public:
    void ClearAndRelease() throw();
    ~ArrayPagedBase() throw() { ClearAndRelease(); }
};
template<class T, int Stat> struct AllocatorPagedCC {};
namespace GFx { namespace AS3 { class Value; } }
template<class T> struct ConstructorMov {
    static void DestructArray(T *p, unsigned __int64 count) throw();
};
namespace GFx {
namespace AS3 {

struct StrNode {
    int RefCount;
};

class Value {
public:
    unsigned long Flags;
    void *Bonus;
    void *V1;
    void *V2;
    ~Value() throw() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) {
                StrNode *node = static_cast<StrNode *>(Bonus);
                if (--node->RefCount == 0)
                    DAT_146577eb0->Free(node);
                Flags &= 0xfffffde0;
                Bonus = 0;
                V1 = 0;
                V2 = 0;
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
private:
    uintptr_t pRCCRaw;
    const RefCountBaseGC *pNext, *pPrev;
    mutable unsigned long RefCount;
    void ReleaseInternal() const throw();
public:
    void Release() const throw() {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};


template<class T> class SPtr {
public:
    T *pObject;
    ~SPtr() throw() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
class ASRefCountCollector {
public:
    void ForceCollect(AmpStats *stats, unsigned int flags) throw();
};
class CallFrame {
public:
    ~CallFrame() throw();
    char state[0x88];
};
class ValueStack {
public:
    ~ValueStack() throw();
    void *a, *b, *c, *d;
};
class ValueRegisterFile {
public:
    ~ValueRegisterFile() throw();
    void *a, *b, *c, *d, *e;
};
struct ScopeArray {
    Value *Data;
    unsigned __int64 Size;
    void *unk10;
    void *unk18;
    ~ScopeArray() throw() {
        Scaleform::ConstructorMov<Value>::DestructArray(Data, Size);
        DAT_146577eb0->Free(Data);
    }
};
struct GlobalArray {
    void *Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    ~GlobalArray() throw() { DAT_146577eb0->Free(Data); }
};
struct CallStackPaged : ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > {
    void *a, *b, *c, *d, *e;
    CallFrame Top;
};
struct GCGuard {
    ASRefCountCollector *pCollector;
    ~GCGuard() throw() { pCollector->ForceCollect(0, 1); }
};
struct WeakArray {
    void *Data;
    ~WeakArray() throw() { DAT_146577eb0->Free(Data); }
};
typedef SPtr<RefCountBaseGC<328> > GP;
class VM {
public:
    ~VM() throw();
    const void *const *vtable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    void *StringManagerRef;
    GCGuard GC;
    void *UI;
    int InInitializer;
    void *MHeap;
    GP XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeArray ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    GlobalArray GlobalObjects;
    CallStackPaged CallStack;
    GP SystemDomain, CurrentDomain, PublicNamespace, AS3Namespace, VectorNamespace, ProxyNamespace, XMLNamespace;
    GP TraitsClassClass, TraitsObject, TraitsNamespace, TraitsFunction, TraitsBoolean, TraitsNumber, TraitsInt, TraitsUint;
    GP TraitsString, TraitsArray, TraitsQName, TraitsCatch, TraitsVector, TraitsVector_int, TraitsVector_uint, TraitsVector_Number;
    GP TraitsVector_String, TraitsApplicationDomain, TraitsDomain, TraitsNull, TraitsVoid, NoFunctionTraits, DefXMLNamespace;
    GP TraitaGlobalObject, GlobalObject;
    Value GlobalObjectValue;
    WeakArray VMAbcFilesWeak;
    void UnregisterAllAbcFiles() throw();
};

// src: PC_PDB_2019 0x14206e5c0
VM::~VM() throw()
{
    vtable = DAT_142eafb18;
    InDestructor = true;
    UnregisterAllAbcFiles();
}
} } }
}   // namespace f4m_14206e5c0

// @f4 0x14206ed80
namespace f4m_14206ed80 {
struct Object;

struct Membera0_Object
{
	char data[0x8];
};

struct Membera8_Object
{
	char data[0x8];
};

struct Memberb0_Object
{
	char data[0x18];
};

struct Memberc8_Object
{
	char data[0x8];
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	char pad30[0x68];
	unsigned __int64 u98;
	Membera0_Object ka0;
	Membera8_Object ka8;
	Memberb0_Object kb0;
	Memberc8_Object kc8;
	Memberd0_Object kd0;
};

extern char DAT_142eafa40[];
void FUN_1420c78d0(unsigned __int64, Object*);
void FUN_142067350(void*);
void FUN_1420690a0(void*);
void FUN_142067920(void*);
void FUN_142069900(void*);
void FUN_142069850(void*);
void FUN_14210ec90(unsigned __int64);
void FUN_14206ee50(Object*);

void FUN_14206ed80(Object* apThis)
{
	apThis->p0 = DAT_142eafa40;
	FUN_1420c78d0(apThis->u28, apThis);
	FUN_142067350(&apThis->kd0);
	FUN_1420690a0(&apThis->kc8);
	FUN_142067920(&apThis->kb0);
	FUN_142069900(&apThis->ka8);
	FUN_142069850(&apThis->ka0);
	unsigned __int64 v0 = apThis->u98;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	FUN_14206ee50(apThis);
}
}   // namespace f4m_14206ed80

// @f4 0x14206ee00
namespace f4m_14206ee00 {
extern const unsigned char DAT_142eafb00[];

void FUN_1420679a0(__int64);
__int64 FUN_14206bfe0(__int64);
void FUN_1420693e0(__int64);
void FUN_142083ff0(__int64);

// VMAppDomain // src: PDB 1.10.155
struct VMAppDomain {
    void** vftable;
    char reserved[0x28];
    char classTraitsSet[0x10];
    char childDomains[0x08];
};

__int64 FUN_14206ee00(VMAppDomain* self)
{
    self->vftable = (void**)&DAT_142eafb00;
    FUN_1420679a0((__int64)(char*)self->childDomains);
    FUN_142083ff0((__int64)(char*)self->classTraitsSet);
    FUN_1420693e0((__int64)(char*)self->classTraitsSet);
    return FUN_14206bfe0((__int64)self);
}
}   // namespace f4m_14206ee00

// @f4 0x14206ee50
namespace f4m_14206ee50 {
extern "C" void FUN_1420697c0(void* self);
extern "C" void FUN_142067820(void* self);
extern "C" void FUN_142069710(void* self);
extern "C" void FUN_142067630(void* self);
extern "C" void FUN_1420677a0(void* self);
extern "C" void FUN_142083f40(void* self);
extern "C" void FUN_142069330(void* self);
extern "C" void FUN_1420c6790(void* self);
extern "C" void FUN_14206bfe0(void* self);
extern "C" float DAT_142eaf9f0;

struct Cls_14206ee50 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x38];
    uint8_t unk70[0x20];
};

extern "C" void FUN_14206ee50(Cls_14206ee50* self)
{
    *reinterpret_cast<float**>(self) = &DAT_142eaf9f0;
    FUN_1420697c0(reinterpret_cast<uint8_t*>(self) + 0x90);
    FUN_142067820(reinterpret_cast<uint8_t*>(self) + 0x78);
    FUN_142069710(reinterpret_cast<uint8_t*>(self) + 0x70);
    FUN_142067630(reinterpret_cast<uint8_t*>(self) + 0x58);
    FUN_1420677a0(reinterpret_cast<uint8_t*>(self) + 0x40);
    FUN_142083f40(reinterpret_cast<uint8_t*>(self) + 0x38);
    FUN_142069330(reinterpret_cast<uint8_t*>(self) + 0x38);
    void* p = self->unk30;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->unk30 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            FUN_14206bfe0(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((v & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v - 1;
            FUN_1420c6790(p);
        }
    }
    FUN_14206bfe0(self);
}
}   // namespace f4m_14206ee50

// @f4 0x14206ef00
namespace f4m_14206ef00 {
struct Object;
class Type_146577eb0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

extern Type_146577eb0* DAT_146577eb0;
void FUN_14208f620(unsigned __int64, unsigned __int64);

void FUN_14206ef00(Object* apThis)
{
	FUN_14208f620(apThis->u8, apThis->u10);
	DAT_146577eb0->V12(apThis->u8);
}
}   // namespace f4m_14206ef00

// @f4 0x14206ef30
namespace f4m_14206ef30 {
// The heap the script values take their memory from; its thirteenth virtual function frees a block.
class MemoryHeap {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Free(void* memory) throw();
};

extern MemoryHeap* DAT_146577eb0;

// What a weakly held value points at: a count of holders comes first.
struct WeakProxy {
    int32_t refCount;
};

class ScriptValue;
void FUN_1420c6890(ScriptValue* value) throw();

// A value of the user-interface script machine: flags (the kind in the low five bits, bit 9 for weak
// references), a weak proxy and two words of content.
class ScriptValue {
public:
    int32_t GetKind() const throw() { return kind; }
    bool IsWeakRef() const throw() { return weakRef; }

    void FUN_14206ef30() throw();

    uint32_t kind : 5;
    uint32_t unk5 : 4;
    uint32_t weakRef : 1;
    uint32_t unk10 : 22;
    WeakProxy* weakProxy;
    uint64_t content0;
    uint64_t content1;
};

// Lets go of what the value holds. Simple kinds hold nothing; a weak reference drops its proxy and becomes
// undefined; everything else goes through the general release.
void ScriptValue::FUN_14206ef30() throw()
{
    if (GetKind() > 9) {
        if (IsWeakRef()) {
            WeakProxy* proxy = weakProxy;
            if (--proxy->refCount == 0) {
                DAT_146577eb0->Free(proxy);
            }
            weakProxy = 0;
            content0 = 0;
            content1 = 0;
            weakRef = 0;
            kind = 0;
        } else {
            FUN_1420c6890(this);
        }
    }
}
}   // namespace f4m_14206ef30

// @f4 0x14206ef90
namespace f4m_14206ef90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct Object3
{
    uint16_t m0;
    uint8_t pad2[0x6];
    Object2* m8;
    uint8_t pad10[0x8];
    Object2* m18;
    Object2* m20;
};

struct Object4
{
    uint8_t pad0[0x10];
    Object2* m10;
};

extern Object* DAT_146577eb0;
void FUN_1420c6890(void*);

void FUN_14206ef90(Object3* apThis)
{
    while (apThis->m20 != 0)
    {
        Object4* reserved = (Object4*)apThis->m20;
        apThis->m20 = reserved->m10;
        DAT_146577eb0->vf12(reserved);
    }

    uint16_t i = 0;
    if (i < (&apThis->m0)[0])
    {
        do
        {
            Object2* value = (Object2*)((uint8_t*)apThis->m8 + ((uint64_t)(uint32_t)i << 5));
            unsigned int flags = value->m0;
            if ((int)(flags & 0x1f) > 9)
            {
                if (((uint8_t)(flags >> 9) & 1) != 0)
                {
                    void* ref = value->m8;
                    if (--(*(int*)ref) == 0)
                    {
                        DAT_146577eb0->vf12(ref);
                    }
                    (&value->m0)[0] &= 0xfffffde0;
                    (&value->m8)[0] = 0;
                    (&value->m10)[0] = 0;
                    (&value->m18)[0] = 0;
                }
                else
                {
                    FUN_1420c6890(value);
                }
            }
            ++i;
        } while (i < (&apThis->m0)[0]);
    }

    Object2* currentPage = apThis->m18;
    if (currentPage != 0)
    {
        DAT_146577eb0->vf12(currentPage);
    }
}
}   // namespace f4m_14206ef90
