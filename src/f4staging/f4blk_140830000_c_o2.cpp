// src/f4staging/f4blk_140830000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14083c1c0
namespace f4m_14083c1c0 {
struct Node_14083c1c0 { char pad[0x24]; uint32_t flags; };
struct Inner_14083c1c0 { char pad[0x58]; void* handle; };

struct Owner_14083c1c0 {
    char pad0[0x148];
    Inner_14083c1c0* inner;
    char pad1[0x170 - 0x150];
    Node_14083c1c0* node;

    void FUN_14083c1c0(void* arg);
};


extern float DAT_143726a50;

void FUN_140396630(Node_14083c1c0* node, void* handle, float a, float b, void* arg);
Node_14083c1c0* FUN_140396840(void* handle, float a, void* arg);

static Node_14083c1c0* CreateNode(void* handle, void* arg)
{
    return FUN_140396840(handle, 1.0f, arg);
}
void Owner_14083c1c0::FUN_14083c1c0(void* arg)
{
    if (node) {
        FUN_140396630(node, inner->handle, DAT_143726a50, 1.0f, arg);
    } else {
        node = CreateNode(inner->handle, arg);
        if (node)
            node->flags |= 1;
    }
}
}   // namespace f4m_14083c1c0

// @f4 0x14083c380
namespace f4m_14083c380 {
// src: reasoned name
struct Vec3 {
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
};

// src: reasoned name
struct Actor {
    unsigned char pad00[0xc0];
    float pitch;      // 0xc0
    float yaw;        // 0xc4
    unsigned char padC8[0x20c - 0xc8];
    float x;          // 0x20c
    float y;          // 0x210
    float z;          // 0x214
};

extern "C" Vec3* FUN_140d704e0(void* apObject);
extern "C" void FUN_140ea38b0(void* apObject, bool aFirst, bool aSecond);
extern "C" void* DAT_145aa4388;
extern "C" unsigned char DAT_145a59160;
extern float DAT_14374d238;
extern float DAT_14374d268;
extern float DAT_14374d168;

// src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// src: reasoned name
void FUN_14083c380(Actor* self)
{
    Vec3* pTarget = FUN_140d704e0(DAT_145aa4388);
    float dx = self->x - pTarget->x;
    float dy = self->y - pTarget->y;
    float dz = self->z - pTarget->z;
    float limit = DAT_14374d238 * DAT_14374d238;

    if (dx * dx + dy * dy + dz * dz > limit)
        FUN_140ea38b0(DAT_145aa4388, false, false);

    float angle = DAT_14374d168 * DAT_14374d268;
    if (Abs(self->yaw) > angle || Abs(self->pitch) > angle)
        FUN_140ea38b0(DAT_145aa4388, DAT_145a59160 == 0, false);
}
}   // namespace f4m_14083c380

// @f4 0x14083ce70
namespace f4m_14083ce70 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_14083ce70(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_14083ce70

// @f4 0x14083cea0
namespace f4m_14083cea0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_14083cea0(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_14083cea0

// @f4 0x14083cec0
namespace f4m_14083cec0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t FUN_14083cec0(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::FUN_14083cec0(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_14083cec0

// @f4 0x14083cef0
namespace f4m_14083cef0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t FUN_14083cef0(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_14083cef0

// @f4 0x14083cf30
namespace f4m_14083cf30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14083cf30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083cf30

// @f4 0x14083cfb0
namespace f4m_14083cfb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14083cfb0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14083cfb0
