// src/f4staging/f4blk_1417c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c2110
namespace f4m_1417c2110 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintAtom
{
    uint16_t unknown000;
};

struct hkMatrix3f
{
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

struct hkpConstraintMotor;

struct hkpRagdollMotorConstraintAtom : hkpConstraintAtom
{
    uint8_t m_isEnabled;
    short m_initializedOffset;
    short m_previousTargetAnglesOffset;
    uint8_t unknown008[8];
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor* m_motors[3];
};

hkpRagdollMotorConstraintAtom& FUN_1417c2110(hkpRagdollMotorConstraintAtom* object, const hkpRagdollMotorConstraintAtom& source)
{
    object->unknown000 = source.unknown000;
    object->m_isEnabled = source.m_isEnabled;
    object->m_initializedOffset = source.m_initializedOffset;
    object->m_previousTargetAnglesOffset = source.m_previousTargetAnglesOffset;
    object->m_target_bRca = source.m_target_bRca;
    object->m_motors[0] = source.m_motors[0];
    object->m_motors[1] = source.m_motors[1];
    object->m_motors[2] = source.m_motors[2];
    return *object;
}
}   // namespace f4m_1417c2110

// @f4 0x1417c2170
namespace f4m_1417c2170 {
class hkVector4f {
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
class hkRotationf {
public:
    hkVector4f m_col0, m_col1, m_col2;
};
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
struct hkpConstraintAtom {
    uint16_t m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkpSetLocalTransformsConstraintAtom& operator=(const hkpSetLocalTransformsConstraintAtom& __that);
    hkTransformf m_transformA;   // 10
    hkTransformf m_transformB;   // 50
};

// src: PC_PDB_2019 0x1417c2170 (implicit copy assignment written out)
hkpSetLocalTransformsConstraintAtom& hkpSetLocalTransformsConstraintAtom::operator=(const hkpSetLocalTransformsConstraintAtom& __that) {
    hkpConstraintAtom::operator=(__that);
    m_transformA = __that.m_transformA;
    m_transformB = __that.m_transformB;
    return *this;
}
}   // namespace f4m_1417c2170

// @f4 0x1417c21c0
#pragma push_macro("TARGET_UTIL")
#pragma push_macro("hkVector4UtilImpl")
namespace f4m_1417c21c0 {
#define hkVector4UtilImpl hkVector4UtilImpl_hdr
#undef hkVector4UtilImpl

extern const __m128 DAT_142db9e80;  // one
extern const __m128 DAT_142db9eb0;  // half
extern const __m128 DAT_142db9e00;  // sign mask
extern const __m128 DAT_142dc6c30;  // linear limit
extern const __m128 DAT_142dc6c40;  // coeff4
extern const __m128 DAT_142dc6c50;  // coeff3
extern const __m128 DAT_142dc6c60;  // coeff2
extern const __m128 DAT_142dc6c70;  // coeff1
extern const __m128 DAT_142dc6c80;  // coeff0
extern const __m128 DAT_142db9e30;  // pi over two

__forceinline static __m128 quadAsin(const __m128& xx)
{
    __m128 a = _mm_andnot_ps(DAT_142db9e00, xx);
    a = _mm_min_ps(DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(DAT_142db9e00, xx);
    __m128 lessLimit = _mm_cmplt_ps(a, DAT_142dc6c30);
    __m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);
    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);
    __m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
    __m128 zz = _mm_mul_ps(DAT_142dc6c40, z);
    zz = _mm_add_ps(DAT_142dc6c50, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dc6c60, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dc6c70, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dc6c80, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);
    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    return _mm_xor_ps(zz, sign);
}

__forceinline static __m128 quadAcos(const __m128& x)
{
    return _mm_sub_ps(DAT_142db9e30, quadAsin(x));
}

#define TARGET_UTIL hkVector4UtilImpl
template <typename FT> struct TARGET_UTIL
{
    static void __cdecl aCos(const hkVector4f& r, hkVector4f& sc);
};

// src: PC_PDB_2019 0x1417c21c0
template <>
void __cdecl TARGET_UTIL<hkFloat32>::aCos(const hkVector4f& r, hkVector4f& sc)
{
    sc.m_quad = quadAcos(r.m_quad);
}
}   // namespace f4m_1417c21c0
#pragma pop_macro("TARGET_UTIL")
#pragma pop_macro("hkVector4UtilImpl")

// @f4 0x1417c24d0
namespace f4m_1417c24d0 {
// addr: 0x1418fb330
// src: reasoned name

struct SubTask1418fb330
{
};

struct Less1418fb330
{
};

extern "C" void FUN_1417c2530(SubTask1418fb330* arr, int low, int high, Less1418fb330 comp);

void FUN_1417c24d0(SubTask1418fb330* arr, int size)
{
    Less1418fb330 comp = {};
    if (size > 1)
        FUN_1417c2530(arr, 0, size - 1, comp);
}
}   // namespace f4m_1417c24d0

// @f4 0x1417c24f0
namespace f4m_1417c24f0 {
// addr: 0x1418fb330
// src: reasoned name

struct SubTask1418fb330
{
};

struct Less1418fb330
{
};

extern "C" void FUN_1417c2530(SubTask1418fb330* arr, int low, int high, Less1418fb330 comp);

void FUN_1417c24f0(SubTask1418fb330* arr, int size)
{
    Less1418fb330 comp = {};
    if (size > 1)
        FUN_1417c2530(arr, 0, size - 1, comp);
}
}   // namespace f4m_1417c24f0

// @f4 0x1417c2510
namespace f4m_1417c2510 {
// src: PC_PDB_2019 0x1417c2510

namespace hknpSparseCompactMapUtil
{

struct Entry
{
};

}   // namespace hknpSparseCompactMapUtil

namespace hkAlgorithm
{

template<class T>
class less
{
};

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<hknpSparseCompactMapUtil::Entry, less<hknpSparseCompactMapUtil::Entry> >(
    hknpSparseCompactMapUtil::Entry *pArr, int iSize, less<hknpSparseCompactMapUtil::Entry> cmpLess);

}   // namespace hkAlgorithm
}   // namespace f4m_1417c2510

// @f4 0x1417c2530
namespace f4m_1417c2530 {
class hknpSparseCompactMapUtil
{
public:
    struct Entry
    {
        bool operator<(const Entry& other) const { return m_key < other.m_key; }

        unsigned int m_key;
        unsigned int m_value;
    };
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1417c2530
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hknpSparseCompactMapUtil::Entry Entry;
    template void quickSortRecursive<Entry, less<Entry> >(Entry* pArr, int d, int h, less<Entry> cmpLess);
}
}   // namespace f4m_1417c2530

// @f4 0x1417c2630
namespace f4m_1417c2630 {
extern void* DAT_142dbc128;

struct CompositeShape_1417c2630
{
    void* vtable;
    uint64_t unk08;
    uint16_t flags;
};

void FUN_1414d8550(CompositeShape_1417c2630* shape);

void FUN_1417c2630(CompositeShape_1417c2630* shape, int mode)
{
    if (shape == 0)
        return;
    FUN_1414d8550(shape);
    shape->vtable = &DAT_142dbc128;
    if (mode != 0)
        shape->flags |= 4;
}
}   // namespace f4m_1417c2630

// @f4 0x1417c2670
namespace f4m_1417c2670 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1417c2670(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1417c2670

// @f4 0x1417c2680
namespace f4m_1417c2680 {
// The finish-loaded flag is passed by value in the constructor call.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag() : m_finished(false) {}
    bool m_finished;
};

struct hknpShape {
    virtual void getType();
    hknpShape(hkFinishLoadedObjectFlag);

    uint64_t shapeInfo;
    uint64_t boundsInfo;
    uint64_t massInfo;
    uint64_t materialInfo;
    uint64_t collisionInfo;
    uint64_t surfaceInfo;
    uint64_t transformInfo;
    uint64_t indexInfo;
    uint64_t buildInfo;
    uint64_t debugInfo;
};

struct hknpCompositeShape : hknpShape {
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) : hknpShape(flag) {}
    void getType() override;
};

const void* getVtablehknpCompositeShape()  // src: PC_PDB_2019 0x1417c2680
{
    hknpCompositeShape u((hkFinishLoadedObjectFlag()));
    return *(const void* const*)&u;
}
}   // namespace f4m_1417c2680

// @f4 0x1417c26c0
namespace f4m_1417c26c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1417c26c0

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char DAT_142e3d290[]; // the embedded keycode string
extern const char DAT_142dc6fd0[]; // the invalid-key message string
extern const char DAT_142dc7050[]; // the expired-key message string

// ours: reads one hexadecimal digit (inlined by the compiler at its call sites, as in the game)
static inline int hexDigit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

// ours: finds a character in a string (inlined by the compiler at its call sites, as in the game)
static inline const char* findChar(const char* s, char c) {
    while (s && *s && *s != c) {
        ++s;
    }
    return s;
}

// ours: a 64-bit absolute value (inlined by the compiler at its call sites, as in the game)
static inline int64_t hkAbs64(int64_t v) {
    return v < 0 ? -v : v;
}

extern "C" int hknpProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = DAT_142e3d290;

    flyingColors = false;
    int result = 0;

    uint32_t rawVal;
    uint32_t clientHash;
    bool keyValid = false;

    if (keycode[0] == '0' && keycode[1] == 'x') {
        clientHash = 0xffffffffu;
        rawVal = 0xffffffffu;
        int digit = hexDigit(keycode[2]);
        const char* cursor = keycode + 3;
        while (digit >= 0) {
            rawVal = rawVal * 16 + digit;
            digit = hexDigit(*cursor++);
        }

        char sep = cursor[-1];
        if (sep == ':' || (sep == '-' && cursor[0] == '0' && cursor[1] == 'x')) {
            digit = hexDigit(cursor[2]);
            cursor += 3;
            while (digit >= 0) {
                clientHash = clientHash * 16 + digit;
                digit = hexDigit(*cursor++);
            }
            keyValid = (rawVal != 0 && clientHash != 0);
        }
    }

    if (!keyValid) {
        hkErrorMessage(DAT_142dc6fd0);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(DAT_142dc6fd0);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(DAT_142dc6fd0);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0xe57db6cau) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(DAT_142dc7050);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(DAT_142dc7050);
            return 2;
        }
        if (timeRemaining > 0 && timeRemaining < 3375) result = 3;
    }

    size_t dateOffset = 22;
    if (isEval) {
        dateOffset = 11;
    }
    int date[3] = { 0, 0, 0 };
    int64_t i = 0;
    int* cur = date;
    const char* dateStr = keycode + dateOffset;
    for (; i < 10; ++i) {
        if (dateStr[i] == '.') {
            break;
        }
        if (dateStr[i] == '-') {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + (dateStr[i] - '0');
    }

    date[0] -= 1970;

    int daysBeforeMonth[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] / 400 + date[0] * 365 - date[0] / 100 + date[0] / 4;
    int64_t totalDays = static_cast<int64_t>(days) + daysBeforeMonth[date[1] - 1] + (date[2] - 1);
    int64_t totalFromStr = (totalDays * 86400) >> 8;

    if (hkAbs64(totalFromStr - static_cast<int64_t>(expiryVal)) > 1012) {
        hkErrorMessage(DAT_142dc7050);
        return 2;
    }

    if (!isEval) {
        uint32_t total = 0;
        if (*clientID != '\0') {
            do {
                ++clientID;
                total = total * 23 + static_cast<int>(*clientID);
            } while (*clientID != '\0');
        }
        total ^= 0xe57db6cau;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(DAT_142dc6fd0);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}
}   // namespace f4m_1417c26c0

// @f4 0x1417c2af0
namespace f4m_1417c2af0 {
// src: PC_PDB_2019 0x1417c2af0
extern "C" void hknpCheckKeycode()
{
}
}   // namespace f4m_1417c2af0

// @f4 0x1417c2b00
namespace f4m_1417c2b00 {
const char* FUN_1417c2b00(const char* text, char value)
{
    while (text != NULL && *text != 0 && *text != value)
        ++text;
    return text;
}
}   // namespace f4m_1417c2b00

// @f4 0x1417c2b20
namespace f4m_1417c2b20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x1417c2b20
__int64 getExpiryValueFromStr_1417c2b20(const char* s)
{
    int date[3] = { 0, 0, 0 };
    int* cur = date;
    for (int64_t i = 0; i < 10; ++i)
    {
        if (s[i] == '.')
        {
            break;
        }
        if (s[i] == '-')
        {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + s[i] - '0';
    }

    date[0] -= 1970;
    int cumulative[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] * 365 + date[0] / 400 - date[0] / 100 + date[0] / 4;
    return static_cast<__int64>(days) + cumulative[date[1] - 1] + (date[2] - 1);
}
}   // namespace f4m_1417c2b20

// @f4 0x1417c2e10
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417c2e10 {
#define g_vectorfConstants DAT_143828450

class hknpMinMaxQuadTree {
public:
  struct MinMaxLevel {
    hkArray<unsigned> m_minMaxData;
    unsigned short m_xRes, m_zRes;
  };
  hkArray<MinMaxLevel> m_coarseTreeData;
  hkVector4f m_offset;
  float m_multiplier, m_invMultiplier;
  void init(int, int, const hkSimdFloat32 &, const hkSimdFloat32 &);
};

// src: PC_PDB_2019 0x1417c2e10
void hknpMinMaxQuadTree::init(int sizeX, int sizeZ,
                              const hkSimdFloat32 &minHeight,
                              const hkSimdFloat32 &maxHeight) {
  m_coarseTreeData.clear();
  sizeX /= 2;
  sizeZ /= 2;
  int levels = 1;
  for (unsigned n = hkMath::max2(sizeX, sizeZ) - 1; n; n >>= 1)
    ++levels;
  m_coarseTreeData.reserveExactly(levels);
  for (int i = 0; i < levels; ++i) {
    MinMaxLevel &level = m_coarseTreeData.expandOne();
    level.m_xRes = (hkUint16)sizeX;
    level.m_zRes = (hkUint16)sizeZ;
    level.m_minMaxData.setSize(sizeX * sizeZ * 4);
    sizeX = (sizeX + 1) / 2;
    sizeZ = (sizeZ + 1) / 2;
  }
  hkSimdFloat32 lo = minHeight - hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  hkSimdFloat32 hi = maxHeight + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  m_offset.setAll(lo);
  hkSimdFloat32 unit;
  unit.setFromFloat(1.0f / 65535.0f);
  m_multiplier = (unit * (hi - lo)).getReal();
  m_invMultiplier = 1.0f / m_multiplier;
}
}   // namespace f4m_1417c2e10
#pragma pop_macro("g_vectorfConstants")
