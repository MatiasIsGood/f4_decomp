// src/f4staging/f4blk_141a70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141a783c0
namespace f4m_141a783c0 {
// src: PC_PDB_2019 0x141a783c0

class hkStreamWriter;
typedef unsigned char hkUint8;

struct LocalResult
{
    int m_enum;
    LocalResult() {}
    LocalResult& operator=(int e) { m_enum = e; return *this; }
};

struct AllocLike
{
    void* m_vtable;
};

extern "C" AllocLike DAT_14382a4c8;
extern "C" AllocLike DAT_14382a4d0;

typedef void (__fastcall *FreeFn)(void* self, void* p, int nbytes);

struct hkByteArray
{
    hkUint8* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkByteArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    ~hkByteArray()
    {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            FreeFn freeFn = (FreeFn)((void**)DAT_14382a4d0.m_vtable)[4];
            freeFn(&DAT_14382a4d0, m_data, cap & 0x3fffffff);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    hkUint8* begin() const { return m_data; }
    int getSize() const { return m_size; }
};

struct hkStringBufLocal
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_inline[128];

    hkStringBufLocal()
    {
        m_data = m_inline;
        m_capacityAndFlags = 0x80000080;
        m_size = 1;
        m_inline[0] = 0;
    }

    ~hkStringBufLocal()
    {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            FreeFn freeFn = (FreeFn)((void**)DAT_14382a4c8.m_vtable)[4];
            freeFn(&DAT_14382a4c8, m_data, cap & 0x3fffffff);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    int getLength() const { return m_size - 1; }
    const char* cString() const { return m_data; }
};

extern "C" int  FUN_1416549e0(const char* s);
extern "C" void FUN_14175c1a0(void* self, const char* fmt, ...);
extern "C" void FUN_1417c58a0(void* self);
extern "C" void FUN_1417c5950(void* self, unsigned char v);
extern "C" void FUN_1417c59b0(void* self, unsigned short v);
extern "C" void FUN_1417c59e0(void* self, unsigned int v);
extern "C" int  FUN_1417c5ea0(void* self, const void* p, int len);
extern "C" void FUN_141a90cf0(void* self, hkStreamWriter* w);
extern "C" void FUN_141a90e20(void* self, hkByteArray* buf);

extern "C" int DAT_14383f1a0;
extern "C" int DAT_14383f1a4;

struct hkDisplaySerializeOStream
{
    void* m_slots[4];
    ~hkDisplaySerializeOStream() { FUN_1417c58a0(this); }
};

LocalResult FUN_141a783c0(hkStreamWriter* connection)
{
    hkByteArray rawData;
    hkDisplaySerializeOStream commandStream;
    FUN_141a90e20(&commandStream, &rawData);

    FUN_1417c5950(&commandStream, 0x90);
    FUN_1417c59e0(&commandStream, DAT_14383f1a0);
    FUN_1417c59e0(&commandStream, DAT_14383f1a4);

    int platformLen = FUN_1416549e0("PC_64");
    if (platformLen > 0xffff) platformLen = 0xffff;
    FUN_1417c59b0(&commandStream, (unsigned short)platformLen);
    FUN_1417c5ea0(&commandStream, "PC_64", platformLen);

    hkStringBufLocal compilerInfo;
    FUN_14175c1a0(&compilerInfo, "%s:%i", "MSVC", 1700);
    int compilerLen = compilerInfo.getLength();
    if (compilerLen > 0xffff) compilerLen = 0xffff;
    FUN_1417c59b0(&commandStream, (unsigned short)compilerLen);
    FUN_1417c5ea0(&commandStream, compilerInfo.cString(), compilerLen);

    hkDisplaySerializeOStream connectionStream;
    FUN_141a90cf0(&connectionStream, connection);
    FUN_1417c59e0(&connectionStream, (unsigned int)rawData.getSize());
    FUN_1417c5ea0(&connectionStream, rawData.begin(), rawData.getSize());

    LocalResult result;
    result = 0;
    return result;
}
}   // namespace f4m_141a783c0

// @f4 0x141a785a0
namespace f4m_141a785a0 {
class hkStreamWriter;

struct hkResult
{
    hkResult(int e = 0) : m_enum(e) {}
    ~hkResult() throw() {}
    int m_enum;
};

class hkOArchive
{
public:
    virtual ~hkOArchive();
    void FUN_1417c5950(unsigned char value);
    void FUN_1417c5a10(unsigned int value);
    char pad08[0x18];
};

class hkDisplaySerializeOStream : public hkOArchive
{
public:
    hkDisplaySerializeOStream(hkStreamWriter* sw);
};

class hkVersionReporter
{
public:
    static hkResult sendStructureLayout(hkStreamWriter* connection);
};

extern unsigned char DAT_143830bfc;
extern unsigned char DAT_143830bfd;
extern unsigned char DAT_143830bfe;
extern unsigned char DAT_143830bff;

// src: PC_PDB_2019 0x141a785a0
hkResult hkVersionReporter::sendStructureLayout(hkStreamWriter* connection)
{
    hkDisplaySerializeOStream commandStream(connection);
    commandStream.FUN_1417c5a10(5);
    commandStream.FUN_1417c5950(0x91);
    commandStream.FUN_1417c5950(DAT_143830bfc);
    commandStream.FUN_1417c5950(DAT_143830bfd);
    commandStream.FUN_1417c5950(DAT_143830bfe);
    commandStream.FUN_1417c5950(DAT_143830bff);
    return hkResult(0);
}
}   // namespace f4m_141a785a0

// @f4 0x141a78a10
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a78a10 {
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
class hkbEventSender;
// An event.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(const hkbEventBase& e) : m_id(e.m_id), m_payload(e.m_payload) {}
    int m_id;
    hkbEventPayload* m_payload;
};
// An event with the object that sent it.  src: modding community (Buffout 4 PDB)
class hkbEvent : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEvent(const hkbEvent& e) : hkbEventBase(e), m_sender(e.m_sender) {}
    hkbEventSender* m_sender;
};
// Sequenced data: values played back over time.  src: PC_PDB_2019 (class name)
class hkbSequencedData : public hkReferencedObject {
public:
    hkbSequencedData(const hkbSequencedData& other) : hkReferencedObject(other) {}
};

// Events sent at given times.  src: PC_PDB_2019 (class name)
class hkbEventSequencedData : public hkbSequencedData {
public:
    // One event and when to send it.  src: PC_PDB_2019 (struct name)
    struct SequencedEvent {
        hkbEvent m_event;   // +00
        float m_time;       // +18
        HK_FORCE_INLINE SequencedEvent(const SequencedEvent& e) : m_event(e.m_event), m_time(e.m_time) {}
    };

    // src: PC_PDB_2019 0x141a78a10
    hkbEventSequencedData(const hkbEventSequencedData& data);

    hkArray<SequencedEvent, hkContainerHeapAllocator> m_events;  // +10
};

// src: PC_PDB_2019 0x141a78a10
hkbEventSequencedData::hkbEventSequencedData(const hkbEventSequencedData& data) : hkbSequencedData(data)
{
    m_events = data.m_events;
}
}   // namespace f4m_141a78a10
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a78d70
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a78d70 {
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
class hkbEventSender;
// An event.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(const hkbEventBase& e) : m_id(e.m_id), m_payload(e.m_payload) {}
    int m_id;
    hkbEventPayload* m_payload;
};
// An event with the object that sent it.  src: modding community (Buffout 4 PDB)
class hkbEvent : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEvent(const hkbEvent& e) : hkbEventBase(e), m_sender(e.m_sender) {}
    hkbEventSender* m_sender;
};
// Sequenced data: values played back over time.  src: PC_PDB_2019 (class name)
class hkbSequencedData : public hkReferencedObject {
public:
    hkbSequencedData(const hkbSequencedData& other) : hkReferencedObject(other) {}
};

// Values of a real variable at given times.  src: PC_PDB_2019 (class name)
class hkbRealVariableSequencedData : public hkbSequencedData {
public:
    // One value and when to set it.  src: PC_PDB_2019 (struct name)
    struct Sample {
        float m_time;    // +00
        float m_value;   // +04
    };

    // src: PC_PDB_2019 0x141a78d70
    hkbRealVariableSequencedData(const hkbRealVariableSequencedData& data);

    hkArray<Sample, hkContainerHeapAllocator> m_samples;  // +10
    int m_variableIndex;                                  // +20
};

// src: PC_PDB_2019 0x141a78d70
hkbRealVariableSequencedData::hkbRealVariableSequencedData(const hkbRealVariableSequencedData& data) :
    hkbSequencedData(data), m_variableIndex(data.m_variableIndex)
{
    m_samples = data.m_samples;
}
}   // namespace f4m_141a78d70
#pragma pop_macro("HK_FORCE_INLINE")
