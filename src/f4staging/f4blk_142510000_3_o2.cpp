// src/f4staging/f4blk_142510000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x142513070
namespace f4m_142513070 {
// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct EditorNavMeshBoundsTriangle;

// src: PC_PDB_2019 (EditorNavMeshBoundsVertex; the triangles that use the vertex are listed at 0x10)
struct EditorNavMeshBoundsVertex
{
    char cVertexData[0x10];                                   // 0x00 (not used here)
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;     // 0x10
};

// src: PC_PDB_2019 (EditorNavMeshBoundsTriangle, 24 bytes)
struct EditorNavMeshBoundsTriangle
{
    EditorNavMeshBoundsVertex* Vertices[3];
};

// src: PC_PDB_2019 (EditorNavMeshBounds, 64 bytes)
class EditorNavMeshBounds
{
private:
    void RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle);

public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;        // 0x00
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;     // 0x20
};

// Unlinks a triangle from its three vertices and from the bounds.
// src: PC_PDB_2019 0x142513070
void EditorNavMeshBounds::RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle)
{
    for (unsigned int i = 0; i < 3; ++i)
        apTriangle->Vertices[i]->Triangles.RemoveFast(apTriangle->Vertices[i]->Triangles.Find(apTriangle));
    Triangles.RemoveFast(Triangles.Find(apTriangle));
}
}   // namespace f4m_142513070

// @f4 0x1425131b0
namespace f4m_1425131b0 {
struct PointerSet {
    void FUN_1425131b0(void* value);

    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the value by moving the last element into its slot.
void PointerSet::FUN_1425131b0(void* value) {
    uint32_t size = base.size;
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (index != 0xffffffff) {
            break;
        }
        if (static_cast<void**>(allocator.data)[i] == value) {
            index = i;
        }
    }
    uint32_t tail = size - index - 1;
    uint32_t count = tail < 1 ? tail : 1;
    base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
    --base.size;
}
}   // namespace f4m_1425131b0

// @f4 0x142513240
namespace f4m_142513240 {
class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* object, uint32_t* state);
};

template <class T>
class BSScrapArray {
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(allocator.data)[index]) T(item);
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }

    float x;
    float y;
    float z;
};

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex {
    NiPoint3 Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

struct EditorNavMeshBoundsTriangle {
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(size, 8);
    }

    EditorNavMeshBoundsVertex* Vertices[3];
};

class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;

private:
    EditorNavMeshBoundsTriangle* AddNewTri(EditorNavMeshBoundsVertex* apVert1, EditorNavMeshBoundsVertex* apVert2, EditorNavMeshBoundsVertex* apVert3);
};

// src: PC_PDB_2019 0x142513240
EditorNavMeshBoundsTriangle* EditorNavMeshBounds::AddNewTri(EditorNavMeshBoundsVertex* apVert1, EditorNavMeshBoundsVertex* apVert2, EditorNavMeshBoundsVertex* apVert3)
{
    EditorNavMeshBoundsTriangle* pTri = new EditorNavMeshBoundsTriangle;
    // Keep the corners in a fixed winding order.
    NiPoint3 kEdge1 = apVert1->Location - apVert2->Location;
    NiPoint3 kEdge2 = apVert3->Location - apVert2->Location;
    if (kEdge1.y * kEdge2.x - kEdge1.x * kEdge2.y >= 0.0f) {
        pTri->Vertices[0] = apVert1;
        pTri->Vertices[1] = apVert2;
        pTri->Vertices[2] = apVert3;
    } else {
        pTri->Vertices[0] = apVert3;
        pTri->Vertices[1] = apVert2;
        pTri->Vertices[2] = apVert1;
    }
    apVert1->Triangles.Add(pTri);
    apVert2->Triangles.Add(pTri);
    apVert3->Triangles.Add(pTri);
    Triangles.Add(pTri);
    return pTri;
}
}   // namespace f4m_142513240

// @f4 0x142513470
namespace f4m_142513470 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown142513470Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142513470Functor {
    const void* const* vtable;
    Unknown142513470Allocator* allocator;
};

class Unknown142513470Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown142513470Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_142513e90(Unknown142513470Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown142513470Iterator {
public:
    explicit Unknown142513470Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown142513470Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown142513470Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown142513470Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown142513470Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown142513470Iterator<void*>(first);
    }
    Unknown142513470Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown142513470Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown142513470Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown142513470Array& other) const;

    Unknown142513470Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown142513470Array::CopyTo(Unknown142513470Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_142513e90(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown142513470Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_142513470

// @f4 0x1425135f0
namespace f4m_1425135f0 {
// Find<EditorNavMeshBoundsTriangle *, ArrayEqualFunctor<EditorNavMeshBoundsTriangle *, EditorNavMeshBoundsTriangle *>, BSScrapArrayAllocator, EditorNavMeshBoundsTriangle *>  // src: PDB 1.10.155

struct EditorNavMeshBoundsTriangle;  // src: PDB 1.10.155

// Layout of BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>.  // src: PDB 1.10.155
struct NavBoundsArray {
    void* pScrapHeap;                       // 0x00
    EditorNavMeshBoundsTriangle** pBuffer;  // 0x08
    uint32_t uiAllocSize;                   // 0x10
    uint32_t pad14;                         // 0x14
    uint32_t iSize;                         // 0x18
};

int FUN_1425135f0(const NavBoundsArray* arArray,
                  EditorNavMeshBoundsTriangle* const* arValue,
                  unsigned int aiStartIndex,
                  const void* arFunctor)
{
    unsigned int iSize = arArray->iSize;
    int result = -1;
    __int64 byteOffset = aiStartIndex;
    if (aiStartIndex < iSize)
    {
        byteOffset += byteOffset * 7;   // scale the start index to a byte offset
        do
        {
            if (result != -1)
                break;
            if (*(EditorNavMeshBoundsTriangle* const*)((char*)arArray->pBuffer + byteOffset) == *arValue)
                result = aiStartIndex;
            ++aiStartIndex;
            byteOffset += 8;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace f4m_1425135f0

// @f4 0x142513640
namespace f4m_142513640 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_142513640(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_142513640

// @f4 0x142513690
namespace f4m_142513690 {
int32_t FUN_142513690(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_142513690

// @f4 0x1425136e0
namespace f4m_1425136e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1425136e0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1425136e0

// @f4 0x142513730
namespace f4m_142513730 {
class Stream_142513730
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Read(uint16_t* value);     // 0x30

    bool FUN_142513730(uint16_t* values);
};

bool Stream_142513730::FUN_142513730(uint16_t* values)
{
    Read(values);
    Read(values + 1);
    Read(values + 2);
    return true;
}
}   // namespace f4m_142513730

// @f4 0x142513770
namespace f4m_142513770 {
struct Stream_142513770 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
};

// Writes the three 16-bit values to the stream (its seventh virtual function); answers true.
bool FUN_142513770(Stream_142513770* stream, const uint16_t* values)
{
    stream->WriteUInt16(values[0]);
    stream->WriteUInt16(values[1]);
    stream->WriteUInt16(values[2]);
    return true;
}
}   // namespace f4m_142513770

// @f4 0x1425137b0
namespace f4m_1425137b0 {
struct InitializedOwner1425137b0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1425137b0* FUN_1425137b0(InitializedOwner1425137b0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1425137b0

// @f4 0x1425137e0
namespace f4m_1425137e0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1425137e0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1425137e0

// @f4 0x142513810
namespace f4m_142513810 {
struct InitializedOwner142513810 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142513810* FUN_142513810(InitializedOwner142513810* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142513810

// @f4 0x142513840
namespace f4m_142513840 {
struct InitializedOwner142513840 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner142513840* FUN_142513840(InitializedOwner142513840* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_142513840

// @f4 0x142513880
namespace f4m_142513880 {
void FUN_141b10d00(void* array);  // the array base's constructor

// Clears the two pointers at +0x10 and the 32-bit value at +0x20, then constructs the array at +0x28; returns the object.
char* FUN_142513880(char* object)
{
    *reinterpret_cast<void**>(object + 0x10) = 0;
    *reinterpret_cast<void**>(object + 0x18) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x20) = 0;
    FUN_141b10d00(object + 0x28);
    return object;
}
}   // namespace f4m_142513880

// @f4 0x1425138b0
namespace f4m_1425138b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1425138b0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1425138b0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1425138b0

// @f4 0x1425138e0
namespace f4m_1425138e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1425138e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1425138e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1425138e0

// @f4 0x142513910
namespace f4m_142513910 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142513910();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142513910()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142513910

// @f4 0x142513940
namespace f4m_142513940 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142513940();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142513940()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142513940

// @f4 0x142513980
namespace f4m_142513980 {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct ScrapArrayOwner10 {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void FUN_141b114b0(BSScrapArrayAllocator* allocator);  // frees the scrap block
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void FUN_142513980(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_142513980

// @f4 0x142513a50
namespace f4m_142513a50 {
// src: PC_PDB_2019 0x142513a50
// BSPathfinding/BSNavmeshBounds.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void FUN_141b10fc0(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex
{
    NiPoint3 Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    unsigned short iIndex;
    unsigned int iEdgeCounter;
};

// EditorNavMeshBoundsVertex::`scalar deleting destructor'
void* FUN_142513a50(EditorNavMeshBoundsVertex* p, unsigned int uiFlags)
{
    p->EditorNavMeshBoundsVertex::~EditorNavMeshBoundsVertex();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_142513a50

// @f4 0x142513ad0
namespace f4m_142513ad0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_142513ad0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_142513ad0

// @f4 0x142513b30
namespace f4m_142513b30 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_142513b30(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_142513b30

// @f4 0x142513b90
namespace f4m_142513b90 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_142513b90();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_142513b90()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_142513b90

// @f4 0x142513bd0
namespace f4m_142513bd0 {
struct EditorNavMeshBoundsVertex;  // EditorNavMeshBoundsVertex
class ScrapHeap;

// BSTArray<EditorNavMeshBoundsVertex*, BSScrapArrayAllocator>
struct EditorNavMeshBoundsVertexPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EditorNavMeshBoundsVertexPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EditorNavMeshBoundsVertex*));
}
}   // namespace f4m_142513bd0

// @f4 0x142513c20
namespace f4m_142513c20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142513c20(bool enable);
};

void NiCamera::FUN_142513c20(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142513c20

// @f4 0x142513c50
namespace f4m_142513c50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142513c50(bool enable);
};

void NiCamera::FUN_142513c50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142513c50

// @f4 0x142513ce0
namespace f4m_142513ce0 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_142513ce0(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_142513ce0

// @f4 0x142513d10
namespace f4m_142513d10 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_142513d10(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_142513d10

// @f4 0x142513d50
namespace f4m_142513d50 {
struct Stream_142513d50 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Transfer(void* value);
};

// Passes the three 16-bit values through the stream's seventh virtual function; answers true.
bool FUN_142513d50(Stream_142513d50* stream, uint16_t* values)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
    return true;
}
}   // namespace f4m_142513d50

// @f4 0x142513d90
namespace f4m_142513d90 {
void FUN_142513d90(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_142513d90

// @f4 0x142513df0
namespace f4m_142513df0 {
// FUN_142513df0: removes a_count pointers at a_index without preserving order: fills the gap
// with elements taken from the end of the array.

struct UnorderedPointerList
{
    void FUN_142513df0(uint32_t a_index, uint32_t a_count);

    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void UnorderedPointerList::FUN_142513df0(uint32_t a_index, uint32_t a_count)
{
    uint32_t size = base.size;
    uint32_t tail = size - a_index - a_count;
    uint32_t moveCount = tail < a_count ? tail : a_count;
    base.MoveItems(allocator.data, a_index, size - moveCount, moveCount, 8);
    base.size -= a_count;
}
}   // namespace f4m_142513df0

// @f4 0x142513e50
namespace f4m_142513e50 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_142513e50(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142513e50(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142513e50

// @f4 0x142513e90
namespace f4m_142513e90 {
struct EditorNavMeshBoundsTriangle;  // EditorNavMeshBoundsTriangle
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<EditorNavMeshBoundsTriangle*, BSScrapArrayAllocator>
struct EditorNavMeshBoundsTrianglePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool EditorNavMeshBoundsTrianglePtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, sizeof(EditorNavMeshBoundsTriangle*));
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, sizeof(EditorNavMeshBoundsTriangle*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_142513e90

// @f4 0x142513f20
namespace f4m_142513f20 {
// An array of 8-byte items preceded by one pointer-sized member.
struct PointerArray
{
    void* header;                // 0x00
    BSTArrayHeapAllocator heap;  // 0x08
    BSTArrayBase base;           // 0x18
};

bool FUN_141b112d0(PointerArray* array, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(PointerArray* array, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// Sets the item count, growing the storage when the new count does not fit.
bool FUN_142513f20(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0)
    {
        if (array->heap.data)
        {
            array->base.size = 0;
        }
    }
    else if (count == array->base.size)
    {
        ok = true;
    }
    else if (count > array->heap.capacity)
    {
        if (array->heap.capacity == 0)
        {
            ok = FUN_141b112d0(array, count, 8);
        }
        else
        {
            ok = FUN_141b11360(array, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok)
    {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_142513f20

// @f4 0x142513fb0
namespace f4m_142513fb0 {
struct Stream_142513fb0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
};

// Sends each of the three 16-bit values through the stream's seventh virtual function; answers true.
bool FUN_142513fb0(Stream_142513fb0* stream, const uint16_t* values)
{
    stream->WriteUInt16(values[0]);
    stream->WriteUInt16(values[1]);
    stream->WriteUInt16(values[2]);
    return true;
}
}   // namespace f4m_142513fb0
