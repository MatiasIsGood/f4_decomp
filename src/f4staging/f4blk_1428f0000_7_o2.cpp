// src/f4staging/f4blk_1428f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include <stdint.h>

// @f4 0x1428f7030
namespace f4m_1428f7030 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f7030(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f7030

// @f4 0x1428f70f0
namespace f4m_1428f70f0 {
// Resizes an Umbra array of characters: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f70f0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<char>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f70f0

// @f4 0x1428f7250
namespace f4m_1428f7250 {
namespace Umbra
{
    class OutOfMemoryException
    {
    };

    template <class T>
    inline const T& max(const T& a, const T& b)
    {
        return (a >= b) ? a : b;
    }
}

class Allocator_1428f7250
{
public:
    virtual ~Allocator_1428f7250();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

class ByteArray_1428f7250
{
public:
    uint64_t pad00;
    Allocator_1428f7250* allocator;
    char* data;
    uint32_t capacity;
    uint32_t size;

    uint32_t FUN_1428f7250(const char* source, uint32_t count);
};

uint32_t ByteArray_1428f7250::FUN_1428f7250(const char* source, uint32_t count)
{
    uint32_t newSize = size + count;
    uint32_t newCapacity = capacity;
    while (newSize > newCapacity)
        newCapacity = Umbra::max<uint32_t>(64u, newCapacity * 2);
    if (newCapacity != capacity)
    {
        char* newData = (char*)allocator->allocate(newCapacity, 0);
        if (!newData)
            throw Umbra::OutOfMemoryException();
        if (data)
        {
            if (size)
                memcpy(newData, data, size);
            allocator->deallocate(data);
        }
        data = newData;
        capacity = newCapacity;
    }
    memcpy(data + size, source, count);
    size = newSize;
    return count;
}
}   // namespace f4m_1428f7250

// @f4 0x1428f76a0
namespace f4m_1428f76a0 {
// src: reasoned name. Umbra 2x2 matrix product (neighbours are the Umbra Matrix4 helpers): returns b * a.

struct Matrix2
{
    float m[2][2];
};

Matrix2 MultiplyMatrix2(const Matrix2& a, const Matrix2& b)
{
    Matrix2 r = a;
    for (int j = 0; j < 2; j++) {
        float x = r.m[0][j];
        float y = r.m[1][j];
        r.m[0][j] = x * b.m[0][0] + y * b.m[0][1];
        r.m[1][j] = x * b.m[1][0] + y * b.m[1][1];
    }
    return r;
}
}   // namespace f4m_1428f76a0

// @f4 0x1428f7750
namespace f4m_1428f7750 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void FUN_1428f7d90(Object*, unsigned __int64);

Object* FUN_1428f7750(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	FUN_1428f7d90(apThis, auiArg2);
	return apThis;
}
}   // namespace f4m_1428f7750

// @f4 0x1428f77a0
namespace f4m_1428f77a0 {
struct Matrix4 { float m[4][4]; };

Matrix4& PremultiplyMatrix4(Matrix4& dst, const Matrix4& src);

Matrix4* FUN_1428f77a0(Matrix4* result, const Matrix4* a, const Matrix4* b)
{
    float* d = &result->m[0][0];
    const float* s = &a->m[0][0];
    for (int i = 0; i < 16; ++i)
        d[i] = s[i];
    PremultiplyMatrix4(*result, *b);
    return result;
}
}   // namespace f4m_1428f77a0

// @f4 0x1428f7830
namespace f4m_1428f7830 {
namespace Umbra
{
class Matrix4x3;
class Matrix4x4;
void FUN_1428f8570(Matrix4x4* m, const Matrix4x3& o);

class Matrix4x3
{
 public:
    float m[3][4];
};

class Matrix4x4
{
 public:
    Matrix4x4(const Matrix4x4& o)
    {
        for (int i = 0; i < 16; i++)
            (&m[0][0])[i] = (&o.m[0][0])[i];
    }

    Matrix4x4& operator*=(const Matrix4x3& o)
    {
        FUN_1428f8570(this, o);
        return *this;
    }

    float m[4][4];
};

// src: PDB 1.10.155 0x1428f7830 (Umbra::operator*(const Matrix4x4&, const Matrix4x3&))
Matrix4x4 operator*(const Matrix4x4& a, const Matrix4x3& b)
{
    Matrix4x4 result(a);
    result *= b;
    return result;
}
}
}   // namespace f4m_1428f7830

// @f4 0x1428f78c0
namespace f4m_1428f78c0 {
struct Object;
struct Object2;

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    void* m30;
    int m38;
    int m3c;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
};

void FUN_1428f7f80(void*, void*);

Object2 FUN_1428f78c0(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    float value = apArg1->m4;
    tmp.m0 = apArg1->m0;
    float value2 = apArg1->m8;
    tmp.m4 = value;
    float value3 = apArg1->mc;
    tmp.m8 = value2;
    float value4 = apArg1->m10;
    tmp.mc = value3;
    float value5 = apArg1->m14;
    tmp.m10 = value4;
    float value6 = apArg1->m18;
    tmp.m14 = value5;
    float value7 = apArg1->m1c;
    tmp.m18 = value6;
    float value8 = apArg1->m20;
    tmp.m1c = value7;
    float value9 = apArg1->m24;
    tmp.m20 = value8;
    float value10 = apArg1->m28;
    tmp.m24 = value9;
    float value11 = apArg1->m2c;
    tmp.m28 = value10;
    tmp.m2c = value11;
    FUN_1428f7f80(&tmp, apArg2);
    Object2 result;
    result.m0 = tmp.m0;
    result.m4 = tmp.m4;
    result.m8 = tmp.m8;
    result.mc = tmp.mc;
    result.m10 = tmp.m10;
    result.m14 = tmp.m14;
    result.m18 = tmp.m18;
    result.m1c = tmp.m1c;
    result.m20 = tmp.m20;
    result.m24 = tmp.m24;
    result.m28 = tmp.m28;
    result.m2c = tmp.m2c;
    (&result.m30)[0] = 0;
    result.m38 = 0;
    ((float*)(&result.m3c))[0] = 1.0f;
    return result;
}
}   // namespace f4m_1428f78c0

// @f4 0x1428f79f0
namespace f4m_1428f79f0 {
uint64_t FUN_1428f8220(uint64_t, uint64_t);

uint64_t FUN_1428f79f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value23;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = 0;
    FUN_1428f8220(arg1, arg3);
    return arg1;
}
}   // namespace f4m_1428f79f0

// @f4 0x1428f7aa0
namespace f4m_1428f7aa0 {
struct Point{float x,y,z;Point(){}};struct Matrix{float m[9];};Point FUN_1428f7aa0(const Point& p,const Matrix& m){Point r;r.x=(p.y*m.m[1]+p.x*m.m[0])+p.z*m.m[2];r.y=(p.x*m.m[3]+p.y*m.m[4])+p.z*m.m[5];r.z=(p.x*m.m[6]+p.y*m.m[7])+p.z*m.m[8];return r;}
}   // namespace f4m_1428f7aa0

// @f4 0x1428f7b30
namespace f4m_1428f7b30 {
struct Point{float x,y,z;Point(){}};struct Matrix{float m[12];};
Point FUN_1428f7b30(const Point& p,const Matrix& m){Point r;r.x=m.m[3]+(m.m[2]*p.z+(m.m[1]*p.y+m.m[0]*p.x));r.y=m.m[7]+(m.m[6]*p.z+(m.m[5]*p.y+m.m[4]*p.x));r.z=m.m[11]+(m.m[10]*p.z+(m.m[9]*p.y+m.m[8]*p.x));return r;}
}   // namespace f4m_1428f7b30

// @f4 0x1428f7be0
namespace f4m_1428f7be0 {
namespace Umbra
{
class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    float m[4][4];
};

// src: PDB 1.10.155 0x1428f7be0 (Umbra::operator*(const Vector4&, const Matrix4x4&))
Vector4 operator*(const Vector4& v, const Matrix4x4& m)
{
    return Vector4(m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3] * v.w,
                   m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3] * v.w,
                   m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3] * v.w,
                   m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3] * v.w);
}
}
}   // namespace f4m_1428f7be0

// @f4 0x1428f7d90
namespace f4m_1428f7d90 {
namespace Umbra {

// 3x3 matrix stored column-major: element (row, col) lives at m[col * 3 + row].
// src: PDB 1.10.155
struct Matrix3x3 {
    float m[9]; // src: reasoned
    Matrix3x3& operator*=(Matrix3x3& rhs);
};

// Multiplies this matrix by rhs in place and returns the result.
// src: PDB 1.10.155
Matrix3x3& Matrix3x3::operator*=(Matrix3x3& rhs)
{
    // Row 0: reads (m[0], m[3], m[6]) before the stores overwrite them.
    float a00 = m[0];
    float a01 = m[3];
    float a02 = m[6];

    m[0] = a00 * rhs.m[0] + a01 * rhs.m[1] + a02 * rhs.m[2];
    m[3] = a00 * rhs.m[3] + a01 * rhs.m[4] + a02 * rhs.m[5];
    m[6] = a00 * rhs.m[6] + a01 * rhs.m[7] + a02 * rhs.m[8];

    // Row 1: reads (m[1], m[4], m[7]) before the stores overwrite them.
    float a10 = m[1];
    float a11 = m[4];
    float a12 = m[7];

    m[1] = a10 * rhs.m[0] + a11 * rhs.m[1] + a12 * rhs.m[2];
    m[4] = a10 * rhs.m[3] + a11 * rhs.m[4] + a12 * rhs.m[5];
    m[7] = a10 * rhs.m[6] + a11 * rhs.m[7] + a12 * rhs.m[8];

    // Row 2: reads (m[2], m[5], m[8]) before the stores overwrite them.
    float a20 = m[2];
    float a21 = m[5];
    float a22 = m[8];

    m[2] = a20 * rhs.m[0] + a21 * rhs.m[1] + a22 * rhs.m[2];
    m[5] = a20 * rhs.m[3] + a21 * rhs.m[4] + a22 * rhs.m[5];
    m[8] = a20 * rhs.m[6] + a21 * rhs.m[7] + a22 * rhs.m[8];

    return *this;
}

} // namespace Umbra
}   // namespace f4m_1428f7d90

// @f4 0x1428f7f80
namespace f4m_1428f7f80 {
// Umbra math types.  // src: PDB 1.10.155
namespace Umbra {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4x3 {
    Vector4 m[3];
};

// Umbra::Matrix4x3::operator*=  // src: PDB 1.10.155
Matrix4x3* FUN_1428f7f80(Matrix4x3* ptrThis, Matrix4x3* rhs)
{
    float x0 = ptrThis->m[0].x;
    float x1 = ptrThis->m[1].x;
    float x2 = ptrThis->m[2].x;

    ptrThis->m[0].x = x0 * rhs->m[0].x + x1 * rhs->m[0].y + x2 * rhs->m[0].z;
    ptrThis->m[1].x = x0 * rhs->m[1].x + x1 * rhs->m[1].y + x2 * rhs->m[1].z;
    ptrThis->m[2].x = x0 * rhs->m[2].x + x1 * rhs->m[2].y + x2 * rhs->m[2].z;

    float y0 = ptrThis->m[0].y;
    float y1 = ptrThis->m[1].y;
    float y2 = ptrThis->m[2].y;

    ptrThis->m[0].y = y0 * rhs->m[0].x + y1 * rhs->m[0].y + y2 * rhs->m[0].z;
    ptrThis->m[1].y = y0 * rhs->m[1].x + y1 * rhs->m[1].y + y2 * rhs->m[1].z;
    ptrThis->m[2].y = y0 * rhs->m[2].x + y1 * rhs->m[2].y + y2 * rhs->m[2].z;

    float z0 = ptrThis->m[0].z;
    float z1 = ptrThis->m[1].z;
    float z2 = ptrThis->m[2].z;

    ptrThis->m[0].z = z0 * rhs->m[0].x + z1 * rhs->m[0].y + z2 * rhs->m[0].z;
    ptrThis->m[1].z = z0 * rhs->m[1].x + z1 * rhs->m[1].y + z2 * rhs->m[1].z;
    ptrThis->m[2].z = z0 * rhs->m[2].x + z1 * rhs->m[2].y + z2 * rhs->m[2].z;

    float w0 = ptrThis->m[0].w;
    float w1 = ptrThis->m[1].w;
    float w2 = ptrThis->m[2].w;

    ptrThis->m[0].w = w0 * rhs->m[0].x + w1 * rhs->m[0].y + w2 * rhs->m[0].z + rhs->m[0].w;
    ptrThis->m[1].w = w0 * rhs->m[1].x + w1 * rhs->m[1].y + w2 * rhs->m[1].z + rhs->m[1].w;
    ptrThis->m[2].w = w0 * rhs->m[2].x + w1 * rhs->m[2].y + w2 * rhs->m[2].z + rhs->m[2].w;

    return ptrThis;
}
} // namespace Umbra
}   // namespace f4m_1428f7f80
