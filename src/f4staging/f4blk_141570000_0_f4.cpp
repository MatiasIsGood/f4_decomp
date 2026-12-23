// src/f4staging/f4blk_141570000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141570680
namespace f4m_141570680 {
class ScrapAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t DAT_14382a4d0;

template <class T>
struct hkArray {
    __forceinline ~hkArray() {
        size = 0;
        int32_t current = capacityAndFlags;
        if (current >= 0) {
            reinterpret_cast<ScrapAllocator*>(&DAT_14382a4d0)->Deallocate(data, (current & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint32_t memSizeAndRefCount;
    uint32_t unk0c;
};

class hknpShapeKeyMaskEntry {
public:
    virtual ~hknpShapeKeyMaskEntry();
};

// src: RTTI
class hknpCompoundShapeInternalsKeyMask : public hkReferencedObject {
public:
    __forceinline ~hknpCompoundShapeInternalsKeyMask() {
        for (int32_t i = 0; i < instanceMasks.size; ++i) {
            if (instanceMasks.data[i]) {
                delete instanceMasks.data[i];
            }
        }
    }

    hkArray<hknpShapeKeyMaskEntry*> instanceMasks;
    hkArray<uint32_t> filter;
};

// Destroys the key mask (non-deleting).
void FUN_141570680(hknpCompoundShapeInternalsKeyMask* mask) {
    mask->hknpCompoundShapeInternalsKeyMask::~hknpCompoundShapeInternalsKeyMask();
}
}   // namespace f4m_141570680

// @f4 0x141570fb0
namespace f4m_141570fb0 {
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
struct hknpStaticCompoundShapeDataInstanceEntry { uint16_t m_a, m_b, m_c; };
class __declspec(novtable) hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    virtual ~hknpStaticCompoundShapeData() {}
    void* FUN_141570fb0(unsigned flags);   // scalar deleting destructor
    hkArray<hknpStaticCompoundShapeDataInstanceEntry> m_triangleIndices;   // 10
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// unnamed: hknpStaticCompoundShapeData scalar deleting destructor
void* hknpStaticCompoundShapeData::FUN_141570fb0(unsigned flags) {
    this->hknpStaticCompoundShapeData::~hknpStaticCompoundShapeData();
    if (flags & 1)
        hknpStaticCompoundShapeData::operator delete(this, sizeof(hknpStaticCompoundShapeData));
    return this;
}
}   // namespace f4m_141570fb0
