// src/f4staging/f4blk_141930000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419372e0
namespace f4m_1419372e0 {
// src: PC_PDB_2019 0x1419372e0

struct hkStringMapOperations
{
};

// String hash map header: 0x18 bytes, constructor takes the operations by value.
struct StringHashMap
{
    void* m_elem;      // 0x00
    int m_numElems;    // 0x08
    int m_hashMod;     // 0x0c
    int m_pad10;       // 0x10
    int m_pad14;       // 0x14
};

// Integer multi map: 0x10 bytes.
struct IntMultiMap
{
    void* m_elem;    // 0x00
    int m_numElems;  // 0x08
    int m_hashMod;   // 0x0c
};

// Fixed-size element pool. alloc() is the inline fast path the ctor uses.
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };

    void* alloc()
    {
        if (m_free != 0)
        {
            --m_numFreeElements;
            Element* data = m_free;
            m_free = m_free->m_next;
            return data;
        }
        if (m_top >= m_blockEnd)
        {
            return addSpace();
        }
        --m_numFreeElements;
        void* data = m_top;
        m_top += m_elementSize;
        return data;
    }

protected:
    void* addSpace();

private:
    Element* m_free;                      // 0x00
    unsigned __int64 m_elementSize;       // 0x08
    void* m_lastIncrementalBlock;         // 0x10
    void* m_activeBlocks;                 // 0x18
    void* m_freeBlocks;                   // 0x20
    unsigned __int64 m_blockSize;         // 0x28
    unsigned __int64 m_align;             // 0x30
    unsigned __int64 m_numBlockElements;  // 0x38
    unsigned char* m_top;                 // 0x40
    unsigned char* m_blockEnd;            // 0x48
    void* m_elementAllocator;             // 0x50
    void* m_blockAllocator;               // 0x58
    unsigned __int64 m_totalNumElements;  // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
};

extern "C" void FUN_1417c88c0(void* map, hkStringMapOperations operations);
extern "C" void FUN_1419ea2b0(void* map);
extern "C" void FUN_1416550c0(void* dst, int fill, unsigned __int64 count);
extern "C" void FUN_1419eae20(void* map, unsigned int key, void* value);
extern "C" void FUN_1419e8d00(void* freeList, unsigned __int64 elementSize,
                              unsigned __int64 alignment, unsigned __int64 blockSize,
                              void* elementAllocator, void* blockAllocator);
extern "C" void* FUN_1419e9450(hkFreeList* freeList);

class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID = 0,
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6
    };

    struct Type
    {
        int m_subType;      // 0x00
        Type* m_parent;     // 0x08
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;          // 0x10

        unsigned int calcHash() const;
    };

    hkTypeManager();
    Type* _addBuiltIn(SubType subType);

private:
    Type* m_homogenousClass;       // 0x10
    Type* m_builtInTypes[10];      // 0x18
    StringHashMap m_classMap;      // 0x68
    IntMultiMap m_typeMultiMap;    // 0x80
    hkFreeList m_typeFreeList;     // 0x90
};

hkTypeManager::hkTypeManager()
{
    FUN_1417c88c0(&m_classMap, hkStringMapOperations());
    FUN_1419ea2b0(&m_typeMultiMap);
    FUN_1419e8d00(&m_typeFreeList, 0x18, 8, 0x800, 0, 0);

    FUN_1416550c0(m_builtInTypes, 0, 0x50);

    _addBuiltIn(SUB_TYPE_VOID);
    _addBuiltIn(SUB_TYPE_INT);
    _addBuiltIn(SUB_TYPE_REAL);
    _addBuiltIn(SUB_TYPE_CSTRING);
    _addBuiltIn(SUB_TYPE_BYTE);

    Type* homogenous = static_cast<Type*>(m_typeFreeList.alloc());
    homogenous->m_subType = SUB_TYPE_CLASS;
    homogenous->m_parent = 0;
    homogenous->m_extra.m_name = 0;

    unsigned int hash = homogenous->calcHash();
    FUN_1419eae20(&m_typeMultiMap, hash, homogenous);
    m_homogenousClass = homogenous;
}
}   // namespace f4m_1419372e0
