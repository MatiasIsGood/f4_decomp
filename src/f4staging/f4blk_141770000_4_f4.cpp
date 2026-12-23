// src/f4staging/f4blk_141770000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141774ca0
namespace f4m_141774ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryAllocatorBuf : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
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
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkMemoryAllocatorH;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
template <class T>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            reinterpret_cast<hkMemoryAllocatorBuf&>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hknpEventDispatcher : public hkReferencedObject {
public:
    virtual ~hknpEventDispatcher();
    uint8_t m_data[0x48];
};
struct hknpEventMergeEntry { uint64_t a, b, c, d; };
class __declspec(novtable) hknpEventMergeAndDispatcher : public hknpEventDispatcher {
public:
    hkArray<hknpEventMergeEntry> m_events;   // 58
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* FUN_141774ca0(unsigned int flags);   // vector deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hknpEventMergeAndDispatcher (sizeof == 0x68)
void* hknpEventMergeAndDispatcher::FUN_141774ca0(unsigned int flags) {
    this->hknpEventMergeAndDispatcher::~hknpEventMergeAndDispatcher();
    if (flags & 1)
        hknpEventMergeAndDispatcher::operator delete(this, sizeof(hknpEventMergeAndDispatcher));
    return this;
}
}   // namespace f4m_141774ca0
