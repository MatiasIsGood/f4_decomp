// src/f4staging/f4blk_140ae0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140aec010
namespace f4m_140aec010 {
struct RefBase_140aec010 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140aec010 {
    RefBase_140aec010* obj;
};
struct Elem16_140aec010 {
    RefBase_140aec010* obj;
    uint64_t unk08;
};

struct ScrapArr_140aec010 {
    Elem8_140aec010* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140aec010(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140aec010::FUN_140aec010(bool freeMem) {
    Elem8_140aec010* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_140aec010

// @f4 0x140aec090
namespace f4m_140aec090 {
// Does nothing (an empty override or callback).
void FUN_140aec090()
{
}
}   // namespace f4m_140aec090

// @f4 0x140aec0a0
namespace f4m_140aec0a0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void DecRefCount() throw() {
        if (!_InterlockedDecrement(&refCount))
            DeleteThis();
    }
};

class NiAVObject : public NiRefObject {};
class NiLight : public NiAVObject {};

template<class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
};

namespace Interface3D {
class Renderer {
public:
    struct LightParams {
        int type;
        float spotFOV;
        NiPoint3 lookAtPos;
        NiPointer<NiAVObject> lookAtObject;
        NiPointer<NiLight> light;
    };
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140aec0a0
void BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef Interface3D::Renderer::LightParams Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140aec0a0

// @f4 0x140aec120
namespace f4m_140aec120 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void FUN_140aec120(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140aec120

// @f4 0x140aec1f0
namespace f4m_140aec1f0 {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Interface3D_RendererPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(Interface3D_Renderer*));
}
}   // namespace f4m_140aec1f0

// @f4 0x140aec350
namespace f4m_140aec350 {
void FUN_140aec350(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140aec350

// @f4 0x140aec4b0
namespace f4m_140aec4b0 {
// A texture: the GPU resource first, its address mode byte at +0x3c.  src: reasoned name
struct Texture {
    void* resource;
    char unknown008[0x34];
    uint8_t addressMode;
};

// The renderer's cached pipeline state.  src: reasoned name
struct RendererState {
    char unknown000[0x14];
    uint32_t dirtyTextures;
    uint32_t dirtyAddressModes;
    char unknown01c[0x3c4];
    void* textures[16];
    uint32_t addressModes[16];
};

// src: reasoned name
struct RendererContext {
    char unknown000[0x1b70];
    RendererState state;
};

// The thread's renderer context, else the shared one.  src: reasoned name
extern __declspec(thread) RendererContext* DAT_146a8cb20;
extern RendererContext* DAT_1461ddc68;

// src: reasoned name
struct Renderer {
    void FUN_140aec4b0(uint32_t slot, Texture* texture);
};

// Binds a texture to a pixel-shader slot, marking the slot dirty when the resource or address mode changes.
void Renderer::FUN_140aec4b0(uint32_t slot, Texture* texture)
{
    void* resource = texture ? texture->resource : nullptr;
    RendererContext* context = DAT_146a8cb20;
    RendererState* state = context ? &context->state : &DAT_1461ddc68->state;
    if (state->textures[slot] != resource) {
        state->textures[slot] = resource;
        uint32_t bit = 1 << slot;
        state->dirtyTextures |= bit;
        if (texture) {
            uint32_t mode = texture->addressMode;
            if (state->addressModes[slot] != mode) {
                state->addressModes[slot] = mode;
                state->dirtyAddressModes |= bit;
            }
        }
    }
}
}   // namespace f4m_140aec4b0

// @f4 0x140aec530
namespace f4m_140aec530 {
struct Object_140aec530
{
    void FUN_140aec530(uint32_t bit);

    uint8_t  unk00[0x18];
    uint32_t flags; // 0x18
};

// Sets the flag bit.
void Object_140aec530::FUN_140aec530(uint32_t bit)
{
    flags |= 1 << bit;
}
}   // namespace f4m_140aec530

// @f4 0x140aec550
namespace f4m_140aec550 {
// src: reasoned name. An object with a void* field at +0x108.
struct FieldHolder_ptr_108 {
    char unk00[0x108];
    void* field;  // 108
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_140aec550(FieldHolder_ptr_108* holder, void* value)
{
    holder->field = value;
}
}   // namespace f4m_140aec550

// @f4 0x140aec560
namespace f4m_140aec560 {
// src: REASONED copies the observed fields in order.
void CopyDword0To184And4To188And8To18CAndCTo190(uint32_t* dest, const uint32_t* src) {
    dest[97] = src[0];
    dest[98] = src[1];
    dest[99] = src[2];
    dest[100] = src[3];
}
}   // namespace f4m_140aec560

// @f4 0x140aec590
namespace f4m_140aec590 {
struct Localm48;
class Object;

struct Localm48
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
};

class Object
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
	virtual void V12(void*);
};



void FUN_140aec590(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4, unsigned int auiArg5, unsigned int auiArg6, unsigned int auiArg7)
{
	Localm48 kLocalm48;
	kLocalm48.u0 = (unsigned int)auiArg1;
	kLocalm48.uc = (unsigned int)auiArg4;
	kLocalm48.u4 = (unsigned int)auiArg2;
	kLocalm48.u10 = (unsigned int)auiArg5;
	kLocalm48.u8 = (unsigned int)auiArg3;
	kLocalm48.u14 = (unsigned int)auiArg6;
	kLocalm48.u30 = 0x3f800000;
	kLocalm48.u28 = (unsigned int)auiArg7;
	kLocalm48.u2c = 0x3f800000;
	kLocalm48.u20 = 0;
	kLocalm48.u18 = 0;
	apThis->V12(&kLocalm48);
}
}   // namespace f4m_140aec590

// @f4 0x140aec790
namespace f4m_140aec790 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aec790(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aec790

// @f4 0x140aec7e0
namespace f4m_140aec7e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140aec7e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140aec7e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140aec7e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140aec7e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140aec7e0(void* context, Entry140aec7e0** item)
{
    EntryManager140aec7e0* manager = DAT_1458cd0a0;
    Entry140aec7e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140aec7e0

// @f4 0x140aec830
namespace f4m_140aec830 {
// addr: 0x140aec830

namespace BSContainer {
enum ForEachResult_140aec830 {
    Stop = 0,
    Continue = 1,
};
}

class BGSInventoryItem_140aec830 {
public:
    class Stack_140aec830 {
    public:
        virtual ~Stack_140aec830();

        uint32_t uiRefCount;
        Stack_140aec830* pNextStack;
        void* pExtra;
        int32_t iCount;
    };

    template <class F>
    BSContainer::ForEachResult_140aec830 ForEachStack(const F& arFunctor) const {
        BSContainer::ForEachResult_140aec830 eResult = BSContainer::Continue;
        Stack_140aec830* pStack = pStackData;
        do {
            if (!pStack) {
                break;
            }
            eResult = arFunctor(pStack);
            pStack = pStack->pNextStack;
        } while (eResult == BSContainer::Continue);
        return eResult;
    }

    void* pObject;
    Stack_140aec830* pStackData;
};

struct BGSInventoryInterface_140aec830;

// BGSInventoryInterface::RequestInventoryItem
const BGSInventoryItem_140aec830* FUN_1401a3650(const BGSInventoryInterface_140aec830* apThis, const uint32_t& auiHandleID);

// The BGSInventoryInterface singleton instance.
extern BGSInventoryInterface_140aec830* DAT_1458d4980;

namespace InventoryInterface {
struct Handle_140aec830 {
    uint32_t id;
};
}

// The heap block of a BSTSmallArray, or its in-place buffer when the top bit of the capacity word is set.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator_140aec830 {
public:
    const void* GetData() const {
        if (uiCapacityFlags & 0x80000000) {
            return LocalBuffer;
        }
        return pHeapBuffer;
    }

    uint32_t uiCapacityFlags;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, uint32_t N>
class BSTSmallArray_140aec830 : public BSTSmallArrayHeapAllocator_140aec830<sizeof(T) * N>, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->GetData())[auiIndex]; }
};

template <class F>
struct EntryStackLambda_140aec830;

class InventoryUserUIInterfaceEntry_140aec830 {
public:
    unsigned int FUN_140aec830() const;

    // InventoryUserUIInterfaceEntry::ForEachStack: calls the functor for each stack of the item the entry lists
    template <class F>
    void ForEachStack(F& afunctor) const {
        const BGSInventoryItem_140aec830* pItem = FUN_1401a3650(DAT_1458d4980, hInvHandle.id);
        if (pItem) {
            uint32_t uiourStackID = 0;
            uint32_t uiitemStackID = 0;
            EntryStackLambda_140aec830<F> lambda = { *this, uiourStackID, uiitemStackID, afunctor };
            pItem->ForEachStack(lambda);
        }
    }

    InventoryInterface::Handle_140aec830 hInvHandle;
    BSTSmallArray_140aec830<unsigned short, 4> usStackIndexA;
};

// Captures of the stack walking lambda, all by reference.
template <class F>
struct EntryStackLambda_140aec830 {
    BSContainer::ForEachResult_140aec830 operator()(const BGSInventoryItem_140aec830::Stack_140aec830* apStack) const {
        BSContainer::ForEachResult_140aec830 eResult = BSContainer::Continue;
        if (entry.usStackIndexA[uiourStackID] == uiitemStackID) {
            eResult = functor(apStack);
            ++uiourStackID;
            if (eResult == BSContainer::Continue && uiourStackID == entry.usStackIndexA.size) {
                eResult = BSContainer::Stop;
            }
        }
        ++uiitemStackID;
        return eResult;
    }

    const InventoryUserUIInterfaceEntry_140aec830& entry;
    uint32_t& uiourStackID;
    uint32_t& uiitemStackID;
    F& functor;
};

// Captures of the count lambda, by reference.
struct EntryCountLambda_140aec830 {
    BSContainer::ForEachResult_140aec830 operator()(const BGSInventoryItem_140aec830::Stack_140aec830* apStack) const {
        uicount += apStack->iCount;
        return BSContainer::Continue;
    }

    unsigned int& uicount;
};

// src: public symbol name, PC_PDB_2019 0x140aec830 (InventoryUserUIInterfaceEntry::GetEntryCount)
unsigned int InventoryUserUIInterfaceEntry_140aec830::FUN_140aec830() const {
    unsigned int uicount = 0;
    EntryCountLambda_140aec830 functor = { uicount };
    ForEachStack(functor);
    return uicount;
}
}   // namespace f4m_140aec830

// @f4 0x140aec8e0
namespace f4m_140aec8e0 {
struct LookupHost;
struct VisitTarget;

struct InnerCapture {
    void** source;
    bool* found;
    int* count;
};

struct OuterCapture {
    void* owner;
    int* first;
    int* second;
    InnerCapture* inner;
};

extern LookupHost* DAT_1458d4980;
VisitTarget* FUN_1401a3650(LookupHost* host, void* key);
void FUN_140af6790(VisitTarget* target, OuterCapture* capture);

bool FUN_140aec8e0(void* owner, void** source, int count)
{
    bool found = false;
    if (*source != 0) {
        InnerCapture inner = { source, &found, &count };
        VisitTarget* target = FUN_1401a3650(DAT_1458d4980, owner);
        if (target) {
            int first = 0;
            int second = 0;
            OuterCapture capture = { owner, &first, &second, &inner };
            FUN_140af6790(target, &capture);
        }
        return found;
    }
    return false;
}
}   // namespace f4m_140aec8e0

// @f4 0x140aecaf0
namespace f4m_140aecaf0 {
struct Item_140aecaf0 {
    uint64_t unk00;
    uint32_t flags;
    uint32_t unk0c;
    uint64_t data;
};

struct Object_140aecaf0 {
    uint16_t length;
};

extern void* DAT_1458d4980;

void* FUN_1401a3650(void* manager, void* item);
void* FUN_1401a7c70(void* table, uint16_t key);
void* FUN_140c0b610(void* object, void* result);

void* FUN_140aecaf0(Item_140aecaf0* item)
{
    void* table = FUN_1401a3650(DAT_1458d4980, item);
    if (table)
    {
        Object_140aecaf0* key = (Object_140aecaf0*)((item->flags & 0x80000000) ? (char*)item + 0x10 : (char*)item->data);
        void* result = FUN_1401a7c70(table, key->length);
        if (result)
            return FUN_140c0b610(table, result);
    }
    return 0;
}
}   // namespace f4m_140aecaf0

// @f4 0x140aecb60
namespace f4m_140aecb60 {
// The global handler object.  src: reasoned name
extern "C" void* DAT_1458d4980;

// The handler.  src: traced callee
extern "C" bool FUN_1401a39c0(void* a1, void* a2, uint16_t a3);

// The owner with a small-array flag and base.  src: reasoned name
struct SmallArrayOwner {
    uint8_t m_pad000[8];
    uint32_t m_uFlags8;    // +0x08
    uint8_t m_inline10[1]; // +0x10
};

// Invokes the handler on the first word.  src: reasoned name
bool FUN_140aecb60(SmallArrayOwner* self)
{
    bool result = false;

    void* p = (self->m_uFlags8 & 0x80000000)
                  ? (void*)((char*)self + 0x10)
                  : *(void**)((char*)self + 0x10);
    uint16_t v = *(uint16_t*)p;

    if (FUN_1401a39c0(DAT_1458d4980, self, v))
        result = true;

    return result;
}
}   // namespace f4m_140aecb60

// @f4 0x140aecbb0
namespace f4m_140aecbb0 {
// Finds the inventory item for the entry in the global inventory list (DAT_1458d4980), picks the stack named by the
// entry's first id, and hands it with DAT_1459d7430 to the item object's handler interface (slot 1). Real name
// unknown.

struct InventoryList140aecbb0;
struct Stack140aecbb0;
struct Owner1459d7430;
extern InventoryList140aecbb0* DAT_1458d4980;
extern Owner1459d7430* DAT_1459d7430;

struct ItemObject140aecbb0;

struct InventoryItem140aecbb0
{
    ItemObject140aecbb0* object;   // 00
};

class StackHandler140aecbb0
{
public:
    virtual void Unk00();
    virtual bool HandleStack(Owner1459d7430* owner, Stack140aecbb0* stack);
};

struct HandlerHolder140aecbb0
{
    void* unk00;
    StackHandler140aecbb0 handler;   // 08
};

struct Entry140aecbb0
{
    const uint16_t* GetIDs() const { return (flags & 0x80000000) ? (const uint16_t*)&inlineData : heapData; }

    void* unk00;               // 00
    uint32_t flags;            // 08
    union {
        uint16_t* heapData;    // 10
        char inlineData[8];    // 10
    };
};

InventoryItem140aecbb0* FUN_1401a3650(InventoryList140aecbb0* list, Entry140aecbb0* entry);
Stack140aecbb0* FUN_1401a61f0(InventoryItem140aecbb0* item, uint16_t stackID);
HandlerHolder140aecbb0* FUN_1401414d0(ItemObject140aecbb0* object);

bool FUN_140aecbb0(Entry140aecbb0* entry)
{
    InventoryItem140aecbb0* item = FUN_1401a3650(DAT_1458d4980, entry);
    if (item) {
        Stack140aecbb0* stack = FUN_1401a61f0(item, entry->GetIDs()[0]);
        HandlerHolder140aecbb0* holder = FUN_1401414d0(item->object);
        if (holder)
            return holder->handler.HandleStack(DAT_1459d7430, stack);
    }
    return false;
}
}   // namespace f4m_140aecbb0

// @f4 0x140aecd80
namespace f4m_140aecd80 {
struct Localm38;
struct Localm28;
struct Local8;
struct Local18;

struct Localm38
{
	unsigned __int64 u0;
	void* p8;
};

struct Localm28
{
	unsigned __int64 u0;
	void* p8;
	void* p10;
	void* p18;
};

struct Local8
{
	unsigned int u0;
};

struct Local18
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d4980;
unsigned __int64 FUN_1401a3650(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_140af66d0(unsigned __int64, void*);

void FUN_140aecd80(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	Localm38 kLocalm38;
	Localm28 kLocalm28;
	Local8 kLocal8;
	Local18 kLocal18;
	kLocalm38.u0 = auiArg0;
	unsigned __int64 v0 = DAT_1458d4980;
	kLocalm38.p8 = &auiArg1;
	unsigned __int64 r0 = FUN_1401a3650(v0, auiArg0);
	unsigned __int64 v1;
	v1 = r0;
	if (r0)
	{
	kLocalm28.u0 = auiArg0;
	kLocal8.u0 = 0;
	kLocal18.u0 = 0;
	kLocalm28.p8 = &kLocal8;
	kLocalm28.p10 = &kLocal18;
	kLocalm28.p18 = &kLocalm38;
	unsigned __int64 r1 = FUN_140af66d0(r0, &kLocalm28);
	v1 = r1;
	}
}
}   // namespace f4m_140aecd80

// @f4 0x140aece00
namespace f4m_140aece00 {
extern "C" {
    void FUN_141b426a0();
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* FUN_140aece00(TargetObject* self) {
    FUN_141b426a0();

    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    return self;
}
}   // namespace f4m_140aece00

// @f4 0x140aece30
namespace f4m_140aece30 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

void FUN_141b42770();

Object* FUN_140aece30(Object* apThis, Arg1* apArg1)
{
	FUN_141b42770();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u17 = (unsigned char)apArg1->u17;
	return apThis;
}
}   // namespace f4m_140aece30

// @f4 0x140aece90
namespace f4m_140aece90 {
extern "C" {
    void FUN_141b42740();
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* FUN_140aece90(TargetObject* self) {
    FUN_141b42740();

    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    return self;
}
}   // namespace f4m_140aece90

// @f4 0x140aecec0
namespace f4m_140aecec0 {
// The engine's case-sensitive shared string.  src: PC_PDB_2019 (class name)
// BSFixedStringCS::operator<< (src: PC_PDB_2019), under the name the shared symbol map binds.  src: modding
// community (Buffout 4 PDB)
void** AssignStringHandle(void** appHandle, const char* apString);
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedStringCS();
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pHandle, apString);
        return *this;
    }
    void* pHandle;
};

// A handle to a reference.  src: PC_PDB_2019 (class names)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    unsigned int iHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;

class TESForm;
class TESObject;
class TESBoundObject;
class BGSKeyword;
class ExtraDataList;
// The keywords of a form.  src: PC_PDB_2019 (class name)
class BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};
// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        // src: PC_PDB_2019 (bound name)
        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apKeywordForm) const;
        uint8_t pad00[0x18];
        ExtraDataList* pExtra;        // +18
    };
    // src: PC_PDB_2019 (bound names)
    const Stack* GetStackAt(unsigned int auiIndex) const;
    const char* GetDisplayFullName(unsigned int auiStackIndex) const;

    TESBoundObject* pObject;          // +00
};
// The objects of a base form.  src: PC_PDB_2019 (class name)
class TESContainer {
public:
    // src: PC_PDB_2019 (bound name)
    static bool IsGold(const TESObject* apObject);
};
// How an item is equipped.  src: PC_PDB_2019 (enum name)
enum EQUIP_TYPE {
};
// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound names)
    unsigned int GetEntryCount() const;
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR>& ahOwner, bool abCheckHands) const;
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound names)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
    bool IsFavorite(const unsigned int& handle, unsigned int auiStackIndex);
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;
// The favorites.  src: PC_PDB_2019 (class name)
class FavoritesManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject* apObject) const;
};
extern FavoritesManager* DAT_145a5fc90;
// The keyword of items the comparison skips.  src: reasoned
extern BGSKeyword* DAT_1459dc600;
// The name shown for one cap.  src: reasoned
extern const char* DAT_143731078;
// ExtraDataList::GetLegendaryMod (src: PC_PDB_2019), under the name the shared symbol map binds.  src: modding
// community (Buffout 4 PDB)
void* FindEntryInType35Collection(void* apExtra);
// The Pip-Boy's inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace PipboyInventoryUtils {
    // src: PC_PDB_2019 (bound name)
    int GetFilterFlag(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
}
// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound name)
    bool GetIsBetterThanEquipped(const InventoryUserUIInterfaceEntry& arEntry);
}

// What a menu shows of an inventory entry.  src: PC_PDB_2019 (class, field names and types)
class InventoryItemDisplayData {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryItemDisplayData(BSPointerHandle<TESObjectREFR> ahOwner, const InventoryUserUIInterfaceEntry& arEntry);

    BSFixedStringCS ItemName;              // +00
    unsigned int ItemCount;                // +08
    unsigned int EquipState;               // +0C
    unsigned int FilterFlag;               // +10
    bool IsLegendary;                      // +14
    bool IsFavorite;                       // +15
    bool IsTaggedForSearch;                // +16
    bool IsBetterThanEquippedItem;         // +17
};

// Fills in the name, count, equip state, filter flag and the four marks of an inventory entry.
// src: PC_PDB_2019 0x140aecec0
InventoryItemDisplayData::InventoryItemDisplayData(BSPointerHandle<TESObjectREFR> ahOwner,
    const InventoryUserUIInterfaceEntry& arEntry) : ItemCount(0), EquipState(0), FilterFlag(0),
    IsLegendary(false), IsFavorite(false), IsTaggedForSearch(false), IsBetterThanEquippedItem(false)
{
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(arEntry.handle);
    if (pItem) {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(arEntry.GetFirstStack());
        ItemName = (TESContainer::IsGold(reinterpret_cast<const TESObject*>(pItem->pObject)) && arEntry.GetEntryCount() == 1)
            ? DAT_143731078 : pItem->GetDisplayFullName(arEntry.GetFirstStack());
        ItemCount = arEntry.GetEntryCount();
        EquipState = arEntry.GetEquipState(ahOwner, true);
        unsigned int uiFlag = 0;
        const BGSInventoryItem* pFilterItem = DAT_1458d4980->RequestInventoryItem(arEntry.handle);
        if (pFilterItem) {
            const BGSInventoryItem::Stack* pFilterStack = pFilterItem->GetStackAt(arEntry.GetFirstStack());
            if (pFilterStack)
                uiFlag = PipboyInventoryUtils::GetFilterFlag(pFilterItem, pFilterStack);
        }
        FilterFlag = uiFlag;
        bool bFav = false;
        if (DAT_1458d4980->IsFavorite(arEntry.handle, arEntry.GetFirstStack()))
            bFav = true;
        IsFavorite = bFav;
        IsLegendary = pStack && FindEntryInType35Collection(pStack->pExtra);
        IsTaggedForSearch = DAT_145a5fc90->DoesItemProvideComponentForFavoritedItem(pItem->pObject);
        BGSKeywordForm* pKeywordForm = pItem->pObject ? BGSKeywordForm::GetFormAsKeywordForm(reinterpret_cast<TESForm*>(pItem->pObject)) : 0;
        IsBetterThanEquippedItem = pStack && !pStack->HasKeyword(DAT_1459dc600, pKeywordForm)
            && InventoryUserUIUtils::GetIsBetterThanEquipped(arEntry);
    }
}
}   // namespace f4m_140aecec0
