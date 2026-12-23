// src/f4staging/f4blk_141e10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141e12a40
namespace f4m_141e12a40 {
extern "C" void* (__stdcall* DAT_142c175d0)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960)); }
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
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
struct hkVector4fS { float v[4]; };
class __declspec(novtable) hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    virtual ~hkaAnimatedReferenceFrame() {}
    int m_frameType;   // 10
};
class __declspec(novtable) hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    virtual ~hkaDefaultAnimatedReferenceFrame() {}
    void* FUN_141e12a40(unsigned flags);   // scalar deleting destructor
    int m_pad14;
    hkVector4fS m_up;        // 20
    hkVector4fS m_forward;   // 30
    float m_duration;        // 40
    int m_pad44;
    hkArray<hkVector4fS> m_referenceFrameSamples;   // 48
    uint64_t m_pad58;
};

// unnamed: hkaDefaultAnimatedReferenceFrame scalar deleting destructor
void* hkaDefaultAnimatedReferenceFrame::FUN_141e12a40(unsigned flags) {
    this->hkaDefaultAnimatedReferenceFrame::~hkaDefaultAnimatedReferenceFrame();
    if (flags & 1)
        hkaDefaultAnimatedReferenceFrame::operator delete(this, sizeof(hkaDefaultAnimatedReferenceFrame));
    return this;
}
}   // namespace f4m_141e12a40
