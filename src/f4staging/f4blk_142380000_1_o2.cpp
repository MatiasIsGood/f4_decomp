// src/f4staging/f4blk_142380000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstddef>
#include <cstdint>

// @f4 0x142381090
namespace f4m_142381090 {
extern "C" void* FUN_142381e70(void* context, uint32_t flags);

// The two 32-bit halves of the packed field at 0x10.  src: reasoned name
struct CachedHalves
{
    uint32_t m_uField10;
    uint32_t m_uFlags14;
};

// The packed field at 0x10.  src: reasoned name
union CachedField10
{
    uint64_t m_uPacked;
    CachedHalves m_kHalves;
};

// One cached entry.  src: reasoned name
struct CachedEntry
{
    uint64_t m_uField00;   // 0x00
    uint64_t m_uField08;   // 0x08
    CachedField10 m_kField10;  // 0x10
    uint64_t m_uField18;   // 0x18
};

// The holder of the current entry.  src: reasoned name
struct EntryHolder
{
    uint8_t m_auGap00[8];
    CachedEntry* m_pEntry;  // 0x08
};

// src: reasoned name — caches an entry for the given flags, recycling a stale one.
void FUN_142381090(void* context, EntryHolder* holder, uint32_t flags)
{
    if (flags == 0)
        return;

    if (!holder->m_pEntry)
    {
        holder->m_pEntry = (CachedEntry*)FUN_142381e70(context, flags);
        return;
    }

    CachedEntry* cached = holder->m_pEntry;
    if (cached->m_kField10.m_kHalves.m_uFlags14 != flags && cached->m_uField00 != 0)
    {
        CachedEntry* entry = (CachedEntry*)FUN_142381e70(context, flags);
        CachedEntry* old = holder->m_pEntry;
        entry->m_uField00 = old->m_uField00;
        entry->m_uField08 = old->m_uField08;
        entry->m_kField10.m_uPacked = old->m_kField10.m_uPacked;
        entry->m_uField18 = old->m_uField18;

        cached = holder->m_pEntry;
        cached->m_uField00 = 0;
        cached->m_uField08 = 0xffffffffffffffffull;
        cached->m_kField10.m_kHalves.m_uField10 = 0xffffffff;
        cached->m_uField18 = 0;
    }

    cached->m_kField10.m_kHalves.m_uFlags14 = flags;
}
}   // namespace f4m_142381090

// @f4 0x142381220
namespace f4m_142381220 {
// src: PC_PDB_2019 0x142381220 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, slot 0, enum value)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (TessStyleComplex)
        enum
        {
            TessStyleComplex = 0x8000
        };

        // src: PDB 1.10.155 (members, operator[])
        template <class T>
        class ArrayUnsafe
        {
        public:
            T& operator[](unsigned __int64 i) { return Array[i]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            T* Array;
        };

        // src: PDB 1.10.155 (members, At, ValueAt)
        template <class T>
        class ArrayMatrix
        {
        public:
            T& At(unsigned __int64 row, unsigned __int64 col) { return Array[row * Size + col]; }
            T ValueAt(unsigned __int64 row, unsigned __int64 col) const { return Array[row * Size + col]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            T* Array;
        };

        // src: PDB 1.10.155 (members, PushBack, GetSize, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            void PushBack(const T& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

        private:
            // the slot for the next element, adding a page when the last one is full
            T* dataPtr()
            {
                unsigned __int64 nb = Size >> Shift;
                if (nb >= NumPages)
                {
                    allocPage(nb);
                }
                return Pages[nb] + (Size & ((1 << Shift) - 1));
            }

            void allocPage(unsigned __int64 nb);

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (AddArray, size)
        template <class T, int Shift, int PoolGrowth>
        class ArrayJagged
        {
        public:
            void AddArray();

            uint8_t unknown000[0x50];
        };

        // src: PDB 1.10.155 (members)
        struct TessMesh
        {
            unsigned int MeshIdx;
            unsigned int Style1;
            unsigned int Style2;
            unsigned int Flags1;
            unsigned int Flags2;
            unsigned int StartVertex;
            unsigned int VertexCount;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested type, setMesh)
        class Tessellator : public TessBase
        {
        public:
            struct TriangleType;

        private:
            unsigned int setMesh(unsigned int style);

            uint8_t unknown008[0x1b];
            bool HasComplexFill;
            uint8_t unknown024[0x4];
            ArrayUnsafe<unsigned long> ComplexFlags;
            uint8_t unknown040[0x300];
            ArrayMatrix<unsigned short> StyleMatrix;
            ArrayPaged<TessMesh, 4, 4> Meshes;
            ArrayJagged<TriangleType, 4, 16> MeshTriangles;
            uint8_t unknown3d0[0x198];
        };

        // the mesh of a single style: made on first use for a complex fill, 0 for a simple one
        unsigned int Tessellator::setMesh(unsigned int style)
        {
            if (!HasComplexFill)
            {
                return 0;
            }
            if (StyleMatrix.ValueAt(style, style) == 0xffff)
            {
                unsigned long cf = ComplexFlags[style >> 5] & (1 << (style & 31));
                if (cf)
                {
                    StyleMatrix.At(style, style) = (unsigned short)Meshes.GetSize();
                    TessMesh entry;
                    entry.MeshIdx = (unsigned int)Meshes.GetSize();
                    entry.Style1 = style;
                    entry.Style2 = style;
                    entry.Flags1 = cf ? TessStyleComplex : 0;
                    entry.Flags2 = entry.Flags1;
                    entry.VertexCount = 0;
                    entry.StartVertex = 0;
                    Meshes.PushBack(entry);
                    MeshTriangles.AddArray();
                }
                else
                {
                    StyleMatrix.At(style, style) = 0;
                }
            }
            return StyleMatrix.ValueAt(style, style);
        }
    }
}
}   // namespace f4m_142381220

// @f4 0x142381360
namespace f4m_142381360 {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

class TessBase {
public:
    virtual ~TessBase();
};

template <typename T>
class ArrayUnsafe {
public:
    LinearHeap* pHeap;
    UPInt Size;
    T* Array;

    const T& operator[](UPInt i) const { return Array[i]; }
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

private:
    void allocPage(UPInt nb);

public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocPage(nb);
        }
        Pages[nb][Size & PageMask] = val;
        ++Size;
    }
};

template <typename T>
class ArrayMatrix {
public:
    LinearHeap* pHeap;
    UPInt Width;
    T* Data;

    T& operator()(UPInt r, UPInt c) { return Data[r * Width + c]; }
    const T& operator()(UPInt r, UPInt c) const { return Data[r * Width + c]; }
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayJagged {
public:
    uint8_t unk00[0x20];
    void AddArray();
};

class Tessellator : public TessBase {
public:
    struct TriangleType {
        uint32_t v1;
        uint32_t v2;
        uint32_t v3;
    };

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    uint32_t FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    uint32_t VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    uint8_t unk40[0x300];
    ArrayMatrix<uint16_t> StyleMatrix;
    ArrayPaged<TessMesh, 4, 4> Meshes;
    ArrayJagged<TriangleType, 4, 16> MeshTriangles;

    uint32_t setMesh(uint32_t style1, uint32_t style2);
};

// src: PC_PDB_2019 0x142381360
uint32_t Tessellator::setMesh(uint32_t style1, uint32_t style2) {
    if (!HasComplexFill) {
        return 0;
    }

    if (StyleMatrix(style1, style2) == 0xffff) {
        uint32_t f1 = ComplexFlags[style1 >> 5] & (1u << (style1 & 31));
        uint32_t f2 = ComplexFlags[style2 >> 5] & (1u << (style2 & 31));
        if (f1 | f2) {
            if (f1) {
                f1 = 0x8000u;
            }
            if (f2) {
                f2 = 0x8000u;
            }
            if (f1 == 0) {
                uint32_t tmp = style1;
                style1 = style2;
                style2 = tmp;
                f1 = f2;
                f2 = 0;
            }

            uint16_t meshIdx = static_cast<uint16_t>(Meshes.GetSize());
            uint16_t diag = StyleMatrix(style1, style1);
            if (f2 == 0 && diag != 0xffff && (Meshes[diag].Flags2 & 0x8000) == 0) {
                meshIdx = diag;
            } else {
                TessMesh m;
                m.MeshIdx = static_cast<uint32_t>(Meshes.GetSize());
                m.Style1 = style1;
                m.Style2 = f2 ? style2 : 0u;
                m.Flags1 = f1;
                m.Flags2 = f2;
                m.StartVertex = 0;
                m.VertexCount = 0;
                Meshes.PushBack(m);
                MeshTriangles.AddArray();
            }

            StyleMatrix(style1, style2) = meshIdx;
            StyleMatrix(style2, style1) = meshIdx;
            if (InvasiveMerge) {
                if (StyleMatrix(style1, style1) == 0xffff) {
                    StyleMatrix(style1, style1) = meshIdx;
                }
                if (StyleMatrix(style2, style2) == 0xffff) {
                    StyleMatrix(style2, style2) = meshIdx;
                }
            } else {
                if (StyleMatrix(style1, style1) == 0xffff && f1 != 0 && f2 == 0) {
                    StyleMatrix(style1, style1) = meshIdx;
                }
            }
        } else {
            StyleMatrix(style1, style1) = 0;
            StyleMatrix(style2, style2) = 0;
            StyleMatrix(style1, style2) = 0;
            StyleMatrix(style2, style1) = 0;
        }
    }

    return StyleMatrix(style1, style2);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142381360

// @f4 0x142381650
namespace f4m_142381650 {
// src: PC_PDB_2019 0x142381650 (function name, class names)
// src: PDB 1.10.155 (members, layouts, base classes, template arguments, slot 0, helper names)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, Clear, PushBack, operator[], GetSize, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            void Clear() { Size = 0; }

            void PushBack(const T& item)
            {
                *dataPtr() = item;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 index) { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        private:
            // the slot for the next element, adding a page when the last one is full
            T* dataPtr()
            {
                const unsigned __int64 page = Size >> Shift;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                return Pages[page] + (Size & ((1 << Shift) - 1));
            }

            void allocPage(unsigned __int64 page);

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested type, setupIntersections)
        class Tessellator : public TessBase
        {
        public:
            // src: PDB 1.10.155 (member)
            struct MonoChainType
            {
                uint8_t unknown000[0x24];
                unsigned int posIntr;
            };

            void setupIntersections();

            uint8_t unknown008[0x128];
            ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
            ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
            ArrayPaged<unsigned int, 4, 16> ValidChains;
            ArrayPaged<unsigned int, 4, 16> InteriorOrder;
        };

        void Tessellator::setupIntersections()
        {
            // every active chain starts out in its own order slot
            InteriorChains.Clear();
            InteriorOrder.Clear();
            for (unsigned __int64 index = 0; index < ActiveChains.GetSize(); index++)
            {
                ActiveChains[index]->posIntr = static_cast<unsigned int>(index);
                InteriorChains.PushBack(ActiveChains[index]);
                InteriorOrder.PushBack(static_cast<unsigned int>(index));
            }
        }
    }
}
}   // namespace f4m_142381650

// @f4 0x142381770
namespace f4m_142381770 {
namespace Scaleform {
namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t first, size_t last, Less less);

} // namespace Alg

namespace Render {

class LinearHeap
{
public:
    void* Alloc(size_t size);
};

struct TessVertex
{
    float x, y;
    unsigned Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1, Style2;
    unsigned Flags1, Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t index) { return Pages[index >> PageShift][index & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };

    void allocPage(size_t page)
    {
        if (page >= MaxPages) {
            if (Pages) {
                T** pages = static_cast<T**>(pHeap->Alloc(MaxPages * 2 * sizeof(T*)));
                memcpy(pages, Pages, NumPages * sizeof(T*));
                Pages = pages;
                MaxPages *= 2;
            } else {
                MaxPages = PtrPoolInc;
                Pages = static_cast<T**>(pHeap->Alloc(MaxPages * sizeof(T*)));
            }
        }
        Pages[page] = static_cast<T*>(pHeap->Alloc(PageSize * sizeof(T)));
        ++NumPages;
    }

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <>
void ArrayPaged<TessMesh, 4, 4>::allocPage(size_t page);

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    struct ArrayType
    {
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        T** Pages;
    };

    class ArrayAdaptor
    {
    public:
        ArrayAdaptor(const ArrayJagged& arrays, size_t index)
        {
            const size_t size = arrays.Arrays[index].Size;
            T** pages = arrays.Arrays[index].Pages;
            Pages = pages;
            Size = size;
        }
        size_t GetSize() const { return Size; }

    private:
        size_t Size;
        T** Pages;
    };

    size_t GetSize(size_t array) const { return Arrays[array].Size; }
    T& At(size_t array, size_t index)
    {
        return Arrays[array].Pages[index >> PageShift][index & ((1 << PageShift) - 1)];
    }
    bool Split(size_t array, size_t index);

private:
    LinearHeap* pHeap;
    ArrayType* Arrays;
    size_t NumArrays;
    size_t MaxArrays;
};

class Tessellator
{
    struct MonotoneType;

    struct TriangleType
    {
        unsigned v1, v2, v3;
        MonotoneType* monotone;
    };

    struct CmpVer1
    {
        explicit CmpVer1(const ArrayPaged<TessVertex, 4, 16>* vertices) : Vertices(vertices) {}
        const ArrayPaged<TessVertex, 4, 16>* Vertices;
    };

    void splitMesh(TessMesh* mesh);

    unsigned char tessellationOptions[0x24];
    unsigned VertexLimit;
    unsigned char sweepState[0x318 - 0x28];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char styleMatrix[0x18];
    ArrayPaged<TessMesh, 4, 4> Meshes;
    ArrayJagged<TriangleType, 4, 16> MeshTriangles;
};

// src: PC_PDB_2019 0x142381770
void Tessellator::splitMesh(TessMesh* mesh)
{
    unsigned limit = VertexLimit - VertexLimit / 4;
    unsigned numMeshes = (mesh->VertexCount + limit - 1) / limit;
    unsigned numTriangles = static_cast<unsigned>(MeshTriangles.GetSize(mesh->MeshIdx)) / numMeshes;
    unsigned meshIdx = mesh->MeshIdx;

    ArrayJagged<TriangleType, 4, 16>& meshTriangles = MeshTriangles;
    {
        ArrayJagged<TriangleType, 4, 16>::ArrayAdaptor triangles(meshTriangles, meshIdx);
        Alg::QuickSortSliced(triangles, 0, triangles.GetSize(), CmpVer1(&MeshVertices));
    }

    const size_t triangleCount = MeshTriangles.GetSize(mesh->MeshIdx);
    for (size_t i = 0; i < triangleCount; ++i) {
        const TriangleType& triangle = MeshTriangles.At(meshIdx, i);
        MeshVertices[triangle.v1].Mesh = 0xFFFF;
        MeshVertices[triangle.v2].Mesh = 0xFFFF;
        MeshVertices[triangle.v3].Mesh = 0xFFFF;
    }

    for (size_t i = 1, n = numMeshes; i < n && meshTriangles.Split(meshIdx, numTriangles); ++i) {
        Meshes[meshIdx].VertexCount = unsigned(-1);
        TessMesh newMesh = Meshes[meshIdx];
        newMesh.MeshIdx = static_cast<unsigned>(Meshes.GetSize());
        Meshes.PushBack(newMesh);
        meshIdx = newMesh.MeshIdx;
    }

    for (size_t i = 0; i < Meshes.GetSize(); ++i) {
        if (Meshes[i].VertexCount == unsigned(-1)) {
            for (size_t j = 0, n = MeshTriangles.GetSize(i); j < n; ++j) {
                TriangleType& triangle = MeshTriangles.At(i, j);
                TessVertex& v1 = MeshVertices[triangle.v1];
                TessVertex& v2 = MeshVertices[triangle.v2];
                TessVertex& v3 = MeshVertices[triangle.v3];
                if (v1.Mesh == 0xFFFF)
                    v1.Mesh = static_cast<uint16_t>(i);
                if (v2.Mesh == 0xFFFF)
                    v2.Mesh = static_cast<uint16_t>(i);
                if (v3.Mesh == 0xFFFF)
                    v3.Mesh = static_cast<uint16_t>(i);
                if (v1.Mesh != i) {
                    triangle.v1 = static_cast<unsigned>(MeshVertices.GetSize());
                    MeshVertices.PushBack(v1);
                    MeshVertices.Back().Mesh = static_cast<uint16_t>(i);
                }
                if (v2.Mesh != i) {
                    triangle.v2 = static_cast<unsigned>(MeshVertices.GetSize());
                    MeshVertices.PushBack(v2);
                    MeshVertices.Back().Mesh = static_cast<uint16_t>(i);
                }
                if (v3.Mesh != i) {
                    triangle.v3 = static_cast<unsigned>(MeshVertices.GetSize());
                    MeshVertices.PushBack(v3);
                    MeshVertices.Back().Mesh = static_cast<uint16_t>(i);
                }
            }
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142381770

// @f4 0x142381e70
namespace f4m_142381e70 {
namespace Scaleform { namespace Render {
template <class T, unsigned SzShift, unsigned PageSize>
class ArrayPaged
{
public:
    unsigned __int64 unk00;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 unk18;
    T** Pages;
private:
    void allocPage(unsigned __int64 aPage) throw();
public:
    T& PushBack(const T& arVal)
    {
        unsigned __int64 uiPage = Size >> 4;
        if (uiPage >= NumPages)
            allocPage(uiPage);
        unsigned __int64 uiSlot = Size & 0xf;
        T* pSlot = Pages[uiPage] + uiSlot;
        *pSlot = arVal;
        ++Size;
        return (*this)[Size - 1];
    }
    T& operator[](unsigned __int64 aIdx) { return Pages[aIdx >> 4][aIdx & 0xf]; }
};
class Tessellator
{
public:
    struct MonotoneType { unsigned __int64 qStart; int iA; int iB; int iC; unsigned int uiStyle; unsigned __int64 qEnd; };
    char unk00[0x2c8];
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    MonotoneType* startMonotone(unsigned int style);
};
// src: PC_PDB_2019 0x142381e70
Tessellator::MonotoneType* Tessellator::startMonotone(unsigned int style)
{
    MonotoneType m;
    m.qStart = 0;
    m.iA = -1;
    m.iB = -1;
    m.iC = -1;
    m.uiStyle = style;
    m.qEnd = 0;
    return &Monotones.PushBack(m);
}
}}
}   // namespace f4m_142381e70

// @f4 0x142381f20
namespace f4m_142381f20 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on growMonotone (render/render_tessellator.cpp:854), growMonotone (render/render_tessellator.cpp:925).
// src: PC_PDB_2019 0x142381f20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    T& Back()
    {
        return (*this)[Size - 1];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };
private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };
    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;
        SInt16      dir;
        UInt16      flags;
        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
        CoordType y;
        unsigned  styleLeft;
        unsigned  vertexLeft;
        unsigned  vertexRight;
    };
    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        BaseLineType*   lowerBase;
    };
    struct ScanChainType
    {
        MonoChainType*  chain;
        MonotoneType*   monotone;
    };
    struct PendingEndType
    {
    };
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    MonotoneType* startMonotone(unsigned style);
    void startMonotone(ScanChainType* chain, unsigned vertex);
    void connectPendingToLeft    (ScanChainType* chain, unsigned targetVertex);
    void connectPendingToRight   (ScanChainType* chain, unsigned targetVertex);
    void growMonotone(MonotoneType* m, unsigned vertex);
    void growMonotone(ScanChainType* chain, unsigned vertex);
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
};
}}
namespace Scaleform { namespace Render {
__forceinline void Tessellator::growMonotone(MonotoneType* m, unsigned vertex)
{
    MonoVertexType mv;
    mv.next   = 0;
    mv.srcVer = vertex;
    mv.aaVer  = vertex;
    if(m->start == 0)
    {
        MonoVertices.PushBack(mv);
        m->start    = &MonoVertices.Back();
        m->d.m.prevIdx2 = ~0U;
        m->d.m.prevIdx1 = ~0U;
        m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
    }
    else
    {
        MonoVertexType& last = MonoVertices[m->d.m.lastIdx];
        if(last.srcVer != vertex)
        {
            MonoVertices.PushBack(mv);
            last.next   = &MonoVertices.Back();
            m->d.m.prevIdx2 = m->d.m.prevIdx1;
            m->d.m.prevIdx1 = m->d.m.lastIdx;
            m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
        }
    }
}
__forceinline void Tessellator::growMonotone(ScanChainType* scan, unsigned vertex)
{
    if(scan && scan->monotone)
    {
        MonotoneType* m = scan->monotone;
        if(m->lowerBase)
        {
            if(m->lowerBase->y == MeshVertices[verIdx(vertex)].y)
            {
                m->lowerBase->vertexRight = verIdx(vertex);
            }
            else
            {
                if(vertex & LeftFlag) connectPendingToLeft (scan, vertex);
                else                  connectPendingToRight(scan, vertex);
            }
        }
        else
        {
            growMonotone(m, vertex);
        }
    }
}
void Tessellator::startMonotone(ScanChainType* scan, unsigned vertex)
{
    scan->monotone = 0;
    if(scan->chain->rightAbove)
    {
        scan->monotone = startMonotone(scan->chain->rightAbove);
        growMonotone(scan, vertex);
    }
}
}}
}   // namespace f4m_142381f20
