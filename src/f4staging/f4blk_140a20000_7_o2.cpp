// src/f4staging/f4blk_140a20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a27690
namespace f4m_140a27690 {
class ForwardedItem;

// src: reasoned name. An object with a collection at +0x58.
struct CollectionAt58 {
    char unk00[0x58];
    char collection[1];  // 58
};

void FUN_140a4f390(void* collection, ForwardedItem* item);  // adds the item to the collection

// src: reasoned name (one instance of a handler template). Adds the held item to the collection at +0x58 and
// returns 0.
uint32_t FUN_140a27690(CollectionAt58* object, ForwardedItem** item)
{
    FUN_140a4f390(object->collection, *item);
    return 0;
}
}   // namespace f4m_140a27690

// @f4 0x140a276b0
namespace f4m_140a276b0 {
class Actor;
class NiPoint3;

class NiCamera {
public:
    bool WorldPtToScreenPt(const NiPoint3& point, float& x, float& y, float tolerance) const;
};

extern "C" NiCamera* FUN_140d3c6b0();
extern "C" uint64_t DAT_145b5b6d8;

class TESForm {
public:
    enum FormType { kActorReference = 0x41 };

    unsigned char formState[0x1a];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {};
extern "C" TESObjectREFR* DAT_145aa4388;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
    BSPointerHandle<Actor> GetActorHandle();
};

class TESHitEvent {
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    unsigned char hitState[0x90];
    float damage;
    unsigned char additionalHitState[0x6c];
    bool hasHitData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value)
    {
        const unsigned int index = AddUninitialized();
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        Allocator& heap = *this;
        const unsigned int capacity = heap.capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(&heap);
        return BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
    }
};

template <class Event> class BSTEventSource;
enum class BSEventNotifyControl { kContinue };

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDModeEvent;

class HUDModes {
public:
    unsigned char modeState[0x1c];
    bool enabled;
};

class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent> {
    BSEventNotifyControl ProcessEvent(const HUDModeEvent& event, BSTEventSource<HUDModeEvent>* source) override;
    BSEventNotifyControl ProcessEvent(const TESHitEvent& event, BSTEventSource<TESHitEvent>* source) override;

    struct DirectionalHit {
        DirectionalHit(const BSPointerHandle<Actor>& actor, uint64_t time) : time(time), actor(actor) {}
        DirectionalHit(const DirectionalHit& other) : time(other.time), actor(other.actor) {}

        uint64_t time;
        BSPointerHandle<Actor> actor;
    };

    unsigned char hitIndicatorResult[0x30];
    BSTArray<DirectionalHit> pendingHits;
    HUDModes modes;
};

// src: PC_PDB_2019 0x140a276b0
BSEventNotifyControl HUDDirectionalHitIndicatorDataModel::ProcessEvent(const TESHitEvent& event,
                                                                       BSTEventSource<TESHitEvent>*)
{
    if (modes.enabled) {
        const TESObjectREFR* player = DAT_145aa4388;
        if (event.GetTarget() == player && event.GetCause()) {
            TESObjectREFR* cause = event.GetCause();
            Actor* actor = cause->formType == TESForm::kActorReference ? static_cast<Actor*>(cause) : 0;
            if (actor && actor != DAT_145aa4388 && event.hasHitData && !(event.damage <= 0.0f)) {
                float x = 0.0f;
                float y = 0.0f;
                const NiPoint3& position = actor->GetLocationOnActor();
                if (!FUN_140d3c6b0()->WorldPtToScreenPt(position, x, y, 0.00001f)) {
                    const uint64_t time = DAT_145b5b6d8;
                    const DirectionalHit hit(actor->GetActorHandle(), time);
                    pendingHits.Add(hit);
                }
            }
        }
    }
    return BSEventNotifyControl::kContinue;
}
}   // namespace f4m_140a276b0

// @f4 0x140a27940
namespace f4m_140a27940 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a27940(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a27940

// @f4 0x140a279c0
namespace f4m_140a279c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a279c0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a279c0

// @f4 0x140a27a50
namespace f4m_140a27a50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a27a50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a27a50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a27a50* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a27a50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a27a50(void* context, Entry140a27a50** item)
{
    EntryManager140a27a50* manager = DAT_1438ccfd0;
    Entry140a27a50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a27a50

// @f4 0x140a27aa0
namespace f4m_140a27aa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a27aa0(ManagedObject* const& object)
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
}   // namespace f4m_140a27aa0

// @f4 0x140a27b20
namespace f4m_140a27b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a27b20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a27b20

// @f4 0x140a27b40
namespace f4m_140a27b40 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a27b40(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a27b40

// @f4 0x140a27e60
namespace f4m_140a27e60 {
struct ObjectHandle {
    unsigned value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};

struct HUDDirectionalHitIndicatorData {
    void* indicator;
    float amount;
    float direction;
    ObjectHandle handle;
    bool active;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140a27e60
void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::ConstructItems<const HUDDirectionalHitIndicatorData&>(
    unsigned aiStartIndex, unsigned aiCount, const HUDDirectionalHitIndicatorData& aP0)
{
    HUDDirectionalHitIndicatorData* next = static_cast<HUDDirectionalHitIndicatorData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) HUDDirectionalHitIndicatorData(aP0);
}
}   // namespace f4m_140a27e60

// @f4 0x140a27fa0
namespace f4m_140a27fa0 {
struct HUDDirectionalHitIndicatorData
{
    HUDDirectionalHitIndicatorData& operator=(const HUDDirectionalHitIndicatorData& arOther)
    {
        if (&arOther != this)
        {
            unk08 = arOther.unk08;
            unk00 = arOther.unk00;
            unk10 = arOther.unk10;
            unk14 = arOther.unk14;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint8_t unk14;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a27fa0
template <>
template <>
bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(HUDDirectionalHitIndicatorData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a27fa0
