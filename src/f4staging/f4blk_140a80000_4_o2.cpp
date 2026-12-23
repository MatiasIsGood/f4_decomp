// src/f4staging/f4blk_140a80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a841a0
namespace f4m_140a841a0 {
struct ActionTemp_140a8ac10;

extern uint8_t DAT_142d18228;
extern uint8_t DAT_142d18278;
extern uint8_t DAT_142d18208;
extern uint8_t DAT_142d181f0;
extern uint8_t DAT_142d181d8;
extern uint8_t DAT_142d181c0;
extern uint8_t* DAT_145a64c40;
extern uint8_t* DAT_145a64c30;

void FUN_140a85f70(void* subobject);
void FUN_140a89c50(void* manager, void* sink);
void FUN_140a89ab0(void* manager, void* sink);
void FUN_141b427e0(ActionTemp_140a8ac10*);
void FUN_140a86440(void* object);
void FUN_140a863b0(void* object);
void FUN_140a41b80(void* nested);
void FUN_1420b9c80(void* item, void* owner, void* extra);
void FUN_140a04fa0(void* object);

struct Block_140a841a0
{
    void* item;              
    uint32_t flags;          
    uint32_t unk0c;          
    void* unk10;             
    uint64_t unk18;          
    void* nested;            
    uint64_t unk28;          
    uint64_t unk30;          
};

struct DisplaySink_140a841a0
{
    void* vptr;              
    uint8_t list[0x10];      
    uint8_t registered;      
    uint8_t unk19[7];        
};

struct ShowExpSink_140a841a0
{
    void* vptr;              
    uint8_t unk08;           
    uint8_t registered;      
    uint8_t unk0a[6];        
    uint64_t unk10;          
};

struct ObjectiveHUD_140a841a0
{
    void* unk00;                                    
    uint8_t unk08[0x48];                            
    void* colorSinkVptr;                            
    uint8_t unk58[0xa0];                            
    Block_140a841a0 blockF8;                        
    Block_140a841a0 block130;                       
    Block_140a841a0 block168;                       
    uint8_t unk1a0[0x18];                           
    uint8_t unk1b8[0x18];                           
    DisplaySink_140a841a0 displaySink;              
    uint8_t unk1f0[0x10];                           
    ShowExpSink_140a841a0 expSink;                  
    uint8_t unk218[8];                              
};

static inline void ResetBlock_140a841a0(Block_140a841a0* block)
{
    FUN_140a41b80(&block->nested);
    uint32_t flags = block->flags;
    if ((uint8_t)(flags >> 6) & 1)
    {
        FUN_1420b9c80(block->item, block, block->unk10);
        block->item = 0;
    }
    block->flags = 0;
}

void FUN_140a841a0(ObjectiveHUD_140a841a0* hud)
{
    hud->unk00 = &DAT_142d18228;
    hud->colorSinkVptr = &DAT_142d18278;
    FUN_140a85f70(&hud->unk218);

    hud->expSink.vptr = &DAT_142d18208;
    if (DAT_145a64c40)
        FUN_140a89c50(DAT_145a64c40 + 0x10, &hud->expSink);

    if (hud->expSink.registered)
        hud->expSink.registered = 0;

    hud->expSink.vptr = &DAT_142d181f0;
    DisplaySink_140a841a0* display = &hud->displaySink;
    display->vptr = &DAT_142d181d8;
    if (DAT_145a64c30)
        FUN_140a89ab0(DAT_145a64c30 + 0x10, display);

    if (display->registered)
    {
        FUN_141b427e0((ActionTemp_140a8ac10*)display->list);
        display->registered = 0;
    }

    display->vptr = &DAT_142d181c0;
    FUN_140a86440(&hud->unk1b8);
    FUN_140a863b0(&hud->unk1a0);

    ResetBlock_140a841a0(&hud->block168);
    ResetBlock_140a841a0(&hud->block130);
    ResetBlock_140a841a0(&hud->blockF8);

    return FUN_140a04fa0(hud);
}
}   // namespace f4m_140a841a0

// @f4 0x140a84aa0
namespace f4m_140a84aa0 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* DAT_1438ccfd0;
void FUN_140006a20(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool FUN_140a84aa0(Resource* const& entry) const;
};

bool SetResourcePriority::FUN_140a84aa0(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        FUN_140006a20(&DAT_1438ccfd0->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_140a84aa0

// @f4 0x140a84b20
namespace f4m_140a84b20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a84b20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a84b20

// @f4 0x140a84bb0
namespace f4m_140a84bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a84bb0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a84bb0

// @f4 0x140a84c00
namespace f4m_140a84c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a84c00(ManagedObject* const& object)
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
}   // namespace f4m_140a84c00

// @f4 0x140a84c80
namespace f4m_140a84c80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a84c80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a84c80

// @f4 0x140a84ca0
namespace f4m_140a84ca0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a84ca0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a84ca0

// @f4 0x140a84cd0
namespace f4m_140a84cd0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>): the allocator of small arrays that keep
// up to 64 bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

class PushedItem;

// A small array of item pointers: the allocator at +0 and the count at +0x48.
struct SmallPointerArray : public BSTSmallArrayHeapAllocator<64>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T*>::push_back, one instance of the template). Appends the item and returns its
// index, or -1 when the array could not grow.
uint32_t FUN_140a84cd0(SmallPointerArray* array, PushedItem* item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacityAndFlag & 0x7fffffff, sizeof(PushedItem*));
    if (index != static_cast<uint32_t>(-1)) {
        PushedItem** items = (array->capacityAndFlag & 0x80000000)
                                 ? reinterpret_cast<PushedItem**>(array->inlineData)
                                 : static_cast<PushedItem**>(array->heapData);
        new (&items[index]) PushedItem*(item);
    }
    return index;
}
}   // namespace f4m_140a84cd0

// @f4 0x140a84e10
namespace f4m_140a84e10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a84e10(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a84e10

// @f4 0x140a84e60
namespace f4m_140a84e60 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a84e60(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a84e60

// @f4 0x140a84eb0
namespace f4m_140a84eb0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a84eb0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a84eb0

// @f4 0x140a84f00
namespace f4m_140a84f00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a84f00(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a84f00

// @f4 0x140a84f50
namespace f4m_140a84f50 {
extern unsigned char DAT_145a65710[];
extern void* DAT_145a65700;
void* FUN_140a85c60(void*, void*);

void FUN_140a84f50(void* apArg1)
{
    if (DAT_145a65700 == 0)
    {
        DAT_145a65700 = FUN_140a85c60(DAT_145a65710, apArg1);
    }
}
}   // namespace f4m_140a84f50

// @f4 0x140a84f80
namespace f4m_140a84f80 {
extern unsigned char DAT_145a65780[];
extern void* DAT_145a65708;
void* FUN_140a85d10(void*, void*);

void FUN_140a84f80(void* apArg1)
{
    if (DAT_145a65708 == 0)
    {
        DAT_145a65708 = FUN_140a85d10(DAT_145a65780, apArg1);
    }
}
}   // namespace f4m_140a84f80

// @f4 0x140a84fb0
namespace f4m_140a84fb0 {
extern unsigned char DAT_145a65710[];
extern void* DAT_145a65700;
void* FUN_140a85c60(void*, void*);

void FUN_140a84fb0(void* apArg1)
{
    if (DAT_145a65700 == 0)
    {
        DAT_145a65700 = FUN_140a85c60(DAT_145a65710, apArg1);
    }
}
}   // namespace f4m_140a84fb0

// @f4 0x140a84fe0
namespace f4m_140a84fe0 {
extern unsigned char DAT_145a65780[];
extern void* DAT_145a65708;
void* FUN_140a85d10(void*, void*);

void FUN_140a84fe0(void* apArg1)
{
    if (DAT_145a65708 == 0)
    {
        DAT_145a65708 = FUN_140a85d10(DAT_145a65780, apArg1);
    }
}
}   // namespace f4m_140a84fe0
