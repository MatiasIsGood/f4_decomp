// src/f4staging/f4blk_142480000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>

// @f4 0x14248a8d0
namespace f4m_14248a8d0 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    float x, y, z;
};

struct BSNavmeshVertex {
    NiPoint3 position;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t traversalFlags;
    uint8_t flags;

    bool IsDisabled() const { return (traversalFlags >> 5) & 1; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct BSIntrusiveRefCounted { long refCount; };

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer)
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() { Policy::Release(pointer); }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    operator bool() const { return pointer != nullptr; }

private:
    T* pointer;
};

class bhkWorld;
class BSPathingSpace;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct PathingCellHandle;

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
    virtual void ResolveFormIDs(BSPathingStreamRead& stream) = 0;
    virtual bool operator==(const PathingCellHandle& other) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& space) const = 0;
    virtual bhkWorld* GetHavokWorld() const = 0;
    virtual bool IsValid() const = 0;
};

class BSNavmeshMath {
public:
    static bool IsPointInsideTriangle(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&,
        float& height, float maxAbove, float maxBelow);
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& mesh) const;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    uint16_t triangleIndex;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 position;
};

class BSPathingLocation {
public:
    bool GetIsValid() const;
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& location) const
    {
        bool found = false;
        if (navmeshInfo && triangleIndex != 0xffff) {
            BSTSmartPointer<BSNavmesh> mesh;
            if (navmeshInfo->GetNavMesh(mesh)) {
                location.handle.mesh = mesh.get();
                location.handle.triangleIndex = triangleIndex;
                location.position = position;
                found = true;
            }
        }
        return found;
    }

private:
    enum { kIgnoreCell = 2 };
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<const BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
};

// src: PC_PDB_2019 0x14248a8d0
bool BSPathingLocation::GetIsValid() const
{
    bool valid = false;
    if ((flags & kIgnoreCell) > 0u || (cell && cell->IsValid())) {
        BSFastNavmeshTriLocation location;
        if (GetFastNavMeshTriLocation(location) && location.handle.mesh &&
            location.handle.mesh->triangles.size > location.handle.triangleIndex) {
            const BSNavmeshTriangle& triangle = location.handle.mesh->triangles[location.handle.triangleIndex];
            if (!triangle.IsDisabled()) {
                const uint16_t first = triangle.vertices[0];
                const uint16_t second = triangle.vertices[1];
                const uint16_t third = triangle.vertices[2];
                const float maxAbove = 180.0f;
                const float maxBelow = 64.0f;
                float height = FLT_MAX;
                const BSNavmeshVertex* vertices = static_cast<const BSNavmeshVertex*>(location.handle.mesh->vertices.data);
                if (BSNavmeshMath::IsPointInsideTriangle(vertices[first].position, vertices[second].position,
                        vertices[third].position, location.position, height, maxAbove, maxBelow))
                    valid = true;
            }
        }
    }
    return valid;
}
}   // namespace f4m_14248a8d0
