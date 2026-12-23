// src/f4staging/f4blk_1417c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417cf3e0
namespace f4m_1417cf3e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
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
    hkMemoryAllocator* heap;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void operator delete(void* p, size_t numBytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        int size = object->m_memSize == 0xffff ? (int)numBytes : object->m_memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->blockFree(p, size);
    }

    uint16_t unk08;
    uint16_t m_memSize;
    int32_t m_count;
};

struct hkDataWorldDict
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkMemoryAllocator* m_allocator;
};

template <typename T>
struct hkArrayBase
{
    void _clearAndDeallocate(hkMemoryAllocator& allocator)
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation()
    {
        m_array._clearAndDeallocate(*m_world->m_allocator);
    }

    hkArrayBase<T> m_array;
    hkDataWorldDict* m_world;
    uint64_t unk28;
};

template class BasicArrayImplementation<char*>;

}   // namespace f4m_1417cf3e0
