// src/f4staging/f4blk_1421d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1421dab10
namespace f4m_1421dab10 {
// src: PC_PDB_2019 0x1421dab10 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source, in our own words.
namespace Scaleform
{
    struct AllocInfo
    {
        AllocInfo(unsigned id, const char*, unsigned) : StatId(id) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class MemoryHeap: the allocation slots; the others are named by their vtable offset; overloaded slots are declared in the library's order)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo* info = 0) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, size_t align, const AllocInfo* info = 0) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class Memory: the global-heap entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
        static void* AllocInHeap(MemoryHeap* pheap, size_t size) { return pheap->Alloc(size); }
        static void* AllocAutoHeap(const void* addr, size_t size) { return DAT_146577eb0->AllocAutoHeap(addr, size); }
        static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(addr, size, &info); }
        static void* Realloc(void* p, size_t newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: non-virtual AddRef and Release, kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: built from a pointer or copied, it takes the reference before it stores the pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct ArrayDefaultPolicy: the capacity, the shrink rules the array code reads)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template AllocatorBaseLH: local-heap allocation, the statistics tag names the allocation class)
    template <int StatTag>
    class AllocatorBaseLH
    {
    public:
        enum { StatId = StatTag };

        static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
        {
            return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
        }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template ConstructorPOD: plain-data elements need no construction)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void*) {}
        static void Construct(void* p, const T& source) { *(T*)p = source; }
        static void ConstructArray(void*, size_t) {}
        static void Destruct(T*) {}
        static void DestructArray(T*, size_t) {}
        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template AllocatorLH_POD)
    template <class T, int StatTag>
    struct AllocatorLH_POD : public AllocatorBaseLH<StatTag>, public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (struct template ArrayDataBase: Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        size_t GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    AllocT::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (AllocT::IsMovable())
                    {
                        Data = (T*)AllocT::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
                    }
                    else
                    {
                        T* newData = (T*)AllocT::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            AllocT::Construct(&newData[i], Data[i]);
                            AllocT::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            AllocT::Destruct(&Data[i]);
                        AllocT::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (T*)AllocT::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                AllocT::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template ArrayData: Resize)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (class template ArrayBase: Data member; Clear resizes to nothing)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        void Clear() { Data.Resize(0); }
        void Resize(size_t newSize) { Data.Resize(newSize); }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template ArrayLH_POD: array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayStaticBuffPOD: the first Static elements live in the object)
    template <class T, int StaticCount, int StatTag>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD(MemoryHeap* heap = 0) : pHeap(heap), Size(0), Reserved(StaticCount), Data(Static) {}
        ~ArrayStaticBuffPOD() { Clear(); }

        void Clear()
        {
            if (Data != Static)
                Memory::Free(Data);
            Data = Static;
            Size = 0;
        }

        void PushBack(const T& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (T*)(pHeap ? Memory::AllocInHeap(pHeap, Reserved * sizeof(T)) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
            }
            Data[Size++] = val;
        }

        size_t GetSize() const { return Size; }
        void CutAt(size_t size)
        {
            if (size < Size)
                Size = size;
        }
        T& operator[](size_t i) { return Data[i]; }
        const T& operator[](size_t i) const { return Data[i]; }

    private:
        ArrayStaticBuffPOD(const ArrayStaticBuffPOD&);
        const ArrayStaticBuffPOD& operator=(const ArrayStaticBuffPOD&);

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        T Static[StaticCount];
        T* Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enums ShapePathType and PathEdgeType)
        enum ShapePathType
        {
            Shape_NewPath = 1,
            Shape_NewLayer = 2,
            Shape_EndShape = 0
        };

        enum PathEdgeType
        {
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_EndPath = 0,
            Edge_MaxCoord = 6
        };

        // src: PDB 1.10.155 (struct ShapePosInfo)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
                  NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned Pos;
            int StartX, StartY;
            int LastX, LastY;
            unsigned FillBase, StrokeBase;
            unsigned NumFillBits, NumStrokeBits;
            unsigned Fill0, Fill1, Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (class ShapeDataInterface: the abstract shape reader, slots by the PDB's order)
        class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
        {
        public:
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
            virtual unsigned GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coords, unsigned* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coords) const = 0;
            virtual void SkipPathData(ShapePosInfo* pos) const;

            unsigned CountPathEdges(ShapePosInfo* pos) const
            {
                PathEdgeType edgeType;
                float coords[Edge_MaxCoord];
                unsigned edgeCount = 0;
                while ((edgeType = ReadEdge(pos, coords)) != Edge_EndPath)
                    ++edgeCount;
                return edgeCount;
            }
        };

        // src: PDB 1.10.155 (class template ShapeDataFloatTempl: the base, then the members this function never reads)
        template <class ContT>
        class ShapeDataFloatTempl : public ShapeDataInterface
        {
        public:
            virtual unsigned GetFillStyleCount() const;
            virtual unsigned GetStrokeStyleCount() const;
            virtual void GetFillStyle(unsigned idx, FillStyleType* p) const;
            virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const;
            virtual unsigned GetStartingPos() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coords, unsigned* styles) const;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coords) const;

            unsigned char unknown010[0x58];
        };

        typedef ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> ShapeByteArray;

        // src: PDB 1.10.155 (struct MorphShapeData: the two containers, then the two shape readers)
        struct MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            Ptr<ShapeDataInterface> pMorphTo;
            ShapeByteArray Container1;
            ShapeByteArray Container2;
            ShapeDataFloatTempl<ShapeByteArray> ShapeData1;
            ShapeDataFloatTempl<ShapeByteArray> ShapeData2;
        };

        // src: PDB 1.10.155 (class template Rect: the library gives the float form 16-byte alignment)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() {}
            Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            const Rect& operator=(const Rect& rc)
            {
                SetRect(rc.x1, rc.y1, rc.x2, rc.y2);
                return *this;
            }
        };

        // src: PDB 1.10.155 (class template Matrix2x4: the float form is 16-byte aligned; the default constructor builds the identity)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1; this->M[0][1] = 0; this->M[0][2] = 0; this->M[0][3] = 0;
                this->M[1][0] = 0; this->M[1][1] = 1; this->M[1][2] = 0; this->M[1][3] = 0;
            }
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class MeshKeySetHandle: the manager pointer and the key set, 0x10 bytes; the other types are only named)
        class MeshKeyManager;
        class MeshKeySet;
        class MeshBase;
        class VertexOutput;

        class MeshKeySetHandle
        {
        public:
            MeshKeyManager* volatile pManager;
            MeshKeySet* volatile pKeySet;
        };

        // src: PDB 1.10.155 (class MeshProvider: the slots up to GetBounds are named; the rest are named by their vtable offset)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase* pmesh, VertexOutput* pout, unsigned flags) = 0;
            virtual void OnEvict(MeshBase* pmesh);
            virtual RectF GetIdentityBounds() const;
            virtual RectF GetBounds(const Matrix2F& m) const;
        };

        // src: PDB 1.10.155 (class MeshProvider_RCImpl: the counted base first, the provider interface at +0x10)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            MeshKeySetHandle hKeySet;
        };

        // src: PDB 1.10.155 (class ShapeMeshProvider)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            enum I9gType
            {
                I9gNone,
                I9gNormalSlice,
                I9gMergedSlice
            };

            struct DrawLayerType
            {
                unsigned StartPos;
                unsigned StartFill;
                unsigned FillCount;
                unsigned StrokeStyle;
                I9gType Image9GridType;
            };

            virtual RectF GetBounds(const Matrix2F& m) const;

        private:
            struct TmpPathInfoType
            {
                unsigned ShapeLayer;
                unsigned Pos;
                unsigned Styles[3];
                unsigned EdgeCount;
            };

            typedef ArrayStaticBuffPOD<TmpPathInfoType, 32, 2> TmpPathsArray;

            void acquireShapeData();
            void createDrawLayers(const TmpPathsArray& paths, size_t i1, size_t i2);
            bool checkI9gMergedSlice() const;
            bool checkI9gLayer(const DrawLayerType& dl) const;
            void perceiveImage9GridLayers();

            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            RectF IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421dab10 (function name)
        void ShapeMeshProvider::acquireShapeData()
        {
            const ShapeDataInterface* shape = pMorphData.GetPtr() ? &pMorphData->ShapeData1 : pShapeData;

            unsigned startPos = shape->GetStartingPos();
            ShapePosInfo posInfo(startPos);

            ShapePathType pathType;
            float coords[Edge_MaxCoord];
            unsigned styles[3];
            bool first = true;
            unsigned shapeLayer = 0;

            TmpPathsArray paths(Memory::GetGlobalHeap());
            Strokes = false;

            for (;;)
            {
                unsigned prevPos = posInfo.Pos;
                pathType = shape->ReadPathInfo(&posInfo, coords, styles);
                if (pathType == Shape_EndShape)
                    break;

                if (pathType == Shape_NewLayer && !first)
                    ++shapeLayer;

                TmpPathInfoType path;
                path.Pos = prevPos;
                path.ShapeLayer = shapeLayer;
                path.Styles[0] = styles[0];
                path.Styles[1] = styles[1];
                path.Styles[2] = styles[2];
                path.EdgeCount = shape->CountPathEdges(&posInfo);
                paths.PushBack(path);
                first = false;
            }

            size_t i;
            size_t j = 0;
            for (i = 0; i < paths.GetSize(); ++i)
            {
                if (paths[i].EdgeCount && (paths[i].Styles[0] || paths[i].Styles[1] || paths[i].Styles[2]))
                {
                    paths[j++] = paths[i];
                }
            }
            paths.CutAt(j);

            DrawLayers.Clear();
            FillToStyleTable.Clear();

            shapeLayer = 0;
            size_t prevIdx = 0;
            for (i = 0; i < paths.GetSize(); ++i)
            {
                if (shapeLayer != paths[i].ShapeLayer)
                {
                    createDrawLayers(paths, prevIdx, i);
                    prevIdx = i;
                    shapeLayer = paths[i].ShapeLayer;
                }
            }
            createDrawLayers(paths, prevIdx, paths.GetSize());
            IdentityBounds = GetBounds(Matrix2F());

            if (checkI9gMergedSlice())
            {
                DrawLayers.Resize(1);
                DrawLayers[0].Image9GridType = I9gMergedSlice;
            }
            else
            {
                perceiveImage9GridLayers();
            }
        }

        // src: PC_PDB_2019 0x1421deb70 (function name)
        // @f4-second-body 0x1421deb70
        void ShapeMeshProvider::perceiveImage9GridLayers()
        {
            for (size_t i = 0; i < DrawLayers.GetSize(); ++i)
            {
                DrawLayerType& dl = DrawLayers[i];
                if (dl.StrokeStyle == 0 && checkI9gLayer(dl))
                    dl.Image9GridType = I9gNormalSlice;
            }
        }
    }
}
}   // namespace f4m_1421dab10

// @f4 0x1421dafd0
namespace f4m_1421dafd0 {
// src: PC_PDB_2019 0x1421dafd0 (function name; parameter names tess, mtx, pout, drawLayerIdx, strokeStyleIdx, meshGenFlags and morphRatio)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source, in our own words.
namespace Scaleform
{
    typedef unsigned char UInt8;
    typedef unsigned short UInt16;
    typedef unsigned long UInt32;

    struct AllocInfo;

    // src: PDB 1.10.155 (class MemoryHeap: the allocation slots; the others are named by their vtable offset; overloaded slots are declared in the library's order)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo* = 0) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo* = 0) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class Memory: the global-heap entry points)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
        static void* AllocInHeap(MemoryHeap* heap, size_t size) { return heap->Alloc(size); }
        static void* AllocAutoHeap(const void* p, size_t size) { return DAT_146577eb0->AllocAutoHeap(p, size); }
        static void* Realloc(void* p, size_t newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: non-virtual AddRef and Release, kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; the destructor releases the object)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct ArrayDefaultPolicy: the capacity)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template AllocatorLH_POD)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct templates ArrayDataBase and ArrayData: Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template ArrayBase: the element access)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        ValueType& operator[](size_t pos) { return Data.Data[pos]; }
        const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template ArrayLH_POD: array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayStaticBuffPOD: the first Static elements live in the object)
    template <class T, int StaticCount, int StatTag>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD(MemoryHeap* heap = 0) : pHeap(heap), Size(0), Reserved(StaticCount), Data(Static) {}
        ~ArrayStaticBuffPOD() { Clear(); }

        void Clear()
        {
            if (Data != Static)
                Memory::Free(Data);
            Data = Static;
            Size = 0;
        }

        void PushBack(const T& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (T*)(pHeap ? Memory::AllocInHeap(pHeap, Reserved * sizeof(T)) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
            }
            Data[Size++] = val;
        }

        size_t GetSize() const { return Size; }
        T& operator[](size_t i) { return Data[i]; }
        const T& operator[](size_t i) const { return Data[i]; }

    private:
        ArrayStaticBuffPOD(const ArrayStaticBuffPOD&);
        const ArrayStaticBuffPOD& operator=(const ArrayStaticBuffPOD&);

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        T Static[StaticCount];
        T* Data;
    };

    // src: PDB 1.10.155 (class Log: the warning entry and the default log; the base counts references)
    class Log : public RefCountBase<Log, 2>
    {
    public:
        void LogWarning(const char*, ...);
        static Log* GetDefaultLog();
    };

    // the global log's accessor is out of line and has no name in the shared map
    // src: PDB 1.10.155 (Log::GetGlobalLog)
    Log* FUN_1421afab0();

    namespace Render
    {
        // src: PDB 1.10.155 (enums TessStyleFlags and FillMergeFlags)
        enum TessStyleFlags
        {
            TessStyleTranslucent = 1,
            TessStyleOpaque = 2,
            TessStyleFactorHalf = 4,
            TessStyleFactorOne = 8,
            TessStyleMixColors = 0x10,
            TessStyleUseColor2 = 0x20,
            TessStyleComplex = 0x8000
        };

        enum FillMergeFlags
        {
            FillMerge_None = 0,
            FillMerge_EAlpha = 1,
            FillMerge_Weight = 2,
            FillMerge_EAlpha_Weight = 3
        };

        // The tessellator's vertex flags, read as the library's header reads them.
        inline unsigned TessGetAlpha(unsigned bits) { return bits & 3; }
        inline unsigned TessGetFactor(unsigned bits) { return (bits >> 2) & 3; }
        inline unsigned TessGetUsedStyle(unsigned bits) { return (bits & TessStyleUseColor2) >> 5; }
        inline unsigned TessStyleMixesColors(unsigned bits) { return bits & TessStyleMixColors; }
        inline unsigned TessStyleIsComplex(unsigned bits) { return bits & TessStyleComplex; }

        // The library's edge-alpha factor table (four bytes, defined in another unit); the shared map does not name it.
        extern const UInt8 DAT_142eead34[4];

        // src: PDB 1.10.155 (class Color: the channels and the raw word share the storage)
        class Color
        {
        public:
            struct Rgb32
            {
                UInt8 Blue;
                UInt8 Green;
                UInt8 Red;
                UInt8 Alpha;
            };

            Color(const Color& c) { SetColor(c); }
            Color(UInt32 raw32) { SetColor(raw32); }

            void SetColor(const Color& c) { Raw = c.Raw; }
            void SetColor(UInt32 raw) { Raw = raw; }

            static Color Blend(Color, Color, float);

            union
            {
                Rgb32 Channels;
                UInt32 Raw;
            };
        };

        // src: PDB 1.10.155 (structs ComplexFill and DashArray: counted objects, only released here)
        struct ComplexFill : public RefCountBase<ComplexFill, 71>
        {
            unsigned char unknown010[0x40];
        };

        struct DashArray : public RefCountBase<DashArray, 71>
        {
            unsigned char unknown010[0x48];
        };

        // src: PDB 1.10.155 (structs FillStyleType and StrokeStyleType)
        struct FillStyleType
        {
            UInt32 Color;
            Ptr<ComplexFill> pFill;
        };

        struct StrokeStyleType
        {
            float Width;
            float Units;
            unsigned Flags;
            float Miter;
            UInt32 Color;
            Ptr<ComplexFill> pFill;
            Ptr<DashArray> pDashes;
        };

        // src: PDB 1.10.155 (class template Matrix2x4: the float form is 16-byte aligned; the default constructor builds the identity)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            inline Matrix2x4();

            void SetIdentity();
            void SetInverse(const Matrix2x4& m);
            inline Matrix2x4 GetInverse() const;
        };

        template <class T>
        inline Matrix2x4<T>::Matrix2x4()
        {
            SetIdentity();
        }

        // src: PC_PDB_2019 0x1421d7b60 (the game's kept copy of this header inline)
        template <class T>
        inline Matrix2x4<T> Matrix2x4<T>::GetInverse() const
        {
            Matrix2x4<T> inverse;
            inverse.SetInverse(*this);
            return inverse;
        }

        template <class T>
        void Matrix2x4<T>::SetIdentity()
        {
            M[0][0] = 1.0f;
            M[0][1] = 0.0f;
            M[0][2] = 0.0f;
            M[0][3] = 0.0f;
            M[1][0] = 0.0f;
            M[1][1] = 1.0f;
            M[1][2] = 0.0f;
            M[1][3] = 0.0f;
        }

        // src: PC_PDB_2019 0x1420cfec0 (the game's kept copy of this header member template)
        template <class T>
        void Matrix2x4<T>::SetInverse(const Matrix2x4& m)
        {
            T determinant = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (determinant == 0.0f)
            {
                SetIdentity();
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
            }
            else
            {
                T scale = 1.0f / determinant;
                M[0][0] = m.M[1][1] * scale;
                M[1][1] = m.M[0][0] * scale;
                M[0][1] = -m.M[0][1] * scale;
                M[1][0] = -m.M[1][0] * scale;
                M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
                M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
            }
        }

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (class template Rect: the library gives the float form 16-byte alignment)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (structs TessMesh and TessVertex, class TessBase: the tessellator's output interface)
        struct TessMesh
        {
            unsigned MeshIdx;
            unsigned Style1;
            unsigned Style2;
            unsigned Flags1;
            unsigned Flags2;
            unsigned StartVertex;
            unsigned VertexCount;
        };

        struct TessVertex
        {
            float x, y;
            unsigned Idx;
            UInt16 Styles[2];
            UInt16 Flags;
            UInt16 Mesh;
        };

        class TessBase
        {
        public:
            virtual ~TessBase() {}
            virtual void Clear() = 0;
            virtual float GetLastX() const = 0;
            virtual float GetLastY() const = 0;
            virtual void AddVertex(float, float) = 0;
            virtual void ClosePath() = 0;
            virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
            virtual void Transform(const Matrix2F&) = 0;
            virtual Matrix2F StretchTo(float, float, float, float) = 0;
            virtual unsigned GetVertexCount() const = 0;
            virtual unsigned GetMeshCount() const = 0;
            virtual unsigned GetMeshVertexCount(unsigned) const = 0;
            virtual unsigned GetMeshTriangleCount(unsigned) const = 0;
            virtual void GetMesh(unsigned, TessMesh*) const = 0;
            virtual unsigned GetVertices(TessMesh*, TessVertex*, unsigned) const = 0;
            virtual void GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const = 0;
        };

        // src: PDB 1.10.155 (struct VertexFormat: only named here; struct VertexXY16iCF32: the vertex the meshes are written in)
        struct VertexFormat;

        struct VertexXY16iCF32
        {
            short x, y;
            UInt32 Color;
            UInt8 Factors[4];
        };

        // The vertex type's format descriptor (a static member in the library); the shared map does not name it.
        extern VertexFormat DAT_143872f80;

        // src: PDB 1.10.155 (class VertexOutput: the mesh writer interface and its fill record)
        class VertexOutput
        {
        public:
            struct Fill
            {
                unsigned VertexCount;
                unsigned IndexCount;
                const VertexFormat* pFormat;
                unsigned FillIndex0, FillIndex1;
                unsigned MergeFlags;
                unsigned MeshIndex;
            };

            virtual ~VertexOutput() {}
            virtual bool BeginOutput(const Fill*, unsigned, const Matrix2F&) = 0;
            virtual void EndOutput() = 0;
            virtual void SetVertices(unsigned, unsigned, void*, unsigned) = 0;
            virtual void SetIndices(unsigned, unsigned, UInt16*, unsigned) = 0;
        };

        class MeshBase;
        class StrokeGenerator;
        struct ToleranceParams;

        // src: PDB 1.10.155 (class ShapeDataInterface: the abstract shape reader, slots by the PDB's order)
        class ShapeDataInterface : public RefCountBase<ShapeDataInterface, 71>
        {
        public:
            virtual bool IsEmpty() const;
            virtual unsigned GetFillStyleCount() const = 0;
            virtual unsigned GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned, FillStyleType*) const = 0;
            virtual void GetStrokeStyle(unsigned, StrokeStyleType*) const = 0;
        };

        // src: PDB 1.10.155 (struct MorphShapeData: the shape morphed to, then the containers and readers this function never reads)
        struct MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            Ptr<ShapeDataInterface> pMorphTo;
            unsigned char unknown018[0x100];
        };

        // src: PDB 1.10.155 (class MeshKeySetHandle: the manager pointer and the key set, 0x10 bytes; the other types are only named)
        class MeshKeyManager;
        class MeshKeySet;

        class MeshKeySetHandle
        {
        public:
            MeshKeyManager* volatile pManager;
            MeshKeySet* volatile pKeySet;
        };

        // src: PDB 1.10.155 (class MeshProvider: the slots up to GetFillCount)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void AddRef();
            virtual void Release();
            virtual bool GetData(MeshBase*, VertexOutput*, unsigned) = 0;
            virtual void OnEvict(MeshBase*);
            virtual RectF GetIdentityBounds() const;
            virtual RectF GetBounds(const Matrix2F&) const;
            virtual RectF GetCorrectBounds(const Matrix2F&, float, StrokeGenerator*, const ToleranceParams*) const;
            virtual bool HitTestShape(const Matrix2F&, float, float, float, StrokeGenerator*, const ToleranceParams*) const;
            virtual unsigned GetLayerCount() const;
            virtual unsigned GetFillCount(unsigned, unsigned) const;
        };

        // src: PDB 1.10.155 (class MeshProvider_RCImpl: the counted base first, the provider interface at +0x10)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            MeshKeySetHandle hKeySet;
        };

        // src: PDB 1.10.155 (class ShapeMeshProvider)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            enum I9gType
            {
                I9gNone,
                I9gNormalSlice,
                I9gMergedSlice
            };

            struct DrawLayerType
            {
                unsigned StartPos;
                unsigned StartFill;
                unsigned FillCount;
                unsigned StrokeStyle;
                I9gType Image9GridType;
            };

            virtual unsigned GetFillCount(unsigned drawLayer, unsigned meshGenFlags) const;

            unsigned GetFillStyleCount() const { return pShapeData->GetFillStyleCount(); }
            void GetFillStyle(unsigned idx, FillStyleType* f1, float morphRatio) const;
            void GetStrokeStyle(unsigned idx, StrokeStyleType* s1, float morphRatio) const;
            unsigned GetStyleByFillIdx(unsigned drawLayer, unsigned fillIdx) const
            {
                return FillToStyleTable[DrawLayers[drawLayer].StartFill + fillIdx];
            }

        private:
            bool createNullMesh(VertexOutput* pout, unsigned drawLayer, unsigned meshGenFlags);
            bool acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                                   unsigned drawLayerIdx, unsigned strokeStyleIdx, unsigned meshGenFlags,
                                   float morphRatio);

            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            RectF IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421d7a20
        // @f4-second-body 0x1421d7a20
        void ShapeMeshProvider::GetFillStyle(unsigned idx, FillStyleType* f1, float morphRatio) const
        {
            pShapeData->GetFillStyle(idx, f1);
            if (pMorphData.GetPtr() == 0 || morphRatio == 0)
                return;

            FillStyleType f2;
            pMorphData->pMorphTo->GetFillStyle(idx, &f2);

            if (f1->pFill.GetPtr() == 0)
            {
                f1->Color = Color::Blend(Color(f1->Color), Color(f2.Color), morphRatio).Raw;
                return;
            }
        }

        // src: PC_PDB_2019 0x1421dafd0
        bool ShapeMeshProvider::acquireTessMeshes(TessBase* tess, const Matrix2F& mtx, VertexOutput* pout,
                                                  unsigned drawLayerIdx, unsigned strokeStyleIdx,
                                                  unsigned meshGenFlags, float morphRatio)
        {
            VertexXY16iCF32 meshVerC[256];          // the library's vertex buffer size
            TessVertex tessVer[256];
            UInt16 tri[256 * 3];                    // the library's triangle buffer size, three indices a triangle
            TessMesh tessMesh;
            StrokeStyleType strokeStyle;
            ArrayStaticBuffPOD<VertexOutput::Fill, 16, 2> fills(Memory::GetGlobalHeap());
            ArrayStaticBuffPOD<unsigned, 16, 2> fillIndexByStyle(Memory::GetGlobalHeap());

            if (tess->GetMeshCount() == 0 || tess->GetVertexCount() == 0)
            {
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (strokeStyleIdx == 0)
            {
                unsigned n;
                unsigned styleTotal = GetFillStyleCount() + 1;  // fill styles are numbered from 1
                for (n = 0; n < styleTotal; ++n)
                    fillIndexByStyle.PushBack(0);

                unsigned fillTotal = GetFillCount(drawLayerIdx, meshGenFlags);
                for (n = 0; n < fillTotal; ++n)
                {
                    unsigned style = GetStyleByFillIdx(drawLayerIdx, n);
                    fillIndexByStyle[style] = n;
                }
            }
            else
            {
                GetStrokeStyle(strokeStyleIdx, &strokeStyle, morphRatio);
            }

            tess->Transform(mtx.GetInverse());

            // the 16-bit vertex range, four units in from each end
            Matrix2F m16i = tess->StretchTo(-32768 + 4, -32768 + 4, 32768 - 4, 32768 - 4);

            unsigned meshNum;
            unsigned vertexTotal = 0;
            for (meshNum = 0; meshNum < tess->GetMeshCount(); ++meshNum)
            {
                VertexOutput::Fill vfill;

                tess->GetMesh(meshNum, &tessMesh);

                vfill.VertexCount = tess->GetMeshVertexCount(meshNum);
                vfill.IndexCount = tess->GetMeshTriangleCount(meshNum) * 3;
                if (vfill.VertexCount && vfill.IndexCount)
                {
                    vfill.pFormat = &DAT_143872f80;    // the vertex type's format
                    vfill.FillIndex0 = 0;
                    vfill.FillIndex1 = 0;
                    if (strokeStyleIdx == 0)
                    {
                        vfill.FillIndex0 = fillIndexByStyle[tessMesh.Style1];
                        vfill.FillIndex1 = fillIndexByStyle[tessMesh.Style2];
                    }
                    vfill.MergeFlags = FillMerge_EAlpha;
                    if (TessStyleIsComplex(tessMesh.Flags1))
                        vfill.MergeFlags |= FillMerge_Weight;

                    vfill.MeshIndex = meshNum;

                    fills.PushBack(vfill);
                    vertexTotal += tessMesh.VertexCount;
                }
            }

            if (fills.GetSize() == 0)
            {
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (vertexTotal > 65535)
            {
                Log* sink = FUN_1421afab0();
                if (sink == 0)
                    sink = Log::GetDefaultLog();
                if (sink)
                    sink->LogWarning("Render_ShapeMeshProvider: More than 65535 vertices, the shape cannot be displayed");
                return createNullMesh(pout, drawLayerIdx, meshGenFlags);
            }

            if (!pout->BeginOutput(&fills[0], (unsigned)fills.GetSize(), m16i))
                return false;

            unsigned outIdx;
            unsigned lastStyleA = 0;
            unsigned lastStyleB = 0;
            FillStyleType f1, f2;
            for (outIdx = 0; outIdx < fills.GetSize(); ++outIdx)
            {
                const VertexOutput::Fill& outFill = fills[outIdx];
                tess->GetMesh(outFill.MeshIndex, &tessMesh);

                unsigned first = 0;
                unsigned got;
                while ((got = tess->GetVertices(&tessMesh, tessVer, 256)) > 0)
                {
                    unsigned k;
                    for (k = 0; k < got; ++k)
                    {
                        const TessVertex& src = tessVer[k];
                        VertexXY16iCF32& dst = meshVerC[k];
                        dst.x = (short)floorf((src.x < 0) ? src.x - 0.5f : src.x + 0.5f);
                        dst.y = (short)floorf((src.y < 0) ? src.y - 0.5f : src.y + 0.5f);
                        if (strokeStyleIdx)
                        {
                            dst.Color = strokeStyle.Color;
                        }
                        else
                        {
                            dst.Color = 0;
                            if (!TessStyleIsComplex(src.Flags))
                            {
                                if (TessStyleMixesColors(src.Flags))
                                {
                                    if (lastStyleA != src.Styles[0])
                                    {
                                        GetFillStyle(src.Styles[0], &f1, morphRatio);
                                        lastStyleA = src.Styles[0];
                                    }
                                    if (lastStyleB != src.Styles[1])
                                    {
                                        GetFillStyle(src.Styles[1], &f2, morphRatio);
                                        lastStyleB = src.Styles[1];
                                    }
                                    dst.Color = ((f1.Color & 0xFEFEFEFE) >> 1) | ((f2.Color & 0xFEFEFEFE) >> 1);
                                }
                                else
                                {
                                    if (lastStyleA != src.Styles[TessGetUsedStyle(src.Flags)])
                                    {
                                        GetFillStyle(src.Styles[TessGetUsedStyle(src.Flags)], &f1, morphRatio);
                                        lastStyleA = src.Styles[TessGetUsedStyle(src.Flags)];
                                    }
                                    dst.Color = f1.Color;
                                }
                            }
                        }
                        dst.Factors[0] = DAT_142eead34[TessGetAlpha(src.Flags)];
                        dst.Factors[1] = DAT_142eead34[TessGetFactor(src.Flags)];
                    }
                    pout->SetVertices(outIdx, first, meshVerC, got);
                    first += got;
                }

                first = 0;
                unsigned triTotal = tess->GetMeshTriangleCount(outFill.MeshIndex);
                while (first < triTotal)
                {
                    unsigned batch = 256;
                    if (first + batch > triTotal)
                    {
                        batch = triTotal - first;
                        if (batch == 0)
                            break;
                    }
                    tess->GetTrianglesI16(outFill.MeshIndex, tri, first, batch);
                    pout->SetIndices(outIdx, first * 3, tri, batch * 3);
                    first += batch;
                }
            }

            pout->EndOutput();
            return true;
        }
    }
}
}   // namespace f4m_1421dafd0
