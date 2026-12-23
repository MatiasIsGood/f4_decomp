// src/f4staging/f4blk_141a90000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a9df50
namespace f4m_141a9df50 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);

    template <typename TYPE>
    TYPE* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * int(sizeof(TYPE));
        void* p = bufAlloc(n);
        reqNumInOut = n / int(sizeof(TYPE));
        return static_cast<TYPE*>(p);
    }
};

extern hkMemoryAllocator DAT_14382a4d8;

struct hkContainerDebugAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d8; }
};

template <typename T>
class hkArrayBase
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    explicit hkArray(int n)
    {
        int size = n;
        this->m_data = n ? Allocator::get()._bufAlloc<T>(n) : 0;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkReferencedObject
{
public:
    hkReferencedObject() { m_refAndSize = 0xffff0001; }
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();

    long m_refAndSize;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    hkStreamWriter() {}
    virtual ~hkStreamWriter();
};

class hkVdbCommandWriter : public hkStreamWriter
{
public:
    hkVdbCommandWriter(hkStreamWriter* writer, unsigned char command, unsigned int size);
    virtual ~hkVdbCommandWriter();

    hkArray<char, hkContainerDebugAllocator> m_buffer;
    hkStreamWriter* m_writer;
    int m_writePos;
    unsigned char m_command;
};

// src: PC_PDB_2019 0x141a9df50
hkVdbCommandWriter::hkVdbCommandWriter(hkStreamWriter* writer, unsigned char command, unsigned int size)
    : m_buffer(size), m_writer(writer), m_writePos(0), m_command(command)
{
}
}   // namespace f4m_141a9df50
