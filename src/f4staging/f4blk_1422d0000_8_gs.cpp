// src/f4staging/f4blk_1422d0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1422d81d0
namespace f4m_1422d81d0 {
namespace Scaleform {
namespace Render {

template <typename T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Rect : public RectData<T> {
};

class Filter;

class TreeNode {
public:
    class NodeData {
    public:
        static void expandByFilterBounds(const Filter* filter, Rect<float>* bounds);
    };
};

class DrawableImage {
public:
    static void CalcFilterRect(Rect<float>* result, const Rect<long>& sourceRect, Filter* filter);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422d81d0
void Scaleform::Render::DrawableImage::CalcFilterRect(Rect<float>* result, const Rect<long>& sourceRect, Filter* filter) {
    Rect<float> bounds;
    struct Float3 { float a, b, c; };
    Float3 f = { static_cast<float>(sourceRect.x1), static_cast<float>(sourceRect.y1), static_cast<float>(sourceRect.x2) };
    bounds.x1 = f.a; bounds.y1 = f.b; bounds.x2 = f.c;
    bounds.y2 = static_cast<float>(sourceRect.y2);
    TreeNode::NodeData::expandByFilterBounds(filter, &bounds);
    if (result) {
        *result = bounds;
    }
}
}   // namespace f4m_1422d81d0

// @f4 0x1422d8330
namespace f4m_1422d8330 {
namespace Scaleform {
namespace Render {
class DICommand;
class DICommandQueue;
class DrawableImage;
}
}
void FUN_1422d8330(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace Scaleform {
namespace Render {
class DICommand {
public:
    bool ExecuteSWOnAddCommand(Scaleform::Render::DrawableImage *) const;
};
class DICommandQueue {
public:
    void ExecuteCommandsAndWait();
};
}
}

extern uint8_t DAT_142ee6ad0;
extern uint64_t DAT_1438cc190;
bool FUN_1422d1370(uint8_t *, uint8_t *);
uint64_t FUN_1422d3f30(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void FUN_1422d8330(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int64_t v1;
    bool v2;
    uint8_t *this_00;
    uint64_t v3;
    __m128 buf_88[2];
    struct { uint8_t **f0; int64_t *f1; int64_t *f2; uint8_t rest[56]; } m_s68;
    uint64_t s18;

    s18 = DAT_1438cc190 ^ (uint64_t)buf_88;
    this_00 = (uint8_t *) FUN_1422d3f30((uint8_t *)&m_s68.f0,self,a1,a2);
    if ((*(int64_t *)(self + 0xb0) != 0) && (v1 = *(int64_t *)(*(int64_t *)(self + 0xb0) + 0x148), v1 != 0)) {
        *(uint8_t *)(v1 + 0x93) = 1;
    }
    v2 = ((Scaleform::Render::DICommand *)(this_00))->ExecuteSWOnAddCommand((Scaleform::Render::DrawableImage *)(self));
    if (!v2) {
        FUN_1422d1370 (*(uint8_t **)(self + 0x50),(uint8_t *)this_00);
        v3 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)this_00 + 0x18))(this_00);
        if ((v3 & 0x10) != 0) {
            ((Scaleform::Render::DICommandQueue *)(*(uint8_t **)(self + 0x50)))->ExecuteCommandsAndWait();
        }
    }
    if (m_s68.f2 != (int64_t *)0x0) {
        (*(void (**)(int64_t *))(*m_s68.f2 + 0x10))(m_s68.f2);
    }
    m_s68.f0 = (uint8_t **)(&DAT_142ee6ad0);
    if (m_s68.f1 != (int64_t *)0x0) {
        (*(void (**)(int64_t *))(*m_s68.f1 + 0x10))(m_s68.f1);
    }
    return;
}
}   // namespace f4m_1422d8330
