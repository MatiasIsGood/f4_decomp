// src/f4staging/f4blk_1420a0000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420a6190
namespace f4m_1420a6190 {
namespace Scaleform { namespace Render {

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
class __declspec(align(16)) Matrix2x4
{
public:
    T M[2][4];
};

}

namespace GFx {

class DisplayObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& m) const;
};

class InteractiveObject : public DisplayObject
{
public:
    virtual Render::Rect<float> GetFocusRect() const;
};

// src: PC_PDB_2019 0x1420a6190
Render::Rect<float> InteractiveObject::GetFocusRect() const
{
    Render::Matrix2x4<float> m = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 } } };
    return GetBounds(m);
}

}}
}   // namespace f4m_1420a6190
