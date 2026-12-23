// src/f4staging/f4blk_140c20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140c29940
namespace f4m_140c29940 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Owner;
struct Object_FUN_140c2c0d0{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Object_FUN_140c2c0d0(void*,float,Owner*,void*);};
struct Owner{void FUN_140c31a60(void*,Object_FUN_140c2c0d0*);Object_FUN_140c2c0d0* FUN_140c29940(void*,const float&,void*,void*);};
Object_FUN_140c2c0d0* Owner::FUN_140c29940(void* context,const float& value,void* argument,void* extra){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);void* memory=DAT_1438cc980.Allocate(sizeof(Object_FUN_140c2c0d0),0,false);Object_FUN_140c2c0d0* object=memory?new(memory)Object_FUN_140c2c0d0(argument,value,this,extra):0;FUN_140c31a60(context,object);return object;}
}   // namespace f4m_140c29940
