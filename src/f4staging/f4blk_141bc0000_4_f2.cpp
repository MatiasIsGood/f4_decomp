// src/f4staging/f4blk_141bc0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bc4ce0
namespace f4m_141bc4ce0 {
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

struct NiBound {
    NiPoint3 center;
    union {
        float radius;
        int32_t radiusBits;
    };
};

class NiCullingProcess;

struct NiFrustumPlanes {
    const NiPlane& GetPlane(uint32_t index) const { return planes[index]; }
    uint32_t GetActivePlanes() const { return activePlanes; }
    void SetActivePlanes(uint32_t planesMask) { activePlanes = planesMask; }
    bool IsPlaneActive(uint32_t index) const { return (activePlanes & (1 << index)) != 0; }
    void DisablePlane(uint32_t index) { activePlanes &= ~(1 << index); }

    NiPlane planes[6];
    uint32_t activePlanes;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void OnVisible(NiCullingProcess& process);

    const NiBound& GetWorldBound() const { return *reinterpret_cast<const NiBound*>(reinterpret_cast<const uint8_t*>(this) + 0xb0); }
    uint64_t& GetFlags() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(this) + 0x108); }
};

// src: RTTI
class NiCullingProcess {
public:
    void FUN_141bc4ce0(NiAVObject* object);

    // The byte at +0x11d asks the process to mirror the visibility result in the object flags.
    bool TracksVisibility() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x11d) != 0; }

    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    NiFrustumPlanes frustumPlanes;
};

void NiCullingProcess::FUN_141bc4ce0(NiAVObject* object) {
    const NiBound& bound = object->GetWorldBound();
    if (bound.radiusBits == 0)
        return;
    uint32_t savedPlanes = frustumPlanes.GetActivePlanes();
    uint32_t i;
    for (i = 0; i < 6; ++i) {
        if (frustumPlanes.IsPlaneActive(i)) {
            const NiPlane& plane = frustumPlanes.GetPlane(i);
            float distance = plane.normal.x * bound.center.x + plane.normal.y * bound.center.y + plane.normal.z * bound.center.z - plane.constant;
            if (distance <= -bound.radius)
                break;
            if (distance >= bound.radius)
                frustumPlanes.DisablePlane(i);
        }
    }
    if (i == 6) {
        object->OnVisible(*this);
        if (TracksVisibility())
            object->GetFlags() |= 0x40000000000ULL;
    } else if (TracksVisibility()) {
        object->GetFlags() &= ~0x40000000000ULL;
    }
    frustumPlanes.SetActivePlanes(savedPlanes);
}
}   // namespace f4m_141bc4ce0
