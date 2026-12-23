// src/f4staging/f4blk_141c50000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c54100
namespace f4m_141c54100 {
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
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
protected:
    void LoadBinary(NiStream& stream);
public:
    NiQuaternion m_quat;
};

class NiTCBRotKey : public NiRotKey {
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
};

// src: PC_PDB_2019 0x141c54100
NiAnimationKey* NiTCBRotKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiTCBRotKey* pkTCBKeys = new NiTCBRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkTCBKeys[ui].NiRotKey::LoadBinary(stream);
        NiStreamLoadBinary(stream, pkTCBKeys[ui].m_fTension);
        NiStreamLoadBinary(stream, pkTCBKeys[ui].m_fContinuity);
        NiStreamLoadBinary(stream, pkTCBKeys[ui].m_fBias);
    }
    return pkTCBKeys;
}
}   // namespace f4m_141c54100

// @f4 0x141c544b0
namespace f4m_141c544b0 {
// src: PC_PDB_2019 0x141c544b0

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(char* manager, uint32_t* initFence);
void* FUN_141b0efd0(char* manager, size_t size, uint32_t alignment, bool aligned);

class NiMemObject {
public:
    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);
};

class NiAnimationKey : public NiMemObject {
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
};

class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
};

class NiTCBRotKey : public NiRotKey {
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
    NiTCBRotKey() {}
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);
};

NiAnimationKey* NiTCBRotKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiTCBRotKey[uiNumKeys];
}
}   // namespace f4m_141c544b0

// @f4 0x141c545e0
namespace f4m_141c545e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }

    void* Allocate(size_t bytes, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
};

class NiQuaternion {
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);

private:
    float m_w;
    float m_x;
    float m_y;
    float m_z;
};

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY };

    NiAnimationKey() : m_time(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](size_t bytes) {
        return MemoryManager::GetSingleton().Allocate(bytes, 0, false);
    }

    static void operator delete[](void* memory) {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }

    static bool OkayToInsert(float time, const NiAnimationKey* keys, unsigned int count,
        unsigned int& index, unsigned char keySize);

protected:
    float m_time;
};

class NiRotKey : public NiAnimationKey {
protected:
    NiRotKey() : m_rotation(0.0f, 0.0f, 0.0f, 0.0f) {}

    static NiQuaternion GenInterpDefault(float time, NiRotKey* keys, KeyType type,
        unsigned int count, unsigned char keySize);

    NiQuaternion m_rotation;
};

class NiTCBRotKey : public NiRotKey {
protected:
    static bool Insert(float time, NiAnimationKey*& keys, unsigned int& count);
    static void FillDerivedVals(NiAnimationKey* keys, unsigned int count, unsigned char keySize);

private:
    float m_tension;
    float m_continuity;
    float m_bias;
    NiQuaternion m_inTangent;
    NiQuaternion m_outTangent;
};

// src: PC_PDB_2019 0x141c545e0
bool NiTCBRotKey::Insert(float time, NiAnimationKey*& keys, unsigned int& count) {
    NiTCBRotKey* oldKeys = static_cast<NiTCBRotKey*>(keys);
    const unsigned char keySize = sizeof(NiTCBRotKey);
    unsigned int index;
    if (OkayToInsert(time, oldKeys, count, index, keySize)) {
        NiTCBRotKey* newKeys = new NiTCBRotKey[count + 1];
        memcpy_s(newKeys, (count + 1) * keySize, oldKeys, index * sizeof(NiTCBRotKey));
        if (count > index) {
            const unsigned int suffixBytes = (count - index) * keySize;
            memcpy_s(newKeys + (index + 1), suffixBytes, oldKeys + index, suffixBytes);
        }

        NiQuaternion rotation = GenInterpDefault(time, oldKeys, TCBKEY, count, keySize);
        NiTCBRotKey& insertedKey = newKeys[index];
        insertedKey.m_time = time;
        insertedKey.m_rotation = rotation;
        insertedKey.m_tension = 0.0f;
        insertedKey.m_continuity = 0.0f;
        insertedKey.m_bias = 0.0f;

        ++count;
        delete[] oldKeys;
        keys = newKeys;
        FillDerivedVals(newKeys, count, keySize);
        return true;
    }
    return false;
}
}   // namespace f4m_141c545e0
