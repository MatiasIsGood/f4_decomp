// src/f4staging/f4blk_142870000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14287e860
namespace f4m_14287e860 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();
extern void FUN_141b16b20(void*) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 30; }
    ~RenderHeapScope() { DAT_146a8c9c0 = previous; }
};
inline void FreeRenderMemory(void *memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}
struct BSRenderPass;
struct PassGroup {
    BSRenderPass *passHead;
    unsigned passEnum;
    unsigned short nextPassGroup, commandBufferPasses;
};
struct CommandBufferEntry { void *data; unsigned __int64 groupAndPass; };
template<class T> struct PassIterator {
         T *ptr;
         PassIterator(T *p): ptr(p) {}
         
         T &operator*() const {return *ptr;}
         PassIterator &operator++(){++ptr; return *this;}
         bool operator!=(const PassIterator &other) const {return ptr!=other.ptr;}
     };
template<class T> struct PassArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool empty() const { return count.size == 0; }
    PassIterator<T> begin() const { return empty() ? 0 : static_cast<T*>(storage.data); }
    PassIterator<T> end() const { return empty() ? 0 : static_cast<T*>(storage.data) + count.size; }
    ~PassArray() throw() {
        if (storage.data) {
            storage.Deallocate();
            count.size = 0;
        }
        FUN_141b10fc0(&count);
        FUN_141b11250(&storage);
    }
};
struct PassMap {
    void *allocator, *entries;
    unsigned capacity, mask, freeCount, freeIndex;
    ~PassMap() throw() { FUN_141b16b20(entries); }
};
class BSBatchRenderer;
struct GeometryGroup {
    BSBatchRenderer *renderer;
    BSRenderPass *head, *tail;
    float depth;
    unsigned count;
    unsigned char flags, group;
    ~GeometryGroup() throw();
    static void operator delete(void *p) { FreeRenderMemory(p); }
    static void operator delete[](void *p) { FreeRenderMemory(p); }
};
struct PassRange { unsigned first, last; };
class BSBatchRenderer {
public:
    virtual ~BSBatchRenderer() throw();
    PassArray<PassGroup> passes[13];
    PassMap indices[13];
    PassRange ranges[13];
    unsigned currentFirstPass, currentLastPass;
    bool autoClear;
    GeometryGroup *groups[23], *alphaGroup;
    unsigned alphaCount;
    GeometryGroup *alphaGroups;
    PassArray<CommandBufferEntry> pending;
    PassMap pendingIndex;
    CommandBufferEntry *current, *head, **tail;
    unsigned frame;
};
inline GeometryGroup::~GeometryGroup() throw() {
    if (renderer) {
        delete renderer;
        renderer = 0;
    }
}
// src: RTTI and the geometry group and pass-array layout.
BSBatchRenderer::~BSBatchRenderer() throw() {
    RenderHeapScope heap;
    {
        RenderHeapScope clearHeap;
        for (unsigned index = 0; index < 13; ++index) {
            for (PassGroup &entry : passes[index])
                entry.passHead = 0;
            ranges[index].last = 0xffff;
            ranges[index].first = 0xffff;
        }
    }
    for (unsigned i = 0; i < 23; ++i)
        delete groups[i];
    delete alphaGroup;
    delete[] alphaGroups;
    for (CommandBufferEntry &entry : pending) {
        if (entry.data)
            FreeRenderMemory(entry.data);
    }
}
}   // namespace f4m_14287e860
