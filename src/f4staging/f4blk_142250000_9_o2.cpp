// src/f4staging/f4blk_142250000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142259410
namespace f4m_142259410 {
namespace Scaleform {
    template <class T>
    class Ptr {
    public:
        T* pObject;
    };

    namespace GFx {
        class DrawingContext {
        public:
            void MoveTo(float x, float y);
            void CurveTo(float cx, float cy, float ax, float ay);
        };

        class DisplayObjectBase {
        public:
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase {
        };

        namespace AS3 {
            class Value {
            public:
                unsigned long Flags;
                uint64_t Bonus;
                uint64_t ValueLo;
                uint64_t ValueHi;
            };

            namespace Instances {
                namespace fl {
                    class Object {
                    public:
                        uint64_t vtablePtr;
                        uint64_t refCountInfo;
                        uint64_t traitsPtr;
                        uint64_t dynamicAttrs;
                        uint64_t objectData4;
                        uint64_t objectData5;
                        uint64_t objectData6;
                        uint64_t objectData7;
                    };
                }

                namespace fl_display {
                    class Graphics : public fl::Object {
                    public:
                        void drawCircle(const Value& result, double x, double y, double radius);

                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };
                }
            }
        }
    }
}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

static inline float PixelsToTwips(float v) {
    return v * 20.0f;
}

// src: PC_PDB_2019 0x142259410
void Graphics::drawCircle(const Value&, double x, double y, double radius) {
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);
    float fr = static_cast<float>(radius);

    pDrawing.pObject->MoveTo(PixelsToTwips(fx) + PixelsToTwips(fr), PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy) + PixelsToTwips(fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy - fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy));

    pDispObj->InvalidateHitResult();
}
}   // namespace f4m_142259410

// @f4 0x1422596c0
namespace f4m_1422596c0 {
struct Graphics {
  char pad[64];
  void* pDrawing; // src: PDB 1.10.155
  void* pDispObj; // src: PDB 1.10.155
};

void FUN_142266e80(void* pDrawing, float x1, float y1);
void FUN_142266710(void* pDrawing, float x1, float y1, float x2, float y2);
void FUN_1421e71b0(void* pDispObj);

void FUN_1422596c0(Graphics* thisPtr, const void* result, double x, double y, double width, double height)
{
  const float tanPIover8 = 0.41421356f, sinPIover4 = 0.70710678f;
  const float twips = 20.0f;
  float fxradius = (float)width * 0.5f;
  float fx = (float)x;
  float fyradius = (float)height * 0.5f;
  float fy = (float)y;

  fx = fx + fxradius;
  fy = fy + fyradius;
  FUN_142266e80(thisPtr->pDrawing, fxradius * twips + fx * twips, fy * twips);
  FUN_142266710(thisPtr->pDrawing,
    fxradius * twips + fx * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  FUN_142266710(thisPtr->pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    fyradius * twips + fy * twips,
    fx * twips,
    fyradius * twips + fy * twips);
  FUN_142266710(thisPtr->pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    fyradius * twips + fy * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  FUN_142266710(thisPtr->pDrawing,
    (fx - fxradius) * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    (fx - fxradius) * twips,
    fy * twips);
  FUN_142266710(thisPtr->pDrawing,
    (fx - fxradius) * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  FUN_142266710(thisPtr->pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    (fy - fyradius) * twips,
    fx * twips,
    (fy - fyradius) * twips);
  FUN_142266710(thisPtr->pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    (fy - fyradius) * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  FUN_142266710(thisPtr->pDrawing,
    fx * twips + fxradius * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips + fxradius * twips,
    fy * twips);

  FUN_1421e71b0(thisPtr->pDispObj);
}
}   // namespace f4m_1422596c0

// @f4 0x1422599d0
namespace f4m_1422599d0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_vec { class Vector_object; }
namespace fl_display {

class Graphics
{
public:
    void drawGraphicsData(const Value& result, fl_vec::Vector_object*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Graphics::drawGraphicsData() is not implemented"
void Graphics::drawGraphicsData(const Value&, fl_vec::Vector_object*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Graphics::drawGraphicsData() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422599d0
