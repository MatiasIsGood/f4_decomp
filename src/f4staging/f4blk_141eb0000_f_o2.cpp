// src/f4staging/f4blk_141eb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ebf660
namespace f4m_141ebf660 {
struct hkSimdFloat32
{
    __m128 m_quad;
};

struct hclConstraintSet
{
    uint64_t m_vtable;
    uint64_t m_memSizeAndFlags;
    const char* m_name;
    int m_type;
};

struct hclSimClothData
{
    uint64_t m_unk00[23];
    hclConstraintSet** m_constraintSets;
    int m_numConstraintSets;
    uint32_t m_unkC4[29];
    bool m_releaseStuckParticles;
    float m_stretchFactor;
};

class hclSimClothInstance
{
public:
    uint64_t m_vtable;
    uint64_t m_memSizeAndFlags;
    const hclSimClothData* m_simClothData;
};

struct hclStandardLinkConstraintSet;
struct hclStandardLinkConstraintSetMx;
class hkVector4f;

extern void FUN_141fb8760(const hclSimClothInstance* simClothInstance, const hclStandardLinkConstraintSet* constraintSet, const hkSimdFloat32& stretchFactorSquared, hkVector4f* contactPlanes);
extern void FUN_141fb8810(const hclSimClothInstance* simClothInstance, const hclStandardLinkConstraintSetMx* constraintSet, const hkSimdFloat32& stretchFactorSquared, hkVector4f* contactPlanes);

class hclSimulateOperator
{
public:
    void _releaseStuckParticlesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const;
};

// src: PC_PDB_2019 0x141ebf660
void hclSimulateOperator::_releaseStuckParticlesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const
{
    if (simClothInstance->m_simClothData->m_releaseStuckParticles)
    {
        hkSimdFloat32 stretchFactorSquared;
        stretchFactorSquared.m_quad = _mm_set1_ps(simClothInstance->m_simClothData->m_stretchFactor);

        for (int i = 0; i < simClothInstance->m_simClothData->m_numConstraintSets; ++i)
        {
            const hclConstraintSet* constraintSet = simClothInstance->m_simClothData->m_constraintSets[i];
            switch (constraintSet->m_type)
            {
            case 1:
                FUN_141fb8760(simClothInstance, (const hclStandardLinkConstraintSet*)constraintSet, stretchFactorSquared, contactPlanes);
                break;
            case 13:
                FUN_141fb8810(simClothInstance, (const hclStandardLinkConstraintSetMx*)constraintSet, stretchFactorSquared, contactPlanes);
                break;
            }
        }
    }
}
}   // namespace f4m_141ebf660

// @f4 0x141ebf770
namespace f4m_141ebf770 {
extern __declspec(align(16)) const hkInt32 DAT_142c66af0[4];

class hclNormalsFlipper {
public:
    static void flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                               hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7);
};

// src: PC_PDB_2019 0x141ebf770
void hclNormalsFlipper::flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                                       hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7)
{
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkQuadFloat32 twoQuad = *(__m128*)DAT_142c66af0;
    hkVector4f two; two.m_quad = twoQuad;

    hkVector4f f0; f0.setAll(hkFloat32(byte_flip >> 7));
    hkVector4f f1; f1.setAll(hkFloat32((byte_flip >> 6) & 1));
    hkVector4f f2; f2.setAll(hkFloat32((byte_flip >> 5) & 1));
    hkVector4f f3; f3.setAll(hkFloat32((byte_flip >> 4) & 1));
    hkVector4f f4; f4.setAll(hkFloat32((byte_flip >> 3) & 1));
    hkVector4f f5; f5.setAll(hkFloat32((byte_flip >> 2) & 1));
    hkVector4f f6; f6.setAll(hkFloat32((byte_flip >> 1) & 1));
    hkVector4f f7; f7.setAll(hkFloat32(byte_flip & 1));

    f0.mul(two); f0.setSub(one, f0);
    f1.mul(two); f1.setSub(one, f1);
    f2.mul(two); f2.setSub(one, f2);
    f3.mul(two); f3.setSub(one, f3);
    f4.mul(two); f4.setSub(one, f4);
    f5.mul(two); f5.setSub(one, f5);
    f6.mul(two); f6.setSub(one, f6);
    f7.mul(two); f7.setSub(one, f7);

    N0.mul(f0);
    N1.mul(f1);
    N2.mul(f2);
    N3.mul(f3);
    N4.mul(f4);
    N5.mul(f5);
    N6.mul(f6);
    N7.mul(f7);
}
}   // namespace f4m_141ebf770

// @f4 0x141ebfb20
namespace f4m_141ebfb20 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hclAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const bool* isActive(char* out);
};

template <typename T>
struct hkArray
{
    static void constructWithCopy(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; i++)
            dst[i] = src[i];
    }
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        constructWithCopy(m_data + m_size, 1, &t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ebfb20
void _mergeActiveActions(hkArray<hclAction*>& actionsSource, hkArray<hclAction*>& actionsMerged)
{
    for (int i = 0; i < actionsSource.m_size; i++)
    {
        char tmp[8];
        if (*actionsSource.m_data[i]->isActive(tmp))
            actionsMerged.pushBack(actionsSource.m_data[i]);
    }
}
}   // namespace f4m_141ebfb20

// @f4 0x141ebfbd0
namespace f4m_141ebfbd0 {
// src: PC_PDB_2019 0x141ebfbd0

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char DAT_142e3d3e0[]; // the embedded keycode string
extern const char DAT_142e9cbf0[]; // the invalid-key message string
extern const char DAT_142e9cc70[]; // the expired-key message string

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

int hclProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = DAT_142e3d3e0;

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
        hkErrorMessage(DAT_142e9cbf0);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(DAT_142e9cbf0);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(DAT_142e9cbf0);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0x16d5ce4eu) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(DAT_142e9cc70);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(DAT_142e9cc70);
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
        hkErrorMessage(DAT_142e9cc70);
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
        total ^= 0x16d5ce4eu;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(DAT_142e9cbf0);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}
}   // namespace f4m_141ebfbd0

// @f4 0x141ebffe0
namespace f4m_141ebffe0 {
// Does nothing (an empty override or callback).
void FUN_141ebffe0()
{
}
}   // namespace f4m_141ebffe0

// @f4 0x141ebfff0
namespace f4m_141ebfff0 {
// Returns the absolute value of a 64-bit integer.
int64_t FUN_141ebfff0(int64_t value)
{
    return value < 0 ? -value : value;
}
}   // namespace f4m_141ebfff0
