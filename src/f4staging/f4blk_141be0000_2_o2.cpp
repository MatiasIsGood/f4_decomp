// src/f4staging/f4blk_141be0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141be24a0
namespace f4m_141be24a0 {
extern const NiPoint3 DAT_145c08da0;
extern const NiPoint3 DAT_1438487a0;
extern const NiPoint3 DAT_1438487b0;
extern const NiPoint3 DAT_1438487c0;
extern const NiPoint3 DAT_1438487d0;

class NiStream;

static inline void CopyPoint3(NiPoint3& dst, const NiPoint3& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

union NiBoxExtents {
    float data[3];
    struct {
        uint64_t low;
        uint32_t high;
    } bits;
};

class NiBox {
public:
    NiBox() {
        CopyPoint3(m_kCenter, DAT_145c08da0);
        memset(m_akAxis, 0, sizeof(m_akAxis));
        m_afExtent.bits.low = 0;
        m_afExtent.bits.high = 0;
    }

    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    NiBoxExtents m_afExtent;
};

class NiBoundingVolume {
public:
    static void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    virtual void LoadBinary(NiStream& kStream);
};

class NiBoxBV : public NiBoundingVolume {
public:
    NiBoxBV(const NiPoint3& kExtents = DAT_1438487d0,
            const NiPoint3& kCenter = DAT_145c08da0,
            const NiPoint3& kXAxis = DAT_1438487a0,
            const NiPoint3& kYAxis = DAT_1438487b0,
            const NiPoint3& kZAxis = DAT_1438487c0) {
        CopyPoint3(m_kBox.m_kCenter, kCenter);
        m_kBox.m_afExtent.data[0] = kExtents.x;
        m_kBox.m_afExtent.data[1] = kExtents.y;
        m_kBox.m_afExtent.data[2] = kExtents.z;
        CopyPoint3(m_kBox.m_akAxis[0], kXAxis);
        CopyPoint3(m_kBox.m_akAxis[1], kYAxis);
        CopyPoint3(m_kBox.m_akAxis[2], kZAxis);
    }

    virtual void LoadBinary(NiStream& kStream);
    static NiBoundingVolume* CreateFromStream(NiStream& kStream);

    NiBox m_kBox;
};

// src: PC_PDB_2019 0x141be24a0
NiBoundingVolume* NiBoxBV::CreateFromStream(NiStream& kStream) {
    NiBoxBV* pkBox = new NiBoxBV;
    pkBox->LoadBinary(kStream);
    return pkBox;
}
}   // namespace f4m_141be24a0

// @f4 0x141be2620
namespace f4m_141be2620 {
extern "C" {
    void FUN_141bf3570(void* param);
    void FUN_141bfbb10(void* param1, void* param2);
}

void FUN_141be2620(void* param, void* param2) {
    FUN_141bf3570(param);
    FUN_141bfbb10((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141be2620

// @f4 0x141be2660
namespace f4m_141be2660 {
extern "C" {
    void FUN_141bf3580(void* param);
    void FUN_141bfbb90(void* param1, void* param2);
}

void FUN_141be2660(void* param, void* param2) {
    FUN_141bf3580(param);
    FUN_141bfbb90((uint8_t*)param + 8, param2);
}
}   // namespace f4m_141be2660

// @f4 0x141be26a0
namespace f4m_141be26a0 {
// src: PC_PDB_2019 0x141be26a0 (declaration types; members are read and written at byte offsets)

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint8_t DAT_142e1bf78[];

uint64_t FUN_141be26a0(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint64_t a4, uint64_t a5)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142e1bf78;
    *(float*)(a0 + 0x8) = DAT_145c08da0;
    *(float*)(a0 + 0xc) = DAT_145c08da4;
    ((float*)(a0 + 0x10))[0] = DAT_145c08da8;
    *(uint64_t*)(a0 + 0x14) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x1c) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x24) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x2c) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x34) = 0;
    ((uint64_t*)(a0 + 0x38))[0] = (uint64_t)0;
    *(uint32_t*)(a0 + 0x40) = 0;
    *(uint32_t*)(a0 + 0x8) = *(uint32_t*)(a2);
    *(uint32_t*)(a0 + 0xc) = *(uint32_t*)(a2 + 0x4);
    *(uint32_t*)(a0 + 0x10) = *(uint32_t*)(a2 + 0x8);
    *(uint32_t*)(a0 + 0x38) = *(uint32_t*)(a1);
    *(uint32_t*)(a0 + 0x3c) = *(uint32_t*)(a1 + 0x4);
    *(uint32_t*)(a0 + 0x40) = *(uint32_t*)(a1 + 0x8);
    *(uint32_t*)(a0 + 0x14) = *(uint32_t*)(a3);
    *(uint32_t*)(a0 + 0x18) = *(uint32_t*)(a3 + 0x4);
    *(uint32_t*)(a0 + 0x1c) = *(uint32_t*)(a3 + 0x8);
    *(uint32_t*)(a0 + 0x20) = *(uint32_t*)((uint8_t*)(uint8_t*)a4);
    *(uint32_t*)(a0 + 0x24) = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x4);
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x8);
    *(uint32_t*)(a0 + 0x2c) = *(uint32_t*)((uint8_t*)(uint8_t*)a5);
    *(uint32_t*)(a0 + 0x30) = *(uint32_t*)((uint8_t*)(uint8_t*)a5 + 0x4);
    *(uint32_t*)(a0 + 0x34) = *(uint32_t*)((uint8_t*)(uint8_t*)a5 + 0x8);
    return (uint64_t)a0;
}
}   // namespace f4m_141be26a0

// @f4 0x141be2770
namespace f4m_141be2770 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

struct __declspec(align(16)) NiMatrix3 {
    struct Row {
        float values[4];
        const float& operator[](int index) const {
            return values[index];
        }
    };
    Row entry[3];
};

inline NiPoint3 operator*(const NiPoint3& point, const NiMatrix3& rotation) {
    return NiPoint3(
        point.x * rotation.entry[0][0] + point.y * rotation.entry[1][0] + point.z * rotation.entry[2][0],
        point.x * rotation.entry[0][1] + point.y * rotation.entry[1][1] + point.z * rotation.entry[2][1],
        point.x * rotation.entry[0][2] + point.y * rotation.entry[1][2] + point.z * rotation.entry[2][2]);
}

struct NiTransform {
    NiMatrix3 rotation;
    NiPoint3 translate;
    float scale;
};

struct NiBox {
    NiPoint3 center;
    NiPoint3 axis[3];
    float extent[3];
};

struct NiBoundingVolume {
    virtual ~NiBoundingVolume();
};

struct NiBoxBV : NiBoundingVolume {
    NiBox box;
};

void FUN_141be2770(NiBoxBV& world, const NiBoxBV& model, const NiTransform& transform) {
    NiBox& dest = world.box;
    dest.center = (model.box.center * transform.rotation) * transform.scale + transform.translate;
    dest.axis[0] = model.box.axis[0] * transform.rotation;
    dest.extent[0] = model.box.extent[0] * transform.scale;
    dest.axis[1] = model.box.axis[1] * transform.rotation;
    dest.extent[1] = model.box.extent[1] * transform.scale;
    dest.axis[2] = model.box.axis[2] * transform.rotation;
    dest.extent[2] = model.box.extent[2] * transform.scale;
}
}   // namespace f4m_141be2770

// @f4 0x141be29d0
namespace f4m_141be29d0 {
struct NiBoundingVolume
{
    void *vtable;
};

struct NiBox
{
    NiPoint3 center;
    NiPoint3 axes[3];
    float extents[3];
};

struct __declspec(align(8)) NiBoxBV : NiBoundingVolume
{
    NiBox box;

    // src: PDB 1.10.155
    void Copy(const NiBoundingVolume *other);
};

void NiBoxBV::Copy(const NiBoundingVolume *other)
{
    box = static_cast<const NiBoxBV *>(other)->box;
}
}   // namespace f4m_141be29d0

// @f4 0x141be2a40
namespace f4m_141be2a40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141bec4e0(void*, void*);

void FUN_141be2a40(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 72, 0, 0);
    if (result != 0) {
        FUN_141bec4e0(result, object);
    }
}
}   // namespace f4m_141be2a40

// @f4 0x141be2aa0
namespace f4m_141be2aa0 {
// Two bounding volumes are the same when the other is also a box volume and its box equals this one's.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the volume types and fields as the NIF format names them
// (NifTools nif.xml: BoundVolumeType, BoundingVolume), virtual slots no allowed source names by their offset.
class BoxBV
{
public:
    bool FUN_141bfb4f0(const BoxBV& other) const;   // compares the two boxes
};

// src: RTTI (NiBoundingVolume)
class NiBoundingVolume
{
public:
    enum
    {
        kBoxBV = 1,
        kCapsuleBV = 2
    };

    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual int unknownVirtual018() const;   // the volume's type
};

// src: RTTI (NiBoxBV)
class NiBoxBV : public NiBoundingVolume
{
public:
    bool FUN_141be2aa0(const NiBoundingVolume& volume) const;

    BoxBV box;
};

bool NiBoxBV::FUN_141be2aa0(const NiBoundingVolume& volume) const
{
    return volume.unknownVirtual018() == kBoxBV && static_cast<const NiBoxBV&>(volume).box.FUN_141bfb4f0(box);
}
}   // namespace f4m_141be2aa0

// @f4 0x141be2af0
namespace f4m_141be2af0 {
// Tells whether this box bound differs from another bound: the negation of slot 9's comparison.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiBoundingVolume); virtual slots named by their offsets.
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual bool unknown048(const NiBoundingVolume& other) const;
};

// src: RTTI (NiBoxBV)
class NiBoxBV : public NiBoundingVolume
{
public:
    bool FUN_141be2af0(const NiBoundingVolume& other) const;
};

bool NiBoxBV::FUN_141be2af0(const NiBoundingVolume& other) const
{
    return !unknown048(other);
}
}   // namespace f4m_141be2af0
