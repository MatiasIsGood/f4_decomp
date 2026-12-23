// src/f4staging/f4blk_140a70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140a7d000
namespace f4m_140a7d000 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a7d000();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::FUN_140a7d000()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a7d000

// @f4 0x140a7d040
namespace f4m_140a7d040 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a7d040();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::FUN_140a7d040()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a7d040

// @f4 0x140a7d080
namespace f4m_140a7d080 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a7d080();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::FUN_140a7d080()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a7d080

// @f4 0x140a7d0c0
namespace f4m_140a7d0c0 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a7d0c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::FUN_140a7d0c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a7d0c0

// @f4 0x140a7d100
namespace f4m_140a7d100 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a7d100();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingVATSCritAnimPtrArray::FUN_140a7d100()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a7d100

// @f4 0x140a7d210
namespace f4m_140a7d210 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a7d210(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a7d210

// @f4 0x140a7d2b0
namespace f4m_140a7d2b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a7d2b0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a7d2b0

// @f4 0x140a7d350
namespace f4m_140a7d350 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a7d350(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a7d350

// @f4 0x140a7d3f0
namespace f4m_140a7d3f0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a7d3f0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a7d3f0

// @f4 0x140a7d490
namespace f4m_140a7d490 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a7d490(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a7d490

// @f4 0x140a7d530
namespace f4m_140a7d530 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a7d530 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a7d530 {
    QueueElem_140a7d530 items[32];
    QueuePage_140a7d530* next;
};

struct PagedQueue_140a7d530 {
    QueuePage_140a7d530* headPage;
    QueuePage_140a7d530** tailNextPtr;
    QueuePage_140a7d530* tailPage;
    QueuePage_140a7d530* freePages;
    QueueElem_140a7d530* writePtr;
    QueueElem_140a7d530* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a7d530* queue, QueuePage_140a7d530* page);

inline void PagedQueue_140a7d530::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a7d530* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy BSFixedString-keyed paged queue entries and release all pages)
void DestroyPagedQueue_140a7d530(PagedQueue_140a7d530* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a7d530();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140a7d530* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140a7d530

// @f4 0x140a7d720
namespace f4m_140a7d720 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a7d720(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a7d720

// @f4 0x140a7d740
namespace f4m_140a7d740 {
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingDialogueSpeechChallengeAnim {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> and of its base BSTEventSink<ShowingDialogueSpeechChallengeAnim> (src: RTTI)
extern const void* const DAT_142d17e20[];
extern const void* const DAT_142d17e08[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65388;
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::UnregisterSink
void FUN_140a81010(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingDialogueSpeechChallengeAnim(BSTValueEventSink_ShowingDialogueSpeechChallengeAnim* sink)
{
    sink->vtable = DAT_142d17e20;
    if (DAT_145a65388) {
        FUN_140a81010(DAT_145a65388 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17e08;
}
}   // namespace f4m_140a7d740

// @f4 0x140a7d790
namespace f4m_140a7d790 {
// BSTValueEventSink<ShowingPerkVaultBoyState>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingPerkVaultBoyState {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingPerkVaultBoyState> and of its base BSTEventSink<ShowingPerkVaultBoyState> (src: RTTI)
extern const void* const DAT_142d17dc0[];
extern const void* const DAT_142d17da8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a651a8;
// BSTEventSource<ShowingPerkVaultBoyState>::UnregisterSink
void FUN_140a811b0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingPerkVaultBoyState> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingPerkVaultBoyState(BSTValueEventSink_ShowingPerkVaultBoyState* sink)
{
    sink->vtable = DAT_142d17dc0;
    if (DAT_145a651a8) {
        FUN_140a811b0(DAT_145a651a8 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17da8;
}
}   // namespace f4m_140a7d790

// @f4 0x140a7d7e0
namespace f4m_140a7d7e0 {
// BSTValueEventSink<ShowingVATSCritAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingVATSCritAnim {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingVATSCritAnim> and of its base BSTEventSink<ShowingVATSCritAnim> (src: RTTI)
extern const void* const DAT_142d17df0[];
extern const void* const DAT_142d17dd8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65378;
// BSTEventSource<ShowingVATSCritAnim>::UnregisterSink
void FUN_140a81350(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingVATSCritAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingVATSCritAnim(BSTValueEventSink_ShowingVATSCritAnim* sink)
{
    sink->vtable = DAT_142d17df0;
    if (DAT_145a65378) {
        FUN_140a81350(DAT_145a65378 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17dd8;
}
}   // namespace f4m_140a7d7e0

// @f4 0x140a7d890
namespace f4m_140a7d890 {
extern const void* DAT_142c4b900[];
extern void* DAT_145a65370;
extern void FUN_140a7d210(void* state);

// src: RTTI BSTEventSink<BSTGlobalEvent::KillSDMEvent>; reasoned singleton cleanup name.
void DestroySingletonShutdownSinkState(void* object)
{
    FUN_140a7d210(static_cast<char*>(object) + 0x10);
    *static_cast<const void**>(object) = DAT_142c4b900;
    DAT_145a65370 = 0;
}
}   // namespace f4m_140a7d890

// @f4 0x140a7d8c0
namespace f4m_140a7d8c0 {
struct RegisteredObject140a7d8c0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a7d2b0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65390;

void FUN_140a7d8c0(RegisteredObject140a7d8c0* self)
{
    FUN_140a7d2b0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65390 = nullptr;
}
}   // namespace f4m_140a7d8c0

// @f4 0x140a7d8f0
namespace f4m_140a7d8f0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65380;

struct EventSource140a7d8f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a7d8f0();
};
// BSTEventSource destructor.
void FUN_140a7d350(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a7d8f0::FUN_140a7d8f0()
{
    FUN_140a7d350(source);
    vftable = DAT_142c4b900;
    DAT_145a65380 = NULL;
}
}   // namespace f4m_140a7d8f0

// @f4 0x140a7d920
namespace f4m_140a7d920 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65388;

struct EventSource140a7d920 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a7d920();
};
// BSTEventSource destructor.
void FUN_140a7d3f0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a7d920::FUN_140a7d920()
{
    FUN_140a7d3f0(source);
    vftable = DAT_142c4b900;
    DAT_145a65388 = NULL;
}
}   // namespace f4m_140a7d920

// @f4 0x140a7d950
namespace f4m_140a7d950 {
struct RegisteredObject140a7d950 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a7d490(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65378;

void FUN_140a7d950(RegisteredObject140a7d950* self)
{
    FUN_140a7d490(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65378 = nullptr;
}
}   // namespace f4m_140a7d950

// @f4 0x140a7d9b0
namespace f4m_140a7d9b0 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a7d9b0(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a7d9b0

// @f4 0x140a7db30
namespace f4m_140a7db30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HUDPerkVaultBoyData;

// src: RTTI (BSTEventSink<HUDPerkVaultBoyData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a7db30(unsigned int flags);
};

template <>
void* BSTEventSink<HUDPerkVaultBoyData>::FUN_140a7db30(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7db30

// @f4 0x140a7db80
namespace f4m_140a7db80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17d78[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a7db80(void** self, uint32_t flags) {
    *self = DAT_142d17d78;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a7db80

// @f4 0x140a7dbd0
namespace f4m_140a7dbd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ShowingDialogueSpeechChallengeAnim;

// src: RTTI (BSTEventSink<ShowingDialogueSpeechChallengeAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a7dbd0(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingDialogueSpeechChallengeAnim>::FUN_140a7dbd0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7dbd0

// @f4 0x140a7dc20
namespace f4m_140a7dc20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ShowingPerkVaultBoyState;

// src: RTTI (BSTEventSink<ShowingPerkVaultBoyState>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a7dc20(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingPerkVaultBoyState>::FUN_140a7dc20(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7dc20

// @f4 0x140a7dc70
namespace f4m_140a7dc70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ShowingVATSCritAnim;

// src: RTTI (BSTEventSink<ShowingVATSCritAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a7dc70(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingVATSCritAnim>::FUN_140a7dc70(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7dc70

// @f4 0x140a7dcc0
namespace f4m_140a7dcc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingDialogueSpeechChallengeAnim): the event; its value is one byte.
class ShowingDialogueSpeechChallengeAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingDialogueSpeechChallengeAnim>* DAT_145a65388;  // the event's value source

void FUN_140a81010(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink()
{
    if (DAT_145a65388) {
        FUN_140a81010(DAT_145a65388->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* FUN_140a7dcc0(BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a7dcc0

// @f4 0x140a7dd50
namespace f4m_140a7dd50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingPerkVaultBoyState>* DAT_145a651a8;  // the event's value source

void FUN_140a811b0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink()
{
    if (DAT_145a651a8) {
        FUN_140a811b0(DAT_145a651a8->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingPerkVaultBoyState>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingPerkVaultBoyState>* FUN_140a7dd50(BSTValueEventSink<ShowingPerkVaultBoyState>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a7dd50

// @f4 0x140a7dde0
namespace f4m_140a7dde0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingVATSCritAnim): the event; its value is one byte.
class ShowingVATSCritAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingVATSCritAnim>* DAT_145a65378;  // the event's value source

void FUN_140a81350(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink()
{
    if (DAT_145a65378) {
        FUN_140a81350(DAT_145a65378->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingVATSCritAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingVATSCritAnim>* FUN_140a7dde0(BSTValueEventSink<ShowingVATSCritAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a7dde0

// @f4 0x140a7df20
namespace f4m_140a7df20 {
extern void* DAT_145a65370;
extern const void* const DAT_142c4b900[];
void FUN_140a7d210(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDPerkVaultBoyData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDPerkVaultBoyData(void* object, uint32_t flags) {
    FUN_140a7d210(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65370 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7df20

// @f4 0x140a7df90
namespace f4m_140a7df90 {
extern void* DAT_145a65390;
extern const void* const DAT_142c4b900[];
void FUN_140a7d2b0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    FUN_140a7d2b0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65390 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7df90
