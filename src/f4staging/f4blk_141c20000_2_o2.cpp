// src/f4staging/f4blk_141c20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141c22060
namespace f4m_141c22060 {
extern void* FUN_141b3d6c0(size_t size);
extern void FUN_141b3d920(void* ptr);

struct NiPosData {
    uint8_t baseData[0x10];
    uint32_t numKeys;
};

class NiPathInterpolator {
public:
    uint8_t baseData[0x28];
    NiPosData* m_spPathData;
    void* m_spPctData;
    mutable float* m_pfPartialLength;
    mutable float m_fTotalLength;

    float FUN_141c23380(int i0, int i1, float fTime) const;
    float GetTotalPathLength() const;
};

// src: PC_PDB_2019 0x141c22060
float NiPathInterpolator::GetTotalPathLength() const
{
    if (m_fTotalLength < 0.0f) {
        uint32_t numKeys = m_spPathData ? m_spPathData->numKeys : 0;
        FUN_141b3d920(m_pfPartialLength);
        m_pfPartialLength = static_cast<float*>(FUN_141b3d6c0(static_cast<size_t>(numKeys) * sizeof(float)));
        m_pfPartialLength[0] = 0.0f;
        for (uint32_t i0 = 0, i1 = 1; i0 < numKeys - 1; ++i0, ++i1) { float arcLength = FUN_141c23380(i0, i1, 1.0f); m_pfPartialLength[i1] = m_pfPartialLength[i0] + arcLength; }
        m_fTotalLength = m_pfPartialLength[numKeys - 1];
    }
    return m_fTotalLength;
}
}   // namespace f4m_141c22060

// @f4 0x141c22160
namespace f4m_141c22160 {
class NiPathInterpolator;

unsigned int FUN_141c22160(const NiPathInterpolator*)
{
    return 2u;
}
}   // namespace f4m_141c22160

// @f4 0x141c22170
namespace f4m_141c22170 {
// The key count of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint32_t FUN_141c22170(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint32_t NiPathInterpolator::FUN_141c22170(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.numKeys;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.numKeys;
    }
    return 0;
}
}   // namespace f4m_141c22170

// @f4 0x141c221a0
namespace f4m_141c221a0 {
// The key type of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint32_t FUN_141c221a0(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint32_t NiPathInterpolator::FUN_141c221a0(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.interpolation;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.interpolation;
    }
    return 0;
}
}   // namespace f4m_141c221a0

// @f4 0x141c221d0
namespace f4m_141c221d0 {
// The kind of keys a path interpolator holds on a channel: position keys on channel 0 (the path), float keys on
// channel 1 (the percentage along it), none on any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiPathInterpolator)
class NiPathInterpolator
{
public:
    enum
    {
        kFloatKeys = 0,
        kPositionKeys = 1,
        kNoKeys = 6
    };

    virtual ~NiPathInterpolator();
    uint32_t FUN_141c221d0(uint16_t channel) const;
};

uint32_t NiPathInterpolator::FUN_141c221d0(uint16_t channel) const
{
    if (channel == 0)
        return kPositionKeys;
    return channel == 1 ? kFloatKeys : kNoKeys;
}
}   // namespace f4m_141c221d0

// @f4 0x141c221f0
namespace f4m_141c221f0 {
// The key array of a channel: the path's for channel 0, the percent's for 1; null otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    void* FUN_141c221f0(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

void* NiPathInterpolator::FUN_141c221f0(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.keys;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.keys;
    }
    return NULL;
}
}   // namespace f4m_141c221f0

// @f4 0x141c22220
namespace f4m_141c22220 {
// The size of one key of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint8_t FUN_141c22220(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint8_t NiPathInterpolator::FUN_141c22220(uint16_t channel) const
{
    if (channel == 0)
    {
        if (pathData)
            return pathData->data.keySize;
    }
    else if (channel == 1 && percentData)
    {
        return percentData->data.keySize;
    }
    return 0;
}
}   // namespace f4m_141c22220

// @f4 0x141c22250
namespace f4m_141c22250 {
class NiPathInterpolator;

bool FUN_141c22250(const NiPathInterpolator*)
{
    return false;
}
}   // namespace f4m_141c22250

// @f4 0x141c22260
namespace f4m_141c22260 {
// Makes the percent data cover a time range, when there is percent data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// Makes a float data's keys cover a time range.
void FUN_141c1d690(NiFloatData* data, float start, float end);

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    void FUN_141c22260(float start, float end);

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

void NiPathInterpolator::FUN_141c22260(float start, float end)
{
    if (percentData)
        FUN_141c1d690(percentData, start, end);
}
}   // namespace f4m_141c22260

// @f4 0x141c22340
namespace f4m_141c22340 {
// Finishes cloning a path interpolator: its base object's part, then its position data and float data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-20 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);

    void FUN_141b94ce0(NiCloningProcess& cloning);   // NiObject::ProcessClone, the base class's own

    unsigned char unknown008[0x8];
};


// src: RTTI (NiFloatData)
class NiFloatData : public NiObject
{
};

// src: RTTI (NiPosData)
class NiPosData : public NiObject
{
};

// src: RTTI (NiPathInterpolator); its two data fields named by their RTTI types.
class NiPathInterpolator : public NiObject
{
public:
    void FUN_141c22340(NiCloningProcess& cloning);

    unsigned char unknown010[0x18];
    NiPosData* posData;
    NiFloatData* floatData;
};

void NiPathInterpolator::FUN_141c22340(NiCloningProcess& cloning)
{
    NiObject::FUN_141b94ce0(cloning);
    if (posData)
        posData->ProcessClone(cloning);
    if (floatData)
        floatData->ProcessClone(cloning);
}
}   // namespace f4m_141c22340

// @f4 0x141c22390
namespace f4m_141c22390 {
class NiPosData {
public:
    char pad[0x18];
    void* m_pkKeys;
    int m_eType;
    unsigned char m_ucKeySize;
};

typedef void (*InterpFunction)(float fTime, const void* pKey0, const void* pKey1, void* pResult);
extern InterpFunction DAT_145c0acd0[];

class NiPathInterpolator {
public:
    char pad[0x28];
    NiPosData* m_spPathData;

    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
};

// src: PC_PDB_2019 0x141c22390
NiPoint3 NiPathInterpolator::GenPathInterp(int iI1, int iI2, float fNormTime)
{
    NiPosData* pkPathData = m_spPathData;
    void* pkKeys = 0;
    int eType;
    unsigned char ucSize;

    if (pkPathData) {
        eType = pkPathData->m_eType;
        ucSize = pkPathData->m_ucKeySize;
        pkKeys = pkPathData->m_pkKeys;
    } else {
        eType = 0;
        ucSize = 0;
    }

    InterpFunction pfnInterp = DAT_145c0acd0[eType];
    NiPoint3 kResult;
    pfnInterp(fNormTime, (const char*)pkKeys + (unsigned int)iI1 * ucSize,
        (const char*)pkKeys + (unsigned int)iI2 * ucSize, &kResult);
    return kResult;
}
}   // namespace f4m_141c22390
