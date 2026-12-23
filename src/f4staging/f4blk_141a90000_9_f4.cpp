// src/f4staging/f4blk_141a90000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141a99730
namespace f4m_141a99730 {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(const class hkStringPtr& s);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

int FUN_1416ddfb0(int id, const char* description, const char* file, int line);     // hkError::messageAssert

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const;
    hkxAttribute* FUN_141a99bb0(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99730
hkResult hkxAttributeGroup::getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const
{
    const hkxAttribute* attribute = FUN_141a99bb0(name);
    if (attribute)
    {
        floatOut = attribute->m_value->m_vec[0];
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        FUN_1416ddfb0(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x8e);
    }
    return HK_FAILURE;
}
}   // namespace f4m_141a99730

// @f4 0x141a99830
namespace f4m_141a99830 {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(const class hkStringPtr& s);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

int FUN_1416ddfb0(int id, const char* description, const char* file, int line);     // hkError::messageAssert

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const;
    hkxAttribute* FUN_141a99bd0(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99830
hkResult hkxAttributeGroup::getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const
{
    const hkxAttribute* attribute = FUN_141a99bd0(name);
    if (attribute)
    {
        vectorOut.m_quad = _mm_loadu_ps(attribute->m_value->m_vec);
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        FUN_1416ddfb0(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x9f);
    }
    return HK_FAILURE;
}
}   // namespace f4m_141a99830

// @f4 0x141a99930
namespace f4m_141a99930 {
// src: PC_PDB_2019 0x141a99930 (hkxAttributeGroup::getQuaternionValue, Havok/Common/SceneData/Attributes/hkxAttributeGroup.cpp)
// Looks up an animated quaternion attribute by name and copies its first key into quaternionOut;
// warns (when asked to) and fails if the group has no such attribute.

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int e) : m_enum(e) {}

    int m_enum;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void load4(const float* p) { m_quad = _mm_loadu_ps(p); }

    __m128 m_quad;
};

// src: Havok (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

// src: Havok (hkxAnimatedQuaternion: hkReferencedObject header, then hkArray<hkReal> m_quaternions)
class hkxAnimatedQuaternion
{
public:
    void* m_vtable;              // 00
    int m_memSizeAndRefCount;    // 08
    float* m_quaternions;        // 10 hkArray<hkReal>::m_data
};

// src: Havok (hkOstream)
class hkOstream
{
public:
    virtual ~hkOstream();

    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(const hkStringPtr& str);

    int m_memSizeAndRefCount;   // 08 hkReferencedObject
    void* m_writer;             // 10 hkRefPtr<hkStreamWriter>
};

// src: Havok (hkErrStream)
class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

// hkError::messageWarning (src: Havok HK_WARN), not bound in the shared symbol map.
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (hkxAttributeGroup)
struct hkxAttributeGroup
{
    hkResult getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const;

    hkStringPtr m_name;         // 00
};

// hkxAttributeGroup::findQuaternionAttributeByName (src: Havok), not bound in the shared symbol map.
const hkxAnimatedQuaternion* FUN_141a99bf0(const hkxAttributeGroup* group, const char* name);

hkResult hkxAttributeGroup::getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const
{
    const hkxAnimatedQuaternion* q = FUN_141a99bf0(this, name);
    if (q)
    {
        quaternionOut.m_vec.load4(q->m_quaternions);
        return hkResult(0);
    }

    if (warnIfNotFound)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Quaternion attribute " << name << " not found in " << m_name << " attribute group";
        FUN_1416ddfb0(0xabbaab81, assertBuf, "Attributes\\hkxAttributeGroup.cpp", 176);
    }
    return hkResult(1);
}
}   // namespace f4m_141a99930

// @f4 0x141a99f30
namespace f4m_141a99f30 {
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
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other);
    const char* m_stringAndFlag;
};

class hkRefVariant
{
public:
    hkRefVariant(const hkRefVariant& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }
    hkReferencedObject* m_pntr;
};

struct hkxAttribute
{
    hkStringPtr m_name;
    hkRefVariant m_value;
};

struct hkTrait { template <int N> struct TraitBool {}; };

struct hkArrayUtil
{
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141a99f30
template <>
void hkArrayUtil::constructWithArray<hkxAttribute>(hkxAttribute* t, int n, const hkxAttribute* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkxAttribute(tcopy[i]);
}
}   // namespace f4m_141a99f30
