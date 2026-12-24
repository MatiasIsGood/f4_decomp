// src/f4staging/f4blk_141c40000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"


// @f4 0x141c408d0
namespace f4m_141c408d0 {
// src: PC_PDB_2019 0x141c408d0
// NiPathController equality: the controller base state has to agree, the path and the
// percentage curve have to be equal objects, the cached partial lengths the same
// numbers, and every path option (flags, bank direction, follow axis) plus the
// distances derived from the path have to be identical.


// Base class of every game object: a vtable pointer and a reference count. The engine's
// object base declares thirty virtual functions ahead of IsEqual, so IsEqual sits in
// slot 31 (vtable offset 0xf8).
// Base class of the animation controllers: object identity plus the controller state
// (target, blend state, phase and frequency).
class NiTimeController : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    char m_kControllerState[0x38];   // 0x10
};

// A path: the vertices of the path curve.
class NiPosData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    uint32_t GetNumVertices() const { return m_uiNumVertices; }

    uint32_t m_uiNumVertices;   // 0x10
};

// A curve of scalar keys: here the percentage along the path.
class NiFloatData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// A set of boolean options stored in one word, read one bit at a time.
template <class T, class OWNER>
class NiTFlags
{
public:
    bool GetBit(unsigned int uiIndex) const { return ((m_uiFlags >> uiIndex) & 1) != 0; }

    T m_uiFlags;        // 0x00
};

// A controller that moves its target along a path.
class NiPathController : public NiTimeController
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    NiTFlags<unsigned short, NiPathController> m_uFlags;    // 0x48: path options, one bit each
    uint32_t m_uiLastPathIdx;       // 0x4c
    uint32_t m_uiLastPctIdx;        // 0x50
    NiPosData* m_spPathData;        // 0x58
    NiFloatData* m_spPctData;       // 0x60
    float* m_pfPartialLength;       // 0x68: length of every path segment
    float m_fTotalLength;           // 0x70
    float m_fMaxBankAngle;          // 0x74
    float m_fSmoothing;             // 0x78
    short m_sFollowAxis;            // 0x7c
    float m_fMaxCurvature;          // 0x80
    int m_eBankDir;                 // 0x84
};

bool NiPathController::IsEqual(NiObject* pkObject)
{
    NiPathController* pkDest = (NiPathController*)pkObject;

    // The partial lengths are compared element by element, four bytes per path vertex.
    return NiTimeController::IsEqual(pkObject)
        && m_spPathData->IsEqual(pkDest->m_spPathData)
        && m_spPctData->IsEqual(pkDest->m_spPctData)
        && !((m_pfPartialLength && !pkDest->m_pfPartialLength) ||
             (!m_pfPartialLength && pkDest->m_pfPartialLength))
        && (!m_pfPartialLength ||
            memcmp(m_pfPartialLength, pkDest->m_pfPartialLength,
                   (m_spPathData ? m_spPathData->GetNumVertices() : 0) * 4) == 0)
        && m_fTotalLength == pkDest->m_fTotalLength
        && pkDest->m_uFlags.GetBit(0) == m_uFlags.GetBit(0)
        && m_uFlags.GetBit(1) == pkDest->m_uFlags.GetBit(1)
        && m_eBankDir == pkDest->m_eBankDir
        && m_uFlags.GetBit(2) == pkDest->m_uFlags.GetBit(2)
        && m_uFlags.GetBit(3) == pkDest->m_uFlags.GetBit(3)
        && m_uFlags.GetBit(4) == pkDest->m_uFlags.GetBit(4)
        && m_uFlags.GetBit(5) == pkDest->m_uFlags.GetBit(5)
        && m_fMaxBankAngle == pkDest->m_fMaxBankAngle
        && m_fSmoothing == pkDest->m_fSmoothing
        && m_sFollowAxis == pkDest->m_sFollowAxis
        && m_uFlags.GetBit(6) == pkDest->m_uFlags.GetBit(6);
}
}   // namespace f4m_141c408d0
