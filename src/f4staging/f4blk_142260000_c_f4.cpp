// src/f4staging/f4blk_142260000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14226c690
namespace f4m_14226c690 {
namespace Scaleform {
namespace GFx {
class Sprite;
class MovieImpl {
public:
  struct Methods {
    void *earlier[48];
    void *(*GetHeap)(MovieImpl *);
  } *methods;
  char movieData[56];
  void *heap;
};
struct RootNode {
  char state[16];
  MovieImpl *pMovie;
};
struct AvmSprite {
  struct Methods {
    void *base[27];
    void (*onFrame)(AvmSprite *, unsigned);
  } *methods;
};
struct AvmObject {
  struct Methods {
    void *base[2];
    AvmSprite *(*sprite)(AvmObject *);
  } *methods;
};
struct DisplayList {
  void MarkAllEntriesForRemoval(Sprite *, unsigned);
  void UnloadMarkedObjects(Sprite *);
};
extern void FUN_142206aa0(void *, void *, unsigned),
    FUN_1422085c0(void *, void *);
class TimelineSnapshot {
  void *first, *last;
  unsigned pageCount;
  void *freeList, *pageHeap;
  void *elements;
  size_t size, capacity;
  void *arrayHeap;
  struct Links {
    Links *prev, *next;
  } list;
  Sprite *pOwnerSprite;
  unsigned Direction;

public:
  TimelineSnapshot(Sprite *owner, void *heap, unsigned dir)
      : first(0), last(0), pageCount(50), freeList(0), pageHeap(heap),
        elements(0), size(0), capacity(0), arrayHeap(heap), pOwnerSprite(owner),
        Direction(dir) {
    list.next = list.prev = &list;
  }
  ~TimelineSnapshot();
  void MakeSnapshot(void *, unsigned, unsigned);
  void ExecuteSnapshot(Sprite *);
};
extern void FUN_142316a30(TimelineSnapshot *, void *, unsigned, unsigned),
    FUN_142316030(TimelineSnapshot *, Sprite *);
class Sprite {
public:
  virtual ~Sprite();
  char base[24];
  RootNode *root;
  unsigned objectData;
  int Depth;
  char displayState[58];
  unsigned short Flags;
  unsigned char miscFlags, AvmObjOffset;
  char children[106];
  DisplayList mDisplayList;
  char containerData[55];
  void *pDef;
  unsigned PlayStatePriv, CurrentFrame;
  bool IsFlagSet(unsigned bit) const { return (Flags >> bit) & 1; }
  unsigned frameCount() {
    struct Dispatch {
      void *prev[111];
      unsigned (*GetFrameCount)(Sprite *);
    };
    return (*reinterpret_cast<Dispatch **>(this))->GetFrameCount(this);
  }
  AvmSprite *avm() {
    AvmObject *v = reinterpret_cast<AvmObject *>(
        reinterpret_cast<char *>(this) + size_t(AvmObjOffset) * 4);
    return v->methods->sprite(v);
  }
  void ExecuteFrameTags(unsigned);
  virtual void GotoFrame(unsigned);
};
// src: PC_PDB_2019 0x14226c690
void Sprite::GotoFrame(unsigned targetFrameNumber) {
  if (!IsFlagSet(11) || (Flags & 0x1000) || Depth < -1)
    return;
  int bound = int(frameCount()) - 1;
  int f = int(targetFrameNumber) < bound ? int(targetFrameNumber) : bound;
  unsigned target = f < 0 ? 0 : f;
  if (target < CurrentFrame) {
    FUN_142206aa0(&mDisplayList, this, target ? target - 1 : 0);
    if (target >= 1) {
      TimelineSnapshot snapshot(
          this, root->pMovie->methods->GetHeap(root->pMovie), 1);
      FUN_142316a30(&snapshot, pDef, 0, target - 1);
      CurrentFrame = target;
      FUN_142316030(&snapshot, this);
    } else
      CurrentFrame = target;
    if (AvmObjOffset) {
      AvmSprite *v = avm();
      v->methods->onFrame(v, target);
    }
    ExecuteFrameTags(target);
    FUN_1422085c0(&mDisplayList, this);
  } else if (target > CurrentFrame) {
    if (target > 1 && target > CurrentFrame + 1) {
      TimelineSnapshot snapshot(this, root->pMovie->heap, 0);
      FUN_142316a30(&snapshot, pDef, CurrentFrame + 1, target - 1);
      if (AvmObjOffset)
        for (unsigned i = CurrentFrame + 1; i < target; i++) {
          AvmSprite *v = avm();
          v->methods->onFrame(v, i);
        }
      CurrentFrame = target;
      FUN_142316030(&snapshot, this);
    } else
      CurrentFrame = target;
    if (AvmObjOffset) {
      AvmSprite *v = avm();
      v->methods->onFrame(v, target);
    }
    ExecuteFrameTags(target);
  }
  PlayStatePriv = 1;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14226c690
