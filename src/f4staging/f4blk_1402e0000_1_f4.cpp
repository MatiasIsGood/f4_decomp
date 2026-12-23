// src/f4staging/f4blk_1402e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1402e12c0
namespace f4m_1402e12c0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    void __fastcall FUN_140154520(void* form, void* file);
    int32_t __fastcall FUN_1401316e0(void* file);
    void __fastcall FUN_1401600f0(void* modl, void* file);
    void __fastcall FUN_140154230(void* form, void* file);
    void __fastcall FUN_1401317f0(void* file, void* dst, uint32_t sz);
    void* __fastcall FUN_141b0ecc0(void* outBuf, uint32_t sz, uint32_t align);
    void __fastcall FUN_141b0ed40(void* buf);
    void __fastcall FUN_1401544d0(void* form, void* file);
    void __fastcall FUN_140051400(void* obj, void* file);
    bool __fastcall FUN_140131730(void* file);
    char __fastcall FUN_1401312a0(void* file);
}

struct _1402e12c0_Model {
    uint8_t pad00[0x30];
    uint64_t f30;
    float f38;
    uint32_t pad3C;
};

struct _1402e12c0_File {
    uint8_t pad00[0x2b8];
    uint32_t chunkSize;
};

struct _1402e12c0_TlsGuard {
    uint32_t saved;
    _1402e12c0_TlsGuard(uint32_t v) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~_1402e12c0_TlsGuard() { DAT_146a8c9c0 = saved; }
};

struct _1402e12c0_Buf {
    void* p;
    _1402e12c0_Buf(uint32_t sz) { FUN_141b0ecc0(this, sz, 8); }
    ~_1402e12c0_Buf() { FUN_141b0ed40(this); }
};

struct _1402e12c0_Form {
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void __fastcall Call158(void* f) {}
    virtual void v160() {}
    virtual void __fastcall Call168(void* f) {}
    virtual void v170() {}
    virtual void v178() {}
    virtual void v180() {}
    virtual void v188() {}
    virtual void v190() {}
    virtual void v198() {}
    virtual void v1a0() {}
    virtual void v1a8() {}
    virtual void v1b0() {}
    virtual void v1b8() {}
    virtual void v1c0() {}
    virtual void v1c8() {}
    virtual void v1d0() {}
    virtual void __fastcall Call1D8(void* edid) {}
    virtual void v1e0() {}
    virtual void v1e8() {}
    virtual void v1f0() {}
    virtual void v1f8() {}
    virtual void v200() {}
    virtual void v208() {}
    virtual void v210() {}
    virtual void v218() {}
    virtual void* __fastcall Call220() { return 0; }
    uint8_t pad08[96];
    _1402e12c0_Model modl;
    float dataA8;
    uint32_t padAC;
    uint64_t fB0;
    uint64_t fB8;
    uint32_t fC0;

    // src: reasoned name
    bool __fastcall Load(_1402e12c0_File* file);
};

bool __fastcall _1402e12c0_Form::Load(_1402e12c0_File* file) {
    if (FUN_1401312a0(file) != 'a') return false;
    FUN_140154520(this, file);
    for (int32_t tag = FUN_1401316e0(file); tag != 0; tag = FUN_140131730(file) ? FUN_1401316e0(file) : 0) {
        switch (tag) {
        case 0x44444f4d:
        case 0x44534f4d:
        case 0x4c444f4d:
        case 0x54444f4d:
            FUN_1401600f0(this ? &modl : 0, file);
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x43444f4d: {
            float v = 0.0f;
            FUN_1401317f0(file, &v, 4);
            _1402e12c0_Model* m = this ? &modl : 0;
            m->f38 = v;
            break;
        }
        case 0x44494445: {
            _1402e12c0_TlsGuard guard(0x62);
            _1402e12c0_Buf buf(file->chunkSize);
            void* p = buf.p;
            FUN_1401317f0(file, p, file->chunkSize);
            Call1D8(p);
            break;
        }
        case 0x444e424f:
            Call158(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            void* o = Call220();
            if (o) FUN_140051400(o, file);
            break;
        }
        case 0x4e525450:
            Call168(file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        case 0x53444f4d: {
            uint32_t v = 0;
            FUN_1401317f0(file, &v, 4);
            _1402e12c0_Model* m = this ? &modl : 0;
            m->f30 = v;
            break;
        }
        case 0x41544144:
            FUN_1401317f0(file, &dataA8, 4);
            break;
        case 0x4d414e44:
            FUN_1401317f0(file, &fC0, 4);
            break;
        case 0x4d414e4c: {
            uint32_t v = 0;
            FUN_1401317f0(file, &v, 4);
            fB8 = v;
            break;
        }
        case 0x4d414e53: {
            uint32_t v = 0;
            FUN_1401317f0(file, &v, 4);
            fB0 = v;
            break;
        }
        }
    }
    return true;
}
}   // namespace f4m_1402e12c0

// @f4 0x1402e17a0
namespace f4m_1402e17a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock* lock;
  QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

class BSMasterParticleSystem;
class BSValueNode;
class NiObject;
class BSParticleSystemManager;

struct EntryBase;
struct ReleaseQueue {
  unsigned __int64 lock;
  EntryBase* head;
  EntryBase** tail;
};
extern bool FUN_141b6e100(void* apEntry);
extern void FUN_14000e6f0(void* self, void* apEntry);
struct ModelDB {
  char resourceState[0x88700];
  struct {
    ReleaseQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(EntryBase* entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      FUN_14000e6f0(&Buckets[delay], entry);
    }
  } ReleaseQueueData;
};
extern ModelDB* DAT_1458cd0a0;
struct ModelHandleType {
  EntryBase* entry;
  ~ModelHandleType() {
    EntryBase* released = entry;
    if (released) {
      ModelDB* db = DAT_1458cd0a0;
      if (FUN_141b6e100(released))
        db->ReleaseQueueData.Push(released, 511);
    }
  }
};

struct ArgsType {
  int lod;
  unsigned loadLevel;
  unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1, createFadeNode : 1,
      loadTextures : 1;
  ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
           bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
      : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
        useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade), loadTextures(aTextures) {}
};

extern BSMasterParticleSystem* FUN_141cd6760(const BSParticleSystemManager* self, unsigned int auiIndex);
extern void FUN_141cae580(BSValueNode* self, NiObject* apObject);
extern int FUN_141c8de20(const char* apNameText, void* arResult, void* arArgs, unsigned int auiPriority);
extern void FUN_141cd6540(BSParticleSystemManager* self, void* aHandle, bool abAlwaysLoaded, unsigned int auiIndex,
                          unsigned int auiParticleCap, BSValueNode* apValueNode);
extern BSParticleSystemManager* DAT_14609a030;

class TESModel {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual const char* GetModel() const;
  char modelState[0x28];
};
class BGSModelMaterialSwap : public TESModel {
public:
  char swapState[0x10];
};
class TESBoundObject {
public:
  virtual ~TESBoundObject();
  char boundState[0x68 - 8];
};
class BGSSoundDescriptorForm;
class TESObjectLIGH;

struct ADDON_DATA {
  unsigned short usMasterParticleSystemCap;
  unsigned char ucFlags;
  unsigned char ucPad;
  bool Test(unsigned bit) const { return ((ucFlags >> bit) & 1) != 0; }
};

class BGSAddonNode : public TESBoundObject, public BGSModelMaterialSwap {
public:
  void AddMasterParticleSystemToManager(BSValueNode* apValueNode);

  unsigned int iIndex;
  BGSSoundDescriptorForm* pSound;
  TESObjectLIGH* pLight;
  ADDON_DATA Data;
  BSNonReentrantSpinLock MasterParticleLock;
};

// src: PC_PDB_2019 0x1402e17a0
void BGSAddonNode::AddMasterParticleSystemToManager(BSValueNode* apValueNode)
{
  QueueGuard guard(MasterParticleLock);
  BSMasterParticleSystem* pMPS = FUN_141cd6760(DAT_14609a030, iIndex);
  if (pMPS) {
    if (apValueNode)
      FUN_141cae580(apValueNode, reinterpret_cast<NiObject*>(pMPS));
  } else {
    ModelHandleType handle = {0};
    ArgsType args;
    FUN_141c8de20(GetModel(), &handle, &args, 1);
    FUN_141cd6540(DAT_14609a030, &handle, Data.Test(1), iIndex, Data.usMasterParticleSystemCap, apValueNode);
  }
}
}   // namespace f4m_1402e17a0
