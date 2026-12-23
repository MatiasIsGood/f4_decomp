// src/f4staging/f4blk_141890000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141897170
namespace f4m_141897170 {

// Havok 2014.1 hkBufferedStreamWriter.h
class hkBufferedStreamWriter : public hkStreamWriter
{
	public:
		hkBufferedStreamWriter(hkStreamWriter* s, int bufSize);
		~hkBufferedStreamWriter();
		virtual int write(const void* buf, int nbytes);
		virtual void flush();
		virtual hkBool isOk() const;
		virtual hkBool seekTellSupported() const;
		virtual hkResult seek(int offset, SeekWhence whence);
		virtual int tell() const;
		virtual hkBool isBuffered() const;
		virtual const hkClass* getClassType() const;

	protected:
		hkStreamWriter* m_stream;
		char* m_buf;
		int m_bufSize;
		int m_bufCapacity;
		hkBool m_ownBuffer;
};

// src: PC_PDB_2019 0x141897170
hkBufferedStreamWriter::hkBufferedStreamWriter(hkStreamWriter* s, int bufSize)
	: m_stream(s), m_ownBuffer(true)
{
	if( m_stream )
	{
		m_stream->addReference();
	}
	m_buf = hkAlignedAllocate<char>( 64, bufSize, HK_MEMORY_CLASS_STREAM );
	m_bufSize = 0;
	m_bufCapacity = bufSize;
}
}   // namespace f4m_141897170

// @f4 0x141897f80
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141897f80 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_STATE_MACHINE = 8
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
class hkbEventPayload : public hkReferencedObject {
};
class hkbEventSender;
// An event.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    enum SystemEventIds { EVENT_ID_NULL = -1 };
    HK_FORCE_INLINE hkbEventBase(int id) : m_id(id) {}
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event with the object that sent it.  src: modding community (Buffout 4 PDB)
class hkbEvent : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEvent() : hkbEventBase(EVENT_ID_NULL), m_sender(0) {}
    hkbEventSender* m_sender;
};
class hkbCustomIdSelector : public hkReferencedObject {
};
// The storage of Havok's hash map.  src: modding community (Buffout 4 PDB)
template <typename KEY, typename VAL, typename Allocator = hkContainerHeapAllocator>
class hkMap {
public:
    struct Pair {
        KEY key;
        VAL val;
    };
    HK_FORCE_INLINE hkMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};
// Havok's hash map from pointer-sized keys.  src: modding community (Buffout 4 PDB)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap {
public:
    // Comes from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    hkMap<K, V, Allocator> m_map;
};

// A generator that moves between states on events.  src: PC_PDB_2019 (class name, field names and types of 0x141897f80)
class hkbStateMachine : public hkbGenerator {
public:
    // src: reasoned
    enum StartStateMode { START_STATE_MODE_DEFAULT = 0, START_STATE_MODE_SYNC = 1, START_STATE_MODE_RANDOM = 2, START_STATE_MODE_CHOOSER = 3 };
    // src: reasoned
    enum StateMachineSelfTransitionMode {
        SELF_TRANSITION_MODE_NO_TRANSITION = 0,
        SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE = 1,
        SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE = 2
    };
    struct StateInfo;
    struct TransitionInfoArray;
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;

    hkbStateMachine();

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;                                   // +88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;                                // +A0
    int m_startStateId;                                                                   // +A8
    int m_returnToPreviousStateEventId;                                                   // +AC
    int m_randomTransitionEventId;                                                        // +B0
    int m_transitionToNextHigherStateEventId;                                             // +B4
    int m_transitionToNextLowerStateEventId;                                              // +B8
    int m_syncVariableIndex;                                                              // +BC
    int m_currentStateId;                                                                 // +C0
    hkBool m_wrapAroundStateId;                                                           // +C4
    char m_maxSimultaneousTransitions;                                                    // +C5
    hkEnum<StartStateMode, signed char> m_startStateMode;                                 // +C6
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;             // +C7
    hkBool m_isActive;                                                                    // +C8
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;                               // +D0
    TransitionInfoArray* m_wildcardTransitions;                                           // +E0
    hkPointerMap<int, int, hkContainerHeapAllocator>* m_stateIdToIndexMap;                // +E8
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;          // +F0
    hkArray<unsigned char, hkContainerHeapAllocator> m_transitionFlags;                   // +100
    hkArray<unsigned char, hkContainerHeapAllocator> m_wildcardTransitionFlags;           // +110
    hkArray<DelayedTransitionInfo, hkContainerHeapAllocator> m_delayedTransitions;        // +120
    float m_timeInState;                                                                  // +130
    float m_lastLocalTime;                                                                // +134
    int m_previousStateId;                                                                // +138
    int m_nextStartStateIndexOverride;                                                    // +13C
    hkBool m_stateOrTransitionChanged;                                                    // +140
    hkBool m_echoNextUpdate;                                                              // +141
    hkBool m_hasEventlessWildcardTransitions;                                             // +142
    unsigned short m_sCurrentStateIndexAndEntered;                                        // +144
};

// Makes an empty state machine.
// src: PC_PDB_2019 0x141897f80
hkbStateMachine::hkbStateMachine() :
    hkbGenerator(HKB_NODE_TYPE_STATE_MACHINE), m_startStateId(0), m_returnToPreviousStateEventId(hkbEventBase::EVENT_ID_NULL),
    m_randomTransitionEventId(hkbEventBase::EVENT_ID_NULL), m_transitionToNextHigherStateEventId(hkbEventBase::EVENT_ID_NULL),
    m_transitionToNextLowerStateEventId(hkbEventBase::EVENT_ID_NULL), m_syncVariableIndex(-1), m_currentStateId(0),
    m_wrapAroundStateId(true), m_maxSimultaneousTransitions(32), m_startStateMode(START_STATE_MODE_DEFAULT),
    m_selfTransitionMode(SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE), m_isActive(false),
    m_wildcardTransitions(0), m_stateIdToIndexMap(0), m_timeInState(0.0f), m_lastLocalTime(0.0f), m_previousStateId(0),
    m_nextStartStateIndexOverride(-1), m_stateOrTransitionChanged(false), m_echoNextUpdate(false),
    m_hasEventlessWildcardTransitions(false), m_sCurrentStateIndexAndEntered(0)
{
    m_stateIdToIndexMap = new hkPointerMap<int, int, hkContainerHeapAllocator>();
}
}   // namespace f4m_141897f80
#pragma pop_macro("HK_FORCE_INLINE")
