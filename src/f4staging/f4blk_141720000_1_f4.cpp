// src/f4staging/f4blk_141720000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>

// @f4 0x141721010
namespace f4m_141721010 {
// Reference: saved FNV hkpcharacterstatemanager.cpp eleven-state teardown; packed Havok reference release adapted from original target and local task0007 helper.
struct hkReferencedObject {virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteReferencedObject();union Count {long raw;struct {unsigned short references,size;} words;} count;void RemoveReference(){if(count.words.size){long expected,desired;do{expected=count.raw;desired=(expected&~0xffff)|((expected-1)&0xffff);}while(_InterlockedCompareExchange(&count.raw,desired,expected)!=expected);if((desired&0xffff)==0)DeleteReferencedObject();}}};
struct hkBaseObject {virtual ~hkBaseObject(){}};
// src: original RTTI vtables identify hknpCharacterStateManager -> hkBaseObject.
struct hknpCharacterStateManager:hkBaseObject {void* field8;hkReferencedObject* states[11];virtual ~hknpCharacterStateManager();};
hknpCharacterStateManager::~hknpCharacterStateManager(){for(int i=0;i<11;++i){hkReferencedObject* state=states[i];if(state){state->RemoveReference();states[i]=0;}}}
}   // namespace f4m_141721010

// @f4 0x1417213f0
namespace f4m_1417213f0 {
class BSFixedString {
public:
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const char* entry;
};

class hkbVariableValue;

class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    const BSFixedString& FUN_1416269a0() const;
    hkbVariableValue* GetVariableSlot(const BSFixedString& name) const;

private:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* item) { item->IncRef(); }

    template <class T>
    static void Release(T* item) { item->DecRef(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* replacement = other.ptr;
        T* previous = ptr;
        if (replacement != previous) {
            if (replacement) {
                RefCount::Acquire(replacement);
            }
            ptr = replacement;
            if (previous) {
                RefCount::Release(previous);
            }
        }
        return *this;
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

// The graph must report the slot-lookup tag before either cache can use its slots.
extern const BSFixedString DAT_145b02e50;

// Names registered by BSAnimationGraphVariableCacheNS::InitSDM.
extern const BSFixedString* DAT_145b067e8;
extern uint32_t DAT_145b067f0;

// The thread's active allocation context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class AutoMemoryContext {
public:
    explicit AutoMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemoryContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

// The shared array bases expose their storage but not these member declarations.
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* array);
extern bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t capacity, uint32_t itemSize);
extern void FUN_141b10fc0(BSTArrayBase* array);
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    explicit BSTArray(uint32_t initialCapacity) {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        FUN_141b10d50(this, allocator, initialCapacity, sizeof(T));
    }

    ~BSTArray() {
        Clear(true);
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    bool SetSize(uint32_t newSize);

    template <class Name, class Value>
    uint32_t Add(Name name, Value value);

    uint32_t GetSize() const { return size; }
    uint32_t GetCapacity() const { return capacity; }
    T* GetData() const { return static_cast<T*>(data); }
    T& operator[](uint32_t index) { return GetData()[index]; }

    void Clear(bool releaseStorage) {
        T* items = static_cast<T*>(data);
        if (items) {
            const uint32_t itemCount = size;
            if (itemCount != 0) {
                size_t remaining = itemCount;
                do {
                    items->~T();
                    ++items;
                } while (--remaining != 0);
            }
            if (releaseStorage) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    void Swap(BSTArray& other) {
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
        std::swap(data, other.data);
    }
};

struct AnimVariableCacheInfo {
    BSFixedString name;
    hkbVariableValue* slot;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph>& newGraph);

private:
    BSTArray<AnimVariableCacheInfo> cachedVariables;
    BSTArray<hkbVariableValue*> indexedSlots;
    BSSpinLock* updateLock;
    BSTSmartPointer<BShkbAnimationGraph> graph;
};

// src: shared 1.10.163 symbol map
void BSAnimationGraphVariableCache::SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph>& newGraph) {
    AutoMemoryContext memoryContext(0x73);
    BSAutoLock<BSSpinLock> lock(*updateLock);
    graph = newGraph;
    indexedSlots.SetSize(DAT_145b067f0);

    if (!graph.get()) {
        cachedVariables.Clear(false);
        for (uint32_t i = 0; i < DAT_145b067f0; ++i) {
            indexedSlots[i] = nullptr;
        }
    } else {
        BSTArray<AnimVariableCacheInfo> previous(cachedVariables.GetCapacity());
        cachedVariables.Swap(previous);
        for (uint32_t i = 0; i < previous.GetSize(); ++i) {
            const AnimVariableCacheInfo* previousEntries = previous.GetData();
            BShkbAnimationGraph* activeGraph = graph.get();
            hkbVariableValue* slot = activeGraph->FUN_1416269a0() == DAT_145b02e50
                ? activeGraph->GetVariableSlot(previousEntries[i].name)
                : nullptr;
            cachedVariables.Add<const BSFixedString&, hkbVariableValue*>(previous[i].name, slot);
        }
        for (uint32_t i = 0; i < DAT_145b067f0; ++i) {
            BShkbAnimationGraph* activeGraph = graph.get();
            const BSFixedString& name = DAT_145b067e8[i];
            indexedSlots[i] = activeGraph->FUN_1416269a0() == DAT_145b02e50
                ? activeGraph->GetVariableSlot(name)
                : nullptr;
        }
    }
}
}   // namespace f4m_1417213f0

// @f4 0x141721ce0
namespace f4m_141721ce0 {
class hkbVariableValue {
public:
    int m_value;
};
struct AnimVariableCacheInfo {
    BSFixedString VariableName;
    hkbVariableValue* pVariable;
};
class BShkbAnimationGraph;
// The final tail call passes the graph as its object and writes the float by reference.
extern bool FUN_141626b00(const BShkbAnimationGraph*, const BSFixedString&, float&);
template<> class BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> {
public:
    BShkbAnimationGraph* pPtr;
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
extern bool DAT_14382f3c8;
extern bool FUN_141722320(const AnimVariableCacheInfo&, const char*);
extern hkbVariableValue* FUN_1417217f0(const BSFixedString&, BShkbAnimationGraph&);
extern unsigned FUN_141721990(VariableCache*, const BSFixedString&, hkbVariableValue*);

static __forceinline AnimVariableCacheInfo* FindEntry(VariableCache& cache, const char* name) {
    unsigned found = ~0u;
    const unsigned count = cache.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (FUN_141722320(static_cast<AnimVariableCacheInfo*>(cache.data)[i], name))
            found = i;
    }
    return found == ~0u ? 0 : &static_cast<AnimVariableCacheInfo*>(cache.data)[found];
}

template<class T> bool GetGraphVariableFromCacheHelper(const BSFixedString& name, T& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock);

// src: shared symbol map 0x141721ce0
template<> bool GetGraphVariableFromCacheHelper<float>(const BSFixedString& name, float& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock) {
    bool foundValue = false;
    if (graph.pPtr) {
        bool queryGraph = !DAT_14382f3c8;
        if (cache.capacity > 0 && !queryGraph) {
            const char* key = name.QString();
            AnimVariableCacheInfo* entry = FindEntry(cache, key);
            if (!entry && cache.size < cache.capacity) {
                BSAutoLock<BSSpinLock> guard(lock);
                entry = FindEntry(cache, key);
                if (!entry && cache.size < cache.capacity) {
                    hkbVariableValue* slot = FUN_1417217f0(name, *graph.pPtr);
                    unsigned index = FUN_141721990(&cache, name, slot);
                    entry = &static_cast<AnimVariableCacheInfo*>(cache.data)[index];
                }
            }
            queryGraph = !entry;
            if (entry && entry->pVariable) {
                memcpy(&result, &entry->pVariable->m_value, sizeof(result));
                foundValue = true;
            }
        }
        if (!foundValue && queryGraph)
            foundValue = FUN_141626b00(graph.pPtr, name, result);
    }
    return foundValue;
}
}   // namespace f4m_141721ce0

// @f4 0x141721eb0
namespace f4m_141721eb0 {
class hkbVariableValue {
public:
    int m_value;
};
struct AnimVariableCacheInfo {
    BSFixedString VariableName;
    hkbVariableValue* pVariable;
};
class BShkbAnimationGraph;
// The final tail call passes the graph as its object and writes the bool by reference.
extern bool FUN_141626af0(const BShkbAnimationGraph*, const BSFixedString&, bool&);
template<> class BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> {
public:
    BShkbAnimationGraph* pPtr;
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
extern bool DAT_14382f3c8;
extern bool FUN_141722320(const AnimVariableCacheInfo&, const char*);
extern hkbVariableValue* FUN_1417217f0(const BSFixedString&, BShkbAnimationGraph&);
extern unsigned FUN_141721990(VariableCache*, const BSFixedString&, hkbVariableValue*);

static __forceinline AnimVariableCacheInfo* FindEntry(VariableCache& cache, const char* name) {
    unsigned found = ~0u;
    const unsigned count = cache.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (FUN_141722320(static_cast<AnimVariableCacheInfo*>(cache.data)[i], name))
            found = i;
    }
    return found == ~0u ? 0 : &static_cast<AnimVariableCacheInfo*>(cache.data)[found];
}

template<class T> bool GetGraphVariableFromCacheHelper(const BSFixedString& name, T& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock);

// src: shared symbol map 0x141721eb0
template<> bool GetGraphVariableFromCacheHelper<bool>(const BSFixedString& name, bool& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock) {
    bool foundValue = false;
    if (graph.pPtr) {
        bool queryGraph = !DAT_14382f3c8;
        if (cache.capacity > 0 && !queryGraph) {
            const char* key = name.QString();
            AnimVariableCacheInfo* entry = FindEntry(cache, key);
            if (!entry && cache.size < cache.capacity) {
                BSAutoLock<BSSpinLock> guard(lock);
                entry = FindEntry(cache, key);
                if (!entry && cache.size < cache.capacity) {
                    hkbVariableValue* slot = FUN_1417217f0(name, *graph.pPtr);
                    unsigned index = FUN_141721990(&cache, name, slot);
                    entry = &static_cast<AnimVariableCacheInfo*>(cache.data)[index];
                }
            }
            queryGraph = !entry;
            if (entry && entry->pVariable) {
                result = entry->pVariable->m_value != 0;
                foundValue = true;
            }
        }
        if (!foundValue && queryGraph)
            foundValue = FUN_141626af0(graph.pPtr, name, result);
    }
    return foundValue;
}
}   // namespace f4m_141721eb0
