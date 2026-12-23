// src/f4staging/f4blk_141f40000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f4f360
namespace f4m_141f4f360 {
// src: PC_PDB_2019 0x141f4f360
// hkbCustomTestGenerator's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGenerator : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGenerator() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGenerator) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141f4f360(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x690 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGenerator::FUN_141f4f360(unsigned int auiFlags)
{
    this->hkbCustomTestGenerator::~hkbCustomTestGenerator();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141f4f360

// @f4 0x141f4f410
namespace f4m_141f4f410 {
// src: PC_PDB_2019 0x141f4f410
// hkbCustomTestGeneratorAnnotatedTypes's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGeneratorAnnotatedTypes() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGeneratorAnnotatedTypes) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141f4f410(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x680 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGeneratorAnnotatedTypes::FUN_141f4f410(unsigned int auiFlags)
{
    this->hkbCustomTestGeneratorAnnotatedTypes::~hkbCustomTestGeneratorAnnotatedTypes();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141f4f410
