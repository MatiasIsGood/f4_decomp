// src/f4staging/f4blk_141880000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141881040
namespace f4m_141881040 {
// FUN_141881040: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141881040(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141881040(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141881040(const uint64_t& t);
}   // namespace f4m_141881040

// @f4 0x1418810a0
namespace f4m_1418810a0 {
// FUN_1418810a0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1418810a0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418810a0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418810a0(const uint64_t& t);
}   // namespace f4m_1418810a0

// @f4 0x141881130
namespace f4m_141881130 {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;                 // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0A allocation size and flags, zero when untracked
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// A holder of one reference-counted pointer at +0.  src: inferred from the
// store to [rcx] and the release of the previously held pointee.
class RefHolder {
public:
    RefCountedObject* ptr;   // +0x00
};

// Drops the reference held by the old pointee, if any, and installs `value`
// in the holder.  src: reasoned name (RefHolder pointer assignment that releases the previous reference)
void AssignRefCountedPtr(RefHolder* self, RefCountedObject* value)
{
    RefCountedObject* old = self->ptr;
    if (old && old != value && old->refCount.memSizeAndFlags != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = old->refCount.value;
            newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
        } while (_InterlockedCompareExchange((long*)&old->refCount.value,
                                             (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            old->Destroy();
    }
    self->ptr = value;
}
}   // namespace f4m_141881130

// @f4 0x1418811a0
namespace f4m_1418811a0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418811a0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418811a0

// @f4 0x141881210
namespace f4m_141881210 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_141881210(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141881210

// @f4 0x141881280
namespace f4m_141881280 {
// Object whose control word at +8 packs a 16-bit count and a 16-bit flag.
struct RefObject {
    void** vtable;
    uint16_t refCount;
    uint16_t flag;
};

struct SmartPointer {
    RefObject* ptr;
};

void FUN_141881280(SmartPointer* self, RefObject* value) {
    RefObject* old = self->ptr;
    if (old != nullptr && old != value && old->flag != 0) {
        uint32_t expected, desired;
        for (;;) {
            expected = *(uint32_t*)&old->refCount;
            desired = expected ^ (((expected - 1) ^ expected) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&old->refCount,
                                            (long)desired, (long)expected) == (long)expected)
                break;
        }
        if ((uint16_t)desired == 0) {
            typedef void (__fastcall* ReleaseFn)(RefObject*);
            ((ReleaseFn)old->vtable[3])(old);
        }
    }
    self->ptr = value;
}
}   // namespace f4m_141881280

// @f4 0x1418812f0
namespace f4m_1418812f0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418812f0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418812f0

// @f4 0x141881380
namespace f4m_141881380 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_145b07110;
extern void FUN_14173e6f0(uint64_t, uint64_t, uint64_t, uint8_t);
extern void FUN_14173ffc0(uint64_t);
extern void FUN_1417418a0(uint64_t);
extern void FUN_141741b50(uint64_t);
extern uint64_t FUN_1418814d0(uint64_t);
extern void FUN_141882210(uint64_t, uint64_t);
extern uint64_t FUN_1418c21c0(uint64_t);

void FUN_141881380(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t *value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int64_t value6;

  value5 = 0;
  if (*(char *)(argument1 + 0x1ad) != '\0') {
    value4 = 0;
    value6 = (int64_t)*(int *)(*(int64_t *)(argument1 + 0xe0) + 8);
    if (0 < value6) {
      do {
        value3 = *(int64_t *)(**(int64_t **)(argument1 + 0xe0) + value4 * 8);
        if ((value3 != 0) && (value1 = *(int64_t *)(value3 + 8), *(char *)(value1 + 0x29) != '\0')) {
          argument2[2] = *(int64_t *)(value3 + 0x10);
          FUN_14173e6f0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1), (uint8_t)(1));
          *(uint8_t *)(value1 + 0x29) = 0;
        }
        value4 = value4 + 1;
      } while (value4 < value6);
    }
    *(uint8_t *)(argument1 + 0x1ad) = 0;
    argument2[2] = 0;
  }
  if ((DAT_145b07110 != '\0') || (FUN_1418814d0((uint64_t)(&DAT_145b07110)), DAT_145b07110 != '\0')) {
    *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 8) = 0;
    FUN_141882210((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0xe0)));
    FUN_141741b50((uint64_t)(argument1));
    *(uint8_t *)(argument1 + 0x1ac) = 0;
    FUN_1417418a0((uint64_t)(argument1));
    value4 = *(int64_t *)(*argument2 + 0xa0);
    if ((value4 != 0) && (value6 = FUN_1418c21c0((uint64_t)(value4)), 0 < *(int *)(value6 + 8))) {
      value6 = 0;
      do {
        value2 = (int64_t *)FUN_1418c21c0((uint64_t)(value4));
        ((Callback2V)(*(uint64_t *)(**(int64_t **)(value6 + *value2) + 0x20)))((uint64_t)(*(int64_t **)(value6 + *value2)), (uint64_t)(*argument2));
        value5 = value5 + 1;
        value6 = value6 + 8;
        value3 = FUN_1418c21c0((uint64_t)(value4));
      } while (value5 < *(int *)(value3 + 8));
    }
    FUN_14173ffc0((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_141881380

// @f4 0x1418814d0
namespace f4m_1418814d0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x1418814d0

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char DAT_142e3d370[]; // the embedded keycode string
extern const char DAT_142dcc7f0[]; // the invalid-key message string
extern const char DAT_142dcc870[]; // the expired-key message string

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

extern "C" int hkbProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = DAT_142e3d370;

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
        hkErrorMessage(DAT_142dcc7f0);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(DAT_142dcc7f0);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(DAT_142dcc7f0);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0xeeb647bdu) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(DAT_142dcc870);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(DAT_142dcc870);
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
        hkErrorMessage(DAT_142dcc870);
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
        total ^= 0xeeb647bdu;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(DAT_142dcc7f0);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}
}   // namespace f4m_1418814d0

// @f4 0x141881930
namespace f4m_141881930 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x141881930
__int64 getExpiryValueFromStr_141881930(const char* s)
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
}   // namespace f4m_141881930

// @f4 0x141881c50
namespace f4m_141881c50 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e30;
extern __m128 DAT_142dcc900;
extern __m128 DAT_142dcc910;
extern __m128 DAT_142dcc920;
extern __m128 DAT_142dcc930;
extern __m128 DAT_142dcc940;
extern __m128 DAT_142dcc950;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 FUN_141881c50(const __m128* input) {
    __m128 a = _mm_andnot_ps(DAT_142db9e00, *input);
    a = _mm_min_ps(DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(DAT_142db9e00, *input);

    __m128 lessLimit = _mm_cmplt_ps(a, DAT_142dcc900);

    __m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(DAT_142dcc910, z);
    zz = _mm_add_ps(DAT_142dcc920, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dcc930, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dcc940, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dcc950, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace f4m_141881c50

// @f4 0x141881d50
namespace f4m_141881d50 {
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142dcc910;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142dcc900;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142dcc920;
extern const __m128 DAT_142dcc930;
extern const __m128 DAT_142dcc940;
extern const __m128 DAT_142dcc950;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 FUN_141881d50(__m128 value)
{
    __m128 magnitude = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, value));
    __m128 sign = _mm_and_ps(value, DAT_142db9e00);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, magnitude), DAT_142db9eb0);
    __m128 isSmall = _mm_cmplt_ps(magnitude, DAT_142dcc900);
    __m128 isLarge = _mm_cmplt_ps(DAT_142db9eb0, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(DAT_142dcc910, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcc920), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcc930), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcc940), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dcc950), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(DAT_142db9e30, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(DAT_142db9e30, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_141881d50

// @f4 0x141881e70
namespace f4m_141881e70 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 DAT_142db9e00;   // 0x80000000 in every lane (sign mask)
extern const __m128 DAT_142db9e30;   // pi/2 in every lane
extern const __m128 DAT_142db9e80;   // 1.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane
extern const __m128 DAT_142dcc900;   // linearLimit: below it FUN_141881e70(x) == pi/2 - x
extern const __m128 DAT_142dcc910;   // coeff4
extern const __m128 DAT_142dcc920;   // coeff3
extern const __m128 DAT_142dcc930;   // coeff2
extern const __m128 DAT_142dcc940;   // coeff1
extern const __m128 DAT_142dcc950;   // coeff0
}

namespace hkMath {
__m128 FUN_141881e70(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(DAT_142db9e00, v);              // |r|
    __m128 sign = _mm_and_ps(DAT_142db9e00, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(DAT_142db9e80, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(DAT_142db9e80, x);
    __m128 linear = _mm_cmplt_ps(x, DAT_142dcc900);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, DAT_142db9eb0);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(DAT_142db9eb0, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &DAT_142dcc910);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(DAT_142db9e30, asin);                    // FUN_141881e70 = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141881e70
