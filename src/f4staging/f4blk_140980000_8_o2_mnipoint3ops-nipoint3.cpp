// src/f4staging/f4blk_140980000_8_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140988430
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140988430 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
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
void SetShapePosition<SweptShape<SweptShape<AABB> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<AABB> >&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988430
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140988590
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140988590 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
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
void SetShapePosition<SweptShape<AABB>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<AABB>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988590
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409886f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409886f0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<AABB>(Shape& shape, const NiPoint3& position)
{
    static_cast<AABB&>(shape).SetPosition(position);
}

}
}   // namespace f4m_1409886f0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
