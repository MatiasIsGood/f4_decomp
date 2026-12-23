// src/f4staging/f4blk_141ed0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed39f0
namespace f4m_141ed39f0 {
struct hkbContext;
struct hkbGeneratorSyncInfo;
struct hkbCharacter;
struct hkbBehaviorGraph;
struct hkbNode;
struct hkbModifier;

struct hkbModifier
{
    uint8_t pad0[0x50];
    char m_enable;
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbContext
{
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;

    hkbBehaviorGraph* getBehaviorGraph() const
    {
        return m_rootBehavior != nullptr ? m_rootBehavior : m_character->m_behaviorGraph;
    }

    hkbCharacter* getCharacter() const
    {
        return m_character;
    }
};

struct hkbBehaviorGraph
{
    uint8_t pad0[0x1ae];
    char m_checkNodeValidity;
};

struct hkbNode
{
    virtual void tag00() = 0;
    virtual void tag01() = 0;
    virtual void tag02() = 0;
    virtual void tag03() = 0;
    virtual void tag04() = 0;
    virtual void tag05() = 0;
    virtual void tag06() = 0;
    virtual void tag07() = 0;
    virtual void tag08() = 0;
    virtual void tag09() = 0;
    virtual void tag10() = 0;
    virtual void tag11() = 0;
    virtual void tag12() = 0;
    virtual bool isValid(hkbCharacter* character, hkStringPtr& errorString) = 0;
    virtual void tag14() = 0;
    virtual void tag15() = 0;
    virtual void tag16() = 0;
    virtual void tag17() = 0;
    virtual void tag18() = 0;
    virtual void tag19() = 0;
    virtual void tag20() = 0;
    virtual void tag21() = 0;
    virtual void tag22() = 0;
    virtual void tag23() = 0;
    virtual void tag24() = 0;
    virtual void modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo) = 0;
};

struct hkbEventDrivenModifier
{
    uint8_t pad0[0x50];
    hkbModifier* m_modifier;
    uint8_t pad60[9];
    char m_isActive;

    virtual void modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo);
};

hkbNode* FUN_14173d880(hkbBehaviorGraph* graph, hkbModifier* modifier);

// src: PC_PDB_2019 0x141ed39f0
void hkbEventDrivenModifier::modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo)
{
    if (m_isActive == 0)
        return;

    if (m_modifier->m_enable == 0)
        return;

    hkbNode* node = FUN_14173d880(context.getBehaviorGraph(), m_modifier);
    hkStringPtr errorString;

    if (context.getBehaviorGraph()->m_checkNodeValidity == 0 || node->isValid(context.getCharacter(), errorString))
        node->modifySyncInfo(context, syncInfo);
}
}   // namespace f4m_141ed39f0

// @f4 0x141ed3d80
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ed3d80 {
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
class hkbEventPayload : public hkReferencedObject {
};
// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(int id) { m_id = id; }
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event as stored in a behavior file.  src: modding community (Buffout 4 PDB)
class hkbEventProperty : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other.m_id) { m_payload = other.m_payload.val(); }
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};
// An event sent when a value enters a range.  src: PC_PDB_2019 (struct name)
struct hkbEventRangeData {
    enum EventRangeMode { EVENT_MODE_SEND_ON_ENTER_RANGE = 0, EVENT_MODE_SEND_WHEN_IN_RANGE = 1 };
    // src: PC_PDB_2019 (bound name)
    hkbEventRangeData(const hkbEventRangeData& other);
    // src: PC_PDB_2019 (bound name)
    hkbEventRangeData& operator=(const hkbEventRangeData& other);
    float m_upperBound;                                 // +00
    hkbEventProperty m_event;                           // +08
    hkEnum<EventRangeMode, signed char> m_eventMode;    // +18
};

// The ranges of an event-driven modifier.  src: PC_PDB_2019 (class name)
class hkbEventRangeDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141ed3d80
    hkbEventRangeDataArray(const hkbEventRangeDataArray& dataArray);

    hkArray<hkbEventRangeData, hkContainerHeapAllocator> m_eventData;  // +10
};

// src: PC_PDB_2019 0x141ed3d80
hkbEventRangeDataArray::hkbEventRangeDataArray(const hkbEventRangeDataArray& dataArray) : hkReferencedObject(dataArray)
{
    m_eventData = dataArray.m_eventData;
}
}   // namespace f4m_141ed3d80
#pragma pop_macro("HK_FORCE_INLINE")
