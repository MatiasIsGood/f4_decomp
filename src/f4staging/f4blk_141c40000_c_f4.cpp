// src/f4staging/f4blk_141c40000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141c4c730
namespace f4m_141c4c730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, size_t, uint32_t, uint8_t) throw();
void FUN_141ba8a70(void*, float, float, float, float) throw();
void FUN_141c2dd30(void*, void*) throw();

struct NiStream;

struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
    NiQuaternion() throw() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) throw()
    {
        FUN_141ba8a70(this, fW, fX, fY, fZ);
    }
};

struct NiRotKey
{
    float m_fTime;
    NiQuaternion m_quat;
    NiRotKey() throw() : m_fTime(-1.0f), m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
    void LoadBinary(NiStream& stream)
    {
        FUN_141c2dd30(this, &stream);
    }
};

struct NiBezRotKey : NiRotKey
{
    NiQuaternion m_IntQuat;
    NiBezRotKey() throw() {}
    ~NiBezRotKey() throw() {}
    void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980[0], &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980[0], size, 0, 0);
    }
};

NiBezRotKey* FUN_141c4c730(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezRotKey* pkKeys = new NiBezRotKey[uiNumKeys];
    for (unsigned int uiI = 0; uiI < uiNumKeys; ++uiI)
    {
        pkKeys[uiI].LoadBinary(stream);
    }
    return pkKeys;
}
}   // namespace f4m_141c4c730

// @f4 0x141c4c8e0
namespace f4m_141c4c8e0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, unsigned int*) throw();

class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion() throw() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) throw();
};

class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() throw() : m_fTime(-1.0f) {}
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_Quat;
    NiRotKey() throw() : m_Quat(0.0f, 0.0f, 0.0f, 0.0f) {}
};

class NiBezRotKey : public NiRotKey
{
public:
    NiQuaternion m_IntQuat;
    NiBezRotKey() throw() {}
    ~NiBezRotKey() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    static NiAnimationKey* CreateArray(unsigned int uiNumKeys) throw();
};

// src: PC_PDB_2019 0x141c4c8e0
NiAnimationKey* NiBezRotKey::CreateArray(unsigned int uiNumKeys) throw()
{
    return new NiBezRotKey[uiNumKeys];
}
}   // namespace f4m_141c4c8e0

// @f4 0x141c4ca10
namespace f4m_141c4ca10 {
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
extern void FUN_141c4cd10(NiAnimationKey *, unsigned, unsigned char);
class NiBezRotKey : public NiRotKey {
  NiQuaternion m_IntQuat;

protected:
  static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned &uiNumKeys);
};
// src: PC_PDB_2019 0x141c4ca10
bool NiBezRotKey::Insert(float fTime, NiAnimationKey *&pkKeys,
                         unsigned &uiNumKeys) {
  NiBezRotKey *keys = static_cast<NiBezRotKey *>(pkKeys);
  unsigned uiInsertAt;
  if (FUN_141c2c610(fTime, keys, uiNumKeys, uiInsertAt, sizeof(NiBezRotKey))) {
    NiBezRotKey *newKeys = new NiBezRotKey[uiNumKeys + 1];
    memcpy_s(newKeys, (uiNumKeys + 1) * unsigned(sizeof(NiBezRotKey)), keys,
             uiInsertAt * sizeof(NiBezRotKey));
    if (uiNumKeys > uiInsertAt) {
      unsigned tailSize =
          (uiNumKeys - uiInsertAt) * unsigned(sizeof(NiBezRotKey));
      memcpy_s(newKeys + (uiInsertAt + 1), tailSize, keys + uiInsertAt,
               tailSize);
    }
    NiQuaternion kQ =
        FUN_141c2e340(fTime, keys, 2, uiNumKeys, sizeof(NiBezRotKey));
    auto &key = newKeys[uiInsertAt];
    key.m_fTime = fTime;
    key.m_kQuat = kQ;
    ++uiNumKeys;
    delete[] keys;
    pkKeys = newKeys;
    FUN_141c4cd10(newKeys, uiNumKeys, sizeof(NiBezRotKey));
    return true;
  }
  return false;
}
}   // namespace f4m_141c4ca10
