// src/f4staging/f4blk_142320000_f_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14232f330
namespace f4m_14232f330 {
// src: PC_PDB_2019 0x14232f330 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Resize)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, conversion)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, copy constructor, SetMatrix, Prepend)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            // m is applied first, then this matrix
            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 original = *this;
                M[0][0] = original.M[0][0] * m.M[0][0] + original.M[0][1] * m.M[1][0];
                M[1][0] = original.M[1][0] * m.M[0][0] + original.M[1][1] * m.M[1][0];
                M[0][1] = original.M[0][0] * m.M[0][1] + original.M[0][1] * m.M[1][1];
                M[1][1] = original.M[1][0] * m.M[0][1] + original.M[1][1] * m.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = original.M[0][0] * m.M[0][3] + original.M[0][1] * m.M[1][3] + original.M[0][3];
                M[1][3] = original.M[1][0] * m.M[0][3] + original.M[1][1] * m.M[1][3] + original.M[1][3];
                return *this;
            }
        };

        class MeshBase;

        // src: PDB 1.10.155 (slots)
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
            virtual unsigned int GetFillCount(unsigned int layer, unsigned int meshGenFlags) const;
            virtual void unknown058();
            virtual void GetFillMatrix(MeshBase* mesh, Matrix2x4<float>* matrix, unsigned int layer, unsigned int fillIndex,
                                       unsigned int meshGenFlags);
        };

        // src: PDB 1.10.155 (slot 0, members, GetProvider, GetLayer, GetMeshGenFlags)
        class MeshBase
        {
        public:
            virtual ~MeshBase();

            MeshProvider* GetProvider() const { return pProvider; }
            unsigned int GetLayer() const { return Layer; }
            unsigned int GetMeshGenFlags() const { return MGFlags; }

            uint8_t unknown008[0x50];
            Ptr<MeshProvider> pProvider;
            uint8_t unknown060[0x34];
            unsigned int Layer;
            unsigned int MGFlags;
            uint8_t unknown09c[0x4];
        };

        // src: PDB 1.10.155 (base, member, updateFillMatrixCache)
        class ComplexMesh : public MeshBase
        {
        public:
            uint8_t unknown0a0[0x68];
            ArrayLH<Matrix2x4<float>, 2, ArrayDefaultPolicy> FillMatrixCache;

        private:
            void updateFillMatrixCache(const Matrix2x4<float>& vertexMatrix);
        };

        void ComplexMesh::updateFillMatrixCache(const Matrix2x4<float>& vertexMatrix)
        {
            unsigned int count = GetProvider()->GetFillCount(GetLayer(), GetMeshGenFlags());
            FillMatrixCache.Resize(count);
            // the cache could not grow
            if (FillMatrixCache.GetSize() != count)
            {
                return;
            }

            // each fill's matrix, taken into the vertex space
            for (unsigned int index = 0; index < count; index++)
            {
                GetProvider()->GetFillMatrix(this, &FillMatrixCache[index], GetLayer(), index, GetMeshGenFlags());
                FillMatrixCache[index].Prepend(vertexMatrix);
            }
        }
    }
}
}   // namespace f4m_14232f330
