// src/f4staging/f4blk_140a00000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x140a06c00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a06c00 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManaged() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManaged()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform
typedef Scaleform::GFx::Value FlashValue;

extern FlashValue *FUN_1420f0dc0(FlashValue *apParent, const FlashValue &arResult, const char *apName);

class BSFixedStringCS {
public:
  void *pData;
  BSFixedStringCS(const char *);
  BSFixedStringCS &operator=(const BSFixedStringCS &);
  ~BSFixedStringCS();
};

class BSGFxObject {
public:
  FlashValue value;
  char functionHandler[24];
  const char *GetMemberString(const char *) const;
  unsigned int GetMemberUInt(const char *) const;
  float GetMemberFloat(const char *) const;
};

struct ValueTemp : FlashValue {
  ValueTemp() {}
};

class ScaleformHeap {
public:
  virtual void reserved0() = 0; virtual void reserved1() = 0; virtual void reserved2() = 0;
  virtual void reserved3() = 0; virtual void reserved4() = 0; virtual void reserved5() = 0;
  virtual void reserved6() = 0; virtual void reserved7() = 0; virtual void reserved8() = 0;
  virtual void reserved9() = 0; virtual void reserved10() = 0; virtual void reserved11() = 0;
  virtual void Free(void *) = 0;
};
extern ScaleformHeap *DAT_146577eb0;
static inline void HeapFree(void *p) throw() { DAT_146577eb0->Free(p); }

struct StringNodeRef {
  unsigned __int64 node;
  ~StringNodeRef() throw() {
    void *object = reinterpret_cast<void *>(node & ~3ull);
    if (_InterlockedDecrement(reinterpret_cast<long *>(static_cast<char *>(object) + 8)) == 0)
      HeapFree(object);
  }
};
struct DisplayObjectMember {
  StringNodeRef name;
  FlashValue value;
};

struct __declspec(align(16)) DisplayInfo {
  double X, Y, Rotation, XScale, YScale, Alpha;
  char otherState[0xd4 - 0x30];
  unsigned short VarsSet;
  bool Visible;
  void SetX(double aX) { X = aX; VarsSet |= 1; }
  void SetY(double aY) { Y = aY; VarsSet |= 2; }
  void SetAlpha(double aAlpha) { Alpha = aAlpha; VarsSet |= 0x20; }
  void SetVisible(bool abVisible) { Visible = abVisible; VarsSet |= 0x40; }
};

class BSGFxDisplayObject : public BSGFxObject {
public:
  BSGFxDisplayObject *pParentDisplayObject;
  unsigned __int64 InitialState;
  struct DisplayObjectInit {
    DisplayInfo InitDisplayInfo;
    BSFixedStringCS symbolName, instanceName;
    int depth;
    DisplayObjectMember *data;
    size_t size, capacity;
    DisplayObjectInit();
    __forceinline ~DisplayObjectInit() throw() {
      DisplayObjectMember *member = data + size - 1;
      for (size_t i = size; i; --i, --member)
        member->~DisplayObjectMember();
      if (data)
        HeapFree(data);
    }
  };
  virtual ~BSGFxDisplayObject();
};

class BSGFxDisplayObjectScopedUpdate {
public:
  __declspec(align(16)) char displayInfo[464];
  BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &);
  ~BSGFxDisplayObjectScopedUpdate();
  void ScaleToHeight(float);
};

struct ApplyColorUpdateEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};

extern const void *DAT_142c496c8[];
extern const void *DAT_142c4a948[];
struct HeapFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

struct HeapArrayBase : BSTArrayHeapAllocator, BSTArrayBase {};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  char ShaderFX[56];
  struct Targets : HeapArrayBase {
    void AddTarget(BSGFxShaderFXTarget *target) {
      HeapFunctor allocator = {DAT_142c4a948, this};
      unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator), capacity, sizeof(target));
      allocator.vtable = DAT_142c496c8;
      new (static_cast<BSGFxShaderFXTarget **>(data) + index) BSGFxShaderFXTarget *(target);
    }
  } targets;
  unsigned colors[2];
  BSGFxShaderFXTarget(const FlashValue &);
  BSGFxShaderFXTarget(BSGFxDisplayObject &, const DisplayObjectInit &);
  static void *operator new(size_t aSize) throw() {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
};

struct HUDModeInitParams;
namespace nsHUDModes {
const HUDModeInitParams &QActiveEffectsWidgetModesA();
}

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  char timerAndModes[56];
  float fFadePerSecond;
  char fadeState[12];
  HUDComponentBase(const FlashValue &, const char *, const HUDModeInitParams &);
};

class BSTValueEventSink_PlayerActiveEffectIconsEvent {
public:
  char state[0x40];
  BSTValueEventSink_PlayerActiveEffectIconsEvent();
};

struct ClipArray : HeapArrayBase {
  BSGFxShaderFXTarget **ptrs() { return static_cast<BSGFxShaderFXTarget **>(data); }
  void push_back(BSGFxShaderFXTarget *apClip) {
    HeapFunctor allocator = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator), capacity, sizeof(apClip));
    allocator.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF)
      new (ptrs() + index) BSGFxShaderFXTarget *(apClip);
  }
  BSGFxShaderFXTarget *back() { return ptrs()[size - 1]; }
};

class HUDActiveEffectsDisplay : public HUDComponentBase {
public:
  BSTValueEventSink_PlayerActiveEffectIconsEvent CurrentActiveEffectIcons;
  BSGFxShaderFXTarget ClipHolderInternal_mc;
  ClipArray ActiveEffectClipsA;
  const BSFixedStringCS ClipFlashClass;
  const unsigned int MaxNumClips;
  const float ClipHeight;
  const float ClipSpacer;
  bool bInPowerArmorMode;
  HUDActiveEffectsDisplay(const FlashValue &, const char *);
  virtual ~HUDActiveEffectsDisplay();
};

// src: PC_PDB_2019 0x140a06c00
HUDActiveEffectsDisplay::HUDActiveEffectsDisplay(const FlashValue &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QActiveEffectsWidgetModesA()),
      ClipHolderInternal_mc(*FUN_1420f0dc0(&value, ValueTemp(), "ClipHolderInternal")),
      ClipFlashClass(GetMemberString("CLIP_FLASH_CLASS")),
      MaxNumClips(GetMemberUInt("MAX_NUM_CLIPS")),
      ClipHeight(GetMemberFloat("CLIP_HEIGHT")),
      ClipSpacer(GetMemberFloat("CLIP_SPACER")),
      bInPowerArmorMode(false) {
  BSGFxDisplayObject::DisplayObjectInit SubObjectsInit;
  SubObjectsInit.symbolName = ClipFlashClass;
  SubObjectsInit.InitDisplayInfo.SetAlpha(100.0);
  SubObjectsInit.InitDisplayInfo.SetVisible(false);
  SubObjectsInit.InitDisplayInfo.SetX(0.0);
  SubObjectsInit.InitDisplayInfo.SetY(0.0);
  float y = 0.0f;
  for (unsigned int i = 0; i < MaxNumClips; ++i) {
    y -= ClipHeight;
    SubObjectsInit.InitDisplayInfo.SetX(y);
    ActiveEffectClipsA.push_back(new BSGFxShaderFXTarget(ClipHolderInternal_mc, SubObjectsInit));
    BSGFxShaderFXTarget *pClip = ActiveEffectClipsA.back();
    BSGFxDisplayObjectScopedUpdate(*pClip).ScaleToHeight(ClipHeight);
    targets.AddTarget(pClip);
    y -= ClipSpacer;
  }
}
}   // namespace f4m_140a06c00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
