// src/f4staging/f4blk_141c30000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c347e0
namespace f4m_141c347e0 {
// src: checked FO4 clone template; target RTTI identifies NiBoolTimelineInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c34160{virtual ~Ctor_FUN_141c34160();void* f8;void* f10;void* f18;void* f20;void* f28;Ctor_FUN_141c34160(bool);void FUN_141c33e70(Ctor_FUN_141c34160*,Clone*);};struct NiBoolTimelineInterpolator:Ctor_FUN_141c34160{unsigned field30;bool field34;NiBoolTimelineInterpolator():Ctor_FUN_141c34160(false),field30(0),field34(false){}virtual ~NiBoolTimelineInterpolator();NiBoolTimelineInterpolator* FUN_141c347e0(Clone&);};NiBoolTimelineInterpolator* NiBoolTimelineInterpolator::FUN_141c347e0(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBoolTimelineInterpolator),0,false);NiBoolTimelineInterpolator* result=memory?new(memory)NiBoolTimelineInterpolator:0;FUN_141c33e70(result,&clone);return result;}
}   // namespace f4m_141c347e0
