// src/f4staging/f4blk_142250000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225dee0
namespace f4m_14225dee0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
struct Object
{
    char pad00[64];
};
}
namespace fl_display
{
struct ImageRect
{
    int left;
    int top;
    int right;
    int bottom;
};

struct ImageBaseVTable
{
    char pad00[48];
    ImageRect* (*GetBounds)(void* image, ImageRect* bounds);
};

struct ImageBase
{
    ImageBaseVTable* vtable;
};

class BitmapData : public fl::Object
{
public:
    void* pImageResource;
    ImageBase* pImage;
    void* pDefImpl;
    unsigned int Width;
    unsigned int Height;
    bool Transparent;
    unsigned int ClearColor;
    void heightGet(long& result);
};
}
}
}
}
}

extern "C" void FUN_1429377c0(unsigned __int64 cookie);

// src: PC_PDB_2019 0x14225dee0
void Scaleform::GFx::AS3::Instances::fl_display::BitmapData::heightGet(long& result)
{
    ImageBase* image = pImage;
    if (image != nullptr)
    {
        ImageRect bounds;
        ImageRect* boundsPtr = image->vtable->GetBounds(image, &bounds);
        result = boundsPtr->bottom - boundsPtr->top;
    }
    else
    {
        result = static_cast<long>(Height);
    }
}
}   // namespace f4m_14225dee0

// @f4 0x14225dfe0
namespace f4m_14225dfe0 {
extern const double DAT_142d46b20;

namespace Scaleform
{
    namespace Render
    {
        struct Matrix2F
        {
            float M[2][4];
        };

        struct RectF
        {
            float Height() const { return y2 - y1; }

            float x1;   // 0x00
            float y1;   // 0x04
            float x2;   // 0x08
            float y2;   // 0x0C
        };
    }

    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void Slot01();
            virtual const Render::Matrix2F& GetMatrix() const;
            virtual void Slot03();
            virtual void Slot04();
            virtual void Slot05();
            virtual void Slot06();
            virtual void Slot07();
            virtual void Slot08();
            virtual void Slot09();
            virtual void Slot10();
            virtual void Slot11();
            virtual void Slot12();
            virtual void Slot13();
            virtual void Slot14();
            virtual void Slot15();
            virtual void Slot16();
            virtual void Slot17();
            virtual void Slot18();
            virtual void Slot19();
            virtual void Slot20();
            virtual void Slot21();
            virtual void Slot22();
            virtual void Slot23();
            virtual void Slot24();
            virtual void Slot25();
            virtual void Slot26();
            virtual void Slot27();
            virtual void Slot28();
            virtual void Slot29();
            virtual void Slot30();
            virtual void Slot31();
            virtual void Slot32();
            virtual void Slot33();
            virtual void Slot34();
            virtual void Slot35();
            virtual void Slot36();
            virtual void Slot37();
            virtual void Slot38();
            virtual void Slot39();
            virtual void Slot40();
            virtual void Slot41();
            virtual void Slot42();
            virtual void Slot43();
            virtual void Slot44();
            virtual void Slot45();
            virtual void Slot46();
            virtual void Slot47();
            virtual void Slot48();
            virtual void Slot49();
            virtual void Slot50();
            virtual void Slot51();
            virtual void Slot52();
            virtual void Slot53();
            virtual void Slot54();
            virtual void Slot55();
            virtual void Slot56();
            virtual void Slot57();
            virtual void Slot58();
            virtual void Slot59();
            virtual void Slot60();
            virtual Render::RectF GetBounds(const Render::Matrix2F& t) const;
        };

        namespace AS3
        {
            inline double TwipsToPixels(double v) { return v * DAT_142d46b20; }

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObjectContainer
                    {
                    public:
                        virtual ~DisplayObjectContainer();

                        void* unk08;    // 0x08
                        void* unk10;    // 0x10
                        void* unk18;    // 0x18
                        void* unk20;    // 0x20
                        void* unk28;    // 0x28
                        void* unk30;    // 0x30
                        void* unk38;    // 0x38
                        void* unk40;    // 0x40
                        void* unk48;    // 0x48
                        void* unk50;    // 0x50
                        void* unk58;    // 0x58
                        DisplayObjectBase* pDispObj;   // 0x60
                    };

                    class Stage : public DisplayObjectContainer
                    {
                    public:
                        void heightGet(double& result);
                    };

                    // Stage height in pixels: the display object's bounds in its own matrix.
                    // src: PC_PDB_2019 0x14225dfe0
                    void Stage::heightGet(double& result)
                    {
                        DisplayObjectBase* pobj = pDispObj;
                        Render::RectF rect = pobj->GetBounds(pobj->GetMatrix());
                        result = TwipsToPixels(rect.Height());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225dfe0
