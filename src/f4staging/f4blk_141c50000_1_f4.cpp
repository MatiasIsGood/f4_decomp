// src/f4staging/f4blk_141c50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141c51040
namespace f4m_141c51040 {
class MemoryManager;
MemoryManager& GetMemoryManager();

class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* p, bool aligned);
protected:
    static void UpdateInitState(char* manager, uint32_t* state);
    friend MemoryManager& GetMemoryManager();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiMemObject
{
public:
    static void* operator new[](size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete[](void* p) { GetMemoryManager().Deallocate(p, false); }
};

class NiAnimationKey : public NiMemObject
{
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;  // +0x0
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;  // +0x4
protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

class NiStepFloatKey : public NiFloatKey
{
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// src: PC_PDB_2019 0x141c51040
bool NiStepFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    unsigned int uiInsertAt = 0;
    NiStepFloatKey* pkOldKeys = (NiStepFloatKey*)pkKeys;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepFloatKey)))
    {
        NiStepFloatKey* pkNewKeys = new NiStepFloatKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiStepFloatKey);
        memcpy_s(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiStepFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            unsigned int uiSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepFloatKey);
            memcpy_s(&pkNewKeys[uiInsertAt + 1], uiSize, &pkOldKeys[uiInsertAt], uiSize);
        }

        float fValue = GenInterpDefault(fTime, pkOldKeys, STEPKEY, uiNumKeys, sizeof(NiStepFloatKey));
        NiStepFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = fValue;
        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace f4m_141c51040

// @f4 0x141c51450
namespace f4m_141c51450 {
// src: PC_PDB_2019 0x141c51450
//
// Streams a step-position key array: the keys are carved out of the engine heap with their count
// stored in front of them, each key starts at a time of -1 and then reads its fields from the stream.

typedef unsigned int UInt;
typedef unsigned __int64 UPInt;

// The engine heap the key arrays are carved from, and the state its initialisation is in.
extern "C" char DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
protected:
	static void UpdateInitState(char* pBuffer, unsigned int* puiFence);

public:
	void* Allocate(UPInt size, unsigned int align, bool zeroed);

	// Carves a block for a key array out of the engine heap.
	static void* AllocateKeyArray(UPInt size)
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
	}
};

class NiStream;

class NiAnimationKey
{
public:
	NiAnimationKey() : m_fTime(-1.0f) { }
	~NiAnimationKey();

	static void* operator new[](size_t size)
	{
		return MemoryManager::AllocateKeyArray(size);
	}

	static void operator delete[](void* pMem)
	{
	}

	float m_fTime;	// 0x00
};

class NiPosKey : public NiAnimationKey
{
protected:
	void LoadBinary(NiStream& stream);

	NiPoint3 m_Pos;	// 0x04
};

class NiStepPosKey : public NiPosKey
{
protected:
	static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiStepPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
	NiStepPosKey* pkStepPosKeys = new NiStepPosKey[uiNumKeys];
	for (unsigned int ui = 0; ui < uiNumKeys; ++ui)
		pkStepPosKeys[ui].LoadBinary(stream);
	return pkStepPosKeys;
}
}   // namespace f4m_141c51450

// @f4 0x141c515d0
namespace f4m_141c515d0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mm, uint32_t* flag);
}

struct Elem_141c515d0 {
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

    Elem_141c515d0() : value(0xbf800000U) {}
    ~Elem_141c515d0() {}
};

// Allocates an array of 16-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c515d0* AllocFloatElemArray_141c515d0(uint32_t count)
{
    return new Elem_141c515d0[count];
}
}   // namespace f4m_141c515d0

// @f4 0x141c516d0
namespace f4m_141c516d0 {
// src: PC_PDB_2019 0x141c516d0
// NiStepPosKey::Insert: inserts a step position key at fTime, growing the key array by one and filling the new key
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
class NiStepPosKey : public NiPosKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiStepPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiStepPosKey* pkOldKeys = (NiStepPosKey*)pkKeys;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepPosKey)))
    {
        NiStepPosKey* pkNewKeys = new NiStepPosKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiStepPosKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiStepPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, pkOldKeys, STEPKEY, uiNumKeys, sizeof(NiStepPosKey));

        NiStepPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetPos(kPt);

        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace f4m_141c516d0

// @f4 0x141c51d30
namespace f4m_141c51d30 {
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

Entry_141c51d30* FUN_141c51d30(uint32_t count) throw()
{
    return new Entry_141c51d30[count];
}
}   // namespace f4m_141c51d30

// @f4 0x141c51e60
namespace f4m_141c51e60 {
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
class NiStepRotKey : public NiRotKey {

protected:
  static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned &uiNumKeys);
};
// src: PC_PDB_2019 0x141c51e60
bool NiStepRotKey::Insert(float fTime, NiAnimationKey *&pkKeys,
                          unsigned &uiNumKeys) {
  NiStepRotKey *keys = static_cast<NiStepRotKey *>(pkKeys);
  unsigned uiInsertAt;
  if (FUN_141c2c610(fTime, keys, uiNumKeys, uiInsertAt, sizeof(NiStepRotKey))) {
    NiStepRotKey *newKeys = new NiStepRotKey[uiNumKeys + 1];
    memcpy_s(newKeys, (uiNumKeys + 1) * unsigned(sizeof(NiStepRotKey)), keys,
             uiInsertAt * sizeof(NiStepRotKey));
    if (uiNumKeys > uiInsertAt) {
      unsigned tailSize =
          (uiNumKeys - uiInsertAt) * unsigned(sizeof(NiStepRotKey));
      memcpy_s(newKeys + (uiInsertAt + 1), tailSize, keys + uiInsertAt,
               tailSize);
    }
    NiQuaternion kQ =
        FUN_141c2e340(fTime, keys, 5, uiNumKeys, sizeof(NiStepRotKey));
    auto &key = newKeys[uiInsertAt];
    key.m_fTime = fTime;
    key.m_kQuat = kQ;
    ++uiNumKeys;
    delete[] keys;
    pkKeys = newKeys;
    FUN_141c2de90(newKeys, uiNumKeys, sizeof(NiStepRotKey));
    return true;
  }
  return false;
}
}   // namespace f4m_141c51e60
