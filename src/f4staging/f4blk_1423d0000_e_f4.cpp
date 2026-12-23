// src/f4staging/f4blk_1423d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x1423def40
namespace f4m_1423def40 {
namespace Scaleform {
namespace Render {
struct Color {
  union {
    unsigned raw;
    struct {
      unsigned char b, g, r, a;
    } channels;
  };
  void SetRGB(unsigned rgb) {
    unsigned char alpha = channels.a;
    raw = rgb;
    channels.a = alpha;
  }
};
struct BevelParams {
  char filterBase[0x18];
  unsigned mode, passes;
  float blurX, blurY;
  float offsetX, offsetY, strength;
  Color shadow, highlight;
  float distance, angle;
  void SetAngleDistance(float radians, float twips) {
    angle = radians;
    distance = twips;
    struct Offset {
      float x, y;
    };
    Offset offset = {twips * cosf(radians), twips * sinf(radians)};
    offsetX = offset.x;
    offsetY = offset.y;
  }
};
} // namespace Render
namespace GFx {
class ASStringNode {
public:
  const char *pData;
  void *pManager;
  ASStringNode *pNext;
  unsigned RefCount;
  void ReleaseNode();
  void Release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASString {
public:
  ASStringNode *pNode;
  explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  template <size_t N> bool operator==(const char (&name)[N]) const {
    int i = 0;
    do {
      char c = pNode->pData[i++];
      if (c != name[i - 1])
        return false;
    } while (i != static_cast<int>(N));
    return true;
  }
  ~ASString() { pNode->Release(); }
  void operator=(const char *);
};
namespace AS3 {
struct StringManager {
  char stringManager[0x40];
  ASStringNode empty;
};
struct UI {
  struct Methods {
    void *destroy;
    void (*output)(UI *, int, const char *);
  } *methods;
};
struct VM {
  char state[0x10];
  struct Environment {
    char common[0x208];
    StringManager *strings;
  } *environment;
  void *runtime;
  UI *ui;
};
class Traits {
public:
  char typeData[0x80];
  VM *vm;
  void *Alloc() const;
};
namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits
class Value {
public:
  unsigned Flags;
  void *Bonus;
  void *first;
  void *second;
  Value() : Flags(0), Bonus(0) {}

private:
  void ReleaseWeakRef();
  void ReleaseInternal();

public:
  enum Kind { Primitive, LastPrimitive = 9 };
  Kind GetKind() const { return static_cast<Kind>(Flags & 31); }
  bool IsWeak() const { return static_cast<unsigned char>(Flags >> 9) & 1; }
  ~Value() {
    if (GetKind() > LastPrimitive) {
      if (IsWeak())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
};
extern void FUN_1420c6790(const void *);
template <class T> class SPtr {
  T *pObject;

public:
  void Pick(T *object) {
    if (object != pObject) {
      if (pObject) {
        if (reinterpret_cast<uintptr_t>(pObject) & 1)
          pObject =
              reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(pObject) - 1);
        else
          pObject->Release();
      }
      pObject = object;
    }
  }
};
namespace Instances {
namespace fl_filters {
class BitmapFilter {
public:
  struct Methods {
    void *objectMethods[20];
    Render::BevelParams *(*GetFilter)(const BitmapFilter *);
  } *methods;
  char objectState[24];
  unsigned RefCount;
  InstanceTraits::Traits *pTraits;
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      FUN_1420c6790(this);
    }
  }
  char filterState[24];
  Render::BevelParams *GetFilter() const { return methods->GetFilter(this); }
};
class BevelFilter : public BitmapFilter {
protected:
  BevelFilter(InstanceTraits::Traits &);

public:
  __forceinline void distanceGet(double &result) {
    result = GetFilter()->distance * 0.05f;
  }
  __forceinline void angleGet(double &result) {
    result = GetFilter()->angle * 180.0 / 3.141592653589793;
  }
  __forceinline void highlightColorGet(unsigned long &result) {
    result = GetFilter()->highlight.raw & 0x00ffffff;
  }
  __forceinline void highlightAlphaGet(double &result) {
    result = GetFilter()->highlight.channels.a / 255.0;
  }
  __forceinline void shadowColorGet(unsigned long &result) {
    result = GetFilter()->shadow.raw & 0x00ffffff;
  }
  __forceinline void shadowAlphaGet(double &result) {
    result = GetFilter()->shadow.channels.a / 255.0;
  }
  __forceinline void blurXGet(double &result) {
    result = GetFilter()->blurX * 0.05f;
  }
  __forceinline void blurYGet(double &result) {
    result = GetFilter()->blurY * 0.05f;
  }
  __forceinline void strengthGet(double &result) {
    result = GetFilter()->strength;
  }
  __forceinline void qualityGet(long &result) { result = GetFilter()->passes; }
  __forceinline void typeGet(ASString &result) {
    if (GetFilter()->mode & 32)
      result = "inner";
    else
      result = "outer";
  }
  __forceinline void knockoutGet(bool &result) {
    result = ((GetFilter()->mode >> 4) & 1) != 0;
  }
  __forceinline void distanceSet(const Value &, double value) {
    float oldAngle = GetFilter()->angle;
    GetFilter()->SetAngleDistance(oldAngle, static_cast<float>(value) * 20.f);
  }
  __forceinline void angleSet(const Value &, double value) {
    float oldDistance = GetFilter()->distance;
    GetFilter()->SetAngleDistance(static_cast<float>(static_cast<float>(value) *
                                                     3.141592653589793 / 180.0),
                                  oldDistance);
  }
  __forceinline void highlightColorSet(const Value &, unsigned long value) {
    GetFilter()->highlight.SetRGB(value);
  }
  __forceinline void highlightAlphaSet(const Value &, double value) {
    GetFilter()->highlight.channels.a =
        static_cast<unsigned char>(static_cast<unsigned>(value * 255.0));
  }
  __forceinline void shadowColorSet(const Value &, unsigned long value) {
    GetFilter()->shadow.SetRGB(value);
  }
  __forceinline void shadowAlphaSet(const Value &, double value) {
    GetFilter()->shadow.channels.a =
        static_cast<unsigned char>(static_cast<unsigned>(value * 255.0));
  }
  __forceinline void blurXSet(const Value &, double value) {
    GetFilter()->blurX = static_cast<float>(value) * 20.f;
  }
  __forceinline void blurYSet(const Value &, double value) {
    GetFilter()->blurY = static_cast<float>(value) * 20.f;
  }
  __forceinline void strengthSet(const Value &, double value) {
    GetFilter()->strength = static_cast<float>(value);
  }
  __forceinline void qualitySet(const Value &, long value) {
    GetFilter()->passes = static_cast<unsigned>(value) < 15 ? value : 15;
  }
  __forceinline void typeSet(const Value &, const ASString &value) {
    if (value == "inner")
      GetFilter()->mode |= 32;
    else if (value == "outer")
      GetFilter()->mode &= ~32u;
    else if (value == "full") {
      UI *ui = pTraits->vm->ui;
      ui->methods->output(ui, 2,
                          "The method instance::BevelFilter::typeSet() - full "
                          "is not implemented\n");
    }
  }
  __forceinline void knockoutSet(const Value &, bool value) {
    GetFilter()->mode |= value ? 16 : 0;
  }
  void clone(SPtr<BitmapFilter> &);
};
// src: PC_PDB_2019 0x1423def40
void BevelFilter::clone(SPtr<BitmapFilter> &result) {
  InstanceTraits::Traits &traits = *pTraits;
  BevelFilter *copy = new (traits.Alloc()) BevelFilter(traits);
  ASString type(&pTraits->vm->environment->strings->empty);
  double distance;
  distanceGet(distance);
  double angle;
  angleGet(angle);
  unsigned long highlightColor;
  highlightColorGet(highlightColor);
  double highlightAlpha;
  highlightAlphaGet(highlightAlpha);
  unsigned long shadowColor;
  shadowColorGet(shadowColor);
  double shadowAlpha;
  shadowAlphaGet(shadowAlpha);
  double blurX;
  blurXGet(blurX);
  double blurY;
  blurYGet(blurY);
  double strength;
  strengthGet(strength);
  long quality;
  qualityGet(quality);
  typeGet(type);
  bool knockout;
  knockoutGet(knockout);
  Value tempResult;
  copy->distanceSet(tempResult, distance);
  copy->angleSet(tempResult, angle);
  copy->highlightColorSet(tempResult, highlightColor);
  copy->highlightAlphaSet(tempResult, highlightAlpha);
  copy->shadowColorSet(tempResult, shadowColor);
  copy->shadowAlphaSet(tempResult, shadowAlpha);
  copy->blurXSet(tempResult, blurX);
  copy->blurYSet(tempResult, blurY);
  copy->strengthSet(tempResult, strength);
  copy->qualitySet(tempResult, quality);
  copy->typeSet(tempResult, type);
  copy->knockoutSet(tempResult, knockout);
  result.Pick(copy);
}
} // namespace fl_filters
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423def40
