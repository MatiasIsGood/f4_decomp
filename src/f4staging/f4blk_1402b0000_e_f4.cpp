// src/f4staging/f4blk_1402b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402bec40
namespace f4m_1402bec40 {
class BSFixedString {
public:
  const char *data;
};
extern const char *DAT_1458d5010;
class BSCloningProcess;
struct NodeMethods;
class NiNode {
public:
  NodeMethods *methods;
  long refs;
  BSFixedString name;
  char sceneData[232];
  void *collision;
  unsigned __int64 flags;
  bool testFlag(unsigned bit) const {
    return static_cast<unsigned char>(flags >> bit) & 1;
  }
};
struct NodeMethods {
  void *typeChecks[6];
  NiNode *(*asFadeNode)(NiNode *);
  void *sceneMethods[51];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
class BSScrapArrayAllocator {
public:
  void *heap;
  NiNode **data;
  unsigned capacity;
};
extern void FUN_141b114b0(BSScrapArrayAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
struct CloneIterator {
  NiNode **pos;
  explicit CloneIterator(NiNode **p) : pos(p) {}
  NiNode *operator*() const { return *pos; }
  void operator++() { ++pos; }
  bool operator!=(const CloneIterator &other) const { return pos != other.pos; }
};
struct ChildClones : BSScrapArrayAllocator, BSTArrayBase {
  ChildClones() {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
  }
  ~ChildClones() {
    if (data) {
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  CloneIterator begin() const {
    NiNode **p = data;
    if (!size)
      p = 0;
    return CloneIterator(p);
  }
  CloneIterator end() const { return CloneIterator(!size ? 0 : data + size); }
};
struct BoneMap {
  char tree[16];
  void *root;
};
struct DismemberInput {
  char state[80];
  NiNode *hitBone;
};
extern bool FUN_1402ba4f0(void *, const BSFixedString &, void *);
extern NiNode *FUN_1402b20e0(NiNode *, BSCloningProcess &, bool);
namespace BSDismember {
class CloneBoneFunctor {
  BoneMap &rMap;
  const DismemberInput &rInput;
  BSCloningProcess &rProc;
  NiNode *pRoot, *pHitBone;
  bool bStopCloning, bFoundHavok;

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
struct ChildVisitor {
  CloneBoneFunctor &operation;
  bool &cloneNeeded;
  bool &parentNeedsClone;
  bool &collisionNeeded;
  ChildClones &out;
};
} // namespace BSDismember
extern void FUN_1402b8fa0(NiNode *, BSDismember::ChildVisitor &);
namespace BSDismember {
// src: PC_PDB_2019 0x1402bec40
NiNode *CloneBoneFunctor::DoClone(NiNode *apNode, bool abParentNeedsClone,
                                  bool abNeedCollision) {
  NiNode *result = 0;
  if (apNode && apNode->name.data != DAT_1458d5010) {
    ChildClones childCloneA;
    bool bcloneNeeded = false, bcollisionNeeded = false;
    if (abNeedCollision || apNode->name.data == rInput.hitBone->name.data)
      bcollisionNeeded = true;
    struct NoOpFunctor {
    } visitor;
    if (rMap.root && FUN_1402ba4f0(rMap.root, apNode->name, &visitor))
      bcloneNeeded = true;
    ChildVisitor collect = {*this, bcloneNeeded, abParentNeedsClone,
                            bcollisionNeeded, childCloneA};
    FUN_1402b8fa0(apNode, collect);
    if (childCloneA.size &&
        !(apNode->testFlag(14) && apNode->methods->asFadeNode(apNode))) {
      if (!bStopCloning)
        bcloneNeeded = true;
      for (auto child : childCloneA) {
        if (child->collision) {
          bFoundHavok = true;
          break;
        }
      }
      if (!bFoundHavok)
        bcloneNeeded = true;
    }
    if (apNode == pRoot)
      bStopCloning = true;
    if (bcloneNeeded || (abParentNeedsClone && childCloneA.size) ||
        childCloneA.size > 1) {
      result = FUN_1402b20e0(apNode, rProc, bcollisionNeeded);
      if (apNode->name.data == rInput.hitBone->name.data)
        pHitBone = result;
      for (auto child : childCloneA)
        result->methods->attachChild(result, child, true);
    } else if (childCloneA.size == 1)
      result = childCloneA.data[0];
  }
  return result;
}
} // namespace BSDismember
}   // namespace f4m_1402bec40
