// src/f4staging/f4blk_141c20000_1_f5_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x141c21de0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141c21de0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiRTTI;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();

protected:
    NiObject();                                                     // 0x141b94ee0
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }
};

// src: PC_PDB_2019 (NiTFlags<T, Owner>)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};

// src: PC_PDB_2019 (NiAnimationKey)
class NiAnimationKey
{
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    float m_fTime;
};

extern const unsigned char DAT_145c0b7e6[];      // the position key sizes by key type (no map name)

// src: PC_PDB_2019 (NiPosKey: the time, then the position)
class NiPosKey : public NiAnimationKey
{
public:
    typedef float (*CurvatureFunction)(NiAnimationKey* pkKeys, unsigned int uiNumKeys);

    static unsigned char GetKeySize(KeyType eType) { return DAT_145c0b7e6[eType]; }
    static CurvatureFunction GetCurvatureFunction(KeyType eType);
    NiPosKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) { return (NiPosKey*)((char*)this + uiIndex * ucKeySize); }
    const NiPoint3& GetPos() const { return m_Pos; }

    NiPoint3 m_Pos;
};

extern NiPosKey::CurvatureFunction DAT_145c0abb0[];     // the curvature functions by key type (no map name)
inline NiPosKey::CurvatureFunction NiPosKey::GetCurvatureFunction(KeyType eType) { return DAT_145c0abb0[eType]; }

// src: PC_PDB_2019 (NiPosData, 0x28 bytes)
class NiPosData : public NiObject
{
public:
    NiPosData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}
    virtual ~NiPosData();

    void ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);

    unsigned int m_uiNumKeys;           // 0x10
    NiPosKey* m_pkKeys;                 // 0x18
    NiAnimationKey::KeyType m_eType;    // 0x20
    unsigned char m_ucKeySize;          // 0x24
};

class NiFloatData;

// src: PC_PDB_2019 (NiPathInterpolator, 0x78 bytes; only what this function touches)
class NiPathInterpolator
{
public:
    enum
    {
        CVDATA_DIRTY_MASK = 0x0001,     // src: reasoned names
        OPENCURVE_MASK = 0x0002,
        CONSTVELOCITY_MASK = 0x0010
    };

    void ReplacePathKeys(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    float GetTotalPathLength() const;

    void SetOpenCurve(bool bOpen) { m_uFlags.SetBit(bOpen, OPENCURVE_MASK); }
    void SetCVDataNeedsUpdate(bool bUpdate) { m_uFlags.SetBit(bUpdate, CVDATA_DIRTY_MASK); }
    bool GetCVDataNeedsUpdate() const { return m_uFlags.GetBit(CVDATA_DIRTY_MASK); }
    bool GetConstVelocity() const { return m_uFlags.GetBit(CONSTVELOCITY_MASK); }
    void SetConstantVelocityData()
    {
        if (GetCVDataNeedsUpdate())
        {
            m_fTotalLength = GetTotalPathLength();
            SetCVDataNeedsUpdate(false);
        }
    }

    char pad00[0x18];
    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;     // 0x18
    unsigned int m_uiLastPathIdx;                               // 0x1c
    unsigned int m_uiLastPctIdx;                                // 0x20
    NiPointer<NiPosData> m_spPathData;                          // 0x28
    NiPointer<NiFloatData> m_spPctData;                         // 0x30
    float* m_pfPartialLength;                                   // 0x38
    float m_fTotalLength;                                       // 0x40
    float m_fMaxBankAngle;                                      // 0x44
    float m_fSmoothing;                                         // 0x48
    short m_sFollowAxis;                                        // 0x4c
    float m_fMaxCurvature;                                      // 0x50
};

// src: PC_PDB_2019 0x141c21de0
void NiPathInterpolator::ReplacePathKeys(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!m_spPathData)
        m_spPathData = new NiPosData;
    m_spPathData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    // a curve whose last key sits on its first one is closed
    unsigned char ucSize = NiPosKey::GetKeySize(eType);
    m_uiLastPathIdx = 0;
    SetOpenCurve(pkKeys->GetPos() != pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetPos());

    SetCVDataNeedsUpdate(true);
    if (GetConstVelocity())
        SetConstantVelocityData();

    m_fMaxCurvature = NiPosKey::GetCurvatureFunction(eType)(pkKeys, uiNumKeys);
}
}   // namespace f4m_141c21de0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
