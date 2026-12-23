// src/f4staging/f4blk_141bd0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141bdc680
namespace f4m_141bdc680 {
// src: saved recursive attachment reference; target virtual dispatch, allocation and child count/layout decoded independently.
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Node;struct Ctor_FUN_141be0310{void* f0;void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;Ctor_FUN_141be0310(Node*);void FUN_141be0530();};
struct Node{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual Node* AsNode();virtual void v5();virtual void v6();virtual void v7();virtual void* AsGeometry();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;void* f78;void* f80;void* f88;void* f90;void* f98;void* fa0;void* fa8;void* fb0;void* fb8;void* fc0;void* fc8;void* fd0;void* fd8;void* fe0;void* fe8;void* ff0;void* ff8;Ctor_FUN_141be0310* attachment;void* f108;void* f110;void* f118;void* f120;Node** children;unsigned short capacity,count;};
void FUN_141bdc680(Node* node){if(!node)return;if(!node->attachment){if(node->AsGeometry()){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(Ctor_FUN_141be0310),0,false);Ctor_FUN_141be0310* value=memory?new(memory)Ctor_FUN_141be0310(node):0;value->FUN_141be0530();}}else node->attachment->FUN_141be0530();if(node->AsNode()){for(unsigned i=0;i<node->count;++i)if(node->children[i])FUN_141bdc680(node->children[i]);}}
}   // namespace f4m_141bdc680
