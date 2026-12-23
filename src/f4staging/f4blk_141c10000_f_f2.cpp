// src/f4staging/f4blk_141c10000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141c1f0f0
namespace f4m_141c1f0f0 {
class NiColorA
{
public:
    float r;  // +0x0
    float g;  // +0x4
    float b;  // +0x8
    float a;  // +0xc

    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    bool operator==(const NiColorA& c) const
    {
        return r == c.r && g == c.g && b == c.b && a == c.a;
    }
    bool operator!=(const NiColorA& c) const { return !(*this == c); }
};

class NiAnimationKey
{
public:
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
};

class NiColorKey : public NiAnimationKey
{
public:
    static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                              unsigned int& uiLastIdx, unsigned char ucSize);
};

class NiObject : public NiRefObject
{
};

class NiObjectNET;

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiColorData : public NiObject
{
public:
    NiColorKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    uint32_t m_uiNumKeys;              // +0x10
    NiColorKey* m_pkKeys;              // +0x18
    NiAnimationKey::KeyType m_eType;   // +0x20
    uint8_t m_ucKeySize;               // +0x24
};

// invalid-color sentinel (NiInterpolator::INVALID_COLORA)
extern const NiColorA DAT_14384aa70;

class NiInterpolator : public NiObject
{
public:
    bool TimeHasChanged(float fTime) const { return m_fLastTime != fTime; }

    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

    float m_fLastTime;  // +0x10
};

class NiKeyBasedInterpolator : public NiInterpolator
{
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

    NiColorA m_kColorValue;                 // +0x18
    NiPointer<NiColorData> m_spColorData;   // +0x28
    uint32_t m_uiLastIdx;                   // +0x30
};

// src: PC_PDB_2019 0x141c1f0f0
bool NiColorInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kColorValue;
        if (DAT_14384aa70 == m_kColorValue)
            return false;
        return true;
    }

    if (m_spColorData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey* pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            m_kColorValue = NiColorKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);
        }
    }

    if (DAT_14384aa70 == m_kColorValue)
        return false;

    kValue = m_kColorValue;
    m_fLastTime = fTime;
    return true;
}
}   // namespace f4m_141c1f0f0

// @f4 0x141c1f360
namespace f4m_141c1f360 {
struct ColorInterpolator {
    char base[0x18];
    float red;
    float green;
    float blue;
    float alpha;
    void* keyframes;
};

extern float DAT_14384aa70;
extern float DAT_14384aa74;
extern float DAT_14384aa78;
extern float DAT_14384aa7c;

bool FUN_141c1f360(const ColorInterpolator* interpolator)
{
    if (interpolator->keyframes)
        return false;

    if (DAT_14384aa70 == interpolator->red && DAT_14384aa74 == interpolator->green &&
        DAT_14384aa78 == interpolator->blue && DAT_14384aa7c == interpolator->alpha)
        return false;

    return true;
}
}   // namespace f4m_141c1f360

// @f4 0x141c1f3b0
namespace f4m_141c1f3b0 {
// src: PC_PDB_2019 0x141c1f3b0 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts, virtual slots)

// src: PDB 1.10.155 (members, operator==, operator!=)
class NiColorA
{
public:
    bool operator==(const NiColorA& other) const
    {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }
    bool operator!=(const NiColorA& other) const { return !(*this == other); }

    float r;
    float g;
    float b;
    float a;
};

// NiInterpolator::INVALID_COLORA (src: PDB 1.10.155), a static member the shared map does not name
extern const NiColorA DAT_14384aa70;

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the assignment, Acquire, Release and their parameters); the assignment takes the new
// object, stores it, then releases the old one, as the game does
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (member, KeyType)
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

    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetColor, GetKeyAt): the keys of an array are keySize bytes
// apart
class NiColorKey : public NiAnimationKey
{
public:
    const NiColorA& GetColor() const { return m_Color; }
    NiColorKey* GetKeyAt(unsigned int index, unsigned char keySize)
    {
        return reinterpret_cast<NiColorKey*>(reinterpret_cast<char*>(this) + index * keySize);
    }

    NiColorA m_Color;
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiColorData : public NiObject
{
public:
    NiColorKey* GetAnim(unsigned int& keyCount, NiAnimationKey::KeyType& keyType, unsigned char& keySize) const
    {
        keyCount = m_uiNumKeys;
        keyType = m_eType;
        keySize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    unsigned int m_uiNumKeys;
    NiColorKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// src: PDB 1.10.155 (base, virtual slot 52 Collapse); the slots before it are named by their vtable offsets
class NiInterpolator : public NiObject
{
public:
    virtual void unknownVirtual010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void Collapse();

protected:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, Collapse)
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual void Collapse();

private:
    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

// Without keys the data goes and the color becomes the invalid one. When every key has the first key's color (always so
// for one key; only linear and step keys are compared, keys of any other type never count as posed) the data goes and
// the color becomes that one; otherwise the data stays.
void NiColorInterpolator::Collapse()
{
    if (m_spColorData)
    {
        unsigned int keyCount;
        NiAnimationKey::KeyType keyType;
        unsigned char keySize;
        NiColorKey* keys = m_spColorData->GetAnim(keyCount, keyType, keySize);
        if (keyCount == 0)
        {
            m_spColorData = 0;
            m_kColorValue = DAT_14384aa70;
        }
        else
        {
            NiColorA firstColor = keys->GetKeyAt(0, keySize)->GetColor();
            bool posed;
            if (keyCount == 1)
            {
                posed = true;
            }
            else if (keyType == NiAnimationKey::LINKEY || keyType == NiAnimationKey::STEPKEY)
            {
                posed = true;
                for (unsigned int index = 1; posed && index < keyCount; index++)
                {
                    if (keys->GetKeyAt(index, keySize)->GetColor() != firstColor)
                        posed = false;
                }
            }
            else
            {
                posed = false;
            }

            if (posed)
            {
                m_spColorData = 0;
                m_kColorValue = firstColor;
            }
        }
    }
}
}   // namespace f4m_141c1f3b0

// @f4 0x141c1fde0
namespace f4m_141c1fde0 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class TransformKeyData {
public:
    virtual void UnusedSlot0();
    virtual void DeleteThis();
    volatile long references;
};

struct TransformStream;

struct TransformPose {
    float positionMarker;
    char reserved04[0xC];
    float rotationMarker;
    char reserved14[8];
    float scaleMarker;
};

struct NiTransformInterpolator {
    char reserved[0x18];
    TransformPose pose;
    TransformKeyData* keyData;
    char reserved40[6];
    bool poseOnly;
};

extern float DAT_142c4b1f4;

void FUN_141c2c980(NiTransformInterpolator* transform, TransformStream* stream);
void FUN_141c1c000(TransformPose* pose, TransformStream* stream);
TransformKeyData* FUN_141bba130(TransformStream* stream);

void FUN_141c1fde0(NiTransformInterpolator* transform, TransformStream* stream) {
    FUN_141c2c980(transform, stream);
    FUN_141c1c000(&transform->pose, stream);
    TransformKeyData* next = FUN_141bba130(stream);
    TransformKeyData* previous = transform->keyData;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->references);
        }
        transform->keyData = next;
        if (previous && AtomicDecrement(&previous->references) == 0) {
            previous->DeleteThis();
        }
    }

    
    if (!transform->keyData && (transform->pose.scaleMarker != DAT_142c4b1f4 ||
        transform->pose.rotationMarker != DAT_142c4b1f4 || transform->pose.positionMarker != DAT_142c4b1f4)) {
        transform->poseOnly = true;
    } else {
        transform->poseOnly = false;
    }
}
}   // namespace f4m_141c1fde0
