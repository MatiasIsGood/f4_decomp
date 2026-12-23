// src/f4staging/f4blk_142260000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14226d330
namespace f4m_14226d330 {
namespace Scaleform {
namespace Render {
template <class T> class Point { public: T x, y; };
template <class T> struct Rect { T x1, y1, x2, y2; bool Contains(const Point<T>& p) const { return p.x <= x2 && p.x >= x1 && p.y <= y2 && p.y >= y1; } };
typedef Rect<float> RectF;
__declspec(align(16)) struct Matrix2x4 { float M[2][4]; };
}
namespace GFx {
class DisplayObjectBase { public: virtual void b00(); };
class DrawingContext
{
public:
    bool DefPointTestLocal(const Render::Point<float>& pt, bool testShape, const DisplayObjectBase* pinst) const;
};

class DisplayObjContainer : public DisplayObjectBase
{
public:
    virtual void v00_unused();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual bool IsHitTestAvailable() const;   // 0x1d8
    virtual void v60();
    virtual Render::RectF GetBounds(const Render::Matrix2x4& m) const;   // 0x1e8
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;

    char pad08[0x6a - 8];
    unsigned char flags6a;      // 0x6a
    char pad6b[0xb8 - 0x6b];
    uint32_t flagsB8;           // 0xb8
    bool FlagB() const { return (flagsB8 >> 11) & 1; }
    char padBC[0x120 - 0xc0];
    DrawingContext* pDrawingAPI;    // 0x120
};

class Sprite : public DisplayObjContainer
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
};

// src: PC_PDB_2019 0x14226d330
bool Sprite::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (FlagB())
        return false;
    if (!(flags6a & 1))
    {
        Render::Matrix2x4 m = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 } } };
        if (!GetBounds(m).Contains(pt))
            return false;
    }
    if (hitTestMask & 2)
    {
        if (!IsHitTestAvailable())
            return false;
    }
    if (DisplayObjContainer::PointTestLocal(pt, hitTestMask))
        return true;
    if (pDrawingAPI && pDrawingAPI->DefPointTestLocal(pt, (hitTestMask & 1) != 0, this))
        return true;
    return false;
}
}
}
}   // namespace f4m_14226d330
