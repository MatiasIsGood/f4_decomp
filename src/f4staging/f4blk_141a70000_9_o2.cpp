// src/f4staging/f4blk_141a70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a79110
namespace f4m_141a79110 {
class hkbEventQueue;
class hkbSequence;

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const; // src: PC_PDB_2019
    virtual int getInternal(int externalId) const; // src: PC_PDB_2019

    // src: reasoned name for translating between two internal ID spaces
    static int remap(int id, const hkbSymbolIdMap* source, const hkbSymbolIdMap* destination)
    {
        if (source == destination) {
            return id;
        }

        const int externalId = source ? source->getExternal(id) : id;
        return destination ? destination->getInternal(externalId) : externalId;
    }

private:
    hkArray<int> m_internalToExternalMap;
    hkPointerMap<int, int> m_externalToInternalMap;
};

// src: reasoned name for a word-sized behavior variable
struct hkbVariableValue
{
    int m_value;
};

// src: RTTI
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues; // src: reasoned from the indexed word store
};

// src: RTTI
class hkbBehaviorGraph : public hkReferencedObject
{
    // The preceding graph state is outside this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap; // src: reasoned from the variable ID conversion
private:
    uint64_t : 64;

public:
    hkRefPtr<hkbVariableValueSet> m_variableValueSet; // src: reasoned from the word variable store
};

// src: RTTI
class hkbCharacter : public hkReferencedObject
{
    // The preceding character state is outside this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph; // src: reasoned from the root behavior fallback
};

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const // src: reasoned from the root behavior fallback
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph.val();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

// src: PC_PDB_2019 0x141a79110 (base class)
class hkbSequencedData : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbBoolVariableSequencedData : public hkbSequencedData
{
public:
    virtual void update(hkbSequence* sequence, const hkbContext& context, float time, hkbEventQueue& eventQueue,
                        hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap* eventIdMap, int& nextSampleInOut);

private:
    // src: PC_PDB_2019 0x141a79110 (sample type)
    struct Sample
    {
        float m_time; // src: reasoned from the sample time comparison
        hkBool m_value; // src: reasoned from the boolean variable assignment
    };

    hkArray<Sample> m_samples;
    int m_variableIndex;
};

// src: PC_PDB_2019 0x141a79110
void hkbBoolVariableSequencedData::update(hkbSequence*, const hkbContext& context, float time, hkbEventQueue&,
                                         hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap*, int& nextSampleInOut)
{
    const int numSamples = m_samples.getSize();
    if (numSamples == 0) {
        return;
    }

    while (nextSampleInOut < numSamples && time >= m_samples[nextSampleInOut].m_time) {
        ++nextSampleInOut;
    }

    hkBool value;
    if (nextSampleInOut == 0) {
        value = m_samples[0].m_value;
    } else if (nextSampleInOut == numSamples) {
        value = m_samples[numSamples - 1].m_value;
    } else {
        const Sample& previous = m_samples[nextSampleInOut - 1];
        const Sample& next = m_samples[nextSampleInOut];
        const float fraction = (time - previous.m_time) / (next.m_time - previous.m_time);
        if (!(fraction >= 0.5f)) {
            value = previous.m_value;
        } else {
            value = next.m_value;
        }
    }

    const int variableIndex =
        hkbSymbolIdMap::remap(m_variableIndex, variableIdMap, context.getRootBehavior()->m_variableIdMap.val());

    if (variableIndex != -1) {
        context.getRootBehavior()->m_variableValueSet->m_wordVariableValues[variableIndex].m_value =
            static_cast<bool>(value);
    }
}
}   // namespace f4m_141a79110

// @f4 0x141a79800
namespace f4m_141a79800 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkbBoolVariableSequencedData
{
struct Sample
{
    float m_time;
    int m_value;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a79800
template <>
hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>&
hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkbBoolVariableSequencedData::Sample)));
    }

    const hkbBoolVariableSequencedData::Sample* source = a.m_data;
    hkbBoolVariableSequencedData::Sample* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkbBoolVariableSequencedData::Sample* source2 = a.m_data + minSize;
    hkbBoolVariableSequencedData::Sample* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkbBoolVariableSequencedData::Sample* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_141a79800

// @f4 0x141a798e0
namespace f4m_141a798e0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkbIntVariableSequencedData
{
struct Sample
{
    float m_time;
    int m_value;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a798e0
template <>
hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>&
hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkbIntVariableSequencedData::Sample)));
    }

    const hkbIntVariableSequencedData::Sample* source = a.m_data;
    hkbIntVariableSequencedData::Sample* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkbIntVariableSequencedData::Sample* source2 = a.m_data + minSize;
    hkbIntVariableSequencedData::Sample* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkbIntVariableSequencedData::Sample* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_141a798e0

// @f4 0x141a799c0
namespace f4m_141a799c0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkbRealVariableSequencedData
{
struct Sample
{
    float m_time;
    float m_value;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a799c0
template <>
hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>&
hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkbRealVariableSequencedData::Sample)));
    }

    const hkbRealVariableSequencedData::Sample* source = a.m_data;
    hkbRealVariableSequencedData::Sample* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkbRealVariableSequencedData::Sample* source2 = a.m_data + minSize;
    hkbRealVariableSequencedData::Sample* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkbRealVariableSequencedData::Sample* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_141a799c0

// @f4 0x141a79aa0
#pragma push_macro("s_alloc")
namespace f4m_141a79aa0 {
#define s_alloc DAT_14382a4d0

class hkbEventPayload;
class hkbNode;

struct hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    __forceinline hkbEvent(const hkbEvent& e) : m_id(e.m_id), m_payload(e.m_payload), m_sender(e.m_sender) {}
};

struct hkbEventSequencedData
{
    struct SequencedEvent
    {
        hkbEvent m_event;
        float m_time;
        __forceinline SequencedEvent(const SequencedEvent& e) : m_event(e.m_event), m_time(e.m_time) {}
    };
};

typedef hkbEventSequencedData::SequencedEvent SequencedEvent;

// src: PC_PDB_2019 0x141a79aa0
hkArray<SequencedEvent, hkContainerHeapAllocator>& FUN_141a79aa0(hkArray<SequencedEvent, hkContainerHeapAllocator>& self, const hkArray<SequencedEvent, hkContainerHeapAllocator>& a)
{
    self = a;
    return self;
}
}   // namespace f4m_141a79aa0
#pragma pop_macro("s_alloc")

// @f4 0x141a79ce0
namespace f4m_141a79ce0 {
struct HashSlot_141a770d0;
struct HashTable_141a770d0;

struct HashSlot_141a79ce0
{
    uint32_t value;
};

struct HashTable_141a79ce0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141a770d0*,void*,HashTable_141a770d0*,int,int);

HashSlot_141a79ce0* FUN_141a79ce0(HashTable_141a79ce0* table, HashSlot_141a79ce0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141a770d0*)slot, key, (HashTable_141a770d0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a79ce0

// @f4 0x141a79d30
namespace f4m_141a79d30 {
struct HashSlot_141a770d0;
struct HashTable_141a770d0;

struct HashSlot_141a79d30
{
    uint32_t value;
};

struct HashTable_141a79d30
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141a770d0*,void*,HashTable_141a770d0*,int,int);

HashSlot_141a79d30* FUN_141a79d30(HashTable_141a79d30* table, HashSlot_141a79d30* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141a770d0*)slot, key, (HashTable_141a770d0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a79d30

// @f4 0x141a79d80
namespace f4m_141a79d80 {
struct HashSlot_141a770d0;
struct HashTable_141a770d0;

struct HashSlot_141a79d80
{
    uint32_t value;
};

struct HashTable_141a79d80
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141a770d0*,void*,HashTable_141a770d0*,int,int);

HashSlot_141a79d80* FUN_141a79d80(HashTable_141a79d80* table, HashSlot_141a79d80* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141a770d0*)slot, key, (HashTable_141a770d0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a79d80

// @f4 0x141a79dd0
namespace f4m_141a79dd0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbEventSequencedData { public: struct SequencedEvent { uint64_t a, b, c, d; }; };

// src: PC_PDB_2019 0x141a79dd0
template <>
hkResult hkArrayBase<hkbEventSequencedData::SequencedEvent>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkbEventSequencedData::SequencedEvent));
    }
    return hkResult(0);
}
}   // namespace f4m_141a79dd0

// @f4 0x141a79ef0
namespace f4m_141a79ef0 {
// hkArrayBase<hkbBoolVariableSequencedData::Sample>::copyFromArray
// src: PDB 1.10.155

class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}
    int m_result;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

    template <typename T>
    static void _copy(T* dst, const T* src, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            dst[i] = src[i];
        }
    }

    template <typename T>
    static void _constructCopy(T* dst, const T* src, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            T* slot = dst + i;
            if (slot)
            {
                *slot = src[i];
            }
        }
    }
};

struct Sample
{
    float m_time;
    unsigned int m_value;
};

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkArrayBase<Sample> SampleArray;

SampleArray& FUN_141a79ef0(SampleArray* self, hkMemoryAllocator& allocator, const SampleArray& other)
{
    const int otherSize = other.m_size;
    int numToCopy = otherSize;
    if (numToCopy > self->m_size)
    {
        numToCopy = self->m_size;
    }

    const int capacity = self->m_capacityAndFlags & 0x3fffffff;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
        {
            newCapacity = capacity * 2;
        }
        hkArrayUtil::_reserve(allocator, self, newCapacity, sizeof(Sample));
    }

    hkArrayUtil::_copy(self->m_data, other.m_data, numToCopy);
    hkArrayUtil::_constructCopy(self->m_data + numToCopy, other.m_data + numToCopy, otherSize - numToCopy);

    self->m_size = otherSize;
    return *self;
}
}   // namespace f4m_141a79ef0
