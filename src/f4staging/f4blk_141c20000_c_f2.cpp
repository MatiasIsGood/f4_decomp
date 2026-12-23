// src/f4staging/f4blk_141c20000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c2c040
namespace f4m_141c2c040 {
bool FUN_141c2c040(float* a, float* b)
{
    return *a == *b;
}
}   // namespace f4m_141c2c040

// @f4 0x141c2c4b0
namespace f4m_141c2c4b0 {
class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS
    };

    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    typedef void (*InsertFunction)(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);

    static void GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey*& pkKeys,
        unsigned int& uiNumKeys, float fStartTime, float fEndTime);

    float m_fTime;  // +0x0
};

// Per content/type insert functions and key sizes.
extern NiAnimationKey::InsertFunction DAT_145c0b480[];
extern unsigned char DAT_145c0b7e0[];

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;  // +0x4
};

struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;  // +0x4
};

class NiEulerRotKey : public NiRotKey
{
public:
    unsigned int m_uiNumKeys[3];        // +0x14
    NiAnimationKey::KeyType m_eType[3]; // +0x20
    unsigned char m_ucSizes[3];         // +0x2c
    NiFloatKey* m_apkKeys[3];           // +0x30
    unsigned int m_uiLastIdx[3];        // +0x48
};

// src: PC_PDB_2019 0x141c2c4b0
void NiAnimationKey::GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey*& pkKeys,
    unsigned int& uiNumKeys, float fStartTime, float fEndTime)
{
    if (eType == EULERKEY)
    {
        // Euler keys hold three float key arrays; fix each one up.
        NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKeys;
        for (unsigned int i = 0; i < 3; i++)
        {
            NiAnimationKey* pkERKeys = pkEuler->m_apkKeys[i];
            unsigned int uiNumERKeys = pkEuler->m_uiNumKeys[i];
            KeyType eERType = pkEuler->m_eType[i];
            if (uiNumERKeys)
            {
                GuaranteeKeyAtStartAndEnd(FLOATKEY, eERType, pkERKeys, uiNumERKeys, fStartTime, fEndTime);
            }
            pkEuler->m_apkKeys[i] = (NiFloatKey*)pkERKeys;
            pkEuler->m_uiNumKeys[i] = uiNumERKeys;
            pkEuler->m_eType[i] = eERType;
            pkEuler->m_uiLastIdx[i] = 0;
            pkEuler->m_ucSizes[i] = DAT_145c0b7e0[FLOATKEY * NUMKEYTYPES + eERType];
        }
        return;
    }

    InsertFunction pfnInsert = DAT_145c0b480[eContent * NUMKEYTYPES + eType];
    if (uiNumKeys == 1 && pkKeys->m_fTime == fStartTime)
        return;

    pfnInsert(fStartTime, pkKeys, uiNumKeys);
    pfnInsert(fEndTime, pkKeys, uiNumKeys);
}
}   // namespace f4m_141c2c4b0

// @f4 0x141c2cd80
namespace f4m_141c2cd80 {
// src: PC_PDB_2019 (class names)
class NiAnimationKey {
public:
    enum KeyType {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY
    };

    float GetTime() const { return m_fTime; }
    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiAnimationKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }

    float m_fTime;
};

// src: PC_PDB_2019 (class and member names)
class NiEulerRotKey : public NiAnimationKey {
public:
    void GetActiveTimeRange(float& fBegin, float& fEnd) const;
};

// src: PC_PDB_2019 (class name).  Reasoned: the key-channel accessors are virtual slots 60-65.
class NiKeyBasedInterpolator {
public:
    virtual ~NiKeyBasedInterpolator();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual unsigned short GetKeyChannelCount() const;                                  // slot 60
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;                   // slot 61
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;         // slot 62
    virtual unsigned int GetKeyContent(unsigned short usChannel) const;                 // slot 63
    virtual NiAnimationKey* GetKeyArray(unsigned short usChannel) const;                // slot 64
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;                 // slot 65

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned short usChannel) const
    {
        return GetKeyArray(usChannel)->GetKeyAt(uiIndex, GetKeyStride(usChannel));
    }

private:
    virtual void GetActiveTimeRangeImpl(float& fBeginKeyTime, float& fEndKeyTime) const;
};

// src: PC_PDB_2019 0x141c2cd80
void NiKeyBasedInterpolator::GetActiveTimeRangeImpl(float& fBeginKeyTime, float& fEndKeyTime) const
{
    fBeginKeyTime = FLT_MAX;
    fEndKeyTime = -FLT_MAX;
    const unsigned short usChannelCount = GetKeyChannelCount();
    for (unsigned short us = 0; us < usChannelCount; us++) {
        float fBegin = FLT_MAX;
        float fEnd = -FLT_MAX;
        const unsigned int uiNumKeys = GetKeyCount(us);
        if (uiNumKeys > 0) {
            NiAnimationKey* pkBeginKey = GetKeyAt(0, us);
            NiAnimationKey* pkEndKey = GetKeyAt(uiNumKeys - 1, us);
            if (pkBeginKey && pkEndKey) {
                if (GetKeyType(us) == NiAnimationKey::EULERKEY) {
                    static_cast<NiEulerRotKey*>(pkBeginKey)->GetActiveTimeRange(fBegin, fEnd);
                } else {
                    fBegin = pkBeginKey->GetTime();
                    fEnd = pkEndKey->GetTime();
                }
            }
        }
        fBeginKeyTime = fBegin < fBeginKeyTime ? fBegin : fBeginKeyTime;
        fEndKeyTime = fEnd > fEndKeyTime ? fEnd : fEndKeyTime;
    }
}
}   // namespace f4m_141c2cd80
