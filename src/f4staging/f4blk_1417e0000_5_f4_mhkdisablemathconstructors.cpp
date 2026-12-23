// src/f4staging/f4blk_1417e0000_5_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e5ca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417e5ca0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h / hkDataObject.inl
// src: Havok 2013.2.0 SDK, hkBinaryTagfileReader.cpp

// src: PDB 1.10.155 (class hkIArchive: m_byteSwap at 0x18; the base and the stream reader before it are a gap named by its offset, so the size here is not the PDB's 0x20)
class hkIArchive
{
public:
    uint8_t unknown000[0x18];
    uint8_t m_byteSwap;

    void readArrayGeneric(void* data, int elementSize, int count);

    __forceinline void readArray8u(unsigned char* buf, int nelem)
    {
        readArrayGeneric(buf, 1, nelem);
    }
};

// src: PDB 1.10.155 (class hkDataRefCounted: the vtable pointer, m_memSizeAndExternalCount at 0x08 and m_count at 0x0c, the size 0x10)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    uint32_t m_memSizeAndExternalCount;
    int m_count;
};

// src: PDB 1.10.155 (class hkDataArrayImpl: base hkDataRefCounted, virtual slots 1 to 38 in the PDB's order with the setAll group in descending slot order, setAll(const int*, int) at slot 32)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const void* getClass() const = 0;
    virtual void* getWorld() const = 0;
    virtual void asStridedBasicArray(void* arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const = 0;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
    virtual const float* asVec(int index) const = 0;
    virtual void setVec(int index, const float* val) = 0;
    virtual const char* asString(int index) const = 0;
    virtual void setString(int index, const char* val) = 0;
    virtual float asReal(int index) const = 0;
    virtual void setReal(int index, float val) = 0;
    virtual int asInt(int index) const = 0;
    virtual void setInt(int index, int val) = 0;
    virtual __int64 asInt64(int index) const = 0;
    virtual void setInt64(int index, __int64 val) = 0;
    virtual void* asObject(int index) const = 0;
    virtual void setObject(int index, void* val) = 0;
    virtual hkDataArrayImpl* asArray(int index) const = 0;
    virtual void setArray(int index, hkDataArrayImpl* val) = 0;
    virtual hkHalf asHalf(int index) const = 0;
    virtual void setHalf(int index, hkHalf val) = 0;
    virtual void setAll(const bool* a, int n) = 0;
    virtual void setAll(const char* a, int n) = 0;
    virtual void setAll(const signed char* a, int n) = 0;
    virtual void setAll(const unsigned char* a, int n) = 0;
    virtual void setAll(const short* a, int n) = 0;
    virtual void setAll(const unsigned short* a, int n) = 0;
    virtual void setAll(const int* a, int n) = 0;
    virtual void setAll(const unsigned int* a, int n) = 0;
    virtual void setAll(const __int64* a, int n) = 0;
    virtual void setAll(const unsigned __int64* a, int n) = 0;
    virtual void setAll(const float* a, int n) = 0;
    virtual void setAll(const hkHalf* a, int n) = 0;
};

// src: PDB 1.10.155 (class hkDataArray: m_impl at 0x00, the size 0x8)
class hkDataArray
{
public:
    hkDataArrayImpl* m_impl;

    __forceinline void setAll(const int* t, int n)
    {
        m_impl->setAll(t, n);
    }
};

namespace
{

struct IntReader
{
    IntReader(hkIArchive* archive, int size) :
        m_remaining(size),
        m_archive(archive)
    {
        m_buffer.setSize(size);
        m_buffer.setSizeUnchecked(0);
        m_cur = m_buffer.begin();
        m_end = m_buffer.end();
    }

    unsigned char _fillBuffer()
    {
        m_buffer.setSizeUnchecked(m_remaining);
        m_archive->readArray8u(m_buffer.begin(), m_remaining);

        m_cur = m_buffer.begin();
        m_end = m_buffer.end();
        return *m_cur++;
    }

    __forceinline unsigned char readUint8()
    {
        return (m_cur < m_end) ? *m_cur++ : _fillBuffer();
    }

    __forceinline int readInt()
    {
        unsigned int b = readUint8();
        unsigned int u = (b & ~0x80) >> 1;
        unsigned int neg = b & 1;
        unsigned shift = 6;
        while (b & 0x80)
        {
            b = readUint8();
            u |= (b & ~0x80) << shift;
            shift += 7;
        }
        m_remaining--;
        return neg ? -int(u) : int(u);
    }

    // src: PC_PDB_2019 0x1417e5ca0
    void readArray(hkDataArray& arr);

    int m_remaining;
    int unknown004;
    hkIArchive* m_archive;
    const unsigned char* m_cur;
    const unsigned char* m_end;
    hkArray<unsigned char, hkContainerTempAllocator> m_buffer;
};

void IntReader::readArray(hkDataArray& arr)
{
    hkArray<int>::Temp intArray;
    const int size = m_remaining;

    intArray.setSize(size);
    for (int i = 0; i < size; i++)
    {
        intArray[i] = readInt();
    }
    arr.setAll(intArray.begin(), size);
}

}
}   // namespace f4m_1417e5ca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
