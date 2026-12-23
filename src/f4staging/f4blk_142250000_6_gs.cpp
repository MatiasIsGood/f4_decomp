// src/f4staging/f4blk_142250000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142256ee0
namespace f4m_142256ee0 {
extern const char DAT_142edbad0[];
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
  T x, y;
  Point(T x, T y) : x(x), y(y) {}
};
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
};
class Filter {
public:
  char refState[16];
  int Type;
};
class DrawableImage {
public:
  void ApplyFilter(DrawableImage *, const Rect<long> &, const Point<long> &,
                   Filter *);
};
} // namespace Render
namespace GFx {
class ASStringManager;
class ASStringNode {
public:
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  ASConstString(ASStringNode *node) : pNode(node) {}
};
class ASString : public ASConstString {
public:
  ASString(ASStringNode *const &p) : ASConstString(p) { ++pNode->RefCount; }
  ASString(const ASString &rhs) : ASConstString(rhs.pNode) {
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *p = pNode;
    if (!--p->RefCount)
      p->ReleaseNode();
  }
};
namespace AS3 {
class Value;
class VM {
public:
  char vmState[32];
  struct UI {
    virtual ~UI();
    virtual void Output(int, const char *);
  } *pUI;
  enum ErrorID {
    UnsupportedTransparency = 2077,
    NullArgument = 2007,
    InvalidBitmap = 2015,
    InvalidArgument = 1508
  };
  class Error {
    int id;
    ASString Message;

  public:
    Error(ErrorID, VM &);
  };
  void FUN_1420d83e0(const Error &) throw();
};

struct Traits {
  char state[128];
  VM *pVM;
};
namespace Instances {
namespace fl {
class Object {
public:
  virtual ~Object();
  void *gcLinks[4];
  Traits *pTraits;
  void *DynAttrs;
  void *pUserDataHolder;
};
} // namespace fl
namespace fl_geom {
class Point : public fl::Object {
public:
  double x, y;
};
class Rectangle : public fl::Object {
public:
  double height, width, x, y;
};
} // namespace fl_geom
namespace fl_filters {
class BitmapFilter : public fl::Object {
public:
  Render::Filter *pFilter;
};
} // namespace fl_filters
namespace fl_display {
class BitmapData : public fl::Object {

  VM &GetVM() const { return *pTraits->pVM; }

public:
  Render::DrawableImage *getDrawableImageFromBitmapData(BitmapData *);

  void transparentGet(bool &);
  void applyFilter(const Value &, BitmapData *, fl_geom::Rectangle *,
                   fl_geom::Point *, fl_filters::BitmapFilter *);
};
// src: PC_PDB_2019 0x142256ee0
void BitmapData::applyFilter(const Value &, BitmapData *sourceBitmapData,
                             fl_geom::Rectangle *sourceRect,
                             fl_geom::Point *destPoint,
                             fl_filters::BitmapFilter *filter) {
  if (!sourceBitmapData) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!sourceRect) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!destPoint) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!filter) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::NullArgument, vm));
    return;
  }
  Render::DrawableImage *dst = getDrawableImageFromBitmapData(this);
  if (!dst) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::InvalidBitmap, vm));
    return;
  }
  Render::DrawableImage *src = getDrawableImageFromBitmapData(sourceBitmapData);
  Render::Rect<long> rect = {(long)sourceRect->x, (long)sourceRect->y,
                             (long)(sourceRect->x + sourceRect->width),
                             (long)(sourceRect->y + sourceRect->height)};
  Render::Point<long> pt((long)destPoint->x, (long)destPoint->y);
  Render::Filter *f = filter->pFilter;
  if (!f) {
    GetVM().pUI->Output(2, DAT_142edbad0);
    return;
  }
  {
    bool transparent;
    transparentGet(transparent);
    switch (f->Type) {
    case 0:
    case 8:
      break;
    case 1:
    case 2:
    case 3:
      if (!transparent) {
        VM &vm = GetVM();
        vm.FUN_1420d83e0(VM::Error(VM::UnsupportedTransparency, vm));
        return;
      }
      break;
    case 10: {
      bool sourceTransparent;
      sourceBitmapData->transparentGet(sourceTransparent);
      if (sourceTransparent != transparent) {
        VM &vm = GetVM();
        vm.FUN_1420d83e0(VM::Error(VM::UnsupportedTransparency, vm));
        return;
      }
      break;
    }
    default:
      GetVM().pUI->Output(2, DAT_142edbad0);
      return;
    }
    dst->ApplyFilter(src, rect, pt, f);
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142256ee0
