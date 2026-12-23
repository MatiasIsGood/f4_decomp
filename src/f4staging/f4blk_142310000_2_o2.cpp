// src/f4staging/f4blk_142310000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142312fb0
namespace f4m_142312fb0 {
// src: PC_PDB_2019 0x142312fb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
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
        static void Construct(void* place, const T& original) { *static_cast<T*>(place) = original; }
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

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteSInt30)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteSInt30(int v);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends a signed value as 6, 14, 22 or 30 bits after a 2-bit width code (0 to 3), packed from the low bits
        // up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteSInt30(int v)
        {
            // 6 bits: one byte
            if (v >= -32 && v <= 31)
            {
                Data->PushBack((unsigned char)(v << 2));
                return 1;
            }
            // 14 bits: two bytes
            if (v >= -8192 && v <= 8191)
            {
                Data->PushBack((unsigned char)((v << 2) | 1));
                Data->PushBack((unsigned char)(v >> 6));
                return 2;
            }
            // 22 bits: three bytes
            if (v >= -2097152 && v <= 2097151)
            {
                Data->PushBack((unsigned char)((v << 2) | 2));
                Data->PushBack((unsigned char)(v >> 6));
                Data->PushBack((unsigned char)(v >> 14));
                return 3;
            }

            // 30 bits: four bytes
            Data->PushBack((unsigned char)((v << 2) | 3));
            Data->PushBack((unsigned char)(v >> 6));
            Data->PushBack((unsigned char)(v >> 14));
            Data->PushBack((unsigned char)(v >> 22));
            return 4;
        }
    }
}
}   // namespace f4m_142312fb0
