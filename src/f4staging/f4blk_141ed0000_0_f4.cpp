// src/f4staging/f4blk_141ed0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed0330
namespace f4m_141ed0330 {
// src: Havok 2014.1.0 SDK (Common/Base/Container/LocalArray/hkLocalArray.h, hkLocalArray)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : nullptr);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbNode;
struct hkbSyncVariableSetup;
class hkbEvent;

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.h, hkbNodeType)
enum hkbNodeType
{
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH,
    HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR,
    HKB_NODE_TYPE_BLENDER_GENERATOR,
    HKB_NODE_TYPE_CLIP_GENERATOR
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNodeInfo.h, hkbNodeChildInfo)
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbBindable.h, hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

    void* m_variableBindingSet;   // 0x10
    hkArray<hkbBindable*> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.h, hkbNode)
class hkbNode : public hkbBindable
{
public:
    enum GetChildrenFlagBits
    {
        FLAG_ACTIVE_ONLY = 0x1,
        FLAG_GENERATORS_ONLY = 0x2,
        FLAG_IGNORE_REFERENCED_BEHAVIORS = 0x4
    };
    typedef int GetChildrenFlags;

    struct ChildrenInfo
    {
        ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos);

        hkArray<hkbNodeChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, const hkbEvent e);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(GetChildrenFlags flags);
    virtual void getChildren(GetChildrenFlags flags, ChildrenInfo& childrenInfo);

    hkbNodeType getType() const { return m_type; }

    hkUlong m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkUint16 m_id;   // 0x40
    hkInt8 m_cloneState;   // 0x42
    hkEnum<hkbNodeType, hkUint8> m_type;   // 0x43
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Node/hkbNode.inl, hkbNode::ChildrenInfo)
__forceinline hkbNode::ChildrenInfo::ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos)
    : m_childInfos(childInfos)
{
}

class hkbGenerator : public hkbNode
{
};

class hkbClipGenerator : public hkbGenerator
{
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Character/hkbCharacter.h, hkbCharacter); offsets from the PDB layout
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }

    hkArray<hkbCharacter*> m_nearbyCharacters;   // 0x10
    hkUlong m_userData;   // 0x20
    hkInt16 m_currentLod;   // 0x28
    hkInt16 m_numTracksInLod;   // 0x2a
    void* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    void* m_ragdollDriver;   // 0x40
    void* m_ragdollInterface;   // 0x48
    void* m_characterControllerDriver;   // 0x50
    void* m_footIkDriver;   // 0x58
    void* m_handIkDriver;   // 0x60
    void* m_dockingDriver;   // 0x68
    void* m_aiControlDriver;   // 0x70
    void* m_setup;   // 0x78
    hkbBehaviorGraph* m_behaviorGraph;   // 0x80
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Context/hkbContext.h, hkbContext)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const;

    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
};

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Context/hkbContext.inl, hkbContext::getRootBehavior)
__forceinline hkbBehaviorGraph* hkbContext::getRootBehavior() const
{
    return m_rootBehavior != nullptr ? m_rootBehavior : m_character->getBehavior();
}

// src: Havok 2013 (Project Anarchy, Behavior/Behavior/Generator/Docking/hkbDockingGenerator.h)
class hkbDockingGenerator : public hkbGenerator
{
protected:
    hkbClipGenerator* findFirstLeafWardClip(const hkbContext& context, hkbNode* node) const;
};

hkbClipGenerator* hkbDockingGenerator::findFirstLeafWardClip(const hkbContext& context, hkbNode* node) const
{
    hkbNode* nodeClone = context.getRootBehavior()->getNodeClone(node);

    if (nodeClone == nullptr || nodeClone->getType() != HKB_NODE_TYPE_CLIP_GENERATOR)
    {
        const hkbNode::GetChildrenFlags flags = hkbNode::FLAG_ACTIVE_ONLY | hkbNode::FLAG_IGNORE_REFERENCED_BEHAVIORS;
        int maxChildren = nodeClone->getMaxNumChildren(flags);
        hkLocalArray<hkbNodeChildInfo> childInfos(maxChildren);
        hkbNode::ChildrenInfo children(childInfos);
        nodeClone->getChildren(flags, children);

        if (children.m_childInfos.getSize() != 1)
        {
            for (int i = 0; i < children.m_childInfos.getSize(); i++)
            {
                hkbNode* childClone = context.getRootBehavior()->getNodeClone(children.m_childInfos[i].m_node);

                if (childClone != nullptr && childClone->getType() == HKB_NODE_TYPE_CLIP_GENERATOR)
                {
                    return static_cast<hkbClipGenerator*>(childClone);
                }
            }

            return nullptr;
        }

        return findFirstLeafWardClip(context, children.m_childInfos[0].m_node);
    }

    return static_cast<hkbClipGenerator*>(nodeClone);
}
}   // namespace f4m_141ed0330

// @f4 0x141ed0700
namespace f4m_141ed0700 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_referenceCount)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_memSizeAndFlags;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_memSizeAndFlags, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_memSizeAndFlags;     // 0x08
    uint16_t m_referenceCount;      // 0x0a
};

class hkbGenerator : public hkReferencedObject
{
public:
    virtual ~hkbGenerator();

    char pad10[0x88 - 0x10];
};

template <class T>
struct hkRefPtr
{
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkbDockingGenerator : public hkbGenerator
{
public:

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkbDockingGenerator* object = static_cast<hkbDockingGenerator*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_referenceCount == 0xFFFF ? (int)nbytes : object->m_referenceCount);
    }

    void* FUN_141ed0700(uint32_t flags);

    char pad88[0xb8 - 0x88];
    hkRefPtr<hkbGenerator> m_child;     // 0xb8
    char padc0[0xe0 - 0xc0];
};

// src: PC_PDB_2019 0x141ed0700
void* hkbDockingGenerator::FUN_141ed0700(uint32_t flags)
{
    this->hkbDockingGenerator::~hkbDockingGenerator();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141ed0700

// @f4 0x141ed07f0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ed07f0 {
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

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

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
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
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
class hkbNode : public hkbBindable {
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
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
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
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr(const hkStringPtr& strRef);
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const hkStringPtr& string);
    const char* m_stringAndFlag;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};
// One expression and where its result goes.  src: PC_PDB_2019 (struct name)
struct hkbExpressionData {
    enum ExpressionEventMode {
        EVENT_MODE_SEND_ONCE = 0,
        EVENT_MODE_SEND_ON_TRUE = 1,
        EVENT_MODE_SEND_ON_FALSE_TO_TRUE = 2,
        EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE = 3
    };
    HK_FORCE_INLINE hkbExpressionData(const hkbExpressionData& data) :
        m_expression(data.m_expression), m_assignmentVariableIndex(data.m_assignmentVariableIndex),
        m_assignmentEventIndex(data.m_assignmentEventIndex), m_eventMode(data.m_eventMode),
        m_raisedEvent(data.m_raisedEvent), m_wasTrueInPreviousFrame(data.m_wasTrueInPreviousFrame)
    {
    }
    HK_FORCE_INLINE hkbExpressionData& operator=(const hkbExpressionData& data)
    {
        m_expression = data.m_expression;
        m_assignmentVariableIndex = data.m_assignmentVariableIndex;
        m_assignmentEventIndex = data.m_assignmentEventIndex;
        m_eventMode = data.m_eventMode;
        m_raisedEvent = data.m_raisedEvent;
        m_wasTrueInPreviousFrame = data.m_wasTrueInPreviousFrame;
        return *this;
    }
    hkStringPtr m_expression;                                 // +00
    int m_assignmentVariableIndex;                            // +08
    int m_assignmentEventIndex;                               // +0C
    hkEnum<ExpressionEventMode, signed char> m_eventMode;     // +10
    hkBool m_raisedEvent;                                     // +11
    hkBool m_wasTrueInPreviousFrame;                          // +12
};

// The expressions of an expression modifier.  src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141ed07f0
    hkbExpressionDataArray(const hkbExpressionDataArray& that);

    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;  // +10
};

// src: PC_PDB_2019 0x141ed07f0
hkbExpressionDataArray::hkbExpressionDataArray(const hkbExpressionDataArray& that) : hkReferencedObject(that)
{
    m_expressionsData = that.m_expressionsData;
}
}   // namespace f4m_141ed07f0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed0a90
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ed0a90 {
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
class hkbNode : public hkbBindable {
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
// The expressions of an expression modifier.  src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkbExpressionDataArray(const hkbExpressionDataArray& that);
    uint8_t pad10[0x10];
};
class hkbCompiledExpressionSet : public hkReferencedObject {
};

// Evaluates expressions and writes the results to variables or events.  src: PC_PDB_2019 (class name, field names and types of 0x141ed0a90)
class hkbEvaluateExpressionModifier : public hkbModifier {
public:
    // The state of one expression.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct InternalExpressionData {
        uint8_t pad00[2];
    };

    // src: PC_PDB_2019 0x141ed0a90
    hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier& evaluateExpressionMod);

    hkRefPtr<hkbExpressionDataArray> m_expressions;                                  // +58
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;                      // +60
    hkArray<InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;  // +68
};

// Copies the evaluateExpressionModifier with its own copy of the expressions.  src: PC_PDB_2019 0x141ed0a90
hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier& evaluateExpressionMod) :
    hkbModifier(evaluateExpressionMod), m_compiledExpressionSet(evaluateExpressionMod.m_compiledExpressionSet)
{
    // The game sets the second bit of the node's user data here.  src: reasoned
    m_userData |= 2;
    m_expressions.setAndDontIncrementRefCount(new hkbExpressionDataArray(*evaluateExpressionMod.m_expressions));
}
}   // namespace f4m_141ed0a90
#pragma pop_macro("HK_FORCE_INLINE")
