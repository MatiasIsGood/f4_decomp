// src/f4staging/f4blk_141a40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a4d000
namespace f4m_141a4d000 {
struct TreeNode_141a4d000
{
    uint64_t key;        
    TreeNode_141a4d000* left;      
    TreeNode_141a4d000* right;     
};

bool FUN_141a4d000(TreeNode_141a4d000* node, uint64_t key)
{
    for (;;)
    {
        uint64_t nodeKey = node->key;
        if (key < nodeKey)
        {
            TreeNode_141a4d000* left = node->left;
            if (left != 0)
            {
                node = left;
                continue;
            }
        }
        if (key > nodeKey)
        {
            TreeNode_141a4d000* right = node->right;
            if (right != 0)
            {
                node = right;
                continue;
            }
        }
        break;
    }
    return key == node->key;
}
}   // namespace f4m_141a4d000

// @f4 0x141a4d040
namespace f4m_141a4d040 {
struct HksDynVecCopy_141a4d040 {
    struct Block {
        uint32_t items[256];
        uint32_t* begin;
        Block* next;
        Block* prev;
    };

    void* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    uint32_t* cur;
    uint32_t* end;
    uint32_t size;
    uint32_t capacity;

    void copyOut(uint32_t* dst, size_t maxCount);
};

// src: PC_PDB_2019 0x141a4d040
void HksDynVecCopy_141a4d040::copyOut(uint32_t* dst, size_t) {
    uint32_t total = size;
    Block* blk = firstBlock;
    uint32_t copied = 0;
    while (total - copied > 256U) {
        memcpy(&dst[copied], blk->begin, 256U * sizeof(uint32_t));
        blk = blk->next;
        copied += 256U;
    }
    memcpy(&dst[copied], blk->begin, static_cast<size_t>(total - copied) * sizeof(uint32_t));
}
}   // namespace f4m_141a4d040

// @f4 0x141a4d1e0
namespace f4m_141a4d1e0 {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        unsigned int t;
        union
        {
            void*  ptr;
            double number;
        } v;
    };

    namespace hks
    {
        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T     m_data[N];
                T*    m_items;
                Node* m_next;
                Node* m_prev;
            };

            // Copies all elements to dst, one node at a time.
            // src: PC_PDB_2019 0x141a4d1e0
            void copyOut(T* dst, unsigned __int64 dstSize)
            {
                unsigned int size = m_size;
                Node* node = m_firstNode;
                unsigned int i = 0;
                for (; size - i > N; i += N)
                {
                    memcpy(dst + i, node->m_items, N * sizeof(T));
                    node = node->m_next;
                }
                memcpy(dst + i, node->m_items, (size - i) * sizeof(T));
            }

            lua_State* m_state;
            Node       m_stackNode;
            Node*      m_firstNode;
            Node*      m_currentNode;
            T*         m_bufferCurrentPlace;
            T*         m_bufferNextPlace;
            unsigned   m_size;
            unsigned   m_storageSize;
        };

        template void HksDynamicVector<HksObject, 32, 2>::copyOut(HksObject* dst, unsigned __int64 dstSize);
    }
}
}   // namespace f4m_141a4d1e0

// @f4 0x141a4d2e0
namespace f4m_141a4d2e0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct InternString;

        class Method
        {
        public:
            struct LocalInfo
            {
                InternString* m_name;
                int           m_startPc;
                int           m_endPc;
            };
        };
    }

    namespace hks
    {
        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T     m_data[N];
                T*    m_items;
                Node* m_next;
                Node* m_prev;
            };

            // Copies all elements to dst, one node at a time.
            // src: PC_PDB_2019 0x141a4d2e0
            void copyOut(T* dst, unsigned __int64 dstSize)
            {
                unsigned int size = m_size;
                Node* node = m_firstNode;
                unsigned int i = 0;
                for (; size - i > N; i += N)
                {
                    memcpy(dst + i, node->m_items, N * sizeof(T));
                    node = node->m_next;
                }
                memcpy(dst + i, node->m_items, (size - i) * sizeof(T));
            }

            lua_State* m_state;
            Node       m_stackNode;
            Node*      m_firstNode;
            Node*      m_currentNode;
            T*         m_bufferCurrentPlace;
            T*         m_bufferNextPlace;
            unsigned   m_size;
            unsigned   m_storageSize;
        };

        template void HksDynamicVector<Method::LocalInfo, 16, 2>::copyOut(Method::LocalInfo* dst, unsigned __int64 dstSize);
    }
}
}   // namespace f4m_141a4d2e0

// @f4 0x141a4d3e0
namespace f4m_141a4d3e0 {
struct HksDynVecCopy_141a4d3e0 {
    struct Block {
        uint32_t items[256];
        uint32_t* begin;
        Block* next;
        Block* prev;
    };

    void* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    uint32_t* cur;
    uint32_t* end;
    uint32_t size;
    uint32_t capacity;

    void copyOut(uint32_t* dst, size_t maxCount);
};

// src: PC_PDB_2019 0x141a4d3e0
void HksDynVecCopy_141a4d3e0::copyOut(uint32_t* dst, size_t) {
    uint32_t total = size;
    Block* blk = firstBlock;
    uint32_t copied = 0;
    while (total - copied > 256U) {
        memcpy(&dst[copied], blk->begin, 256U * sizeof(uint32_t));
        blk = blk->next;
        copied += 256U;
    }
    memcpy(&dst[copied], blk->begin, static_cast<size_t>(total - copied) * sizeof(uint32_t));
}
}   // namespace f4m_141a4d3e0

// @f4 0x141a4d590
namespace f4m_141a4d590 {
// src: PC_PDB_2019 0x141a4d590
namespace hkbInternal { namespace hks {

struct HksObject
{
    unsigned int t;
    unsigned int pad;
    void* v;
};

inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == 0; }

struct HashTable
{
    char pad[0x28];
    HksObject* m_array;          // +0x28
    unsigned int m_arraySize;    // +0x30
protected:
    unsigned int countArrayKeys(unsigned int* const slicedIntCount);
};

unsigned int HashTable::countArrayKeys(unsigned int* const slicedIntCount)
{
    unsigned int lg;
    unsigned int ttlg;
    unsigned int ause = 0;
    unsigned int i = 1;
    for (lg = 0, ttlg = 1; lg < 24; lg++, ttlg *= 2)
    {
        unsigned int lc = 0;
        unsigned int lim = ttlg;
        if (lim > m_arraySize)
        {
            lim = m_arraySize;
            if (i > lim)
                break;
        }
        for (; i <= lim; i++)
        {
            if (!hks_obj_isnil(m_array[i - 1]))
                lc++;
        }
        slicedIntCount[lg] += lc;
        ause += lc;
    }
    return ause;
}

} }
}   // namespace f4m_141a4d590

// @f4 0x141a4d710
namespace f4m_141a4d710 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4d710 {
    uint8_t data[0x4];
};

struct HksDynVec_141a4d710 {
    struct Block {
        Elem_141a4d710 items[256];
        Elem_141a4d710* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4d710* cur;
    Elem_141a4d710* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d710
void HksDynVec_141a4d710::decrement() {
    Block* blk = curBlock;
    Elem_141a4d710* p = cur;
    Elem_141a4d710* base = blk->begin;
    if (p > base && p < base + 256) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4d710* prevEnd = prev->begin + 255;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 255 == p) {
        cur = p - 1;
        end = prev->begin + 255;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 256;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4d710

// @f4 0x141a4d880
namespace f4m_141a4d880 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4d880 {
    uint8_t data[0x658];
};

struct HksDynVec_141a4d880 {
    struct Block {
        Elem_141a4d880 items[4];
        Elem_141a4d880* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4d880* cur;
    Elem_141a4d880* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d880
void HksDynVec_141a4d880::decrement() {
    Block* blk = curBlock;
    Elem_141a4d880* p = cur;
    Elem_141a4d880* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4d880* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 1) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4d880

// @f4 0x141a4d9f0
namespace f4m_141a4d9f0 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4d9f0 {
    uint8_t data[0x4];
};

struct HksDynVec_141a4d9f0 {
    struct Block {
        Elem_141a4d9f0 items[256];
        Elem_141a4d9f0* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4d9f0* cur;
    Elem_141a4d9f0* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d9f0
void HksDynVec_141a4d9f0::decrement() {
    Block* blk = curBlock;
    Elem_141a4d9f0* p = cur;
    Elem_141a4d9f0* base = blk->begin;
    if (p > base && p < base + 256) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4d9f0* prevEnd = prev->begin + 255;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 255 == p) {
        cur = p - 1;
        end = prev->begin + 255;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 256;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4d9f0

// @f4 0x141a4db60
namespace f4m_141a4db60 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4db60 {
    uint8_t data[0x10];
};

struct HksDynVec_141a4db60 {
    struct Block {
        Elem_141a4db60 items[16];
        Elem_141a4db60* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4db60* cur;
    Elem_141a4db60* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4db60
void HksDynVec_141a4db60::decrement() {
    Block* blk = curBlock;
    Elem_141a4db60* p = cur;
    Elem_141a4db60* base = blk->begin;
    if (p > base && p < base + 16) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4db60* prevEnd = prev->begin + 15;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 15 == p) {
        cur = p - 1;
        end = prev->begin + 15;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 16;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4db60

// @f4 0x141a4dcc0
namespace f4m_141a4dcc0 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4dcc0 {
    uint8_t data[0x110];
};

struct HksDynVec_141a4dcc0 {
    struct Block {
        Elem_141a4dcc0 items[4];
        Elem_141a4dcc0* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4dcc0* cur;
    Elem_141a4dcc0* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4dcc0
void HksDynVec_141a4dcc0::decrement() {
    Block* blk = curBlock;
    Elem_141a4dcc0* p = cur;
    Elem_141a4dcc0* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4dcc0* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4dcc0

// @f4 0x141a4de30
namespace f4m_141a4de30 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4de30 {
    uint8_t data[0x70];
};

struct HksDynVec_141a4de30 {
    struct Block {
        Elem_141a4de30 items[4];
        Elem_141a4de30* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4de30* cur;
    Elem_141a4de30* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4de30
void HksDynVec_141a4de30::decrement() {
    Block* blk = curBlock;
    Elem_141a4de30* p = cur;
    Elem_141a4de30* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4de30* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4de30

// @f4 0x141a4df90
namespace f4m_141a4df90 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4df90 {
    uint8_t data[0x70];
};

struct HksDynVec_141a4df90 {
    struct Block {
        Elem_141a4df90 items[8];
        Elem_141a4df90* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4df90* cur;
    Elem_141a4df90* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4df90
void HksDynVec_141a4df90::decrement() {
    Block* blk = curBlock;
    Elem_141a4df90* p = cur;
    Elem_141a4df90* base = blk->begin;
    if (p > base && p < base + 8) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4df90* prevEnd = prev->begin + 7;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 7 == p) {
        cur = p - 1;
        end = prev->begin + 7;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 8;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4df90
