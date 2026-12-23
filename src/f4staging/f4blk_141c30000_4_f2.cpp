// src/f4staging/f4blk_141c30000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c34200
namespace f4m_141c34200 {
extern unsigned char DAT_142e1f308;
int __cdecl FUN_141c4d1d0(float fValue, void* uiArg1, unsigned int uiArg2, unsigned int uiArg3,
                                  void* pArg4, unsigned char ucArg5);
struct BoolKeyData
{
    unsigned char prefix[0x10];
    unsigned int unk08;
    void* unk0c;
    unsigned int unk10;
    unsigned char unk14;
};
struct BoolInterpolator
{
    unsigned char prefix[0x10];
    float unk08;
    unsigned int reserved;
    unsigned char unk0c;
    BoolKeyData* unk10;
    unsigned char unk14;
    bool __thiscall FUN_141c34200(float fValue, int iValue, unsigned char* pOut);
};
bool __thiscall BoolInterpolator::FUN_141c34200(float fValue, int iValue, unsigned char* pucOut)

{

    if (unk08 == fValue)

    {

        if (unk0c == DAT_142e1f308)

        {

            *pucOut = 0;

            return false;

        }

        *pucOut = (unk0c != 0);

        return true;

    }



    BoolKeyData* pData = unk10;

    if (pData != 0)

    {

        unsigned int uiOther = pData->unk10;

        unsigned int ItemUpdateArray = pData->unk08;

        unsigned char ucFlag = pData->unk14;

        void* uiKey = pData->unk0c;

        if (ItemUpdateArray > 0)

        {

            unk0c = ((unsigned char)FUN_141c4d1d0(fValue, uiKey, uiOther, ItemUpdateArray, &unk14, ucFlag) != 0);

        }

    }



    if (unk0c == DAT_142e1f308)

    {

        *pucOut = 0;

        return false;

    }

    *pucOut = (unk0c != 0);

    unk08 = fValue;

    return true;

}
}   // namespace f4m_141c34200

// @f4 0x141c34a60
namespace f4m_141c34a60 {
// src: PC_PDB_2019 0x141c34a60 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiObjectNET;

// src: PDB 1.10.155 (members and the key types with their literal values)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, members, GetBool, GetKeyAt, GenInterp and its parameters)
class NiBoolKey : public NiAnimationKey
{
public:
    bool GetBool() const { return m_bBool; }

    // the key uiIndex keys of ucKeySize bytes after this one
    NiBoolKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiBoolKey*)((char*)this + uiIndex * ucKeySize);
    }

    static bool GenInterp(float fTime, NiBoolKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
                          unsigned int& uiLastIdx, unsigned char ucSize);

private:
    bool m_bBool;
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiBoolData
{
public:
    NiBoolKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    uint8_t unknown000[0x10];
    unsigned int m_uiNumKeys;
    NiBoolKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};
// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (members, the virtual destructor, TimeHasChanged)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();

    bool TimeHasChanged(float fTime) { return m_fLastTime != fTime; }

protected:
    uint8_t unknown008[0x8];
    float m_fLastTime;
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// NiInterpolator::INVALID_BOOL (src: PDB 1.10.155), a static member the shared map does not name
extern const unsigned char DAT_142e1f308;

// src: PDB 1.10.155 (base, members, GetKeys)
class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    NiBoolKey* GetKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spBoolData)
        {
            return m_spBoolData->GetAnim(uiNumKeys, eType, ucSize);
        }

        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

protected:
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PDB 1.10.155 (base, members, Update and its parameters)
class NiBoolTimelineInterpolator : public NiBoolInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);

private:
    unsigned int m_uiPreviousIdx;
    bool m_bPreviousValue;
};

// The boolean at fTime, from the keys when the time has moved on, otherwise the value kept from the last update. When
// the keys give the same value as last time, an opposite key passed over since the last update (wrapping round once
// after a loop) is reported instead, so that no event of the timeline is missed. False while the value is invalid.
bool NiBoolTimelineInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    if (!TimeHasChanged(fTime))
    {
        if (m_bBoolValue == DAT_142e1f308)
        {
            bValue = false;
            return false;
        }
        bValue = (m_bBoolValue != 0);
        return true;
    }

    unsigned int keyCount;
    unsigned char keySize;
    NiAnimationKey::KeyType keyType;
    NiBoolKey* keys = GetKeys(keyCount, keyType, keySize);
    if (keyCount > 0)
    {
        m_uiPreviousIdx = m_uiLastIdx;
        bool interpolated = NiBoolKey::GenInterp(fTime, keys, keyType, keyCount, m_uiLastIdx, keySize);
        unsigned int current = m_uiLastIdx;
        bool value = interpolated;

        if (value == m_bPreviousValue)
        {
            bool wanted = !value;

            if (m_uiPreviousIdx != current && m_uiPreviousIdx + 1 > current)
            {
                // looped: from the previous key to the end, then from the start to the current key
                for (unsigned int i = m_uiPreviousIdx + 1; i < keyCount; i++)
                {
                    if (keys->GetKeyAt(i, keySize)->GetBool() == wanted)
                    {
                        value = wanted;
                        break;
                    }
                }

                if (value != wanted)
                {
                    for (unsigned int i = 0; i < current; i++)
                    {
                        if (keys->GetKeyAt(i, keySize)->GetBool() == wanted)
                        {
                            value = wanted;
                            break;
                        }
                    }
                }
            }
            else
            {
                for (unsigned int i = m_uiPreviousIdx + 1; i < current && i < keyCount; i++)
                {
                    if (keys->GetKeyAt(i, keySize)->GetBool() == wanted)
                    {
                        value = wanted;
                        break;
                    }
                }
            }
        }

        m_bBoolValue = (value != 0);
        m_bPreviousValue = interpolated;
    }

    if (m_bBoolValue == DAT_142e1f308)
    {
        bValue = false;
        return false;
    }

    bValue = (m_bBoolValue != 0);
    m_fLastTime = fTime;
    return true;
}
}   // namespace f4m_141c34a60
