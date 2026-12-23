// src/f4staging/f4blk_141de0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141dea2b0
namespace f4m_141dea2b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};


extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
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
struct hkVector4f { __m128 m_quad; };
struct hkAabb { hkVector4f m_min, m_max; };
struct hkcdAdf {
    ~hkcdAdf();
    float m_accuracy;                                       // 00
    hkAabb m_domain;                                        // 10
    hkVector4f m_origin;                                    // 30
    hkVector4f m_scale;                                     // 40
    uint64_t m_resolution;                                  // 50
    hkArray<uint32_t, hkContainerHeapAllocator> m_nodes;    // 58
    hkArray<uint16_t, hkContainerHeapAllocator> m_voxels;   // 68
};

// src: PC_PDB_2019 0x141dea2b0
hkcdAdf::~hkcdAdf() {
}
}   // namespace f4m_141dea2b0

// @f4 0x141dea690
namespace f4m_141dea690 {
// src: REASONED 0x141dea690

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbAuxiliaryNodeInfo
{
public:
    virtual ~hkbAuxiliaryNodeInfo();

    hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbAuxiliaryNodeInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace f4m_141dea690

// @f4 0x141deaaa0
namespace f4m_141deaaa0 {
// src: REASONED 0x141deaaa0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbEventRaisedInfo
{
public:
    virtual ~hkbEventRaisedInfo();

    hkbEventRaisedInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbEventRaisedInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbEventRaisedInfo(hkFinishLoadedObjectFlag(finishing));
}

}   // namespace f4m_141deaaa0
