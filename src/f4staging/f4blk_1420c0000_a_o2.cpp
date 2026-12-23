// src/f4staging/f4blk_1420c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420ca050
namespace f4m_1420ca050 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Accelerometer; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca050
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_sensors::Accelerometer*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Accelerometer*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1420ca050

// @f4 0x1420ca0d0
namespace f4m_1420ca0d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_external { class ExtensionContext; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca0d0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_external::ExtensionContext*, AllocatorLH<GFx::AS3::Instances::fl_external::ExtensionContext*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1420ca0d0

// @f4 0x1420ca150
namespace f4m_1420ca150 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Geolocation; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca150
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_sensors::Geolocation*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Geolocation*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1420ca150

// @f4 0x1420ca1d0
namespace f4m_1420ca1d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObject; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca1d0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::GlobalObject*, AllocatorLH<GFx::AS3::Instances::fl::GlobalObject*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1420ca1d0

// @f4 0x1420ca250
namespace f4m_1420ca250 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { class VMAbcFile; } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca250
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::VMAbcFile*, AllocatorLH_POD<GFx::AS3::VMAbcFile*, 329>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1420ca250

// @f4 0x1420ca2d0
namespace f4m_1420ca2d0 {
namespace Scaleform {

typedef uint64_t UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH {
    static void ConstructArray(void* p, UPInt count)
    {
        T* item = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++item) {
            ::new (item) T();
        }
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(UPInt newSize);
};

namespace GFx {

class Character;
class ButtonRecord;

class Button {
public:
    struct CharToRec {
        CharToRec() : CharacterPtr(0) {}

        Character* CharacterPtr;   // 00
        ButtonRecord* Record;      // 08
    };
};

}

typedef ArrayData<GFx::Button::CharToRec, AllocatorLH<GFx::Button::CharToRec, 2>, ArrayDefaultPolicy> CharToRecArray;

// src: PC_PDB_2019 0x1420ca2d0
template <>
void CharToRecArray::Resize(UPInt newSize)
{
    UPInt oldSize = Size;
    ResizeNoConstruct(this, newSize);
    if (newSize > oldSize) {
        AllocatorLH<GFx::Button::CharToRec, 2>::ConstructArray(Data + oldSize, newSize - oldSize);
    }
}

}
}   // namespace f4m_1420ca2d0

// @f4 0x1420ca340
namespace f4m_1420ca340 {
struct Element
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Object
{
    Element* elements;
    uint64_t count;
};

void FUN_1420caf10(Object* object, Object* other, uint64_t count);

void FUN_1420ca340(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420caf10(object, object, count);
    if (count > oldCount)
    {
        Element* element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                element->unknown008 = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca340

// @f4 0x1420ca3b0
namespace f4m_1420ca3b0 {
void FUN_1420cafd0(uint8_t *, uint8_t *, uint64_t);

void FUN_1420ca3b0(uint8_t *self,uint64_t a1)
{
    uint64_t v1;
    uint64_t *v2;
    int64_t v3;
    uint64_t *v4;

    v1 = *(uint64_t *)(self + 8);
    FUN_1420cafd0((uint8_t *)self,self,a1);
    if (a1 > v1) {
        v4 = (uint64_t *)(v1 * 0x38 + *(int64_t *)self);
        v3 = a1 - v1;
        if (v3 != 0) {
            v2 = v4 + 3;
            do {
                if (v4 != (uint64_t *)0x0) {
                    *v4 = 0;
                    v2[-2] = 0;
                    v2[-1] = 0;
                    *v2 = 0;
                    v2[1] = 0;
                    v2[2] = 0;
                    v2[3] = 0;
                }
                v4 = v4 + 7;
                v2 = v2 + 7;
                v3 = v3 + -1;
            } while (v3 != 0);
        }
    }
    return;
}
}   // namespace f4m_1420ca3b0

// @f4 0x1420ca430
namespace f4m_1420ca430 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cb400(Object* object, Object* other, uint64_t count);

void FUN_1420ca430(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cb400(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca430

// @f4 0x1420ca490
namespace f4m_1420ca490 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cb580(Object* object, Object* other, uint64_t count);

void FUN_1420ca490(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cb580(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca490

// @f4 0x1420ca4f0
namespace f4m_1420ca4f0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cb710(Object* object, Object* other, uint64_t count);

void FUN_1420ca4f0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cb710(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca4f0

// @f4 0x1420ca550
namespace f4m_1420ca550 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cb7e0(Object* object, Object* other, uint64_t count);

void FUN_1420ca550(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cb7e0(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca550

// @f4 0x1420ca5b0
namespace f4m_1420ca5b0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cb980(Object* object, Object* other, uint64_t count);

void FUN_1420ca5b0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cb980(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca5b0

// @f4 0x1420ca610
namespace f4m_1420ca610 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cba50(Object* object, Object* other, uint64_t count);

void FUN_1420ca610(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cba50(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca610

// @f4 0x1420ca670
namespace f4m_1420ca670 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cbb20(Object* object, Object* other, uint64_t count);

void FUN_1420ca670(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cbb20(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca670

// @f4 0x1420ca6d0
namespace f4m_1420ca6d0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cbcc0(Object* object, Object* other, uint64_t count);

void FUN_1420ca6d0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cbcc0(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420ca6d0

// @f4 0x1420ca730
namespace f4m_1420ca730 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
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

        const MemoryHeap* pHeap;
    };

    template<class ArrayData>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        void PopBack(UPInt count = 1) { Data.Resize(Data.Size - count); }

        ArrayData Data;
    };

    template<class T, int SID>
    struct AllocatorGH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca730
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template<class T, int SID, class SizePolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx { namespace AS3
    {
        class ValueRegisterFile;
        class VMAbcFile;
        class Traits;

        class Value
        {
        public:
            Value() : Flags(0), Bonus(0) {}

            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

    } }

    template void ArrayData<GFx::AS3::Value, AllocatorGH<GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1420ca730

// @f4 0x1420ca820
namespace f4m_1420ca820 {
void FUN_1420cbd80(uint8_t *, uint8_t *, uint64_t);

void FUN_1420ca820(uint8_t *self,uint64_t a1)
{
    int *v1;
    uint64_t v2;
    int64_t v3;
    int64_t *v4;
    int64_t v5;

    v2 = *(uint64_t *)(self + 8);
    FUN_1420cbd80((uint8_t *)self,self,a1);
    if (a1 > v2) {
        v4 = (int64_t *)(*(int64_t *)self + v2 * 8);
        for (v5 = a1 - v2; v5 != 0; v5 = v5 + -1) {
            if (v4 != (int64_t *)0x0) {
                v3 = *(int64_t *)(self + 0x18);
                *v4 = v3;
                v1 = (int *)(v3 + 0x18);
                *v1 = *v1 + 1;
            }
            v4 = v4 + 1;
        }
    }
    return;
}
}   // namespace f4m_1420ca820

// @f4 0x1420ca880
namespace f4m_1420ca880 {
struct Container_1420ca880 {
    void** data;                      
    uint64_t size;                    
    uint64_t unk10;                   
    void* allocator;                  
};

void FUN_1420cb2a0(void* container, void* arg, uint64_t count);

void FUN_1420ca880(Container_1420ca880* container, uint64_t count)
{
    uint64_t size = container->size;
    FUN_1420cb2a0(container, container->allocator, count);

    if (count > size)
    {
        void** slot = container->data + size;
        uint64_t remaining = count - size;
        while (remaining)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }
}
}   // namespace f4m_1420ca880

// @f4 0x1420ca8e0
namespace f4m_1420ca8e0 {
namespace Scaleform
{
    namespace GFx
    {
        class InteractiveObject;
    }

    template<class T>
    class Ptr;

    template<class T, unsigned int N>
    class AllocatorDH;

    class ArrayDefaultPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(const void* heap, unsigned __int64 newSize);
    };

    template<class T, class A, class P>
    class ArrayDataDH : public ArrayDataBase<T, A, P>
    {
    public:
        uint8_t pad18[0x18];
        const void* pHeap;
        void Resize(unsigned __int64 newSize);
    };
}

void FUN_1420cb350(void* obj, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x1420ca8e0
void Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = *(unsigned __int64*)((uint8_t*)this + 8);
    FUN_1420cb350(this, pHeap, newSize);
    if (newSize > oldSize)
    {
        unsigned __int64* dest = *(unsigned __int64**)this + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                    *dest = 0;
                ++dest;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_1420ca8e0

// @f4 0x1420ca940
namespace f4m_1420ca940 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca940
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template<class ArrayData>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        void PopBack(UPInt count = 1) { Data.Resize(Data.Size - count); }

        ArrayData Data;
    };

    template<class T, int SID>
    struct AllocatorGH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    template<class T, class Allocator, class SizePolicy>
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
    };

    template<class T, int SID, class SizePolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx { namespace AS3
    {
        class ValueRegisterFile;
        class VMAbcFile;
        class Traits;

        class Value
        {
        public:
            Value() : Flags(0), Bonus(0) {}

            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

    } }

    template void ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1420ca940

// @f4 0x1420caa30
namespace f4m_1420caa30 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c7c80(ArrData* self, void* heap, uint64_t newCap);

void target_1420caa30(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c7c80(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c7c80(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420caa30

// @f4 0x1420caa90
namespace f4m_1420caa90 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c7d20(ArrData* self, void* heap, uint64_t newCap);

void target_1420caa90(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c7d20(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c7d20(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420caa90

// @f4 0x1420caaf0
namespace f4m_1420caaf0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c7dc0(ArrData* self, void* heap, uint64_t newCap);

void target_1420caaf0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c7dc0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c7dc0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420caaf0

// @f4 0x1420cab50
namespace f4m_1420cab50 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c7e60(ArrData* self, void* heap, uint64_t newCap);

void target_1420cab50(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c7e60(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c7e60(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cab50

// @f4 0x1420cabb0
namespace f4m_1420cabb0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c7f00(ArrData* self, void* heap, uint64_t newCap);

void target_1420cabb0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c7f00(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c7f00(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cabb0

// @f4 0x1420cac10
namespace f4m_1420cac10 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c7fa0(ArrData* self, void* heap, uint64_t newCap);

void target_1420cac10(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c7fa0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c7fa0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cac10

// @f4 0x1420cac70
namespace f4m_1420cac70 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c8040(ArrData* self, void* heap, uint64_t newCap);

void target_1420cac70(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c8040(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c8040(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cac70

// @f4 0x1420cacd0
namespace f4m_1420cacd0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c80e0(ArrData* self, void* heap, uint64_t newCap);

void target_1420cacd0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c80e0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c80e0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cacd0

// @f4 0x1420cad30
namespace f4m_1420cad30 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c8190(ArrData* self, void* heap, uint64_t newCap);

void target_1420cad30(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c8190(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c8190(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cad30

// @f4 0x1420cad90
namespace f4m_1420cad90 {
// src: PC_PDB_2019 0x1420cad90

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    namespace GFx
    {
        class Button
        {
        public:
            // One character-to-record mapping; the record it points at is reference counted.
            struct CharToRec
            {
                RefCountNTSImpl* pCharDef;
                unsigned __int64 Key;

                ~CharToRec()
                {
                    if (pCharDef)
                        pCharDef->Release();
                }
            };
        };
    }

    template <class T, int STAT>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 capacity) { Capacity = capacity; }

        unsigned __int64 Capacity;
    };

    template <class T, class Allocator, class ArrayPolicy>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(void const* pheapAddr, unsigned __int64 newSize);
        void Reserve(void const* pheapAddr, unsigned __int64 newSize);

        ArrayPolicy& GetPolicy() { return Policy; }

        T*               Data;
        unsigned __int64 Size;
        ArrayPolicy      Policy;
    };

    template <class T, class Allocator, class ArrayPolicy>
    void ArrayDataBase<T, Allocator, ArrayPolicy>::ResizeNoConstruct(void const* pheapAddr,
                                                                     unsigned __int64 newSize)
    {
        if (newSize < Size)
        {
            // Destroy the records past the new size, last one first.
            unsigned __int64 count = Size - newSize;
            T* p = Data + newSize;
            p += count - 1;
            while (count)
            {
                p->~T();
                --p;
                --count;
            }
            // Give the memory back when the array has become less than half full.
            if (newSize < Policy.GetCapacity() / 2)
                Reserve(pheapAddr, newSize);
            Size = newSize;
            return;
        }
        // Grow if the new size does not fit the current capacity.
        if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
            Size = newSize;
            return;
        }
        Size = newSize;
    }

    template void ArrayDataBase<GFx::Button::CharToRec,
                                AllocatorLH<GFx::Button::CharToRec, 2>,
                                ArrayDefaultPolicy>::ResizeNoConstruct(void const*, unsigned __int64);
}
}   // namespace f4m_1420cad90

// @f4 0x1420cae50
namespace f4m_1420cae50 {
void FUN_14210ec90(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
struct FillStyleType
{
    ~FillStyleType()
    {
        if (pFill)
            FUN_14210ec90(pFill);
    }
    uint64_t Type;
    void* pFill;
};
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1420cae50
template<>
void ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        uint64_t count = oldSize - newSize;
        Render::FillStyleType* p = Data + newSize - 1 + count;
        while (count != 0)
        {
            p->~FillStyleType();
            --p;
            --count;
        }
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_1420cae50

// @f4 0x1420caf10
namespace f4m_1420caf10 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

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
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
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
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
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

namespace GFx {
class MovieImpl
{
public:
    struct LevelInfo
    {
        int Level;
        Ptr<RefCountNTSImpl> pSprite;
    };
};
}

// src: PC_PDB_2019 0x1420caf10
template void ArrayDataBase<GFx::MovieImpl::LevelInfo, AllocatorLH<GFx::MovieImpl::LevelInfo, 327>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_1420caf10

// @f4 0x1420cafd0
namespace f4m_1420cafd0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory
{
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int N> struct AllocatorLH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
};

struct HeapBuffer_1420cafd0
{
    void* Data;
    UPInt Size;
    ArrayDefaultPolicy Policy;
    ~HeapBuffer_1420cafd0() throw() { Memory::Free(Data); }
};

namespace GFx { namespace AS3 {

struct MethodInfo
{
    char pad00[8];
    HeapBuffer_1420cafd0 first;     // 0x08
    HeapBuffer_1420cafd0 second;    // 0x20
};

} }

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// src: PC_PDB_2019 0x1420cafd0
template <>
void ArrayDataBase<GFx::AS3::MethodInfo, AllocatorLH<GFx::AS3::MethodInfo, 340>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    if (newSize < Size)
    {
        UPInt count = Size - newSize;
        GFx::AS3::MethodInfo* p = Data + newSize - 1 + count;
        for (; count != 0; count--, p--)
            p->~MethodInfo();
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_1420cafd0
