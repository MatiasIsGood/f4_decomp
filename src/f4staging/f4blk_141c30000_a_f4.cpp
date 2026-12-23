// src/f4staging/f4blk_141c30000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c3a290
namespace f4m_141c3a290 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;

extern void* DAT_142e21e38[];
struct Base_FUN_141c553b0 {void** vtable;char rest[0x58];Base_FUN_141c553b0();};
struct Member_FUN_141b41d40 {void* data;void FUN_141b41d40(void*);};
struct Object_FUN_141c3a290:Base_FUN_141c553b0 {int index;Member_FUN_141b41d40 member;Object_FUN_141c3a290(){vtable=DAT_142e21e38;index=-1;member.FUN_141b41d40(0);}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(size,0,false);}void FUN_141c54f00(Object_FUN_141c3a290*,void*);Object_FUN_141c3a290* FUN_141c3a290(void*);};
Object_FUN_141c3a290* Object_FUN_141c3a290::FUN_141c3a290(void* args){Context context(0x74);Object_FUN_141c3a290* result=new Object_FUN_141c3a290;FUN_141c54f00(result,args);result->index=index;return result;}
}   // namespace f4m_141c3a290

// @f4 0x141c3a9e0
namespace f4m_141c3a9e0 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;

extern void* DAT_142e22058[];
struct Base_FUN_141c553b0 {void** vtable;char rest[0x58];Base_FUN_141c553b0();};
struct Member_FUN_141b41ca0 {void* data;void FUN_141b41ca0();};
struct Object_FUN_141c3a9e0:Base_FUN_141c553b0 {int index;Member_FUN_141b41ca0 member;Object_FUN_141c3a9e0(){vtable=DAT_142e22058;index=-1;member.FUN_141b41ca0();}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(size,0,false);}void FUN_141c54f00(Object_FUN_141c3a9e0*,void*);Object_FUN_141c3a9e0* FUN_141c3a9e0(void*);};
Object_FUN_141c3a9e0* Object_FUN_141c3a9e0::FUN_141c3a9e0(void* args){Context context(0x74);Object_FUN_141c3a9e0* result=new Object_FUN_141c3a9e0;FUN_141c54f00(result,args);result->index=index;return result;}
}   // namespace f4m_141c3a9e0
