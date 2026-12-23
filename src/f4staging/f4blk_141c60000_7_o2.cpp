// src/f4staging/f4blk_141c60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c67000
namespace f4m_141c67000 {
// src: reasoned name (forwards an event to the graph manager held by the object).

extern "C" void FUN_141b94ce0(void* self, void* arg);

struct GraphManager
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Slot0c();
    virtual void Slot0d();
    virtual void Slot0e();
    virtual void Slot0f();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1a();
    virtual void Slot1b();
    virtual void Slot1c();
    virtual void Slot1d();
    virtual void Slot1e();
    virtual void Slot1f();
    virtual void SendEvent(void* arg);  // 0x100
};

struct GraphHolder
{
    uint8_t m_auPad00[0xb0];
    GraphManager* m_pManager;  // 0xb0
};

void FUN_141c67000(GraphHolder* self, void* arg)
{
    FUN_141b94ce0(self, arg);
    self->m_pManager->SendEvent(arg);
}
}   // namespace f4m_141c67000

// @f4 0x141c67040
namespace f4m_141c67040 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	volatile unsigned __int64 ub0;
	volatile unsigned char ub8;
	char padb9[0x3];
	volatile unsigned int ubc;
	void** pVtablec0;
	volatile unsigned __int64 uc8;
	volatile unsigned int ud0;
	volatile unsigned int ud4;
};
void FUN_141c645a0(Object* apThis);
extern void* DAT_142e27c68[];
extern void* DAT_142e27c58[];

Object* FUN_141c67040(Object* apThis)
{
	FUN_141c645a0(apThis);
	apThis->pVtable = DAT_142e27c68;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->ubc = 0;
	apThis->ud0 = 0;
	apThis->pVtablec0 = DAT_142e27c58;
	apThis->ud4 = 0x10000;
	apThis->uc8 = 0;
	return apThis;
}
}   // namespace f4m_141c67040

// @f4 0x141c670b0
namespace f4m_141c670b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c66710();

void FUN_141c670b0(void)
{
    FUN_141c66710();
    return;
}
}   // namespace f4m_141c670b0

// @f4 0x141c670c0
namespace f4m_141c670c0 {
// NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (Gamebryo array of 8-byte NiTObjectArray<NiPointer<NiAVObject>>* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiTObjectArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (src: RTTI)
extern const void* const DAT_142e27c48[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>>(maxSize, growBy)
NiTArray_NiTObjectArray_NiPointer_NiAVObject* ConstructNiTArray_NiTObjectArray_NiPointer_NiAVObject(NiTArray_NiTObjectArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e27c48;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c670c0

// @f4 0x141c67110
namespace f4m_141c67110 {
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*>, a NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>>*>> base and of NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*> (src: RTTI)
extern const void* const DAT_142e27c48[];
extern const void* const DAT_142e27c58[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject* ConstructNiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject(NiTPrimitiveArray_NiTObjectArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e27c48;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e27c58;
    return array;
}
}   // namespace f4m_141c67110

// @f4 0x141c671b0
namespace f4m_141c671b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e27c48;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c671b0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e27c48;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c671b0

// @f4 0x141c67220
namespace f4m_141c67220 {
// NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>> *>::`scalar deleting destructor',
// virtual slot 0 of the array vtable // src: PDB 1.10.155 (NiMeshPSysData.obj)

extern const unsigned char DAT_142e27c48[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// _NiFree // src: PDB 1.10.155
void FUN_141b3d920(void* pMem);
// MemoryManager::UpdateInitState // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* cbuffer, unsigned int* uiinitFence);
// MemoryManager::Deallocate // src: PDB 1.10.155
void FUN_141b0f2e0(unsigned char* cbuffer, void* pMem, int a3);

// NiTObjectArray<NiPointer<NiAVObject>>: one block of the mesh particle-system pool // src: PDB 1.10.155
class NiTObjectArray_NiPointerNiAVObject;

// NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<...>>: base of the primitive
// array, holding the data pointer the elements live in // src: PDB 1.10.155
struct NiTPrimitiveArray_NiAVObjectArrayPtrs {
    const unsigned char* __vftable;
    NiTObjectArray_NiPointerNiAVObject** m_pBase;
};

void* FUN_141c67220(NiTPrimitiveArray_NiAVObjectArrayPtrs* pThis, unsigned int a2)
{
    pThis->__vftable = DAT_142e27c48;
    FUN_141b3d920(pThis->m_pBase);
    if ((a2 & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pThis, 0);
    }
    return pThis;
}
}   // namespace f4m_141c67220

// @f4 0x141c67290
namespace f4m_141c67290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c66a60(void*, int);

void* FUN_141c67290(void* apArg1, int apArg2)
{
    FUN_141c66a60(apArg1, apArg2);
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
}   // namespace f4m_141c67290

// @f4 0x141c67380
namespace f4m_141c67380 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bf40;

class NiMeshPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMeshPSysData::GetRTTI() const
{
    return &DAT_145c0bf40;
}
}   // namespace f4m_141c67380

// @f4 0x141c67390
namespace f4m_141c67390 {
// The object pool.  src: reasoned name
struct ObjectPool
{
    unsigned char pad000[8];
    void** base;              // +0x08
    unsigned char pad010[2];
    unsigned short count;     // +0x12
    unsigned short highWater; // +0x14
};

// Pops the last object from the pool.
void* FUN_141c67390(ObjectPool* self)
{
    unsigned short n = self->count;
    if (n == 0)
        return 0;

    unsigned short m = n - 1;
    size_t index = m;
    self->count = (unsigned short)index;

    void* p = self->base[index];
    self->base[index] = 0;

    if (p)
        self->highWater += 0xffff;

    return p;
}
}   // namespace f4m_141c67390

// @f4 0x141c673d0
namespace f4m_141c673d0 {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void FUN_141c673d0(SlotArray* array, unsigned int index, void** value)
{
    if (index >= array->size) {
        array->size = (unsigned short)(index + 1);
        if (*value) {
            ++array->occupied;
        }
    } else if (*value) {
        if (!array->slots[index]) {
            ++array->occupied;
        }
    } else if (array->slots[index]) {
        --array->occupied;
    }
    array->slots[index] = *value;
}
}   // namespace f4m_141c673d0

// @f4 0x141c67440
namespace f4m_141c67440 {
struct Obj {
    char m_pad[0xb8];
    unsigned char m_value;
};

void FUN_141c67440(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141c67440

// @f4 0x141c67450
namespace f4m_141c67450 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_141c67450(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_141c67450

// @f4 0x141c67620
namespace f4m_141c67620 {
void FUN_141ba6580();

void FUN_141c67620(void)
{
    FUN_141ba6580();
    return;
}
}   // namespace f4m_141c67620

// @f4 0x141c67630
namespace f4m_141c67630 {
void FUN_141ba6680();

void FUN_141c67630(void)
{
    FUN_141ba6680();
    return;
}
}   // namespace f4m_141c67630

// @f4 0x141c67640
namespace f4m_141c67640 {
void FUN_141ba66e0();

void FUN_141c67640(void)
{
    FUN_141ba66e0();
    return;
}
}   // namespace f4m_141c67640

// @f4 0x141c67650
namespace f4m_141c67650 {
void FUN_141ba6730();

void FUN_141c67650(void)
{
    FUN_141ba6730();
    return;
}
}   // namespace f4m_141c67650

// @f4 0x141c67660
namespace f4m_141c67660 {
void FUN_141ba6840();

void FUN_141c67660(void)
{
    FUN_141ba6840();
    return;
}
}   // namespace f4m_141c67660

// @f4 0x141c67720
namespace f4m_141c67720 {
#pragma pack(push, 4)
class __declspec(novtable) NiTimeController {
public:
    __forceinline NiTimeController() {
        FUN_141ba68d0();
    }
    virtual ~NiTimeController();

    void FUN_141ba68d0();

    uint8_t unk08[0x14];
};

class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr();
    virtual ~NiPSysUpdateCtlr();

    uint32_t count;
    uint32_t flags;
};
#pragma pack(pop)

NiPSysUpdateCtlr::NiPSysUpdateCtlr() : count(0), flags(0) {
}
}   // namespace f4m_141c67720

// @f4 0x141c678c0
namespace f4m_141c678c0 {
// The first two virtuals of a graph node's vtable.  src: reasoned name
struct NodeVtbl {
    void (__fastcall* destroy)(void* self, uint32_t flag);  // 0x00
    void (__fastcall* release)(void* self);                 // 0x08
};

// A reference-counted graph node, linked into a parent/child chain.
// src: reasoned name
struct Node {
    NodeVtbl* vtbl;            // 0x00
    volatile long refCount;    // 0x08
    unsigned char unknown00c[0x0c];
    Node* parent;              // 0x18
    unsigned char unknown020[0x18];
    Node* owner;               // 0x38
    Node* child;               // 0x40
};

// Sets the node's parent, keeping the reference counts straight.
// src: traced callee
extern "C" void FUN_141ba69f0(Node* self, Node* parent);
// Replaces a node's owned reference.  src: traced callee
extern "C" void FUN_141b97bf0(Node* self, Node* child);

// Re-parents the node and re-links it as the last child of the new root.
// src: reasoned name
void FUN_141c678c0(Node* self, Node* parent)
{
    FUN_141ba69f0(self, parent);

    Node* node = self->owner;
    if (node == NULL)
        return;
    node = node->parent;
    Node* next = node->child;
    while (next != NULL) {
        node = next;
        next = next->child;
    }
    if (node == self)
        return;

    Node* previous = node->child;
    if (previous != self) {
        _InterlockedIncrement(&self->refCount);
        node->child = self;
        if (previous != NULL) {
            long count = _InterlockedDecrement(&previous->refCount);
            if (count == 0)
                previous->vtbl->release(previous);
        }
    }

    FUN_141b97bf0(self->owner, self->child);
    Node* oldChild = self->child;
    if (oldChild != NULL) {
        self->child = NULL;
        if (_InterlockedDecrement(&oldChild->refCount) == 0)
            oldChild->vtbl->release(oldChild);
    }
}
}   // namespace f4m_141c678c0

// @f4 0x141c67960
namespace f4m_141c67960 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c0bd50;

bool FUN_141c67960(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c0bd50)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c67960

// @f4 0x141c679b0
namespace f4m_141c679b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c67670();

void FUN_141c679b0(void)
{
    FUN_141c67670();
    return;
}
}   // namespace f4m_141c679b0

// @f4 0x141c679d0
namespace f4m_141c679d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ba6950(void*, int);

void* FUN_141c679d0(void* apArg1, int apArg2)
{
    FUN_141ba6950(apArg1, apArg2);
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
}   // namespace f4m_141c679d0

// @f4 0x141c67a30
namespace f4m_141c67a30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bf58;

class NiPSysUpdateCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysUpdateCtlr::GetRTTI() const
{
    return &DAT_145c0bf58;
}
}   // namespace f4m_141c67a30

// @f4 0x141c67a40
namespace f4m_141c67a40 {
// NiPSysAirFieldAirFrictionCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e27fc8;  // NiPSysAirFieldAirFrictionCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c67a40
{
	explicit ContextSave_FUN_141c67a40(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysAirFieldAirFrictionCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c67a40(NiPSysAirFieldAirFrictionCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c67a40 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysAirFieldAirFrictionCtlr), 0, false);
	NiPSysAirFieldAirFrictionCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysAirFieldAirFrictionCtlr*)memory;
		clone->vtbl = &DAT_142e27fc8;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c67a40

// @f4 0x141c67b20
namespace f4m_141c67b20 {
void FUN_141c7fed0();

void FUN_141c67b20(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c67b20

// @f4 0x141c67b30
namespace f4m_141c67b30 {
void FUN_141c7ff10();

void FUN_141c67b30(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c67b30

// @f4 0x141c67b40
namespace f4m_141c67b40 {
void FUN_141c7ffc0();

void FUN_141c67b40(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c67b40

// @f4 0x141c67b50
namespace f4m_141c67b50 {
void FUN_141c7ffd0();

void FUN_141c67b50(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c67b50

// @f4 0x141c67b60
namespace f4m_141c67b60 {
void FUN_141c7ffe0();

void FUN_141c67b60(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c67b60

// @f4 0x141c67b70
namespace f4m_141c67b70 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

struct NiPSysAirFieldAirFrictionCtlr;

void FUN_141c80240(NiPSysAirFieldAirFrictionCtlr* controller) throw(); // base class constructor

// src: RTTI
struct NiPSysAirFieldAirFrictionCtlr
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysAirFieldAirFrictionCtlr() {}
    virtual void unk00();

    uint8_t unk08[0x58];
};

// Creates a controller in memory context 0x3E.
NiPSysAirFieldAirFrictionCtlr* FUN_141c67b70()
{
    MemoryContextScope scope(0x3E);
    NiPSysAirFieldAirFrictionCtlr* controller =
        static_cast<NiPSysAirFieldAirFrictionCtlr*>(FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(NiPSysAirFieldAirFrictionCtlr), 0, false));
    if (controller)
    {
        FUN_141c80240(controller);
        controller->NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr();
        return controller;
    }
    return NULL;
}
}   // namespace f4m_141c67b70

// @f4 0x141c67c20
namespace f4m_141c67c20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e27fc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c67c20();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c67c20()
{
    FUN_141c801f0(this);
    vftable = DAT_142e27fc8;
    return this;
}
}   // namespace f4m_141c67c20

// @f4 0x141c67c50
namespace f4m_141c67c50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e27fc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c67c50();
};
// Base class constructor.
void FUN_141c80240(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c67c50()
{
    FUN_141c80240(this);
    vftable = DAT_142e27fc8;
    return this;
}
}   // namespace f4m_141c67c50

// @f4 0x141c67c80
namespace f4m_141c67c80 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct PSysCtlrRTTI {
    const char* name;
    const PSysCtlrRTTI* base;
};

// src: modding community (Gamebryo NiPSysModifier: GetRTTI is vtable slot 2, its name at +0x10)
class PSysCtlrModifier {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const PSysCtlrRTTI* GetRTTI();  // slot 2

    void* unk08;
    const char* name;  // 10 (a pooled string: equal names share one pointer)
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct PSysCtlrModifierNode {
    PSysCtlrModifierNode* next;      // 00
    PSysCtlrModifierNode* previous;  // 08
    PSysCtlrModifier* element;       // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline PSysCtlrModifier* const& GetNext(PSysCtlrModifierNode*& position)
{
    PSysCtlrModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
struct PSysCtlrSystem {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    PSysCtlrModifierNode* modifiers;  // 170
};

// src: modding community (Gamebryo NiParticleSystem::GetModifierByName, inlined)
inline PSysCtlrModifier* GetModifierByName(PSysCtlrSystem* system, const char* const& name)
{
    PSysCtlrModifierNode* position = system->modifiers;
    while (position) {
        PSysCtlrModifier* modifier = GetNext(position);
        if (modifier && modifier->name == name) {
            return modifier;
        }
    }
    return 0;
}

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const PSysCtlrRTTI* rtti, PSysCtlrModifier* object)
{
    if (!object) {
        return false;
    }
    for (const PSysCtlrRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

extern PSysCtlrRTTI DAT_145c0bfa0;  // NiPSysAirFieldModifier::ms_RTTI

// src: RTTI (.?AVNiPSysAirFieldAirFrictionCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysAirFieldAirFrictionCtlrView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    const char* modifierName;  // 50
};

bool FUN_141c64c50(NiPSysAirFieldAirFrictionCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysAirFieldAirFrictionCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysAirFieldModifier.
bool InterpTargetIsCorrectType(NiPSysAirFieldAirFrictionCtlrView* controller, PSysCtlrSystem* target)
{
    if (!FUN_141c64c50(controller, target)) {
        return false;
    }
    PSysCtlrModifier* modifier = GetModifierByName(target, controller->modifierName);
    if (!modifier) {
        return false;
    }
    return IsKindOf(&DAT_145c0bfa0, modifier);
}
}   // namespace f4m_141c67c80

// @f4 0x141c67d20
namespace f4m_141c67d20 {
// The air friction of the controlled air field.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysFieldModifier); the field as the NIF format names it (src: nif.xml (NifTools), Max Distance), with
// its square after it (our own words).
class NiPSysFieldModifier : public NiPSysModifier
{
public:
    unsigned char unknown030[0x14];
    float maxDistance;          // 044
    float maxDistanceSquared;   // 048
};

// src: RTTI (NiPSysAirFieldModifier); the fields as the NIF format names them (src: nif.xml (NifTools), Air Friction,
// Inherit Velocity, Spread).
class NiPSysAirFieldModifier : public NiPSysFieldModifier
{
public:
    unsigned char unknown050[0x28];
    float airFriction;       // 078
    float inheritVelocity;   // 07C
    unsigned char unknown080[0x4];
    float spread;            // 084
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysAirFieldAirFrictionCtlr; base NiPSysModifierFloatCtlr)
class NiPSysAirFieldAirFrictionCtlr : public NiPSysModifierCtlr
{
public:
    void FUN_141c67d20(float& value) const;
};

void NiPSysAirFieldAirFrictionCtlr::FUN_141c67d20(float& value) const
{
    value = static_cast<NiPSysAirFieldModifier*>(modifier)->airFriction;
}
}   // namespace f4m_141c67d20

// @f4 0x141c67d60
namespace f4m_141c67d60 {
void FUN_141c67b70();

void FUN_141c67d60(void)
{
    FUN_141c67b70();
    return;
}
}   // namespace f4m_141c67d60

// @f4 0x141c67d70
namespace f4m_141c67d70 {
void FUN_141c64950();

void FUN_141c67d70(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c67d70

// @f4 0x141c67d80
namespace f4m_141c67d80 {
void FUN_141c64950();

void FUN_141c67d80(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c67d80

// @f4 0x141c67d90
namespace f4m_141c67d90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c67d90(void* apArg1, int apArg2)
{
    FUN_141c64950(apArg1, apArg2);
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
}   // namespace f4m_141c67d90

// @f4 0x141c67e00
namespace f4m_141c67e00 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bf70;

class NiPSysAirFieldAirFrictionCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldAirFrictionCtlr::GetRTTI() const
{
    return &DAT_145c0bf70;
}
}   // namespace f4m_141c67e00

// @f4 0x141c67e40
namespace f4m_141c67e40 {
// NiPSysAirFieldInheritVelocityCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e28208;  // NiPSysAirFieldInheritVelocityCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c67e40
{
	explicit ContextSave_FUN_141c67e40(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysAirFieldInheritVelocityCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c67e40(NiPSysAirFieldInheritVelocityCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c67e40 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysAirFieldInheritVelocityCtlr), 0, false);
	NiPSysAirFieldInheritVelocityCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysAirFieldInheritVelocityCtlr*)memory;
		clone->vtbl = &DAT_142e28208;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c67e40

// @f4 0x141c67f20
namespace f4m_141c67f20 {
void FUN_141c7fed0();

void FUN_141c67f20(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c67f20

// @f4 0x141c67f30
namespace f4m_141c67f30 {
void FUN_141c7ff10();

void FUN_141c67f30(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c67f30

// @f4 0x141c67f40
namespace f4m_141c67f40 {
void FUN_141c7ffc0();

void FUN_141c67f40(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c67f40

// @f4 0x141c67f50
namespace f4m_141c67f50 {
void FUN_141c7ffd0();

void FUN_141c67f50(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c67f50

// @f4 0x141c67f60
namespace f4m_141c67f60 {
void FUN_141c7ffe0();

void FUN_141c67f60(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c67f60
