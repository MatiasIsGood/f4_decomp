// src/f4staging/f4blk_141930000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141933000
namespace f4m_141933000 {
extern uint64_t FUN_1414ffa80(uint64_t);
extern uint64_t FUN_1417c5180(void);

uint64_t FUN_141933000(int argument1,uint64_t argument2)
{
  uint64_t value1;
  int64_t value2;

  if (argument1 == 0x19) {
    value1 = FUN_1414ffa80((uint64_t)(argument2));
    return value1;
  }
  value2 = FUN_1417c5180();
  return (uint64_t)(uint32_t)(int)*(short *)(value2 + 0x10);
}
}   // namespace f4m_141933000

// @f4 0x141933030
namespace f4m_141933030 {
class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_REAL,
        TYPE_VECTOR4,
        TYPE_QUATERNION,
        TYPE_MATRIX3,
        TYPE_ROTATION,
        TYPE_QSTRANSFORM,
        TYPE_MATRIX4,
        TYPE_TRANSFORM,
        TYPE_ZERO,
        TYPE_POINTER,
        TYPE_FUNCTIONPOINTER,
        TYPE_ARRAY,
        TYPE_INPLACEARRAY,
        TYPE_ENUM,
        TYPE_STRUCT,
        TYPE_SIMPLEARRAY,
        TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT,
        TYPE_CSTRING,
        TYPE_ULONG,
        TYPE_FLAGS,
        TYPE_HALF,
        TYPE_STRINGPTR,
        TYPE_RELARRAY,
        TYPE_MAX
    };
};

class hkVariantDataUtil
{
public:
    static int calcNumReals(hkClassMember::Type type, int tupleSize);
};

// src: PC_PDB_2019 0x141933030
int hkVariantDataUtil::calcNumReals(hkClassMember::Type type, int tupleSize)
{
    if (tupleSize <= 0)
    {
        tupleSize = 1;
    }
    switch (type)
    {
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_HALF:
            return tupleSize;
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
            return tupleSize * 4;
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
            return tupleSize * 12;
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
            return tupleSize * 16;
        default:
            return 0;
    }
}
}   // namespace f4m_141933030

// @f4 0x1419330b0
namespace f4m_1419330b0 {
typedef int16_t hkInt16;
typedef float hkReal;

class hkHalf
{
public:
    void operator=(const float& f)
    {
        union
        {
            float f;
            int i;
        } u;
        u.f = f;
        m_value = hkInt16(u.i >> 16);
    }

    hkInt16 m_value;
};

class hkClassMember
{
public:
    enum Type
    {
        TYPE_HALF = 32
    };
};

class hkVariantDataUtil
{
public:
    static int calcNumReals(hkClassMember::Type type, int tupleSize);
    static void setReals(hkClassMember::Type type, int tupleSize, const hkReal* src, void* data, int numRealsIn);
};

// Stores floats into a real or half-float member (all of its values when numRealsIn is negative).
// src: PC_PDB_2019 0x1419330b0
void hkVariantDataUtil::setReals(hkClassMember::Type type, int tupleSize, const hkReal* src, void* data, int numRealsIn)
{
    const int numReals = calcNumReals(type, tupleSize);
    numRealsIn = (numRealsIn < 0) ? numReals : numRealsIn;
    if (numRealsIn > numReals)
        return;

    if (type == hkClassMember::TYPE_HALF)
    {
        hkHalf* dst = static_cast<hkHalf*>(data);
        for (int i = 0; i < numRealsIn; i++)
            dst[i] = src[i];
    }
    else
    {
        hkReal* dst = static_cast<hkReal*>(data);
        for (int i = 0; i < numRealsIn; i++)
            dst[i] = src[i];
    }
}
}   // namespace f4m_1419330b0

// @f4 0x141933250
namespace f4m_141933250 {
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef float hkReal;

class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
    // hkContainerHeapAllocator::s_alloc
    static hkMemoryAllocator DAT_14382a4d0;
};

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n)
        {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::DAT_14382a4d0, this, newSize, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkHalf
{
public:
    operator float() const
    {
        union
        {
            int i;
            float f;
        } u;
        u.i = (m_value << 16);
        return u.f;
    }

    hkInt16 m_value;
};

class hkClassMember
{
public:
    enum Type
    {
        TYPE_HALF = 32
    };
};

class hkVariantDataUtil
{
public:
    static int calcNumReals(hkClassMember::Type type, int tupleSize);
    static const hkReal* getReals(hkClassMember::Type type, int tupleSize, const void* data, hkArray<hkUint8, hkContainerHeapAllocator>& buffer);
};

// The member's values as floats: half floats are expanded into buffer, real members are returned in place. Null for a
// non-real member.
// src: PC_PDB_2019 0x141933250
const hkReal* hkVariantDataUtil::getReals(hkClassMember::Type type, int tupleSize, const void* data, hkArray<hkUint8, hkContainerHeapAllocator>& buffer)
{
    const int numReals = calcNumReals(type, tupleSize);
    if (numReals <= 0)
        return 0;

    if (type == hkClassMember::TYPE_HALF)
    {
        buffer.setSize(numReals * int(sizeof(hkReal)));
        hkReal* dst = reinterpret_cast<hkReal*>(buffer.begin());
        const hkHalf* src = static_cast<const hkHalf*>(data);
        for (int i = 0; i < numReals; i++)
            dst[i] = src[i];
        return dst;
    }
    return static_cast<const hkReal*>(data);
}
}   // namespace f4m_141933250

// @f4 0x1419333a0
namespace f4m_1419333a0 {
class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;

struct hkVariant
{
    void* m_object;
    const hkClass* m_class;
};

class hkClassMember
{
public:
    enum Type
    {
        TYPE_POINTER = 20,
        TYPE_STRUCT = 25,
        TYPE_VARIANT = 28
    };
};

class hkVariantDataUtil
{
public:
    static hkVariant getObject(hkClassMember::Type type, const hkClass* klass, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg, const void* data);
    static hkVariant getVariantWithMostDerivedClass(const hkClass* klass, const void* obj, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg);
};

// src: PC_PDB_2019 0x1419333a0
hkVariant hkVariantDataUtil::getObject(hkClassMember::Type type, const hkClass* klass, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg, const void* data)
{
    switch (type)
    {
    case hkClassMember::TYPE_POINTER:
        return getVariantWithMostDerivedClass(klass, *static_cast<void* const*>(data), vtableReg, classReg);
    case hkClassMember::TYPE_STRUCT:
        return getVariantWithMostDerivedClass(klass, data, vtableReg, classReg);
    case hkClassMember::TYPE_VARIANT:
        return *static_cast<const hkVariant*>(data);
    default:
        {
            hkVariant v;
            v.m_object = 0;
            v.m_class = 0;
            return v;
        }
    }
}
}   // namespace f4m_1419333a0

// @f4 0x141933440
namespace f4m_141933440 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t FUN_1414ff3b0(uint64_t);

void FUN_141933440(uint64_t argument1,int64_t *argument2,int64_t *argument3)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;

  value2 = ((Callback2R)(*(uint64_t *)(*argument2 + 0x30)))((uint64_t)(argument2), (uint64_t)(argument1));
  if (value2 != 0) {
    value1 = *argument3;
    value3 = FUN_1414ff3b0((uint64_t)(value2));
    ((Callback2V)(*(uint64_t *)(value1 + 0x28)))((uint64_t)(argument3), (uint64_t)(value3));
  }
  return;
}
}   // namespace f4m_141933440

// @f4 0x1419335d0
namespace f4m_1419335d0 {
class hkBool {
public:
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkClass {
public:
    hkBool hasVtable() const;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkVariantDataUtil {
    static void setPointer(const hkClass& cls, void* obj, void** dst, hkBool isReferenced);
};

// src: PC_PDB_2019 0x1419335d0
void hkVariantDataUtil::setPointer(const hkClass& cls, void* obj, void** dst, hkBool isReferenced)
{
    if (cls.hasVtable().m_bool && isReferenced.m_bool)
    {
        hkReferencedObject* n = (hkReferencedObject*)obj;
        if (n)
            n->addReference();
        hkReferencedObject* o = (hkReferencedObject*)*dst;
        if (o)
            o->removeReference();
    }
    *dst = obj;
}
}   // namespace f4m_1419335d0

// @f4 0x141933680
namespace f4m_141933680 {
struct Form_141933680 {
    uint64_t unk00;
    uint64_t unk08;
    int16_t unk10;
};

void* FUN_1417c5180(int type);
int FUN_1414ffa80(void* arg);

int64_t FUN_141933680(int type, void* arg)
{
    if (type != 0x19) {
        Form_141933680* form = (Form_141933680*)FUN_1417c5180(type);
        return form->unk10;
    }
    return FUN_1414ffa80(arg);
}
}   // namespace f4m_141933680

// @f4 0x1419336b0
namespace f4m_1419336b0 {
typedef size_t hk_size_t;

class hkClass;

class hkClassMember
{
public:
    enum Type
    {
        TYPE_ARRAY = 22,
        TYPE_ENUM = 24,
        TYPE_FLAGS = 31
    };
};

class hkVariantDataUtil
{
public:
    static hk_size_t calcBasicElementSize(hkClassMember::Type type, const hkClass* klass);
    static hk_size_t calcElementSize(hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleSize);
};

// Size of one member of this type: an array member is the hkArray itself; enums and flags use their storage type.
// src: PC_PDB_2019 0x1419336b0
hk_size_t hkVariantDataUtil::calcElementSize(hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleSize)
{
    hk_size_t size;
    switch (type)
    {
    case hkClassMember::TYPE_ARRAY:
        return 16;  // sizeof(hkArray<char>)
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
        size = calcBasicElementSize(subType, klass);
        break;
    default:
        size = calcBasicElementSize(type, klass);
        break;
    }
    if (tupleSize > 0)
        size *= tupleSize;
    return size;
}
}   // namespace f4m_1419336b0

// @f4 0x141933700
namespace f4m_141933700 {
// src: PC_PDB_2019 0x141933700
// src: PC_PDB_2019 0x141933700

class hkBool;
struct hkClassMember {
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4,
        TYPE_INT16 = 5,
        TYPE_UINT16 = 6,
        TYPE_INT32 = 7,
        TYPE_UINT32 = 8,
        TYPE_INT64 = 9,
        TYPE_UINT64 = 10
    };
};

extern "C" void __cdecl FUN_1416550a0(void* dst, const void* src, int numBytes);

struct hkVariantDataUtil {
    static void __cdecl convertBoolToTypeArray(const hkBool* src, hkClassMember::Type dstType, void* dst, int numElements);
    static void __cdecl convertInt64ToTypeArray(const int64_t* src, hkClassMember::Type dstType, void* dst, int numElements);
    static void __cdecl convertTypeToInt32Array(hkClassMember::Type type, const void* src, void* dst, int numElements);
};

void __cdecl hkVariantDataUtil::convertTypeToInt32Array(hkClassMember::Type type, const void* src, void* dst, int numElements) {
    int32_t* out = (int32_t*)dst;
    switch (type) {
        case hkClassMember::TYPE_BOOL:
            convertBoolToTypeArray((const hkBool*)src, hkClassMember::TYPE_INT32, dst, numElements);
            break;
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
            FUN_1416550a0(dst, src, numElements * 4);
            break;
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
            convertInt64ToTypeArray((const int64_t*)src, hkClassMember::TYPE_INT32, dst, numElements);
            break;
        case hkClassMember::TYPE_CHAR:
            for (int i = 0; i < numElements; ++i) out[i] = ((const int8_t*)src)[i];
            break;
        case hkClassMember::TYPE_INT8:
            for (int i = 0; i < numElements; ++i) out[i] = ((const int8_t*)src)[i];
            break;
        case hkClassMember::TYPE_UINT8:
            for (int i = 0; i < numElements; ++i) out[i] = ((const uint8_t*)src)[i];
            break;
        case hkClassMember::TYPE_INT16:
            for (int i = 0; i < numElements; ++i) out[i] = ((const int16_t*)src)[i];
            break;
        case hkClassMember::TYPE_UINT16:
            for (int i = 0; i < numElements; ++i) out[i] = ((const uint16_t*)src)[i];
            break;
        default:
            break;
    }
}
}   // namespace f4m_141933700

// @f4 0x141933850
namespace f4m_141933850 {
extern "C" {
    void FUN_141933d30(int mode, const void* src, void* dst, int count);
    void FUN_1416550a0(void* dst, const void* src, int bytes);
}

// src: PC_PDB_2019 0x141933850
void fn_141933850(const int* src, int type, void* dst, int count) {
    switch (type) {
    case 1:
        FUN_141933d30(7, src, dst, count);
        break;
    case 7:
    case 8:
        FUN_1416550a0(dst, src, count * 4);
        break;
    case 2:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 3:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 4:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 5:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 6:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 9:
        for (int i = 0; i < count; ++i) ((long long*)dst)[i] = (long long)src[i];
        break;
    case 10:
        for (int i = 0; i < count; ++i) ((long long*)dst)[i] = (long long)src[i];
        break;
    default:
        break;
    }
}
}   // namespace f4m_141933850

// @f4 0x1419339f0
namespace f4m_1419339f0 {
extern "C" {
    void FUN_141933d30(int mode, const void* src, void* dst, int count);
    void FUN_1416550a0(void* dst, const void* src, int bytes);
}

// src: PC_PDB_2019 0x1419339f0
void fn_1419339f0(const unsigned int* src, int type, void* dst, int count) {
    switch (type) {
    case 1:
        FUN_141933d30(8, src, dst, count);
        break;
    case 7:
    case 8:
        FUN_1416550a0(dst, src, count * 4);
        break;
    case 2:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 3:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 4:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 5:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 6:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 9:
        for (int i = 0; i < count; ++i) ((unsigned long long*)dst)[i] = (unsigned long long)src[i];
        break;
    case 10:
        for (int i = 0; i < count; ++i) ((unsigned long long*)dst)[i] = (unsigned long long)src[i];
        break;
    default:
        break;
    }
}
}   // namespace f4m_1419339f0

// @f4 0x141933b90
namespace f4m_141933b90 {
extern "C" {
    void FUN_141933d30(int mode, const void* src, void* dst, int count);
    void FUN_1416550a0(void* dst, const void* src, int bytes);
}

// src: PC_PDB_2019 0x141933b90
void fn_141933b90(const unsigned long long* src, int type, void* dst, int count) {
    switch (type) {
    case 1:
        FUN_141933d30(9, src, dst, count);
        break;
    case 9:
    case 10:
        FUN_1416550a0(dst, src, count * 8);
        break;
    case 2:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 3:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 4:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 5:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 6:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 7:
        for (int i = 0; i < count; ++i) ((unsigned int*)dst)[i] = (unsigned int)src[i];
        break;
    case 8:
        for (int i = 0; i < count; ++i) ((unsigned int*)dst)[i] = (unsigned int)src[i];
        break;
    default:
        break;
    }
}
}   // namespace f4m_141933b90

// @f4 0x141933d30
namespace f4m_141933d30 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    operator bool() const { return m_bool != 0; }

    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void FUN_1416550a0(void* dst, const void* src, int n);
};

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID,
        TYPE_BOOL
    };

    struct TypeProperties
    {
        hkEnum<Type, hkUint8> m_type;
        const char* m_name;
        short m_size;
        short m_align;
    };

    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

class hkVariantDataUtil
{
public:
    static void convertTypeToBoolArray(hkClassMember::Type srcType, const void* srcIn, hkBool* dst, int size);
};

// Reads an array of the source type's size as bools (non-zero = true).
// src: PC_PDB_2019 0x141933d30
void hkVariantDataUtil::convertTypeToBoolArray(hkClassMember::Type srcType, const void* srcIn, hkBool* dst, int size)
{
    if (srcType == hkClassMember::TYPE_BOOL)
    {
        hkString::FUN_1416550a0(dst, srcIn, size);
        return;
    }

    const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(srcType);
    switch (props.m_size)
    {
    case 1:
    {
        const hkUint8* src = static_cast<const hkUint8*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    case 2:
    {
        const hkUint16* src = static_cast<const hkUint16*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    case 4:
    {
        const hkUint32* src = static_cast<const hkUint32*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    case 8:
    {
        const hkUint64* src = static_cast<const hkUint64*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    default:
        break;
    }
}
}   // namespace f4m_141933d30

// @f4 0x141933e60
namespace f4m_141933e60 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkBool
{
public:
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void FUN_1416550a0(void* dst, const void* src, int n);
};

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID,
        TYPE_BOOL
    };

    struct TypeProperties
    {
        hkEnum<Type, hkUint8> m_type;
        const char* m_name;
        short m_size;
        short m_align;
    };

    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

class hkVariantDataUtil
{
public:
    static void convertBoolToTypeArray(const hkBool* src, hkClassMember::Type dstType, void* dstIn, int size);
};

// Writes each bool as 0/1 into an array of the destination type's size.
// src: PC_PDB_2019 0x141933e60
void hkVariantDataUtil::convertBoolToTypeArray(const hkBool* src, hkClassMember::Type dstType, void* dstIn, int size)
{
    if (dstType == hkClassMember::TYPE_BOOL)
    {
        hkString::FUN_1416550a0(dstIn, src, size);
        return;
    }

    const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(dstType);
    switch (props.m_size)
    {
    case 1:
    {
        hkUint8* dst = static_cast<hkUint8*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    case 2:
    {
        hkUint16* dst = static_cast<hkUint16*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    case 4:
    {
        hkUint32* dst = static_cast<hkUint32*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    case 8:
    {
        hkUint64* dst = static_cast<hkUint64*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    default:
        break;
    }
}
}   // namespace f4m_141933e60

// @f4 0x141933f90
namespace f4m_141933f90 {
extern void FUN_1416550a0(void *dst, const void *src, int bytes);

class hkVariantDataUtil {
public:
    typedef hkClassMember::Type Type;
    static void convertBoolToTypeArray(const hkBool *, Type, void *, int);
    static void convertInt64ToTypeArray(const __int64 *, Type, void *, int);
    static void convertUint32ToTypeArray(const unsigned *, Type, void *, int);
    static void convertInt32ToTypeArray(const int *, Type, void *, int);
    static void convertTypeToBoolArray(Type, const void *, hkBool *, int);
    static void convertTypeToInt32Array(Type, const void *, int *, int);
    static void convertTypeToTypeArray(Type srcType, const void *src, Type dstType, void *dst, int size);
};

// src: PC_PDB_2019 0x141933f90
void hkVariantDataUtil::convertTypeToTypeArray(Type srcType, const void *src, Type dstType, void *dst, int size)
{
    if (srcType == dstType) {
        FUN_1416550a0(dst, src, hkClassMember::getClassMemberTypeProperties(srcType).m_size * size);
        return;
    }
    switch (srcType) {
    case hkClassMember::TYPE_BOOL:
        convertBoolToTypeArray(static_cast<const hkBool *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
        convertInt64ToTypeArray(static_cast<const __int64 *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_UINT32:
        convertUint32ToTypeArray(static_cast<const unsigned *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_INT32:
        convertInt32ToTypeArray(static_cast<const int *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16: {
        if (dstType == hkClassMember::TYPE_BOOL) {
            convertTypeToBoolArray(srcType, src, static_cast<hkBool *>(dst), size);
            break;
        }
        const hkClassMember::TypeProperties &source = hkClassMember::getClassMemberTypeProperties(srcType);
        const hkClassMember::TypeProperties &dest = hkClassMember::getClassMemberTypeProperties(dstType);
        if (source.m_size == dest.m_size) {
            FUN_1416550a0(dst, src, source.m_size * size);
            break;
        }
        const int srcStride = 64 * source.m_size;
        const int dstStride = 64 * dest.m_size;
        int buffer[64];
        while (size > 0) {
            const int count = size <= 64 ? size : 64;
            convertTypeToInt32Array(srcType, src, buffer, count);
            convertInt32ToTypeArray(buffer, dstType, dst, count);
            size -= count;
            src = static_cast<const char *>(src) + srcStride;
            dst = static_cast<char *>(dst) + dstStride;
        }
        break;
    }
    case hkClassMember::TYPE_HALF:
        if (dstType == hkClassMember::TYPE_REAL)
            for (int i = 0; i < size; ++i)
                static_cast<float *>(dst)[i] = static_cast<const hkHalf *>(src)[i].getReal();
        break;
    case hkClassMember::TYPE_REAL:
        if (dstType == hkClassMember::TYPE_HALF)
            for (int i = 0; i < size; ++i)
                static_cast<hkHalf *>(dst)[i].setReal<false>(static_cast<const float *>(src)[i]);
        break;
    }
}
}   // namespace f4m_141933f90
