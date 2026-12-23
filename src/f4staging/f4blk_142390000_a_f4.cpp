// src/f4staging/f4blk_142390000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14239acb0
namespace f4m_14239acb0 {
namespace Scaleform { namespace Render {

struct Counted_14239acb0
{
    char pad00[8];
    int refs;                   // 0x08
};

namespace MatrixPoolImpl { struct DataHeader { void Release(); }; }

extern Counted_14239acb0* DAT_143873020;      // empty handle sentinel

struct Handle_14239acb0
{
    Counted_14239acb0** slot;

    Handle_14239acb0(const Handle_14239acb0& other) throw() : slot(other.slot)
    {
        if (slot != &DAT_143873020)
            ++(*slot)->refs;
    }
    ~Handle_14239acb0() throw()
    {
        if (slot != &DAT_143873020)
            ((MatrixPoolImpl::DataHeader*)*slot)->Release();
    }
};

class Node_14239acb0
{
public:
    virtual void v0();
    virtual int GetType();                  // slot 1
    Node_14239acb0* next;                   // 0x08
    char pad10[0x98 - 0x10];
    Handle_14239acb0 handle;                // 0x98
};

class TreeCacheNode
{
public:
    char pad00[0x38];
    Node_14239acb0* first;                  // 0x38
};

class BundleEntry
{
public:
    char pad00[0x38];
    TreeCacheNode* pSourceNode;             // 0x38
};

class Bundle
{
public:
    virtual void InsertEntry(unsigned __int64 index, BundleEntry* entry);
};

void FUN_14232d750(void* prim, unsigned __int64 index, const Handle_14239acb0* handle);

class BlendModeBundle : public Bundle
{
public:
    char pad08[0x38 - 0x08];
    char Prim[1];                           // 0x38

    virtual void InsertEntry(unsigned __int64 index, BundleEntry* entry);
};

// src: PC_PDB_2019 0x14239acb0
void BlendModeBundle::InsertEntry(unsigned __int64 index, BundleEntry* entry)
{
    Bundle::InsertEntry(index, entry);
    Node_14239acb0* node = entry->pSourceNode->first;
    while (node)
    {
        if (node->GetType() == 1)
            break;
        node = node->next;
    }
    Handle_14239acb0 handle(node->handle);
    FUN_14232d750(Prim, index, &handle);
}

}}
}   // namespace f4m_14239acb0

// @f4 0x14239ae00
namespace f4m_14239ae00 {
// src: PC_PDB_2019 0x14239ae00

namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
struct EntryHandle;
class HMatrix;
} } }

extern Scaleform::Render::MatrixPoolImpl::EntryHandle DAT_143873020;
void FUN_14232d750(void* prim, uint64_t index, const Scaleform::Render::MatrixPoolImpl::HMatrix& m);

namespace Scaleform { namespace Render {

class BundleEntry;
class Effect;
class TreeCacheNode;

namespace MatrixPoolImpl {

class DataHeader {
public:
    EntryHandle* pHandle;                // +0
    uint32_t RefCount;                   // +8
    void AddRef() { ++RefCount; }
    void Release();
};

struct EntryHandle {
    DataHeader* pHeader;                 // +0
    void AddRef() { pHeader->AddRef(); }
    void Release() { pHeader->Release(); }
};

class HMatrix {
    EntryHandle* pHandle;                // +0
public:
    HMatrix() : pHandle(0) {}
    HMatrix(const HMatrix& other) : pHandle(other.pHandle) {
        if (pHandle != &DAT_143873020)
            pHandle->AddRef();
    }
    ~HMatrix() {
        if (pHandle != &DAT_143873020)
            pHandle->Release();
    }
};

} // namespace MatrixPoolImpl

using MatrixPoolImpl::HMatrix;

class TreeCacheNode {
    uint8_t reserved[0x38];
public:
    Effect* Effects;                     // +0x38
};

class Effect {
public:
    virtual void EffectSlot0() = 0;      // vtable slot 0
    virtual int GetType() const = 0;     // vtable slot 1
    Effect* pNext;                       // +0x08
private:
    uint8_t reserved[0x90];              // up to +0xa0
public:
    HMatrix BoundsMatrix;                // +0xa0
};

class BundleEntry {
    uint8_t reserved[0x38];
public:
    TreeCacheNode* pSourceNode;          // +0x38
};

class Bundle {
public:
    virtual void InsertEntry(uint64_t index, BundleEntry* entry);
private:
    uint8_t reserved[0x30];
};

struct FilterPrimitive {
    uint8_t reserved[8];
};

class FilterBundle : public Bundle {
public:
    virtual void InsertEntry(uint64_t index, BundleEntry* entry);
    FilterPrimitive Prim;                // +0x38
};

void FilterBundle::InsertEntry(uint64_t index, BundleEntry* entry)
{
    Bundle::InsertEntry(index, entry);
    TreeCacheNode* source = entry->pSourceNode;
    Effect* effect = source->Effects;
    while (effect) {
        if (effect->GetType() == 3)
            break;
        effect = effect->pNext;
    }
    HMatrix matrix(effect->BoundsMatrix);
    FUN_14232d750(&Prim, index, matrix);
}

} } // namespace Scaleform::Render
}   // namespace f4m_14239ae00
