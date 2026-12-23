// src/f4staging/f4blk_1419b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419bef90
namespace f4m_1419bef90 {
// src: PC_PDB_2019 0x1419bef90
// hkLocalFrameGroup's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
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

    uint8_t unk00[0x8];
};

class __declspec(novtable) hkLocalFrameGroup : public hkReferencedObject
{
public:
    virtual ~hkLocalFrameGroup() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkLocalFrameGroup) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1419bef90(unsigned int auiFlags);

    hkStringPtr m_member10;
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkLocalFrameGroup::FUN_1419bef90(unsigned int auiFlags)
{
    this->hkLocalFrameGroup::~hkLocalFrameGroup();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1419bef90
