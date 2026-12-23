// src/f4staging/f4blk_141c40000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141c4ad00
namespace f4m_141c4ad00 {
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
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
    static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem);
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
protected:
    void LoadBinary(NiStream& stream);
public:
    float m_fValue;
};

class NiBezFloatKey : public NiFloatKey {
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    float m_fInTan;
    float m_fOutTan;
};

// src: PC_PDB_2019 0x141c4ad00
NiAnimationKey* NiBezFloatKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezFloatKey* pkBezKeys = new NiBezFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkBezKeys[ui].LoadBinary(stream);
        NiStreamLoadBinary(stream, pkBezKeys[ui].m_fInTan);
        NiStreamLoadBinary(stream, pkBezKeys[ui].m_fOutTan);
    }
    return pkBezKeys;
}
}   // namespace f4m_141c4ad00

// @f4 0x141c4afd0
namespace f4m_141c4afd0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mm, uint32_t* flag);
}

struct Elem_141c4afd0 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[3];

    Elem_141c4afd0() : value(0xbf800000U) {}
    ~Elem_141c4afd0() {}
};

// Allocates an array of 16-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c4afd0* AllocFloatElemArray_141c4afd0(uint32_t count)
{
    return new Elem_141c4afd0[count];
}
}   // namespace f4m_141c4afd0
