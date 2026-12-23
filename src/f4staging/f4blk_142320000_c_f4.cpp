// src/f4staging/f4blk_142320000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14232c190
namespace f4m_14232c190 {
// src: PC_PDB_2019 0x14232c190 (Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::Construct, Scaleform/Render/Render_Primitive.cpp)

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::RefCountVImpl, reduced)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();

        void AddRef();

        volatile int RefCount;   // 08
    };

    // src: PC_PDB_2019 (Scaleform::Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }

        C* pObject;
    };

    // src: PC_PDB_2019 (Scaleform::ConstructorMov<T>)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
    };

    namespace Render
    {
        // src: PC_PDB_2019 (Scaleform::Render::Mesh, reduced)
        class Mesh : public RefCountVImpl
        {
        };

        namespace MatrixPoolImpl
        {
            // src: PC_PDB_2019 (Scaleform::Render::MatrixPoolImpl::DataHeader, reduced)
            struct DataHeader
            {
                void* pHandle;          // 00
                unsigned int RefCount;  // 08
            };

            // src: PC_PDB_2019 (Scaleform::Render::MatrixPoolImpl::EntryHandle)
            struct EntryHandle
            {
                DataHeader* pHeader;
            };
        }
    }
}

extern Scaleform::Render::MatrixPoolImpl::EntryHandle DAT_143873020;   // HMatrix::NullHandle

namespace Scaleform
{
    namespace Render
    {
        namespace MatrixPoolImpl
        {
            // src: PC_PDB_2019 (Scaleform::Render::MatrixPoolImpl::HMatrix, reduced)
            class HMatrix
            {
            public:
                HMatrix(const HMatrix& src)
                {
                    pHandle = src.pHandle;
                    if (pHandle != &DAT_143873020)
                        pHandle->pHeader->RefCount++;
                }

                EntryHandle* pHandle;
            };
        }

        // src: PC_PDB_2019 (Scaleform::Render::Primitive, reduced)
        class Primitive
        {
        public:
            // src: PC_PDB_2019 (Scaleform::Render::Primitive::MeshEntry)
            struct MeshEntry
            {
                MatrixPoolImpl::HMatrix M;   // 00
                Ptr<Mesh> pMesh;             // 08
            };
        };
    }

    template class ConstructorMov<Render::Primitive::MeshEntry>;
}
}   // namespace f4m_14232c190
