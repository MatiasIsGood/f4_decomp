// src/f4staging/f4blk_141a70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a780c0
namespace f4m_141a780c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;   // memory router TLS slot

class hkMemoryAllocator_141a780c0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141a780c0
{
    char pad00[0x58];
    hkMemoryAllocator_141a780c0* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject_141a780c0 : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject_141a780c0* object = static_cast<hkReferencedObject_141a780c0*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141a780c0*>(TlsGetValue(DAT_145b02960))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class hkMultiMap_FUN_1419ea400
{
public:
    ~hkMultiMap_FUN_1419ea400() throw();
    void* storage[2];
};

// src: PC_PDB_2019 0x141a780c0
class hkCommandRouter : public hkReferencedObject_141a780c0
{
public:
    void* FUN_141a780c0(uint32_t flags);
    hkMultiMap_FUN_1419ea400 m_commandMap;   // 0x10
    bool m_haveClientVersion;                // 0x20
};

void* hkCommandRouter::FUN_141a780c0(uint32_t flags)
{
    m_commandMap.~hkMultiMap_FUN_1419ea400();
    this->hkReferencedObject_141a780c0::~hkReferencedObject_141a780c0();
    if (flags & 1)
        operator delete(this, sizeof(hkCommandRouter));
    return this;
}
}   // namespace f4m_141a780c0

// @f4 0x141a78130
namespace f4m_141a78130 {
void FUN_140003110(void *object);

extern void *DAT_142e00388;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_141a78130(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142e00388;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_141a78130

// @f4 0x141a78160
namespace f4m_141a78160 {
// src: PC_PDB_2019 0x141a78160
// Tears the server process handler down, then gives its block back to the heap allocator
// owned by the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);              // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);   // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkServerProcessHandler;

void* FUN_141a78160(hkServerProcessHandler* self, unsigned int flags);

class hkServerProcessHandler
{
    friend void* FUN_141a78160(hkServerProcessHandler* self, unsigned int flags);

public:
    // The reference count and, above it, the size the object was allocated with.
    unsigned short m_refCount;   // +0x08
    unsigned short m_memSize;    // +0x0a

    virtual ~hkServerProcessHandler();

protected:
    char m_baseTail[0x84];
};

void* FUN_141a78160(hkServerProcessHandler* self, unsigned int flags)
{
    self->hkServerProcessHandler::~hkServerProcessHandler();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkServerProcessHandler);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace f4m_141a78160

// @f4 0x141a781c0
namespace f4m_141a781c0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkProcess;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a781c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkProcess*>::_pushBack(hkMemoryAllocator& alloc, hkProcess* const& t);
}   // namespace f4m_141a781c0

// @f4 0x141a78240
namespace f4m_141a78240 {
// src: PC_PDB_2019 0x141a78240

struct hkMemoryAllocator_141a78240 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a78240 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141a78240* target_141a78240(hkArrayBase_141a78240* self, hkMemoryAllocator_141a78240& alloc, const hkArrayBase_141a78240& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141a78240

// @f4 0x141a78300
namespace f4m_141a78300 {
extern void* DAT_145b0a1a0;
void FUN_1419d1070(void*);

void FUN_141a78300()
{
    FUN_1419d1070(DAT_145b0a1a0);
}
}   // namespace f4m_141a78300

// @f4 0x141a78310
namespace f4m_141a78310 {
extern void* DAT_145b0a1a0;
void FUN_1419d1020(void*);

void FUN_141a78310()
{
    FUN_1419d1020(DAT_145b0a1a0);
}
}   // namespace f4m_141a78310

// @f4 0x141a78320
namespace f4m_141a78320 {
extern int DAT_145b0b1f0;

class hkServerProcessHandler {
public:
    virtual int getProcessTag();
};

// src: PC_PDB_2019 0x141a78320
int hkServerProcessHandler::getProcessTag() {
    return DAT_145b0b1f0;
}
}   // namespace f4m_141a78320

// @f4 0x141a78330
namespace f4m_141a78330 {
// FUN_141a78330: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141a78330(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141a78330(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141a78330(const uint64_t& t);
}   // namespace f4m_141a78330

// @f4 0x141a78640
namespace f4m_141a78640 {
extern void FUN_1419412e0(uint64_t);
extern void FUN_141a786c0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a94e40(uint64_t);

uint64_t FUN_141a78640(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint8_t buffer28 [32];

  FUN_141a94e40((uint64_t)(buffer28));
  FUN_141a786c0((uint64_t)(argument1), (uint64_t)(buffer28), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  FUN_1419412e0((uint64_t)(buffer28));
  return argument1;
}
}   // namespace f4m_141a78640

// @f4 0x141a786c0
namespace f4m_141a786c0 {
// src: PC_PDB_2019 0x141a786c0
// hkVersionReporter::receiveVersionInformation

struct hkResult {
    int m_enum;
    int m_pad;
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr& operator=(const char* s);
};

// Stand-in for the global allocator: the fifth virtual slot releases a block.
class hkMemoryAllocator {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void deallocate(void* block, int capacity) = 0;
};

extern "C" unsigned char DAT_14382a4d0[];

extern "C" void FUN_1414d7140(void* result, hkMemoryAllocator& alloc, void* array, int numElements, int elementSize);

class hkIArchive {
public:
    void readArrayGeneric(void* buffer, int elementSize, int count);
    int readRaw(void* buffer, int length);
};

struct hkDisplaySerializeIStream : hkIArchive {};

// Character array with an inline buffer; the high bit of m_capacity marks it.
struct HkCharArray {
    char* m_data;
    int m_size;
    int m_capacity;
    char m_inline[0x1000];
};

inline void initArray(HkCharArray& array) {
    array.m_data = array.m_inline;
    array.m_size = 0;
    array.m_capacity = 0x80001000;
}

inline void releaseArray(HkCharArray& array) {
    array.m_size = 0;
    if (array.m_capacity >= 0) {
        reinterpret_cast<hkMemoryAllocator&>(DAT_14382a4d0).deallocate(array.m_data, array.m_capacity & 0x3fffffff);
    }
}

extern "C" intptr_t FUN_141a786c0(
    void* result,
    hkDisplaySerializeIStream& chunkStream,
    int& protocolVersion,
    int& protocolMinimumCompatible,
    hkStringPtr& platformString,
    hkStringPtr& compilerString)
{
    char pad[16] = {};
    HkCharArray buffer;
    int scratch;

    chunkStream.readArrayGeneric(&scratch, 4, 1);
    protocolVersion = scratch;

    chunkStream.readArrayGeneric(&scratch, 4, 1);
    protocolMinimumCompatible = scratch;

    chunkStream.readArrayGeneric(&scratch, 2, 1);
    const int length = static_cast<unsigned short>(scratch);
    const int used = length + 1;

    initArray(buffer);
    if (used > 0x1000) {
        const int reserveCount = used < 0x2000 ? 0x2000 : used;
        FUN_1414d7140(&scratch, reinterpret_cast<hkMemoryAllocator&>(DAT_14382a4d0), &buffer, reserveCount, 1);
    }

    buffer.m_size = used;
    chunkStream.readRaw(buffer.m_data, length);
    buffer.m_data[length] = '\0';
    platformString = buffer.m_data;

    if (protocolVersion >= 0x1b59) {
        chunkStream.readArrayGeneric(&scratch, 2, 1);
        const int compilerLength = static_cast<unsigned short>(scratch);
        const int compilerUsed = compilerLength + 1;
        const int capacity = buffer.m_capacity & 0x3fffffff;
        if (capacity < compilerUsed) {
            const int doubled = capacity + capacity;
            const int reserveCount = compilerUsed < doubled ? doubled : compilerUsed;
            FUN_1414d7140(&scratch, reinterpret_cast<hkMemoryAllocator&>(DAT_14382a4d0), &buffer, reserveCount, 1);
        }
        buffer.m_size = compilerUsed;
        chunkStream.readRaw(buffer.m_data, compilerLength);
        buffer.m_data[compilerLength] = '\0';
        compilerString = buffer.m_data;
    } else {
        compilerString = "UNAVAILABLE";
    }

    *reinterpret_cast<int*>(result) = 0;
    releaseArray(buffer);
    return reinterpret_cast<intptr_t>(result);
}
}   // namespace f4m_141a786c0

// @f4 0x141a788f0
namespace f4m_141a788f0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141a788f0(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a788f0

// @f4 0x141a78980
namespace f4m_141a78980 {
struct hkEmptyArray
{
    hkEmptyArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};
class hkbBindable : public hkReferencedObject
{
public:
    explicit hkbBindable(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    virtual ~hkbBindable();

    void* m_variableBindingSet;         // 0x10
    hkEmptyArray m_cachedBindables;     // 0x18
};

// src: STRING "!hkbBindable" (type registry entry: runs the constructor for an object that was loaded from a file)
void finishLoadedObjecthkbBindable(void* object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkbBindable(flag);
}
}   // namespace f4m_141a78980

// @f4 0x141a789b0
namespace f4m_141a789b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a789b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a789b0

// @f4 0x141a789c0
namespace f4m_141a789c0 {
extern unsigned char DAT_142dcd838[];

void* FUN_141a789c0()
{
    return DAT_142dcd838;
}
}   // namespace f4m_141a789c0

// @f4 0x141a789d0
namespace f4m_141a789d0 {
// src: PC_PDB_2019 0x141a789d0  static void* hkbBindable::operator new(unsigned __int64, void* p)
void* FUN_141a789d0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a789d0

// @f4 0x141a789e0
namespace f4m_141a789e0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbSequencedData : public hkReferencedObject
{
public:
    hkbSequencedData() {}
    virtual ~hkbSequencedData();
};

class hkbEventSequencedData : public hkbSequencedData
{
public:
    struct SequencedEvent;

    hkbEventSequencedData();
    virtual ~hkbEventSequencedData();

    hkArray<SequencedEvent, hkContainerHeapAllocator> m_events;
};

// src: PC_PDB_2019 0x141a789e0
hkbEventSequencedData::hkbEventSequencedData()
{
}
}   // namespace f4m_141a789e0

// @f4 0x141a78c30
namespace f4m_141a78c30 {
class hkbContext;
class hkbEventPayload;
class hkbNode : public hkReferencedObject {};
class hkbSequence : public hkbNode {};

class hkbEventBase {
public:
    explicit hkbEventBase(int id, hkbEventPayload* payload = 0) : m_id(id), m_payload(payload) {}
    int getId() const { return m_id; }
    void setId(int id) { m_id = id; }

private:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase {
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender) : hkbEventBase(id, payload), m_sender(sender) {}

private:
    hkbNode* m_sender;
};

template <class T> class hkQueue {
public:
    void enqueue(const T& value)
    {
        if (m_size >= m_capacity) {
            if (m_capacity == 0)
                setCapacity(8);
            else
                setCapacity(m_capacity * 2);
        }
        if (m_tail == m_capacity)
            m_tail = 0;
        m_data[m_tail] = value;
        ++m_tail;
        ++m_size;
    }

    void setCapacity(int capacity);
private:

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

class hkbEventQueue : public hkQueue<hkbEvent> {};

class hkbSymbolIdMap : public hkReferencedObject {
public:
    virtual int getExternal(int internalId) const;
};

class hkbEventSequencedData : public hkReferencedObject {
public:
    // nextEvent is a nonnegative cursor into the time-ordered sequence.
    virtual void update(hkbSequence* sequence, const hkbContext& context, float time,
                        hkbEventQueue& eventQueue, hkbSymbolIdMap* variableIdMap,
                        hkbSymbolIdMap* eventIdMap, int& nextEvent);

private:
    struct SequencedEvent {
        hkbEvent m_event;
        float m_time;
    };

    hkArray<SequencedEvent> m_events;
};

// src: PC_PDB_2019 0x141a78c30
void hkbEventSequencedData::update(hkbSequence* sequence, const hkbContext&, float time,
                                   hkbEventQueue& eventQueue, hkbSymbolIdMap*,
                                   hkbSymbolIdMap* eventIdMap, int& nextEvent)
{
    const int eventCount = m_events.getSize();
    if (!eventCount)
        return;

    while (nextEvent < eventCount && time >= m_events[nextEvent].m_time) {
        hkbEvent event(m_events[nextEvent].m_event.getId(), 0, sequence);
        if (eventIdMap)
            event.setId(eventIdMap->getExternal(event.getId()));
        eventQueue.enqueue(event);
        ++nextEvent;
    }
}
}   // namespace f4m_141a78c30

// @f4 0x141a78e80
namespace f4m_141a78e80 {
class hkbSequence;
class hkbEventQueue;

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;

    static int remap(int index, const hkbSymbolIdMap* source, const hkbSymbolIdMap* destination)
    {
        if (source == destination) {
            return index;
        }
        const int externalIndex = source ? source->getExternal(index) : index;
        return destination ? destination->getInternal(externalIndex) : externalIndex;
    }
};

struct hkbVariableValue
{
    int m_value;

    void setReal(float value)
    {
        memcpy(&m_value, &value, sizeof(value));
    }
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue, hkContainerHeapAllocator> m_wordVariableValues;
};

class hkbBehaviorGraph
{
public:
    unsigned char unknownGraphData[0x100];
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    unsigned char unknownPropertyIdMap[8];
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

class hkbCharacter
{
public:
    unsigned char unknownCharacterData[0x80];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const
    {
        return m_behaviorGraph ? m_behaviorGraph : m_character->m_behaviorGraph.val();
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbRealVariableSequencedData : public hkReferencedObject
{
public:
    struct Sample
    {
        float m_time;
        float m_value;
    };

    virtual void update(hkbSequence* sequence, const hkbContext& context, float time, hkbEventQueue& eventQueue,
        hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap* eventIdMap, int& nextSample);

private:
    hkArray<Sample, hkContainerHeapAllocator> m_samples;
    int m_variableIndex;
};

// src: PC_PDB_2019 0x141a78e80
void hkbRealVariableSequencedData::update(hkbSequence*, const hkbContext& context, float time, hkbEventQueue&,
    hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap*, int& nextSample)
{
    const int sampleCount = m_samples.getSize();
    if (sampleCount == 0) {
        return;
    }

    while (nextSample < sampleCount && time >= m_samples[nextSample].m_time) {
        ++nextSample;
    }

    float value;
    if (nextSample == 0) {
        value = m_samples[0].m_value;
    } else if (nextSample == sampleCount) {
        value = m_samples[sampleCount - 1].m_value;
    } else {
        const Sample& before = m_samples[nextSample - 1];
        const Sample& after = m_samples[nextSample];
        const float fraction = (time - before.m_time) / (after.m_time - before.m_time);
        value = (1.0f - fraction) * before.m_value + fraction * after.m_value;
    }

    const hkbSymbolIdMap* graphIdMap = context.getBehaviorGraph()->m_variableIdMap.val();
    const int variableIndex = hkbSymbolIdMap::remap(m_variableIndex, variableIdMap, graphIdMap);
    if (variableIndex != -1) {
        context.getBehaviorGraph()->m_variableValueSet->m_wordVariableValues[variableIndex].setReal(value);
    }
}
}   // namespace f4m_141a78e80
