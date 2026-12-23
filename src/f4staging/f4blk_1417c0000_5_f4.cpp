// src/f4staging/f4blk_1417c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x1417c5660
namespace f4m_1417c5660 {

class hkStreamReader;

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

    virtual hkRefNew<hkStreamReader> openReader(const char* name, OpenFlags flags = OPEN_DEFAULT_READ) = 0;
    virtual hkRefNew<hkStreamWriter> openWriter(const char* name, OpenFlags flags = OPEN_DEFAULT_WRITE) = 0;
};

extern hkFileSystem* DAT_145b03138;   // hkSingleton<hkFileSystem>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(const char* filename, hkBool byteswap);
    virtual ~hkOArchive();

protected:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// Opens the named file for writing through the file system singleton.
// src: PC_PDB_2019 0x1417c5660
hkOArchive::hkOArchive(const char* filename, hkBool byteswap)
    : m_byteSwap(byteswap)
{
    m_writer = DAT_145b03138->openWriter(filename);
}
}   // namespace f4m_1417c5660

// @f4 0x1417c5700
namespace f4m_1417c5700 {
// Havok classes this constructor uses. The shared headers do not declare them.

typedef short hkInt16;
typedef unsigned short hkUint16;

class hkClass;

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkBool
{
public:
    hkBool() : m_bool(false) {}
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class hkReferencedObject
{
public:
    hkReferencedObject() : m_referenceCount(1), m_memSizeAndFlags((hkUint16)0xffff) {}

    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int oldValue;
            unsigned int newValue;
            do
            {
                oldValue = *(const unsigned int*)&m_referenceCount;
                newValue = (oldValue & 0xffff0000u) | ((oldValue + 1) & 0xffffu);
            } while ((unsigned int)_InterlockedCompareExchange((long*)&m_referenceCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int oldValue;
            unsigned int newValue;
            do
            {
                oldValue = *(const unsigned int*)&m_referenceCount;
                newValue = (oldValue & 0xffff0000u) | ((oldValue - 1) & 0xffffu);
            } while ((unsigned int)_InterlockedCompareExchange((long*)&m_referenceCount, newValue, oldValue) != oldValue);
            if ((hkUint16)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    mutable hkInt16 m_referenceCount;
    hkUint16 m_memSizeAndFlags;
};

template <typename T>
class hkRefPtr
{
public:
    hkRefPtr(T* p = 0) : m_p(p)
    {
        if (m_p)
            m_p->addReference();
    }

    ~hkRefPtr()
    {
        if (m_p)
            m_p->removeReference();
    }

    hkRefPtr& operator=(T* p)
    {
        if (m_p)
        {
            if (m_p != p)
                m_p->removeReference();
        }
        m_p = p;
        return *this;
    }

    T* m_p;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    virtual ~hkStreamWriter();
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString);
    virtual ~hkBufferedStreamWriter();

protected:
    hkStreamWriter* m_stream; // 0x10
    char* m_buf;              // 0x18
    int m_bufSize;            // 0x20
    int m_bufCapacity;        // 0x24
    hkBool m_ownBuffer;       // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    hkLifoAllocator(int slabSize);
    virtual ~hkLifoAllocator();

private:
    void* m_implementation;            // 0x08
    int m_slabSize;                    // 0x10
    hkArray<void*> m_freeSlabs;        // 0x18
    hkArray<void*> m_usedSlabs;        // 0x28
    hkArray<void*> m_nonLifoFrees;     // 0x38
    hkMemoryAllocator* m_allocator;    // 0x48
};

class hkMemoryRouter : public hkLifoAllocator
{
public:
    static hkMemoryRouter& getInstance()
    {
        return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    }

    hkMemoryAllocator& heap() { return *m_heap; }

private:
    hkMemoryAllocator* m_temp;   // 0x50
    hkMemoryAllocator* m_heap;   // 0x58
    hkMemoryAllocator* m_debug;  // 0x60
    hkMemoryAllocator* m_stack;  // 0x68
};

class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(void* mem, int memSize, hkBool bs);

private:
    hkRefPtr<hkStreamWriter> m_writer; // 0x10
    hkBool m_byteSwap;                 // 0x18
};


// src: PC_PDB_2019 0x1417c5700
hkOArchive::hkOArchive(void* mem, int memSize, hkBool bs)
    : m_writer(0), m_byteSwap(bs)
{
    hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
    void* buffer = memoryRouter.heap().blockAlloc(sizeof(hkBufferedStreamWriter));

    hkBufferedStreamWriter* writer = 0;
    if (buffer)
        writer = new (buffer) hkBufferedStreamWriter(mem, memSize, false);

    m_writer = writer;
}
}   // namespace f4m_1417c5700

// @f4 0x1417c58a0
namespace f4m_1417c58a0 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};
class hkStreamWriter : public hkReferencedObject {};
class hkOArchive : public hkReferencedObject {
public:
    virtual ~hkOArchive();
    hkRefPtr<hkStreamWriter> m_writer;   // 10
    bool m_byteSwap;                     // 18
};

// src: PC_PDB_2019 0x1417c58a0
hkOArchive::~hkOArchive() {
}
}   // namespace f4m_1417c58a0
