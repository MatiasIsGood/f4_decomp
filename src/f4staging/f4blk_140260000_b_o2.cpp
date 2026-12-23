// src/f4staging/f4blk_140260000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14026b040
namespace f4m_14026b040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14026b040(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026b040

// @f4 0x14026b0c0
namespace f4m_14026b0c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14026b0c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14026b0c0

// @f4 0x14026b0e0
namespace f4m_14026b0e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14026b0e0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14026b0e0

// @f4 0x14026b180
namespace f4m_14026b180 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14026b180(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026b180

// @f4 0x14026b1d0
namespace f4m_14026b1d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14026b1d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026b1d0

// @f4 0x14026b780
namespace f4m_14026b780 {
struct FlexSolver;
struct FlexContainer;
extern "C" void flexFree(void *);
extern "C" void flexExtDestroyContainer(FlexContainer *);
extern "C" void flexDestroySolver(FlexSolver *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);
extern void FUN_141b10fc0(BSTArrayBase *);

struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  void destroy() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
struct FlexStorage {
  void *data;
  unsigned capacity;
  void FUN_14026ae90();
};
struct FlexArray : FlexStorage, BSTArrayBase {
  void destroy() {
    if (data) {
      FUN_14026ae90();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct RefObject {
  virtual ~RefObject();
  virtual void DeleteThis();
  long references;
  unsigned release() {
    unsigned remaining = _InterlockedDecrement(&references);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
struct GeometryCache {
  char storage[0x1b8];
  void FUN_1402553c0();
};
struct ParticleState {
  char state[0x50];
  void FUN_14026f4f0();
};
struct FlexSimulation {
  ~FlexSimulation();
  FlexSolver *solver;
  FlexContainer *container;
  char solverSettings[0x188];
  HeapArray particles, instances, assets;
  FlexArray rigidOffsets, rigidIndices, rigidCoefficients, rigidPositions,
      rigidNormals, rotations, translations;
  HeapArray shapes, shapeIndices, shapeMaterials, shapeFlags;
  unsigned long long shapeState;
  HeapArray constraints;
  FlexArray constraintsBuffer;
  ParticleState particleState;
  RefObject *scene;
  char simulationState[0x208];
  GeometryCache collisionGeometry;
  void *lowerBound, *upperBound;
};
// src: paired solver and container construction and release
FlexSimulation::~FlexSimulation() {
  flexFree(lowerBound);
  flexFree(upperBound);
  if (container) {
    flexExtDestroyContainer(container);
    container = 0;
  }
  if (solver) {
    flexDestroySolver(solver);
    solver = 0;
  }
  collisionGeometry.FUN_1402553c0();
  RefObject *object = scene;
  if (object)
    object->release();
  particleState.FUN_14026f4f0();
  constraintsBuffer.destroy();
  constraints.destroy();
  shapeFlags.destroy();
  shapeMaterials.destroy();
  shapeIndices.destroy();
  shapes.destroy();
  translations.destroy();
  rotations.destroy();
  rigidNormals.destroy();
  rigidPositions.destroy();
  rigidCoefficients.destroy();
  rigidIndices.destroy();
  rigidOffsets.destroy();
  assets.destroy();
  instances.destroy();
  particles.destroy();
}
}   // namespace f4m_14026b780

// @f4 0x14026baf0
namespace f4m_14026baf0 {
// FUN_14026baf0: passes the call on to the object held at +0x370.
// src: reasoned (name unknown)
struct Inner_14026baf0 {
    uint64_t unk00;  // 00

    void FUN_140266330();
};

struct Object_14026baf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    Inner_14026baf0* inner;  // 370

    void FUN_14026baf0();
};

void Object_14026baf0::FUN_14026baf0()
{
    inner->FUN_140266330();
}
}   // namespace f4m_14026baf0
