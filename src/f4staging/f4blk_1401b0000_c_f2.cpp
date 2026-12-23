// src/f4staging/f4blk_1401b0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1401bc2b0
namespace f4m_1401bc2b0 {
// addr: 0x1401bc2b0
// src: reasoned name

struct Vec_1401bc2b0 {
    float x, y, z;
};

struct Source_1401bc2b0 {
    uint64_t pad;
    uint32_t field8;
    Vec_1401bc2b0 vec;
};

bool FUN_1401bc2b0(Source_1401bc2b0* a, Source_1401bc2b0* b)
{
    Vec_1401bc2b0 v = a->vec;
    if (b->vec.x != v.x || b->vec.y != v.y || b->vec.z != v.z) return true;
    uint32_t d0 = a->field8, d1 = b->field8;
    if (d0 != d1) return true;
    return false;
}
}   // namespace f4m_1401bc2b0

// @f4 0x1401bc370
namespace f4m_1401bc370 {
// Stand-in for the source record; the function reads two floats, at +0 and +8.
struct SourcePair
{
    float first;
    float unused04;
    float second;
};

// Stand-in for the destination record; the three written fields are at +0xc, +0x10 and +0x14.
struct DestinationPair
{
    unsigned char unused00[0xc];
    float firstAbs;
    unsigned int cleared;
    float secondAbs;
};

// Copies the absolute values of two source floats into the destination and clears the
// dword slot between them.  // src: layout from the two loads and three stores
void FUN_1401bc370(DestinationPair* destination, const SourcePair* source)
{
    float a = source->first;
    float b = source->second;
    float aa = fabsf(a);
    float bb = fabsf(b);
    destination->cleared = 0;
    destination->firstAbs = aa;
    destination->secondAbs = bb;
}
}   // namespace f4m_1401bc370

// @f4 0x1401bc3a0
namespace f4m_1401bc3a0 {
struct NiColorA;

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3&) const = 0;

    char pad08[4];
    NiPoint3 radii;   // 0x0c
};

class BGSPrimitivePlane : public BGSPrimitive
{
public:
    virtual ~BGSPrimitivePlane();
    virtual void SetColor(const NiColorA&);
    virtual void SetRadii(const NiPoint3&);
    virtual bool IsInside(const NiPoint3& aPoint) const;
};

// src: PC_PDB_2019 0x1401bc3a0
bool BGSPrimitivePlane::IsInside(const NiPoint3& aPoint) const
{
    if (aPoint.x < -radii.x || aPoint.y < -radii.y || aPoint.z < -radii.z)
        return false;
    if (aPoint.x > radii.x || aPoint.y > radii.y || aPoint.z > radii.z)
        return false;
    return true;
}
}   // namespace f4m_1401bc3a0

// @f4 0x1401bc660
namespace f4m_1401bc660 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};
template<class T> class NiPointer {
public:
    ~NiPointer();
private:
    T* m_pObject;
};

class BSFadeNode;
class NiColorA;
class BSMultiBoundShape;
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveBox : public BGSPrimitive {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
static_assert(sizeof(BGSPrimitiveBox) == 0x20, "BGSPrimitiveBox layout");

// src: PC_PDB_2019 0x1401bc660
void BGSPrimitiveBox::SetRadii(const NiPoint3& aRadii)
{
    radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}
}   // namespace f4m_1401bc660

// @f4 0x1401bc6a0
namespace f4m_1401bc6a0 {
struct NiColorA;

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3&) const = 0;

    char pad08[4];
    NiPoint3 radii;   // 0x0c
};

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    virtual ~BGSPrimitiveBox();
    virtual void SetColor(const NiColorA&);
    virtual void SetRadii(const NiPoint3&);
    virtual bool IsInside(const NiPoint3& aPoint) const;
};

// src: PC_PDB_2019 0x1401bc6a0
bool BGSPrimitiveBox::IsInside(const NiPoint3& aPoint) const
{
    if (aPoint.x < -radii.x || aPoint.y < -radii.y || aPoint.z < -radii.z)
        return false;
    if (aPoint.x > radii.x || aPoint.y > radii.y || aPoint.z > radii.z)
        return false;
    return true;
}
}   // namespace f4m_1401bc6a0

// @f4 0x1401bcad0
namespace f4m_1401bcad0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};
template<class T> class NiPointer {
public:
    ~NiPointer();
private:
    T* m_pObject;
};

class BSFadeNode;
class NiColorA;
class BSMultiBoundShape;
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveBox : public BGSPrimitive {
public:
    virtual void SetRadii(const NiPoint3& value)
    {
        radii.y = fabsf(value.y);
        radii.z = fabsf(value.z);
        radii.x = fabsf(value.x);
    }
};
class BGSPrimitiveLine : public BGSPrimitiveBox {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
extern const float DAT_1436d96b8;

static_assert(sizeof(BGSPrimitiveLine) == 0x20, "BGSPrimitiveLine layout");

// src: PC_PDB_2019 0x1401bcad0
void BGSPrimitiveLine::SetRadii(const NiPoint3& aRadii)
{
    NiPoint3 line(DAT_1436d96b8, DAT_1436d96b8, DAT_1436d96b8);
    line.x = fabsf(aRadii.x);
    BGSPrimitiveBox::SetRadii(line);
}
}   // namespace f4m_1401bcad0

// @f4 0x1401bcb70
namespace f4m_1401bcb70 {
// src: reasoned — stores an absolute radius into all three primitive extents.
void SetUniformPrimitiveRadius(void *primitive, float radius) {
  float *extents =
      reinterpret_cast<float *>(static_cast<uint8_t *>(primitive) + 0xC);
  extents[0] = extents[1] = extents[2] = fabsf(radius);
}
}   // namespace f4m_1401bcb70

// @f4 0x1401bcce0
namespace f4m_1401bcce0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};
template<class T> class NiPointer {
public:
    ~NiPointer();
private:
    T* m_pObject;
};

class BSFadeNode;
class NiColorA;
class BSMultiBoundShape;
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveSphere : public BGSPrimitive {};
class BGSPrimitiveEllipsoid : public BGSPrimitiveSphere {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
static_assert(sizeof(BGSPrimitiveEllipsoid) == 0x20, "BGSPrimitiveEllipsoid layout");

// src: PC_PDB_2019 0x1401bcce0
void BGSPrimitiveEllipsoid::SetRadii(const NiPoint3& aRadii)
{
    radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}
}   // namespace f4m_1401bcce0
