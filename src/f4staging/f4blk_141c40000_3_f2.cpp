// src/f4staging/f4blk_141c40000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c43010
namespace f4m_141c43010 {
// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pkObject)
    {
        if (pkObject) {
            pkObject->IncRefCount();
        }
        T* pkOld = m_pObject;
        m_pObject = pkObject;
        if (pkOld) {
            pkOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
    bool operator==(const NiPoint3& kPt) const { return x == kPt.x && y == kPt.y && z == kPt.z; }
    bool operator!=(const NiPoint3& kPt) const { return !(*this == kPt); }

    float x, y, z;
};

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

    float m_fTime;
};

// src: PC_PDB_2019 (class name)
class NiPosKey : public NiAnimationKey {
public:
    NiPosKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiPosKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }
    const NiPoint3& GetPos() const { return m_Pos; }

    NiPoint3 m_Pos;
};

// src: PC_PDB_2019 (class and member names)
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

// NiPoint3Interpolator's invalid value (unnamed data, three floats)
extern const NiPoint3 DAT_14384aa60;

// src: PC_PDB_2019 (class name)
class NiInterpolator : public NiRefObject {
public:
    float m_fLastTime;
};

// src: PC_PDB_2019 (class and member names)
class NiPoint3Interpolator : public NiInterpolator {
public:
    virtual void Collapse();

    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c43010
void NiPoint3Interpolator::Collapse()
{
    if (m_spPoint3Data) {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey* pkKeys = m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys == 0) {
            m_spPoint3Data = nullptr;
            m_kPoint3Value = DAT_14384aa60;
        } else {
            NiPoint3 kValue = pkKeys->GetKeyAt(0, ucSize)->GetPos();
            bool bCollapse = false;
            if (uiNumKeys == 1) {
                bCollapse = true;
            } else if (eType == NiAnimationKey::LINKEY || eType == NiAnimationKey::STEPKEY) {
                bCollapse = true;
                for (unsigned int ui = 1; bCollapse && ui < uiNumKeys; ui++) {
                    NiPosKey* pkKey = pkKeys->GetKeyAt(ui, ucSize);
                    if (pkKey->GetPos() != kValue) {
                        bCollapse = false;
                    }
                }
            }
            if (bCollapse) {
                m_spPoint3Data = nullptr;
                m_kPoint3Value = kValue;
            }
        }
    }
}
}   // namespace f4m_141c43010

// @f4 0x141c43660
namespace f4m_141c43660 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiRotData {
public:
    virtual ~NiRotData();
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
    virtual bool IsEqual(NiRotData* other);
};

// src: RTTI (.?AVNiQuaternionInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiQuaternionInterpolator {
public:
    virtual ~NiQuaternionInterpolator();

    void* unk08;
    void* unk10;
    float w;  // 18
    float x;  // 1C
    float y;  // 20
    float z;  // 24

    NiRotData* keyData; // 28
};

bool FUN_141c2c9c0(NiQuaternionInterpolator* interpolator, NiQuaternionInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiQuaternionInterpolator) and RTTI. Equal when the
// base is equal, the constant rotation matches and both hold equal key data or neither holds any.
bool IsEqual(NiQuaternionInterpolator* interpolator, NiQuaternionInterpolator* other)
{
    if (!FUN_141c2c9c0(interpolator, other) || interpolator->w != other->w ||
        interpolator->x != other->x ||
        interpolator->y != other->y ||
        interpolator->z != other->z) {
        return false;
    }
    if ((interpolator->keyData && !other->keyData) || (!interpolator->keyData && other->keyData)) {
        return false;
    }
    if (interpolator->keyData && !interpolator->keyData->IsEqual(other->keyData)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c43660

// @f4 0x141c438b0
namespace f4m_141c438b0 {
class NiQuaternion
{
public:
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
    float w;  // +0xc

    NiQuaternion(float fX = 0.0f, float fY = 0.0f, float fZ = 0.0f, float fW = 0.0f) : x(fX), y(fY), z(fZ), w(fW) {}

    bool operator==(const NiQuaternion& c) const
    {
        return x == c.x && y == c.y && z == c.z && w == c.w;
    }
    bool operator!=(const NiQuaternion& c) const { return !(*this == c); }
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

class NiRotKey : public NiAnimationKey
{
public:
    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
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

class NiRotData : public NiObject
{
public:
    NiRotKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    uint32_t m_uiNumKeys;              // +0x10
    NiRotKey* m_pkKeys;              // +0x18
    NiAnimationKey::KeyType m_eType;   // +0x20
    uint8_t m_ucKeySize;               // +0x24
};

// invalid-color sentinel (NiInterpolator::INVALID_COLORA)
extern const NiQuaternion DAT_145c0aa48;

class NiInterpolator : public NiObject
{
public:
    bool TimeHasChanged(float fTime) const { return m_fLastTime != fTime; }

    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);

    float m_fLastTime;  // +0x10
};

class NiKeyBasedInterpolator : public NiInterpolator
{
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);

    NiQuaternion m_kQuatValue;                 // +0x18
    NiPointer<NiRotData> m_spRotData;   // +0x28
    uint32_t m_uiLastIdx;                   // +0x30
};

// src: PC_PDB_2019 0x141c438b0
bool NiQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kQuatValue;
        if (DAT_145c0aa48 == m_kQuatValue)
            return false;
        return true;
    }

    if (m_spRotData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiRotKey* pkKeys = m_spRotData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            m_kQuatValue = NiRotKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);
        }
    }

    if (DAT_145c0aa48 == m_kQuatValue)
        return false;

    kValue = m_kQuatValue;
    m_fLastTime = fTime;
    return true;
}
}   // namespace f4m_141c438b0

// @f4 0x141c43b20
namespace f4m_141c43b20 {
struct Object
{
    uint8_t unknown000[0x18];
    float field018;
    float field01c;
    float field020;
    float field024;
    void* field028;
};

extern float DAT_145c0aa48;
extern float DAT_145c0aa4c;
extern float DAT_145c0aa50;
extern float DAT_145c0aa54;

bool FUN_141c43b20(const Object* object)
{
    if (object->field028 != nullptr)
        return false;

    if (DAT_145c0aa48 != object->field018 ||
        DAT_145c0aa4c != object->field01c ||
        DAT_145c0aa50 != object->field020 ||
        DAT_145c0aa54 != object->field024)
        return true;

    return false;
}
}   // namespace f4m_141c43b20

// @f4 0x141c43b70
namespace f4m_141c43b70 {
// src: PC_PDB_2019 0x141c43b70 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts, virtual slots)

// src: PDB 1.10.155 (members, operator==, operator!=)
class NiQuaternion
{
public:
    bool operator==(const NiQuaternion& other) const
    {
        return m_fW == other.m_fW && m_fX == other.m_fX && m_fY == other.m_fY && m_fZ == other.m_fZ;
    }
    bool operator!=(const NiQuaternion& other) const
    {
        return m_fW != other.m_fW || m_fX != other.m_fX || m_fY != other.m_fY || m_fZ != other.m_fZ;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiInterpolator::INVALID_QUATERNION (src: PDB 1.10.155), a static member the shared map does not name
extern const NiQuaternion DAT_145c0aa48;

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

// src: PDB 1.10.155 (base, member, GetQuaternion, GetKeyAt): the keys of an array are keySize bytes apart
class NiRotKey : public NiAnimationKey
{
public:
    const NiQuaternion& GetQuaternion() const { return m_quat; }
    NiRotKey* GetKeyAt(unsigned int index, unsigned char keySize)
    {
        return reinterpret_cast<NiRotKey*>(reinterpret_cast<char*>(this) + index * keySize);
    }

    NiQuaternion m_quat;
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiRotData : public NiObject
{
public:
    NiRotKey* GetAnim(unsigned int& keyCount, NiAnimationKey::KeyType& keyType, unsigned char& keySize) const
    {
        keyCount = m_uiNumKeys;
        keyType = m_eType;
        keySize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    unsigned int m_uiNumKeys;
    NiRotKey* m_pkKeys;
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
class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual void Collapse();

private:
    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

// Without keys the data goes and the rotation becomes the invalid one. When every key has the first key's rotation
// (always so for one key unless it is an Euler key; only linear and step keys are compared, keys of any other type
// never count as posed) the data goes and the rotation becomes that one; otherwise the data stays.
void NiQuaternionInterpolator::Collapse()
{
    if (m_spQuaternionData)
    {
        unsigned int keyCount;
        NiAnimationKey::KeyType keyType;
        unsigned char keySize;
        NiRotKey* keys = m_spQuaternionData->GetAnim(keyCount, keyType, keySize);
        if (keyCount == 0)
        {
            m_spQuaternionData = 0;
            m_kQuaternionValue = DAT_145c0aa48;
        }
        else
        {
            NiQuaternion firstRotation = keys->GetKeyAt(0, keySize)->GetQuaternion();
            bool posed;
            if (keyCount == 1 && keyType != NiAnimationKey::EULERKEY)
            {
                posed = true;
            }
            else if (keyType == NiAnimationKey::LINKEY || keyType == NiAnimationKey::STEPKEY)
            {
                posed = true;
                for (unsigned int index = 1; posed && index < keyCount; index++)
                {
                    if (keys->GetKeyAt(index, keySize)->GetQuaternion() != firstRotation)
                        posed = false;
                }
            }
            else
            {
                posed = false;
            }

            if (posed)
            {
                m_spQuaternionData = 0;
                m_kQuaternionValue = firstRotation;
            }
        }
    }
}
}   // namespace f4m_141c43b70
