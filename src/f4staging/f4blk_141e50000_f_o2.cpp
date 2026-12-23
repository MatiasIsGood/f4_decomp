// src/f4staging/f4blk_141e50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e5f050
namespace f4m_141e5f050 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x130.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    First first;
    char unknown021[0x10f];
    Second second;

    void FUN_141e5f050();
};

void FUN_141e18b50(Second* second);
void FUN_141e18b50(First* first);

// Tears the members down, last first.
void Owner::FUN_141e5f050()
{
    FUN_141e18b50(&second);
    FUN_141e18b50(&first);
}
}   // namespace f4m_141e5f050

// @f4 0x141e5f080
namespace f4m_141e5f080 {
struct Cls_141e5f080 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    __m128 unk80;
    __m128 unk90;
    __m128 unk_a0;
    __m128 unk_b0;
    __m128 unk_c0;
    __m128 unk_d0;
    __m128 unk_e0;
    __m128 unk_f0;
    uint32_t unk100;
};

extern "C" Cls_141e5f080* FUN_141e5f080(Cls_141e5f080* self, const Cls_141e5f080* other)
{
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk20 = other->unk20;
    self->unk28 = other->unk28;
    self->unk30 = other->unk30;
    self->unk38 = other->unk38;
    self->unk40 = other->unk40;
    self->unk48 = other->unk48;
    self->unk50 = other->unk50;
    self->unk58 = other->unk58;
    self->unk60 = other->unk60;
    self->unk68 = other->unk68;
    self->unk70 = other->unk70;
    self->unk78 = other->unk78;
    self->unk80 = other->unk80;
    self->unk90 = other->unk90;
    self->unk_a0 = other->unk_a0;
    self->unk_b0 = other->unk_b0;
    self->unk_c0 = other->unk_c0;
    self->unk_d0 = other->unk_d0;
    self->unk_e0 = other->unk_e0;
    self->unk_f0 = other->unk_f0;
    self->unk100 = other->unk100;
    return self;
}
}   // namespace f4m_141e5f080

// @f4 0x141e5f170
namespace f4m_141e5f170 {
// Returns the address of 16-bit entry `index` of the array the object points to.
int16_t* FUN_141e5f170(int16_t** array, int index)
{
    return *array + index;
}
}   // namespace f4m_141e5f170

// @f4 0x141e5f180
namespace f4m_141e5f180 {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix4f.h and hkMatrix4f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkVector4f
{
public:
    void setAdd(hkVector4fParameter v0, hkVector4fParameter v1) { m_quad = _mm_add_ps(v0.m_quad, v1.m_quad); }
    void add(hkVector4fParameter a) { setAdd(*this, a); }

    hkQuadFloat32 m_quad;
};

class hkMatrix4f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x141e5f180
    void _add(const hkMatrix4f& a);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <>
inline const hkVector4f& hkMatrix4f::getColumn<0>() const
{
    return m_col0;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<1>() const
{
    return m_col1;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<2>() const
{
    return m_col2;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<3>() const
{
    return m_col3;
}

// src: PC_PDB_2019 0x141e5f180 (function name)
void hkMatrix4f::_add(const hkMatrix4f& a)
{
    m_col0.add(a.getColumn<0>());
    m_col1.add(a.getColumn<1>());
    m_col2.add(a.getColumn<2>());
    m_col3.add(a.getColumn<3>());
}
}   // namespace f4m_141e5f180

// @f4 0x141e5f1b0
namespace f4m_141e5f1b0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141e5f1b0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141e5f1b0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e5f1b0

// @f4 0x141e5fad0
namespace f4m_141e5fad0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x4];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x1b];
    void* m38; // +0x38
    uint8_t pad40[0x4];
    unsigned char m44; // +0x44
    uint8_t pad45[0xb];
    void* m50; // +0x50
    uint8_t pad58[0x4];
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0xb];
    void* m68; // +0x68
    uint8_t pad70[0x4];
    unsigned char m74; // +0x74
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x1c];
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0xc];
    void* m50; // +0x50
    int m58; // +0x58
    uint8_t pad5c[0xc];
    void* m68; // +0x68
    int m70; // +0x70
};

void FUN_141e5f080(void*, void*, int, void*);

void FUN_141e5fad0(Object* apArg1, int apArg2, int apArg3, Object2* apArg4)
{
    FUN_141e5f080(apArg4, apArg1, apArg3, apArg4);
    apArg4->m10 = ((uint8_t*)apArg1->m10 + ((unsigned __int64)(unsigned int)(apArg1->m1c * apArg2)));
    apArg4->m38 = ((uint8_t*)apArg1->m38 + ((unsigned __int64)(unsigned int)(apArg1->m44 * apArg2)));
    apArg4->m50 = ((uint8_t*)apArg1->m50 + ((unsigned __int64)(unsigned int)(apArg1->m5c * apArg2)));
    void* value3 = (uint8_t*)apArg1->m68 + ((unsigned __int64)(unsigned int)(apArg1->m74 * apArg2));
    apArg4->m18 = apArg3;
    apArg4->m40 = apArg3;
    apArg4->m58 = apArg3;
    apArg4->m70 = apArg3;
    apArg4->m68 = value3;
}
}   // namespace f4m_141e5fad0

// @f4 0x141e5fb70
namespace f4m_141e5fb70 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e5fb70(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e5fb70
