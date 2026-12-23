// src/f4staging/f4blk_141120000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14112b050
namespace f4m_14112b050 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14112b050(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14112b050

// @f4 0x14112b0b0
namespace f4m_14112b0b0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14112b0b0(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14112b0b0

// @f4 0x14112b110
namespace f4m_14112b110 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14112b110(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14112b110

// @f4 0x14112b8d0
namespace f4m_14112b8d0 {
// src: reasoned name

void* FUN_14112b180(void*, void*);

void* FUN_14112b8d0(char* rcx)
{
    return FUN_14112b180(rcx + 272, rcx);
}
}   // namespace f4m_14112b8d0

// @f4 0x14112b8e0
namespace f4m_14112b8e0 {
// src: reasoned name

void* FUN_14112b2f0(void*, void*);

void* FUN_14112b8e0(char* rcx)
{
    return FUN_14112b2f0(rcx + 272, rcx);
}
}   // namespace f4m_14112b8e0

// @f4 0x14112b8f0
namespace f4m_14112b8f0 {
// src: reasoned name

void* FUN_14112b460(void*, void*);

void* FUN_14112b8f0(char* rcx)
{
    return FUN_14112b460(rcx + 208, rcx);
}
}   // namespace f4m_14112b8f0

// @f4 0x14112b900
namespace f4m_14112b900 {
// src: reasoned name

void* FUN_14112b180(void*, void*);

void* FUN_14112b900(char* rcx)
{
    return FUN_14112b180(rcx + 216, rcx);
}
}   // namespace f4m_14112b900

// @f4 0x14112b910
namespace f4m_14112b910 {
// src: reasoned name

void* FUN_14112b2f0(void*, void*);

void* FUN_14112b910(char* rcx)
{
    return FUN_14112b2f0(rcx + 216, rcx);
}
}   // namespace f4m_14112b910

// @f4 0x14112b920
namespace f4m_14112b920 {
// src: reasoned name

void* FUN_14112b460(void*, void*);

void* FUN_14112b920(char* rcx)
{
    return FUN_14112b460(rcx + 152, rcx);
}
}   // namespace f4m_14112b920

// @f4 0x14112b930
namespace f4m_14112b930 {
// src: reasoned name

void* FUN_14112b180(void*, void*);

void* FUN_14112b930(char* rcx)
{
    return FUN_14112b180(rcx + 184, rcx);
}
}   // namespace f4m_14112b930

// @f4 0x14112b940
namespace f4m_14112b940 {
// src: reasoned name

void* FUN_14112b2f0(void*, void*);

void* FUN_14112b940(char* rcx)
{
    return FUN_14112b2f0(rcx + 184, rcx);
}
}   // namespace f4m_14112b940

// @f4 0x14112b950
namespace f4m_14112b950 {
// src: reasoned name

void* FUN_14112b460(void*, void*);

void* FUN_14112b950(char* rcx)
{
    return FUN_14112b460(rcx + 120, rcx);
}
}   // namespace f4m_14112b950

// @f4 0x14112b960
namespace f4m_14112b960 {
void FUN_14112b180(void* apA, void* apB);

void FUN_14112b960(char* apThis)
{
	FUN_14112b180(apThis + 0x80, apThis);
}
}   // namespace f4m_14112b960

// @f4 0x14112b970
namespace f4m_14112b970 {
void FUN_14112b2f0(void* apA, void* apB);

void FUN_14112b970(char* apThis)
{
	FUN_14112b2f0(apThis + 0x80, apThis);
}
}   // namespace f4m_14112b970

// @f4 0x14112b980
namespace f4m_14112b980 {
// src: reasoned name

void* FUN_14112b460(void*, void*);

void* FUN_14112b980(char* rcx)
{
    return FUN_14112b460(rcx + 64, rcx);
}
}   // namespace f4m_14112b980

// @f4 0x14112b990
namespace f4m_14112b990 {
struct HandleValueOwner {
    uint8_t unk00[0x58];
    float value;   // 58
};

// src: reasoned layout from this function: the fourth argument (a 16-bit index at +8, 0xFFFF for none)
struct HandleValueKey {
    uint8_t unk00[8];
    uint16_t index;   // 08
};

float FUN_14111c190(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x58 value for the 0xFFFF index, else FUN_14111c190.
float FUN_14112b990(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key)
{
    if (key->index == 0xFFFF) {
        return owner->value;
    }
    return FUN_14111c190(owner, a, b, key);
}
}   // namespace f4m_14112b990

// @f4 0x14112b9b0
namespace f4m_14112b9b0 {
struct HandleValueOwner {
    uint8_t unk00[0x58];
    float value;   // 58
};

// src: reasoned layout from this function: the fourth argument (a 16-bit index at +8, 0xFFFF for none)
struct HandleValueKey {
    uint8_t unk00[8];
    uint16_t index;   // 08
};

float FUN_14111c190(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x58 value for the 0xFFFF index, else FUN_14111c190.
float FUN_14112b9b0(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key)
{
    if (key->index == 0xFFFF) {
        return owner->value;
    }
    return FUN_14111c190(owner, a, b, key);
}
}   // namespace f4m_14112b9b0

// @f4 0x14112b9d0
namespace f4m_14112b9d0 {
float FUN_1410b6b70(uint64_t, uint64_t);

uint64_t FUN_14112b9d0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const float callResult1 = FUN_1410b6b70(arg2, arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    *reinterpret_cast<float*>(arg1) = callResult1;
    return arg1;
}
}   // namespace f4m_14112b9d0

// @f4 0x14112ba00
namespace f4m_14112ba00 {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>>::CloneRequest  // src: PDB 1.10.155

// Pathing request object: refcounted, CopyTo at vtable slot 2, deleter at slot 0. // src: PDB 1.10.155
struct CombatPathingRequestGeneric
{
    void** __vftable;           // +0x00
    volatile long m_uiRefCount; // +0x08
};

// Holder whose first member is the BSTSmartPointer to the request. // src: PDB 1.10.155
struct CombatPathRequestHolder
{
    CombatPathingRequestGeneric* pPtr; // +0x00 spRequest.pPtr
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" {
void FUN_141b0f450(void* cbuffer, unsigned int* uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate // src: PDB 1.10.155
CombatPathingRequestGeneric* FUN_141123e10(CombatPathingRequestGeneric* mem); // CombatPathingRequestGeneric<> ctor // src: PDB 1.10.155
}

// BSTSmartPointer assign: attach the new pointer, release the old one. // src: CommonLibF4
static void AssignSlot(CombatPathingRequestGeneric** slot, CombatPathingRequestGeneric* copy)
{
    CombatPathingRequestGeneric* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                ((void(__fastcall*)(CombatPathingRequestGeneric*, int))oldPtr->__vftable[0])(oldPtr, 1);
        }
    }
}

CombatPathingRequestGeneric* FUN_14112ba00(CombatPathRequestHolder* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1F0u, nullptr, false);
    CombatPathingRequestGeneric* copy;
    if (mem != nullptr)
        copy = FUN_141123e10((CombatPathingRequestGeneric*)mem);
    else
        copy = nullptr;

    ((void(__fastcall*)(CombatPathingRequestGeneric*, CombatPathingRequestGeneric*))self->pPtr->__vftable[2])(self->pPtr, copy);
    AssignSlot(&self->pPtr, copy);
    return self->pPtr;
}
}   // namespace f4m_14112ba00

// @f4 0x14112bac0
namespace f4m_14112bac0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_141123f60(void* mem);
}

struct _14112bac0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14112bac0_Ref* other);
    long refCount;
};

struct _14112bac0_Ptr {
    _14112bac0_Ref* ptr;
    _14112bac0_Ref* Assign(_14112bac0_Ref* rhs) {
        _14112bac0_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1f8, attaches it, and updates the pointer.
// src: reasoned name
_14112bac0_Ref* AttachNewChild_14112bac0(_14112bac0_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1f8, 0, false);
    _14112bac0_Ref* obj = mem ? (_14112bac0_Ref*)FUN_141123f60(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_14112bac0

// @f4 0x14112bb80
namespace f4m_14112bb80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern const void* DAT_142d6cb88[];

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual void Slot01();
    virtual void CopyTo(BSPathingRequest* target);

    long refCount;
};

struct FlankDistantRequest
{
    const void* const* vtable;
    uint8_t unk008[0x160];
    void* unk168;
    uint8_t unk170[0x20];
    void* unk190;
    void* unk198;
    uint32_t unk1A0;
    bool unk1A4;
};

void FUN_1411ed6e0(void* request);

template <class T>
struct NiPointer
{
    T* object;

    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

BSPathingRequest* FUN_14112bb80(NiPointer<BSPathingRequest>& request)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x1a8, 0, false);
    BSPathingRequest* created;
    if (memory)
    {
        FUN_1411ed6e0(memory);
        FlankDistantRequest* copy = static_cast<FlankDistantRequest*>(memory);
        copy->vtable = DAT_142d6cb88;
        copy->unk168 = 0;
        copy->unk190 = 0;
        copy->unk198 = 0;
        uint32_t* slot = &copy->unk1A0;
        *slot = 0x10000;
        copy->unk1A4 = false;
        created = static_cast<BSPathingRequest*>(memory);
    }
    else
    {
        created = 0;
    }
    request.object->CopyTo(created);
    request = created;
    return request.object;
}
}   // namespace f4m_14112bb80

// @f4 0x14112bca0
namespace f4m_14112bca0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14112ba00(void*);

void FUN_14112bca0(Object* apArg1)
{
    FUN_14112ba00(&apArg1->m110);
}
}   // namespace f4m_14112bca0

// @f4 0x14112bcb0
namespace f4m_14112bcb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14112bac0(void*);

void FUN_14112bcb0(Object* apArg1)
{
    FUN_14112bac0(&apArg1->m110);
}
}   // namespace f4m_14112bcb0

// @f4 0x14112bcc0
namespace f4m_14112bcc0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14112bb80(void*);

void FUN_14112bcc0(Object* apArg1)
{
    FUN_14112bb80(&apArg1->md0);
}
}   // namespace f4m_14112bcc0

// @f4 0x14112bcd0
namespace f4m_14112bcd0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14112ba00(void*);

void FUN_14112bcd0(Object* apArg1)
{
    FUN_14112ba00(&apArg1->md8);
}
}   // namespace f4m_14112bcd0

// @f4 0x14112bce0
namespace f4m_14112bce0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14112bac0(void*);

void FUN_14112bce0(Object* apArg1)
{
    FUN_14112bac0(&apArg1->md8);
}
}   // namespace f4m_14112bce0

// @f4 0x14112bcf0
namespace f4m_14112bcf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14112bb80(void*);

void FUN_14112bcf0(Object* apArg1)
{
    FUN_14112bb80(&apArg1->m98);
}
}   // namespace f4m_14112bcf0

// @f4 0x14112bd00
namespace f4m_14112bd00 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14112ba00(void*);

void FUN_14112bd00(Object* apArg1)
{
    FUN_14112ba00(&apArg1->mb8);
}
}   // namespace f4m_14112bd00

// @f4 0x14112bd10
namespace f4m_14112bd10 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14112bac0(void*);

void FUN_14112bd10(Object* apArg1)
{
    FUN_14112bac0(&apArg1->mb8);
}
}   // namespace f4m_14112bd10

// @f4 0x14112bd20
namespace f4m_14112bd20 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14112bb80(void*);

void FUN_14112bd20(Object* apArg1)
{
    FUN_14112bb80(&apArg1->m78);
}
}   // namespace f4m_14112bd20

// @f4 0x14112bd30
namespace f4m_14112bd30 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14112ba00(void*);

void FUN_14112bd30(Object* apArg1)
{
    FUN_14112ba00(&apArg1->m80);
}
}   // namespace f4m_14112bd30

// @f4 0x14112bd40
namespace f4m_14112bd40 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14112bac0(void*);

void FUN_14112bd40(Object* apArg1)
{
    FUN_14112bac0(&apArg1->m80);
}
}   // namespace f4m_14112bd40

// @f4 0x14112bd50
namespace f4m_14112bd50 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14112bb80(void*);

void FUN_14112bd50(Object* apArg1)
{
    FUN_14112bb80(&apArg1->m40);
}
}   // namespace f4m_14112bd50

// @f4 0x14112bd60
namespace f4m_14112bd60 {
// src: PC_PDB_2019 0x14112bd60 (declaration types; members are read and written at byte offsets)

void FUN_14111c840(uint8_t*, uint8_t*);
void FUN_1411edc80(uint8_t*, uint8_t*);

void FUN_14112bd60(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    FUN_1411edc80(self, a1);
    *(uint64_t*)(a1 + 0x168) = *(uint64_t*)(self + 0x168);
    *(uint64_t*)(a1 + 0x170) = *(uint64_t*)(self + 0x170);
    *(uint16_t*)(a1 + 0x178) = (uint16_t)*(uint16_t*)(self + 0x178);
    *(uint32_t*)(a1 + 0x180) = *(uint32_t*)(self + 0x180);
    *(uint32_t*)(a1 + 0x184) = *(uint32_t*)(self + 0x184);
    *(uint32_t*)(a1 + 0x188) = *(uint32_t*)(self + 0x188);
    t0 = ((uint64_t*)(a1 + 0x190))[0];
    t1 = *(uint64_t*)(self + 0x190);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(a1 + 0x190) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    FUN_14111c840((a1 + 0x198), (self + 0x198));
}
}   // namespace f4m_14112bd60

// @f4 0x14112be20
namespace f4m_14112be20 {
extern "C" void FUN_1411edc80(const void* source, void* dest);
extern "C" void FUN_141125de0(void* dest, const void* source);
extern "C" void FUN_14111c840(void* dest, const void* source);

// The subobject at 0x168 (0x168..0x1a0).  src: reasoned name
struct Child168
{
    uint8_t m_auBytes[0x38];
};

// The subobject at 0x1a0.  src: reasoned name
struct Child1a0
{
    uint8_t m_auBytes[1];
};

// The copied object: engine state up to 0x168 and two child subobjects.
// src: reasoned name
struct CopiedObject
{
    uint8_t m_auBase[0x168];
    Child168 m_kField168;  // 0x168
    Child1a0 m_kField1a0;  // 0x1a0
};

// src: reasoned name — copies the base and both child subobjects into dest.
void CopiedObject_CopyTo(const CopiedObject* source, CopiedObject* dest)
{
    FUN_1411edc80(source, dest);
    FUN_141125de0(&dest->m_kField168, &source->m_kField168);
    FUN_14111c840(&dest->m_kField1a0, &source->m_kField1a0);
}
}   // namespace f4m_14112be20

// @f4 0x14112be70
namespace f4m_14112be70 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
};

struct Arg1
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
};

void FUN_1411edc80();

void FUN_14112be70(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	apArg1->u168 = apThis->u168;
	apArg1->u170 = apThis->u170;
	apArg1->u174 = apThis->u174;
	apArg1->u178 = apThis->u178;
	apArg1->u17c = apThis->u17c;
	apArg1->u180 = apThis->u180;
	apArg1->u184 = apThis->u184;
	apArg1->u188 = apThis->u188;
	apArg1->u190 = apThis->u190;
	apArg1->u198 = apThis->u198;
	unsigned __int64 v0 = apThis->u1a0;
	apArg1->u1a0 = v0;
}
}   // namespace f4m_14112be70

// @f4 0x14112bf20
namespace f4m_14112bf20 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141122960(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1a0, 0, false);
    if (memory) {
        return FUN_141122960(memory);
    }
    return 0;
}
}   // namespace f4m_14112bf20

// @f4 0x14112bf70
namespace f4m_14112bf70 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141122b30(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1a8, 0, false);
    if (memory) {
        return FUN_141122b30(memory);
    }
    return 0;
}
}   // namespace f4m_14112bf70

// @f4 0x14112bfc0
namespace f4m_14112bfc0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141122d30(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x138, 0, false);
    if (memory) {
        return FUN_141122d30(memory);
    }
    return 0;
}
}   // namespace f4m_14112bfc0
