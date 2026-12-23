// src/f4staging/f4blk_1400b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1400b71e0
namespace f4m_1400b71e0 {
struct RC { virtual ~RC(); long rc; };
struct Ptr { RC* p;
  void Reset() { RC* o = p; if (o) { p = 0; if (_InterlockedDecrement(&o->rc) == 0) delete o; } }
  ~Ptr() { RC* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraAnimGraphManager : BSExtraData { Ptr ptr; virtual ~ExtraAnimGraphManager(); };
// src: RTTI
ExtraAnimGraphManager::~ExtraAnimGraphManager() { ptr.Reset(); }
}   // namespace f4m_1400b71e0

// @f4 0x1400b72e0
namespace f4m_1400b72e0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The limbs cut off an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraDismemberedLimbs : public BSExtraData {
public:
    ExtraDismemberedLimbs();
    ~ExtraDismemberedLimbs();

    uint32_t limbs;
    bool processed;
    BSTArray data;
    void* weapon;
    int64_t formID;
};

// src: modding community (Buffout 4 PDB)
ExtraDismemberedLimbs::ExtraDismemberedLimbs() : BSExtraData(0x5c), limbs(0), processed(false), weapon(0), formID(-1)
{
}
}   // namespace f4m_1400b72e0

// @f4 0x1400b7350
namespace f4m_1400b7350 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    char extraData[16];
};

class LimbObject {
public:
    virtual ~LimbObject();
    long refCount;
};
struct LimbEntry {
    void* part;
    LimbObject* object;
    ~LimbEntry() {
        LimbObject* retained = object;
        if (retained && _InterlockedDecrement(&retained->refCount) == 0)
            delete retained;
    }
};
template<class T>
class LimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~LimbArray() {
        T* item = static_cast<T*>(data);
        if (item) {
            for (unsigned int count = size; count; --count, ++item)
                item->~T();
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct DismemberedLimb {
    struct Entries : BSTArrayHeapAllocator, BSTArrayBase {} entries;
    const char* name;
    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), memory, false);
    }
};
class ExtraDismemberedLimbs : public BSExtraData {
public:
    unsigned short sLimbs, AppliedTo3D;
    bool bEaten;
    LimbArray<DismemberedLimb*> DismemberedLimbs;
    void* pDeathObject;
    int eCauseofDeath, eLastHitLimb;
    virtual ~ExtraDismemberedLimbs();
};

extern void FUN_141b41e60(const char**);

// src: PC_PDB_2019 0x1400b7350
ExtraDismemberedLimbs::~ExtraDismemberedLimbs()
{
    for (unsigned int i = 0; i < DismemberedLimbs.size; ++i) {
        DismemberedLimb* limb = static_cast<DismemberedLimb**>(DismemberedLimbs.data)[i];
        if (limb) {
            FUN_141b41e60(&limb->name);
            LimbEntry* item = static_cast<LimbEntry*>(limb->entries.data);
            if (item) {
                const unsigned int size = limb->entries.size;
                for (unsigned int index = 0; index < size; ++index) {
                    item->~LimbEntry();
                    ++item;
                }
                limb->entries.Deallocate();
                limb->entries.size = 0;
            }
            FUN_141b10fc0(&limb->entries);
            FUN_141b11250(&limb->entries);
            DismemberedLimb::operator delete(limb);
        }
    }
}
}   // namespace f4m_1400b7350

// @f4 0x1400b7490
namespace f4m_1400b7490 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment,
                           bool abAlignmentRequired) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator *self) throw();
extern void FUN_141b10d00(BSTArrayBase *self) throw();

class BSFixedString;
extern void FUN_141b41ca0(BSFixedString *self) throw();
extern BSFixedString &FUN_141b41ed0(BSFixedString *self,
                                    const BSFixedString &aRhs) throw();

class BSFixedString {
public:
  const char *pString;
  BSFixedString() { FUN_141b41ca0(this); }
  BSFixedString &operator=(const BSFixedString &aRhs) {
    return FUN_141b41ed0(this, aRhs);
  }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  unsigned Add(const T &value) {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
    return index;
  }
};

class BGSObjectInstance;
extern bool FUN_1400cc0d0(const BSTArray<BGSObjectInstance> &arArray,
                          const BSTArray<BGSObjectInstance> &arOtherArray) throw();
extern void FUN_1400b1d00(BSTArray<BGSObjectInstance> *self,
                          bool abFreeMemory) throw();

struct DismemberedLimb {
  BSTArray<BGSObjectInstance> Objects;
  BSFixedString SeverRoot;
  float fOffset;
  unsigned char eLimb;
  bool bExploded;
  bool bHidden;
  bool bUnused;
  bool bApplied;

  DismemberedLimb()
      : fOffset(0), eLimb(0), bExploded(false), bHidden(false), bUnused(false),
        bApplied(false) {}

  static void *operator new(size_t bytes) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                         bytes, 0, false);
  }
};

class BipedAnim;
extern void FUN_1401c31a0(BipedAnim *self,
                          BSTArray<BGSObjectInstance> &arObjectArray) throw();

class TESObjectREFR {
public:
  struct Methods {
    void *baseMethods[162];
    BipedAnim **(*GetBiped)(TESObjectREFR *);
  } *methods;
  char formState[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
public:
  BipedAnim **GetBiped() throw() { return methods->GetBiped(this); }
};
class PlayerCharacter;
extern PlayerCharacter *DAT_145aa4388;

class BSExtraData {
public:
  virtual ~BSExtraData();
  char extraData[0x10];
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM {};
}

class ExtraDismemberedLimbs : public BSExtraData {
public:
  unsigned short sLimbs;
  unsigned short AppliedTo3D;
  bool bEaten;
  BSTArray<DismemberedLimb *> DismemberedLimbs;
  void *pDeathObject;
  int eCauseofDeath;
  int eLastHitLimb;

  void Dismember(TESObjectREFR *apRef, BGSBodyPartDefs::LIMB_ENUM aeLimb,
                 bool abExplodedLimb, const BSFixedString &arSeverRoot,
                 float afOffset);
};

// src: PC_PDB_2019 0x1400b7490
void ExtraDismemberedLimbs::Dismember(TESObjectREFR *apRef,
                                      BGSBodyPartDefs::LIMB_ENUM aeLimb,
                                      bool abExplodedLimb,
                                      const BSFixedString &arSeverRoot,
                                      float afOffset) {
  MemoryContextScope context(0x5e);
  if (!(sLimbs & (1 << aeLimb))) {
    sLimbs |= 1 << aeLimb;
    DismemberedLimb *plimb = new DismemberedLimb;
    unsigned index = DismemberedLimbs.Add(plimb);
    plimb->SeverRoot = arSeverRoot;
    plimb->eLimb = static_cast<unsigned char>(aeLimb);
    plimb->bExploded = abExplodedLimb;
    plimb->fOffset = afOffset;
    plimb->bHidden = false;
    if (abExplodedLimb) {
      plimb->bHidden = true;
    } else if (apRef) {
      Actor *pactor =
          apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
      if (pactor && apRef != reinterpret_cast<TESObjectREFR *>(DAT_145aa4388)) {
        FUN_1401c31a0(*pactor->GetBiped(), plimb->Objects);
        if (index) {
          for (int i = index - 1; i >= 0; --i) {
            DismemberedLimb *pother = DismemberedLimbs[i];
            if (!pother->bHidden) {
              if (FUN_1400cc0d0(pother->Objects, plimb->Objects)) {
                plimb->bHidden = true;
                FUN_1400b1d00(&plimb->Objects, true);
              }
              break;
            }
          }
        }
      }
    }
  }
}
}   // namespace f4m_1400b7490
