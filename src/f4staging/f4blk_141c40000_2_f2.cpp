// src/f4staging/f4blk_141c40000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c420e0
namespace f4m_141c420e0 {
class NiPosKey {
public:
    float m_fTime;
    const NiPosKey *GetKeyAt(unsigned index, unsigned char stride) const {
        return reinterpret_cast<const NiPosKey *>(reinterpret_cast<const char *>(this) + index * stride);
    }
};
class NiPosData {
public:
    char objectData[16];
    unsigned m_uiNumKeys;
    NiPosKey *m_pkKeys;
    unsigned m_eType;
    unsigned char m_ucKeySize;
    const NiPosKey *GetAnim(unsigned &count, unsigned char &stride) const {
        count = m_uiNumKeys;
        stride = m_ucKeySize;
        return m_pkKeys;
    }
};
class NiPathController {
    char controllerData[0x48];
    unsigned short m_uFlags;
    unsigned m_uiLastPathIdx, m_uiLastPctIdx;
    NiPosData *m_spPathData;
    bool GetConstantVelocity() const { return ((m_uFlags >> 4) & 1) != 0; }
protected:
    void GetLoc(float, unsigned &, unsigned &, float &);
};
extern void FUN_141c41e90(NiPathController *, float, unsigned &, unsigned &, float &);

// src: PC_PDB_2019 0x141c420e0
void NiPathController::GetLoc(float fTime, unsigned &uiI1, unsigned &uiI2, float &fNormTime) {
    if (GetConstantVelocity()) {
        FUN_141c41e90(this, fTime, uiI1, uiI2, fNormTime);
        m_uiLastPathIdx = uiI1;
        return;
    }
    unsigned count;
    unsigned char stride;
    const NiPosKey *keys;
    if (m_spPathData) {
        keys = m_spPathData->GetAnim(count, stride);
    } else {
        count = 0;
        keys = 0;
        stride = 0;
    }
    if (fTime <= keys->m_fTime) {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }
    if (fTime >= keys->GetKeyAt(count - 1, stride)->m_fTime) {
        uiI1 = count - 2;
        uiI2 = count - 1;
        fNormTime = 1.0f;
        return;
    }
    unsigned next = 0;
    bool first = true;
    unsigned idx = m_uiLastPathIdx;
    while (idx < count - 1) {
        float start = keys->GetKeyAt(idx, stride)->m_fTime;
        if (fTime == start) {
            m_uiLastPathIdx = idx;
            next = idx + 1;
            break;
        } else if (fTime > start && fTime < keys->GetKeyAt(idx + 1, stride)->m_fTime) {
            m_uiLastPathIdx = idx;
            next = idx + 1;
            break;
        }
        if (idx == count - 2 && first) {
            idx = 0;
            first = false;
        } else {
            ++idx;
        }
    }
    fNormTime = (fTime - keys->GetKeyAt(idx, stride)->m_fTime) /
        (keys->GetKeyAt(next, stride)->m_fTime - keys->GetKeyAt(idx, stride)->m_fTime);
    uiI1 = idx;
    uiI2 = next;
}
}   // namespace f4m_141c420e0

// @f4 0x141c42280
namespace f4m_141c42280 {
// src: PC_PDB_2019 0x141c42280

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

typedef void (*PositionDerivative)(float, const NiPosKey*, const NiPosKey*, NiPoint3*);
extern "C" PositionDerivative DAT_145c0adf0[];

class NiPosData
{
public:
    unsigned char objectState[16];
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    int m_eType;
    unsigned char m_ucKeySize;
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
};

class NiTimeController { unsigned char controllerState[72]; };
class NiFloatData;
class NiPathController : public NiTimeController
{
protected:
    float PathSpeed(int iI0, int iI1, float fTime) const;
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

float NiPathController::PathSpeed(int iI0, int iI1, float fTime) const
{
    int type;
    unsigned char stride;
    const NiPosKey* keys;
    if (m_spPathData.ptr)
    {
        type = m_spPathData.ptr->m_eType;
        stride = m_spPathData.ptr->m_ucKeySize;
        keys = m_spPathData.ptr->m_pkKeys;
    }
    else
    {
        type = 0;
        stride = 0;
        keys = 0;
    }
    NiPoint3 deriv;
    DAT_145c0adf0[type](fTime, &keys->At(iI0, stride), &keys->At(iI1, stride), &deriv);
    return sqrtf(deriv.y * deriv.y + deriv.x * deriv.x + deriv.z * deriv.z);
}
}   // namespace f4m_141c42280

// @f4 0x141c42300
namespace f4m_141c42300 {
// src: PC_PDB_2019 0x141c42300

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

typedef void (*PositionDerivative)(float, const NiPosKey*, const NiPosKey*, NiPoint3*);
extern "C" PositionDerivative DAT_145c0adf0[];

class NiPosData
{
public:
    unsigned char objectState[16];
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    int m_eType;
    unsigned char m_ucKeySize;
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
};

class NiTimeController { unsigned char controllerState[72]; };
class NiFloatData;
class NiPathController : public NiTimeController
{
protected:
    float PathLength(int iI0, int iI1, float fTime) const;
    float PathSpeed(int iI0, int iI1, float fTime) const;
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

inline float NiPathController::PathSpeed(int iI0, int iI1, float fTime) const
{
    int type;
    unsigned char stride;
    const NiPosKey* keys;
    if (m_spPathData.ptr)
    {
        type = m_spPathData.ptr->m_eType;
        stride = m_spPathData.ptr->m_ucKeySize;
        keys = m_spPathData.ptr->m_pkKeys;
    }
    else
    {
        type = 0;
        keys = 0;
        stride = 0;
    }
    NiPoint3 deriv;
    DAT_145c0adf0[type](fTime, &keys->At(iI0, stride), &keys->At(iI1, stride), &deriv);
    return sqrtf(deriv.y * deriv.y + deriv.x * deriv.x + deriv.z * deriv.z);
}
extern "C" const float DAT_14384b390[5];
extern "C" const float DAT_14384b3a4[6];   // Gauss weights, read as [1..5] (addressed from the float before the table)

float NiPathController::PathLength(int iI0, int iI1, float fTime) const
{
    float length = 0.0f;
    for (int i = 0; i < 5; ++i)
        length += DAT_14384b3a4[i + 1] * PathSpeed(iI0, iI1, fTime * DAT_14384b390[i]);
    return fTime * length;
}
}   // namespace f4m_141c42300

// @f4 0x141c42b80
namespace f4m_141c42b80 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiPosData {
public:
    virtual ~NiPosData();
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
    virtual bool IsEqual(NiPosData* other);
};

// src: RTTI (.?AVNiPoint3Interpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiPoint3Interpolator {
public:
    virtual ~NiPoint3Interpolator();

    void* unk08;
    void* unk10;
    float valueX;       // 18
    float valueY;       // 1C
    float valueZ;       // 20
    uint32_t unk24;
    NiPosData* posData; // 28
};

bool FUN_141c2c9c0(NiPoint3Interpolator* interpolator, NiPoint3Interpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiPoint3Interpolator) and RTTI. Equal when the
// base is equal, the constant point matches and both hold equal position data or neither holds any.
bool IsEqual(NiPoint3Interpolator* interpolator, NiPoint3Interpolator* other)
{
    if (!FUN_141c2c9c0(interpolator, other) || interpolator->valueX != other->valueX ||
        interpolator->valueY != other->valueY || interpolator->valueZ != other->valueZ) {
        return false;
    }
    if ((interpolator->posData && !other->posData) || (!interpolator->posData && other->posData)) {
        return false;
    }
    if (interpolator->posData && !interpolator->posData->IsEqual(other->posData)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c42b80

// @f4 0x141c42db0
namespace f4m_141c42db0 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }

    float x;
    float y;
    float z;
};

class NiObjectNET;

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiPosKey : public NiAnimationKey {
public:
    static NiPoint3 GenInterp(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
                              unsigned char ucSize);
};

class NiPosData : public NiRefObject {
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

class NiInterpolator : public NiRefObject {
public:
    bool TimeHasChanged(float fTime) const { return m_fLastTime != fTime; }

    float m_fLastTime;
};

class NiPoint3Interpolator : public NiInterpolator {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);

    NiPosKey* GetKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spPoint3Data)
            return m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

    NiPoint3 m_kPoint3Value;
    NiPosData* m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

// NiPoint3Interpolator::INVALID_POINT3
extern const NiPoint3 DAT_14384aa60;

// Interpolates the position keys at the given time.  src: PC_PDB_2019 0x141c42db0
bool NiPoint3Interpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    if (!TimeHasChanged(fTime)) {
        kValue = m_kPoint3Value;
        if (m_kPoint3Value == DAT_14384aa60)
            return false;
        return true;
    }

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiPosKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
        m_kPoint3Value = NiPosKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);

    if (m_kPoint3Value == DAT_14384aa60)
        return false;

    kValue = m_kPoint3Value;
    m_fLastTime = fTime;
    return true;
}
}   // namespace f4m_141c42db0

// @f4 0x141c42fd0
namespace f4m_141c42fd0 {
// Posed (any channel) when there is no key data and the value differs from the invalid point in any
// component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern NiPoint3 DAT_14384aa60;   // the point that marks an interpolator's value as invalid

class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiPosData)
class NiPosData : public NiObject
{
};

// src: RTTI (NiPoint3Interpolator)
class NiPoint3Interpolator : public NiObject
{
public:
    bool FUN_141c42fd0(uint16_t channel) const;

    unsigned char unknown010[0x8];
    NiPoint3 value;
    unsigned char unknown024[0x4];
    NiPosData* data;
};

bool NiPoint3Interpolator::FUN_141c42fd0(uint16_t channel) const
{
    if (data != NULL)
        return false;
    if (DAT_14384aa60.x != value.x || DAT_14384aa60.y != value.y || DAT_14384aa60.z != value.z)
        return true;
    return false;
}
}   // namespace f4m_141c42fd0
