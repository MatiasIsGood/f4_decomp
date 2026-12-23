// src/f4staging/f4blk_141c30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c38550
namespace f4m_141c38550 {
// src: checked FO4 clone template; target RTTI identifies NiBSplineFloatInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c55eb0{virtual ~Ctor_FUN_141c55eb0();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c55eb0(void*,void*);void FUN_141c558f0(Ctor_FUN_141c55eb0*,Clone*);};struct Color{float r,g,b,a;Color(float v):r(v),g(v),b(v),a(v){}Color& operator=(const Color& c){r=c.r;g=c.g;b=c.b;a=c.a;return *this;}};
struct NiBSplineFloatInterpolator:Ctor_FUN_141c55eb0{float value;unsigned handle;NiBSplineFloatInterpolator():Ctor_FUN_141c55eb0(0,0),value(0.f),handle(0xffff){}virtual ~NiBSplineFloatInterpolator();NiBSplineFloatInterpolator* FUN_141c38550(Clone&);};
NiBSplineFloatInterpolator* NiBSplineFloatInterpolator::FUN_141c38550(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBSplineFloatInterpolator),0,false);NiBSplineFloatInterpolator* result=memory?new(memory)NiBSplineFloatInterpolator:0;FUN_141c558f0(result,&clone);result->value=value;result->handle=handle;return result;}
}   // namespace f4m_141c38550

// @f4 0x141c38bc0
namespace f4m_141c38bc0 {
// src: checked FO4 clone template; target RTTI identifies NiBSplinePoint3Interpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c55eb0{virtual ~Ctor_FUN_141c55eb0();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c55eb0(void*,void*);void FUN_141c558f0(Ctor_FUN_141c55eb0*,Clone*);};struct Color{float r,g,b;Color(float v):r(v),g(v),b(v){}Color& operator=(const Color& c){r=c.r;g=c.g;b=c.b;return *this;}};
struct NiBSplinePoint3Interpolator:Ctor_FUN_141c55eb0{Color color;unsigned handle;NiBSplinePoint3Interpolator():Ctor_FUN_141c55eb0(0,0),color(0.f),handle(0xffff){}virtual ~NiBSplinePoint3Interpolator();NiBSplinePoint3Interpolator* FUN_141c38bc0(Clone&);};
NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::FUN_141c38bc0(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBSplinePoint3Interpolator),0,false);NiBSplinePoint3Interpolator* result=memory?new(memory)NiBSplinePoint3Interpolator:0;FUN_141c558f0(result,&clone);result->color=color;result->handle=handle;return result;}
}   // namespace f4m_141c38bc0
