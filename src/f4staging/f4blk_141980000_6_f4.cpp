// src/f4staging/f4blk_141980000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141986440
namespace f4m_141986440 {
class hkbEventPayload : public hkReferencedObject {
public:
    hkbEventPayload(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hkbStringEventPayload : public hkbEventPayload {
public:
    hkbStringEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag), m_data(flag) {}
    hkStringPtr m_data;
};

// src: PC_PDB_2019 0x141986440
const void* getVtablehkbStringEventPayload() {
    uint64_t storage[3];
    hkFinishLoadedObjectFlag flag;
    hkbStringEventPayload* u = new (storage) hkbStringEventPayload(flag);
    return *reinterpret_cast<const void* const*>(u);
}
}   // namespace f4m_141986440

// @f4 0x1419864c0
namespace f4m_1419864c0 {
// src: PC_PDB_2019 0x1419864c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkbEventPayload
{
public:
    virtual ~hkbEventPayload();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 10
};

hkbNamedEventPayload::hkbNamedEventPayload(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}
}   // namespace f4m_1419864c0

// @f4 0x1419865a0
namespace f4m_1419865a0 {
// src: PC_PDB_2019 0x1419865a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkbEventPayload
{
public:
    virtual ~hkbEventPayload();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbStringEventPayload : public hkbEventPayload
{
public:
    hkbStringEventPayload(hkFinishLoadedObjectFlag);

    hkStringPtr m_data;   // 10
};

hkbStringEventPayload::hkbStringEventPayload(hkFinishLoadedObjectFlag flag)
    : m_data(flag)
{
}
}   // namespace f4m_1419865a0

// @f4 0x141986980
namespace f4m_141986980 {
// src: PC_PDB_2019 0x141986980
// hkbNamedEventPayload's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap heap, using its recorded allocation size (or the class size when none was recorded).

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

    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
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

    uint8_t unk00[0x8];
};

class __declspec(novtable) hkbNamedEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbNamedEventPayload() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbNamedEventPayload) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141986980(unsigned int auiFlags);

    hkStringPtr m_member10;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkbNamedEventPayload::FUN_141986980(unsigned int auiFlags)
{
    this->hkbNamedEventPayload::~hkbNamedEventPayload();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141986980

// @f4 0x141986ad0
namespace f4m_141986ad0 {
// src: PC_PDB_2019 0x141986ad0
// hkbNamedStringEventPayload's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap heap, using its recorded allocation size (or the class size when none was recorded).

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

    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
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

    uint8_t unk00[0x8];
};

class __declspec(novtable) hkbNamedStringEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbNamedStringEventPayload() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbNamedStringEventPayload) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141986ad0(unsigned int auiFlags);

    hkStringPtr m_member10;
    hkStringPtr m_member18;
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbNamedStringEventPayload::FUN_141986ad0(unsigned int auiFlags)
{
    this->hkbNamedStringEventPayload::~hkbNamedStringEventPayload();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141986ad0
