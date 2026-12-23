// src/f4staging/f4blk_140990000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140993090
namespace f4m_140993090 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[14];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d7610(ShapeBound* a, BoundTarget* b);
bool FUN_140993800(ShapeBound* a, float* b);

bool FUN_140993090(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140993800(&local, other->body);
    }
    return FUN_1408d7610(self, other);
}
}   // namespace f4m_140993090

// @f4 0x1409931a0
namespace f4m_1409931a0 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[12];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d7980(ShapeBound* a, BoundTarget* b);
bool FUN_140993910(ShapeBound* a, float* b);

bool FUN_1409931a0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140993910(&local, other->body);
    }
    return FUN_1408d7980(self, other);
}
}   // namespace f4m_1409931a0

// @f4 0x1409932b0
namespace f4m_1409932b0 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d7cf0(ShapeBound* a, BoundTarget* b);
bool FUN_140993a20(ShapeBound* a, float* b);

bool FUN_1409932b0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140993a20(&local, other->body);
    }
    return FUN_1408d7cf0(self, other);
}
}   // namespace f4m_1409932b0

// @f4 0x1409933c0
namespace f4m_1409933c0 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d8060(ShapeBound* a, BoundTarget* b);
bool FUN_140993b30(ShapeBound* a, float* b);

bool FUN_1409933c0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140993b30(&local, other->body);
    }
    return FUN_1408d8060(self, other);
}
}   // namespace f4m_1409933c0

// @f4 0x1409934d0
namespace f4m_1409934d0 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[7];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d83d0(ShapeBound* a, BoundTarget* b);
bool FUN_1408d9870(ShapeBound* a, float* b);

bool FUN_1409934d0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408d9870(&local, other->body);
    }
    return FUN_1408d83d0(self, other);
}
}   // namespace f4m_1409934d0

// @f4 0x1409935e0
namespace f4m_1409935e0 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float head[3];
    float body[24];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d8740(ShapeBound* a, BoundTarget* b);
bool FUN_1408d9be0(ShapeBound* a, float* b);

bool FUN_1409935e0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408d9be0(&local, other->body);
    }
    return FUN_1408d8740(self, other);
}
}   // namespace f4m_1409935e0

// @f4 0x1409936f0
namespace f4m_1409936f0 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d8ab0(ShapeBound* a, BoundTarget* b);
bool FUN_1408d9f50(ShapeBound* a, float* b);

bool FUN_1409936f0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408d9f50(&local, other->body);
    }
    return FUN_1408d8ab0(self, other);
}
}   // namespace f4m_1409936f0

// @f4 0x140993800
namespace f4m_140993800 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[10];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d8e20(ShapeBound* a, BoundTarget* b);
bool FUN_1408da2c0(ShapeBound* a, float* b);

bool FUN_140993800(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408da2c0(&local, other->body);
    }
    return FUN_1408d8e20(self, other);
}
}   // namespace f4m_140993800

// @f4 0x140993910
namespace f4m_140993910 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d9190(ShapeBound* a, BoundTarget* b);
bool FUN_1408da630(ShapeBound* a, float* b);

bool FUN_140993910(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1408da630(&local, other->body);
    }
    return FUN_1408d9190(self, other);
}
}   // namespace f4m_140993910

// @f4 0x140993a20
namespace f4m_140993a20 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
};

struct CollisionShape
{
    uint8_t unk00[0x10];
    NiPoint3 center;  // 10
};

extern uint8_t DAT_145a5cff4;

struct CollisionQuery
{
    uint16_t unk00;    // 00
    uint8_t layer;     // 02
    int8_t flags;      // 03
    int32_t unk04;     // 04
    int32_t unk08;     // 08
    float unk0C;       // 0C
    float unk10;       // 10
    float unk14;       // 14
    float unk18;       // 18
    float unk1C;       // 1C
    float unk20;       // 20
    float unk24;       // 24
    float unk28;       // 28
    float unk2C;       // 2C
    float unk30;       // 30
    float unk34;       // 34
    NiPoint3 position; // 38

    bool IsEnabled() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }

    CollisionQuery(const CollisionQuery& source, const NiPoint3& offset)
        : unk00(0),
          layer(DAT_145a5cff4),
          flags(0),
          unk04(source.unk04),
          unk08(source.unk08),
          unk0C(source.unk0C),
          unk10(source.unk10),
          unk14(source.unk14),
          unk18(source.unk18),
          unk1C(source.unk1C),
          unk20(source.unk20),
          unk24(source.unk24),
          unk28(source.unk28),
          unk2C(source.unk2C),
          unk30(source.unk30),
          unk34(source.unk34),
          position(offset)
    {
    }
};

struct CollisionObject
{
    uint8_t unk00[3];
    int8_t flags;          // 03
    CollisionShape shape;  // 04

    bool IsEnabled() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

void FUN_1408da9a0(const CollisionQuery* query, const CollisionShape* shape);
void FUN_1408d9500(const CollisionQuery* query, const CollisionObject* object);

void FUN_140993a20(const CollisionQuery* query, const CollisionObject* object)
{
    if (query->IsEnabled() && object->IsEnabled())
    {
        CollisionQuery local(*query, query->position - object->shape.center);
        FUN_1408da9a0(&local, &object->shape);
    }
    else
    {
        FUN_1408d9500(query, object);
    }
}
}   // namespace f4m_140993a20

// @f4 0x140993b30
namespace f4m_140993b30 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[5];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14098d7d0(ShapeBound* a, BoundTarget* b);
bool FUN_14098a0b0(ShapeBound* a, float* b);

bool FUN_140993b30(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14098a0b0(&local, other->body);
    }
    return FUN_14098d7d0(self, other);
}
}   // namespace f4m_140993b30

// @f4 0x140993c40
namespace f4m_140993c40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d9870();

void FUN_140993c40(void)
{
    FUN_1408d9870();
    return;
}
}   // namespace f4m_140993c40

// @f4 0x140993c50
namespace f4m_140993c50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d9be0();

void FUN_140993c50(void)
{
    FUN_1408d9be0();
    return;
}
}   // namespace f4m_140993c50

// @f4 0x140993c60
namespace f4m_140993c60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d9f50();

void FUN_140993c60(void)
{
    FUN_1408d9f50();
    return;
}
}   // namespace f4m_140993c60

// @f4 0x140993c70
namespace f4m_140993c70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408da2c0();

void FUN_140993c70(void)
{
    FUN_1408da2c0();
    return;
}
}   // namespace f4m_140993c70

// @f4 0x140993c80
namespace f4m_140993c80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408da630();

void FUN_140993c80(void)
{
    FUN_1408da630();
    return;
}
}   // namespace f4m_140993c80

// @f4 0x140993c90
namespace f4m_140993c90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408da9a0();

void FUN_140993c90(void)
{
    FUN_1408da9a0();
    return;
}
}   // namespace f4m_140993c90

// @f4 0x140993ca0
namespace f4m_140993ca0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098a0b0();

void FUN_140993ca0(void)
{
    FUN_14098a0b0();
    return;
}
}   // namespace f4m_140993ca0

// @f4 0x140993cb0
namespace f4m_140993cb0 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[14];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408daf20(ShapeBound* a, BoundTarget* b);
bool FUN_1409947f0(ShapeBound* a, float* b);

bool FUN_140993cb0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409947f0(&local, other->body);
    }
    return FUN_1408daf20(self, other);
}
}   // namespace f4m_140993cb0

// @f4 0x140993dd0
namespace f4m_140993dd0 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[11];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408db290(ShapeBound* a, BoundTarget* b);
bool FUN_140994490(ShapeBound* a, float* b);

bool FUN_140993dd0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140994490(&local, other->body);
    }
    return FUN_1408db290(self, other);
}
}   // namespace f4m_140993dd0

// @f4 0x140993ef0
namespace f4m_140993ef0 {
extern "C" uint8_t DAT_145a5cff8;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408db600(ShapeBound* a, BoundTarget* b);
bool FUN_1409945b0(ShapeBound* a, float* b);

bool FUN_140993ef0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409945b0(&local, other->body);
    }
    return FUN_1408db600(self, other);
}
}   // namespace f4m_140993ef0
