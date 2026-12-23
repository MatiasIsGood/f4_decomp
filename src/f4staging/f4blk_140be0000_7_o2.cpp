// src/f4staging/f4blk_140be0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x140be7030
namespace f4m_140be7030 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140be7030Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140be7030Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140be7030;
class Unknown140be7030;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140be7030 {
public:
    virtual ~UnknownSink140be7030();
    virtual int ProcessEvent(const UnknownEvent140be7030* event, Unknown140be7030* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140be7030 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140be7030*> sinks;
    BSTArray<UnknownSink140be7030*> pendingRegisters;
    BSTArray<UnknownSink140be7030*> pendingUnregisters;
    int8_t notifying;

    void FUN_140be7030(const UnknownEvent140be7030* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140be7030::FUN_140be7030(const UnknownEvent140be7030* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140be7030

// @f4 0x140be7330
namespace f4m_140be7330 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140be7330Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140be7330Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140be7330;
class Unknown140be7330;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140be7330 {
public:
    virtual ~UnknownSink140be7330();
    virtual int ProcessEvent(const UnknownEvent140be7330* event, Unknown140be7330* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140be7330 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140be7330*> sinks;
    BSTArray<UnknownSink140be7330*> pendingRegisters;
    BSTArray<UnknownSink140be7330*> pendingUnregisters;
    int8_t notifying;

    void FUN_140be7330(const UnknownEvent140be7330* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140be7330::FUN_140be7330(const UnknownEvent140be7330* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140be7330

// @f4 0x140be7630
namespace f4m_140be7630 {
uint32_t FUN_141b12c80(uint32_t value) throw();

struct Weights_140be7630
{
    uint32_t values[26];        // 0x00
    uint32_t counts[1];         // 0x68
    uint32_t pad6c[0xd0 / 4 - 0x1b];
    uint32_t seed;              // 0xd0
    uint32_t count;             // 0xd4
};

uint32_t FUN_140be7630(Weights_140be7630* self)
{
    uint32_t roll = FUN_141b12c80(self->seed);
    uint32_t result = 0;
    for (uint32_t i = 0; i < self->count; ++i)
    {
        uint32_t c = self->counts[i];
        if (roll < c)
        {
            result = self->values[i];
            break;
        }
        roll -= c;
    }
    return result;
}
}   // namespace f4m_140be7630

// @f4 0x140be7680
namespace f4m_140be7680 {
extern float DAT_1438465b8;
extern float DAT_145b5b6d4;
extern uint64_t DAT_145c08fd8;

struct Vector
{
    uint64_t unknown000;
    float unknown008;
    bool unknown00c;
};

struct Components
{
    float x;
    float y;
};

void FUN_140be7680(Vector* object, float x, float y)
{
    Components components;
    components.x = x;
    components.y = y;
    float lengthSquared = x * x + y * y;
    float limit = DAT_1438465b8 * DAT_1438465b8;
    if (lengthSquared >= limit)
    {
        float distance = DAT_145b5b6d4 + object->unknown008;
        uint64_t* source = object->unknown00c == 0 ? &DAT_145c08fd8 : (uint64_t*)&components;
        object->unknown008 = distance;
        object->unknown000 = *source;
    }
    else
    {
        object->unknown008 = 0.0f;
        uint64_t initial = DAT_145c08fd8;
        object->unknown00c = true;
        object->unknown000 = initial;
    }
}
}   // namespace f4m_140be7680

// @f4 0x140be7790
namespace f4m_140be7790 {
struct bhkCollisionQueryRequest;

struct bhkCollisionQueryResultHandle
{
    uint64_t ullData;
};

struct bhkCollisionQueryResult
{
    const void* pCollisionResultA;
    uint32_t uiResultSize;
    int32_t eQueryType;
};

struct EffectTarget
{
    uint8_t pad[0x98];
    uint32_t m98; // +0x98
    uint32_t m9c; // +0x9c
};

struct PartInfo
{
    const void* pPart;
    void* spPartObj;
    EffectTarget* spVatsEffectTarget;
    uint32_t OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;

    bool FUN_140be7790() const;
};

struct BodyInfo
{
    uint32_t shapeKey;
    uint16_t materialId;
    uint16_t pad;
    uint32_t bodyId;
    uint32_t filterInfo;
    uint64_t userData;
};

struct CollectorHit
{
    __m128 position;
    __m128 normal;
    uint32_t fraction;
    uint32_t pad24;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t tail;
};

extern unsigned char DAT_142c4cec8[];
extern float DAT_142c48d60;
extern __m128 DAT_143828670;
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
extern void* DAT_1459dc5c8;
extern void* DAT_145aa4388;

struct Collector
{
    void** vtablePtr;
    int32_t hints;
    uint32_t padC;
    __m128 earlyOut;
    void* data;
    int32_t size;
    int32_t capacity;
    CollectorHit hits[10];

    Collector()
        : hints(0),
          vtablePtr((void**)DAT_142c4cec8),
          capacity((int32_t)0x8000000a),
          data((void*)hits)
    {
    }
};

int FUN_141dbcea0(const bhkCollisionQueryResultHandle&, bhkCollisionQueryResult&, bhkCollisionQueryRequest*);
bool FUN_141dbf500(const bhkCollisionQueryResult&);
bool FUN_141dbf580(const bhkCollisionQueryResult&, void*);
void* FUN_1403b49a0(void*);
void* FUN_1414b2500(void*);
void FUN_1414b2640(void*);
uint32_t FUN_141d8c310(const void*, uint32_t);
void FUN_140be6b00(PartInfo*);

bool PartInfo::FUN_140be7790() const
{
    PartInfo* part = const_cast<PartInfo*>(this);
    bool result = true;
    uint32_t first = part->spVatsEffectTarget->m98;
    if (first < 0xffffffffU)
        part->OcclusionResults[0] = first;

    uint32_t second = part->spVatsEffectTarget->m9c;
    if (second < 0xffffffffU)
        part->OcclusionResults[1] = second;

    uint32_t count = part->OcclusionResults[0];
    uint32_t visible = part->OcclusionResults[1];
    if (count < 0xffffffffU && visible < 0xffffffffU)
    {
        if (count != 0)
        {
            float ratio = (float)visible / (float)count;
            float percent = DAT_142c48d60;
            if (!(ratio > percent))
                percent = ratio;
            part->fPercentVisible = percent;
        }
        else
        {
            part->fPercentVisible = 0.0f;
        }
    }
    else
    {
        result = false;
    }

    if (part->hPartRaycast.ullData != 0xffffffffffffffffULL)
    {
        bhkCollisionQueryResult queryResult = { 0, 0, 7 };
        int state = FUN_141dbcea0(part->hPartRaycast, queryResult, 0);

        if (state == 1)
        {
            part->bRaycastSuccess = state != 0;
            if (FUN_141dbf500(queryResult) && DAT_1459dc5c8 != 0)
            {
                Collector tempRayCollector;
                __m128 zero = _mm_setzero_ps();

                int remaining = 9;
                uint16_t materialId = 0xffff;
                CollectorHit* hit = tempRayCollector.hits;
                do
                {
                    --remaining;
                    hit->tail = 0;
                    hit->position = zero;
                    hit->normal = zero;
                    hit->fraction = 0x7f7fffee;
                    hit->queryBodyInfo.shapeKey = 0x7fffffff;
                    hit->queryBodyInfo.bodyId = 0xffffffff;
                    hit->queryBodyInfo.materialId = materialId;
                    hit->queryBodyInfo.filterInfo = 0;
                    hit->queryBodyInfo.userData = 0;
                    hit->hitBodyInfo.shapeKey = 0x7fffffff;
                    hit->hitBodyInfo.bodyId = 0xffffffff;
                    hit->hitBodyInfo.materialId = materialId;
                    hit->hitBodyInfo.filterInfo = 0;
                    hit->hitBodyInfo.userData = 0;
                    ++hit;
                } while (remaining >= 0);

                tempRayCollector.earlyOut = DAT_143828670;
                tempRayCollector.size = 0;
                FUN_141dbf580(queryResult, &tempRayCollector);

                uint8_t* hits = (uint8_t*)tempRayCollector.data;
                void* cell = *(void**)((uint8_t*)DAT_145aa4388 + 0xb8);
                if (cell != 0)
                {
                    void* world = FUN_1403b49a0(cell);
                    if (world != 0)
                    {
                        void* physicsSystem = *(void**)((uint8_t*)world + 0x60);
                        if (physicsSystem != 0)
                        {
                            int32_t index = *(int32_t*)(hits + 0x40);
                            void* safety = (uint8_t*)physicsSystem + 0x690;
                            FUN_1414b2500(safety);
                            uint8_t* bodyData = *(uint8_t**)((uint8_t*)physicsSystem + 0x20) +
                                static_cast<int64_t>(index) * 0x90;
                            FUN_1414b2640(safety);

                            void* shape = *(void**)(bodyData + 0x48);
                            if (shape != 0)
                            {
                                uint32_t material = *(uint32_t*)((uint8_t*)DAT_1459dc5c8 + 0x68);
                                part->bRaycastSuccess =
                                    FUN_141d8c310(shape, *(uint32_t*)(hits + 0x48)) != material;
                            }
                        }
                    }
                }

                tempRayCollector.size = 0;
                tempRayCollector.earlyOut = DAT_143828670;
                tempRayCollector.vtablePtr = (void**)DAT_142c4cec8;
                if (tempRayCollector.capacity >= 0)
                {
                    static_cast<hkMemoryAllocator&>(DAT_14382a4d0).bufFree(tempRayCollector.data,
                        (tempRayCollector.capacity & 0x3fffffff) * sizeof(CollectorHit));
                }
            }

            part->hPartRaycast.ullData = 0xffffffffffffffffULL;
            return result;
        }

        if (state == 2)
            return false;

        if (state == 3)
            FUN_140be6b00(part);
    }

    return result;
}
}   // namespace f4m_140be7790

// @f4 0x140be7a70
namespace f4m_140be7a70 {
// FUN_140be7a70: the pointer at +0x2B0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_140be7a70 {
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
    void*    value;  // 2B0
};

Inner_140be7a70* FUN_14006b1f0();

void* FUN_140be7a70()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_140be7a70

// @f4 0x140be7ad0
namespace f4m_140be7ad0 {
extern int DAT_145a68fe8;
extern unsigned char DAT_145a68fe0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd12a0();

void* FUN_140be7ad0()
{
    if ((DAT_145a68fe8 & 1) == 0)
    {
        DAT_145a68fe8 = DAT_145a68fe8 | 1;
        FUN_141b41d40(DAT_145a68fe0, "ApplyCritical");
        FUN_142936bcc(FUN_142bd12a0);
    }
    return DAT_145a68fe0;
}
}   // namespace f4m_140be7ad0

// @f4 0x140be7c20
namespace f4m_140be7c20 {
extern int DAT_145a68ff8;
extern unsigned char DAT_145a68ff0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd12c0();

void* FUN_140be7c20()
{
    if ((DAT_145a68ff8 & 1) == 0)
    {
        DAT_145a68ff8 = DAT_145a68ff8 | 1;
        FUN_141b41d40(DAT_145a68ff0, "ChangePart");
        FUN_142936bcc(FUN_142bd12c0);
    }
    return DAT_145a68ff0;
}
}   // namespace f4m_140be7c20

// @f4 0x140be7c80
namespace f4m_140be7c80 {
extern int DAT_145a69008;
extern unsigned char DAT_145a69000[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd12d0();

void* FUN_140be7c80()
{
    if ((DAT_145a69008 & 1) == 0)
    {
        DAT_145a69008 = DAT_145a69008 | 1;
        FUN_141b41d40(DAT_145a69000, "Click");
        FUN_142936bcc(FUN_142bd12d0);
    }
    return DAT_145a69000;
}
}   // namespace f4m_140be7c80

// @f4 0x140be7d00
namespace f4m_140be7d00 {
extern int DAT_145a69018;
extern unsigned char DAT_145a69010[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd12e0();

void* FUN_140be7d00()
{
    if ((DAT_145a69018 & 1) == 0)
    {
        DAT_145a69018 = DAT_145a69018 | 1;
        FUN_141b41d40(DAT_145a69010, "Cursor");
        FUN_142936bcc(FUN_142bd12e0);
    }
    return DAT_145a69010;
}
}   // namespace f4m_140be7d00

// @f4 0x140be7db0
namespace f4m_140be7db0 {
extern int DAT_145a69028;
extern unsigned char DAT_145a69020[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd12f0();

void* FUN_140be7db0()
{
    if ((DAT_145a69028 & 1) == 0)
    {
        DAT_145a69028 = DAT_145a69028 | 1;
        FUN_141b41d40(DAT_145a69020, "NextPart");
        FUN_142936bcc(FUN_142bd12f0);
    }
    return DAT_145a69020;
}
}   // namespace f4m_140be7db0

// @f4 0x140be7e10
namespace f4m_140be7e10 {
extern int DAT_145a69038;
extern unsigned char DAT_145a69030[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd1300();

void* FUN_140be7e10()
{
    if ((DAT_145a69038 & 1) == 0)
    {
        DAT_145a69038 = DAT_145a69038 | 1;
        FUN_141b41d40(DAT_145a69030, "NextTarget");
        FUN_142936bcc(FUN_142bd1300);
    }
    return DAT_145a69030;
}
}   // namespace f4m_140be7e10

// @f4 0x140be7ec0
namespace f4m_140be7ec0 {
extern int DAT_145a69048;
extern unsigned char DAT_145a69040[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd1310();

void* FUN_140be7ec0()
{
    if ((DAT_145a69048 & 1) == 0)
    {
        DAT_145a69048 = DAT_145a69048 | 1;
        FUN_141b41d40(DAT_145a69040, "Pick");
        FUN_142936bcc(FUN_142bd1310);
    }
    return DAT_145a69040;
}
}   // namespace f4m_140be7ec0

// @f4 0x140be7f20
namespace f4m_140be7f20 {
extern int DAT_145a69058;
extern unsigned char DAT_145a69050[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd13e0();

void* FUN_140be7f20()
{
    if ((DAT_145a69058 & 1) == 0)
    {
        DAT_145a69058 = DAT_145a69058 | 1;
        FUN_141b41d40(DAT_145a69050, "PrevPart");
        FUN_142936bcc(FUN_142bd13e0);
    }
    return DAT_145a69050;
}
}   // namespace f4m_140be7f20

// @f4 0x140be7f80
namespace f4m_140be7f80 {
extern int DAT_145a69068;
extern unsigned char DAT_145a69060[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd13f0();

void* FUN_140be7f80()
{
    if ((DAT_145a69068 & 1) == 0)
    {
        DAT_145a69068 = DAT_145a69068 | 1;
        FUN_141b41d40(DAT_145a69060, "PrevTarget");
        FUN_142936bcc(FUN_142bd13f0);
    }
    return DAT_145a69060;
}
}   // namespace f4m_140be7f80
