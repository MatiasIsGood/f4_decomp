// src/f4staging/f4blk_140680000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140689260
namespace f4m_140689260 {
class BSEventFlag;
class BSFixedString;

// src: PDB 1.10.155 (class, members, methods, virtual slots and parameter names of the stream stand-ins)
namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
    enum SeekMode
    {
    };
    class Location;
    class AsyncStream;
    class ICacheDriveOp;
    struct Info;
}

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr)
    {
        if (apPtr)
            apPtr->DecRef();
    }
};

// src: PDB 1.10.155 (the Acquire body over the stream's IncRef)
template <class T>
T* BSTSmartPointerIntrusiveRefCount<T>::Acquire(T* apPtr)
{
    if (apPtr)
        apPtr->IncRef();
    return apPtr;
}

// src: PDB 1.10.155 (class template BSTSmartPointer, member pPtr, the copy constructor, the destructor, operator-> and operator bool)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefManager<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155 (class StreamBase, uiTotalSize and uiFlags at their offsets, the virtual slots, Open, Close, the accessors and the reference count and flag helpers; the size, 0x10)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);

        ErrorCode Open(bool abBuffered, bool abFullReadHint)
        {
            if (abBuffered)
                OrUserFlags(0x2);
            if (abFullReadHint)
                OrUserFlags(0x8);
            return DoOpen();
        }

        void Close()
        {
            AndUserFlags(0xfffffff1);
            DoClose();
        }

        unsigned int QTotalSize() const { return uiTotalSize; }
        unsigned int QFlags() const { return uiFlags; }
        unsigned int QWritable() const { return uiFlags & 1; }

        unsigned int IncRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags + 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            unsigned int uiRefCount = uiNewFlags & 0xFFFFF000;
            if (uiRefCount == 0)
                delete this;
            return uiRefCount;
        }

        void OrUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags | auiMask, uiOldFlags) != uiOldFlags);
        }

        void AndUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags & auiMask, uiOldFlags) != uiOldFlags);
        }

    protected:
        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155 (class Stream, its base, the virtual slots with their parameters and Read; the size, 0x10)
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
        virtual ErrorCode DoRead(void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        virtual ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoSeek(__int64, SeekMode, unsigned __int64&) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, BSEventFlag*) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int*, unsigned int, BSEventFlag*) const;
        virtual ErrorCode DoPrefetchAll(unsigned int) const;
        virtual bool DoGetName(BSFixedString&) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream>&) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp>&, const char*) const;
        virtual bool DoGetIsFromArchive() const;

        ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
        {
            return DoRead(apBuffer, auiBytes, auiRead);
        }
    };

    ErrorCode GetOrCreateStream(const char* apFilename, BSTSmartPointer<Stream>& arspStream, bool abNoWait, Location* apLocation);
}

// src: PC_PDB_2019 0x140689260 (function name, parameters and locals)
namespace BSFaceGenUtils
{
void LoadRawTextureBuffer(char* apBuffer, char* apFilename, unsigned int auiWidth, unsigned int auiHeight, unsigned int auiHeaderSize)
{
    if (apBuffer == 0)
        return;
    unsigned int uiRequestedSize = auiHeaderSize + auiWidth * auiHeight * 3;
    BSTSmartPointer<BSResource::Stream> spmyStream;
    unsigned __int64 uiread;
    BSResource::GetOrCreateStream(apFilename, spmyStream, false, 0);
    if (spmyStream && spmyStream->Open(false, true) == BSResource::EC_NONE)
    {
        unsigned __int64 uiTotalSize = spmyStream->QTotalSize(); // Q14: the stream total size, kept for the bytes (the PDB lists no such local; read at its two uses instead, the target DIFFERs)
        if (uiTotalSize <= uiRequestedSize + 0x104 && !spmyStream->QWritable())
            spmyStream->Read(apBuffer, uiTotalSize, uiread);
        spmyStream->Close();
    }
}
}
}   // namespace f4m_140689260

// @f4 0x140689710
namespace f4m_140689710 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* buffer;
    };

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern const NiPoint3 DAT_145c08da0; // Zero translation.

class NiBound {
public:
    void ComputeFromData(int count, const NiPoint3* points);

    NiPoint3 center;
    float radius;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), context(nullptr), state(0), updateState(0) {}

    float time;
    void* context;
    union {
        uint64_t state;
        struct {
            unsigned int flags;
            unsigned int geometryCount;
        } traversal;
    };
    unsigned int updateState;
};

namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;

class TriShape {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    uint64_t vertexDesc;
    VertexBuffer* vertexBuffer;
    IndexBuffer* indexBuffer;
    const void* rawVertexData;
    const uint16_t* rawIndexData;
};

class Renderer {
public:
    void IncRef(IndexBuffer* buffer);
    void IncRef(VertexBuffer* buffer);
};

namespace Utility {
void ConvertHALFToNiPoint3Stream(const uint16_t* input, NiPoint3* output, unsigned int count, unsigned int stride);
}
}

extern BSGraphics::Renderer DAT_1461e0900;

namespace BSSkin {
class Instance;
}

class BSShaderProperty {
public:
    enum { kSkinned = 1 };
    void SetFlag(unsigned int flag, bool enable);
};

class NiAVObject;
class BSGeometry;
class BSDynamicTriShape;

struct SceneObjectDispatch {
    void (*objectMethods[10])();
    BSGeometry* (*asGeometry)(NiAVObject*);
    BSDynamicTriShape* (*asDynamicTriShape)(NiAVObject*);
    void (*sceneMethods[39])();
    void (*updateWorldBound)(NiAVObject*);
};

class NiAVObject {
public:
    BSGeometry* AsGeometry() { return dispatch->asGeometry(this); }
    BSDynamicTriShape* AsDynamicTriShape() { return dispatch->asDynamicTriShape(this); }
    void UpdateWorldBound() { dispatch->updateWorldBound(this); }
    void Update(NiUpdateData& data);

    const SceneObjectDispatch* dispatch;
    char namedObjectAndLocalRotation[0x58];
    NiPoint3 localTranslation;
    char localScaleAndSceneState[0xb4];
};

struct SceneChildArray {
    const void* dispatch;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growth;
};

class BSFaceGenNiNode : public NiAVObject {
public:
    SceneChildArray children;
};

class BSGeometry : public NiAVObject {
public:
    void SetSkinInstance(BSSkin::Instance* skin);
    uint64_t GetVertexDesc() const;

    NiBound modelBound;
    const void* effectProperty;
    BSShaderProperty* shaderProperty;
    BSSkin::Instance* skinInstance;
    BSGraphics::TriShape* rendererData;
    uint64_t vertexDesc;
};

class BSDynamicTriShape : public BSGeometry {
public:
    uint32_t triangleCount;
    char shapeData[8];
    uint16_t vertexCount;
};

void FUN_141bb15e0(BSGeometry* geometry, BSGraphics::TriShape* data); // Sets renderer data and synchronizes its descriptor.
void FUN_141bb1600(BSGeometry* geometry, uint64_t vertexDesc); // Sets the geometry and renderer vertex descriptors.
void* FUN_141bc3460(BSDynamicTriShape* shape); // Locks and returns the dynamic vertex data.

namespace BSFaceGenUtils {
// src: shared symbol map
void RemoveSkinInstances(BSFaceGenNiNode* faceNode)
{
    const uint64_t skinnedVertexFlag = UINT64_C(1) << 50;
    for (unsigned int index = 0; index < faceNode->children.size; ++index) {
        NiAVObject* child = faceNode->children.data[index];
        if (!child) {
            continue;
        }
        BSGeometry* geometry = child->AsGeometry();
        if (!geometry) {
            continue;
        }

        if (geometry->skinInstance) {
            geometry->SetSkinInstance(nullptr);
            geometry->shaderProperty->SetFlag(BSShaderProperty::kSkinned, false);

            const BSGraphics::TriShape* oldData = geometry->rendererData;
            BSGraphics::TriShape* newData = new BSGraphics::TriShape(*oldData);
            DAT_1461e0900.IncRef(newData->indexBuffer);
            DAT_1461e0900.IncRef(newData->vertexBuffer);
            FUN_141bb15e0(geometry, nullptr);
            FUN_141bb15e0(geometry, newData);
            FUN_141bb1600(geometry, geometry->GetVertexDesc() & ~skinnedVertexFlag);
        }

        if (BSDynamicTriShape* shape = geometry->AsDynamicTriShape()) {
            const uint16_t* vertices = static_cast<const uint16_t*>(FUN_141bc3460(shape));
            const unsigned int stride = static_cast<unsigned int>(shape->vertexDesc >> 2) & 0x3c;
            MemoryManager::AutoScrapBuffer scratch(sizeof(NiPoint3) * shape->vertexCount, 8);
            NiPoint3* points = static_cast<NiPoint3*>(scratch.buffer);
            BSGraphics::Utility::ConvertHALFToNiPoint3Stream(vertices, points, shape->vertexCount, stride);
            shape->modelBound.ComputeFromData(shape->vertexCount, points);
        }

        geometry->localTranslation.x = DAT_145c08da0.x;
        geometry->localTranslation.y = DAT_145c08da0.y;
        geometry->localTranslation.z = DAT_145c08da0.z;
        geometry->UpdateWorldBound();
        NiUpdateData updateData;
        geometry->Update(updateData);
    }
}
}
}   // namespace f4m_140689710

// @f4 0x1406899a0
namespace f4m_1406899a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct JobProgress;
bool FUN_141ce6570(JobProgress* progress);

struct JobState
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;
};

// The four progress counters and the state the job waits on.
struct JobTasks
{
    JobProgress* entries[4];
    JobState* state;

    void Clear()
    {
        entries[0] = 0;
        entries[1] = 0;
        entries[2] = 0;
        entries[3] = 0;
        state = 0;
    }
};

struct Job
{
    long refCount;
    JobTasks tasks;
    uint32_t unk30;
    uint8_t data[0x200];
    uint32_t unk234;

    bool IsPending() const
    {
        bool pending = false;
        if (tasks.state)
        {
            uint32_t value = tasks.state->flags & 0x70000000;
            pending = value == 0x10000000 || value == 0x20000000;
        }
        return pending;
    }

    bool IsComplete() const
    {
        bool complete = !IsPending();
        for (uint32_t i = 0; i < 4 && complete; ++i)
        {
            if (tasks.entries[i])
                complete &= FUN_141ce6570(tasks.entries[i]);
        }
        return complete;
    }
};

void FUN_140687a00(Job* job);
void FUN_14067d160(Job* job);
bool FUN_140689bb0(void* owner, void* source, Job* job, void* buffer, uint32_t mode, bool immediate);
void FUN_14068aae0(Job* job, void* buffer);

// Back-off used while polling: yield for the first 10000 tries, then sleep.
struct SpinWait
{
    uint32_t count;

    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
};

struct ScrapBuffer
{
    void* data;
};

ScrapBuffer* FUN_141b0ecc0(ScrapBuffer* buffer, size_t size, size_t alignment);
void FUN_141b0ed40(ScrapBuffer* buffer);

struct JobPointer
{
    Job* object;

    JobPointer(Job* job) : object(job)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    ~JobPointer()
    {
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
            {
                FUN_14067d160(object);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(object, false);
            }
        }
    }
};

bool FUN_1406899a0(void* owner, void* source, Job* existing, bool immediate)
{
    JobPointer job(existing);
    if (!existing)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        Job* created = static_cast<Job*>(DAT_1438cc980.Allocate(sizeof(Job), 0, false));
        if (created)
        {
            created->refCount = 0;
            created->tasks.Clear();
            created->unk30 = 0;
            created->unk234 = 0;
            FUN_140687a00(created);
            _InterlockedIncrement(&created->refCount);
            job.object = created;
        }
    }
    ScrapBuffer buffer;
    FUN_141b0ecc0(&buffer, 0x1400, 8);
    bool result = FUN_140689bb0(owner, source, job.object, buffer.data, 0, immediate);
    if (result)
    {
        SpinWait wait = {0};
        while (!job.object->IsComplete())
            wait.Wait();
        FUN_14068aae0(job.object, buffer.data);
    }
    FUN_141b0ed40(&buffer);
    return result;
}
}   // namespace f4m_1406899a0
