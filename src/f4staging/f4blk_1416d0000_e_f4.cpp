// src/f4staging/f4blk_1416d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416de5a0
namespace f4m_1416de5a0 {
// Havok: starts a directory walk at one folder, keeping the file system alive while the iterator exists.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,         // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000   // src: Havok
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        new (m_data + m_size) T(t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0100
    hkStringPtr();
    // src: PC_PDB_2019 0x1414b0120
    hkStringPtr(const char* string);
    // src: PC_PDB_2019 0x1414b0180
    hkStringPtr(const hkStringPtr& strRef);
    // src: PC_PDB_2019 0x1414b01c0
    ~hkStringPtr();

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    // Size of the object in the upper half; zero marks an object that is not reference counted.
    uint16_t getMemorySizeAndFlags() const { return m_counts.m_memSizeAndFlags; }

    void addReference() const
    {
        if (getMemorySizeAndFlags() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    // src: reasoned name
    struct Counts {
        uint16_t m_referenceCount;   // src: Havok
        uint16_t m_memSizeAndFlags;  // src: Havok
    };

    union {
        mutable long m_memSizeAndRefCount;  // src: Havok
        Counts m_counts;                    // src: reasoned name
    };
};

// src: Havok (class name)
template <class TYPE>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}

    hkRefPtr(TYPE* e)
    {
        if (e) {
            e->addReference();
        }
        m_pntr = e;
    }

    TYPE* m_pntr;  // src: Havok
};

// src: Havok (class name)
class hkFileSystem : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct TimeStamp {
        TimeStamp() : m_time(0) {}

        uint64_t m_time;  // src: Havok
    };

    // src: Havok (class name)
    struct Entry {
        Entry() : m_fs(0), m_size(-1), m_flags(0) {}

        hkFileSystem* m_fs;   // src: Havok
        hkStringPtr m_path;   // src: Havok
        TimeStamp m_mtime;    // src: Havok
        int64_t m_size;       // src: Havok
        uint32_t m_flags;     // src: Havok
    };

    // src: Havok (class name)
    class Iterator {
    public:
        // src: PC_PDB_2019 0x1416de5a0
        Iterator(hkFileSystem* fs, const char* top, const char* wildcard);

        // src: RTTI (class name)
        struct Impl;

        hkRefPtr<hkFileSystem> m_fs;      // src: Havok
        const char* m_wildcard;           // src: Havok
        hkRefPtr<Impl> m_impl;            // src: Havok
        Entry m_entry;                    // src: Havok
        hkArray<hkStringPtr> m_todo;      // src: Havok
    };
};

// src: PC_PDB_2019 0x1416de5a0
hkFileSystem::Iterator::Iterator(hkFileSystem* fs, const char* top, const char* wildcard)
    : m_fs(fs), m_wildcard(wildcard)
{
    m_todo.pushBack(top);
}
}   // namespace f4m_1416de5a0

// @f4 0x1416de830
namespace f4m_1416de830 {
struct Item8_1416dead0;
struct Object_1416df030;

struct Object3_1416de830;
struct Object_1416de830;
struct Record_1416de830;

void FUN_1416de5a0(Object3_1416de830* iterator, void* source, void* extra, int zero);
bool FUN_1416de6a0(Object3_1416de830* iterator);
void FUN_1416ded10(Object3_1416de830* iterator);
void FUN_1414d7200(void*,Object_1416df030*,int32_t);
void FUN_1414b0180(Item8_1416dead0*,void*);

struct Object3_1416de830 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    void* unk20;    
    uint64_t unk28; 
    uint64_t unk30; 
    uint32_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 

    ~Object3_1416de830() { FUN_1416ded10(this); }
};

struct Record_1416de830 {
    uint64_t unk00; 
    void* unk08;    
    uint64_t unk10; 
    uint64_t unk18; 
    uint32_t unk20; 
};

struct Object_1416de830 {
    Record_1416de830* items;  
    int32_t count;            
    int32_t capacityAndFlags; 
    void* source;             
};

extern uint8_t DAT_14382a4d0;

uint32_t* FUN_1416de830(void* source, uint32_t* result, void* extra, Object_1416de830* collection)
{
    Object3_1416de830 iterator;
    FUN_1416de5a0(&iterator, source, extra, 0);
    collection->source = source;

    while (FUN_1416de6a0(&iterator)) {
        if (collection->count == (collection->capacityAndFlags & 0x3FFFFFFF))
            FUN_1414d7200(&DAT_14382a4d0, (Object_1416df030*)collection, 0x28);

        Record_1416de830* item = &collection->items[collection->count];
        if (item != 0) {
            item->unk00 = iterator.unk18;
            FUN_1414b0180((Item8_1416dead0*)&item->unk08, &iterator.unk20);
            item->unk10 = iterator.unk28;
            item->unk18 = iterator.unk30;
            item->unk20 = iterator.unk38;
        }
        ++collection->count;
    }

    *result = 0;
    return result;
}
}   // namespace f4m_1416de830

// @f4 0x1416de920
namespace f4m_1416de920 {
// src: PC_PDB_2019 (hkStreamReader)
class hkStreamReader : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkBufferedStreamReader)
class hkBufferedStreamReader : public hkStreamReader
{
public:
    hkBufferedStreamReader(hkStreamReader* s, int bufSize);

    hkStreamReader* m_stream;   // 10
    char* m_buf;                // 18
    int m_current;              // 20
    int m_size;                 // 24
    int m_capacity;             // 28
    int m_markPos;              // 2c
    int m_markLimit;            // 30
};

// src: PC_PDB_2019 (hkFileSystem)
class hkFileSystem : public hkReferencedObject
{
public:
    enum OpenFlags
    {
        OPEN_BUFFERED = 1
    };

protected:
    hkStreamReader* _handleFlags(hkStreamReader* sr, OpenFlags flags);
};

// src: PC_PDB_2019 0x1416de920
hkStreamReader* hkFileSystem::_handleFlags(hkStreamReader* sr, OpenFlags flags)
{
    if (sr && (flags & OPEN_BUFFERED))
    {
        hkStreamReader* buffered = new hkBufferedStreamReader(sr, 0x4000);
        sr->removeReference();
        sr = buffered;
    }
    return sr;
}
}   // namespace f4m_1416de920

// @f4 0x1416de9c0
namespace f4m_1416de9c0 {
class hkStreamReader;

// Havok 2014.1 hkBufferedStreamWriter.h
class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(hkStreamWriter* s, int bufSize = 4096);
    ~hkBufferedStreamWriter();
    virtual int write(const void* buf, int nbytes);
    virtual void flush();
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;
    virtual hkBool isBuffered() const;

protected:
    hkStreamWriter* m_stream;
    char* m_buf;
    int m_bufSize;
    int m_bufCapacity;
    hkBool m_ownBuffer;
};

// Havok 2014.1 hkFileSystem.h
class hkFileSystem : public hkReferencedObject
{
public:
    enum OpenFlags
    {
        OPEN_BUFFERED = 1,
        OPEN_TRUNCATE = 2,
        OPEN_DEFAULT_READ = OPEN_BUFFERED,
        OPEN_DEFAULT_WRITE = OPEN_BUFFERED | OPEN_TRUNCATE
    };

protected:
    hkStreamReader* _handleFlags(hkStreamReader* sr, OpenFlags flags);
    hkStreamWriter* _handleFlags(hkStreamWriter* sw, OpenFlags flags);
};

// Wraps the writer in a buffered writer when OPEN_BUFFERED is set.
// src: PC_PDB_2019 0x1416de9c0
hkStreamWriter* hkFileSystem::_handleFlags(hkStreamWriter* sw, OpenFlags flags)
{
    if (sw && (flags & OPEN_BUFFERED))
    {
        hkStreamWriter* buffered = new hkBufferedStreamWriter(sw);
        sw->removeReference();
        sw = buffered;
    }
    return sw;
}
}   // namespace f4m_1416de9c0

// @f4 0x1416dea60
namespace f4m_1416dea60 {
// hkArrayUtil::constructWithCopy<hkFileSystem::Entry>: copy-constructs n entries from one.
// src: symbol map (signature from the claim; the specialisation for non-POD types)

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& strRef);

    const char* m_stringAndFlag;
};

class hkFileSystem
{
public:
    struct Entry
    {
        hkFileSystem* m_fs;
        hkStringPtr m_path;
        int64_t m_mtime;
        int64_t m_size;
        int m_flags;
    };
};

namespace hkTrait
{
    template <int VALUE>
    struct TraitBool
    {
    };
}

class hkArrayUtil
{
public:
    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

template <>
void hkArrayUtil::constructWithCopy<hkFileSystem::Entry>(hkFileSystem::Entry* t, int n,
                                                          const hkFileSystem::Entry& tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkFileSystem::Entry(tcopy);
}
}   // namespace f4m_1416dea60
