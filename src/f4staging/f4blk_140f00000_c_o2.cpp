// src/f4staging/f4blk_140f00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140f0c4b0
namespace f4m_140f0c4b0 {
struct VObject {
    virtual void Unk_00();
    virtual int Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char DAT_145ad2780[];
extern unsigned char DAT_145ad2790[];
extern unsigned char DAT_145ad2798[];
extern unsigned char DAT_145ad27a8[];
extern unsigned char DAT_145ad27b0[];
extern unsigned char DAT_145ad27c0[];
void FUN_140f1bed0();

void FUN_140f0c4b0(void)
{
    unsigned int value;
    __int64 count;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value3;
    __int64 count2;
    __int64 ptr3;
    int value4;
    __int64 cursor = *(__int64*)DAT_145ad2780;
    if (cursor != 0) {
        value = *(int*)DAT_145ad2790;
        if (value != 0) {
            count = value;
            do {
                ptr = *(__int64*)cursor;
                if (ptr != 0) {
                    ptr2 = ptr + 32;
                    value = (unsigned int)(int)_InterlockedExchangeAdd((long*)((char*)ptr2 + 8), (long)(int)(value | -1)) - 1;
                    if ((value & 1023) == 0) {
                        value = ((VObject*)ptr2)->Unk_01();
                    }
                }
                cursor = cursor + 16;
                count = count - 1;
            } while (count != 0);
        }
        *(int*)DAT_145ad2790 = 0;
    }
    unsigned int value2 = *(int*)DAT_145ad27a8;
    __int64 cursor2 = *(__int64*)DAT_145ad27b0;
    *(int*)DAT_145ad27a8 = *(__int64*)DAT_145ad2798 != 0 ? 0 : value2;
    if (cursor2 != 0) {
        value3 = *(int*)DAT_145ad27c0;
        if (value3 != 0) {
            count2 = value3;
            do {
                ptr3 = *(__int64*)cursor2;
                if (ptr3 != 0) {
                    value4 = _InterlockedDecrement((long*)((char*)ptr3 + 8));
                    if (value4 == 0) {
                        ((VObject2*)ptr3)->Unk_01();
                    }
                }
                cursor2 = cursor2 + 8;
                count2 = count2 - 1;
            } while (count2 != 0);
        }
        *(int*)DAT_145ad27c0 = 0;
    }
    FUN_140f1bed0();
}
}   // namespace f4m_140f0c4b0

// @f4 0x140f0cc10
namespace f4m_140f0cc10 {
class Actor;
class BSClothExtraData;
class hclBSWorld;
class bhkWorld {
public:
  char physicsState[0x148];
  hclBSWorld *spClothWorld;
};
class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class NiAVObject {
public:
  char sceneState[0x108];
  unsigned __int64 m_uFlags;
  bool Flag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
};
class BSLightingShaderProperty {
public:
  char propertyData[0x60];
  unsigned uiLastAccumTime;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  struct Iterator : BSTArrayIteratorBase {
    const T *ptr;
    Iterator(const T *p) : ptr(p) {}
    const T &operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const Iterator &other) const { return ptr != other.ptr; }
  };
  const T *First() const { return !size ? 0 : static_cast<const T *>(data); }
  const T *End() const {
    return !size ? 0 : static_cast<const T *>(data) + size;
  }
};
class AIProcess {
public:
  const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *
  GetClothExtraDataCache(const Actor &) const;
  BSLightingShaderProperty *GetLightingShaderProperty();
};
struct ActorState {
  struct Methods {
    void *movement[36];
    int (*DoGetSitSleepState)(const ActorState *);
  } *methods;
  unsigned movementFlags;
  unsigned LifeState() const { return (movementFlags >> 17) & 15; }
  bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
  bool DoGetMoveModeBits(unsigned short) const;
};
class Actor {
public:
  struct Methods {
    void *references[140];
    NiAVObject *(*Get3D)(const Actor *);
    void *fadeNode;
    bool (*Is3rdPersonVisible)(const Actor *);
    void *actorQueries[192 - 143];
    bool (*IsDead)(const Actor *, bool);
  } *methods;
  char referenceState[0xb8 - 8];
  TESObjectCELL *pParentCell;
  char bases[0x128 - 0xc0];
  ActorState state;
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  bool IsKnockedDown() const;
  bool IsKnockedOut() const;
};
class PlayerCharacter : public Actor {};
class VATSCommand {
public:
  long refCount;
  unsigned eAction;
};
extern void FUN_1402bfcd0(VATSCommand *);
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() : ptr(0) {}
  ~CommandPtr() { FUN_1402bfcd0(ptr); }
};
class VATS {
public:
  char vatsData[0x40];
  unsigned state;
  char commandState[0x90 - 0x44];
  Actor *target;
};
extern bool FUN_140fe2290(const VATS *, CommandPtr &);
class PlayerCamera;
extern bool FUN_14124e7f0(const PlayerCamera *, unsigned);
extern VATS *DAT_1458e2a30;
extern PlayerCamera *DAT_1458ceb28;
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_146721ba8, DAT_145ad27f0;
extern unsigned DAT_145ad27f4;
extern float DAT_143797b10, DAT_143797b28;
extern unsigned DAT_143797b40, DAT_143797b58;
extern SettingT<INISettingCollection> bAnimateClothOnSitSleep,
    bAnimateClothOnDown, bAnimateClothOnDead, bAnimateClothOnSwim,
    bSimulateClothDisable, fMaxFrameCounterDifferenceToConsiderVisibleS;
extern float FUN_140e2a1d0(const AIProcess *);
namespace BSClothUtils {
enum BSClothLODLevel { low, high };
}
class BSClothExtraData {
public:
  void SetWorld(hclBSWorld *);
  void SetTargetLODLevel(BSClothUtils::BSClothLODLevel);
  float GetTimingData() const;
};
class ProcessLists {
public:
  void UpdateClothLOD(Actor &, float, float, unsigned &, float &) throw();
};
// src: PC_PDB_2019 0x140f0cc10
void ProcessLists::UpdateClothLOD(Actor &arActor, float aActorDistSqrFromPlayer,
                                  float aInvThreadCount,
                                  unsigned &arClothInstanceCount,
                                  float &arCurrentClothTiming) throw() {
  AIProcess *process = arActor.pCurrentProcess;
  if (!process)
    return;
  const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *cache =
      process->GetClothExtraDataCache(arActor);
  if (!cache)
    return;
  NiAVObject *root = arActor.methods->Get3D(&arActor);
  bhkWorld *world =
      arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
  bool hasRoot = root != 0;
  bool visible;
  if (world && hasRoot &&
      (!root->Flag(39) || DAT_1458e2a30->target == &arActor ||
       FUN_14124e7f0(DAT_1458ceb28, 12)))
    visible = true;
  else {
    visible = false;
    if (hasRoot) {
      if (!(DAT_145ad27f4 & 1)) {
        DAT_145ad27f0 = fMaxFrameCounterDifferenceToConsiderVisibleS.uValue.f;
        DAT_145ad27f4 |= 1;
      }
      BSLightingShaderProperty *property = process->GetLightingShaderProperty();
      if (property && DAT_146721ba8 - property->uiLastAccumTime < DAT_145ad27f0)
        visible = true;
    }
  }
  if (&arActor == DAT_1459d6fd0 && visible) {
    CommandPtr spcommand;
    visible =
        DAT_145aa4388->methods->Is3rdPersonVisible(DAT_145aa4388) ||
        (DAT_1458e2a30->state == 1 && FUN_140fe2290(DAT_1458e2a30, spcommand) &&
         spcommand.ptr->eAction == 9);
  }
  bool nearPlayer = aActorDistSqrFromPlayer < DAT_143797b10;
  bool animate =
      (bAnimateClothOnSitSleep.uValue.b &&
       arActor.state.methods->DoGetSitSleepState(&arActor.state) != 0) ||
      (bAnimateClothOnDown.uValue.b &&
       (arActor.IsKnockedDown() || arActor.IsKnockedOut() ||
        arActor.state.LifeState() == 7 || FUN_140e2a1d0(process) > 0 ||
        arActor.state.LifeState() == 8)) ||
      (bAnimateClothOnDead.uValue.b &&
       arActor.methods->IsDead(&arActor, false)) ||
      (bAnimateClothOnSwim.uValue.b && arActor.state.IsSwimming()) ||
      bSimulateClothDisable.uValue.b;
  typedef BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::Iterator
      Iterator;
  Iterator it(cache->First());
  Iterator last(cache->End());
  for (; it != last; ++it) {
    BSClothExtraData *cloth = *it;
    if (!cloth)
      continue;
    enum Level { disabled, reduced, full };
    Level level = disabled;
    if (visible) {
      if (nearPlayer && !animate && arClothInstanceCount < DAT_143797b40 &&
          arCurrentClothTiming < DAT_143797b10 * 0.5f)
        level = full;
      else if (arClothInstanceCount < DAT_143797b58 &&
               arCurrentClothTiming < DAT_143797b28)
        level = reduced;
    }
    hclBSWorld *clothWorld = level && world ? world->spClothWorld : 0;
    cloth->SetWorld(clothWorld);
    if (clothWorld) {
      if (level == full)
        cloth->SetTargetLODLevel(BSClothUtils::high);
      else if (level == reduced)
        cloth->SetTargetLODLevel(BSClothUtils::low);
      arCurrentClothTiming += cloth->GetTimingData() * aInvThreadCount;
      ++arClothInstanceCount;
    }
  }
}
}   // namespace f4m_140f0cc10
