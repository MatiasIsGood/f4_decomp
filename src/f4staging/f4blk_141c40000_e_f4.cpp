// src/f4staging/f4blk_141c40000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c4e620
namespace f4m_141c4e620 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    static void UpdateInitState(char* cbuffer, unsigned int* uiinitFence) throw();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, unsigned int*) throw();

struct NiColorA_141c4e620
{
    float r, g, b, a;
    NiColorA_141c4e620() throw() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};

struct NiAnimationKey { float m_fTime; NiAnimationKey() throw() : m_fTime(-1.0f) {} };

class NiLinColorKey : public NiAnimationKey
{
public:
    NiColorA_141c4e620 m_kColor;
    NiLinColorKey() throw() {}
    ~NiLinColorKey() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    static NiAnimationKey* CreateArray(unsigned int uiNumKeys) throw();
};

// src: PC_PDB_2019 0x141c4e620
NiAnimationKey* NiLinColorKey::CreateArray(unsigned int uiNumKeys) throw()
{
    return new NiLinColorKey[uiNumKeys];
}
}   // namespace f4m_141c4e620

// @f4 0x141c4eb60
namespace f4m_141c4eb60 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_141b0f450(char*, unsigned int*);
}

class NiStream {};

class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() throw() {}
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;
    NiFloatKey() : NiAnimationKey() {}
protected:
    void LoadBinary(NiStream& stream);
};

class NiLinFloatKey : public NiFloatKey
{
public:
    static void* operator new[](size_t uiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(uiSize, 0, false);
    }

protected:
    // src: PC_PDB_2019 0x141c4eb60
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinFloatKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinFloatKey* keys = new NiLinFloatKey[uiNumKeys];
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        keys[i].LoadBinary(stream);
    return keys;
}
}   // namespace f4m_141c4eb60

// @f4 0x141c4ece0
namespace f4m_141c4ece0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mm, uint32_t* flag);
}

struct Elem_141c4ece0 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[1];

    Elem_141c4ece0() : value(0xbf800000U) {}
    ~Elem_141c4ece0() {}
};

// Allocates an array of 8-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c4ece0* AllocFloatElemArray_141c4ece0(uint32_t count)
{
    return new Elem_141c4ece0[count];
}
}   // namespace f4m_141c4ece0

// @f4 0x141c4ede0
namespace f4m_141c4ede0 {
// src: PC_PDB_2019 0x141c4ede0
// NiLinFloatKey::Insert: inserts a linear float key at fTime, growing the key array by one and filling the new key
// with the default interpolated value.

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // its init state

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Gamebryo's checked memcpy.  src: PC_PDB_2019
inline void NiMemcpy(void* pvDest, size_t uiDestSize, const void* pvSrc, size_t uiCount)
{
    memcpy_s(pvDest, uiDestSize, pvSrc, uiCount);
}

// src: PC_PDB_2019
class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void* pvMem)
    {
        MemoryManager::GetSingleton().Deallocate(pvMem, false);
    }

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PC_PDB_2019
class NiFloatKey : public NiAnimationKey {
public:
    NiFloatKey() {}

    void SetValue(float fValue) { m_fValue = fValue; }

    float m_fValue;

protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiLinFloatKey : public NiFloatKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiLinFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinFloatKey* pkOldKeys = (NiLinFloatKey*)pkKeys;
    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiLinFloatKey)))
    {
        NiLinFloatKey* pkNewKeys = new NiLinFloatKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinFloatKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiLinFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinFloatKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        float fValue = GenInterpDefault(fTime, pkOldKeys, LINKEY, uiNumKeys, sizeof(NiLinFloatKey));

        NiLinFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetValue(fValue);

        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace f4m_141c4ede0
