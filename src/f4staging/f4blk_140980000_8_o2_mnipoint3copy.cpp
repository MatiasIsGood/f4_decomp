// src/f4staging/f4blk_140980000_8_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140988510
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140988510 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    void SetPosition(const NiPoint3& position)
    {
        origin = position;
        distance = normal.Dot(position);
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<SweptShape<HalfSpace> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<HalfSpace> >&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988510
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140988670
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140988670 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    void SetPosition(const NiPoint3& position)
    {
        origin = position;
        distance = normal.Dot(position);
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<HalfSpace>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<HalfSpace>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988670
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1409887d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1409887d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    void SetPosition(const NiPoint3& position)
    {
        origin = position;
        distance = normal.Dot(position);
    }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<HalfSpace>(Shape& shape, const NiPoint3& position)
{
    static_cast<HalfSpace&>(shape).SetPosition(position);
}

}
}   // namespace f4m_1409887d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
