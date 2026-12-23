// src/f4staging/f4blk_140710000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14071a940
namespace f4m_14071a940 {
// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator-=(const NiPoint3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x, y, z;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESBoundObject : public TESForm
{
public:
    // src: reasoned name (TESBoundObject::GetBoundMax, out of line)
    NiPoint3 FUN_140325130() const;
    // src: reasoned name (TESBoundObject::GetBoundMin, out of line)
    NiPoint3 FUN_1403250f0() const;
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t pad20[0xe0 - 0x20];
    TESBoundObject* pObjectReference;   // e0
};

class Actor;

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

private:
    friend class TESPackage;
    uint32_t GetRadius() const;
};

class TESPackage : public TESForm
{
public:
    uint32_t GetLocationRadius(Actor* apActor);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;          // 38
};

// src: PC_PDB_2019 0x14071a940
uint32_t TESPackage::GetLocationRadius(Actor* apActor)
{
    PackageLocation* location = pPackLoc;
    if (location) {
        TESObjectREFR* ref = location->GetRunningPackageLocReference(apActor);
        if (ref) {
            TESBoundObject* object = ref->pObjectReference;
            if (object->cFormType == 0x1b && (float)location->GetRadius() == 0.0f) {
                NiPoint3 dimensions = object->FUN_140325130();
                dimensions -= object->FUN_1403250f0();
                float smallest = dimensions.x;
                if (smallest >= dimensions.y)
                    smallest = dimensions.y;
                if (smallest >= dimensions.z)
                    smallest = dimensions.z;
                return (uint32_t)(smallest * 0.5f);
            }
        }
        return location->GetRadius();
    }
    return 0;
}
}   // namespace f4m_14071a940
