// src/f4staging/f4blk_141a40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141a4a020
namespace f4m_141a4a020 {
void FUN_141a064d0(__int64, __int64, int, int);

void FUN_141a4a020(__int64 a0)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;
    unsigned int v1014;
    v1003 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 176) != (__int64)0) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 160));
        v1005 = (__int64)(*(__int64*)((char*)(v1004) + 128));
        if (v1005 != (__int64)0) {
            L141a4a050:;
            v1006 = (__int64)(*(__int64*)((char*)(v1004) + 128));
            v1007 = (__int64)(v1006 + (__int64)112);
            if (v1005 == v1007) {
                v1004 = (__int64)(*(__int64*)((char*)(v1004) + 136));
                if (v1004 != (__int64)0) {
                    v1005 = (__int64)(*(__int64*)((char*)(v1004) + 128));
                    goto L141a4a07f;
                }
                std::atomic_signal_fence(std::memory_order_seq_cst);
                v1005 = (unsigned int)((unsigned int)0);
                v1004 = (unsigned int)((unsigned int)0);
                goto L141a4a07f;
            }
            v1005 = (__int64)(v1005 + (__int64)16);
            L141a4a07f:;
            if (v1005 != (__int64)*(__int64*)((char*)(v1003) + 184)) {
                if (v1005 != (__int64)0) goto L141a4a050;
            }
        }
    }
    v1008 = (__int64)(*(__int64*)((char*)(v1003) + 160));
    v1009 = (__int64)(*(__int64*)((char*)(v1008) + 136));
    if (v1009 != (__int64)0) {
        do {
            v1010 = (__int64)(*(__int64*)((char*)(v1003)));
            v1011 = (__int64)(*(__int64*)((char*)(v1009) + 136));
            v1012 = (unsigned int)((int)33);
            v1013 = (__int64)(*(__int64*)((char*)(v1010) + 16));
            v1014 = (unsigned int)(v1012 + (unsigned int)119);
            FUN_141a064d0((__int64)(v1013), (__int64)(v1009), (int)((int)(v1014)), (int)((int)(v1012)));
            v1009 = (__int64)(v1011);
        } while (v1011 != (__int64)0);
    }
    return;
}
}   // namespace f4m_141a4a020

// @f4 0x141a4a0e0
namespace f4m_141a4a0e0 {
// src: PC_PDB_2019 0x141a4a0e0

namespace hkbInternal
{

namespace hks
{

// The allocator type the script vectors are handed back with.
enum AllocTypes
{
    ALLOC_TYPE_VECTOR_NODE = 0x21
};

class MemoryManager
{
public:
    void release(void* pMemory, size_t uiSize, AllocTypes eType);
};

}

// The script VM state. Its memory manager is the allocator every script object is freed through.
class lua_State
{
public:
    void* m_unk00;                        // 0x00
    void* m_unk08;                        // 0x08
    hks::MemoryManager* m_memoryManager;  // 0x10
};

namespace hks
{

// A vector that keeps its first elements in the object and grows through a chain of heap nodes.
template <typename T, int STACK_SIZE, int GROWTH>
class HksDynamicVector
{
public:
    // One link of the growth chain: an element block and the next link.
    struct Node
    {
        T* m_bufferCurrentPlace;     // 0x00
        T* m_bufferNextPlace;        // 0x08
        unsigned int m_size;         // 0x10
        unsigned int m_storageSize;  // 0x14
        void* m_unk18;               // 0x18
        void* m_unk20;               // 0x20
        Node* m_next;                // 0x28
        T m_stackBuffer[4];          // 0x30
    };

    ~HksDynamicVector();

    lua_State* m_state;         // 0x00
    Node m_stackNode;           // 0x08
    Node* m_firstNode;          // 0x40
    Node* m_currentNode;        // 0x48
    T* m_bufferCurrentPlace;    // 0x50
    T* m_bufferNextPlace;       // 0x58
    unsigned int m_size;        // 0x60
    unsigned int m_storageSize; // 0x64
};

// The growth nodes after the head were taken from the memory manager; the head node is not given
// back here, so the destructor starts at m_firstNode->m_next and walks the chain.
template <typename T, int STACK_SIZE, int GROWTH>
HksDynamicVector<T, STACK_SIZE, GROWTH>::~HksDynamicVector()
{
    Node* pNode = m_firstNode->m_next;
    while (pNode)
    {
        Node* pNext = pNode->m_next;
        m_state->m_memoryManager->release(pNode, sizeof(Node), ALLOC_TYPE_VECTOR_NODE);
        pNode = pNext;
    }
}

template class HksDynamicVector<unsigned short, 16, 2>;

}

}
}   // namespace f4m_141a4a0e0

// @f4 0x141a4a130
namespace f4m_141a4a130 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a130(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x84] + 0x408);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x408);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x418), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a130

// @f4 0x141a4a1a0
namespace f4m_141a4a1a0 {
struct Node_141a4a1a0
{
    uint8_t unk00[0x48];
    Node_141a4a1a0* next;
};

struct Owner_141a4a1a0
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root_141a4a1a0
{
    Owner_141a4a1a0* unk00;
    uint8_t unk08[0x58];
    Node_141a4a1a0* unk60;
};

void FUN_141a064d0(void* target, Node_141a4a1a0* node, uint32_t arg3, uint32_t arg4);

void FUN_141a4a1a0(Root_141a4a1a0* root)
{
    Node_141a4a1a0* node = root->unk60->next;
    if (node == 0)
        return;
    do
    {
        Node_141a4a1a0* next = node->next;
        FUN_141a064d0(root->unk00->unk10, node, 0x58, 0x21);
        node = next;
    } while (node != 0);
}
}   // namespace f4m_141a4a1a0

// @f4 0x141a4a1f0
namespace f4m_141a4a1f0 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a1f0(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0xc4] + 0x608);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x608);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x618), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a1f0

// @f4 0x141a4a260
namespace f4m_141a4a260 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a260(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x44] + 0x208);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x208);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x218), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a260

// @f4 0x141a4a2d0
namespace f4m_141a4a2d0 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a2d0(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x24] + 0x108);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x108);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x118), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a2d0

// @f4 0x141a4a340
namespace f4m_141a4a340 {
struct Node_141a4a1a0;

struct Node_141a4a340
{
    uint8_t unk00[0x48];
    Node_141a4a340* next;
};

struct Owner_141a4a340
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root_141a4a340
{
    Owner_141a4a340* unk00;
    uint8_t unk08[0x58];
    Node_141a4a340* unk60;
};
void FUN_141a064d0(void*,Node_141a4a1a0*,uint32_t,uint32_t);

void FUN_141a4a340(Root_141a4a340* root)
{
    Node_141a4a340* node = root->unk60->next;
    if (node == 0)
        return;
    do
    {
        Node_141a4a340* next = node->next;
        FUN_141a064d0(root->unk00->unk10, (Node_141a4a1a0*)node, 0x58, 0x21);
        node = next;
    } while (node != 0);
}
}   // namespace f4m_141a4a340

// @f4 0x141a4a390
namespace f4m_141a4a390 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a390(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x330] + 0x1968);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x1968);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x1978), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a390

// @f4 0x141a4a400
namespace f4m_141a4a400 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a400(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x84] + 0x408);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x408);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x418), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a400

// @f4 0x141a4a470
namespace f4m_141a4a470 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a470(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x24] + 0x108);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x108);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x118), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a470

// @f4 0x141a4a4e0
namespace f4m_141a4a4e0 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a4e0(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x8c] + 0x448);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x448);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x458), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a4e0

// @f4 0x141a4a550
namespace f4m_141a4a550 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a550(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x3c] + 0x1c8);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x1c8);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x1d8), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a550

// @f4 0x141a4a5c0
namespace f4m_141a4a5c0 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a5c0(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x74] + 0x388);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x388);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x398), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a5c0

// @f4 0x141a4a630
namespace f4m_141a4a630 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a630(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0xb0] + 0x568);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x568);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x578), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a630

// @f4 0x141a4a6a0
namespace f4m_141a4a6a0 {
namespace hkbInternal {
namespace hks {
enum AllocTypes { kAllocCodeGen = 0x21 };
class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    hks::MemoryManager* m_memory;   // 10
};
namespace hks {
class CodeGenerator { public: class FunctionGenerationState { public: uint8_t data[0x1e12]; }; };
template <class T, int N, int M>
class HksDynamicVector {
public:
    struct Block {
        uint8_t m_data[0x7848];
        Block* m_next;     // 7848
        uint64_t m_count;  // 7850
    };
    ~HksDynamicVector();
    lua_State* m_state;    // 00
    Block m_first;         // 08
    Block* m_head;         // 7860
};
}
}

using namespace hkbInternal::hks;
typedef HksDynamicVector<CodeGenerator::FunctionGenerationState, 4, 4> FGSVector;

// src: PC_PDB_2019 0x141a4a6a0
template <>
FGSVector::~HksDynamicVector() {
    Block* pBlock = m_head->m_next;
    while (pBlock) {
        Block* pNext = pBlock->m_next;
        m_state->m_memory->release(pBlock, sizeof(Block), kAllocCodeGen);
        pBlock = pNext;
    }
}
}   // namespace f4m_141a4a6a0

// @f4 0x141a4a710
namespace f4m_141a4a710 {
namespace hkbInternal {
namespace hks {
enum AllocTypes { kAllocCodeGen = 0x21 };
class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    hks::MemoryManager* m_memory;   // 10
};
namespace hks {
class CodeGenerator { public: class LoopState { public: uint8_t data[0x1a]; }; };
template <class T, int N, int M>
class HksDynamicVector {
public:
    struct Block {
        uint8_t m_data[0x68];
        Block* m_next;     // 68
        uint64_t m_count;  // 70
    };
    ~HksDynamicVector();
    lua_State* m_state;    // 00
    Block m_first;         // 08
    Block* m_head;         // 80
};
}
}

using namespace hkbInternal::hks;
typedef HksDynamicVector<CodeGenerator::LoopState, 4, 2> FGSVector;

// src: PC_PDB_2019 0x141a4a710
template <>
FGSVector::~HksDynamicVector() {
    Block* pBlock = m_head->m_next;
    while (pBlock) {
        Block* pNext = pBlock->m_next;
        m_state->m_memory->release(pBlock, sizeof(Block), kAllocCodeGen);
        pBlock = pNext;
    }
}
}   // namespace f4m_141a4a710

// @f4 0x141a4a760
namespace f4m_141a4a760 {
// src: PC_PDB_2019 0x141a4a760
namespace hkbInternal {
namespace hks {
enum AllocTypes { AT_Dummy };
struct MemoryManager { void release(void* p, unsigned long long size, AllocTypes t); };
}
struct lua_State { char pad[0x10]; hks::MemoryManager* m_global; };
namespace hks {
struct Node { char pad[0x68]; Node* next; };
struct Vec {
  lua_State* m_state;
  char pad[0x78];
  Node* m_firstNode;
};
void FUN_141a4a760(Vec* self)
{
  Node* n = self->m_firstNode->next;
  while (n) {
    Node* next = n->next;
    self->m_state->m_global->release(n, 0x78, (AllocTypes)0x21);
    n = next;
  }
}
}
}
}   // namespace f4m_141a4a760

// @f4 0x141a4a7b0
namespace f4m_141a4a7b0 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4a7b0(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x34] + 0x188);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x188);
    FUN_141a064d0((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x198), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace f4m_141a4a7b0

// @f4 0x141a4a820
namespace f4m_141a4a820 {
struct Node_141a4a1a0;

struct Node_141a4a820
{
    uint8_t unk00[0x88];
    Node_141a4a820* next;
};

struct Owner_141a4a820
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root_141a4a820
{
    uint8_t unk00[0xA0];
    Node_141a4a820* unkA0;
};
void FUN_141a064d0(void*,Node_141a4a1a0*,uint32_t,uint32_t);

void FUN_141a4a820(Root_141a4a820* root)
{
    Node_141a4a820* node = root->unkA0->next;
    while (node != 0)
    {
        void* target = (*(Owner_141a4a820**)root)->unk10;
        Node_141a4a820* next = node->next;
        int r9d = 0x21;
        int r8d = r9d + 0x77;
        FUN_141a064d0(target, (Node_141a4a1a0*)node, r8d, r9d);
        node = next;
    }
}
}   // namespace f4m_141a4a820

// @f4 0x141a4a940
namespace f4m_141a4a940 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char DAT_142df7628[];
void FUN_141a1e600(void*);
void FUN_141a223c0(void*);
void FUN_141a2c2b0(void*);

void* FUN_141a4a940(Object* apArg1)
{
    FUN_141a2c2b0(&apArg1->m9408);
    FUN_141a223c0(&apArg1->me8);
    FUN_141a1e600(&apArg1->m58);
    apArg1->m30 = DAT_142df7628;
    return DAT_142df7628;
}
}   // namespace f4m_141a4a940

// @f4 0x141a4a9e0
namespace f4m_141a4a9e0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ExpListEntry;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct ExpListEntry
{
    ~ExpListEntry();
    Object7* m0; // +0x0
    uint8_t pad8[0x78];
    Object5* m80; // +0x80
    uint8_t pad88[0x28];
    Object4* mb0; // +0xb0
    uint8_t padb8[0x78];
    Object2* m130; // +0x130
};

struct Object2
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object3
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object6
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object7
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141a064d0(void*, void*, int, int);

// src: PC_PDB_2019 0x141a4a9e0
ExpListEntry::~ExpListEntry()
{
    if (this->m130->m68 != 0)
    {
        void* value2 = this->m130->m68;
        Object3* cur = (Object3*)value2;
        void* value4;
        do
        {
            value4 = cur->m68;
            FUN_141a064d0(this->mb0->m10, cur, 0x21 + 0x57, 0x21);
            cur = (Object3*)value4;
        } while (cur != 0);
    }
    if (this->m80->m68 != 0)
    {
        void* value5 = this->m80->m68;
        Object6* cur2 = (Object6*)value5;
        void* value8;
        do
        {
            value8 = cur2->m68;
            FUN_141a064d0(this->m0->m10, cur2, 0x21 + 0x57, 0x21);
            cur2 = (Object6*)value8;
        } while (cur2 != 0);
    }
}
}   // namespace f4m_141a4a9e0

// @f4 0x141a4aaa0
namespace f4m_141a4aaa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_141a15c50(void*);

void FUN_141a4aaa0(Object* apArg1)
{
    FUN_141a15c50(&apArg1->m28);
    FUN_141a15c50(apArg1);
}
}   // namespace f4m_141a4aaa0

// @f4 0x141a4ab20
namespace f4m_141a4ab20 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

void FUN_141a15c50(void*);

void FUN_141a4ab20(Object* apArg1)
{
    FUN_141a15c50(&apArg1->m50);
    FUN_141a15c50(&apArg1->m28);
    FUN_141a15c50(apArg1);
}
}   // namespace f4m_141a4ab20

// @f4 0x141a4aba0
namespace f4m_141a4aba0 {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader {
  unsigned long long m_flags;
};
struct ChunkHeader : GenericChunkHeader {
  ChunkHeader *m_next;
};
struct InternString : GenericChunkHeader {
  static const unsigned long long STATIC_BIT_MASK = 1ULL << 63;
  static const unsigned long long COMPILER_BIT_MASK = 1ULL << 62;
  unsigned long long m_lengthbits;
  unsigned m_hash;
  char m_data[30];
};
enum AllocTypes { StringPinnerNode = 31 };
class MemoryManager {
  void *(*m_allocator)(void *, void *, size_t, size_t);
  void *m_allocatorUd;
  int m_chunkColor;
  size_t m_used, m_highwatermark;
  ChunkHeader m_allocationList, m_sweepList;
  ChunkHeader *m_lastKeptChunk;
  lua_State *m_state;

public:
  void release(void *, size_t, AllocTypes);
};
struct GarbageCollector {
  char collectionState[0x60];
  unsigned m_phase;
  bool isSweeping() const { return m_phase >= 2 && m_phase <= 4; }
};
struct HksGlobal {
  MemoryManager m_memory;
  GarbageCollector m_collector;
};
} // namespace hks
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal *m_global;
};

namespace hks {
class StringPinner {
  struct Node {
    InternString *m_strings[32];
    Node *m_prev;
  };
  lua_State *m_state;
  StringPinner *m_prev;
  InternString **m_nextStringsPlace;
  Node m_firstNode;
  Node *m_currentNode;

  void unpin(InternString *const &slot) {
    slot->m_lengthbits &= ~InternString::COMPILER_BIT_MASK;
    InternString *string = slot;
    if (m_state->m_global->m_collector.isSweeping() &&
        !(string->m_lengthbits & InternString::STATIC_BIT_MASK))
      string->m_flags |= 1;
  }
  Node *releaseNode(Node *node) {
    Node *previous = node->m_prev;
    if (previous)
      m_state->m_global->m_memory.release(node, sizeof(Node), StringPinnerNode);
    return previous;
  }

public:
  ~StringPinner();
};

// src: PC_PDB_2019 0x141a4aba0
StringPinner::~StringPinner() {
  // The empty range has a sentinel one slot before the first string.
  // Keep that sentinel as an address and form a pointer only for occupied
  // slots.
  const size_t slotSize = sizeof(InternString *);
  for (uintptr_t slot =
           reinterpret_cast<uintptr_t>(m_nextStringsPlace) - slotSize;
       slot >= reinterpret_cast<uintptr_t>(m_currentNode->m_strings);
       slot -= slotSize)
    unpin(*reinterpret_cast<InternString **>(slot));
  Node *node = releaseNode(m_currentNode);
  while (node) {
    for (InternString **slot = node->m_strings; slot < node->m_strings + 32;
         ++slot)
      unpin(*slot);
    node = releaseNode(node);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a4aba0

// @f4 0x141a4ad60
namespace f4m_141a4ad60 {
struct View_141a4ad60 {
    uint64_t data;              
    uint64_t unk08;             
    uint64_t begin;             
    uint64_t end;               

    View_141a4ad60& operator=(const View_141a4ad60& other)
    {
        if (this != &other)
        {
            if (other.end >= other.begin)
                end = begin - other.begin + other.end;
            else
                end = begin - 1;
            data = other.data;
            unk08 = other.unk08;
        }
        return *this;
    }
};

struct CopyObject_141a4ad60 {
    uint32_t unk00;             
    uint32_t unk04;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint32_t unk38;             
    uint32_t unk3c;             
    View_141a4ad60 view;        
    uint32_t unk60;             
    uint32_t unk64;             
    uint64_t unk68;             
};

CopyObject_141a4ad60* FUN_141a4ad60(CopyObject_141a4ad60* dest, const CopyObject_141a4ad60* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;
    dest->unk20 = src->unk20;
    dest->unk28 = src->unk28;
    dest->unk30 = src->unk30;
    dest->unk38 = src->unk38;
    dest->unk3c = src->unk3c;
    dest->view = src->view;
    dest->unk60 = src->unk60;
    dest->unk68 = src->unk68;
    return dest;
}
}   // namespace f4m_141a4ad60

// @f4 0x141a4ae00
namespace f4m_141a4ae00 {
// Compare the token's leading integer identifier to the supplied value.
bool FUN_141a4ae00(const int* token, int other)
{
    return *token == other;
}
}   // namespace f4m_141a4ae00

// @f4 0x141a4ae10
namespace f4m_141a4ae10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

int FUN_141a14db0(void*, void*, void*);

bool FUN_141a4ae10(Object* apArg1, void* apArg2)
{
    return ((FUN_141a14db0(apArg1->m0, apArg1, apArg2)) != 0);
}
}   // namespace f4m_141a4ae10

// @f4 0x141a4ae90
namespace f4m_141a4ae90 {
// src: PC_PDB_2019 0x141a4ae90
namespace hkbInternal {
namespace hks {
struct Action { char pad[0x30]; };
struct Node { char buf[0x600]; Action* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x618];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
Action& FUN_141a4ae90(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 5;
  unsigned int idx = index & 0x1f;
  if ((self->m_size >> 5) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace f4m_141a4ae90

// @f4 0x141a4aef0
namespace f4m_141a4aef0 {
namespace hkbInternal {
struct HksObject { uint64_t m_type; void* m_value; };
namespace hks {
template <class T, unsigned N, unsigned M>
class HksDynamicVector {
public:
    struct Page {
        T m_storage[N];   // 000
        T* m_data;        // 200
        Page* m_next;     // 208
    };
    T& operator[](unsigned index) const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    Page* m_firstPage;   // 220
    Page* m_lastPage;    // 228
    uint64_t unk230;
    uint64_t unk238;
    unsigned m_size;     // 240
};
}}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a4aef0
template <>
HksObject& HksDynamicVector<HksObject, 32, 2>::operator[](unsigned index) const {
    unsigned pageIndex = index / 32;
    unsigned offset = index % 32;
    if (m_size / 32 == pageIndex)
        return m_lastPage->m_data[offset];
    Page* page = m_firstPage;
    for (unsigned i = 0; i < pageIndex; ++i)
        page = page->m_next;
    return page->m_data[offset];
}
}   // namespace f4m_141a4aef0

// @f4 0x141a4af50
namespace f4m_141a4af50 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

namespace Method {
struct LocalInfo
{
    uint8_t unknown000[0x10];
};
}

struct DynamicVectorBlock
{
    uint8_t unknown000[0x100];
    Method::LocalInfo* data;
    DynamicVectorBlock* next;
};

class HksDynamicVector
{
public:
    Method::LocalInfo& FUN_141a4af50(uint32_t index) const;

    uint8_t unknown000[0x120];
    DynamicVectorBlock* largeBlock;
    DynamicVectorBlock* smallBlock;
    uint8_t unknown130[0x10];
    uint32_t capacity;
};

Method::LocalInfo& HksDynamicVector::FUN_141a4af50(uint32_t index) const
{
    uint32_t blockIndex = index >> 4;
    uint32_t smallIndex = index & 0xf;
    if ((capacity >> 4) == blockIndex)
    {
        return smallBlock->data[smallIndex];
    }
    DynamicVectorBlock* block = largeBlock;
    if (blockIndex != 0)
    {
        uint64_t steps = blockIndex;
        do
        {
            block = block->next;
        } while (--steps != 0);
    }
    return block->data[smallIndex];
}

} }
}   // namespace f4m_141a4af50

// @f4 0x141a4afb0
namespace f4m_141a4afb0 {
// src: PC_PDB_2019 0x141a4afb0
namespace hkbInternal {
namespace hks {
struct Statement { char pad[0x658]; };
struct Node { char buf[0x1960]; Statement* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x1978];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
Statement& FUN_141a4afb0(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 2;
  unsigned int idx = index & 3;
  if ((self->m_size >> 2) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace f4m_141a4afb0
