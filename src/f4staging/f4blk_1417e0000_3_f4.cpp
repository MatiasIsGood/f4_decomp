// src/f4staging/f4blk_1417e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417e32b0
namespace f4m_1417e32b0 {
// Twin of 0x1417e3080 (Reader::readObjectIntoValue<hkDataArray::Value>, same unit): this address has no PDB name;
// it is the hkDataObject::Value instantiation of the same template (the value is an object member handle and the
// pending reference goes to the second array).
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    // vtable slots 1-22: not used here, names unknown (no Havok 2014 serialize headers)
    virtual void reserved01(); virtual void reserved02(); virtual void reserved03(); virtual void reserved04();
    virtual void reserved05(); virtual void reserved06(); virtual void reserved07(); virtual void reserved08();
    virtual void reserved09(); virtual void reserved10(); virtual void reserved11(); virtual void reserved12();
    virtual void reserved13(); virtual void reserved14(); virtual void reserved15(); virtual void reserved16();
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22();
    // slot 23 (+0xb8): store an object into the member named by the handle
    virtual void assign(const void* handle, hkDataObjectImpl* value);
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataArray_Value { public: void* m_impl; int m_index; };
class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    const void* m_handle;
    void operator=(const hkDataObject& obj) const { m_impl->assign(m_handle, obj.m_impl); }
};
class hkDataClassImpl;
class hkIArchive {
public:
    void readArrayGeneric(void*, int, int);
    unsigned char read8() {
        unsigned char byte;
        readArrayGeneric(&byte, 1, 1);
        return byte;
    }
    void* m_stream;
    char archiveState[0x10];
};
namespace {
struct PendingReferences {
    hkArray<hkDataArray_Value> m_arrayValues;
    hkArray<hkDataObject_Value> m_objectValues;
    void add(hkDataObject_Value value) { m_objectValues.pushBack(value); }
    static void* operator new(size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
class Reader {
public:
    int m_version;
    hkIArchive m_archive;
    char stringAndClassTables[0x60 - 0x20];
    hkArray<hkDataObject> m_rememberedObjects;
    hkPointerMap<int,PendingReferences*> m_pending;
    hkDataObject FUN_1417e6fa0(int, const hkDataClassImpl*);
    // __forceinline: the game inlines this packed-int reader into each readObjectIntoValue (as in the matched twin 0x1417e3080)
    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        return negative ? -static_cast<int>(magnitude) : static_cast<int>(magnitude);
    }
    template<class Value> void readObjectIntoValue(Value value);
};
// src: inferred (no PDB name at 0x1417e32b0), twin of PC_PDB_2019 0x1417e3080
template<> void Reader::readObjectIntoValue<hkDataObject_Value>(hkDataObject_Value value) {
    if (m_version >= 2) {
        int id = readInt();
        if (id < m_rememberedObjects.getSize()) {
            value = m_rememberedObjects[id];
        } else {
            hkPointerMap<int, PendingReferences*>::Iterator where = m_pending.findOrInsertKey(id, 0);
            PendingReferences* pending = m_pending.getValue(where);
            if (!pending) {
                pending = new PendingReferences;
                m_pending.setValue(where, pending);
            }
            pending->add(value);
        }
    } else {
        hkDataObject obj = FUN_1417e6fa0(0, 0);
        value = obj;
    }
}
}
}   // namespace f4m_1417e32b0

// @f4 0x1417e3720
namespace f4m_1417e3720 {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* oldCur = m_cur;
        void* nextCur = static_cast<char*>(oldCur) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end)
        {
            m_cur = nextCur;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int numBytes);
};

// The thread-local memory router index.
extern unsigned long DAT_145b02960;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct _hkDataObject_MemberHandle;

// src: PC_PDB_2019 0x1417e3720
template <>
hkLocalArray<const _hkDataObject_MemberHandle*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const _hkDataObject_MemberHandle*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace f4m_1417e3720

// @f4 0x1417e3880
namespace f4m_1417e3880 {
// src: PC_PDB_2019 0x1417e3880

class hkIArchive;

namespace
{
struct IntReader
{
    IntReader(hkIArchive* archive, int size);

    int m_size;
    hkIArchive* m_archive;
    const hkUint8* m_cur;
    const hkUint8* m_end;
    hkArray<hkUint8, hkContainerTempAllocator> m_buf;
};
}

IntReader::IntReader(hkIArchive* archive, int size)
    : m_size(size)
    , m_archive(archive)
{
    m_buf.setSize(size);
    m_buf.clear();
    m_cur = m_buf.begin();
    m_end = m_buf.end();

}
}   // namespace f4m_1417e3880

// @f4 0x1417e3910
namespace f4m_1417e3910 {
extern "C" const char DAT_142c4bb83[];

class hkStreamReader;

class hkIArchive {
public:
    char pad[0x20];
    hkIArchive(hkStreamReader* sr, hkBool byteSwap);
};

struct Obj_1417e3910 {
    int m_0;
    int m_pad4;
    hkIArchive m_archive;
    void* m_28;
    void* m_30;
    hkArray<void*> m_38;
    hkArray<const char*> m_48;
    int m_58;
    int m_pad5c;
    hkArray<void*> m_60;
    hkPointerMap<const void*, int> m_70;

    Obj_1417e3910(hkStreamReader* sr, void* p);
};

Obj_1417e3910::Obj_1417e3910(hkStreamReader* sr, void* p)
    : m_0(-1)
    , m_archive(sr, false)
    , m_28(p)
    , m_30(0)
    , m_58(0)
{
    m_38.pushBack(0);
    m_48.pushBack(DAT_142c4bb83);
    m_48.pushBack(0);
    m_58 = 2;
}
}   // namespace f4m_1417e3910

// @f4 0x1417e3d80
namespace f4m_1417e3d80 {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long DAT_145b02960;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct _hkDataObject_MemberHandle;

// src: PC_PDB_2019 0x1417e3d80
template <>
hkLocalArray<const _hkDataObject_MemberHandle*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_1417e3d80
