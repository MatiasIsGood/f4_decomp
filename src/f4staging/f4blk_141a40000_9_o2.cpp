// src/f4staging/f4blk_141a40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <atomic>
#include <type_traits>
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"

// @f4 0x141a49330
namespace f4m_141a49330 {
uint64_t * FUN_141a49330(uint64_t *argument1)
{
  int64_t value1;
  uint64_t *value2;

  value2 = argument1;
  for (value1 = 0xe; value1 != 0; value1 = value1 + -1) {
    *value2 = 0;
    value2 = value2 + 1;
  }
  return argument1;
}
}   // namespace f4m_141a49330

// @f4 0x141a49350
namespace f4m_141a49350 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, Object2*);
};

extern unsigned char DAT_142df76d8[];

Object* FUN_141a49350(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m0 = DAT_142df76d8;
    apArg1->m10 = apArg3->vf8(apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_141a49350

// @f4 0x141a494e0
namespace f4m_141a494e0 {
namespace hkbInternal {

struct lua_State;

const char* luaL_checklstring(lua_State* L, int narg, unsigned __int64* len);

namespace hks {

enum AllocTypes { HKS_MEMCAT_STRING_READER = 22 };   // type name from the callee symbol; enumerator named here, value from the call

void* getMemoryNoHeader(lua_State* L, unsigned __int64 size, AllocTypes type);

// Reads a chunk from a Lua string on top of the stack.  src: PC_PDB_2019
class StringReader {
public:
    StringReader(lua_State* L);

    char* m_data;
    unsigned __int64 m_dataSize;
    unsigned __int64 m_size;
    lua_State* m_state;
};

// src: PC_PDB_2019 0x141a494e0
StringReader::StringReader(lua_State* L)
{
    m_state = L;
    const char* str = luaL_checklstring(L, -1, &m_dataSize);
    m_size = m_dataSize;
    m_data = static_cast<char*>(getMemoryNoHeader(m_state, m_size, HKS_MEMCAT_STRING_READER));
    memcpy(m_data, str, m_size);
}

}   // namespace hks
}   // namespace hkbInternal
}   // namespace f4m_141a494e0

// @f4 0x141a49880
namespace f4m_141a49880 {
// src: PC_PDB_2019 0x141a49880

extern "C" void FUN_141a064d0(void* self, void* ptr, unsigned long long size, uint32_t allocType);

struct LocalInfo_141a49880 {
    uint8_t unk00[0x10];
};

struct Chunk_141a49880 {
    uint8_t unk00[0x100];
    LocalInfo_141a49880* data;
    Chunk_141a49880* next;
    uint8_t unk110[0x8];
};

struct HksContext_141a49880 {
    uint8_t unk00[0x10];
    void* memoryManager;
};

struct HksDynamicDestructVector_141a49880 {
    HksContext_141a49880* context;
    uint8_t unk08[0x118];
    Chunk_141a49880* firstChunk;
    uint8_t unk128[0x8];
    uint64_t count;
    LocalInfo_141a49880* endPtr;
    uint8_t unk140[0x8];
};

extern "C" void FUN_141a49880(HksDynamicDestructVector_141a49880* self)
{
    if (self->count != 0) {
        Chunk_141a49880* chunk = self->firstChunk;
        LocalInfo_141a49880* cur = chunk->data;
        if (cur != nullptr) {
            do {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (cur == chunk->data + 15) {
                    chunk = chunk->next;
                    if (chunk != nullptr) {
                        cur = chunk->data;
                    } else {
                        cur = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++cur;
                }
            } while (cur != self->endPtr && cur != nullptr);
        }
    }

    Chunk_141a49880* node = self->firstChunk->next;
    if (node != nullptr) {
        do {
            void* mm = self->context->memoryManager;
            Chunk_141a49880* next = node->next;
            FUN_141a064d0(mm, node, 0x118, 0x21);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_141a49880

// @f4 0x141a49950
namespace f4m_141a49950 {
void FUN_141a064d0(__int64, __int64, int, int);

void FUN_141a49950(__int64 obj)
{
    __int64 ptr;
    __int64 cursor;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 ptr6;
    __int64 ptr7;
    if (*(__int64*)((char*)obj + 0x1990) != 0) {
        ptr = *(__int64*)((char*)obj + 0x1980);
        cursor = *(__int64*)((char*)ptr + 0x1960);
        if (cursor != 0) {
            again:
            ptr2 = *(__int64*)((char*)*(__int64*)((char*)cursor + 0x620) + 0x608);
            if (ptr2 != 0) {
                do {
                    ptr3 = *(__int64*)cursor;
                    ptr4 = *(__int64*)((char*)ptr2 + 0x608);
                    FUN_141a064d0(*(__int64*)((char*)ptr3 + 0x10), ptr2, 1560, 33);
                    ptr2 = ptr4;
                } while (ptr4 != 0);
            }
            if (cursor == *(__int64*)((char*)ptr + 0x1960) + 4872) {
                ptr = *(__int64*)((char*)ptr + 0x1968);
                if (ptr != 0) {
                    cursor = *(__int64*)((char*)ptr + 0x1960);
                    goto done;
                }
                cursor = 0;
                ptr = 0;
                goto done;
            }
            cursor += 1624;
            done:
            if (cursor != *(__int64*)((char*)obj + 0x1998)) {
                if (cursor != 0) goto again;
            }
        }
    }
    ptr5 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x1980) + 0x1968);
    if (ptr5 != 0) {
        do {
            ptr6 = *(__int64*)obj;
            ptr7 = *(__int64*)((char*)ptr5 + 0x1968);
            FUN_141a064d0(*(__int64*)((char*)ptr6 + 0x10), ptr5, 6520, 33);
            ptr5 = ptr7;
        } while (ptr7 != 0);
    }
}
}   // namespace f4m_141a49950

// @f4 0x141a49a80
namespace f4m_141a49a80 {
// src: PC_PDB_2019 0x141a49880
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void FUN_141a064d0(void* self, void* ptr, unsigned long long size, uint32_t allocType);

struct LocalInfo_141a49880 {
    uint8_t unk00[0x10];
};

struct Chunk_141a49880 {
    uint8_t unk00[0x100];
    LocalInfo_141a49880* data;
    Chunk_141a49880* next;
    uint8_t unk110[0x8];
};

struct HksContext_141a49880 {
    uint8_t unk00[0x10];
    void* memoryManager;
};

struct HksDynamicDestructVector_141a49880 {
    HksContext_141a49880* context;
    uint8_t unk08[0x118];
    Chunk_141a49880* firstChunk;
    uint8_t unk128[0x8];
    uint64_t count;
    LocalInfo_141a49880* endPtr;
    uint8_t unk140[0x8];
};

// hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState,16,2>::~HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockSt in the 2019 PC symbols; placeholder name kept (template: hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState,16,2>::~HksDynamicDestr)
extern "C" void FUN_141a49a80(HksDynamicDestructVector_141a49880* self)
{
    if (self->count != 0) {
        Chunk_141a49880* chunk = self->firstChunk;
        LocalInfo_141a49880* cur = chunk->data;
        if (cur != nullptr) {
            do {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (cur == chunk->data + 15) {
                    chunk = chunk->next;
                    if (chunk != nullptr) {
                        cur = chunk->data;
                    } else {
                        cur = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++cur;
                }
            } while (cur != self->endPtr && cur != nullptr);
        }
    }

    Chunk_141a49880* node = self->firstChunk->next;
    if (node != nullptr) {
        do {
            void* mm = self->context->memoryManager;
            Chunk_141a49880* next = node->next;
            FUN_141a064d0(mm, node, 0x118, 0x21);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_141a49a80

// @f4 0x141a49b50
namespace f4m_141a49b50 {
struct Manager {
    uint8_t pad0[0x10];
    void* m10;
};

struct Node {
    uint8_t pad0[0x440];
    void* m440;
    void* m448;
};

struct Outer {
    Manager* m0;
    uint8_t pad8[0x458];
    Node* m460;
    uint8_t pad468[0x8];
    void* m470;
    void* m478;
};

void FUN_141a064d0(void*, void*, int, int);

void FUN_141a49b50(Outer* p)
{
    if (p->m470 != 0) {
        Node* n = p->m460;
        void* x = n->m440;
        if (x != 0) {
            do {
                if (x == (uint8_t*)n->m440 + 0x330) {
                    n = (Node*)n->m448;
                    if (n != 0) {
                        x = n->m440;
                    } else {
                        x = 0;
                        n = 0;
                    }
                } else {
                    x = (uint8_t*)x + 0x110;
                }
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (x == p->m478) break;
            } while (x != 0);
        }
    }
    Node* q = (Node*)((Node*)p->m460)->m448;
    while (q != 0) {
        Manager* mgr = p->m0;
        void* next = q->m448;
        FUN_141a064d0(mgr->m10, q, 0x458, 0x21);
        q = (Node*)next;
    }
}
}   // namespace f4m_141a49b50

// @f4 0x141a49c20
namespace f4m_141a49c20 {
namespace hkbInternal
{

namespace hks
{

enum AllocTypes // src: PC_PDB_2019 0x141a064d0
{
    AllocType_VectorBlock = 0x21 // src: reasoned from the allocation released here
};

class MemoryManager
{
public:
    void release(void* allocation, size_t size, AllocTypes type) throw(); // src: PC_PDB_2019 0x141a064d0
};

} // namespace hks

struct lua_State // src: PC_PDB_2019
{
    std::aligned_storage<16, 8>::type gcHeader; // src: reasoned from the state object header
    hks::MemoryManager* memoryManager; // src: reasoned from the block release call
};

namespace hks
{

class CodeGenerator
{
public:
    class ExpDescription // src: PC_PDB_2019 0x141a49c20
    {
        std::aligned_storage<112, 8>::type expression; // src: reasoned from the element stride
    };
};

template <class T, int BlockSize, int Growth>
class HksDynamicVector // src: PC_PDB_2019 0x141a4a550
{
protected:
    struct Block
    {
        typename std::aligned_storage<sizeof(T) * BlockSize, __alignof(T)>::type storage;
        T* data;
        Block* next;
        Block* previous;
    }; // src: reasoned from block traversal and allocation size

    // src: reasoned from the inline block and the active element range
    lua_State* state;
    Block inlineBlock;
    Block* head;
    Block* tail;
    size_t count;
    T* endItem;
    Block* endBlock;
};

template <class T, int BlockSize, int Growth>
class HksDynamicDestructVector : public HksDynamicVector<T, BlockSize, Growth>
{
public:
    ~HksDynamicDestructVector();
};

// src: PC_PDB_2019 0x141a49c20
template <>
HksDynamicDestructVector<CodeGenerator::ExpDescription, 4, 2>::~HksDynamicDestructVector()
{
    if (count)
    {
        CodeGenerator::ExpDescription* item = head->data;
        Block* current = head;
        while (item)
        {
            item->~ExpDescription();
            if (item == current->data + 3)
            {
                current = current->next;
                if (current)
                {
                    item = current->data;
                }
                else
                {
                    item = 0;
                    current = 0;
                }

                if (item == endItem)
                    break;
            }
            else if (++item == endItem)
            {
                break;
            }
        }
    }

    Block* block = head->next;
    while (block)
    {
        Block* next = block->next;
        state->memoryManager->release(block, sizeof(Block), AllocType_VectorBlock);
        block = next;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a49c20

// @f4 0x141a49cf0
namespace f4m_141a49cf0 {
namespace hkbInternal {
namespace hks {

// Chunk types of the script heap.
enum AllocTypes : __int32
{
    Alloc_Dynamic_Buffer = 0x21
};

// hkbInternal::hks::MemoryManager::release
void FUN_141a064d0(void* memory, void* block, unsigned __int64 size, AllocTypes type);

struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct HksGlobal
{
    void* m_memory;
};

struct lua_State : ChunkHeader
{
    HksGlobal* m_global;
};

class CodeGenerator
{
public:
    // One row of the expression table; 0x70 bytes wide.
    class ExpDescription
    {
    public:
        unsigned __int64 m_storage[14];
    };
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
public:
    ~HksDynamicDestructVector();
};

// src: PC_PDB_2019 0x141a49cf0
template <>
HksDynamicDestructVector<CodeGenerator::ExpDescription, 8, 2>::~HksDynamicDestructVector()
{
    typedef CodeGenerator::ExpDescription ExpDescription;

    if (this->m_bufferCurrentPlace != 0)
    {
        HksDynamicVector<ExpDescription, 8, 2>::Node* node = this->m_firstNode;
        ExpDescription* buffer = node->m_buffer;
        if (buffer != 0)
        {
            do
            {
                // Q14: keeps the end pointer read inside the loop, as the original does
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (buffer == node->m_buffer + 7)
                {
                    node = node->m_nextNode;
                    if (node != 0)
                    {
                        buffer = node->m_buffer;
                    }
                    else
                    {
                        buffer = 0;
                        node = 0;
                    }
                }
                else
                {
                    ++buffer;
                }
            }
            while (buffer != this->m_bufferNextPlace && buffer != 0);
        }
    }

    HksDynamicVector<ExpDescription, 8, 2>::Node* nextNode = this->m_firstNode->m_nextNode;
    while (nextNode != 0)
    {
        HksDynamicVector<ExpDescription, 8, 2>::Node* followingNode = nextNode->m_nextNode;
        FUN_141a064d0(&this->m_state->m_global->m_memory, nextNode, sizeof(*nextNode), Alloc_Dynamic_Buffer);
        nextNode = followingNode;
    }
}

}
}
}   // namespace f4m_141a49cf0

// @f4 0x141a49dc0
namespace f4m_141a49dc0 {
void FUN_141a064d0(__int64, __int64, int, int);
void FUN_141a4a9e0(__int64);

void FUN_141a49dc0(__int64 obj)
{
    __int64 ptr;
    __int64 index;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    if (*(__int64*)((char*)obj + 0x590) != 0) {
        ptr = *(__int64*)((char*)obj + 0x580);
        index = *(__int64*)((char*)ptr + 0x560);
        if (index != 0) {
            again:
            FUN_141a4a9e0(index);
            if (index == *(__int64*)((char*)ptr + 0x560) + 1032) {
                ptr = *(__int64*)((char*)ptr + 0x568);
                if (ptr != 0) {
                    index = *(__int64*)((char*)ptr + 0x560);
                    goto done;
                }
                index = 0;
                ptr = 0;
                goto done;
            }
            index += 344;
            done:
            if (index != *(__int64*)((char*)obj + 0x598)) {
                if (index != 0) goto again;
            }
        }
    }
    ptr2 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x580) + 0x568);
    if (ptr2 != 0) {
        do {
            ptr3 = *(__int64*)obj;
            ptr4 = *(__int64*)((char*)ptr2 + 0x568);
            FUN_141a064d0(*(__int64*)((char*)ptr3 + 0x10), ptr2, 1400, 33);
            ptr2 = ptr4;
        } while (ptr4 != 0);
    }
}
}   // namespace f4m_141a49dc0

// @f4 0x141a49ea0
namespace f4m_141a49ea0 {
struct Node_141a4a1a0;

struct Node_141a49ea0 {
    uint8_t unk00[0x7840];
    Node_141a49ea0* unk7840;
    Node_141a49ea0* unk7848;
};

struct Owner_141a49ea0 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root_141a49ea0 {
    Owner_141a49ea0* unk00;
    uint8_t unk08[0x7858];
    Node_141a49ea0* unk7860;
    uint8_t unk7868[0x8];
    Node_141a49ea0* unk7870;
    Node_141a49ea0* unk7878;
};

void FUN_141a26a80(Node_141a49ea0* node);
void FUN_141a064d0(void*,Node_141a4a1a0*,uint32_t,uint32_t);

void FUN_141a49ea0(Root_141a49ea0* root)
{
    if (root->unk7870) {
        Node_141a49ea0* container = root->unk7860;
        Node_141a49ea0* node = container->unk7840;
        while (node) {
            FUN_141a26a80(node);
            Node_141a49ea0* current = container->unk7840;
            if (node == (Node_141a49ea0*)((uint8_t*)current + 0x5a30)) {
                container = container->unk7848;
                if (container)
                    node = container->unk7840;
                else {
                    node = 0;
                    container = 0;
                }
            } else {
                node = (Node_141a49ea0*)((uint8_t*)node + 0x1e10);
            }
            if (node == root->unk7878)
                break;
            if (!node)
                break;
        }
    }

    Node_141a49ea0* node = root->unk7860->unk7848;
    while (node) {
        Node_141a49ea0* next = node->unk7848;
        FUN_141a064d0(root->unk00->unk10, (Node_141a4a1a0*)node, 0x7858, 0x21);
        node = next;
    }
}
}   // namespace f4m_141a49ea0

// @f4 0x141a49f80
namespace f4m_141a49f80 {

namespace hkbInternal { namespace hks {
enum AllocTypes { AllocType_21 = 0x21 };
class MemoryManager { public: void release(void*, unsigned __int64, AllocTypes); };
struct LoopState { unsigned char pad0[0x18]; };
struct Block { unsigned char pad0[0x60]; LoopState* data; Block* next; unsigned char pad70[8]; };
struct Owner { unsigned char pad0[0x10]; MemoryManager* manager; };
struct Vector { Owner* owner; unsigned char pad8[0x78]; Block* blocks; unsigned char pad88[8]; unsigned __int64 size; LoopState* end; };
}}

// src: PC_PDB_2019 0x141a49f80
void FUN_141a49f80(hkbInternal::hks::Vector* self)
{
    if (self->size != 0) {
        hkbInternal::hks::LoopState* current = self->blocks->data;
        hkbInternal::hks::Block* block = self->blocks;
        do {
            if (current == 0)
                break;
            if (current == block->data + 3) {
                block = block->next;
                if (block != 0) {
                    current = block->data;
                } else {
                    current = 0;
                    block = 0;
                }
            } else {
                current = current + 1;
            }
        } while (current != self->end && current != 0);
    }
    hkbInternal::hks::Block* blockToFree = self->blocks->next;
    if (blockToFree != 0) {
        do {
            hkbInternal::hks::Block* next = blockToFree->next;
            self->owner->manager->release(blockToFree, sizeof(hkbInternal::hks::Block), hkbInternal::hks::AllocType_21);
            blockToFree = next;
        } while (blockToFree != 0);
    }
}
}   // namespace f4m_141a49f80
