// src/f4staging/f4blk_141c40000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c4f150
namespace f4m_141c4f150 {
// src: PC_PDB_2019 0x141c4f150
// NiLinPosKey::CreateFromStream: stream factory for linear position keys; allocates the key array and lets each key
// load itself from the stream.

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

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiStream;

// src: PC_PDB_2019
class NiAnimationKey {
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void*) {}

    float m_fTime;
};

// src: PC_PDB_2019
class NiPosKey : public NiAnimationKey {
public:
    float m_Pos[3];

protected:
    void LoadBinary(NiStream& stream);
};

// src: PC_PDB_2019
class NiLinPosKey : public NiPosKey {
public:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinPosKey* pkLinPosKeys = new NiLinPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkLinPosKeys[ui].LoadBinary(stream);
    return pkLinPosKeys;
}
}   // namespace f4m_141c4f150

// @f4 0x141c4f2d0
namespace f4m_141c4f2d0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mm, uint32_t* flag);
}

struct Elem_141c4f2d0 {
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

    Elem_141c4f2d0() : value(0xbf800000U) {}
    ~Elem_141c4f2d0() {}
};

// Allocates an array of 16-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c4f2d0* AllocFloatElemArray_141c4f2d0(uint32_t count)
{
    return new Elem_141c4f2d0[count];
}
}   // namespace f4m_141c4f2d0

// @f4 0x141c4f3d0
namespace f4m_141c4f3d0 {
// src: PC_PDB_2019 0x141c4f3d0
// NiLinPosKey::Insert: inserts a linear position key at fTime, growing the key array by one and filling the new key
// with the default interpolated position.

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
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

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
class NiPosKey : public NiAnimationKey {
public:
    NiPosKey() {}

    void SetPos(const NiPoint3& kPos) { m_Pos = kPos; }

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiLinPosKey : public NiPosKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiLinPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinPosKey* pkOldKeys = (NiLinPosKey*)pkKeys;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiLinPosKey)))
    {
        NiLinPosKey* pkNewKeys = new NiLinPosKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinPosKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiLinPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, pkOldKeys, LINKEY, uiNumKeys, sizeof(NiLinPosKey));

        NiLinPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetPos(kPt);

        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace f4m_141c4f3d0

// @f4 0x141c4f8b0
namespace f4m_141c4f8b0 {
// src: PC_PDB_2019 0x141c4f8b0
// NiLinRotKey::CreateFromStream: stream factory for linear rotation keys; allocates the key array and lets each key
// load itself from the stream.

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

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiStream;

// src: PC_PDB_2019
class NiAnimationKey {
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void*) {}

    float m_fTime;
};

// src: PC_PDB_2019
class NiQuaternion {
public:
    NiQuaternion(float fW, float fX, float fY, float fZ);

    float m_fW, m_fX, m_fY, m_fZ;
};

// src: PC_PDB_2019
class NiRotKey : public NiAnimationKey {
public:
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}

    NiQuaternion m_quat;

protected:
    void LoadBinary(NiStream& stream);
};

// src: PC_PDB_2019
class NiLinRotKey : public NiRotKey {
public:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinRotKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinRotKey* pkLinRotKeys = new NiLinRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkLinRotKeys[ui].LoadBinary(stream);
    return pkLinRotKeys;
}
}   // namespace f4m_141c4f8b0

// @f4 0x141c4fa50
namespace f4m_141c4fa50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();
void FUN_141ba8a70(void* self, float a, float b, float c, float d) throw();

struct Inner_141c51d30
{
    float v[4];
    Inner_141c51d30() throw() { FUN_141ba8a70(this, 0.0f, 0.0f, 0.0f, 0.0f); }
};

struct Entry_141c51d30
{
    float value;
    Inner_141c51d30 inner;
    Entry_141c51d30() throw() : value(-1.0f) {}
    ~Entry_141c51d30() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

Entry_141c51d30* FUN_141c4fa50(uint32_t count) throw()
{
    return new Entry_141c51d30[count];
}
}   // namespace f4m_141c4fa50

// @f4 0x141c4fb80
namespace f4m_141c4fb80 {
class MemoryManager;
class NiAnimationKey;

extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern bool FUN_141c2c610(float fTime, class NiAnimationKey const *pkKeys,
                          unsigned int uiNumKeys, unsigned int &uiInsertAt,
                          unsigned char ucSize);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
inline MemoryManager *KeyMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
class NiAnimationKey {
public:
  float m_fTime;
  NiAnimationKey() : m_fTime(-1.0f) {}
  ~NiAnimationKey() {}
  static void *operator new[](size_t size) throw() {
    return FUN_141b0efd0(KeyMemoryManager(), size, 0, false);
  }
  static void operator delete[](void *block) {
    FUN_141b0f2e0(KeyMemoryManager(), block, false);
  }
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  NiQuaternion(float w, float x, float y, float z);
};
class NiRotKey : public NiAnimationKey {
public:
  NiQuaternion m_kQuat;
  NiRotKey() : m_kQuat(0, 0, 0, 0) {}
};
extern NiQuaternion FUN_141c2e340(float, NiRotKey *, int, unsigned,
                                  unsigned char);
extern void FUN_141c2de90(NiAnimationKey *, unsigned, unsigned char);
class NiLinRotKey : public NiRotKey {

protected:
  static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned &uiNumKeys);
};
// src: PC_PDB_2019 0x141c4fb80
bool NiLinRotKey::Insert(float fTime, NiAnimationKey *&pkKeys,
                         unsigned &uiNumKeys) {
  NiLinRotKey *keys = static_cast<NiLinRotKey *>(pkKeys);
  unsigned uiInsertAt;
  if (FUN_141c2c610(fTime, keys, uiNumKeys, uiInsertAt, sizeof(NiLinRotKey))) {
    NiLinRotKey *newKeys = new NiLinRotKey[uiNumKeys + 1];
    memcpy_s(newKeys, (uiNumKeys + 1) * unsigned(sizeof(NiLinRotKey)), keys,
             uiInsertAt * sizeof(NiLinRotKey));
    if (uiNumKeys > uiInsertAt) {
      unsigned tailSize =
          (uiNumKeys - uiInsertAt) * unsigned(sizeof(NiLinRotKey));
      memcpy_s(newKeys + (uiInsertAt + 1), tailSize, keys + uiInsertAt,
               tailSize);
    }
    NiQuaternion kQ =
        FUN_141c2e340(fTime, keys, 1, uiNumKeys, sizeof(NiLinRotKey));
    auto &key = newKeys[uiInsertAt];
    key.m_fTime = fTime;
    key.m_kQuat = kQ;
    ++uiNumKeys;
    delete[] keys;
    pkKeys = newKeys;
    FUN_141c2de90(newKeys, uiNumKeys, sizeof(NiLinRotKey));
    return true;
  }
  return false;
}
}   // namespace f4m_141c4fb80
