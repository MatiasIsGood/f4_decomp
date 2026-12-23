// src/f4staging/f4blk_140a00000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140a0a2c0
namespace f4m_140a0a2c0 {
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    int eEffectID;
    int eColor;
};
struct EffectArray;
struct EffectIterator
{
    PlayerActiveEffectData* current;
    EffectIterator(EffectArray& entries, size_t index);
    explicit EffectIterator(PlayerActiveEffectData* p) : current(p) {}
    EffectIterator(const EffectIterator& other) : current(other.current) {}
    ~EffectIterator() {}
    EffectIterator& operator=(const EffectIterator& other)
    {
        if (this != &other)
            current = other.current;
        return *this;
    }
    bool operator!=(const EffectIterator& other) const { return current != other.current; }
};
struct EffectArray
{
    unsigned storageFlags;
    union {
        PlayerActiveEffectData local[64];
        PlayerActiveEffectData* remote;
    };
    unsigned size;
    unsigned count() const { return size; }
    bool empty() const { return count() == 0; }
    EffectIterator begin() { return EffectIterator(empty() ? 0 : data()); }
    EffectIterator end() { return EffectIterator(*this, count()); }
    __forceinline PlayerActiveEffectData* data() { return storageFlags & 0x80000000u ? local : remote; }
};
inline EffectIterator::EffectIterator(EffectArray& entries, size_t index)
{
    current = entries.empty() ? 0 : entries.data() + index;
}
struct EffectsSummary
{
    unsigned long long masks[4];
    EffectsSummary() { memset(masks, 0, sizeof(masks)); }
};
struct PublishedEffects
{
    EffectsSummary value;
    bool present;
    __forceinline void operator=(const EffectsSummary& summary)
    {
        if (present)
        {
            if (&value != &summary)
                memcpy_s(&value, sizeof(summary), &summary, sizeof(summary));
        }
        else
        {
            memcpy_s(&value, sizeof(summary), &summary, sizeof(summary));
            present = true;
        }
    }
    __forceinline bool operator==(const EffectsSummary& other) const
    {
        return present && memcmp(&value, &other, sizeof(value)) == 0;
    }
};
extern void FUN_140a0c450(void* self);
struct EffectIconSource
{
    void* vtable;
    PublishedEffects snapshot;
    BSSpinLock DataLock;
    __forceinline void SetValue(const EffectsSummary& summary)
    {
        BSAutoLock<BSSpinLock> publish(DataLock);
        const bool changed = !(snapshot == summary);
        // Q14: The change test uses the low byte of the comparison result.
        if (changed & changed)
        {
            snapshot = summary;
            FUN_140a0c450(this);
        }
    }
};
struct HUDActiveEffectsModel
{
    void* changedEventSink;
    void* endLoadEventSink;
    EffectArray PlayerActiveEffectsA;
    BSSpinLock PlayerActiveEffectsLock;
    EffectIconSource CurrentActiveEffectIcons;
};
struct EffectsVisitor
{
    EffectsSummary* result;
    HUDActiveEffectsModel** model;
    HUDActiveEffectsModel* owner;
};
extern unsigned FUN_140a0aaa0(const EffectsVisitor* visitor, PlayerActiveEffectData* effect, bool* erase);
extern void FUN_140a0d2f0(EffectArray* self, unsigned aiIndex, unsigned aiHowMany);
void FUN_140a0a2c0(HUDActiveEffectsModel* model)
{
    BSAutoLock<BSSpinLock> update(model->PlayerActiveEffectsLock);
    EffectsSummary summary;
    HUDActiveEffectsModel* owner = model;
    EffectsVisitor visit = {&summary, &owner, model};
    EffectIterator iter = model->PlayerActiveEffectsA.begin();
    unsigned action = 1;
    while (iter != model->PlayerActiveEffectsA.end() && action == 1)
    {
        bool erase = false;
        action = FUN_140a0aaa0(&visit, iter.current, &erase);
        if (erase)
        {
            unsigned position = static_cast<unsigned>(iter.current - model->PlayerActiveEffectsA.data());
            FUN_140a0d2f0(&model->PlayerActiveEffectsA, position, 1);
            iter = EffectIterator(model->PlayerActiveEffectsA, position);
        }
        else
        {
            ++iter.current;
        }
    }
    model->CurrentActiveEffectIcons.SetValue(summary);
}
}   // namespace f4m_140a0a2c0

// @f4 0x140a0a8a0
namespace f4m_140a0a8a0 {
// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

// src: RTTI
struct PlayerActiveEffectChanged {
    struct Event;
};

// src: RTTI
struct EndLoadGameEvent;

namespace nsUIDebug {
    // src: RTTI
    class UIDebugLogger_NoOp {
    };
}

// src: PC_PDB_2019 (class name)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->QBuffer())[index]; }

    void RemoveFast(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (struct name)
template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& a, const U& b) const { return a == b; }
};

// Returns the index of the first element at or after aiStartIndex that the functor matches with arValue, or
// 0xFFFFFFFF.  src: PC_PDB_2019 0x140a0b360
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t aiStartIndex, const Functor& arFunctor)
{
    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < arArray.size && result == 0xFFFFFFFF; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            result = i;
        }
    }
    return result;
}

// src: PC_PDB_2019 (struct name)
struct PlayerActiveEffectData {
    bool operator==(const PlayerActiveEffectData& other) const { return effect == other.effect; }

    void* effect;
    uint64_t unk08;
};

// src: RTTI
class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>,
                              public BSTEventSink<EndLoadGameEvent>,
                              public nsUIDebug::UIDebugLogger_NoOp {
public:
    void RemoveActiveEffect(const PlayerActiveEffectData& arEffectData);

    BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<0x400> > ActiveEffects;
    BSSpinLock ActiveEffectsLock;
};

// Removes an effect from the HUD's list of active effects.
// src: PC_PDB_2019 0x140a0a8a0
void HUDActiveEffectsModel::RemoveActiveEffect(const PlayerActiveEffectData& arEffectData)
{
    BSAutoLock<BSSpinLock> locker(ActiveEffectsLock);
    uint32_t index = Find(ActiveEffects, arEffectData, 0, ArrayEqualFunctor<PlayerActiveEffectData, PlayerActiveEffectData>());
    if (index != 0xFFFFFFFF) {
        ActiveEffects.RemoveFast(index, 1);
    }
}
}   // namespace f4m_140a0a8a0

// @f4 0x140a0ac00
namespace f4m_140a0ac00 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

struct ValueBase
{
	uint8_t  unk00[0x70];
	uint32_t flags;  // 70
	uint8_t  unk74[0x54];
	float    value;  // C8
};

struct ValueHolder
{
	int32_t FUN_14006d290();

	uint8_t    unk00[0x10];
	ValueBase* base;  // 10
};

class Entity : public RefCountedBase
{
public:
	uint8_t      unk10[0x40];
	ValueHolder* holder;  // 50
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer(const BSTSmartPointer& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	T* ptr;
};

struct EntityRecord
{
	explicit EntityRecord(const BSTSmartPointer<Entity>& a_entity) : entity(a_entity) {}

	uint32_t FUN_140c421c0();
	bool FUN_140c42240(uint32_t a_value);
	bool FUN_140c422e0(float a_value);

	BSTSmartPointer<Entity> entity;  // 00
	uint32_t                first;   // 08
	uint32_t                second;  // 0C
};

uint32_t FUN_140a0a980(const BSTSmartPointer<Entity>& a_entity);

struct RecordSink
{
	void FUN_140a0a7e0(EntityRecord& a_record);
};

struct RecordVisitor
{
	uint32_t FUN_140a0ac00(const BSTSmartPointer<Entity>& a_entity);

	RecordSink* sink;  // 00
};

uint32_t RecordVisitor::FUN_140a0ac00(const BSTSmartPointer<Entity>& a_entity)
{
	EntityRecord record(a_entity);
	record.first = record.FUN_140c421c0();
	record.second = FUN_140a0a980(a_entity);
	if (record.FUN_140c42240(record.first)) {
		float total = 0.0f;
		if (record.entity.ptr && record.entity.ptr->holder) {
			ValueHolder* holder = record.entity.ptr->holder;
			float base = (holder->base->flags & 0x600) == 0 ? holder->base->value : 0.0f;
			total = static_cast<float>(holder->FUN_14006d290()) + base;
		}
		if (record.FUN_140c422e0(total))
			sink->FUN_140a0a7e0(record);
	}
	return 1;
}
}   // namespace f4m_140a0ac00
