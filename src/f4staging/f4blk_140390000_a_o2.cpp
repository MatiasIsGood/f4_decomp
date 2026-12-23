// src/f4staging/f4blk_140390000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14039a000
namespace f4m_14039a000 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14039a000(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039a000

// @f4 0x14039a010
namespace f4m_14039a010 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESImageSpaceFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_14039a010

// @f4 0x14039a020
namespace f4m_14039a020 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14039a020(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039a020

// @f4 0x14039a030
namespace f4m_14039a030 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESImageSpaceFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3b);
}
}   // namespace f4m_14039a030

// @f4 0x14039a040
namespace f4m_14039a040 {
extern "C" {
extern void* DAT_1459d66f0;
extern void* DAT_1459d66f8;
extern void* DAT_1459d6708;
extern void* DAT_1467220e8;
extern unsigned char DAT_1467220f0;

void FUN_1427daa80(void* owner, void* value);
void FUN_1427daa70(void* owner, void* value);

void FUN_14039a040()
{
    DAT_1459d66f0 = nullptr;
    DAT_1459d66f8 = nullptr;
    DAT_1459d6708 = nullptr;
    FUN_1427daa80(DAT_1467220e8, nullptr);
    FUN_1427daa70(DAT_1467220e8, &DAT_1467220f0);
}
}
}   // namespace f4m_14039a040

// @f4 0x14039a210
namespace f4m_14039a210 {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;

  unsigned DecRefCount() {
    unsigned count = static_cast<unsigned>(_InterlockedDecrement(&refCount));
    if (count == 0)
      DeleteThis();
    return count;
  }
};
struct NiInterpolator : NiRefObject {};
struct NiFloatInterpolator : NiInterpolator {};
struct NiColorInterpolator : NiInterpolator {};

template <class T> struct InterpolatorRef {
  T *object;
  void release() {
    if (object)
      object->DecRefCount();
  }
};
struct TESImageSpaceModifier;
extern void FUN_140152030(TESImageSpaceModifier *);

struct FormHeader {
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESImageSpaceModifier {
  virtual ~TESImageSpaceModifier();
  virtual unsigned GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void CopyComponent(void *, void *);
  virtual void CopyComponent(void *);
  virtual void InitializeData();
  virtual void ClearData();
  FormHeader form;
  struct ModifierData {
    bool animatable;
    float duration;
    unsigned keySize[21][2];
    unsigned tintColorKeySize;
    unsigned blurKeySize;
    unsigned doubleKeySize;
    unsigned radialBlurStrengthKeySize;
    unsigned radialBlurRampupKeySize;
    unsigned radialBlurStartKeySize;
    bool useTargetForRadialBlur;
    float radialBlurCenter[2];
    unsigned depthOfFieldStrengthKeySize;
    unsigned depthOfFieldDistanceKeySize;
    unsigned depthOfFieldRangeKeySize;
    bool useTargetForDepthOfField;
    signed char depthOfFieldMode;
    unsigned radialBlurRampDownKeySize;
    unsigned radialBlurDownStartKeySize;
    unsigned fadeColorKeySize;
    unsigned motionBlurStrengthKeySize;
    unsigned depthOfFieldVignetteRadiusKeySize;
    unsigned depthOfFieldVignetteStrengthKeySize;
  } data;
  InterpolatorRef<NiFloatInterpolator> interpolator[42];
  InterpolatorRef<NiFloatInterpolator> blurInterpolator;
  InterpolatorRef<NiFloatInterpolator> doubleInterpolator;
  InterpolatorRef<NiColorInterpolator> tintColorInterpolator;
  InterpolatorRef<NiColorInterpolator> fadeColorInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurRampupInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurStartInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurRampDownInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurDownStartInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldDistanceInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldRangeInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteRadiusInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> motionBlurStrengthInterpolator;
  void *animationData;
};
struct MemoryManager {
  void FUN_141b0f450(unsigned *state);
  void FUN_141b0f2e0(void *memory, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
static inline void freeMemory(void *memory) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  DAT_1438cc980.FUN_141b0f2e0(memory, false);
}

extern void FUN_14039b2b0(TESImageSpaceModifier *);

// src: RTTI and the form's deleting destructor
TESImageSpaceModifier::~TESImageSpaceModifier() {
  FUN_14039b2b0(this);
  if (animationData) {
    freeMemory(animationData);
    animationData = 0;
  }
  motionBlurStrengthInterpolator.release();
  depthOfFieldVignetteStrengthInterpolator.release();
  depthOfFieldVignetteRadiusInterpolator.release();
  depthOfFieldRangeInterpolator.release();
  depthOfFieldDistanceInterpolator.release();
  depthOfFieldStrengthInterpolator.release();
  radialBlurDownStartInterpolator.release();
  radialBlurRampDownInterpolator.release();
  radialBlurStartInterpolator.release();
  radialBlurRampupInterpolator.release();
  radialBlurStrengthInterpolator.release();
  fadeColorInterpolator.release();
  tintColorInterpolator.release();
  doubleInterpolator.release();
  blurInterpolator.release();
  InterpolatorRef<NiFloatInterpolator> *end = interpolator + 42;
  for (int i = 41; i >= 0; --i)
    (--end)->release();
  FUN_140152030(this);
}
}   // namespace f4m_14039a210

// @f4 0x14039abc0
namespace f4m_14039abc0 {
// Reasoned: whether the limit (0x24) is active (0x20) and the value exceeds it.
struct FUN_14039abc0_Limit
{
    bool FUN_14039abc0(float value) const;

    uint8_t unk00[0x20];
    bool    active; // 0x20
    uint8_t unk21[3];
    float   limit;  // 0x24
};

bool FUN_14039abc0_Limit::FUN_14039abc0(float value) const
{
    return active ? value > limit : false;
}
}   // namespace f4m_14039abc0
