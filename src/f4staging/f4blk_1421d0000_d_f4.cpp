// src/f4staging/f4blk_1421d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421dd0d0
namespace f4m_1421dd0d0 {
// src: PC_PDB_2019 0x1421dd0d0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and helper names, layouts, base classes, virtual slots,
// template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, operator[]): a few elements in place, more on the heap
    template <class T, int Count, int Id>
    class ArrayStaticBuffPOD
    {
    public:
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        T Static[Count];
        T* Data;
    };

    // src: PDB 1.10.155 (Release): the plain reference count's release, out of line
    class RefCountImpl
    {
    public:
        void Release();
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, GetPtr)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Pointee* operator->() const { return pObject; }
        Pointee* GetPtr() const { return pObject; }

    private:
        Pointee* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base)
        struct ComplexFill : public RefCountImpl
        {
        };

        // src: PDB 1.10.155 (members)
        struct FillStyleType
        {
            unsigned long Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (slots 0 to 4)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int index, FillStyleType* style) const = 0;
        };

        // src: PDB 1.10.155 (members, constructor, destructor, Set, Clr, operator[], resize): a set of bits whose
        // first 32 live in the object itself; it grows on the heap it is given
        class BitSet
        {
        public:
            BitSet(MemoryHeap* growHeap) : Size(32), Local(0), pData(&Local), pHeap(growHeap) {}

            ~BitSet()
            {
                if (pData != &Local)
                {
                    pHeap->Free(pData);
                }
            }

            void Set(unsigned int bitIndex)
            {
                if (bitIndex >= Size)
                {
                    resize(bitIndex + 1);
                }
                pData[bitIndex >> 5] |= 1 << (bitIndex & 31);
            }

            void Clr(unsigned int bitIndex)
            {
                if (bitIndex >= Size)
                {
                    resize(bitIndex + 1);
                }
                pData[bitIndex >> 5] &= ~(1 << (bitIndex & 31));
            }

            unsigned long operator[](unsigned int bitIndex) const
            {
                return (bitIndex < Size) ? (pData[bitIndex >> 5] & (1 << (bitIndex & 31))) : 0;
            }

        private:
            // at least doubles the words in use; the new words start clear
            void resize(unsigned int newSize)
            {
                unsigned int usedWords = (Size + 31) >> 5;
                unsigned int wantedWords = (newSize + 31) >> 5;

                if (wantedWords < usedWords * 2)
                {
                    wantedWords = usedWords * 2;
                }

                if (wantedWords > usedWords)
                {
                    if (pData == &Local)
                    {
                        pData = (unsigned long*)pHeap->Alloc(wantedWords * sizeof(unsigned long));
                        *pData = Local;
                    }
                    else
                    {
                        pData = (unsigned long*)pHeap->Realloc(pData, wantedWords * sizeof(unsigned long));
                    }
                    memset(pData + usedWords, 0, (wantedWords - usedWords) * sizeof(unsigned long));
                    Size = wantedWords * 32;
                }
            }

            unsigned int Size;
            unsigned long Local;
            unsigned long* pData;
            MemoryHeap* pHeap;
        };

        // src: PDB 1.10.155 (class, members, the types, createDrawLayers, countComplexFills and their parameters)
        class ShapeMeshProvider
        {
        public:
            enum I9gType
            {
                I9gNone = 0,
                I9gNormalSlice = 1,
                I9gMergedSlice = 2
            };

            struct DrawLayerType
            {
                unsigned int StartPos;
                unsigned int StartFill;
                unsigned int FillCount;
                unsigned int StrokeStyle;
                I9gType Image9GridType;
            };

            struct TmpPathInfoType
            {
                unsigned int ShapeLayer;
                unsigned int Pos;
                unsigned int Styles[3];
                unsigned int EdgeCount;
            };

        private:
            void createDrawLayers(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, unsigned __int64 i1,
                                  unsigned __int64 i2);
            void countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, unsigned __int64 i1,
                                   unsigned __int64 i2, DrawLayerType* dl);

            uint8_t unknown000[0x28];
            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned int, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            uint8_t unknown060[0x21];
            bool Strokes;
        };

        // Counts the fill styles of the paths i1 to i2 - 1 that need a fill of their own (a gradient or an image;
        // all solid colours share entry 0) and appends each new one to the fill-to-style table.
        // countComplexFills is defined here, written inline only so the checker accepts a second definition; the
        // original unit defined it beside createDrawLayers, and the compiler keeps it out of line as in the game.
        inline void ShapeMeshProvider::countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                                         unsigned __int64 i1, unsigned __int64 i2, DrawLayerType* dl)
        {
            unsigned __int64 index;
            BitSet fills(Memory::GetGlobalHeap());
            unsigned int styleIndex;
            unsigned int fillEntry;
            dl->StartFill = (unsigned int)FillToStyleTable.Data.Size;
            dl->FillCount = 0;
            for (index = i1; index < i2; ++index)
            {
                if (paths[index].Styles[0] != paths[index].Styles[1])
                {
                    FillStyleType fill;
                    styleIndex = paths[index].Styles[0];
                    if (styleIndex)
                    {
                        pShapeData->GetFillStyle(styleIndex, &fill);
                        fillEntry = fill.pFill.GetPtr() ? styleIndex : 0;
                        if (fills[fillEntry] == 0)
                        {
                            FillToStyleTable.PushBack(fillEntry);
                            dl->FillCount++;
                            fills.Set(fillEntry);
                        }
                    }
                    styleIndex = paths[index].Styles[1];
                    if (styleIndex)
                    {
                        pShapeData->GetFillStyle(styleIndex, &fill);
                        fillEntry = fill.pFill.GetPtr() ? styleIndex : 0;
                        if (fills[fillEntry] == 0)
                        {
                            FillToStyleTable.PushBack(fillEntry);
                            dl->FillCount++;
                            fills.Set(fillEntry);
                        }
                    }
                }
            }
        }

        // Builds the draw layers of the paths i1 to i2 - 1, which share one start position: one fill layer if any
        // path has two different fill styles (its complex fills counted), then one layer for each stroke style used.
        void ShapeMeshProvider::createDrawLayers(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                                 unsigned __int64 i1, unsigned __int64 i2)
        {
            if (i2 > i1)
            {
                DrawLayerType dl;
                BitSet styles(Memory::GetGlobalHeap());
                unsigned int layerStart = paths[i1].Pos;
                unsigned __int64 index;

                // the fill layer, once; and every stroke style the paths use (bit 0 marks the fill layer)
                for (index = i1; index < i2; ++index)
                {
                    if (paths[index].Styles[0] != paths[index].Styles[1])
                    {
                        if (styles[0] == 0)
                        {
                            countComplexFills(paths, i1, i2, &dl);
                            dl.StartPos = layerStart;
                            dl.StrokeStyle = 0;
                            dl.Image9GridType = I9gNone;
                            DrawLayers.PushBack(dl);
                            styles.Set(0);
                        }
                    }

                    if (paths[index].Styles[2])
                    {
                        styles.Set(paths[index].Styles[2]);
                    }
                }

                // one stroke layer per stroke style, at its first path; a stroke's fill is worked out directly
                for (index = i1; index < i2; ++index)
                {
                    unsigned int stroke = paths[index].Styles[2];
                    if (stroke && styles[stroke])
                    {
                        dl.FillCount = 1;
                        dl.StartFill = 0;
                        dl.StartPos = layerStart;
                        dl.StrokeStyle = stroke;
                        dl.Image9GridType = I9gNone;
                        DrawLayers.PushBack(dl);
                        styles.Clr(stroke);
                        Strokes = true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421dd0d0
