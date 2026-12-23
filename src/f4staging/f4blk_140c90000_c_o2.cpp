// src/f4staging/f4blk_140c90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <windows.h>

// @f4 0x140c9c2c0
namespace f4m_140c9c2c0 {
extern "C" void* DAT_142d33eb8;
extern "C" void* DAT_1459da110;
extern "C" void* DAT_145a6bb00;
extern "C" uint32_t DAT_145a6bb10;
extern "C" char DAT_145a6bb28;
extern "C" void FUN_141b10d00(void* self);

extern "C" void FUN_140c9c2c0()
{
    if (DAT_1459da110 != nullptr) {
        return;
    }
    void* vtable = &DAT_142d33eb8;
    void* obj = &DAT_145a6bb00;
    DAT_145a6bb10 = 0x80000000U;
    DAT_1459da110 = obj;
    DAT_145a6bb00 = vtable;
    FUN_141b10d00(&DAT_145a6bb28);
    DAT_1459da110 = obj;
}
}   // namespace f4m_140c9c2c0

// @f4 0x140c9c320
namespace f4m_140c9c320 {
extern "C" void* DAT_142d33eb8;
extern "C" void* DAT_1459da110;
extern "C" void* DAT_145a6bb00;
extern "C" uint32_t DAT_145a6bb10;
extern "C" char DAT_145a6bb28;
extern "C" void FUN_141b10d00(void* self);

extern "C" void FUN_140c9c320()
{
    if (DAT_1459da110 != nullptr) {
        return;
    }
    void* vtable = &DAT_142d33eb8;
    void* obj = &DAT_145a6bb00;
    DAT_145a6bb10 = 0x80000000U;
    DAT_1459da110 = obj;
    DAT_145a6bb00 = vtable;
    FUN_141b10d00(&DAT_145a6bb28);
    DAT_1459da110 = obj;
}
}   // namespace f4m_140c9c320

// @f4 0x140c9c380
namespace f4m_140c9c380 {
void FUN_140c9d3b0(char*, char*);
void FUN_141c91bd0(char*, char*);
extern char DAT_140c9bed0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c9c380(char* arg0)
{
    FUN_140c9d3b0((arg0 + 0x8), arg0);
    FUN_141c91bd0((arg0 + 0x8), DAT_140c9bed0);
}
}   // namespace f4m_140c9c380

// @f4 0x140c9c3b0
namespace f4m_140c9c3b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140c9c3b0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140c9c3b0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140c9c3b0

// @f4 0x140c9c3f0
namespace f4m_140c9c3f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140c9c3f0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140c9c3f0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_140c9c3f0

// @f4 0x140c9c530
namespace f4m_140c9c530 {
extern void FUN_140c9bed0(void* target);
extern void FUN_140c9d3b0(void* target, void* owner);
extern void FUN_141c91bd0(void* target, void (*callback)(void*));

struct AudioCallbackEntry {
    void Register() {
        FUN_140c9d3b0(&unk08, this);
        FUN_141c91bd0(&unk08, FUN_140c9bed0);
    }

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
};

// src: reasoned
void RegisterAudioCallbackEntries(AudioCallbackEntry* entries) {
    entries[0].Register();
    entries[1].Register();
    entries[2].Register();
    entries[3].Register();
}
}   // namespace f4m_140c9c530

// @f4 0x140c9c5e0
namespace f4m_140c9c5e0 {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* g_1459da110;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>
struct TESAudio_ScriptedMusicStateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDM::KillSDM()
{
    if (g_1459da110) {
        g_1459da110->~TESAudio_ScriptedMusicState();
        g_1459da110 = nullptr;
    }
}
}   // namespace f4m_140c9c5e0

// @f4 0x140c9c610
namespace f4m_140c9c610 {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* g_1459da110;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>>>
struct TESAudio_ScriptedMusicStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDMBase::KillSDM()
{
    if (g_1459da110) {
        g_1459da110->~TESAudio_ScriptedMusicState();
        g_1459da110 = nullptr;
    }
}
}   // namespace f4m_140c9c610

// @f4 0x140c9c650
namespace f4m_140c9c650 {
struct Callback
{
    virtual void unknown000();
    virtual bool unknown008();
};

extern Callback* DAT_145a6b0d8;

bool FUN_140c9c650(const void* first, const void* second)
{
    if (second != first)
    {
        Callback* callback = DAT_145a6b0d8;
        if (callback != NULL && callback->unknown008())
            return true;
        return false;
    }
    return true;
}
}   // namespace f4m_140c9c650

// @f4 0x140c9c680
namespace f4m_140c9c680 {
// BSTBinaryHeap::MoveDown  // src: PDB 1.10.155

namespace TESAudio {

struct Snapshot;

// One heap element: the snapshot it orders and one opaque word.
struct SnapshotEntry {
    Snapshot* snapshot;
    uint64_t unk08;
};

struct Snapshot {
    uint8_t unk00[0x50];
    uint8_t priority;
};

struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& left, const SnapshotEntry& right) const {
        return left.snapshot->priority > right.snapshot->priority;
    }
};

} // namespace TESAudio

struct Heap {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    TESAudio::SnapshotCompareFunctor compare;
};

uint32_t FUN_140c9c680(Heap* heap, uint32_t index) {
    if (index >= heap->base.size / 2)
        return index;

    TESAudio::SnapshotEntry temp;
    memcpy_s(&temp, sizeof(temp),
        &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index],
        sizeof(temp));

    uint32_t original = index;
    while (index < heap->base.size / 2) {
        uint32_t child = index * 2 + 1;
        if (child < heap->base.size - 1
            && heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child],
                static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child + 1]))
            ++child;
        if (heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], temp))
            break;
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index], sizeof(temp),
            &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], sizeof(temp));
        index = child;
    }

    if (index != original)
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index], sizeof(temp),
            &temp, sizeof(temp));
    return index;
}
}   // namespace f4m_140c9c680

// @f4 0x140c9c790
namespace f4m_140c9c790 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace f4m_140c9c790

// @f4 0x140c9c7c0
namespace f4m_140c9c7c0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140c9c7c0

// @f4 0x140c9c800
namespace f4m_140c9c800 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c9c800

// @f4 0x140c9c830
namespace f4m_140c9c830 {
extern "C" __declspec(dllimport) errno_t __cdecl memcpy_s(
    void* destination, size_t destinationSize, const void* source, size_t count);

// src: RTTI
class BGSSoundCategorySnapshot {
    std::aligned_storage<0x50, 8>::type formData;

public:
    uint8_t priority;  // src: reasoned from the snapshot heap comparison
};

namespace TESAudio {
namespace {

// src: PC_PDB_2019 0x140c9c830
struct SnapshotEntry {
    const BGSSoundCategorySnapshot* snapshot;  // src: TESAudio::PushCategorySnapshot
    float transitionSeconds;                   // src: TESAudio::PushCategorySnapshot
};

// src: PC_PDB_2019 0x140c9c830
struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& parent, const SnapshotEntry& entry) const
    {
        return parent.snapshot->priority > entry.snapshot->priority;
    }
};

}  // namespace
}  // namespace TESAudio

// src: PC_PDB_2019 0x140c9c830
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 0x140c9c830
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : private Compare {
protected:
    uint32_t MoveUp(uint32_t aiIndex);

private:
    BSTArray<T, Allocator> HeapArray;
};

// src: PC_PDB_2019 0x140c9c830
template <>
uint32_t BSTBinaryHeap<TESAudio::SnapshotEntry, TESAudio::SnapshotCompareFunctor,
                       BSTArrayHeapAllocator>::MoveUp(uint32_t aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TESAudio::SnapshotEntry tempBuffer;
    memcpy_s(&tempBuffer, sizeof tempBuffer, &HeapArray[aiIndex], sizeof tempBuffer);

    const uint32_t originalIndex = aiIndex;
    while (aiIndex > 0) {
        const uint32_t parentIndex = (aiIndex - 1) / 2;
        if (!(*this)(HeapArray[parentIndex], tempBuffer))
            break;

        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &HeapArray[parentIndex],
                 sizeof tempBuffer);
        aiIndex = parentIndex;
    }

    if (aiIndex != originalIndex)
        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &tempBuffer, sizeof tempBuffer);

    return aiIndex;
}
}   // namespace f4m_140c9c830

// @f4 0x140c9c900
namespace f4m_140c9c900 {
// Does nothing (an empty override or callback).
void FUN_140c9c900()
{
}
}   // namespace f4m_140c9c900

// @f4 0x140c9c910
namespace f4m_140c9c910 {
// Does nothing (an empty override or callback).
void FUN_140c9c910()
{
}
}   // namespace f4m_140c9c910

// @f4 0x140c9c920
namespace f4m_140c9c920 {
// Does nothing (an empty override or callback).
void FUN_140c9c920()
{
}
}   // namespace f4m_140c9c920

// @f4 0x140c9c930
namespace f4m_140c9c930 {
// Does nothing (an empty override or callback).
void FUN_140c9c930()
{
}
}   // namespace f4m_140c9c930

// @f4 0x140c9c940
namespace f4m_140c9c940 {
// Does nothing (an empty override or callback).
void FUN_140c9c940()
{
}
}   // namespace f4m_140c9c940

// @f4 0x140c9c950
namespace f4m_140c9c950 {
// Does nothing (an empty override or callback).
void FUN_140c9c950()
{
}
}   // namespace f4m_140c9c950

// @f4 0x140c9c960
namespace f4m_140c9c960 {
// Does nothing (an empty override or callback).
void FUN_140c9c960()
{
}
}   // namespace f4m_140c9c960

// @f4 0x140c9c970
namespace f4m_140c9c970 {
// Does nothing (an empty override or callback).
void FUN_140c9c970()
{
}
}   // namespace f4m_140c9c970

// @f4 0x140c9c980
namespace f4m_140c9c980 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool FUN_140c9c980(TargetStruct* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    dest[0] = ptr->unk00;
    dest[1] = ptr->unk08;

    return true;
}
}   // namespace f4m_140c9c980

// @f4 0x140c9c9a0
namespace f4m_140c9c9a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool FUN_140c9c9a0(TargetStruct* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    dest[0] = ptr->unk00;
    dest[1] = ptr->unk08;

    return true;
}
}   // namespace f4m_140c9c9a0

// @f4 0x140c9c9c0
namespace f4m_140c9c9c0 {
// Resolves the object described by an id into an out parameter.
// src: reasoned name
extern "C" bool FUN_140c90440(int32_t id, void** result);

// The lookup request: the object to resolve and a caller word.
// src: reasoned name
struct Request {
    void* object;      // 0x00
    uint32_t word08;   // 0x08
};

// The resolved object: its lookup id and the field written here.
// src: reasoned name
struct Resolved {
    uint8_t pad00[0x14];
    int32_t id;        // 0x14
    uint8_t pad18[0x08];
    uint32_t field20;  // 0x20
};

// Copies the request word onto the resolved object.
// src: reasoned name
int32_t Request_Resolve(void* self, Request* request)
{
    void* result = NULL;
    if (request->object != NULL
        && FUN_140c90440(((Resolved*)request->object)->id, &result)
        && result != NULL) {
        ((Resolved*)result)->field20 = request->word08;
    }
    return 0;
}
}   // namespace f4m_140c9c9c0

// @f4 0x140c9ca10
namespace f4m_140c9ca10 {
struct Arg_c9ca10 {
    uint32_t unk00;
    uint32_t id;
    uint32_t unk08;
};

struct Form_c9ca10 {
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x40 - 0x1b];
    uint8_t flags;
};

struct Obj_c9ca10 {
    uint8_t unk00[8];
    uint32_t state;
};

extern BSSpinLock DAT_145a6b110;
extern void* DAT_145a6b0b8;
extern uint32_t DAT_145a6b10c;
extern uint32_t DAT_1438cce04;

extern "C" Form_c9ca10* __fastcall FUN_140152c90(uint32_t id);
extern "C" void* __fastcall FUN_1403b5230(Form_c9ca10* form);
extern "C" void __fastcall FUN_140c8d3f0(void* p);
extern "C" void __fastcall FUN_140d127a0();
extern "C" void __fastcall FUN_140d12150(uint8_t flag);

uint64_t __fastcall target_140c9ca10(Obj_c9ca10* self, Arg_c9ca10* arg) {
    Form_c9ca10* raw = FUN_140152c90(arg->id);
    Form_c9ca10* obj = (raw->type == 0x3f) ? raw : 0;
    if (!obj) {
        return 0;
    }
    void* r = FUN_1403b5230(obj);
    DAT_145a6b110.Lock();
    if (arg->unk08 == 0) {
        if (self->state == 1 || (self->state == 2 && (obj->flags & 1))) {
            FUN_140c8d3f0(0);
            FUN_140d127a0();
        }
        self->state = 0;
        DAT_145a6b0b8 = r;
        FUN_140d12150(1);
    } else {
        DAT_145a6b0b8 = 0;
        if (r && DAT_145a6b10c == DAT_1438cce04) {
            FUN_140c8d3f0(r);
        }
        self->state = (obj->flags & 1) ? 1 : 2;
        FUN_140d12150(0);
        if (obj->flags & 1) {
            FUN_140d127a0();
        }
    }
    DAT_145a6b110.Unlock();
    return 0;
}
}   // namespace f4m_140c9ca10

// @f4 0x140c9cb30
namespace f4m_140c9cb30 {
// The global array's allocator.  src: reasoned name
extern "C" BSTArrayHeapAllocator DAT_145a6b118;

// The global array's element count.  src: reasoned name
extern "C" unsigned int DAT_145a6b128;

// The table of event listeners.  src: reasoned name
extern "C" void* DAT_1458cf080;

// Notifies the listeners for one event.  src: reasoned name
extern "C" void FUN_140c93e40(void* aTable, int aEvent, void* aContext);

// Releases the global array and reports the event.
// src: reasoned name
int FUN_140c9cb30(void* a1, void* a2, void* a3)
{
    if (DAT_145a6b118.data)
    {
        DAT_145a6b118.Deallocate();
        DAT_145a6b128 = 0;
    }

    void* context;
    FUN_140c93e40(DAT_1458cf080, 0x87, &context);
    return 0;
}
}   // namespace f4m_140c9cb30

// @f4 0x140c9cd30
namespace f4m_140c9cd30 {
struct PairEntry_140c9cd30
{
    void* first;
    void* second;
};

struct PairEntryArray_140c9cd30 : BSTArrayHeapAllocator, BSTArrayBase
{
};

void FUN_140c9c830(PairEntryArray_140c9cd30* array, uint32_t index);

bool FUN_140c9cd30(PairEntryArray_140c9cd30* array, const PairEntry_140c9cd30& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry_140c9cd30*>(array->data) + index) PairEntry_140c9cd30(value);
    bool added = index != uint32_t(-1);
    if (added)
        FUN_140c9c830(array, index);
    return added;
}
}   // namespace f4m_140c9cd30

// @f4 0x140c9ce60
namespace f4m_140c9ce60 {
// What an event sink decides after it has handled an event.
enum BSEventNotifyControl : int;

// A sink for one kind of game event; an event source hands the events to its sinks.
template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual BSEventNotifyControl ProcessEvent(const Event& a_event, BSTEventSource<Event>* a_source) = 0;
};

struct BGSActorCellEvent;
struct BGSActorDeathEvent;

class Actor;
class BGSMusicType;

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Changes the music that follows the player.
class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>, public BSTSingletonImplicit<BGSPlayerMusicChanger>
{
public:
    BGSPlayerMusicChanger()
        : pPlayer(0), pLastCellMusic(0)
    {
    }

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& a_event, BSTEventSource<BGSActorCellEvent>* a_source) override;
    virtual BSEventNotifyControl ProcessEvent(const BGSActorDeathEvent& a_event, BSTEventSource<BGSActorDeathEvent>* a_source) override;

private:
    Actor* pPlayer;                 // 0x10
    BGSMusicType* pLastCellMusic;   // 0x18
};

extern long DAT_145a6bac8;                         // initBarrier: 0 not built, 1 being built, 2 built
extern BGSPlayerMusicChanger DAT_145a6bad0;        // instance
extern unsigned int DAT_145a6baf0;                 // instance's constructed flag
extern void FUN_142bd7070();                       // destroys the instance at exit

// src: PC_PDB_2019 0x140c9ce60
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = DAT_145a6bac8;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145a6bac8, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = DAT_145a6bac8;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    unsigned int flags = DAT_145a6baf0;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a6baf0 = flags;
        new (&DAT_145a6bad0) BGSPlayerMusicChanger();
        atexit(FUN_142bd7070);
    }

    if (state == 0)
    {
        _mm_mfence();
        DAT_145a6bac8 = 2;
    }
    return DAT_145a6bad0;
}

template class BSTSingletonImplicit<BGSPlayerMusicChanger>;
}   // namespace f4m_140c9ce60
