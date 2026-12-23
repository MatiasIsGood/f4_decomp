// src/f4staging/f4blk_141bc0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bc87e0
namespace f4m_141bc87e0 {
// src: PC_PDB_2019 0x141bc87e0
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    bool operator==(const NiPoint3& p) const
    {
        return x == p.x && y == p.y && z == p.z;
    }
    float x, y, z;
};
extern "C" const NiPoint3 DAT_145c08da0;

class NiTransform { float data[16]; };
class NiBound
{
public:
    NiBound() : center(DAT_145c08da0), iRadius(0) {}
    void Update(const NiBound&, const NiTransform&);
    bool operator==(const NiBound& rhs) const
    {
        return center == rhs.center && fRadius == rhs.fRadius;
    }

    NiPoint3 center;
    union { float fRadius; int iRadius; };
};

class NiSkinInstance
{
public:
    void UpdateModelBound(NiBound&);
};

class NiGeometryData
{
public:
    unsigned char prefix[0x20];
    NiBound modelBound;
};
template<class T> class NiPointer
{
public:
    T* ptr;
};
template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = T(1) << bit;
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeWorld[0x68];
    NiTransform world;
    NiBound worldBound;
    unsigned char beforeFlags[0x48];
    NiTFlags<unsigned __int64, NiAVObject> flags;
    unsigned char remaining[0x10];
};
class NiProperty;
class NiGeometry : public NiAVObject
{
public:
    virtual void UpdateWorldBound();
    NiPointer<NiProperty> spProperties[2];
    NiPointer<NiGeometryData> m_spModelData;
    NiPointer<NiSkinInstance> m_spSkinInstance;
    void* pRendererData;
    unsigned char trailingStorage[8];
};
static_assert(sizeof(NiGeometry) == 0x150, "NiGeometry layout");

void NiGeometry::UpdateWorldBound()
{
    NiBound oldBound(worldBound);
    if (flags.Get(13) && oldBound.fRadius != 0.0f)
        return;

    if (m_spSkinInstance.ptr)
    {
        NiBound kskinBound;
        m_spSkinInstance.ptr->UpdateModelBound(kskinBound);
        worldBound.Update(kskinBound, world);
    }
    else
    {
        worldBound.Update(m_spModelData.ptr->modelBound, world);
    }

    if (flags.Get(30))
        flags.Set(30, oldBound == worldBound);
}
}   // namespace f4m_141bc87e0
