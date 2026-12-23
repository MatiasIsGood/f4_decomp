// src/f4staging/f4blk_141af0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x141afa1f0
namespace f4m_141afa1f0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141afa1f0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141afa1f0

// @f4 0x141afa3a0
namespace f4m_141afa3a0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141afa650(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141afa3a0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141afa650(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141afa3a0

// @f4 0x141afa4b0
namespace f4m_141afa4b0 {
struct UnkTable_141afa4b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141afa4b0
{
    uint64_t unk00;
    UnkTable_141afa4b0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141af7ab0(UnkTable_141afa4b0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141afa4b0(UnkOwner_141afa4b0* owner, uint64_t* key)
{
    UnkTable_141afa4b0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141af7ab0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141afa4b0

// @f4 0x141afa500
namespace f4m_141afa500 {
uintptr_t FUN_141af7ab0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141afa500(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141af7ab0(self, a, b, c, scratch);
}
}   // namespace f4m_141afa500

// @f4 0x141afa520
namespace f4m_141afa520 {
void FUN_141afa520(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141afa520

// @f4 0x141afa580
namespace f4m_141afa580 {
struct HashMap_141afa580
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141af7ab0(HashMap_141afa580* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141afa580(HashMap_141afa580* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141af7ab0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141afa580

// @f4 0x141afa5e0
namespace f4m_141afa5e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_141afa5e0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141afa5e0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141afa5e0

// @f4 0x141afa650
namespace f4m_141afa650 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141af99e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141afa650(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141af99e0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141afa650

// @f4 0x141afa7a0
namespace f4m_141afa7a0 {
struct HashMap_141afa7a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141af8380(HashMap_141afa7a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141afa3a0(HashMap_141afa7a0* map);

void FUN_141afa7a0(HashMap_141afa7a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141af8380(map, map->entries, keyHash, key, value, &result))
        FUN_141afa3a0(map);
}
}   // namespace f4m_141afa7a0

// @f4 0x141afa8d0
namespace f4m_141afa8d0 {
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

void FUN_141afa520(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141afa8d0(EventSinkLists* source, void* sink)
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
            FUN_141afa520(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141afa8d0

// @f4 0x141afab40
namespace f4m_141afab40 {
// src: PC_PDB_2019 0x141afab40

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSResource {
    struct FileID { uint32_t uiFile; uint32_t uiExt; };
    struct ID : FileID { uint32_t uiDir; };
}

#pragma pack(push, 1)
struct X3DAUDIO_VECTOR { float x, y, z; };
struct X3DAUDIO_DISTANCE_CURVE_POINT { float Distance; float DSPSetting; };
struct X3DAUDIO_DISTANCE_CURVE { X3DAUDIO_DISTANCE_CURVE_POINT* pPoints; uint32_t PointCount; };
struct X3DAUDIO_CONE {
    float InnerAngle, OuterAngle, InnerVolume, OuterVolume, InnerLPF, OuterLPF, InnerReverb, OuterReverb;
};
struct X3DAUDIO_DSP_SETTINGS {
    float* pMatrixCoefficients;
    float* pDelayTimes;
    uint32_t SrcChannelCount;
    uint32_t DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};
struct X3DAUDIO_EMITTER {
    X3DAUDIO_CONE* pCone;
    X3DAUDIO_VECTOR OrientFront;
    X3DAUDIO_VECTOR OrientTop;
    X3DAUDIO_VECTOR Position;
    X3DAUDIO_VECTOR Velocity;
    float InnerRadius;
    float InnerRadiusAngle;
    uint32_t ChannelCount;
    float ChannelRadius;
    float* pChannelAzimuths;
    X3DAUDIO_DISTANCE_CURVE* pVolumeCurve;
    X3DAUDIO_DISTANCE_CURVE* pLFECurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFDirectCurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFReverbCurve;
    X3DAUDIO_DISTANCE_CURVE* pReverbCurve;
    float CurveDistanceScaler;
    float DopplerScaler;
};
#pragma pack(pop)

extern float DAT_145b0d720[];

class BSGameSound {
public:
    BSGameSound(const BSResource::ID& arFile);
    virtual ~BSGameSound();
    virtual void V01();
    char pad[0xc8 - 8];
};

struct IXAudio2VoiceCallback { virtual void OnVoiceProcessingPassStart(uint32_t); };
struct BSXAudio2StreamEvent;
template <class T> struct BSTEventSink { virtual ~BSTEventSink(); };
struct IXAudio2SourceVoice;
struct BSXAudio2StreamState;
template <class T> struct BSTSmartPointer {
    BSTSmartPointer() : pPointer(0) {}
    T* pPointer;
};

class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent> {
public:
    BSXAudio2GameSound(const BSResource::ID& arFile);
    virtual ~BSXAudio2GameSound();
    virtual void V01();
    virtual void OnVoiceProcessingPassStart(uint32_t);

    X3DAUDIO_DISTANCE_CURVE Curve;
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    X3DAUDIO_EMITTER Emitter;
    X3DAUDIO_CONE Cone;
    IXAudio2SourceVoice* pSourceVoice;
    BSTSmartPointer<BSXAudio2StreamState> spStreamState;
    uint64_t uiLastPositionUpdate;
    int iNetSamplesAtStart;
    int iSeekSampleOffset;
    uint32_t uiPacketsSubmitted;
    uint16_t usPacketsInQueue;
};

BSXAudio2GameSound::BSXAudio2GameSound(const BSResource::ID& arFile)
    : BSGameSound(arFile), pSourceVoice(0), uiLastPositionUpdate(0), iNetSamplesAtStart(0),
      iSeekSampleOffset(-1), uiPacketsSubmitted(0), usPacketsInQueue(0) {
    MemoryContextScope scope(0x2f);
    Curve.PointCount = 2;
    Curve.pPoints = pCurvePointsA;
    Curve.pPoints[0].Distance = 0.0f;
    Curve.pPoints[0].DSPSetting = 1.0f;
    Curve.pPoints[1].Distance = 1.0f;
    Curve.pPoints[1].DSPSetting = 0.0f;
    memset(&Emitter, 0, sizeof(Emitter));
    Emitter.pVolumeCurve = &Curve;
    Emitter.pLFECurve = 0;
    Emitter.pLPFDirectCurve = 0;
    Emitter.pLPFReverbCurve = 0;
    Emitter.pReverbCurve = 0;
    Emitter.CurveDistanceScaler = 1.0f;
    Emitter.DopplerScaler = 1.0f;
    Emitter.OrientFront.x = 0.0f;
    Emitter.OrientFront.y = 0.0f;
    Emitter.OrientFront.z = 1.0f;
    Emitter.OrientTop.x = 0.0f;
    Emitter.OrientTop.y = 1.0f;
    Emitter.OrientTop.z = 0.0f;
    Emitter.Position.x = 0.0f;
    Emitter.Position.y = 0.0f;
    Emitter.Position.z = 0.0f;
    Emitter.Velocity.x = 0.0f;
    Emitter.Velocity.y = 0.0f;
    Emitter.Velocity.z = 0.0f;
    Emitter.pChannelAzimuths = DAT_145b0d720;
    memset(&Cone, 0, sizeof(Cone));
    Emitter.pCone = &Cone;
    Emitter.pCone->InnerVolume = 1.0f;
    Emitter.pCone->OuterVolume = 1.0f;
    Emitter.pCone->InnerLPF = 1.0f;
    Emitter.pCone->OuterLPF = 1.0f;
    Emitter.pCone->InnerReverb = 1.0f;
    Emitter.pCone->OuterReverb = 1.0f;
    Emitter.InnerRadius = 69.99f;
    Emitter.InnerRadiusAngle = 0.785398163f;
    Emitter.ChannelCount = 1;
    Emitter.ChannelRadius = 0.0f;
    memset(&DSPSettings, 0, sizeof(DSPSettings));
}
}   // namespace f4m_141afab40
