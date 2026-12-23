// src/f4staging/f4blk_141cc0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x141cc4270
namespace f4m_141cc4270 {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock DAT_146098d48;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    template<class A, class B, class C> void Add(A first, B second, C third) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(first, second, third);
    }
};

class NiObject {
public:
    virtual ~NiObject();
    uint32_t refCount;
};

class BSIOStreamTraits {
public:
    unsigned int Read(void* buffer, unsigned int bytes);
};
class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, BSIStream*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int, BSTArrayHeapAllocator>* handles;

        GroupAttachTask(BSMultiStreamInstanceTriShape* s, InstanceGroup* g, BSTArray<unsigned int, BSTArrayHeapAllocator>* h) :
            shape(s), group(g), handles(h) {}
    };
    void AddGroupQueued(BSIStream* apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> DAT_146098d30;

// src: PC_PDB_2019 0x141cc4270
void BSMultiStreamInstanceTriShape::AddGroupQueued(BSIStream* apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    GroupHeader gh;
    apIStream->traits.Read(&gh, sizeof(gh));
    InstanceGroup* group = new InstanceGroup(gh.BoundCenter, gh.BoundExtent, true, gh.uiTriangleCount,
        gh.uiInstanceCount, apIStream, gh.uiFloatsPerInstance);
    DAT_146098d48.Lock();
    DAT_146098d30.Add(this, group, &arHandles);
    flags |= 0x800;
    worldBound.radius = 1.0f;
    DAT_146098d48.Unlock();
}
}   // namespace f4m_141cc4270

// @f4 0x141cc4d30
namespace f4m_141cc4d30 {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};

extern "C" unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" LONG DAT_145c08e70;
class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class NiRefObject {
public:
    virtual ~NiRefObject() { InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis();
    unsigned int refCount;
};
class BSMultiBoundShape : public NiRefObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) float center[3];
    __declspec(align(16)) float halfExtents[3];
};

struct InstanceRenderer;
struct InstanceRendererVTable {
    void* earlierMethods[41];
    void (*releaseVertexStream)(InstanceRenderer*, void*);
};
struct InstanceRenderer { InstanceRendererVTable* vtable; };
extern "C" InstanceRenderer* DAT_145c08f08;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
    void RemoveAt(unsigned int i) {
        unsigned int tail = this->size - i - 1;
        unsigned int moveCount = tail < 1 ? tail : 1;
        this->MoveItems(this->data, i, this->size - moveCount, moveCount, sizeof(T));
        --this->size;
    }
};

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        ~InstanceGroup() { DAT_145c08f08->vtable->releaseVertexStream(DAT_145c08f08, pVertexStream); }
        static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int>* handles;
    };
    static void RemoveFromGroupAttachQueue(BSTArray<unsigned int>* apHandles);
};
extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask> DAT_146098d30;
extern "C" BSNonReentrantSpinLock DAT_146098d48;

// src: PC_PDB_2019 0x141cc4d30
void BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue(BSTArray<unsigned int>* apHandles)
{
    DAT_146098d48.Lock();
    for (unsigned int i = 0; i < DAT_146098d30.size; ++i) {
        GroupAttachTask& task = DAT_146098d30[i];
        if (apHandles == task.handles) {
            delete task.group;
            DAT_146098d30.RemoveAt(i);
            --i;
        }
    }
    DAT_146098d48.Unlock();
}
}   // namespace f4m_141cc4d30
