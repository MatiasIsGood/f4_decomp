// src/f4staging/f4blk_141c20000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c23160
namespace f4m_141c23160 {
// src: PC_PDB_2019 0x141c23160 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, GetTime, GetKeyAt and the key types with their literal values)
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

    float GetTime() const { return m_fTime; }

    // the key uiIndex keys of ucKeySize bytes after this one
    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base)
class NiPosKey : public NiAnimationKey
{
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiPosData
{
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    uint8_t unknown000[0x10];
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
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

// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, GetConstVelocity, GetPathKeys, GetPercentLoc, GetLoc and their parameters)
class NiPathInterpolator
{
public:
    // 0x0010: the flag for a path walked at constant speed
    bool GetConstVelocity() const { return m_uFlags.GetBit(0x0010); }

    NiPosKey* GetPathKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        NiPosKey* keys = 0;
        if (m_spPathData)
        {
            keys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        }
        else
        {
            uiNumKeys = 0;
            eType = NiAnimationKey::NOINTERP;
            ucSize = 0;
        }
        return keys;
    }

    void GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);

private:
    void GetPercentLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);

    uint8_t unknown000[0x18];
    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;
    unsigned int m_uiLastPathIdx;
    uint8_t unknown020[0x8];
    NiPointer<NiPosData> m_spPathData;
};

// The pair of path keys around fTime and fTime's place between them (0 at the first, 1 at the second). The search
// starts at the last pair found and wraps round once; times before the first key or after the last clamp to the first
// or the last pair. A path at constant speed is looked up by its percentage keys instead.
void NiPathInterpolator::GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime)
{
    if (GetConstVelocity())
    {
        GetPercentLoc(fTime, uiI1, uiI2, fNormTime);
        m_uiLastPathIdx = uiI1;
        return;
    }

    unsigned int keyCount;
    NiAnimationKey::KeyType keyType;
    unsigned char keySize;
    NiPosKey* keys = GetPathKeys(keyCount, keyType, keySize);

    if (fTime <= keys->GetKeyAt(0, keySize)->GetTime())
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }

    if (fTime >= keys->GetKeyAt(keyCount - 1, keySize)->GetTime())
    {
        uiI1 = keyCount - 2;
        uiI2 = keyCount - 1;
        fNormTime = 1.0f;
        return;
    }

    bool firstPass = true;
    unsigned int first;
    unsigned int second = 0;
    for (first = m_uiLastPathIdx; first < keyCount - 1;)
    {
        if (fTime == keys->GetKeyAt(first, keySize)->GetTime())
        {
            m_uiLastPathIdx = first;
            second = first + 1;
            break;
        }
        else if (fTime > keys->GetKeyAt(first, keySize)->GetTime() &&
                 fTime < keys->GetKeyAt(first + 1, keySize)->GetTime())
        {
            m_uiLastPathIdx = first;
            second = first + 1;
            break;
        }

        if (first == keyCount - 2 && firstPass)
        {
            first = 0;
            firstPass = false;
            continue;
        }

        first++;
    }

    fNormTime = (fTime - keys->GetKeyAt(first, keySize)->GetTime()) /
                (keys->GetKeyAt(second, keySize)->GetTime() - keys->GetKeyAt(first, keySize)->GetTime());
    uiI1 = first;
    uiI2 = second;
}
}   // namespace f4m_141c23160

// @f4 0x141c23300
namespace f4m_141c23300 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct SampleStorage
{
    void* owner;
    void* format;
    void* allocator;
    const uint8_t* samples;
    int32_t interpolation;
    uint8_t stride;
};

struct SampleTrack
{
    uint8_t trackState[0x28];
    const SampleStorage* storage;
};

typedef void (*Interpolator)(float weight, const uint8_t* first, const uint8_t* second, Vector3* result);
extern Interpolator DAT_145c0adf0[];

float FUN_141c23300(const SampleTrack* track, uint32_t first, uint32_t second, float weight)
{
    const uint8_t* samples = 0;
    uint8_t stride;
    int32_t interpolation;
    if (track->storage)
    {
        interpolation = track->storage->interpolation;
        stride = track->storage->stride;
        samples = track->storage->samples;
    }
    else
    {
        interpolation = 0;
        stride = 0;
    }

    Vector3 result;
    DAT_145c0adf0[interpolation](weight, samples + first * stride, samples + second * stride, &result);
    return sqrtf(result.y * result.y + result.x * result.x + result.z * result.z);
}
}   // namespace f4m_141c23300
