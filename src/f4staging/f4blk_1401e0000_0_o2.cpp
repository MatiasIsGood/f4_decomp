// src/f4staging/f4blk_1401e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1401e00b0
namespace f4m_1401e00b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401e00b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e00b0

// @f4 0x1401e0100
namespace f4m_1401e0100 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401e0100(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e0100

// @f4 0x1401e0150
namespace f4m_1401e0150 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c5fc88[];
extern unsigned char DAT_1438cc980[];
void* FUN_14082e6b0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1401e0150(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c5fc88;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m10) == 0)
        {
            value3->vf0(1);
        }
    }
    FUN_14082e6b0(apArg1);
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
}   // namespace f4m_1401e0150

// @f4 0x1401e01f0
namespace f4m_1401e01f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401e01f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e01f0

// @f4 0x1401e0280
namespace f4m_1401e0280 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1401e0280(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1401e0280

// @f4 0x1401e02e0
namespace f4m_1401e02e0 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace f4m_1401e02e0

// @f4 0x1401e0320
namespace f4m_1401e0320 {
// The thread-local object at .tls offset 0xb20.  src: reasoned name
extern "C" __declspec(thread) void* DAT_146a8cb20;

// The process-wide fallback object.  src: reasoned name
extern "C" void* DAT_1461ddc68;

// The settings sub-object.  src: reasoned name
struct Obj
{
    unsigned int m_uFlags;   // 0x00
    char pad004[0xcc];
    int m_iMode;             // 0xd0
};

// The settings of the current object.  src: reasoned name
__forceinline Obj* GetSettings()
{
    char* base = (char*)DAT_146a8cb20;
    if (base)
        return (Obj*)(base + 0x1b70);
    return (Obj*)((char*)DAT_1461ddc68 + 0x1b70);
}

// Sets the mode on the current object, marking it dirty.
// src: reasoned name
void FUN_1401e0320(void* self, int a2)
{
    Obj* s = GetSettings();
    if (s->m_iMode != a2)
    {
        s->m_uFlags |= 0x10;
        s->m_iMode = a2;
    }
}
}   // namespace f4m_1401e0320

// @f4 0x1401e0370
namespace f4m_1401e0370 {
// Does nothing (an empty override or callback).
void FUN_1401e0370()
{
}
}   // namespace f4m_1401e0370

// @f4 0x1401e0380
namespace f4m_1401e0380 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_1401e0380(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1401e0380

// @f4 0x1401e04d0
namespace f4m_1401e04d0 {
// FUN_1401e04d0: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1401e04d0(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_1401e04d0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1401e04d0

// @f4 0x1401e05d0
namespace f4m_1401e05d0 {
struct Renderer;

struct RenderState
{
    uint32_t dirtyFlags;

    uint32_t& CachedMode()
    {
        const size_t modeOffset = 0xa8;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + modeOffset);
    }
};

struct RenderContext
{
    RenderState& State()
    {
        const size_t stateOffset = 0x1b70;
        return *reinterpret_cast<RenderState*>(reinterpret_cast<char*>(this) + stateOffset);
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

void FUN_1401e05d0(Renderer*, uint32_t mode)
{
    RenderContext* context = DAT_146a8cb20;
    RenderState& state = context ? context->State() : DAT_1461ddc68->State();
    if (state.CachedMode() != mode)
    {
        const uint32_t modeChanged = 4;
        state.dirtyFlags |= modeChanged;
        state.CachedMode() = mode;
    }
}
}   // namespace f4m_1401e05d0

// @f4 0x1401e0620
namespace f4m_1401e0620 {
struct ByteHolder
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void FUN_1401e0620(ByteHolder *self, uint8_t value)
{
    self->unk70 = value;
}
}   // namespace f4m_1401e0620

// @f4 0x1401e0630
namespace f4m_1401e0630 {
class TESCameraState;

// src: RTTI and CommonLibF4, TESCameraState::End, slot 0x0A.
extern "C" void FUN_1401e0630(TESCameraState*)
{
}
}   // namespace f4m_1401e0630

// @f4 0x1401e0640
namespace f4m_1401e0640 {
void** FUN_1401e0640(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_1401e0640

// @f4 0x1401e0650
namespace f4m_1401e0650 {
// Stand-in for the object this getter reads. Only the byte at 0x225 is known;
// the preceding region is modelled with named fields at their offsets.
struct Unk1401e0650 {
    uintptr_t unk000;
    uintptr_t unk008;
    uintptr_t unk010;
    uintptr_t unk018;
    uintptr_t unk020;
    uintptr_t unk028;
    uintptr_t unk030;
    uintptr_t unk038;
    uintptr_t unk040;
    uintptr_t unk048;
    uintptr_t unk050;
    uintptr_t unk058;
    uintptr_t unk060;
    uintptr_t unk068;
    uintptr_t unk070;
    uintptr_t unk078;
    uintptr_t unk080;
    uintptr_t unk088;
    uintptr_t unk090;
    uintptr_t unk098;
    uintptr_t unk0a0;
    uintptr_t unk0a8;
    uintptr_t unk0b0;
    uintptr_t unk0b8;
    uintptr_t unk0c0;
    uintptr_t unk0c8;
    uintptr_t unk0d0;
    uintptr_t unk0d8;
    uintptr_t unk0e0;
    uintptr_t unk0e8;
    uintptr_t unk0f0;
    uintptr_t unk0f8;
    uintptr_t unk100;
    uintptr_t unk108;
    uintptr_t unk110;
    uintptr_t unk118;
    uintptr_t unk120;
    uintptr_t unk128;
    uintptr_t unk130;
    uintptr_t unk138;
    uintptr_t unk140;
    uintptr_t unk148;
    uintptr_t unk150;
    uintptr_t unk158;
    uintptr_t unk160;
    uintptr_t unk168;
    uintptr_t unk170;
    uintptr_t unk178;
    uintptr_t unk180;
    uintptr_t unk188;
    uintptr_t unk190;
    uintptr_t unk198;
    uintptr_t unk1a0;
    uintptr_t unk1a8;
    uintptr_t unk1b0;
    uintptr_t unk1b8;
    uintptr_t unk1c0;
    uintptr_t unk1c8;
    uintptr_t unk1d0;
    uintptr_t unk1d8;
    uintptr_t unk1e0;
    uintptr_t unk1e8;
    uintptr_t unk1f0;
    uintptr_t unk1f8;
    uintptr_t unk200;
    uintptr_t unk208;
    uintptr_t unk210;
    uintptr_t unk218;
    uint32_t unk220;
    uint8_t unk224;
    uint8_t unk225;
};

static_assert(offsetof(Unk1401e0650, unk225) == 0x225, "byte field offset");

// Returns the byte flag stored at offset 0x225 of the object.
uint8_t FUN_1401e0650(const Unk1401e0650* obj)
{
    return obj->unk225;
}
}   // namespace f4m_1401e0650

// @f4 0x1401e0660
namespace f4m_1401e0660 {
// FUN_1401e0660: returns entry a_index of the pointer array whose data is at +0x18.
// src: reasoned (name unknown)
struct Object_1401e0660 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void**   data;  // 18

    void* FUN_1401e0660(uint32_t a_index);
};

void* Object_1401e0660::FUN_1401e0660(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1401e0660

// @f4 0x1401e0670
namespace f4m_1401e0670 {
extern uint8_t DAT_1438c4e44;

uint32_t FUN_1401e0670()
{
    return DAT_1438c4e44;
}
}   // namespace f4m_1401e0670

// @f4 0x1401e0680
namespace f4m_1401e0680 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401e0680 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1401e0680(Owner_1401e0680* p) { return p->value; }
}   // namespace f4m_1401e0680

// @f4 0x1401e0690
namespace f4m_1401e0690 {
extern __declspec(thread) uint64_t DAT_146a8cb20;
extern uint64_t DAT_1461ddc68;

uint64_t FUN_1401e0690()
{
    const uint64_t value241 = DAT_146a8cb20;
    if (value241 != 0) {
        return (value241 + 0x1b70);
    } else {
        const uint64_t value331 = DAT_1461ddc68;
        return (value331 + 0x1b70);
    }
}
}   // namespace f4m_1401e0690

// @f4 0x1401e06c0
namespace f4m_1401e06c0 {
struct CameraRotation {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

extern uint32_t DAT_145c0a038;
extern uint32_t DAT_145c0a03c;
extern uint32_t DAT_145c0a040;
extern uint32_t DAT_145c0a044;

void FUN_1401e06c0(const void*, CameraRotation* rotation)
{
    rotation->x = DAT_145c0a038;
    rotation->y = DAT_145c0a03c;
    rotation->z = DAT_145c0a040;
    rotation->w = DAT_145c0a044;
}
}   // namespace f4m_1401e06c0

// @f4 0x1401e06f0
namespace f4m_1401e06f0 {
// A camera state's translation: the zero point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern NiPoint3 DAT_145c08da0;           // the zero point

// src: RTTI (TESCameraState); the target is its GetTranslation (src: CommonLibF4 TESCamera.h, slot 0D).
class TESCameraState
{
public:
    void FUN_1401e06f0(NiPoint3& translation) const;
};

void TESCameraState::FUN_1401e06f0(NiPoint3& translation) const
{
    translation.x = DAT_145c08da0.x;
    translation.y = DAT_145c08da0.y;
    translation.z = DAT_145c08da0.z;
}
}   // namespace f4m_1401e06f0

// @f4 0x1401e0720
namespace f4m_1401e0720 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 8 of BSInputEventUser
void BSInputEventUser::OnButtonEvent(const ButtonEvent*)
{
}
}   // namespace f4m_1401e0720

// @f4 0x1401e0730
namespace f4m_1401e0730 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 07: character (text input) events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 7 of BSInputEventUser
void BSInputEventUser::OnCharacterEvent(const CharacterEvent*)
{
}
}   // namespace f4m_1401e0730

// @f4 0x1401e0740
namespace f4m_1401e0740 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 05: cursor move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 5 of BSInputEventUser
void BSInputEventUser::OnCursorMoveEvent(const CursorMoveEvent*)
{
}
}   // namespace f4m_1401e0740

// @f4 0x1401e0750
namespace f4m_1401e0750 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 03: device connect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 3 of BSInputEventUser
void BSInputEventUser::OnDeviceConnectEvent(const DeviceConnectEvent*)
{
}
}   // namespace f4m_1401e0750

// @f4 0x1401e0760
namespace f4m_1401e0760 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 02: Kinect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 2 of BSInputEventUser
void BSInputEventUser::OnKinectEvent(const KinectEvent*)
{
}
}   // namespace f4m_1401e0760

// @f4 0x1401e0770
namespace f4m_1401e0770 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 06: mouse move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 6 of BSInputEventUser
void BSInputEventUser::OnMouseMoveEvent(const MouseMoveEvent*)
{
}
}   // namespace f4m_1401e0770

// @f4 0x1401e0780
namespace f4m_1401e0780 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 04: thumbstick events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 4 of BSInputEventUser
void BSInputEventUser::OnThumbstickEvent(const ThumbstickEvent*)
{
}
}   // namespace f4m_1401e0780

// @f4 0x1401e0790
namespace f4m_1401e0790 {
// FUN_1401e0790: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1401e0790 {
    void FUN_1401e0790(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1401e0790::FUN_1401e0790(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 8);
}
}   // namespace f4m_1401e0790

// @f4 0x1401e07d0
namespace f4m_1401e07d0 {
float FUN_142936d92(float, float);

extern float DAT_142c5fdb4;

uint64_t FUN_1401e07d0(uint64_t arg1, uint64_t arg2)
{
    const float value1 = DAT_142c5fdb4;
    const float value2 = *reinterpret_cast<const float*>(arg1);
    const float callResult1 = FUN_142936d92(value2, value1);
    const float value4 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2) = callResult1;
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float callResult2 = FUN_142936d92(value6, value4);
    const float value8 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
    const float callResult3 = FUN_142936d92(value10, value8);
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    return arg2;
}
}   // namespace f4m_1401e07d0

// @f4 0x1401e0840
namespace f4m_1401e0840 {
// Does nothing (an empty override or callback).
void FUN_1401e0840()
{
}
}   // namespace f4m_1401e0840

// @f4 0x1401e0850
namespace f4m_1401e0850 {
// src: PC_PDB_2019 0x1401e0850 (NiMatrix3)
class NiMatrix3
{
public:
    float m_pEntry[12];

    void FUN_1401e0850(const NiPoint3& arSrc, NiPoint3& arDest) const;
};

// NiMatrix3::MultiplyTranspose  // src: PC_PDB_2019 0x1401e0850
void NiMatrix3::FUN_1401e0850(const NiPoint3& arSrc, NiPoint3& arDest) const
{
    float fResX = arSrc.x * m_pEntry[0] + arSrc.y * m_pEntry[1] + arSrc.z * m_pEntry[2];
    float fResY = arSrc.x * m_pEntry[4] + arSrc.y * m_pEntry[5] + arSrc.z * m_pEntry[6];
    float fResZ = arSrc.x * m_pEntry[8] + arSrc.y * m_pEntry[9] + arSrc.z * m_pEntry[10];

    arDest.x = fResX;
    arDest.y = fResY;
    arDest.z = fResZ;
}
}   // namespace f4m_1401e0850

// @f4 0x1401e09a0
namespace f4m_1401e09a0 {
class EffectManager;
struct MemoryManager;

extern EffectManager* DAT_146723068;
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

EffectManager* FUN_14282fb00(void* memory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateEffectManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

EffectManager* FUN_1401e09a0()
{
    AllocationContextScope scope;
    scope.Enter(0x54);

    EffectManager* manager = DAT_146723068;
    if (!manager)
    {
        void* memory = AllocateEffectManager();
        if (memory)
        {
            manager = FUN_14282fb00(memory);
            scope.Leave();
            DAT_146723068 = manager;
            return manager;
        }
        DAT_146723068 = 0;
        scope.Leave();
        return 0;
    }

    scope.Leave();
    return manager;
}
}   // namespace f4m_1401e09a0

// @f4 0x1401e0c00
namespace f4m_1401e0c00 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_1401e0c00(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1401e0c00

// @f4 0x1401e0e00
namespace f4m_1401e0e00 {
// Does nothing (an empty override or callback).
void FUN_1401e0e00()
{
}
}   // namespace f4m_1401e0e00

// @f4 0x1401e0e10
namespace f4m_1401e0e10 {
class TESCameraState;
class BGSSaveFormBuffer;

// src: RTTI and CommonLibF4, TESCameraState::SaveGame, slot 0x0E.
extern "C" void FUN_1401e0e10(TESCameraState*, BGSSaveFormBuffer*)
{
}
}   // namespace f4m_1401e0e10

// @f4 0x1401e0e20
namespace f4m_1401e0e20 {
uint32_t FUN_1401e0e20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value1 + 0x48) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value4 + 0x4c) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value7 + 0x50) = value8;
    return value8;
}
}   // namespace f4m_1401e0e20

// @f4 0x1401e0e40
namespace f4m_1401e0e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1401e0e40(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1401e0e40

// @f4 0x1401e0e50
namespace f4m_1401e0e50 {
struct Obj {
    char m_pad[0x11c];
    unsigned char m_value;
};

void FUN_1401e0e50(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0e50

// @f4 0x1401e0e60
namespace f4m_1401e0e60 {
struct Obj {
    char m_pad[0x158];
    int m_value;
};

void FUN_1401e0e60(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1401e0e60

// @f4 0x1401e0e70
namespace f4m_1401e0e70 {
extern "C" char DAT_146721c19;

// src: reasoned - stores a byte into a global
void FUN_1401e0e70(char value)
{
    DAT_146721c19 = value;
}
}   // namespace f4m_1401e0e70

// @f4 0x1401e0e80
namespace f4m_1401e0e80 {
// src: reasoned - sets the indexed bit in a 32-bit flag word.
void SetIndexedFlag(unsigned int* flags, unsigned int index)
{
    *flags |= 1u << index;
}
}   // namespace f4m_1401e0e80

// @f4 0x1401e0e90
namespace f4m_1401e0e90 {
struct Obj {
    char m_pad[0x225];
    unsigned char m_value;
};

void FUN_1401e0e90(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0e90

// @f4 0x1401e0ea0
namespace f4m_1401e0ea0 {
struct Obj {
    char m_pad[0xa8];
    unsigned char m_value;
};

void FUN_1401e0ea0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0ea0

// @f4 0x1401e0eb0
namespace f4m_1401e0eb0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0xc];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void FUN_1401e0eb0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->uc = apArg1->u0;
	apThis->u10 = apArg1->u4;
	apThis->u14 = apArg1->u8;
	apThis->u18 = apArg2->u0;
	apThis->u1c = apArg2->u4;
	unsigned int v0 = apArg2->u8;
	apThis->u20 = v0;
}
}   // namespace f4m_1401e0eb0

// @f4 0x1401e0ee0
namespace f4m_1401e0ee0 {
// FUN_1401e0ee0: copies the given three floats (a point) into +0x570.
// src: reasoned (name unknown)
struct Point3_1401e0ee0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1401e0ee0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    Point3_1401e0ee0 point;  // 570

    void FUN_1401e0ee0(const Point3_1401e0ee0& a_point);
};

void Object_1401e0ee0::FUN_1401e0ee0(const Point3_1401e0ee0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1401e0ee0

// @f4 0x1401e0f00
namespace f4m_1401e0f00 {
// Stores the byte argument into two global flags and clears a third global.
extern uint8_t DAT_1438c4e44;
extern uint8_t DAT_1438c4e45;
extern uint32_t DAT_1467219a4;

void FUN_1401e0f00(uint8_t value)
{
    DAT_1438c4e44 = value;
    DAT_1438c4e45 = value;
    DAT_1467219a4 = 0;
}
}   // namespace f4m_1401e0f00

// @f4 0x1401e0f20
namespace f4m_1401e0f20 {
// FUN_1401e0f20: copies the given three floats (a point) into +0x28.
// src: reasoned (name unknown)
struct Point3_1401e0f20 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1401e0f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Point3_1401e0f20 point;  // 28

    void FUN_1401e0f20(const Point3_1401e0f20& a_point);
};

void Object_1401e0f20::FUN_1401e0f20(const Point3_1401e0f20& a_point)
{
    point = a_point;
}
}   // namespace f4m_1401e0f20

// @f4 0x1401e0f40
namespace f4m_1401e0f40 {
struct Object;

struct Object
{
	char pad00[0x44];
	float f44;
	float f48;
};



void FUN_1401e0f40(Object* apThis, float afArg1, float afArg2)
{
	apThis->f44 = afArg1 * 0.5f;
	apThis->f48 = afArg2 * 0.5f;
}
}   // namespace f4m_1401e0f40

// @f4 0x1401e0f60
namespace f4m_1401e0f60 {
struct Obj {
    char m_pad[0x560];
    int m_value;
};

void FUN_1401e0f60(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1401e0f60

// @f4 0x1401e0f70
namespace f4m_1401e0f70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void FUN_1401e0f70(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_1401e0f70

// @f4 0x1401e0f80
namespace f4m_1401e0f80 {
void FUN_1401e0f80(void* record, uintptr_t value)
{
    char* data = static_cast<char*>(record);
    *reinterpret_cast<uintptr_t*>(data + 0x558) = value;
}
}   // namespace f4m_1401e0f80

// @f4 0x1401e0f90
namespace f4m_1401e0f90 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	char pad00[0xb4];
	unsigned int ub4;
	unsigned int ub8;
	unsigned int ubc;
	unsigned int uc0;
};



void FUN_1401e0f90(Object* apThis, Arg1* apArg1)
{
	apThis->ub4 = apArg1->u0;
	apThis->ub8 = apArg1->u4;
	apThis->ubc = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->uc0 = v0;
}
}   // namespace f4m_1401e0f90

// @f4 0x1401e0fc0
namespace f4m_1401e0fc0 {
extern "C" char DAT_146723030;

// src: reasoned - stores a byte into a global
void FUN_1401e0fc0(char value)
{
    DAT_146723030 = value;
}
}   // namespace f4m_1401e0fc0

// @f4 0x1401e0fd0
namespace f4m_1401e0fd0 {
struct Object
{
    uint8_t unknown000[0x14];
    uint32_t flags;
};

void FUN_1401e0fd0(Object* object, uint32_t bit)
{
    object->flags |= 1u << bit;
}
}   // namespace f4m_1401e0fd0

// @f4 0x1401e0ff0
namespace f4m_1401e0ff0 {
// FUN_1401e0ff0: copies the given three floats (a point) into +0x34.
// src: reasoned (name unknown)
struct Point3_1401e0ff0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1401e0ff0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t unk30;  // 30
    Point3_1401e0ff0 point;  // 34

    void FUN_1401e0ff0(const Point3_1401e0ff0& a_point);
};

void Object_1401e0ff0::FUN_1401e0ff0(const Point3_1401e0ff0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1401e0ff0
