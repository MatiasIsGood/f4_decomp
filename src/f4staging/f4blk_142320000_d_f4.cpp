// src/f4staging/f4blk_142320000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14232d2f0
namespace f4m_14232d2f0 {
// src: PC_PDB_2019 0x14232d2f0 (function name, parameter names, the locals fd, gi and tempBatchVF)
// src: PDB 1.10.155 (class, member and helper names, layouts, base classes, template arguments, enums, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        struct VertexFormat;
    }
}

extern Scaleform::Render::VertexFormat DAT_143872f80;   // Scaleform::Render::VertexXY16iCF32::Format (src: PDB 1.10.155)
extern Scaleform::Render::VertexFormat DAT_143872f08;   // Scaleform::Render::VertexXY16i::Format (src: PDB 1.10.155)

namespace Scaleform
{
    namespace Render
    {
        struct FillTypeMergeInfo;
    }
}

// Scaleform::Render::FillTypeMergeTable (src: PDB 1.10.155)
extern Scaleform::Render::FillTypeMergeInfo DAT_1438728c0[11];

namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, AddRef, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();
        void AddRef();
        void Release();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    template <class Parent, int Group>
    class RefCountBaseStatImpl : public Parent
    {
    };

    template <class T, int Group>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Group>
    {
    };

    template <class T, int Group>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Group>
    {
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator=, conversion, operator->, GetPtr); the
    // library declares each of these members forced inline, and so do we
    template <class T>
    class Ptr
    {
    public:
        __forceinline Ptr() : pObject(0) {}

        __forceinline Ptr(const Ptr& other)
        {
            if (other.pObject)
                other.pObject->AddRef();
            pObject = other.pObject;
        }

        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        // takes over the reference the caller already holds
        __forceinline const Ptr& operator=(T& rnew)
        {
            if (pObject)
                pObject->Release();
            pObject = &rnew;
            return *this;
        }

        __forceinline const Ptr& operator=(T* pnew)
        {
            if (pnew)
                pnew->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pnew;
            return *this;
        }

        __forceinline T* GetPtr() const { return pObject; }
        __forceinline T* operator->() const { return pObject; }
        __forceinline operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (Construct, ConstructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new (p) T(); }
        static void Construct(void* p, const T& source) { ::new (p) T(source); }

        static void ConstructArray(void* p, unsigned __int64 count)
        {
            unsigned char* pbytes = static_cast<unsigned char*>(p);
            for (unsigned __int64 n = 0; n < count; ++n, pbytes += sizeof(T))
                Construct(pbytes);
        }
    };

    template <int Id>
    struct AllocatorBaseLH
    {
    };

    template <class T, int Id>
    struct AllocatorLH : public AllocatorBaseLH<Id>, public ConstructorMov<T>
    {
    };

    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (Resize, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > previousSize)
                Allocation::ConstructArray(this->Data + previousSize, newSize - previousSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, Resize, GetSize, operator[], PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, RemoveNode)
    template <class T>
    struct ListNode
    {
        // unlinks the node; its links are left pointing nowhere
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(~static_cast<unsigned __int64>(0));
            pNext = reinterpret_cast<T*>(~static_cast<unsigned __int64>(0));
        }

        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class Image;
        class GradientData;
        class TextureManager;
        class MeshBase;
        class VertexOutput;
        class Renderer2DImpl;
        class ComplexMesh;

        // src: PDB 1.10.155 (enumerators used here)
        enum FillType
        {
            Fill_None = 0,
            Fill_Mask = 1,
            Fill_SolidColor = 2,
            Fill_VColor = 3,
            Fill_Image = 4,
            Fill_Gradient = 5,
            Fill_VColor_TestKey = 6
        };

        // src: PDB 1.10.155 (enumerators used here)
        enum PrimitiveFillType
        {
            PrimFill_None = 0,
            PrimFill_Mask = 1,
            PrimFill_SolidColor = 2,
            PrimFill_VColor = 3,
            PrimFill_VColor_EAlpha = 4,
            PrimFill_Texture = 5,
            PrimFill_Texture_EAlpha = 6,
            PrimFill_Texture_VColor = 7,
            PrimFill_Texture_VColor_EAlpha = 8,
            PrimFill_2Texture = 9,
            PrimFill_2Texture_EAlpha = 10
        };

        // src: PDB 1.10.155 (enumerator used here)
        enum FillMergeFlags
        {
            FillMerge_Weight = 2
        };

        // src: PDB 1.10.155 (member, default constructor)
        struct ImageFillMode
        {
            ImageFillMode() : Fill(0) {}

            unsigned char Fill;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
            uint8_t unknown004[0x14];
        };

        // src: PDB 1.10.155 (members, constructor); the PDB's three-member union
        class FillData
        {
        public:
            FillData(FillType type = Fill_VColor);

            FillType Type;
            union
            {
                unsigned long Color;
                GradientData* pGradient;
                Image* pImage;
            };
            PrimitiveFillType PrimFill;
            ImageFillMode FillMode;
            const VertexFormat* pVFormat;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        // src: PDB 1.10.155 (base, operator=)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            // element by element
            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                this->M[0][0] = m.M[0][0];
                this->M[0][1] = m.M[0][1];
                this->M[0][2] = m.M[0][2];
                this->M[0][3] = m.M[0][3];
                this->M[1][0] = m.M[1][0];
                this->M[1][1] = m.M[1][1];
                this->M[1][2] = m.M[1][2];
                this->M[1][3] = m.M[1][3];
                return *this;
            }
        };

        // src: PDB 1.10.155 (class, its reference-count base)
        class Texture : public RefCountBase<Texture, 72>
        {
        };

        // src: PDB 1.10.155 (member, constructor from a raw colour)
        class Color
        {
        public:
            Color(unsigned long raw) : Raw(raw) {}

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct PrimitiveFillData
        {
            PrimitiveFillData(PrimitiveFillType type, const VertexFormat* format) :
                Type(type), SolidColor(0), pFormat(format)
            {
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (members)
        struct FillTypeMergeInfo
        {
            unsigned char F0;
            unsigned char F1;
            unsigned char MergeFlags;
            unsigned char Result;
        };

        // src: PDB 1.10.155 (base, member, GetType, GetVertexFormat)
        class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, 71>
        {
        public:
            PrimitiveFillType GetType() const { return Data.Type; }
            const VertexFormat* GetVertexFormat() const { return Data.pFormat; }

            const PrimitiveFillData Data;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (slots 0 to 2 and 21; its virtual AddRef and Release come from its reference-count base,
        // declared here on the stand-in)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual Texture* GetTexture(TextureManager* manager);
        };

        // src: PDB 1.10.155 (CreateFill, CreateMergedFill, createGradientImage)
        class PrimitiveFillManager
        {
        public:
            PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);
            PrimitiveFill* CreateMergedFill(unsigned int mergeFlags, const VertexFormat* vformat,
                const FillData* fd0, const FillData* fd1, Ptr<Image>* gradientImg0, Ptr<Image>* gradientImg1,
                TextureManager* textureManager, float morphRatio);

        private:
            Image* createGradientImage(GradientData* gradient, float morphRatio);
        };

        // src: PDB 1.10.155 (slot 0, slot 11)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void GetFillData(FillData* data, unsigned int layer, unsigned int fillIndex,
                unsigned int meshGenFlags);
        };

        // src: PDB 1.10.155 (enumerator used here)
        class MeshCacheItem
        {
        public:
            enum MeshType
            {
                Mesh_Complex = 1
            };
        };

        // src: PDB 1.10.155 (base, slot 61, slot 66)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual TextureManager* GetTextureManager() const = 0;
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat,
                const VertexFormat** single, const VertexFormat** batch, const VertexFormat** instanced,
                unsigned int meshType) = 0;
        };

        // src: PDB 1.10.155 (members)
        class VertexOutput
        {
        public:
            struct Fill
            {
                unsigned int VertexCount;
                unsigned int IndexCount;
                const VertexFormat* pFormat;
                unsigned int FillIndex0;
                unsigned int FillIndex1;
                unsigned int MergeFlags;
                unsigned int MeshIndex;
            };
        };

        // src: PDB 1.10.155 (base, members, GetProvider, GetRenderer, GetMorphRatio, GetLayer, GetMeshGenFlags)
        class MeshBase : public RefCountBase<MeshBase, 68>
        {
        public:
            MeshProvider* GetProvider() const { return pProvider; }
            Renderer2DImpl* GetRenderer() const { return pRenderer2D; }
            float GetMorphRatio() const { return MorphRatio; }
            unsigned int GetLayer() const { return Layer; }
            unsigned int GetMeshGenFlags() const { return MGFlags; }

            uint8_t unknown010[0x40];
            Renderer2DImpl* pRenderer2D;
            Ptr<MeshProvider> pProvider;
            uint8_t unknown060[0x30];
            float MorphRatio;
            unsigned int Layer;
            unsigned int MGFlags;
            uint8_t unknown09c[0x4];
        };

        // src: PDB 1.10.155 (base, nested types, members, InitFillRecords, updateFillMatrixCache)
        class ComplexMesh : public MeshBase
        {
        public:
            struct UpdateNode : public ListNode<UpdateNode>
            {
            };

            struct FillRecord
            {
                Ptr<PrimitiveFill> pFill;
                const VertexFormat* pFormats[2];
                unsigned int IndexOffset;
                unsigned int IndexCount;
                unsigned __int64 VertexByteOffset;
                unsigned int VertexCount;
                unsigned int FillMatrixIndex[2];
                unsigned int MergeFlags;
            };

            bool InitFillRecords(const VertexOutput::Fill* fills, unsigned int fillRecordCount,
                const Matrix2x4<float>& vertexMatrix, HAL* hal, unsigned __int64* vbSize, unsigned int* vertexCount,
                unsigned int* indexCount);

        private:
            void updateFillMatrixCache(const Matrix2x4<float>& vertexMatrix);

        public:
            UpdateNode UpdateListNode;
            PrimitiveFillManager* pFillManager;
            uint8_t unknown0b8[0x18];
            Matrix2x4<float> VertexMatrix;
            ArrayLH<FillRecord, 2, ArrayDefaultPolicy> FillRecords;
            uint8_t unknown108[0x18];
            ArrayLH<Ptr<Image>, 2, ArrayDefaultPolicy> GradientImages;
        };

        // src: PDB 1.10.155 (AddComplexMeshToUpdateList; protected, so the mesh is a friend)
        class Renderer2DImpl
        {
            friend class ComplexMesh;

        protected:
            void AddComplexMeshToUpdateList(ComplexMesh::UpdateNode& node);
        };

        // FillData::FillData(FillType) (src: PDB 1.10.155): every fill starts as vertex colour; a mask fill takes
        // the mask primitive and the plain position format. Defined here as the original unit defines it, beside
        // InitFillRecords; the compiler inlines it here, as in the game.
        FillData::FillData(FillType type) :
            Type(type), Color(0), PrimFill(PrimFill_VColor_EAlpha), FillMode(), pVFormat(&DAT_143872f80)
        {
            if (type == Fill_Mask)
            {
                PrimFill = PrimFill_Mask;
                pVFormat = &DAT_143872f08;
            }
        }

        // GetMergedFillType (src: PDB 1.10.155): the primitive fill for two fill types and the merge flags, looked up
        // in the merge table (its last row ends the search). Defined here as the original unit defines it, beside
        // its caller; the compiler inlines it into CreateMergedFill, as in the game.
        PrimitiveFillType GetMergedFillType(FillType ft0, FillType ft1, unsigned int mergeFlags)
        {
            FillTypeMergeInfo* prow = DAT_1438728c0;
            do
            {
                if ((prow->F0 == ft0) && (mergeFlags == prow->MergeFlags))
                    if ((prow->F1 == ft1) || (!(mergeFlags & FillMerge_Weight)))
                        break;
                prow++;
            } while (prow->F0 != Fill_None);
            return static_cast<PrimitiveFillType>(prow->Result);
        }

        // PrimitiveFillManager::CreateMergedFill (src: PDB 1.10.155): gradients become images first, then the two
        // fills are merged into one primitive fill. Defined here as the original unit defines it, beside
        // InitFillRecords; the compiler keeps it out of line, as in the game, and sees from its body that the
        // gradient images' addresses go nowhere else.
        PrimitiveFill* PrimitiveFillManager::CreateMergedFill(unsigned int mergeFlags,
            const VertexFormat* vformat, const FillData* fd0, const FillData* fd1, Ptr<Image>* gradientImg0,
            Ptr<Image>* gradientImg1, TextureManager* textureManager, float morphRatio)
        {
            FillType type0 = fd0->Type;
            FillType type1 = fd1->Type;
            Image* pimage0 = fd0->pImage;
            Image* pimage1 = fd1->pImage;

            if (type0 == Fill_Gradient)
            {
                *gradientImg0 = *createGradientImage(fd0->pGradient, morphRatio);
                pimage0 = *gradientImg0;
                type0 = Fill_Image;
            }
            if (type1 == Fill_Gradient)
            {
                *gradientImg1 = *createGradientImage(fd1->pGradient, morphRatio);
                pimage1 = *gradientImg1;
                type1 = Fill_Image;
            }

            if (type0 == Fill_VColor_TestKey)
                type0 = Fill_VColor;
            if (type1 == Fill_VColor_TestKey)
                type1 = Fill_VColor;

            PrimitiveFillType mergedType = GetMergedFillType(type0, type1, mergeFlags);
            PrimitiveFillData data(mergedType, vformat);

            switch (mergedType)
            {
            case PrimFill_Mask:
                break;

            case PrimFill_SolidColor:
                data.SolidColor = fd0->Color;
                break;

            case PrimFill_VColor:
            case PrimFill_VColor_EAlpha:
                if (fd0->Type == Fill_VColor_TestKey)
                    data.SolidColor = fd0->Color;
                break;

            case PrimFill_2Texture:
            case PrimFill_2Texture_EAlpha:
                data.Textures[1] = pimage1->GetTexture(textureManager);
                data.FillModes[1] = fd1->FillMode;
                // and the first texture as for one
            case PrimFill_Texture:
            case PrimFill_Texture_VColor:
            case PrimFill_Texture_EAlpha:
            case PrimFill_Texture_VColor_EAlpha:
                data.Textures[0] = pimage0->GetTexture(textureManager);
                data.FillModes[0] = fd0->FillMode;
                break;

            default:
                return 0;
            }

            return CreateFill(data);
        }

        bool ComplexMesh::InitFillRecords(const VertexOutput::Fill* fills, unsigned int fillRecordCount,
            const Matrix2x4<float>& vertexMatrix, HAL* hal, unsigned __int64* vbSize, unsigned int* vertexCount,
            unsigned int* indexCount)
        {
            FillRecords.Resize(fillRecordCount);
            if (FillRecords.GetSize() != fillRecordCount)
                return false;

            TextureManager* textures = hal->GetTextureManager();

            // a mesh still queued for an update is taken off the queue
            if (UpdateListNode.pPrev)
            {
                UpdateListNode.RemoveNode();
                UpdateListNode.pPrev = UpdateListNode.pNext = 0;
            }

            *vbSize = 0;
            *vertexCount = *indexCount = 0;

            // one record per fill: its primitive fill (two fills merged where the edges are blended), the
            // hardware vertex formats and its place in the buffers
            for (unsigned int i = 0; i < fillRecordCount; i++)
            {
                const VertexOutput::Fill& fill = fills[i];
                FillRecord& record = FillRecords[i];

                FillData fd[2];
                Ptr<Image> gi[2];
                GetProvider()->GetFillData(&fd[0], GetLayer(), fill.FillIndex0, GetMeshGenFlags());
                if (fill.MergeFlags & FillMerge_Weight)
                    GetProvider()->GetFillData(&fd[1], GetLayer(), fill.FillIndex1, GetMeshGenFlags());

                record.pFill = *pFillManager->CreateMergedFill(fill.MergeFlags, fill.pFormat, &fd[0], &fd[1], &gi[0],
                    &gi[1], textures, GetMorphRatio());
                if (!record.pFill)
                    return false;

                // an image fill needs the mesh on the renderer's update list
                if (!UpdateListNode.pPrev && (fd[0].Type == Fill_Image || fd[1].Type == Fill_Image))
                    GetRenderer()->AddComplexMeshToUpdateList(UpdateListNode);

                record.IndexOffset = *indexCount;
                record.IndexCount = fill.IndexCount;
                record.VertexByteOffset = *vbSize;
                record.VertexCount = fill.VertexCount;
                record.FillMatrixIndex[0] = fill.FillIndex0;
                record.FillMatrixIndex[1] = fill.FillIndex1;
                record.MergeFlags = fill.MergeFlags;

                // the gradient images stay referenced so that their textures can be built again
                if (gi[0])
                    GradientImages.PushBack(gi[0]);
                if (gi[1])
                    GradientImages.PushBack(gi[1]);

                const VertexFormat* tempBatchVF;
                hal->MapVertexFormat(record.pFill->GetType(), record.pFill->GetVertexFormat(), &record.pFormats[0],
                    &tempBatchVF, &record.pFormats[1], MeshCacheItem::Mesh_Complex);

                *vbSize += record.pFormats[0]->Size * fill.VertexCount;
                *vertexCount += fill.VertexCount;
                *indexCount += fill.IndexCount;
            }

            VertexMatrix = vertexMatrix;
            updateFillMatrixCache(vertexMatrix);
            return true;
        }
    }
}
}   // namespace f4m_14232d2f0

// @f4 0x14232d960
namespace f4m_14232d960 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): inserting one element; later elements move up by one.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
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
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

class RefCountVImpl
{
public:
    // RefCountVImpl::AddRef and Release; the shared symbol list does not name these two yet.
    void FUN_14210ebf0();
    void FUN_14210ec90();
    void AddRef() { FUN_14210ebf0(); }
    void Release() { FUN_14210ec90(); }
};

namespace Render {
class MatrixPoolImpl
{
public:
    struct DataHeader
    {
        void* pPage;
        unsigned RefCount;
    };

    struct EntryHandle
    {
        DataHeader* pHeader;
    };

    class HMatrix
    {
    public:
        HMatrix() : pHandle(&DAT_143873020) {}
        HMatrix(const HMatrix& m) : pHandle(m.pHandle)
        {
            if (pHandle != &DAT_143873020)
                pHandle->pHeader->RefCount++;
        }

        EntryHandle* pHandle;
    };

    static EntryHandle DAT_143873020;   // HMatrix::NullHandle, the shared empty handle (not in the symbol map)
};

class Mesh : public RefCountVImpl
{
};

class Primitive
{
public:
    struct MeshEntry
    {
        MatrixPoolImpl::HMatrix M;
        Ptr<Mesh> pMesh;
    };
};
}

// src: PC_PDB_2019 0x14232d960
template void ArrayBase<ArrayData<Render::Primitive::MeshEntry, AllocatorLH<Render::Primitive::MeshEntry, 2>, ArrayDefaultPolicy> >::InsertAt(UPInt index, const ValueType& val);

}
}   // namespace f4m_14232d960
