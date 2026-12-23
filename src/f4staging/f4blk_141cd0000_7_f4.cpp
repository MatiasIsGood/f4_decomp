// src/f4staging/f4blk_141cd0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141cd7060
namespace f4m_141cd7060 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement((long*)&uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t uiRefCount;
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class BSValueNode : public NiNode {};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }

    T* pObject;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType();

        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

extern "C" ModelDB* DAT_1458cd0a0;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };

    template <>
    inline RHandleType<ModelEntry, ModelDB>::~RHandleType() {
        ModelEntry* pEntry = this->pEntry;
        if (pEntry) {
            ModelDB* pDB = DAT_1458cd0a0;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pEntry);
            }
        }
    }
}

class BSParticleSystemManager {
public:
    class QueuedMPS {
    public:
        ~QueuedMPS();

        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> pEmitters;
        BSResource::RHandleType<ModelEntry, ModelDB> Handle;
        NiPointer<BSValueNode> spValueNode;
        uint32_t uiParticleCap;
        uint32_t uiIndex;
        bool bAlwaysLoaded;
    };
};

// src: PC_PDB_2019 0x141cd7060
BSParticleSystemManager::QueuedMPS::~QueuedMPS() {
}
}   // namespace f4m_141cd7060

// @f4 0x141cd7b20
namespace f4m_141cd7b20 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

namespace BSGraphics
{
class StructuredBuffer;
class ByteBuffer;

class Renderer
{
public:
    void IncRef(StructuredBuffer* buffer);
    void IncRef(ByteBuffer* buffer);
};
}

extern BSGraphics::Renderer DAT_1461e0900;

class BSTriShape : public NiObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    __declspec(nothrow) BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char shapeData[368 - 16];
};

class __declspec(align(16)) BSMergeInstancedTriShape : public BSTriShape
{
public:
    BSMergeInstancedTriShape()
        : pShapeDataBuffer(nullptr), pLookupTableBuffer(nullptr)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    BSGraphics::StructuredBuffer* pShapeDataBuffer;
    BSGraphics::ByteBuffer* pLookupTableBuffer;
    unsigned int pVertexShaderConstants[8];
    unsigned int NumberOfPrimitivesInLodLevelA[3];
};

static_assert(sizeof(BSMergeInstancedTriShape) == 432, "layout");

// src: PC_PDB_2019 0x141cd7b20
NiObject* BSMergeInstancedTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSMergeInstancedTriShape* clone = new BSMergeInstancedTriShape;
    BSTriShape::CopyMembers(clone, kCloning);
    if (pShapeDataBuffer)
    {
        DAT_1461e0900.IncRef(pShapeDataBuffer);
        clone->pShapeDataBuffer = pShapeDataBuffer;
    }
    if (pLookupTableBuffer)
    {
        DAT_1461e0900.IncRef(pLookupTableBuffer);
        clone->pLookupTableBuffer = pLookupTableBuffer;
    }
    return clone;
}
}   // namespace f4m_141cd7b20

// @f4 0x141cd7d30
namespace f4m_141cd7d30 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class BSTriShape : public NiObject {
public:
    // BSTriShape::BSTriShape  // src: PC_PDB_2019 0x141bb6640
    BSTriShape();
    uint8_t pad010[0x160];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSMergeInstancedTriShape : public BSTriShape {
public:
    BSMergeInstancedTriShape() : field170(0), field178(0) {}
    static NiObject* CreateObject();

    void* field170;  // src: reasoned (+0x170)
    void* field178;  // src: reasoned (+0x178)
    uint64_t unk180;  // src: reasoned (not set by the constructor)
    uint64_t unk188;  // src: reasoned (not set by the constructor)
    uint64_t unk190;  // src: reasoned (not set by the constructor)
    uint64_t unk198;  // src: reasoned (not set by the constructor)
    uint64_t unk1a0;  // src: reasoned (not set by the constructor)
    uint64_t unk1a8;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141cd7d30
NiObject* BSMergeInstancedTriShape::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSMergeInstancedTriShape), 0x10, true);
    if (memory) {
        return new (memory) BSMergeInstancedTriShape;
    }
    return 0;
}
}   // namespace f4m_141cd7d30
