// src/f4staging/f4blk_141dc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dc3f60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dc3f60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141dc3f60 (symbol map: bhkCharProxyController::contactAddedCallback(hknpCharacterProxy const*,
//      hknpCharacterProxy::Contact const&); vtable slot 0x1d0 of the bhkCharacterController base is 0x141dc5c80, which
//      copies the hkVector4 into the proxy's velocity; the vector is the NiPoint3 global at 0x145c08da0 scaled by the
//      float global at 0x1465653f0)

class NiPoint3141dc3f60
{
public:
    float x, y, z;
};

extern NiPoint3141dc3f60 DAT_145c08da0;
extern float DAT_1465653f0;

class hknpCharacterProxy
{
public:
    struct Contact
    {
        struct FilterInfo
        {
            hkUint32 m_layer : 7;
            hkUint32 m_flags : 9;
            hkUint32 m_group : 16;
        };

        uint8_t unk00[0x34];
        FilterInfo m_collisionFilterInfo;   // 34
    };
};

class hknpCharacterProxyListener141dc3f60
{
public:
    virtual ~hknpCharacterProxyListener141dc3f60() {}
    virtual void contactAddedCallback(const hknpCharacterProxy* proxy, const hknpCharacterProxy::Contact& contact) {}

    hkUint32 m_memSizeAndRefCount;
};

class bhkCharacterController141dc3f60
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void SetLinearVelocityImpl(const hkVector4& velocity) = 0;   // 1d0
};

// src: RTTI
class bhkCharProxyController : public hknpCharacterProxyListener141dc3f60, public bhkCharacterController141dc3f60
{
public:
    virtual void contactAddedCallback(const hknpCharacterProxy* proxy, const hknpCharacterProxy::Contact& contact);

    uint8_t pad010[0x444 - 0x18];
    int m_contactCount;          // 444
    hkUint32 m_contactGroup;     // 448
    hkUint8 unk44c;              // 44c
    bool m_pushOnContact;        // 44d
};

void bhkCharProxyController::contactAddedCallback(const hknpCharacterProxy* proxy,
                                                  const hknpCharacterProxy::Contact& contact)
{
    const hknpCharacterProxy::Contact::FilterInfo filterInfo = contact.m_collisionFilterInfo;
    if (filterInfo.m_layer == 30) {
        if (m_contactGroup == 0 || filterInfo.m_group == m_contactGroup) {
            ++m_contactCount;
            if (m_pushOnContact) {
                const float scale = DAT_1465653f0;
                hkVector4 velocity;
                velocity(0) = DAT_145c08da0.x * scale;
                velocity(2) = DAT_145c08da0.z * scale;   // Q14: z before y, the game's store order
                velocity(1) = DAT_145c08da0.y * scale;
                velocity(3) = 0.0f;
                SetLinearVelocityImpl(velocity);
            }
        }
    }
}
}   // namespace f4m_141dc3f60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
