// src/f4staging/f4blk_141750000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14175b1d0
namespace f4m_14175b1d0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* DAT_145b06b68;

// Havok 2014.1 hkThread.h
class hkThread
{
public:
    static hkUint64 getMyThreadId();
};

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && DAT_145b06b68);
    }

protected:
    void markForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b1d0
void hkMultiThreadCheck::markForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(DAT_145b06b68);

    hkUint32 threadId = hkUint32(hkThread::getMyThreadId());

    // a write mark pushes a one bit
    m_markCount++;
    m_markBitStack = hkUint16((m_markBitStack << 1) | 1);
    if (m_threadId == hkUint32(UNMARKED))
    {
        m_threadId = threadId;
    }
}
}   // namespace f4m_14175b1d0

// @f4 0x14175b240
namespace f4m_14175b240 {

// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* DAT_145b06b68;

// Havok 2014.1 hkThread.h
class hkThread
{
public:
    static hkUint64 getMyThreadId();
};

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && DAT_145b06b68);
    }

protected:
    bool isMarkedForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b240
bool hkMultiThreadCheck::isMarkedForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return true;
    }
    hkCriticalSectionLock lock(DAT_145b06b68);
    hkUint32 threadId = hkUint32(hkThread::getMyThreadId());
    if (m_threadId == threadId)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14175b240

// @f4 0x14175b3b0
namespace f4m_14175b3b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];
};
class hkStringBuf {
public:
    hkStringBuf(const char* s);
    int indexOf(const char* s, int startIndex = 0, int endIndex = 0x7fffffff) const;
    int lastIndexOf(const char* s, int startIndex = 0, int endIndex = 0x7fffffff) const;
    void chompStart(int n);
    hkStringBuf& operator+=(const char* other);
    const char* cString() const { return m_string.m_data; }
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};
extern const char DAT_142c4bc50[];   // path separator string
void _printStackTrace(const char* text, void* context);

// src: PC_PDB_2019 0x14175b3b0
void _printStackTrace(const char* text, void* context) {
    hkStringBuf& out = *static_cast<hkStringBuf*>(context);
    hkStringBuf s(text);
    if (s.indexOf("Cannot find symbol") == -1) {
        int i = s.lastIndexOf(DAT_142c4bc50);
        if (i != -1)
            s.chompStart(i + 1);
        out += s.cString();
    }
}
}   // namespace f4m_14175b3b0

// @f4 0x14175b610
namespace f4m_14175b610 {
struct hkSingletonInitNode
{
    const char* m_name;
    void* m_createFunc;
    hkSingletonInitNode* m_next;
    void** m_value;
};

struct hkStringMapOperations
{
    uint8_t dummy;
};

void FUN_1417c88c0(void*, hkStringMapOperations);
void FUN_1417c8910(void*);
hkSingletonInitNode* FUN_1417c8e30(void*, const char*, uint64_t);
void FUN_1417c8ee0(void*, const char*, const hkSingletonInitNode*);

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int m_capacity;
    int m_pad;

    hkCachedHashMap(hkStringMapOperations ops = hkStringMapOperations())
    {
        FUN_1417c88c0(this, ops);
    }
    ~hkCachedHashMap()
    {
        FUN_1417c8910(this);
    }
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void FUN_14175b610(hkSingletonInitNode* dstBase, const hkSingletonInitNode* srcBase)
{
    hkCachedHashMap srcNodeFromName;
    if (srcBase != 0)
    {
        do
        {
            FUN_1417c8ee0(&srcNodeFromName, srcBase->m_name, srcBase);
            srcBase = srcBase->m_next;
        } while (srcBase != 0);
    }
    if (dstBase != 0)
    {
        do
        {
            hkSingletonInitNode* s = FUN_1417c8e30(&srcNodeFromName, dstBase->m_name, 0);
            if (s != 0)
            {
                *dstBase->m_value = *s->m_value;
                if (*dstBase->m_value != 0)
                {
                    HkAddReference(*dstBase->m_value);
                }
            }
            dstBase = dstBase->m_next;
        } while (dstBase != 0);
    }
}
}   // namespace f4m_14175b610

// @f4 0x14175b6e0
namespace f4m_14175b6e0 {
typedef uint64_t hkUlong;

struct hkContainerHeapAllocator
{
};

struct hkStringMapOperations
{
};

template <typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    // src: PC_PDB_2019 0x1417c88c0
    hkCachedHashMap(OPS ops);
    // src: PC_PDB_2019 0x1417c8910
    ~hkCachedHashMap();
    // src: PC_PDB_2019 0x1417c8ee0
    void insert(hkUlong key, hkUlong val);
    // src: PC_PDB_2019 0x1417c8e30
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    // src: PC_PDB_2019 0x14175b800
    hkStringMap() : m_map(hkStringMapOperations()) {}

    void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

    V getWithDefault(const char* key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

private:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    // src: PC_PDB_2019 0x140026ed0
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const; // src: reasoned name

    // src: PC_PDB_2019 0x1400273b0
    void removeReference() const
    {
        if (uint16_t(m_memSizeAndRefCount >> 16) != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), long(newValue), long(oldValue))) != oldValue);
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

protected:
    // src: PC_PDB_2019 0x1414ba340
    virtual void deleteThisReferencedObject() const;

    mutable uint32_t m_memSizeAndRefCount;
};

struct hkSingletonInitNode
{
    const char* m_name;
    void* m_createFunc;
    hkSingletonInitNode* m_next;
    hkReferencedObject** m_value;

    // src: PC_PDB_2019 0x14175b6e0
    static void depopulate(hkSingletonInitNode* dstNodes, const hkSingletonInitNode* srcNodes);
};

// src: PC_PDB_2019 0x14175b6e0
void hkSingletonInitNode::depopulate(hkSingletonInitNode* dstNodes, const hkSingletonInitNode* srcNodes)
{
    hkStringMap<const hkSingletonInitNode*> srcMap;
    for (const hkSingletonInitNode* src = srcNodes; src != 0; src = src->m_next)
    {
        srcMap.insert(src->m_name, src);
    }
    for (hkSingletonInitNode* dst = dstNodes; dst != 0; dst = dst->m_next)
    {
        if (srcMap.getWithDefault(dst->m_name, 0))
        {
            if (*dst->m_value)
            {
                (*dst->m_value)->removeReference();
            }
            *dst->m_value = 0;
        }
    }
}
}   // namespace f4m_14175b6e0
