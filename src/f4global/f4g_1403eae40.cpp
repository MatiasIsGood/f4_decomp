#include <memory>
#include <intrin.h>

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);
extern void FUN_1403e7410(void*);

class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* data;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        FUN_1403e7410(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
};
}

// src: PC_PDB_2019 0x1403eae40
template void std::unique_ptr<QueuedNodeAttaches>::_Delete();

