// src/f4staging/f4blk_1412b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412b9030
namespace f4m_1412b9030 {
void FUN_1412b9030(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1412b9030

// @f4 0x1412b9090
namespace f4m_1412b9090 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_1412b9030(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_1412b9090(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_1412b9030(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_1412b9090

// @f4 0x1412b92a0
namespace f4m_1412b92a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b92a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b92a0

// @f4 0x1412b92f0
namespace f4m_1412b92f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412b92f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412b92f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412b92f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412b92f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412b92f0(void* context, Entry1412b92f0** item)
{
    EntryManager1412b92f0* manager = DAT_1458cd0a0;
    Entry1412b92f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412b92f0

// @f4 0x1412b9340
namespace f4m_1412b9340 {
// The derived and base virtual tables this destructor installs.
extern const void* const DAT_142c9c148[];
extern const void* const DAT_142c9c110[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* block, int mode);

// Returns a block to the shared heap.
static inline void Free_1412b9340(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, 0);
}

struct OwnedMember_1412b9340
{
    virtual ~OwnedMember_1412b9340();
};

// A block holding one separately allocated buffer.
struct BufferHolder_1412b9340
{
    void* buffer;
};

struct Message_1412b9340
{
    const void* const* vtable;       // 0x00
    uint8_t unk08[0x18];
    BufferHolder_1412b9340* holder;  // 0x20
    uint64_t unk28;
    OwnedMember_1412b9340* member;   // 0x30

};

void FUN_142050260(Message_1412b9340* message);

void FUN_1412b9340(Message_1412b9340* message)
{
    message->vtable = DAT_142c9c148;

    BufferHolder_1412b9340* owned = message->holder;
    if (owned)
    {
        void* buf = owned->buffer;
        if (buf)
        {
            Free_1412b9340(buf);
            owned->buffer = 0;
        }
        Free_1412b9340(owned);
    }

    if (message->member)
        delete message->member;

    message->vtable = DAT_142c9c110;
    FUN_142050260(message);
}
}   // namespace f4m_1412b9340

// @f4 0x1412b95b0
namespace f4m_1412b95b0 {
struct MemoryManager;
struct FaderMessage;
struct FixedString;
struct UIMessageQueue;

struct MessageDispatch
{
    void (*destroy)(FaderMessage* message, uint32_t flags);
};

struct UIMessage
{
    const MessageDispatch* dispatch;
    const char* menuName;
    uint32_t type;
};

struct FaderMessage : UIMessage
{
    struct FadeState
    {
        void* callback;
        uint32_t flags;
        uint32_t fadeId;

        void Clear()
        {
            callback = 0;
            flags = 0;
            fadeId = 0;
        }
    } state;
    float opacity;
    uint8_t fadeMode;
    bool fadeIn;
    bool pause;
    bool hold;
    bool reset;
    bool applyImmediately;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const MessageDispatch DAT_142d8d468;
extern UIMessageQueue* DAT_1458d0ac8;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
UIMessage* FUN_1420502b0(UIMessage* message);
const FixedString* FUN_14204b1f0();
void FUN_1412baa10(UIMessageQueue* queue, const FixedString* menu, uint32_t operation,
    FaderMessage** message);

inline FaderMessage* InitializeFaderMessage(FaderMessage* message)
{
    FUN_1420502b0(message);
    message->dispatch = &DAT_142d8d468;
    message->state.Clear();
    message->opacity = 1.0f;
    message->fadeMode = 6;
    message->fadeIn = true;
    message->pause = true;
    message->hold = false;
    message->reset = false;
    message->applyImmediately = true;
    return message;
}

struct AllocationContextScope
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_1412b95b0()
{
    AllocationContextScope context;
    context.Enter(0x42);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FaderMessage* memory = static_cast<FaderMessage*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(FaderMessage), 0, false));
    FaderMessage* data = memory ? InitializeFaderMessage(memory) : 0;
    data->state.flags |= 2;
    FaderMessage* message = data;
    UIMessageQueue* queue = DAT_1458d0ac8;
    const FixedString* menu = FUN_14204b1f0();
    FUN_1412baa10(queue, menu, 1, &message);
    if (message)
        message->dispatch->destroy(message, 1);
    context.Leave();
}
}   // namespace f4m_1412b95b0

// @f4 0x1412b9ca0
namespace f4m_1412b9ca0 {
class BSFixedString;

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_TYPE_UPDATE = 0,
    UI_MESSAGE_TYPE_SHOW = 1
};

namespace InterfaceStrings
{
    const BSFixedString& QWorkshopMenu() throw();
    const BSFixedString& QDialogueMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type) throw();
};

class WorkshopMenu
{
public:
    static void CloseWorkshop(bool force) throw();
};

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

namespace DialogueMenuUtils
{
// src: PC_PDB_2019 0x1412b9ca0
void OpenMenu()
{
    const ScopedMemoryContext context(0x42);
    UI* ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        WorkshopMenu::CloseWorkshop(false);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QDialogueMenu(), UI_MESSAGE_TYPE_SHOW);
}
}
}   // namespace f4m_1412b9ca0
