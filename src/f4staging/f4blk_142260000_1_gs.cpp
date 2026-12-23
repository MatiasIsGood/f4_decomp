// src/f4staging/f4blk_142260000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142261010
namespace f4m_142261010 {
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
class DrawableImage {
public:
  void PaletteMap(DrawableImage *, const Rect<long> &, const Point<long> &,
                  unsigned long **);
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
class CheckResult {
public:
  bool Result;
  CheckResult(const CheckResult &r) : Result(r.Result) {}
  operator bool() const { return Result; }
};
class Value {
public:
  char state[16];
  void *object;
  void *closure;
  CheckResult Convert2UInt32(unsigned long &) const;
};

class VM {
public:
  enum ErrorID {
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
namespace Impl {
class SparseArray {
public:
  const Value &At(unsigned __int64) const;
};
} // namespace Impl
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
namespace fl {
class Array : public Object {
public:
  Impl::SparseArray data;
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
namespace fl_display {
class BitmapData : public fl::Object {

  VM &GetVM() const { return *pTraits->pVM; }

public:
  Render::DrawableImage *getDrawableImageFromBitmapData(BitmapData *);
  void paletteMap(Value &, unsigned, const Value *const);
};

// src: PC_PDB_2019 0x142261010
void BitmapData::paletteMap(Value &result, unsigned argc,
                            const Value *const argv) {
  if (argc < 3)
    return;
  BitmapData *bitmap = static_cast<BitmapData *>(argv[0].object);
  fl_geom::Rectangle *rect = static_cast<fl_geom::Rectangle *>(argv[1].object);
  fl_geom::Point *point = static_cast<fl_geom::Point *>(argv[2].object);
  if (!bitmap) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!rect) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!point) {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::NullArgument, vm));
    return;
  }
  unsigned long table[4][256];
  unsigned long *channels[4];
  fl::Array *arrays[4];
  for (unsigned i = 0; i < 4; ++i) {
    if (i >= argc - 3) {
      channels[i] = 0;
      continue;
    }
    arrays[i] = static_cast<fl::Array *>(argv[i + 3].object);
    fl::Array *array = arrays[i];
    if (!array) {
      channels[i] = 0;
      continue;
    }
    channels[i] = table[i];
    for (unsigned j = 0; j < 256; ++j) {
      const Value &v = array->data.At(j);
      v.Convert2UInt32(channels[i][j]);
    }
  }
  Render::DrawableImage *dst = getDrawableImageFromBitmapData(this);
  Render::DrawableImage *src = getDrawableImageFromBitmapData(bitmap);
  if (dst && src) {
    Render::Point<long> dest(long(point->x), long(point->y));
    Render::Rect<long> bounds = {long(rect->x), long(rect->y),
                                 long(rect->x + rect->width),
                                 long(rect->y + rect->height)};
    dst->PaletteMap(src, bounds, dest, channels);
  } else {
    VM &vm = GetVM();
    vm.FUN_1420d83e0(VM::Error(VM::InvalidBitmap, vm));
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142261010
