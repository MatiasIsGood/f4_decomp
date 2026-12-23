// src/f4staging/f4blk_1403b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403bea10
namespace f4m_1403bea10 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

class NiPoint4 {
public:
    float x, y, z, w;

    NiPoint4& operator=(const NiPoint4& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};

class NiMatrix3 {
public:
    NiPoint4 entry[3];

    NiMatrix3(const NiMatrix3& other) { *this = other; }

    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int row = 0; row < 3; ++row) {
            entry[row] = other.entry[row];
        }
        return *this;
    }
};

class NiUpdateData;

class NiAVObject {
    unsigned char objectState[0x30];

public:
    void Update(NiUpdateData& update);

    NiMatrix3 localRotate;
    NiPoint3 localTranslate;

    const NiMatrix3& GetLocalRotate() const { return localRotate; }
    const NiPoint3& GetLocalTranslate() const { return localTranslate; }

    void SetLocalRotate(const NiMatrix3& rotation) { localRotate = rotation; }
    void SetLocalTranslate(const NiPoint3& translation) { localTranslate = translation; }
};

class NiCamera : public NiAVObject {};

struct NiChildArray {
    NiAVObject* GetFirst() const
    {
        if (size <= 0) {
            return nullptr;
        }
        return data[0];
    }

    const void* vtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

class NiNode {
    unsigned char nodeState[0x120];
    NiChildArray children;

public:
    NiCamera* GetCamera() const { return static_cast<NiCamera*>(children.GetFirst()); }
};

// src: modding community (NiUpdateData member names and layout)
class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(nullptr), flags(0), renderObjects(), fadeNodeDepth(0) {}

    float time;
    NiCamera* camera;
    uint32_t flags;
    struct RenderObjectCount {
        uint32_t value;
    };

    RenderObjectCount renderObjects;
    uint32_t fadeNodeDepth;
};

extern NiNode* DAT_145aa4358;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

extern BSReadWriteLock DAT_145a05fd0;

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct NavMeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbors[3];
    uint32_t flags;
    unsigned char triangleState[8];
};

class NavMesh {
public:
    virtual ~NavMesh();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
    uint16_t GetTriangleCount() const { return static_cast<uint16_t>(triangles.GetSize()); }
    const NavMeshTriangle& GetTriangle(uint16_t index) const { return triangles[index]; }
    const NiPoint3& GetVertex(uint16_t index) const { return vertices[index]; }

private:
    unsigned char formState[0x28];
    volatile long refCount;
    BSTArray<NiPoint3> vertices;
    BSTArray<NavMeshTriangle> triangles;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* object = 0) : object(object) { if (object) object->IncRefCount(); }
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object) { if (object) object->IncRefCount(); }
    ~BSTSmartPointer() { if (object) object->DecRefCount(); }

    T* get() const { return object; }

private:
    T* object;
};

class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>> {
public:
    BSTSmartPointer<NavMesh> GetNavMeshByIndex(unsigned int index)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(&DAT_145a05fd0);
        if (index >= GetSize()) {
            return BSTSmartPointer<NavMesh>();
        }
        return BSTSmartPointer<NavMesh>((*this)[index].get());
    }
};

class TESObjectCELL {
public:
    struct RENDER_TEST_RESULT;
    struct RENDER_TEST_DATA {
        uint32_t maxDrawCalls;
        uint32_t maxTriangles;
        uint32_t maxObjects;
        uint32_t maxLights;
        uint64_t maxRenderTime;
        uint32_t maxPasses;
        void (*report)(const RENDER_TEST_RESULT*, void*);
        void* reportContext;

        RENDER_TEST_DATA();
    };

    static void RenderTestCell(TESObjectCELL* cell, RENDER_TEST_DATA* limits, NiPoint3* position);
    static bool RenderTestPos(TESObjectCELL* cell, const NiPoint3& position, RENDER_TEST_DATA* limits);

private:
    struct LoadedCellData {
        unsigned char loadedState[0x1c0];
        NiNode* cell3D;
    };

    NiNode* Get3D() const { return loadedData ? loadedData->cell3D : 0; }

    unsigned char cellState[0x68];
    NavMeshArray* navMeshes;
    unsigned char referenceState[0x60];
    LoadedCellData* loadedData;
};

extern "C" void FUN_1403bf430(const TESObjectCELL::RENDER_TEST_RESULT*, void*);

inline TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA()
    : maxDrawCalls(1200), maxTriangles(800000), maxObjects(100), maxLights(15), maxRenderTime(UINT64_MAX),
      maxPasses(8), report(FUN_1403bf430), reportContext(0)
{}

struct RenderTestReferenceVisitor {
    TESObjectCELL* cell;
    TESObjectCELL::RENDER_TEST_DATA* limits;
    RenderTestReferenceVisitor(TESObjectCELL* cell, TESObjectCELL::RENDER_TEST_DATA* limits)
        : cell(cell), limits(limits), passed(true) {}
    bool passed;
};

extern "C" int FUN_1403d00a0(TESObjectCELL*, RenderTestReferenceVisitor&);

// src: PC_PDB_2019 0x1403bea10
void TESObjectCELL::RenderTestCell(TESObjectCELL* cell, RENDER_TEST_DATA* limits, NiPoint3* position)
{
    if (!cell) {
        return;
    }
    if (!cell->Get3D()) {
        return;
    }

    const NiNode& cameraRoot = *DAT_145aa4358;
    RENDER_TEST_DATA defaultLimits;
    if (limits == nullptr) {
        limits = &defaultLimits;
    }

    const NiPoint3 savedPosition = cameraRoot.GetCamera()->GetLocalTranslate();
    const NiMatrix3 savedRotation = cameraRoot.GetCamera()->GetLocalRotate();

    if (!position) {
        NavMeshArray* meshes = cell->navMeshes;
        if (meshes && meshes->GetSize()) {
            // The first pass takes and releases a reference to each mesh.
            for (unsigned int index = 0; index < meshes->GetSize(); ++index) {
                meshes->GetNavMeshByIndex(index);
            }

            for (unsigned int index = 0; index < meshes->GetSize(); ++index) {
                const BSTSmartPointer<NavMesh> meshRef = meshes->GetNavMeshByIndex(index);
                const NavMesh* mesh = meshRef.get();
                if (!mesh) {
                    continue;
                }

                const uint16_t triangleCount = mesh->GetTriangleCount();
                for (uint16_t triangleIndex = 0; triangleIndex < triangleCount; ++triangleIndex) {
                    const NavMeshTriangle& triangle = mesh->GetTriangle(triangleIndex);
                    NiPoint3 center(mesh->GetVertex(triangle.vertices[0]));
                    center += mesh->GetVertex(triangle.vertices[1]);
                    center += mesh->GetVertex(triangle.vertices[2]);
                    const NiPoint3 testPosition(center.x * 0.333333f, center.y * 0.333333f,
                                               center.z * 0.333333f + 118.0f);
                    RenderTestPos(cell, testPosition, limits);
                }
            }
        } else {
            RenderTestReferenceVisitor visitor(cell, limits);
            FUN_1403d00a0(cell, visitor);
        }
    } else {
        RenderTestPos(cell, *position, limits);
    }

    cameraRoot.GetCamera()->SetLocalTranslate(savedPosition);
    cameraRoot.GetCamera()->SetLocalRotate(savedRotation);
    NiUpdateData update;
    NiCamera* camera = cameraRoot.GetCamera();
    camera->Update(update);
}
}   // namespace f4m_1403bea10
