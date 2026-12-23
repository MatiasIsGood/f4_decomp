// src/f4staging/f4blk_142120000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14212cff0
namespace f4m_14212cff0 {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class LoadStates;
class LoaderImpl;
class MovieBindProcess;
class MovieDataDef;
class MovieDefImpl;
}
}
uint8_t * FUN_14212cff0(uint8_t *a1,uint8_t *a2,uint32_t a3,uint64_t a4);
namespace Scaleform {
namespace GFx {
class LoadStates {
public:
    void SetRelativePathForDataDef(Scaleform::GFx::MovieDataDef *);
};
class LoaderImpl {
public:
    struct LoadStackItem;
public:
    static Scaleform::GFx::MovieDefImpl * BindMovieAndWait(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::MovieBindProcess *, Scaleform::GFx::LoadStates *, unsigned int, Scaleform::GFx::LoaderImpl::LoadStackItem *);
};
}
class RefCountVImpl {
public:
    void Release();
};
}

uint8_t * FUN_14212c0f0(uint8_t *, uint8_t *, uint32_t, uint8_t * *, bool, uint8_t *, uint64_t);

uint8_t * FUN_14212cff0(uint8_t *a1,uint8_t *a2,uint32_t a3,uint64_t a4)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *home_10;

    if (a2 != (uint8_t *)0x0) {
        ((Scaleform::GFx::LoadStates *)(a1))->SetRelativePathForDataDef((Scaleform::GFx::MovieDataDef *)(a2));
    }
    v3 = (uint8_t *)0x0;
    home_10 = (uint8_t *)0x0;
    v2 = FUN_14212c0f0(a1,a2,a3,&home_10,false,(uint8_t *)0x0, a4);
    w_v1.v = home_10;
    if (v2 != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(Scaleform::GFx::LoaderImpl::BindMovieAndWait((Scaleform::GFx::MovieDefImpl *)(v2), (Scaleform::GFx::MovieBindProcess *)(home_10), (Scaleform::GFx::LoadStates *)(a1), a3, (Scaleform::GFx::LoaderImpl::LoadStackItem *)((uint8_t *)0x0))));
    }
    if (w_v1.v != (uint8_t *)0x0) {
        ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    }
    return v3;
}
}   // namespace f4m_14212cff0
