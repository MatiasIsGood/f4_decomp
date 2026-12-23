// src/f4staging/f4blk_140630000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x140633270
namespace f4m_140633270 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
  uint32_t saved;
};

class HavokError : public hkReferencedObject {
public:
  HavokError();
  char fields[0x20];
};

class HavokStreambufFactory : public hkReferencedObject {
public:
  __forceinline HavokStreambufFactory() {}
  virtual ~HavokStreambufFactory();
};

class RagdollFurnitureModifier {
public:
  virtual ~RagdollFurnitureModifier();
  void *operator new(size_t, void *p) { return p; }
};

class BGSMaterialType {
public:
  static bool GetIsStairs(unsigned int auiMaterial);
};

class bhkWorld {
public:
  static void GarbageCollectHavokMemory();
};

namespace bhkUtilFunctions {
void SetCallbackIsStairs(bool (*apfFunction)(unsigned int));
}

void InitializeHavokSystem();

extern hkReferencedObject *DAT_145b03130;
extern hkReferencedObject *DAT_145b03138;
extern RagdollFurnitureModifier DAT_1459db6c0;
extern RagdollFurnitureModifier *DAT_1459d6df8;

namespace HavokSystem {
void Init();
}

// src: PC_PDB_2019 0x140633270
void HavokSystem::Init() {
  ScopedMemoryContext context(0x32);
  InitializeHavokSystem();
  HavokError *error = new HavokError;
  if (DAT_145b03130)
    DAT_145b03130->removeReference();
  DAT_145b03130 = error;
  HavokStreambufFactory *factory = new HavokStreambufFactory;
  if (DAT_145b03138)
    DAT_145b03138->removeReference();
  DAT_145b03138 = factory;
  bhkUtilFunctions::SetCallbackIsStairs(BGSMaterialType::GetIsStairs);
  if (!DAT_1459d6df8) {
    new (&DAT_1459db6c0) RagdollFurnitureModifier;
    DAT_1459d6df8 = &DAT_1459db6c0;
  }
  bhkWorld::GarbageCollectHavokMemory();
}
}   // namespace f4m_140633270

// @f4 0x140633bd0
namespace f4m_140633bd0 {
class ErrorReference {
public:
    virtual ~ErrorReference();
    uint32_t sizeAndRefCount;
    ErrorReference() : sizeAndRefCount(0xffff0001u) {}
};

struct SourceLocation;
struct IgnoredLocationList {
    SourceLocation* entries;
    int32_t size;
    uint32_t capacityAndFlags;
    IgnoredLocationList() : entries(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct DiagnosticMap {
    void* entries;
    uint32_t count;
    int32_t hashMask;
    DiagnosticMap() : entries(0), count(0), hashMask(-1) {}
};

struct MapAllocator;
extern MapAllocator DAT_14382a4d0;
extern void* DAT_1459db6a8;
void FUN_1416dca50(DiagnosticMap*, MapAllocator*, intptr_t id, uintptr_t disabled);
class HavokError;
void FUN_140635530(HavokError*, const char* filename, int line);

class HavokError : public ErrorReference {
public:
    virtual ~HavokError();
    HavokError();

private:
    IgnoredLocationList ignoredLocations;
    DiagnosticMap disabledIds;
    void Disable(int32_t id)
    {
        FUN_1416dca50(&disabledIds, &DAT_14382a4d0, id, 1);
    }
};

// src: HavokError RTTI, diagnostic IDs and source locations registered by the game.
HavokError::HavokError()
{
    if (DAT_1459db6a8) {
        Disable(0xa781b89f);
        Disable(0x490ad614);
    }
    Disable(0xad906071);
    Disable(0x2ff8c16f);
    Disable(0x71c72fe7);
    Disable(0x34bd3b6e);
    Disable(0xd891b23b);
    Disable(0x6173b782);
    Disable(0x7c81b452);
    Disable(0x3aa3eb74);
    Disable(0xf0dccfce);
    Disable(0xa83f81d5);
    Disable(0x5f87c60d);
    Disable(0x5f87c60e);
    Disable(0x5f87c60f);
    Disable(0x78d05102);

    FUN_140635530(this, "hkVisualDebugger.cpp", 38);
    FUN_140635530(this, "hkVisualDebugger.cpp", 86);
    FUN_140635530(this, "hkVisualDebugger.cpp", 93);
    FUN_140635530(this, "hkVisualDebugger.cpp", 106);
    FUN_140635530(this, "hkVisualDebugger.cpp", 110);
    FUN_140635530(this, "hkVisualDebugger.cpp", 115);
    FUN_140635530(this, "hkVisualDebugger.cpp", 126);
    FUN_140635530(this, "hkVisualDebugger.cpp", 133);
    FUN_140635530(this, "hkVisualDebugger.cpp", 191);
    FUN_140635530(this, "hkVisualDebugger.cpp", 246);
    FUN_140635530(this, "hkVisualDebugger.cpp", 277);
    FUN_140635530(this, "hkaSkeletonMapperUtils.cpp", 561);
}
}   // namespace f4m_140633bd0
