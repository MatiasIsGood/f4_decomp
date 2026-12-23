// src/f4staging/f4blk_140730000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x140730ab0
namespace f4m_140730ab0 {
extern bool FUN_141b6e100(void *apEntry);
extern void FUN_1400f06c0(void *self, void *apEntry);

template<class T> class NiPointer;
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                FUN_1400f06c0(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* DAT_1458d0800;

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = DAT_1458d0800;
        TextureEntry* released = entry;
        if (FUN_141b6e100(released))
            db->releaseQueue.release(released);
    }
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (!newRefCount) DeleteThis();
    }
};

class NiTexture : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    explicit NiPointer(T *value) : m_pObject(value) { if (value) _InterlockedIncrement(&value->m_uiRefCount); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset() {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            old->DecRefCount();
        }
    }
};

class NiNode;
class NiAVObject : public NiRefObject {
public:
    char objectState[0x18];
    NiNode *parent;
    NiNode *GetParent() const { return parent; }
};
class BSGeometry : public NiAVObject {};
class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {
public:
    void RemoveChild(NiAVObject *child) {
        struct Dispatch {
            void *beforeRemove[0x3d];
            void (*RemoveChild)(NiNode *, NiAVObject *);
        };
        (*reinterpret_cast<Dispatch **>(this))->RemoveChild(this, child);
    }
};
class BSFadeNode : public NiNode {
public:
    char nodeState[0xd8];
    unsigned __int64 flags;
};
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    char effectState[0x28];
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
    virtual ~BSTempEffectGeometryDecal();
    class SkinnedDecalCSData *pCSData;
    TextureHandle hBaseTexture;
    NiPointer<BSGeometry> spDecalGeometry;
    NiPointer<BSTriShape> spGeometry;
    unsigned short *pOldIndex;
    NiPointer<NiNode> spParent, spDecalParent;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3b; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class MemoryManager;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern BSFadeNode *FUN_1427d2570(NiAVObject *apObject);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// src: PC_PDB_2019 0x140730ab0
BSTempEffectGeometryDecal::~BSTempEffectGeometryDecal()
{
    MemoryContext context;
    if (spDecalGeometry.m_pObject) {
        if (spDecalGeometry.m_pObject->parent) {
            spDecalGeometry.m_pObject->parent->RemoveChild(spDecalGeometry.m_pObject);
            NiNode *parentAfterDetach = spDecalGeometry.m_pObject->parent;
            NiPointer<BSFadeNode> fade(FUN_1427d2570(parentAfterDetach));
            if (fade.m_pObject)
                fade.m_pObject->flags &= ~(1ull << 30);
        }
        spDecalGeometry.reset();
    }
    unsigned short *indices = pOldIndex;
    if (indices) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), indices, false);
    }
    spGeometry.reset();
    spParent.reset();
}
}   // namespace f4m_140730ab0

// @f4 0x140730c90
namespace f4m_140730c90 {
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  void reset() {
    T *old = m_pObject;
    if (old) {
      m_pObject = 0;
      old->DecRefCount();
    }
  }
};

class NiAVObject : public NiRefObject {
public:
  char objectState[0x30];
};
class BSGeometrySegmentData {
public:
  char pad00[0x34];
  unsigned int uiCount;
};
class BSSkinInstance;
class BSGeometry : public NiRefObject {
public:
  virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58();
  virtual BSGeometrySegmentData *GetSegmentData() const;
  char pad10[0x140 - 0x10];
  NiPointer<BSSkinInstance> spSkinInstance;
  char pad148[0x160 - 0x148];
};
class BSTriShape : public BSGeometry {
public:
  unsigned int uiRequiredCount;
};
class NiNode : public NiAVObject {};

class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char pad08[0x1c];
  bool bInitialized;
  char pad25[0x0b];
};
class SkinnedDecalCSData;
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  virtual bool SkinningCS();
  SkinnedDecalCSData *pCSData;
  void *hBaseTexture;
  NiPointer<BSGeometry> spDecalGeometry;
  NiPointer<BSTriShape> spGeometry;
  unsigned short *pOldIndex;
  NiPointer<NiNode> spParent, spDecalParent;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3b; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x140730c90
bool BSTempEffectGeometryDecal::SkinningCS() {
  MemoryContext context;
  bool bResult = false;
  if (spParent.m_pObject && spGeometry.m_pObject &&
      spGeometry->spSkinInstance.m_pObject && spGeometry->GetSegmentData()) {
    BSGeometrySegmentData *pSegmentData = spGeometry->GetSegmentData();
    if (pSegmentData->uiCount <= spGeometry->uiRequiredCount) {
      if (!pCSData && spParent->GetRefCount() > 1) {
        if (spGeometry->GetRefCount() > 1)
          bResult = true;
      }
      bInitialized = true;
    } else {
      spParent.reset();
      spDecalGeometry.reset();
      spDecalParent.reset();
      spGeometry.reset();
    }
  }
  return bResult;
}
}   // namespace f4m_140730c90
