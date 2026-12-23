// src/f4staging/f4blk_141c30000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141c31290
namespace f4m_141c31290 {
// src: checked FO4 clone template; target RTTI identifies NiBlendBoolInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern unsigned char DAT_142e1f308;
struct Clone;struct Ctor_FUN_141c2aaa0{virtual ~Ctor_FUN_141c2aaa0();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;Ctor_FUN_141c2aaa0();void FUN_141c298c0(Ctor_FUN_141c2aaa0*,Clone*);};struct NiBlendBoolInterpolator:Ctor_FUN_141c2aaa0{unsigned char value;NiBlendBoolInterpolator():value(DAT_142e1f308){}virtual ~NiBlendBoolInterpolator();NiBlendBoolInterpolator* FUN_141c31290(Clone&);};
NiBlendBoolInterpolator* NiBlendBoolInterpolator::FUN_141c31290(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBlendBoolInterpolator),0,false);NiBlendBoolInterpolator* result=memory?new(memory)NiBlendBoolInterpolator:0;FUN_141c298c0(result,&clone);result->value=value;return result;}
}   // namespace f4m_141c31290

// @f4 0x141c31990
namespace f4m_141c31990 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e1fb78[];struct Values {unsigned x,y,z,w;};extern Values DAT_14384aa70;
struct Base_FUN_141c2aaa0 {void** vtable;char rest[0x40];Base_FUN_141c2aaa0();};
struct Object_FUN_141c31990:Base_FUN_141c2aaa0 { Values value;bool enabled;Object_FUN_141c31990(){vtable=DAT_142e1fb78;value=DAT_14384aa70;enabled=false;}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(size,0,false);}void FUN_141c298c0(Object_FUN_141c31990*,void*);Object_FUN_141c31990* FUN_141c31990(void*);};
Object_FUN_141c31990* Object_FUN_141c31990::FUN_141c31990(void* args){Context context(0x74);Object_FUN_141c31990* result=new Object_FUN_141c31990;FUN_141c298c0(result,args);result->value=value;result->enabled=enabled;return result;}
}   // namespace f4m_141c31990

// @f4 0x141c31c50
namespace f4m_141c31c50 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e1fb78[];struct Values {unsigned x,y,z,w;};extern Values DAT_14384aa70;
struct Base_FUN_141c2aaa0 {void** vtable;char rest[0x40];Base_FUN_141c2aaa0();};
struct Object_FUN_141c31990:Base_FUN_141c2aaa0 { Values value;bool enabled;Object_FUN_141c31990(){vtable=DAT_142e1fb78;value=DAT_14384aa70;enabled=false;}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(size,0,false);}void FUN_141c298c0(Object_FUN_141c31990*,void*);Object_FUN_141c31990* FUN_141c31990(void*);};
Object_FUN_141c31990* FUN_141c31c50(){Context context(0x74);return new Object_FUN_141c31990;}
}   // namespace f4m_141c31c50
