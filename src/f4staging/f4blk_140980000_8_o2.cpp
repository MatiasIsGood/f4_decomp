// src/f4staging/f4blk_140980000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"

// @f4 0x140988040
namespace f4m_140988040 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x38 and size 4.
void FUN_140988040(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x38, 4, 0);
}
}   // namespace f4m_140988040

// @f4 0x140988070
namespace f4m_140988070 {
void FUN_140d09eb0(void* a1, const char* a2, unsigned int a3, unsigned int a4, unsigned int a5);

void FUN_140988070(void* a1, const char* a2) {
    FUN_140d09eb0(a1, a2 + 4, 0x9c, 4, 0);
}
}   // namespace f4m_140988070

// @f4 0x1409880a0
namespace f4m_1409880a0 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x40 and size 4.
void FUN_1409880a0(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x40, 4, 0);
}
}   // namespace f4m_1409880a0

// @f4 0x1409880d0
namespace f4m_1409880d0 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x44 and size 4.
void FUN_1409880d0(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x44, 4, 0);
}
}   // namespace f4m_1409880d0

// @f4 0x140988100
namespace f4m_140988100 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x3c and size 4.
void FUN_140988100(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x3c, 4, 0);
}
}   // namespace f4m_140988100

// @f4 0x140988130
namespace f4m_140988130 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x2c and size 4.
void FUN_140988130(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x2c, 4, 0);
}
}   // namespace f4m_140988130

// @f4 0x140988160
namespace f4m_140988160 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x30 and size 4.
void FUN_140988160(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x30, 4, 0);
}
}   // namespace f4m_140988160

// @f4 0x140988190
namespace f4m_140988190 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x28 and size 4.
void FUN_140988190(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x28, 4, 0);
}
}   // namespace f4m_140988190

// @f4 0x1409881c0
namespace f4m_1409881c0 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x7c and size 4.
void FUN_1409881c0(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x7c, 4, 0);
}
}   // namespace f4m_1409881c0

// @f4 0x1409881f0
namespace f4m_1409881f0 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x30 and size 4.
void FUN_1409881f0(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x30, 4, 0);
}
}   // namespace f4m_1409881f0

// @f4 0x140988220
namespace f4m_140988220 {
// src: shared symbols file — sibling of ForwardFixedPayload (0x1409882e0), which forwards a 24-byte payload;
// this variant forwards a 52-byte payload. FUN_140d09eb0 appends byteCount bytes from data into buffer,
// growing the buffer as needed, and returns a pointer to the appended region.
void FUN_140d09eb0(void* buffer, const void* data, uint32_t byteCount, uint32_t alignment, uint32_t flags);

void ForwardFixedPayload52(void* buffer, const uint8_t* data) {
    const uint32_t alignment = 4;
    FUN_140d09eb0(buffer, data + 4, alignment + 0x30, alignment, 0);
}
}   // namespace f4m_140988220

// @f4 0x140988250
namespace f4m_140988250 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x2c and size 4.
void FUN_140988250(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x2c, 4, 0);
}
}   // namespace f4m_140988250

// @f4 0x140988280
namespace f4m_140988280 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x1c and size 4.
void FUN_140988280(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x1c, 4, 0);
}
}   // namespace f4m_140988280

// @f4 0x1409882b0
namespace f4m_1409882b0 {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void FUN_140d09eb0(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0x20-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0x20];  // 04
};

// src: reasoned name. Reads the record body (0x20 bytes, 4-byte aligned) from the stream.
void FUN_1409882b0(RecordStream* stream, HeaderedRecord* record)
{
    FUN_140d09eb0(stream, record->body, 0x20, 4, 0);
}
}   // namespace f4m_1409882b0

// @f4 0x1409882e0
namespace f4m_1409882e0 {
uintptr_t FUN_140d09eb0(void* context, void* payload, unsigned int size,
                      unsigned int alignment, unsigned int flags);

// src: REASONED forwards a payload after its header with fixed size and alignment.
uintptr_t ForwardFixedPayload(void* context, void* record) {
    return FUN_140d09eb0(context, static_cast<unsigned char*>(record) + 4, 24, 4, 0);
}
}   // namespace f4m_1409882e0

// @f4 0x140988310
namespace f4m_140988310 {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void FUN_140d09eb0(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0x5c-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0x5c];  // 04
};

// src: reasoned name. Reads the record body (0x5c bytes, 4-byte aligned) from the stream.
void FUN_140988310(RecordStream* stream, HeaderedRecord* record)
{
    FUN_140d09eb0(stream, record->body, 0x5c, 4, 0);
}
}   // namespace f4m_140988310

// @f4 0x140988340
namespace f4m_140988340 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x20 and size 4.
void FUN_140988340(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x20, 4, 0);
}
}   // namespace f4m_140988340

// @f4 0x140988370
namespace f4m_140988370 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x24 and size 4.
void FUN_140988370(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x24, 4, 0);
}
}   // namespace f4m_140988370

// @f4 0x1409883a0
namespace f4m_1409883a0 {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void FUN_140d09eb0(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0x1c-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0x1c];  // 04
};

// src: reasoned name. Reads the record body (0x1c bytes, 4-byte aligned) from the stream.
void FUN_1409883a0(RecordStream* stream, HeaderedRecord* record)
{
    FUN_140d09eb0(stream, record->body, 0x1c, 4, 0);
}
}   // namespace f4m_1409883a0

// @f4 0x1409883d0
namespace f4m_1409883d0 {
class RecordStream;

// Reads size bytes with the given alignment into the buffer; the last argument is a flag.
void FUN_140d09eb0(RecordStream* stream, void* buffer, uint32_t size, uint32_t alignment, uint32_t flag);

// src: reasoned name. A record whose 0xc-byte body follows a 4-byte header.
struct HeaderedRecord {
    uint32_t header;  // 00
    char body[0xc];  // 04
};

// src: reasoned name. Reads the record body (0xc bytes, 4-byte aligned) from the stream.
void FUN_1409883d0(RecordStream* stream, HeaderedRecord* record)
{
    FUN_140d09eb0(stream, record->body, 0xc, 4, 0);
}
}   // namespace f4m_1409883d0

// @f4 0x140988400
namespace f4m_140988400 {
void FUN_140d09eb0(void* object, void* data, uint32_t id, uint32_t size, uint32_t flags);  // the call forwarded to

// src: reasoned name (one instance of a template). Forwards to the call with the data that follows the first word
// of the record, this copy's id 0x10 and size 4.
void FUN_140988400(void* object, char* record)
{
    FUN_140d09eb0(object, record + 4, 0x10, 4, 0);
}
}   // namespace f4m_140988400

// @f4 0x1409884b0
namespace f4m_1409884b0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void SetPosition(const NiPoint3& position) { origin = position; }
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
void SetShapePosition<SweptShape<SweptShape<Box> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<Box> >&>(shape).SetPosition(position);
}

}
}   // namespace f4m_1409884b0

// @f4 0x1409884d0
namespace f4m_1409884d0 {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Point3_1409884d0 {
    float x;
    float y;
    float z;
};

struct Object_1409884d0 {
    uint64_t unk00;
    uint32_t unk08;
    Point3_1409884d0 point;

    void FUN_1409884d0(const Point3_1409884d0& a_point);
};

void Object_1409884d0::FUN_1409884d0(const Point3_1409884d0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1409884d0

// @f4 0x1409884f0
namespace f4m_1409884f0 {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Point3_1409884f0 {
    float x;
    float y;
    float z;
};

struct Object_1409884f0 {
    uint64_t unk00;
    uint32_t unk08;
    Point3_1409884f0 point;

    void FUN_1409884f0(const Point3_1409884f0& a_point);
};

void Object_1409884f0::FUN_1409884f0(const Point3_1409884f0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1409884f0

// @f4 0x140988550
namespace f4m_140988550 {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Point3_140988550 {
    float x;
    float y;
    float z;
};

struct Object_140988550 {
    uint64_t unk00;
    uint32_t unk08;
    Point3_140988550 point;

    void FUN_140988550(const Point3_140988550& a_point);
};

void Object_140988550::FUN_140988550(const Point3_140988550& a_point)
{
    point = a_point;
}
}   // namespace f4m_140988550

// @f4 0x140988570
namespace f4m_140988570 {
// Same code as 0x1400e0220 (matched). Original name unknown.

struct Point3_140988570 {
    float x;
    float y;
    float z;
};

struct Object_140988570 {
    uint64_t unk00;
    uint32_t unk08;
    Point3_140988570 point;

    void FUN_140988570(const Point3_140988570& a_point);
};

void Object_140988570::FUN_140988570(const Point3_140988570& a_point)
{
    point = a_point;
}
}   // namespace f4m_140988570

// @f4 0x140988610
namespace f4m_140988610 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void SetPosition(const NiPoint3& position) { origin = position; }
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
void SetShapePosition<SweptShape<Box>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Box>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988610

// @f4 0x140988630
namespace f4m_140988630 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Capsule : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float radius;

    void SetPosition(const NiPoint3& position) { origin = position; }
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
void SetShapePosition<SweptShape<Capsule>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Capsule>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988630

// @f4 0x140988650
namespace f4m_140988650 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Cone : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float startRadius;
    float endRadius;

    void SetPosition(const NiPoint3& position) { origin = position; }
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
void SetShapePosition<SweptShape<Cone>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Cone>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988650

// @f4 0x1409886b0
namespace f4m_1409886b0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;

    void SetPosition(const NiPoint3& newPosition) { position = newPosition; }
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
void SetShapePosition<SweptShape<Point>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Point>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_1409886b0

// @f4 0x1409886d0
namespace f4m_1409886d0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;

    void SetPosition(const NiPoint3& position) { center = position; }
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
void SetShapePosition<SweptShape<Sphere>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<Sphere>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_1409886d0

// @f4 0x140988770
namespace f4m_140988770 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Box>(Shape& shape, const NiPoint3& position)
{
    static_cast<Box&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988770

// @f4 0x140988790
namespace f4m_140988790 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Capsule : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float radius;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Capsule>(Shape& shape, const NiPoint3& position)
{
    static_cast<Capsule&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988790

// @f4 0x1409887b0
namespace f4m_1409887b0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Cone : public Shape
{
public:
    NiPoint3 origin;
    NiPoint3 axis;
    float axisLengthSquared;
    float startRadius;
    float endRadius;

    void SetPosition(const NiPoint3& position) { origin = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Cone>(Shape& shape, const NiPoint3& position)
{
    static_cast<Cone&>(shape).SetPosition(position);
}

}
}   // namespace f4m_1409887b0

// @f4 0x140988810
namespace f4m_140988810 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;

    void SetPosition(const NiPoint3& newPosition) { position = newPosition; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Point>(Shape& shape, const NiPoint3& position)
{
    static_cast<Point&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988810

// @f4 0x140988830
namespace f4m_140988830 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;

    void SetPosition(const NiPoint3& position) { center = position; }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<Sphere>(Shape& shape, const NiPoint3& position)
{
    static_cast<Sphere&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988830

// @f4 0x140988850
namespace f4m_140988850 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_140988850(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_140988850

// @f4 0x1409888b0
namespace f4m_1409888b0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_1409888b0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_1409888b0
