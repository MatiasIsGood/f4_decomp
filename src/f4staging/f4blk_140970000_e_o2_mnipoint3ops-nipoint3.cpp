// src/f4staging/f4blk_140970000_e_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14097e660
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14097e660 {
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

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<SweptShape<AABB> >>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<SweptShape<AABB> >&>(shape).GetPosition(position);
}

}
}   // namespace f4m_14097e660
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14097e770
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14097e770 {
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

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<AABB>>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<AABB>&>(shape).GetPosition(position);
}

}
}   // namespace f4m_14097e770
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14097e880
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14097e880 {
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

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<AABB>(const Shape& shape, NiPoint3& position)
{
    static_cast<const AABB&>(shape).GetPosition(position);
}

}
}   // namespace f4m_14097e880
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
