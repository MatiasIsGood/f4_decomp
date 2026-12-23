// src/f4staging/f4blk_1422c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x1422cb030
namespace f4m_1422cb030 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee6020[];
extern unsigned char DAT_142ee5620[];
void FUN_142166f40(Object*, void*);
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);

void FUN_1422cb030(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ee6020;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5620;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    FUN_1420be0d0(apArg2, value8);
}
}   // namespace f4m_1422cb030

// @f4 0x1422cb0c0
namespace f4m_1422cb0c0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee5910[];
extern unsigned char DAT_142ee58e8[];
void FUN_142166f40(Object*, void*);
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);

void FUN_1422cb0c0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ee5910;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee58e8;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    FUN_1420be0d0(apArg2, value8);
}
}   // namespace f4m_1422cb0c0

// @f4 0x1422cb150
namespace f4m_1422cb150 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Value;

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const throw();
};
}

class VM
{
public:
    enum ErrorID { eVectorTypeError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
    const ClassTraits::Traits& GetClassTraits(const Value& v) const throw();
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(unsigned long long ind) const throw();
    unsigned long long GetSize() const { return Size; }
    unsigned long long Size;
};
}

namespace Instances { namespace fl {
class Array
{
public:
    char pad00[0x40];
    Impl::SparseArray SA;           // 0x40
};
}}

class ArrayBase
{
public:
    virtual void Dummy();
    CheckResult OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

    bool Fixed;                     // 0x08
    VM& VMRef;                      // 0x10
};

// src: PC_PDB_2019 0x1422cb150
CheckResult ArrayBase::OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
{
    for (unsigned int i = 0; i < arr.SA.GetSize(); ++i)
    {
        const Value& v = arr.SA.At(i);
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(v)))
        {
            return CheckResult(false);
        }
    }
    return CheckResult(true);
}

}
}
}
}   // namespace f4m_1422cb150

// @f4 0x1422cb1e0
namespace f4m_1422cb1e0 {
extern uint64_t FUN_1420a3550(uint64_t, uint64_t);
extern uint64_t FUN_1420b4e80(uint64_t, uint64_t);

uint8_t * FUN_1422cb1e0(int64_t argument1,uint8_t *argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t value1;
  uint64_t value2;

  value2 = FUN_1420a3550((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument3));
  value1 = (uint8_t)FUN_1420b4e80((uint64_t)(argument4), (uint64_t)(value2));
  *argument2 = value1;
  return argument2;
}
}   // namespace f4m_1422cb1e0

// @f4 0x1422cb220
namespace f4m_1422cb220 {
struct Container_1422cb220 {
    uint8_t unk00[0x10];
    void* context;
};

void* FUN_1420a3550(void* context, void* entry);
bool FUN_1420b4e80(void* arg, void* result);

bool* FUN_1422cb220(Container_1422cb220* self, bool* result, uint32_t count, void* entries, void* arg)
{
    for (uint32_t i = 0; i < count; i++)
    {
        uint64_t index = i;
        void* entry = (uint8_t*)entries + (index << 5);
        void* value = FUN_1420a3550(self->context, entry);
        if (!FUN_1420b4e80(arg, value))
        {
            *result = false;
            return result;
        }
    }
    *result = true;
    return result;
}
}   // namespace f4m_1422cb220

// @f4 0x1422cb2a0
namespace f4m_1422cb2a0 {
// src: PC_PDB_2019 0x1422cb2a0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_String : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>;
		}
	}
}
}   // namespace f4m_1422cb2a0

// @f4 0x1422cb300
namespace f4m_1422cb300 {
// src: PC_PDB_2019 0x1422cb300
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_double : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>;
		}
	}
}
}   // namespace f4m_1422cb300

// @f4 0x1422cb360
namespace f4m_1422cb360 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void* _vftable;
    void* _pad08;
    void* _pad10;
    void* _pad18;
    mutable uint32_t RefCount;

    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public RefCountBaseGC<328> {
};

}
}

template <class T>
class SPtr {
public:
    T* pObject;

    // src: PC_PDB_2019 0x1422cb360
    SPtr<T>& Pick(Pickable<T> v)
    {
        if (v.pV != pObject) {
            if (pObject) {
                if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = v.pV;
        }
        return *this;
    }
};

template SPtr<Instances::fl_vec::Vector_int>&
SPtr<Instances::fl_vec::Vector_int>::Pick(Pickable<Instances::fl_vec::Vector_int> v);

}
}
}
}   // namespace f4m_1422cb360

// @f4 0x1422cb3c0
namespace f4m_1422cb3c0 {
// src: PC_PDB_2019 0x1422cb3c0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_object : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>;
		}
	}
}
}   // namespace f4m_1422cb3c0

// @f4 0x1422cb420
namespace f4m_1422cb420 {
// src: PC_PDB_2019 0x1422cb420
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_uint : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>;
		}
	}
}
}   // namespace f4m_1422cb420

// @f4 0x1422cb480
namespace f4m_1422cb480 {
extern void FUN_1422cd770(uint64_t, uint64_t);

uint32_t FUN_1422cb480(int64_t *argument1)
{
  uint32_t value1;

  value1 = *(uint32_t *)(*argument1 + -4 + argument1[1] * 4);
  FUN_1422cd770((uint64_t)(argument1), (uint64_t)(argument1[1] + -1));
  return value1;
}
}   // namespace f4m_1422cb480

// @f4 0x1422cb4b0
namespace f4m_1422cb4b0 {
extern void FUN_14219c7b0(uint64_t, uint64_t);

uint32_t FUN_1422cb4b0(int64_t *argument1)
{
  uint32_t value1;

  value1 = *(uint32_t *)(*argument1 + -4 + argument1[1] * 4);
  FUN_14219c7b0((uint64_t)(argument1), (uint64_t)(argument1[1] + -1));
  return value1;
}
}   // namespace f4m_1422cb4b0

// @f4 0x1422cb4e0
namespace f4m_1422cb4e0 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorDH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

// The storage of an array allocated from a given heap.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    ValueType& Back() { return Data.Data[Data.Size - 1]; }
    void PopBack() { Data.Resize(Data.Size - 1); }

    // Removes the last element and returns it.  src: PC_PDB_2019 0x1422cb4e0
    ValueType Pop()
    {
        ValueType t = Back();
        PopBack();
        return t;
    }

    ArrayData Data;
};

template class ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >;

}
}   // namespace f4m_1422cb4e0

// @f4 0x1422cb510
namespace f4m_1422cb510 {
struct RefCounted_1422cb510 {
    uint8_t unk00[0x18];
    long refCount;
};

struct Object_1422cb510 {
    RefCounted_1422cb510** data;
    uint64_t size;
    uint8_t unk10[8];
    uint64_t capacity;
};

void FUN_1422cdff0(void*, void*, uint64_t);

RefCounted_1422cb510** FUN_1422cb510(Object_1422cb510* array, RefCounted_1422cb510** __restrict out)
{
    RefCounted_1422cb510** end = array->data + array->size;
    RefCounted_1422cb510* last = end[-1];
    if (last != 0)
        last->refCount++;
    *out = end[-1];

    uint64_t oldSize = array->size;
    uint64_t newSize = oldSize - 1;
    FUN_1422cdff0((void*)array, (void*)array->capacity, newSize);

    if (newSize > oldSize)
    {
        RefCounted_1422cb510** slot = array->data + oldSize;
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0)
        {
            if (slot != 0)
                *slot = 0;
            slot++;
            remaining--;
        }
    }

    return out;
}
}   // namespace f4m_1422cb510

// @f4 0x1422cb5d0
namespace f4m_1422cb5d0 {
void FUN_1422cdff0(void* self, void* src, uint64_t count);

struct Object_1422cb5d0
{
    void** data;       
    uint64_t size;     
    uint64_t unk10;
    void* unk18;
};

void FUN_1422cb5d0(Object_1422cb5d0* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    uint64_t removed = oldSize - newSize;

    FUN_1422cdff0(self, self->unk18, removed);

    if (removed > oldSize)
    {
        void** slot = &self->data[oldSize];
        uint64_t remaining = removed - oldSize;
        while (remaining != 0)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }
}
}   // namespace f4m_1422cb5d0

// @f4 0x1422cb6b0
namespace f4m_1422cb6b0 {
extern void FUN_1422cdf30(uint64_t, uint64_t, uint64_t);

void FUN_1422cb6b0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;
  int64_t *value3;

  FUN_1422cdf30((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value3 = (int64_t *)(*argument1 + -0x10 + argument1[1] * 0x10);
  if (value3 != (int64_t *)0x0) {
    value2 = *argument2;
    *value3 = value2;
    value1 = (int *)(value2 + 0x18);
    *value1 = *value1 + 1;
    *(int *)(value3 + 1) = (int)argument2[1];
  }
  return;
}
}   // namespace f4m_1422cb6b0

// @f4 0x1422cb700
namespace f4m_1422cb700 {
extern void FUN_1422cdff0(uint64_t, uint64_t, uint64_t);

void FUN_1422cb700(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1422cdff0((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_1422cb700

// @f4 0x1422cb750
namespace f4m_1422cb750 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const void* pHeap;   // 18
};
}

using namespace Scaleform;
typedef ArrayDataDH<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy> ULongArrayDH;

// src: PC_PDB_2019 0x1422cb750
template void ULongArrayDH::PushBack(const unsigned long& val);
}   // namespace f4m_1422cb750

// @f4 0x1422cb7d0
namespace f4m_1422cb7d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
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
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb7d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const long*, AllocatorDH<const long*, 2>, ArrayDefaultPolicy>::PushBack(const long* const& val);
}
}   // namespace f4m_1422cb7d0

// @f4 0x1422cb850
namespace f4m_1422cb850 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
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
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb850
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const unsigned long*, AllocatorDH<const unsigned long*, 2>, ArrayDefaultPolicy>::PushBack(const unsigned long* const& val);
}
}   // namespace f4m_1422cb850

// @f4 0x1422cb8d0
namespace f4m_1422cb8d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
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
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb8d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const double*, AllocatorDH<const double*, 2>, ArrayDefaultPolicy>::PushBack(const double* const& val);
}
}   // namespace f4m_1422cb8d0

// @f4 0x1422cb950
namespace f4m_1422cb950 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorDH {};

template <class T> class Ptr { public: T* pObject; };

namespace GFx { struct ASStringNode; }

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
    const void* pHeap;      // 0x18

    void PushBack(const T& val);
};

typedef ArrayDataDH<const Ptr<GFx::ASStringNode>*, AllocatorDH<const Ptr<GFx::ASStringNode>*, 2>, ArrayDefaultPolicy> StrPtrArrayData;

// src: PC_PDB_2019 0x1422cb950
template <>
void StrPtrArrayData::PushBack(const Ptr<GFx::ASStringNode>* const& val)
{
    ResizeNoConstruct(pHeap, Size + 1);
    ::new (Data + Size - 1) const Ptr<GFx::ASStringNode>*(val);
}

}
}   // namespace f4m_1422cb950

// @f4 0x1422cb9d0
namespace f4m_1422cb9d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { class Value; } }

    template<class T, int SID>
    struct AllocatorDH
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
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb9d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const GFx::AS3::Value*, AllocatorDH<const GFx::AS3::Value*, 2>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Value* const& val);
}
}   // namespace f4m_1422cb9d0

// @f4 0x1422cba50
namespace f4m_1422cba50 {
typedef uint64_t code_t(...);

struct ArrayData
{
    void *data;         // +0x0
    uint64_t size;      // +0x8
    uint64_t capacity;  // +0x10
    void *allocator;    // +0x18
};

void FUN_1422cd500(int64_t *a1, int64_t *a2, int64_t);

void FUN_1422cba50(ArrayData *arr, uint64_t *value)
{
    uint64_t newSize = arr->size;
    uint64_t *item = value;
    void *allocator = arr->allocator;
    newSize++;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (newSize < arr->size)
    {
        if (newSize >= (arr->capacity >> 1)) goto done;
        FUN_1422cd500((int64_t *)arr, (int64_t *)allocator, (int64_t)newSize);
    }
    else
    {
        if (newSize <= arr->capacity) goto done;
        uint64_t growSize = (newSize >> 2) + newSize;
        FUN_1422cd500((int64_t *)arr, (int64_t *)allocator, (int64_t)growSize);
    }
done:
    arr->size = newSize;
    uint64_t *slot = (uint64_t *)((int64_t)arr->data + -0x10 + (int64_t)(newSize * 0x10));
    if (slot != (uint64_t *)0)
    {
        *slot = *item;
        slot[1] = item[1];
    }
    return;
}
}   // namespace f4m_1422cba50

// @f4 0x1422cbad0
namespace f4m_1422cbad0 {
extern void FUN_1422cdf30(uint64_t, uint64_t, uint64_t);

void FUN_1422cbad0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;
  int64_t *value3;

  FUN_1422cdf30((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value3 = (int64_t *)(*argument1 + -0x10 + argument1[1] * 0x10);
  if (value3 != (int64_t *)0x0) {
    value2 = *argument2;
    *value3 = value2;
    value1 = (int *)(value2 + 0x18);
    *value1 = *value1 + 1;
    *(int *)(value3 + 1) = (int)argument2[1];
  }
  return;
}
}   // namespace f4m_1422cbad0

// @f4 0x1422cbb20
namespace f4m_1422cbb20 {
extern void FUN_1422cdff0(uint64_t, uint64_t, uint64_t);

void FUN_1422cbb20(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_1422cdff0((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_1422cbb20

// @f4 0x1422cbb70
namespace f4m_1422cbb70 {
// src: PC_PDB_2019 0x1422cbb70
// void Scaleform::GFx::AS3::VectorBase<long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void FUN_1420c6890(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    long AsInt() const { return VInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        long VInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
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
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbb70
template <>
void VectorBase<long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsInt());
    }
}

}
}
}
}   // namespace f4m_1422cbb70

// @f4 0x1422cbd20
namespace f4m_1422cbd20 {
struct RefCounted_1422cedd0;

struct RefCounted_1422cbd20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Object_1422cbd20 {
    uint64_t unk00;
    uint8_t flag;               
    uint8_t unk09[7];
    void* handle;               
    uint8_t unk18[8];
};

struct Local_1422cbd20 {
    uint64_t unk00;
    RefCounted_1422cbd20* ref;  
};

void* FUN_14205fb80(Local_1422cbd20* local, int type, void* handle);
void FUN_1420d87c0(void* handle, void* arg);
void FUN_1421aca00(RefCounted_1422cedd0*);
void FUN_1422cb750(void* target, void* arg);

void FUN_1422cbd20(Object_1422cbd20* object, void* arg)
{
    if (object->flag)
    {
        void* handle = object->handle;
        Local_1422cbd20 local;
        void* result = FUN_14205fb80(&local, 0x466, handle);
        FUN_1420d87c0(handle, result);
        RefCounted_1422cbd20* ref = local.ref;
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1422cedd0*)ref);
    }

    if (!object->flag)
        FUN_1422cb750(&object->unk18, arg);
}
}   // namespace f4m_1422cbd20

// @f4 0x1422cbd90
namespace f4m_1422cbd90 {
// src: PC_PDB_2019 0x1422cbd90
// void Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void FUN_1420c6890(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    unsigned long AsUInt() const { return VUInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        unsigned long VUInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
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
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbd90
template <>
void VectorBase<unsigned long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsUInt());
    }
}

}
}
}
}   // namespace f4m_1422cbd90
