// src/f4staging/f4blk_1420c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420c93d0
namespace f4m_1420c93d0 {
// src: PC_PDB_2019 0x1420c93d0
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_ArrayUnsafe.h / SF_Allocator.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface;

            Value(const Value& src);
            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = 0;
            }

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

        protected:
            void ReleaseManagedValue();

        public:
            ObjectInterface* pObjectInterface;
            unsigned int Type;
            void* mValue;
            void* DataAux;
        };
    }

    template <int SID>
    struct AllocatorBaseGH
    {
        static void* Alloc(const void*, UPInt size)
        {
            AllocInfo info(SID);
            return DAT_146577eb0->Alloc(size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                DAT_146577eb0->Free(p);
        }
    };

    template <class T>
    struct ConstructorCPP
    {
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
        static void Destruct(T* p) { p->~T(); }
    };

    template <class T, int SID>
    struct AllocatorGH_CPP : AllocatorBaseGH<SID>, ConstructorCPP<T>
    {
        static bool IsMovable() { return false; }
    };

    struct ArrayDefaultPolicy
    {
        enum
        {
            Granularity = 4
        };

        bool NeverShrinking() const { return 0; }
        UPInt GetGranularity() const { return Granularity; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };
}

typedef Scaleform::ArrayDataBase<Scaleform::GFx::Value, Scaleform::AllocatorGH_CPP<Scaleform::GFx::Value, 2>, Scaleform::ArrayDefaultPolicy> ArrayType;

template <>
void ArrayType::Reserve(const void* pheapAddr, Scaleform::UPInt newCapacity)
{
    typedef Scaleform::AllocatorGH_CPP<Scaleform::GFx::Value, 2> Allocator;
    typedef Scaleform::GFx::Value T;

    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;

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
        Scaleform::UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data)
        {
            if (Allocator::IsMovable())
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Scaleform::UPInt i, s;
                s = (Size < newCapacity) ? Size : newCapacity;
                for (i = 0; i < s; ++i)
                {
                    Allocator::Construct(&newData[i], Data[i]);
                    Allocator::Destruct(&Data[i]);
                }
                for (i = s; i < Size; ++i)
                {
                    Allocator::Destruct(&Data[i]);
                }
                Allocator::Free(Data);
                Data = newData;
            }
        }
        else
        {
            Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}   // namespace f4m_1420c93d0
