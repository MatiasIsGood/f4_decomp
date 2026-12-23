// src/f4staging/f4blk_141c40000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c4d610
namespace f4m_141c4d610 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t stSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char* pInstance, unsigned int* puiState);
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual size_t DoRead(void* pvBuffer, size_t uiBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t uiBytes);

    size_t Read(void* pvBuffer, size_t uiBytes)
    {
        size_t uiRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    size_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    char pad08[0x390];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& stream, T& value)
{
    stream.m_pkIstr->Read(&value, sizeof(T));
}

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
    static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem);
    float m_fTime;
};

class NiQuaternion {
public:
    NiQuaternion(float w, float x, float y, float z);
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
    NiQuaternion m_quat;
};

class NiFloatKey;

class NiEulerRotKey : public NiRotKey {
public:
    NiEulerRotKey()
    {
        m_uiNumKeys[0] = 0; m_uiNumKeys[1] = 0; m_uiNumKeys[2] = 0;
        m_apkKeys[0] = 0; m_apkKeys[1] = 0; m_apkKeys[2] = 0;
        m_eType[0] = NOINTERP; m_eType[1] = NOINTERP; m_eType[2] = NOINTERP;
        m_uiLastIdx[0] = 0; m_uiLastIdx[1] = 0; m_uiLastIdx[2] = 0;
        m_ucSizes[0] = 0; m_ucSizes[1] = 0; m_ucSizes[2] = 0;
    }
protected:
    void LoadBinary(NiStream& stream);
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c4d610
NiAnimationKey* NiEulerRotKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiEulerRotKey* pkEulerKeys = new NiEulerRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkEulerKeys[ui].LoadBinary(stream);
    }
    return pkEulerKeys;
}
}   // namespace f4m_141c4d610

// @f4 0x141c4db10
namespace f4m_141c4db10 {
// src: PC_PDB_2019 0x141c4db10
// NiEulerRotKey::CreateArray -- allocate and construct an array of Euler rotation keys.

struct NiEulerRotKey;

class MemoryManager {
public:
    void* Allocate(uint64_t size, unsigned int flags, bool clear);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

    friend struct NiEulerRotKey;
};

extern "C" {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141ba8a70(void* quat, float x, float y, float z, float w);
}

class NiAnimationKey {
public:
    float m_fTime;
};

struct NiEulerRotKey : NiAnimationKey {
protected:
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);

public:
    float m_afQuat[4];
    unsigned int m_uiNumKeys[3];
    unsigned int m_eType[3];
    unsigned char m_ucSizes[3];
    void* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

    __forceinline NiEulerRotKey();
    inline ~NiEulerRotKey() {}

    inline void* operator new[](size_t size);
};

static_assert(sizeof(NiEulerRotKey) == 0x58, "key size");

void* NiEulerRotKey::operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

NiEulerRotKey::NiEulerRotKey()
{
    m_fTime = -1.0f;
    FUN_141ba8a70(m_afQuat, 0.0f, 0.0f, 0.0f, 0.0f);
    m_uiNumKeys[0] = 0;
    m_uiNumKeys[1] = 0;
    m_uiNumKeys[2] = 0;
    m_eType[0] = 0;
    m_apkKeys[0] = 0;
    m_apkKeys[1] = 0;
    m_apkKeys[2] = 0;
    m_eType[1] = 0;
    m_eType[2] = 0;
    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;
    m_ucSizes[0] = 0;
    m_ucSizes[1] = 0;
    m_ucSizes[2] = 0;
}

NiAnimationKey* NiEulerRotKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiEulerRotKey[uiNumKeys];
}
}   // namespace f4m_141c4db10
