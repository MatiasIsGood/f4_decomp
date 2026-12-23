// src/f4staging/f4blk_142510000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14251c400
namespace f4m_14251c400 {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) { T::Release(pointer); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(pointer); }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    static void Release(BSNavmesh* navmesh)
    {
        if (navmesh && _InterlockedDecrement(&navmesh->refCount) == 0)
            delete navmesh;
    }
    const BSTArray<unsigned short>* GetTrianglesForGridCell(unsigned gridIndex) const;

private:
    volatile long refCount;
};

class BSNavmeshInfo {
public:
    unsigned navmeshID;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;
};

struct BSPathingLOSGridCell {
    virtual ~BSPathingLOSGridCell();
    bool allSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    unsigned gridIndex;
};

class BSPathingLOSMap {
public:
    char* GetArrayForNavMesh(unsigned navmeshID);
};

class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& map);

private:
    BSTArray<BSPathingLOSGridCell*> cells;
};

// src: PC_PDB_2019 0x14251c400
bool BSPathingLOSGrid::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& map)
{
    for (unsigned i = 0; i < cells.size; ++i) {
        const BSPathingLOSGridCell* cell = cells[i];
        char* visibility = map->GetArrayForNavMesh(cell->navmeshInfo->navmeshID);
        if (!visibility)
            continue;

        const BSNavmeshInfo* info = cell->navmeshInfo;
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!info->GetNavMesh(navmesh))
            continue;

        const BSTArray<unsigned short>* triangles = navmesh->GetTrianglesForGridCell(cell->gridIndex);
        if (!triangles)
            continue;

        const unsigned seenCount = cell->seenTriangles.size;
        if (seenCount != 0) {
            const unsigned triangleCount = triangles->size;
            const unsigned count = seenCount < triangleCount ? seenCount : triangleCount;
            for (unsigned j = 0; j < count; ++j)
                visibility[(*triangles)[j]] = cell->seenTriangles[j];
        } else if (cell->allSeen) {
            for (unsigned j = 0; j < triangles->size; ++j)
                visibility[(*triangles)[j]] = 3;
        } else {
            for (unsigned j = 0; j < triangles->size; ++j) {
                const unsigned short triangle = (*triangles)[j];
                if (visibility[triangle] == 0x7f)
                    visibility[triangle] = 0;
            }
        }
    }
    return true;
}
}   // namespace f4m_14251c400

// @f4 0x14251c580
namespace f4m_14251c580 {
// Reference count of an intrusively counted object.  src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

// A dynamic array.  src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x14251f360 (for T = char)
    bool SetSize(uint32_t newSize);

    void Clear(bool freeMemory)
    {
        if (this->data) {
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// A navigation mesh.  src: RTTI
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(uint32_t flags);

    // src: PC_PDB_2019 0x1424b6fb0
    const BSTArray<uint16_t>* GetTrianglesForGridCell(uint32_t cellIndex) const;
};

// Identifies a navigation mesh.  src: PC_PDB_2019
class BSNavmeshInfo {
public:
    // src: PC_PDB_2019 0x14250edb0
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;

    uint32_t navmeshID;
};

// Line-of-sight values per navmesh triangle.  src: PC_PDB_2019
class BSPathingLOSMap {
public:
    // src: PC_PDB_2019 0x14251fde0
    char* GetArrayForNavMesh(uint32_t navmeshID);
};

// One cell of a line-of-sight grid.  src: RTTI
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();

    // src: PC_PDB_2019 0x14251cbc0
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
    {
        char* losValues = losMap.object->GetArrayForNavMesh(navmeshInfo->navmeshID);
        if (!losValues) {
            return false;
        }
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!navmeshInfo->GetNavMesh(navmesh)) {
            return false;
        }
        const BSTArray<uint16_t>* triangles = navmesh.object->GetTrianglesForGridCell(gridCellIndex);
        if (!triangles) {
            return false;
        }
        seenTriangles.Clear(false);
        seenTriangles.SetSize(triangles->size);
        allSeen = true;
        for (uint32_t i = 0; i < triangles->size; ++i) {
            seenTriangles[i] = losValues[(*triangles)[i]];
            if (seenTriangles[i] <= 0 || seenTriangles[i] >= 0x7F) {
                allSeen = false;
            }
        }
        if (allSeen) {
            seenTriangles.Clear(true);
        }
        return true;
    }

    bool allSeen;                  // 08
    BSTArray<char> seenTriangles;  // 10
    BSNavmeshInfo* navmeshInfo;    // 28
    uint32_t gridCellIndex;        // 30
};

// A grid of line-of-sight cells.  src: RTTI
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();

    // src: PC_PDB_2019 0x14251c580
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap);

    BSTArray<BSPathingLOSGridCell*> cells;  // 08
};

// src: PC_PDB_2019 0x14251c580
bool BSPathingLOSGrid::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
{
    for (uint32_t i = 0; i < cells.size; ++i) {
        cells[i]->SetSeenTrianglesFromLOSMap(losMap);
    }
    return true;
}
}   // namespace f4m_14251c580

// @f4 0x14251c770
namespace f4m_14251c770 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void FUN_141b10d00(BSTArrayBase*);
extern "C" void FUN_141b10fc0(BSTArrayBase*);

template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    BSScrapArray() { FUN_141b10d00(this); }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    const T* begin() const { return static_cast<const T*>(data); }
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int index) const { return begin()[index]; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    unsigned int GetGridIndicesForTriangle(unsigned short triangle, BSScrapArray<unsigned int>& indices) const;
};

class BSPathingLocation {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navMesh) const;
    unsigned short GetTriangleIndex() const { return triangleIndex; }

private:
    unsigned char locationData[0x28];
    unsigned short triangleIndex;
};

class BSPathingLOSGridCell {
public:
    bool SetLocationSeen(const BSPathingLocation& location, bool seen);
};

class LOSGridCellArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    BSPathingLOSGridCell* const& operator[](unsigned int index) const {
        return static_cast<BSPathingLOSGridCell* const*>(data)[index];
    }
};

class BSPathingLOSGrid {
public:
    bool SetLocationSeen(const BSPathingLocation& location, bool seen);

private:
    virtual ~BSPathingLOSGrid();
    LOSGridCellArray cells;
};

// src: PC_PDB_2019 0x14251c770
bool BSPathingLOSGrid::SetLocationSeen(const BSPathingLocation& location, bool seen) {
    BSTSmartPointer<BSNavmesh> navMesh;
    bool changed = false;
    if (location.GetNavMesh(navMesh)) {
        BSScrapArray<unsigned int> indices;
        navMesh->GetGridIndicesForTriangle(location.GetTriangleIndex(), indices);
        const unsigned int gridSize = cells.GetSize();
        for (unsigned int index = 0, count = indices.GetSize(); index < count; ++index) {
            const unsigned int cellIndex = indices[index];
            if (cellIndex < gridSize) {
                if (cells[cellIndex]->SetLocationSeen(location, seen))
                    changed = true;
            }
        }
    }
    return changed;
}
}   // namespace f4m_14251c770

// @f4 0x14251ca80
namespace f4m_14251ca80 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct BSIntrusiveRefCounted {
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pointer); }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    const BSTArray<unsigned short>* GetTrianglesForGridCell(unsigned int cellID) const;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& mesh) const;
    unsigned int navmeshID;
};

class BSPathingLOSMap {
public:
    char* GetArrayForNavMesh(unsigned int navmeshID);
};

class BSPathingStreamRead;
class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& losMap);

private:
    bool allTrianglesSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmesh;
    unsigned int cellID;
};

// src: PC_PDB_2019 0x14251ca80
bool BSPathingLOSGridCell::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& losMap) {
    const unsigned int navmeshID = navmesh->navmeshID;
    char* visibility = losMap->GetArrayForNavMesh(navmeshID);
    if (!visibility)
        return false;

    BSTSmartPointer<BSNavmesh> mesh;
    if (!navmesh->GetNavMesh(mesh))
        return false;

    const BSTArray<unsigned short>* triangles = mesh->GetTrianglesForGridCell(cellID);
    if (!triangles)
        return false;

    enum { kUnseen = 0, kSeen = 3, kUnknown = 0x7f };
    if (seenTriangles.size) {
        const unsigned int count = seenTriangles.size < triangles->size ? seenTriangles.size : triangles->size;
        for (unsigned int index = 0; index < count; ++index)
            visibility[(*triangles)[index]] = seenTriangles[index];
    } else if (allTrianglesSeen) {
        for (unsigned int index = 0; index < triangles->size; ++index)
            visibility[(*triangles)[index]] = kSeen;
    } else {
        for (unsigned int index = 0; index < triangles->size; ++index) {
            const unsigned short triangle = (*triangles)[index];
            if (visibility[triangle] == kUnknown)
                visibility[triangle] = kUnseen;
        }
    }
    return true;
}
}   // namespace f4m_14251ca80

// @f4 0x14251cbc0
namespace f4m_14251cbc0 {
// Fills a grid cell's per-triangle seen values from a line-of-sight map.

// The engine's dynamic array.  src: PC_PDB_2019 (template name and members)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize);

    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return size; }

    void Clear()
    {
        if (this->data) {
            size = 0;
        }
    }

    void FreeMemory()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// A navigation mesh.  src: PC_PDB_2019
class BSNavmesh {
public:
    virtual void DeleteThis(uint32_t flags);

    const BSTArray<uint16_t, BSTArrayHeapAllocator>* GetTrianglesForGridCell(uint32_t cell) const;

    long refCount;
};

// The handle of a loaded navigation mesh.  src: PC_PDB_2019
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;

    uint32_t navmeshID;
};

// Per-triangle line-of-sight values for a set of navigation meshes.  src: PC_PDB_2019
class BSPathingLOSMap {
public:
    char* GetArrayForNavMesh(uint32_t navmeshID);

    long refCount;
};

class BSPathingStreamRead;
class BSPathingStreamWrite;

// One navmesh's part of a line-of-sight grid.  src: PC_PDB_2019
class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap);

    bool allSeen;
    BSTArray<char, BSTArrayHeapAllocator> seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    uint32_t gridCell;
};

// src: PC_PDB_2019 0x14251cbc0
bool BSPathingLOSGridCell::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
{
    uint32_t navmeshID = navmeshInfo->navmeshID;
    char* losValues = losMap->GetArrayForNavMesh(navmeshID);
    if (!losValues) {
        return false;
    }

    bool result;
    BSTSmartPointer<BSNavmesh> navmesh;
    const BSTArray<uint16_t, BSTArrayHeapAllocator>* triangles;
    if (navmeshInfo->GetNavMesh(navmesh) && (triangles = navmesh.get()->GetTrianglesForGridCell(gridCell)) != 0) {
        seenTriangles.Clear();
        seenTriangles.SetSize(triangles->GetSize());
        allSeen = true;
        for (uint32_t i = 0; i < triangles->GetSize(); ++i) {
            seenTriangles.GetData()[i] = losValues[triangles->GetData()[i]];
            if (static_cast<uint8_t>(seenTriangles.GetData()[i] - 1) > 125) {
                allSeen = false;
            }
        }
        if (allSeen) {
            seenTriangles.FreeMemory();
        }
        result = true;
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_14251cbc0

// @f4 0x14251cdb0
namespace f4m_14251cdb0 {
// A reference-counted object (count at +8) deleted through its virtual destructor.
class Shared_14251cdb0
{
public:
    virtual ~Shared_14251cdb0();
    volatile long refCount;      // 0x08
};

// Strong pointer to a Shared object.
struct SharedPtr_14251cdb0
{
    Shared_14251cdb0* object;

    SharedPtr_14251cdb0() : object(0) {}
    ~SharedPtr_14251cdb0()
    {
        Shared_14251cdb0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

// BSTArray<uint16_t>.
struct IdArray_14251cdb0
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

// BSTArray<int8_t>.
struct FlagArray_14251cdb0
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

struct Key_14251cdb0
{
    char pad00[0x28];
    uint16_t id;                 // 0x28
};

struct Source_14251cdb0;
bool FUN_14250edb0(Source_14251cdb0* source, SharedPtr_14251cdb0* result);
IdArray_14251cdb0* FUN_1424b6fb0(Shared_14251cdb0* object, uint32_t id);
void FUN_14251f360(FlagArray_14251cdb0* array, uint32_t count);

struct Owner_14251cdb0
{
    void* vtable;                // 0x00
    bool rebuild;                // 0x08
    char pad09[7];
    FlagArray_14251cdb0 flags;   // 0x10
    Source_14251cdb0* source;    // 0x28
    uint32_t id;                 // 0x30

    bool FUN_14251cdb0(Key_14251cdb0* key, bool set);
};

// Updates the flag of key (-1 = key, 1 = other; set gives 1). When rebuild is pending, the flag array is rebuilt from
// the source's id list instead, unless set is true. Returns false when the source has no list or key is absent.
bool Owner_14251cdb0::FUN_14251cdb0(Key_14251cdb0* key, bool set)
{
    SharedPtr_14251cdb0 object;
    if (!FUN_14250edb0(source, &object))
        return false;
    IdArray_14251cdb0* ids = FUN_1424b6fb0(object.object, id);
    if (rebuild)
    {
        if (set)
            return true;
        rebuild = false;
        FUN_14251f360(&flags, ids->base.size);
        for (uint32_t i = 0; i < ids->base.size; ++i)
        {
            if (((uint16_t*)ids->allocator.data)[i] == key->id)
                ((int8_t*)flags.allocator.data)[i] = -1;
            else
                ((int8_t*)flags.allocator.data)[i] = 1;
        }
        return true;
    }
    if (ids->base.size != flags.base.size)
        return false;
    for (uint32_t i = 0; i < ids->base.size; ++i)
    {
        if (((uint16_t*)ids->allocator.data)[i] == key->id)
        {
            ((int8_t*)flags.allocator.data)[i] = set ? 1 : -1;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14251cdb0
