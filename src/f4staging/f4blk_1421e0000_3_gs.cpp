// src/f4staging/f4blk_1421e0000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1421e32a0
namespace f4m_1421e32a0 {
namespace Scaleform
{
    namespace Render
    {
        // src: Scaleform SDK (Matrix2x4<float>; the default constructor stores the identity rows)
        template <typename T>
        class Matrix2x4
        {
        public:
            Matrix2x4()
            {
                _mm_store_ps(M[0], _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
                _mm_store_ps(M[1], _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
            }

            __declspec(align(16)) T M[2][4];
        };
        typedef Matrix2x4<float> Matrix2F;

        class MeshBase;

        // src: Scaleform SDK (MeshProvider interface; only the slot this function calls is named)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual void VirtualSlot11();
            virtual void GetFillMatrix(MeshBase* mesh, Matrix2F* matrix, unsigned layer, unsigned fillIndex, unsigned meshGenFlags);  // slot 12
        };

        // src: Scaleform SDK (RefCountImpl part of the provider: vtable and reference count)
        class ShapeMeshProviderRefCount
        {
        public:
            virtual ~ShapeMeshProviderRefCount();

            int RefCount;  // 08
        };

        // src: PC_PDB_2019 (ShapeMeshProvider; MeshProvider base at +0x10)
        class ShapeMeshProvider : public ShapeMeshProviderRefCount, public MeshProvider
        {
        };

        // src: Scaleform SDK (MeshKey, reduced)
        class MeshKey
        {
        public:
            char unk00[0x18];
            MeshBase* pMesh;  // 18
        };

        // src: Scaleform SDK (MatrixPoolImpl::HMatrix)
        namespace MatrixPoolImpl
        {
            class HMatrix
            {
            public:
                void SetTextureMatrix(const Matrix2F& m, unsigned index);

                void* pHandle;
            };
        }

        class TreeCacheRenderer
        {
        public:
            char unk00[0x20];
            void* pHal;  // 20
        };

        class TreeCacheRoot
        {
        public:
            char unk00[0x68];
            TreeCacheRenderer* pRenderer;  // 68
        };

        template <class C>
        class Ptr
        {
        public:
            C* operator->() const { return pObject; }

            C* pObject;
        };

        // src: Scaleform SDK (TreeCacheNode flags)
        enum
        {
            NF_EdgeAA_Mask = 0x0C,
            NF_EdgeAA_On = 0x04,
            NF_PartOfMask = 0x40,
            NF_PartOfScale9 = 0x80,
        };

        // src: Scaleform SDK (mesh generation flags)
        enum
        {
            Mesh_EdgeAA = 0x01,
            Mesh_Mask = 0x02,
            Mesh_Scale9 = 0x08,
        };

        // src: PC_PDB_2019 (TreeCacheShapeLayer, 208 bytes; TreeCacheNode/TreeCacheMeshBase parts reduced)
        class TreeCacheShapeLayer
        {
        public:
            ShapeMeshProvider* GetMeshProvider() const;

            unsigned GetMeshGenFlags() const
            {
                unsigned flags = 0;
                if (Flags & NF_PartOfMask)
                    flags = Mesh_Mask;
                else if ((Flags & NF_EdgeAA_Mask) == NF_EdgeAA_On)
                    flags = Mesh_EdgeAA;
                if (Flags & NF_PartOfScale9)
                    flags |= Mesh_Scale9;
                return flags;
            }

        private:
            void updateTexture0Matrix();

        public:
            char unk00[0x4a];
            unsigned short Flags;            // 4a
            char unk4c[0x98 - 0x4c];
            TreeCacheRoot* pRoot;            // 98
            char unka0[0xb0 - 0xa0];
            MatrixPoolImpl::HMatrix M;       // b0
            Ptr<MeshKey> pMeshKey;           // b8
            void* pGradient;                 // c0
            bool ComplexShape;               // c8
            unsigned Layer;                  // cc
        };

        // src: PC_PDB_2019 0x1421e32a0
        void TreeCacheShapeLayer::updateTexture0Matrix()
        {
            if (!ComplexShape && pRoot && pRoot->pRenderer->pHal) {
                Matrix2F tm;
                GetMeshProvider()->GetFillMatrix(pMeshKey->pMesh, &tm, Layer, 0, GetMeshGenFlags());
                M.SetTextureMatrix(tm, 0);
            }
        }
    }
}
}   // namespace f4m_1421e32a0
