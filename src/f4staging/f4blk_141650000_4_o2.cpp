// src/f4staging/f4blk_141650000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>

// @f4 0x1416540a0
namespace f4m_1416540a0 {
struct Matrix_1416540a0
{
    __m128 row0;                  
    __m128 row1;                  
    __m128 row2;                  
};

void FUN_1416540a0(__m128* output, const Matrix_1416540a0* matrix, const __m128* vector)
{
    __m128 v = *vector;
    __m128 y = _mm_shuffle_ps(v, v, 0x55);
    __m128 x = _mm_shuffle_ps(v, v, 0);
    __m128 z = _mm_shuffle_ps(v, v, 0xaa);
    y = _mm_mul_ps(y, matrix->row1);
    x = _mm_mul_ps(x, matrix->row0);
    z = _mm_mul_ps(z, matrix->row2);
    y = _mm_add_ps(y, x);
    y = _mm_add_ps(y, z);
    *output = y;
}
}   // namespace f4m_1416540a0

// @f4 0x141654140
namespace f4m_141654140 {
class hkTransformf;

class hkVector4f
{
public:
    // src: PC_PDB_2019 0x141654140
    void setTransformedPos(const hkTransformf& a, const hkVector4f& b);

    __m128 m_quad;
};

class hkRotationf
{
public:
    __m128 m_rows[3];
};

class hkTransformf
{
public:
    hkRotationf m_rotation;   // 0x00, 0x10, 0x20
    hkVector4f m_translation; // 0x30
};

void hkVector4f::setTransformedPos(const hkTransformf& a, const hkVector4f& b)
{
    const __m128 v = b.m_quad;
    const __m128 y = _mm_shuffle_ps(v, v, 0x55);
    const __m128 x = _mm_shuffle_ps(v, v, 0x00);
    const __m128 z = _mm_shuffle_ps(v, v, 0xAA);

    m_quad = _mm_add_ps(
        _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(y, a.m_rotation.m_rows[1]), _mm_mul_ps(x, a.m_rotation.m_rows[0])),
            _mm_mul_ps(z, a.m_rotation.m_rows[2])),
        a.m_translation.m_quad);
}
}   // namespace f4m_141654140

// @f4 0x1416541e0
namespace f4m_1416541e0 {
// g_vectorfConstants[HK_QUADREAL_INV_2]: (0.5, 0.5, 0.5, 0.5).
extern const __m128 DAT_143828570;

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkVector4f {
public:
    void setRotatedDir(const class hkQuaternionf& quat, const hkVector4f& direction);

    hkSimdFloat32 getW() const {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        return r;
    }

    hkSimdFloat32 dot3(const hkVector4f& a) const {
        const __m128 x2 = _mm_mul_ps(m_quad, a.m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)),
                                         _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0))),
                              _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)));
        return r;
    }

    void setCross(const hkVector4f& v1, const hkVector4f& v2) {
        const __m128 cross0 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v2.m_quad, v2.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross1 = _mm_mul_ps(v2.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
    }

    void setMul(const hkVector4f& a, const hkSimdFloat32& r) { m_quad = _mm_mul_ps(r.m_real, a.m_quad); }
    void addMul(const hkVector4f& a, const hkSimdFloat32& r) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_real, a.m_quad)); }
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkQuaternionf {
public:
    const hkVector4f& getImag() const { return m_vec; }
    hkSimdFloat32 getRealPart() const { return m_vec.getW(); }

    hkVector4f m_vec;
};

// src: PC_PDB_2019 0x1416541e0
void hkVector4f::setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction) {
    const hkSimdFloat32 qreal = quat.getRealPart();
    hkSimdFloat32 q2minus1;
    q2minus1.m_real = _mm_sub_ps(_mm_mul_ps(qreal.m_real, qreal.m_real), DAT_143828570);

    hkVector4f ret;
    ret.setMul(direction, q2minus1);

    const hkSimdFloat32 imagDotDir = quat.getImag().dot3(direction);
    ret.addMul(quat.getImag(), imagDotDir);

    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.getImag(), direction);
    ret.addMul(imagCrossDir, qreal);

    setAdd(ret, ret);
}
}   // namespace f4m_1416541e0

// @f4 0x141654260
namespace f4m_141654260 {
// (0.5, 0.5, 0.5, 0.5)
extern const __m128 DAT_143828570;

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    void setRotatedInverseDir(const class hkQuaternionf& quat, const hkVector4f& direction);

    hkSimdFloat32 getW() const
    {
        hkSimdFloat32 result;
        result.m_real = _mm_shuffle_ps(m_quad, m_quad, 0xff);
        return result;
    }

    hkSimdFloat32 dot3(const hkVector4f& other) const
    {
        const __m128 product = _mm_mul_ps(m_quad, other.m_quad);
        hkSimdFloat32 result;
        result.m_real = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0x00)),
                                   _mm_shuffle_ps(product, product, 0xaa));
        return result;
    }

    void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        const __m128 ab = _mm_mul_ps(_mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9), b.m_quad);
        const __m128 ba = _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9), a.m_quad);
        const __m128 difference = _mm_sub_ps(ab, ba);
        m_quad = _mm_shuffle_ps(difference, difference, 0xc9);
    }

    void setMul(const hkVector4f& v, const hkSimdFloat32& s) { m_quad = _mm_mul_ps(v.m_quad, s.m_real); }
    void addMul(const hkVector4f& v, const hkSimdFloat32& s) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(v.m_quad, s.m_real)); }
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: PC_PDB_2019 0x141654260
void hkVector4f::setRotatedInverseDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkSimdFloat32 w = quat.m_vec.getW();
    hkVector4f cross;
    cross.setCross(quat.m_vec, direction);
    const hkSimdFloat32 dot = quat.m_vec.dot3(direction);
    hkSimdFloat32 scale;
    scale.m_real = _mm_sub_ps(_mm_mul_ps(w.m_real, w.m_real), DAT_143828570);

    hkVector4f result;
    result.setMul(quat.m_vec, dot);
    result.addMul(direction, scale);
    result.addMul(cross, w);
    setAdd(result, result);
}
}   // namespace f4m_141654260

// @f4 0x141654640
namespace f4m_141654640 {
// src: PC_PDB_2019 0x141654640

extern const __m128 DAT_143828570;

class hkSimdFloat32
{
public:
    __m128 m_quad;
    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_quad(q) {}
    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& o) const {
        return _mm_mul_ps(m_quad, o.m_quad);
    }
    __forceinline hkSimdFloat32 operator-(const hkSimdFloat32& o) const {
        return _mm_sub_ps(m_quad, o.m_quad);
    }
};

class hkQuaternionf;
class hkQTransformf;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void setMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(a.m_quad, r.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_quad, a.m_quad));
    }
    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return _mm_add_ps(xy, z);
    }
    __forceinline void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 a_shuf = _mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9);
        __m128 b_shuf = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9);
        __m128 p1 = _mm_mul_ps(b_shuf, a.m_quad);
        __m128 p2 = _mm_mul_ps(a_shuf, b.m_quad);
        __m128 diff = _mm_sub_ps(p1, p2);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }
    __forceinline void _setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction);
    void _setTransformedPos(const hkQTransformf& a, const hkVector4f& b);
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline const hkVector4f& getImag() const { return m_vec; }
    __forceinline hkSimdFloat32 getRealPart() const {
        return _mm_shuffle_ps(m_vec.m_quad, m_vec.m_quad, 0xff);
    }
};

__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkVector4f& u = quat.getImag();
    const hkSimdFloat32 s = quat.getRealPart();

    hkVector4f cross;
    __m128 b_shuf = _mm_shuffle_ps(direction.m_quad, direction.m_quad, 0xc9);
    __m128 a_shuf = _mm_shuffle_ps(u.m_quad, u.m_quad, 0xc9);
    __m128 p1 = _mm_mul_ps(b_shuf, u.m_quad);
    __m128 p2 = _mm_mul_ps(a_shuf, direction.m_quad);
    cross.m_quad = _mm_shuffle_ps(_mm_sub_ps(p1, p2), _mm_sub_ps(p1, p2), 0xc9);

    hkVector4f result;
    result.setMul(direction, s * s - DAT_143828570);
    result.addMul(u, u.dot3(direction));
    result.addMul(cross, s);

    setAdd(result, result);
}

class hkQTransformf
{
public:
    hkQuaternionf m_rotation;    // 0x00 (16 bytes)
    hkVector4f m_translation;    // 0x10 (16 bytes)
};

void hkVector4f::_setTransformedPos(const hkQTransformf& a, const hkVector4f& b)
{
    hkVector4f v;
    hkVector4f dir(*(__m128*)&b.m_quad);
    v._setRotatedDir(a.m_rotation, dir);
    v.m_quad = _mm_add_ps(v.m_quad, a.m_translation.m_quad);
    m_quad = v.m_quad;
}
}   // namespace f4m_141654640

// @f4 0x1416546c0
namespace f4m_1416546c0 {
extern "C" const __m128 DAT_143828570;

struct Vec4f_1416546c0
{
    __m128 m_quad;

    __forceinline void mul(const Vec4f_1416546c0& a)
    {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    __forceinline void setMul(const Vec4f_1416546c0& a, __m128 r)
    {
        m_quad = _mm_mul_ps(a.m_quad, r);
    }

    __forceinline void addMul(const Vec4f_1416546c0& a, __m128 r)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, r));
    }

    __forceinline void setAdd(const Vec4f_1416546c0& a, const Vec4f_1416546c0& b)
    {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    __forceinline __m128 dot3(const Vec4f_1416546c0& a) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, a.m_quad);
        const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0x00));
        const __m128 z = _mm_shuffle_ps(x2, x2, 0xaa);
        return _mm_add_ps(z, xySum);
    }

    __forceinline void setCross(const Vec4f_1416546c0& v0, const Vec4f_1416546c0& v1)
    {
        const __m128 cross0 = _mm_mul_ps(v0.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, 0xc9));
        const __m128 cross1 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v0.m_quad, v0.m_quad, 0xc9));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }

    __forceinline void _setRotatedDir(const Vec4f_1416546c0& quat, const Vec4f_1416546c0& direction)
    {
        __m128 qreal = _mm_shuffle_ps(quat.m_quad, quat.m_quad, 0xff);
        __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(qreal, qreal), DAT_143828570);

        Vec4f_1416546c0 ret;
        ret.setMul(direction, q2minus1);

        __m128 imagDotDir = quat.dot3(direction);
        ret.addMul(quat, imagDotDir);

        Vec4f_1416546c0 imagCrossDir;
        imagCrossDir.setCross(quat, direction);
        ret.addMul(imagCrossDir, qreal);

        setAdd(ret, ret);
    }

    void _setTransformedPos(const struct QsTransformf_1416546c0& a, const Vec4f_1416546c0& b);
};

struct QsTransformf_1416546c0
{
    Vec4f_1416546c0 m_translation;
    Vec4f_1416546c0 m_rotation;
    Vec4f_1416546c0 m_scale;
};

// src: PC_PDB_2019 0x1416546c0
void Vec4f_1416546c0::_setTransformedPos(const QsTransformf_1416546c0& a, const Vec4f_1416546c0& b)
{
    Vec4f_1416546c0 temp = b;
    temp.mul(a.m_scale);
    temp._setRotatedDir(a.m_rotation, temp);
    setAdd(temp, a.m_translation);
}
}   // namespace f4m_1416546c0

// @f4 0x141654760
namespace f4m_141654760 {
// The engine's string type.
class hkString
{
public:
    static char toLower(char c);
};

// src: PC_PDB_2019 0x141654760
char hkString::toLower(char c)
{
    if (c >= 'a' && c <= 'z')
        c -= 'a' - 'A';
    return c;
}
}   // namespace f4m_141654760

// @f4 0x141654780
namespace f4m_141654780 {
// addr: 0x141654780
// src: REASONED: ASCII upper-to-lower fold on one byte; the address is unnamed in the symbol map.

unsigned char FUN_141654780(unsigned char c)
{
    if (c >= 'A' && c <= 'Z')
        c += 'a' - 'A';
    return c;
}
}   // namespace f4m_141654780

// @f4 0x1416547a0
namespace f4m_1416547a0 {
extern _locale_t DAT_145b02f10;

int FUN_1416547a0(char* buffer, int size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsnprintf_l(buffer, (size_t)size, format, DAT_145b02f10, args);
    va_end(args);
    return result;
}
}   // namespace f4m_1416547a0

// @f4 0x1416547e0
namespace f4m_1416547e0 {
extern void* DAT_145b02f10;

int FUN_1416547e0(char* buffer, int count, const char* format, void* args)
{
    return _vsnprintf_l(buffer, count, format, (_locale_t)DAT_145b02f10, (va_list)args);
}
}   // namespace f4m_1416547e0

// @f4 0x141654810
namespace f4m_141654810 {
extern _locale_t DAT_145b02f10;

int FUN_141654810(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsprintf_l(buffer, format, DAT_145b02f10, args);
    va_end(args);
    return result;
}
}   // namespace f4m_141654810

// @f4 0x141654840
namespace f4m_141654840 {
// addr: 0x141654840
// src: reasoned name

int FUN_141654840(const char* a, const char* b)
{
    return strcmp(a, b);
}
}   // namespace f4m_141654840

// @f4 0x141654870
namespace f4m_141654870 {
int FUN_141654870(const char* a, const char* b, uint32_t count)
{
    return strncmp(a, b, count);
}
}   // namespace f4m_141654870

// @f4 0x141654880
namespace f4m_141654880 {
uint8_t FUN_141654780(uint8_t);

int FUN_141654880(const char* a, const char* b)
{
    ptrdiff_t diff = a - b;
    for (;;) {
        uint8_t ca = (uint8_t)diff[b];
        if (ca == 0 && *b == 0)
            return 0;

        int8_t ra = FUN_141654780(ca);
        int8_t rb = FUN_141654780((uint8_t)*b);

        if (ra < rb)
            return -1;
        if (ra > rb)
            return 1;
        ++b;
    }
}
}   // namespace f4m_141654880

// @f4 0x141654900
namespace f4m_141654900 {
char FUN_141654780(char ch);

namespace hkString {
int strNcasecmp(const char* a, const char* b, int n);
}

// src: PC_PDB_2019 0x141654900
int hkString::strNcasecmp(const char* a, const char* b, int n)
{
    for (int i = 0; a[i] != 0 || b[i] != 0; ++i)
    {
        if (i >= n)
            break;
        char ca = FUN_141654780(a[i]);
        char cb = FUN_141654780(b[i]);
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
    }
    return 0;
}
}   // namespace f4m_141654900

// @f4 0x141654990
namespace f4m_141654990 {
void FUN_141654990(int64_t argument1,char *argument2)
{
  char value1;

  argument1 = argument1 - (int64_t)argument2;
  do {
    value1 = *argument2;
    argument2 = argument2 + 1;
    argument2[argument1 + -1] = value1;
  } while (value1 != '\0');
  return;
}
}   // namespace f4m_141654990

// @f4 0x1416549c0
namespace f4m_1416549c0 {
// src: PC_PDB_2019 0x1416549c0

namespace hkString
{
    // Copies up to n bytes of src into dst, skipping the call for an empty copy.
    // src: PC_PDB_2019 0x1416549c0
    void strNcpy(char* dst, char const* src, int n)
    {
        if (n)
            strncpy(dst, src, (unsigned int)n);
    }
}
}   // namespace f4m_1416549c0

// @f4 0x1416549e0
namespace f4m_1416549e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h

namespace hkString
{
    // src: PC_PDB_2019 0x1416549e0
    int strLen(const char* src);
}

// src: PC_PDB_2019 0x1416549e0 (function name)
// src: PDB 1.10.155 (parameter names)
int hkString::strLen(const char* src)
{
    return static_cast<int>(strlen(src));
}
}   // namespace f4m_1416549e0

// @f4 0x141654a00
namespace f4m_141654a00 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h

namespace hkString
{
    // src: PC_PDB_2019 0x141654a00
    void strCat(char* dst, const char* src);
}

// src: PC_PDB_2019 0x141654a00 (function name)
// src: PDB 1.10.155 (parameter names)
void hkString::strCat(char* dst, const char* src)
{
    strcat(dst, src);
}
}   // namespace f4m_141654a00

// @f4 0x141654a40
namespace f4m_141654a40 {
// src: PC_PDB_2019 0x141654a40

// The string helpers the engine's own string class carries.
class hkString
{
public:
    static void strNcat(char* dst, const char* src, int count);
};

void hkString::strNcat(char* dst, const char* src, int count)
{
    if (count != 0)
        strncat(dst, src, (unsigned int)count);
}
}   // namespace f4m_141654a40

// @f4 0x141654a60
namespace f4m_141654a60 {
// src: PC_PDB_2019 0x141654a60
//
// Converts a string to an integer in the given base.

namespace hkString {
    int atoi(char const* in, int base);
}

int hkString::atoi(char const* in, int base)
{
    return strtoul(in, 0, base);
}
}   // namespace f4m_141654a60

// @f4 0x141654a80
namespace f4m_141654a80 {
extern _locale_t DAT_145b02f10;

int64_t FUN_141654a80(const char* source, int radix)
{
    return _strtoi64_l(source, 0, radix, DAT_145b02f10);
}
}   // namespace f4m_141654a80

// @f4 0x141654aa0
namespace f4m_141654aa0 {
// src: PC_PDB_2019 0x141654aa0
// hkString::atoull
// Converts a string to an unsigned 64-bit integer in the given base, through the
// C runtime's locale aware conversion.

extern _locale_t const DAT_145b02f10;

namespace hkString
{
    unsigned __int64 atoull(char const* in, int base)
    {
        return _strtoui64_l(in, 0, base, DAT_145b02f10);
    }
}
}   // namespace f4m_141654aa0

// @f4 0x141654ac0
namespace f4m_141654ac0 {
extern _locale_t DAT_145b02f10;

float FUN_141654ac0(const char* object)
{
    return (float)_strtod_l(object, nullptr, DAT_145b02f10);
}
}   // namespace f4m_141654ac0

// @f4 0x141654af0
namespace f4m_141654af0 {
extern void (*DAT_142c17b20)(void);

void FUN_141654af0(void)
{
    DAT_142c17b20();
    return;
}
}   // namespace f4m_141654af0

// @f4 0x141654b00
namespace f4m_141654b00 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

namespace hkString
{
    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL
    };

    const char* strStr(const char* haystack, const char* needle);

    // Appends the offset of each occurrence of needle in haystack (only the first for REPLACE_ONE).
    // src: PC_PDB_2019 0x141654b00
    hkBool findAllOccurrences(const char* haystack, const char* needle, hkArray<int, hkContainerHeapAllocator>& indices, ReplaceType rtype)
    {
        const size_t needleLen = ::strlen(needle);
        const char* p = strStr(haystack, needle);
        hkBool found = false;
        while (p)
        {
            found = true;
            indices.pushBack(static_cast<int>(p - haystack));
            if (rtype == REPLACE_ONE)
            {
                break;
            }
            p = strStr(p + needleLen, needle);
        }
        return found;
    }
}
}   // namespace f4m_141654b00

// @f4 0x141654bf0
namespace f4m_141654bf0 {
extern void (*DAT_142c17fb8)(void);

void FUN_141654bf0(void)
{
    DAT_142c17fb8();
    return;
}
}   // namespace f4m_141654bf0

// @f4 0x141654c00
namespace f4m_141654c00 {
extern void (*DAT_142c17920)(void);

void FUN_141654c00(void)
{
    DAT_142c17920();
    return;
}
}   // namespace f4m_141654c00

// @f4 0x141654c10
namespace f4m_141654c10 {
bool* FUN_141654c10(bool* result, const char* a, const char* b)
{
    const char* end = b;
    bool equal = true;

    while (*end != 0)
    {
        if (a[end - b] != *end)
        {
            equal = false;
            break;
        }
        ++end;
    }

    *result = equal;
    return result;
}
}   // namespace f4m_141654c10

// @f4 0x141654c50
namespace f4m_141654c50 {
extern int (*DAT_142c17fd0)(int);

struct CompareResult_141654c50
{
    bool equal;
};

CompareResult_141654c50* FUN_141654c50(CompareResult_141654c50* result, const char* a, const char* b)
{
    if (*b != 0)
    {
        const char* pa = a;
        const char* pb = b;
        do
        {
            int ca = DAT_142c17fd0(*pa);
            int cb = DAT_142c17fd0(*pb);
            if (ca != cb)
            {
                result->equal = false;
                return result;
            }
            ++pa;
            ++pb;
        } while (*pb != 0);
    }

    result->equal = true;
    return result;
}
}   // namespace f4m_141654c50

// @f4 0x141654cc0
namespace f4m_141654cc0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkString
{
    int strLen(const char* s);

    // Whether a ends with b.
    // src: PC_PDB_2019 0x141654cc0
    hkBool endsWith(const char* a, const char* b)
    {
        int alen = strLen(a);
        int blen = strLen(b);
        if (alen < blen)
        {
            return false;
        }
        int offset = alen - blen;
        for (int i = 0; i < blen; ++i)
        {
            if (a[offset + i] != b[i])
            {
                return false;
            }
        }
        return true;
    }
}
}   // namespace f4m_141654cc0

// @f4 0x141654d50
namespace f4m_141654d50 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkString
{
    int strLen(const char* s);

    // Whether a ends with b, ignoring case.
    // src: PC_PDB_2019 0x141654d50
    hkBool endsWithCase(const char* a, const char* b)
    {
        int alen = strLen(a);
        int blen = strLen(b);
        if (alen < blen)
        {
            return false;
        }
        int offset = alen - blen;
        for (int i = 0; i < blen; ++i)
        {
            if (tolower(a[offset + i]) != tolower(b[i]))
            {
                return false;
            }
        }
        return true;
    }
}
}   // namespace f4m_141654d50

// @f4 0x141654e10
namespace f4m_141654e10 {
extern "C" char* FUN_141654c00(const char* str, int c);

namespace hkString {
int lastIndexOf(const char* str, char c);
}

// src: PC_PDB_2019 0x141654e10
int hkString::lastIndexOf(const char* str, char c)
{
    const char* found = FUN_141654c00(str, c);
    if (found != nullptr) return (int)(size_t)(found - str);
    return -1;
}
}   // namespace f4m_141654e10

// @f4 0x141654ea0
namespace f4m_141654ea0 {
uint32_t FUN_1416549e0();
void* FUN_1414ae9f0(void* array, uint32_t index);
void FUN_141654990(void* item, void* source);

void* FUN_141654ea0(void* source, void* array)
{
    uint32_t index = FUN_1416549e0();
    void* item = FUN_1414ae9f0(array, index + 1);
    FUN_141654990(item, source);
    return item;
}
}   // namespace f4m_141654ea0

// @f4 0x141654ef0
namespace f4m_141654ef0 {
// src: PC_PDB_2019 0x141654ef0 (declaration types; members are read and written at byte offsets)

int32_t FUN_1416549e0(uint8_t*);
uint8_t* FUN_1414ae9f0(uint8_t*, int32_t);
void FUN_1416549c0(uint8_t*, uint8_t*, int32_t);

uint8_t* FUN_141654ef0(uint8_t* a0, int32_t a1, uint8_t* a2)
{
    int32_t r0;
    uint8_t* r1;
    r0 = FUN_1416549e0(a0);
    r1 = FUN_1414ae9f0(a2, (int32_t)((((int32_t)r0 > (int32_t)a1) ? (uint32_t)a1 : (uint32_t)r0) + 1));
    FUN_1416549c0(r1, a0, (int32_t)(((int32_t)r0 > (int32_t)a1) ? (uint32_t)a1 : (uint32_t)r0));
    *(uint8_t*)(((uint8_t*)(uint8_t*)(int64_t)(int32_t)(((int32_t)r0 > (int32_t)a1) ? (uint32_t)a1 : (uint32_t)r0) + (int64_t)r1)) = (uint8_t)0x0;
    return r1;
}
}   // namespace f4m_141654ef0

// @f4 0x141654f60
namespace f4m_141654f60 {
void FUN_1414aea50(void*, void*);

void FUN_141654f60(void* apArg1, void* apArg2)
{
    FUN_1414aea50(apArg2, apArg1);
}
}   // namespace f4m_141654f60

// @f4 0x141654f80
namespace f4m_141654f80 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141654f60(uint64_t, uint64_t);

void FUN_141654f80(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_141654f60((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(value1 + 0x58)));
  return;
}
}   // namespace f4m_141654f80

// @f4 0x141654fb0
namespace f4m_141654fb0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141654ea0(uint64_t, uint64_t);

void FUN_141654fb0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_141654ea0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(value1 + 0x58)));
  return;
}
}   // namespace f4m_141654fb0

// @f4 0x141654fe0
namespace f4m_141654fe0 {
extern uint32_t DAT_145b02960;

void FUN_141654ef0(void* self, uint32_t index, void* value);

struct ThreadContext_141654fe0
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
    void* slot;
    void* unk58;
};

void FUN_141654fe0(void* self, uint32_t index, void* value)
{
    void* tls = TlsGetValue(DAT_145b02960);
    void* slot = ((ThreadContext_141654fe0*)tls)->unk58;
    return FUN_141654ef0(self, index, slot);
}
}   // namespace f4m_141654fe0
