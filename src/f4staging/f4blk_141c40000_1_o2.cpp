// src/f4staging/f4blk_141c40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141c41100
namespace f4m_141c41100 {
struct NiPosData
{
    uint8_t pad0[0x10];
    unsigned int m_uiNumKeys;
};

struct NiPathController
{
    uint8_t pad0[0x58];
    NiPosData* m_spPathData;
    uint8_t pad60[0x8];
    float* m_pfPartialLength;
    float m_fTotalLength;

    float FUN_141c41100() const;
};

void* FUN_141b3d6c0(unsigned __int64);
void FUN_141b3d920(void*);
float FUN_141c42300(const void*, int, int, float);

float NiPathController::FUN_141c41100() const
{
    if (0.0f > m_fTotalLength)
    {
        unsigned int uiNumKeys = m_spPathData ? m_spPathData->m_uiNumKeys : 0;
        FUN_141b3d920(m_pfPartialLength);
        const_cast<NiPathController*>(this)->m_pfPartialLength = (float*)FUN_141b3d6c0((unsigned __int64)uiNumKeys * sizeof(float));
        m_pfPartialLength[0] = 0.0f;

        unsigned int uiNumKeysMinus1 = uiNumKeys - 1;
        for (unsigned int ui = 0, uiNext = 1; ui < uiNumKeysMinus1; ui++, uiNext++)
        {
            float fLen = FUN_141c42300(this, ui, uiNext, 1.0f);
            m_pfPartialLength[uiNext] = fLen + m_pfPartialLength[ui];
        }

        const_cast<NiPathController*>(this)->m_fTotalLength = m_pfPartialLength[uiNumKeysMinus1];
    }
    return m_fTotalLength;
}
}   // namespace f4m_141c41100

// @f4 0x141c41200
namespace f4m_141c41200 {
// Finishes cloning a path controller: its base class's part, then its position data and float data.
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

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void FUN_141ba6f70(NiCloningProcess& cloning);   // NiTimeController::ProcessClone, the base class's own
};

// src: RTTI (NiFloatData)
class NiFloatData : public NiObject
{
};

// src: RTTI (NiPosData)
class NiPosData : public NiObject
{
};

// src: RTTI (NiPathController); its two data fields named by their RTTI types.
class NiPathController : public NiTimeController
{
public:
    void FUN_141c41200(NiCloningProcess& cloning);

    unsigned char unknown010[0x48];
    NiPosData* posData;
    NiFloatData* floatData;
};

void NiPathController::FUN_141c41200(NiCloningProcess& cloning)
{
    NiTimeController::FUN_141ba6f70(cloning);
    if (posData)
        posData->ProcessClone(cloning);
    if (floatData)
        floatData->ProcessClone(cloning);
}
}   // namespace f4m_141c41200

// @f4 0x141c41250
namespace f4m_141c41250 {
class NiTimeController_FUN_141ba68d0
{
public:
    NiTimeController_FUN_141ba68d0() throw();
    virtual ~NiTimeController_FUN_141ba68d0() throw();
    char data08[0x48 - 0x8];
};
class NiObject
{
public:
    virtual ~NiObject() throw();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    volatile long m_uiRefCount;
};
class NiPosData : public NiObject {};
class NiFloatData : public NiObject {};
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) throw() : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};
struct NiTFlags_u16
{
    NiTFlags_u16() throw() : m_uiFlags(0) {}
    unsigned short m_uiFlags;
};

// src: RTTI
class NiPathController : public NiTimeController_FUN_141ba68d0
{
public:
    enum BankDir { BANK_NEGATIVE = -1, BANK_POSITIVE = 1 };
    virtual ~NiPathController() throw();
protected:
    NiPathController(NiPosData* pkPathData, NiFloatData* pkPctData) throw();
public:
    NiTFlags_u16 m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;
};

// src: PC_PDB_2019 0x141c41250
NiPathController::NiPathController(NiPosData* pkPathData, NiFloatData* pkPctData) throw()
    : m_spPathData(pkPathData), m_spPctData(pkPctData)
{
    unsigned short* pf = &m_uFlags.m_uiFlags;
    *pf = 0;
    m_uiLastPathIdx = 0;
    m_uiLastPctIdx = 0;
    *pf &= 0xffcb;
    m_fMaxBankAngle = 0.0f;
    m_fSmoothing = 0.0f;
    m_eBankDir = BANK_POSITIVE;
    m_sFollowAxis = 0;
    *pf &= 0xffbf;
    *pf |= 2;
    m_fMaxCurvature = 0.0f;
    m_pfPartialLength = 0;
    m_fTotalLength = -1.0f;
    *pf |= 1;
}
}   // namespace f4m_141c41250

// @f4 0x141c41300
namespace f4m_141c41300 {
class NiPosKey
{
public:
    float time;

    const NiPosKey& At(unsigned int index, unsigned char stride) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(this);
        return *reinterpret_cast<const NiPosKey*>(data + index * stride);
    }
};

typedef void (*PositionInterp)(float, const NiPosKey*, const NiPosKey*, NiPoint3*);
extern "C" PositionInterp DAT_145c0acd0[];

class NiPosData
{
public:
    unsigned char objectState[16];
    unsigned int keyCount;
    NiPosKey* keys;
    int interpolationType;
    unsigned char keySize;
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
    bool Get(unsigned int shift) const { return ((bits >> shift) & 1) != 0; }
};

class NiTimeController { unsigned char controllerState[72]; };
class NiFloatData;
class NiPathController : public NiTimeController
{
protected:
    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
private:
    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx, m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength, m_fMaxBankAngle, m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
};

NiPoint3 NiPathController::GenPathInterp(int iI1, int iI2, float fNormTime)
{
    int type;
    unsigned char stride;
    const NiPosKey* keys;
    if (m_spPathData.ptr)
    {
        type = m_spPathData.ptr->interpolationType;
        stride = m_spPathData.ptr->keySize;
        keys = m_spPathData.ptr->keys;
    }
    else
    {
        type = 0;
        stride = 0;
        keys = 0;
    }
    NiPoint3 result;
    DAT_145c0acd0[type](fNormTime, &keys->At(iI1, stride), &keys->At(iI2, stride), &result);
    return result;
}
}   // namespace f4m_141c41300
