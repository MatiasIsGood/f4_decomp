// src/f4staging/f4blk_140640000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1406473e0
namespace f4m_1406473e0 {
class MemoryManager {
public:
    void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class NiNode;
struct NodeMethods {
    void *objectMethods[58];
    void (*AttachChild)(NiNode *, NiNode *, bool);
};
class __declspec(align(16)) NiNode {
public:
    NiNode(unsigned);
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    char objectState[252];
    unsigned __int64 flags;
    char children[48];
    static void *operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 16, true);
    }
    static void operator delete(void *);
    void AttachChild(NiNode *child) {
        (*reinterpret_cast<NodeMethods **>(this))->AttachChild(this, child, true);
    }
};
class NiBillboardNode : public NiNode {
public:
    unsigned short mode;
    void SetMode(unsigned short value) { mode &= ~7; mode |= value; }
    NiBillboardNode() : NiNode(0), mode(1) {}
};
template<class T>
class NiPointer {
public:
    T *ptr;
    NiPointer &operator=(T *next) {
        T *old = ptr;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) {
                unsigned newRefCount = _InterlockedDecrement(&old->refCount);
                if (!newRefCount) old->DeleteThis();
            }
        }
        return *this;
    }
};
class Moon {
public:
    void *skyMethods;
    NiPointer<NiNode> spRoot;
    NiPointer<NiBillboardNode> spMoonBaseNode;
    NiPointer<NiNode> spMoonNode, spShadowNode;
    void Init(NiNode *apSkyRoot);
};
extern void FUN_140658c10(Moon *, NiNode *);
extern void FUN_140647620(Moon *);

// src: PC_PDB_2019 0x1406473e0
void Moon::Init(NiNode *apSkyRoot)
{
    MemoryContext context(90);
    FUN_140658c10(this, apSkyRoot);
    spMoonNode = new NiNode(0);
    spShadowNode = new NiNode(0);
    spMoonNode.ptr->flags |= 2;
    spShadowNode.ptr->flags |= 2;
    spMoonBaseNode = new NiBillboardNode();
    spMoonBaseNode.ptr->flags |= 2;
    spMoonBaseNode.ptr->SetMode(4);
    spRoot.ptr->AttachChild(spMoonBaseNode.ptr);
    spMoonBaseNode.ptr->AttachChild(spShadowNode.ptr);
    spMoonBaseNode.ptr->AttachChild(spMoonNode.ptr);
    FUN_140647620(this);
}
}   // namespace f4m_1406473e0
