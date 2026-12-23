// src/f4staging/f4blk_141890000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141898120
namespace f4m_141898120 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0);
}

class hkBool
{
public:
    unsigned char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool value) : m_bool(value) {}
    __forceinline hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    __forceinline void operator=(bool value) { m_bool = value; }
    __forceinline void operator=(const hkBool& other) { m_bool = other.m_bool; }
    __forceinline operator bool() const { return m_bool != 0; }
};

enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    static void _reserveMore(hkMemoryAllocator&, void*, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};

template<class T>
class hkRefPtr
{
public:
    T* m_ptr;
    __forceinline hkRefPtr() : m_ptr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr) m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T* operator->() const { return m_ptr; }
    __forceinline T* val() const { return m_ptr; }

    __forceinline void operator=(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = other.m_ptr;
    }
    __forceinline void operator=(T* pointer)
    {
        if (pointer) pointer->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity) : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline hkResult _reserve(hkMemoryAllocator& allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator& allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator& allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator&, const T*, int);

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    static __forceinline void copy(T* destination, const T* source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

protected:
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator,
        const hkArrayBase& other, hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& other, hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize) commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}
    __forceinline void pushBack(const T& value)
    {
        if (this->m_size == (this->m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(this), this, sizeof(T));
        this->m_data[this->m_size++] = value;
    }
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }

};


extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int);
    virtual void blockFree(void*, int);
    __forceinline void* fastBlockAlloc(int size)
    {
        char* memory = static_cast<char*>(m_cur);
        char* next = memory + size;
        if (size <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return memory;
        }
        return allocateFromNewSlab(size);
    }
    __forceinline void fastBlockFree(void* memory, int size)
    {
        int alignedSize = (size + 15) & ~15;
        if (size <= m_slabSize && static_cast<char*>(memory) + alignedSize == m_cur && m_firstNonLifoEnd != memory)
            m_cur = memory;
        else
            slowBlockFree(memory, alignedSize);
    }
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*, int);
protected:
    void* allocateFromNewSlab(int);
    void slowBlockFree(void*, int);
public:
    class Implementation;
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }
    __forceinline hkMemoryAllocator& heap() { return *m_heap; }
    static void easyFree(hkMemoryAllocator&, void*);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

extern void* FUN_1416550a0(void*, const void*, int);

template<class T> __forceinline void hkDeallocateStack(T* memory, int count)
{
    int bytes = (count * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
    stack.fastBlockFree(memory, bytes);
}

template<class T> class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        if (capacity != 0)
        {
            hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
            this->m_data = static_cast<T*>(stack.fastBlockAlloc(
                (capacity * static_cast<int>(sizeof(T)) + 127) & ~127));
        }
        else
            this->m_data = 0;
        this->m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
static_assert(sizeof(hkLocalArray<void*>) == 32, "local array size");
template<class T, class Storage> class hkEnum
{
public:
    Storage m_storage;
};
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
    virtual ~hkbBindable();
};
static_assert(sizeof(hkbBindable) == 48, "bindable size");
class hkbNodeInfo;
enum hkbNodeType { NODE_TYPE_INVALID };
class hkbNode : public hkbBindable
{
public:
    enum CloneState { CLONE_STATE_DEFAULT };
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;
    virtual ~hkbNode();
protected:
    hkbNode(const hkbNode&);
};
static_assert(sizeof(hkbNode) == 80, "node size");
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask;
    int m_numBones;
    hkbGeneratorPartitionInfo();
};
static_assert(sizeof(hkbGeneratorPartitionInfo) == 40, "partition info size");
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
    virtual ~hkbGenerator();
protected:
    __forceinline hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
};
static_assert(sizeof(hkbGenerator) == 136, "generator size");
class hkbEventPayload;
class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    __forceinline hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}
};
static_assert(sizeof(hkbEvent) == 24, "event size");
class hkbCustomIdSelector : public hkReferencedObject {};
class hkbStateListener : public hkReferencedObject {};
class hkbBehaviorGraph
{
public:
    hkbStateListener* getOrCreateStateListenerClone(hkbStateListener*);
};
template<class Key, class Value, class Allocator = hkContainerHeapAllocator> class hkPointerMap;
class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray : public hkReferencedObject {};
    class EventPropertyArray;
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkbStateListener*> m_listeners;
        TransitionInfoArray* m_transitions;
        EventPropertyArray* m_enterNotifyEvents;
        EventPropertyArray* m_exitNotifyEvents;
        hkbGenerator* m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
        hkBool m_hasEventlessTransitions;
        static __forceinline void* operator new(size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        friend class hkbStateMachine;
    private:
        StateInfo(const StateInfo&, const hkLocalArray<hkbStateListener*>&);
    };
    enum StartStateMode { START_STATE_MODE_DEFAULT };
    enum StateMachineSelfTransitionMode { SELF_TRANSITION_MODE_DEFAULT };
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, signed char> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    unsigned short m_sCurrentStateIndexAndEntered;
    virtual ~hkbStateMachine();
protected:
    hkbStateMachine(const hkbStateMachine& sm, hkbBehaviorGraph& rootBehavior);
private:
    void finish();
};
static_assert(sizeof(hkbStateMachine::StateInfo) == 120, "state info size");
static_assert(sizeof(hkbStateMachine) == 328, "state machine size");

template<> hkArray<hkbStateMachine::ActiveTransitionInfo>::~hkArray();
template<> hkArray<hkbStateMachine::DelayedTransitionInfo>::~hkArray();

// src: PC_PDB_2019 0x141898120
hkbStateMachine::hkbStateMachine(const hkbStateMachine& sm, hkbBehaviorGraph& rootBehavior)
    : hkbGenerator(sm), m_currentStateId(0), m_isActive(false),
      m_wildcardTransitions(0), m_stateIdToIndexMap(0),
      m_timeInState(0), m_lastLocalTime(0), m_previousStateId(0),
      m_nextStartStateIndexOverride(-1), m_stateOrTransitionChanged(false),
      m_echoNextUpdate(false)
{
    m_hasEventlessWildcardTransitions = sm.m_hasEventlessWildcardTransitions;
    m_sCurrentStateIndexAndEntered = 0;
    m_eventToSendWhenStateOrTransitionChanges = sm.m_eventToSendWhenStateOrTransitionChanges;
    m_startStateIdSelector = sm.m_startStateIdSelector;
    FUN_1416550a0(&m_startStateId, &sm.m_startStateId, 32);
    m_states.reserveExactly(sm.m_states.getSize());
    for (int index = 0; index < sm.m_states.getSize(); ++index)
    {
        StateInfo* stateInfo = sm.m_states[index];
        int listenerCount = stateInfo->m_listeners.getSize();
        hkLocalArray<hkbStateListener*> clonedListeners(listenerCount);
        clonedListeners.setSize(listenerCount);
        bool hasClonedListeners = false;
        for (int listener = 0; listener < listenerCount; ++listener)
        {
            hkbStateListener* clone = rootBehavior.getOrCreateStateListenerClone(stateInfo->m_listeners[listener]);
            clonedListeners[listener] = clone;
            hasClonedListeners |= clone != 0;
        }
        if (stateInfo->m_variableBindingSet.val() == 0 && !hasClonedListeners)
        {
            stateInfo->addReference();
            m_states.pushBack(stateInfo);
        }
        else
        {
            for (int listener = 0; listener < listenerCount; ++listener)
            {
                if (clonedListeners[listener] == 0)
                {
                    clonedListeners[listener] = stateInfo->m_listeners[listener];
                    clonedListeners[listener]->addReference();
                }
            }
            m_states.pushBack(new StateInfo(*stateInfo, clonedListeners));
        }
    }
    m_wildcardTransitions = sm.m_wildcardTransitions;
    if (m_wildcardTransitions)
        m_wildcardTransitions->addReference();
    finish();
}
}   // namespace f4m_141898120

// @f4 0x1418986f0
namespace f4m_1418986f0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t DAT_145b02960;
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t m_storage[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint8_t m_genData[0x78];
};

class hkbCustomIdSelector : public hkReferencedObject {};

// src: PC_PDB_2019 0x1418986f0
class hkbStateMachine : public hkbGenerator {
public:
    class StateInfo : public hkReferencedObject {};
    class TransitionInfoArray : public hkReferencedObject {};

    struct ActiveTransitionInfo {
        hkReferencedObject* m_transitionEffect;
        uint8_t m_infoData[0x20];
        ~ActiveTransitionInfo();
    };

    struct DelayedTransitionInfo {
        uint8_t m_data[0x18];
    };

    virtual ~hkbStateMachine();

    uint8_t m_eventToSendWhenStateOrTransitionChanges[0x18];
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int32_t m_startStateId;
    int32_t m_returnToPreviousStateEventId;
    int32_t m_randomTransitionEventId;
    int32_t m_transitionToNextHigherStateEventId;
    int32_t m_transitionToNextLowerStateEventId;
    int32_t m_syncVariableIndex;
    int32_t m_currentStateId;
    uint8_t m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    int8_t m_startStateMode;
    int8_t m_selfTransitionMode;
    uint8_t m_isActive;
    hkPodArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_stateIdToIndexMap;
    hkObjectArray<ActiveTransitionInfo> m_activeTransitions;
    hkPodArray<uint8_t> m_transitionFlags;
    hkPodArray<uint8_t> m_wildcardTransitionFlags;
    hkPodArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int32_t m_previousStateId;
    int32_t m_nextStartStateIndexOverride;
    uint8_t m_stateOrTransitionChanged;
    uint8_t m_echoNextUpdate;
    uint8_t m_hasEventlessWildcardTransitions;
    uint16_t m_sCurrentStateIndexAndEntered;
};

// src: PC_PDB_2019 0x1418986f0
hkbStateMachine::~hkbStateMachine() {
    for (int i = 0; i < m_activeTransitions.m_size; ++i) {
        m_activeTransitions.m_data[i].m_transitionEffect->removeReference();
    }
    if (m_states.m_size != 0 && m_states.m_data[0] != 0) {
        m_states.m_data[0]->removeReference();
    }
    for (int i = 1; i < m_states.m_size; ++i) {
        m_states.m_data[i]->removeReference();
    }
    if (m_wildcardTransitions) {
        m_wildcardTransitions->removeReference();
    }
    delete m_stateIdToIndexMap;
}
}   // namespace f4m_1418986f0

// @f4 0x141898d60
namespace f4m_141898d60 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142dba830[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  void beginList(const char *label, const char *first) {
    struct ListCommand : TimerCommand {
      const char *m_first;
    };
    if (m_end < m_capacityMinus16) {
      ListCommand *command = reinterpret_cast<ListCommand *>(m_end);
      command->m_command = label;
      command->m_first = first;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[183];
  hkBool m_stateOrTransitionChanged;
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  hkbEventProperty(const hkbEvent &prop) : m_id(prop.m_id), m_payload(0) {
    setPayload(prop.m_payload);
  }
  ~hkbEventProperty() { setPayload(0); }
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void FUN_14164a090(void *, const hkbEvent &);
class hkbCharacter {
public:
  char m_characterData[128];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbStateMachine : public hkbNode {
public:
  class StateInfo {
  public:
    void onUpdate(const hkbContext &, float, hkbStateMachine &);
  };
  char m_generatorData[56];
  hkbEvent m_eventToSendWhenStateOrTransitionChanges;
  char m_startStateSettings[40];
  hkBool m_isActive;
  hkArray<StateInfo *> m_states;
  char m_transitionData[80];
  float m_timeInState, m_lastLocalTime;
  int m_previousStateId, m_nextStartStateIndexOverride;
  hkBool m_stateOrTransitionChanged, m_echoNextUpdate,
      m_hasEventlessWildcardTransitions;
  unsigned short m_sCurrentStateIndexAndEntered;

private:
  void updateTransitionIntervalsForTime(float);
  void updateActiveTransitions(const hkbContext &);
  bool allowDelayedAbuttedTransition(const hkbBehaviorGraph &, float);
  void updateTransitions(const hkbContext &, int, bool);

public:
  virtual void update(const hkbContext &, float);
};
// src: PC_PDB_2019 0x141898d60
void hkbStateMachine::update(const hkbContext &context, float timestep) {
  hkMonitorStream::getInstance().beginList("LthkbStateMachine::update",
                                           "StstateInfo.onUpdate");
  if (!m_isActive) {
    hkMonitorStream::getInstance().timer(DAT_142dba830);
    return;
  }
  {
    hkbBehaviorGraph &root = *context.root();
    m_states[m_sCurrentStateIndexAndEntered >> 1]->onUpdate(context, timestep,
                                                            *this);
    hkMonitorStream::getInstance().timer("StupdateTransitionIntervalsForTime");
    updateTransitionIntervalsForTime(timestep);
    m_timeInState += timestep;
    hkMonitorStream::getInstance().timer("StupdateActiveTransitions");
    updateActiveTransitions(context);
    hkMonitorStream::getInstance().timer("StallowDelayedAbuttedTransition");
    bool allow = allowDelayedAbuttedTransition(root, timestep);
    hkMonitorStream::getInstance().timer("StupdateTransitions");
    updateTransitions(context, -1, allow);
    hkbEventQueue *queue = context.events();
    if (m_stateOrTransitionChanged) {
      if (m_eventToSendWhenStateOrTransitionChanges.m_id != -1) {
        hkbEventProperty property = m_eventToSendWhenStateOrTransitionChanges;
        hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
        hkbNode *sender = context.root()->getNodeTemplate(this);
        hkbEvent event = {property.m_id, property.m_payload, sender};
        if (map)
          event.m_id = map->getExternalId(property.m_id);
        FUN_14164a090(queue, event);
      }
      root.m_stateOrTransitionChanged = true;
      m_stateOrTransitionChanged = false;
    }
  }
  hkMonitorStream::getInstance().timer(DAT_142dba830);
}
}   // namespace f4m_141898d60
