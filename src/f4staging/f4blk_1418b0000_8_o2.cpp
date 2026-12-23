// src/f4staging/f4blk_1418b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418b8710
namespace f4m_1418b8710 {
template <typename V, typename A>
class hkStringMap
{
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton* getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton* skeleton);
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    char m_pad[0x08];
    hkaAnimation* m_animation;
};

class hkaPartitionedAnimationUtility
{
public:
    static bool hasValidPartitions(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton);
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;
};

class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers* bindingWithTriggers,
                                             const hkStringMap<int, hkContainerHeapAllocator>& annotationToEventIdMap);
};

class hkbBehaviorLoadingUtils
{
private:
    static bool assignAnimationBinding(hkbAnimationBindingWithTriggers* bwt, hkaAnimationBinding* animationBinding,
                                       const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                       const hkaSkeleton& skeleton);
};

// src: PC_PDB_2019 0x1418b8710
bool hkbBehaviorLoadingUtils::assignAnimationBinding(hkbAnimationBindingWithTriggers* bwt,
                                                     hkaAnimationBinding* animationBinding,
                                                     const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                                     const hkaSkeleton& skeleton)
{
    if (bwt == 0 || animationBinding == 0)
    {
        return false;
    }

    hkaAnimation* animation = animationBinding->m_animation;
    if (animation != 0 && animation->requiresSkeleton() && animationBinding->m_animation->getSkeleton() == 0)
    {
        animationBinding->m_animation->setSkeleton(&skeleton);
    }

    if (!hkaPartitionedAnimationUtility::hasValidPartitions(*animationBinding, skeleton))
    {
        return false;
    }

    bwt->m_binding.setAndDontIncrementRefCount(animationBinding);

    if (annotationToEventIdMap != 0)
    {
        hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(bwt, *annotationToEventIdMap);
    }
    return true;
}
}   // namespace f4m_1418b8710

// @f4 0x1418b8970
namespace f4m_1418b8970 {
// Polymorphic root of the Havok object hierarchy. // src: PDB 1.10.155
struct hkBaseObject {
	virtual ~hkBaseObject() {}
	virtual void __first_virtual_table_function__() {}
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the
// allocation size in its high word and the reference count in its low word;
// a zero size disables reference counting. // src: PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
	virtual const void* GetClassType() const { return nullptr; }
	virtual void DeleteThisReferencedObject() const {}
	union {
		volatile long m_memSizeAndRefCount;
		struct {
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

// Skeleton mapper (Havok Animation). // src: PDB 1.10.155
struct hkaSkeletonMapper : hkReferencedObject {
};

// Owned pointer that takes part in the reference count. // src: PDB 1.10.155
struct hkRefPtr_hkaSkeletonMapper_const {
	hkaSkeletonMapper* m_pntr;
};

// Havok growable array of hkRefPtr<hkaSkeletonMapper const>. // src: PDB 1.10.155
struct hkArrayBase_hkRefPtr_hkaSkeletonMapper_const {
	hkRefPtr_hkaSkeletonMapper_const* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Allocator interface. // src: PDB 1.10.155
struct hkMemoryAllocator {
	virtual ~hkMemoryAllocator() {}
};

// Reserve more capacity in the array. // src: PDB 1.10.155
void __fastcall FUN_1414d7200(hkMemoryAllocator* alloc, const void** ppData, uint32_t elementSize);

// Append a reference-counted pointer to the array, growing if necessary and
// atomically incrementing the reference count. // src: PC_PDB_2019 0x1418b8970
void __fastcall FUN_1418b8970(
	hkArrayBase_hkRefPtr_hkaSkeletonMapper_const* arArray,
	hkMemoryAllocator* alloc,
	hkRefPtr_hkaSkeletonMapper_const const* t)
{
	if (arArray->m_size == (arArray->m_capacityAndFlags & 0x3fffffff))
	{
		FUN_1414d7200(alloc, (const void**)&arArray->m_data, 8);
	}

	hkRefPtr_hkaSkeletonMapper_const* dest = &arArray->m_data[arArray->m_size];
	if (dest != nullptr)
	{
		hkaSkeletonMapper* p = t->m_pntr;
		if (p != nullptr && p->m_memSize != 0)
		{
			long previous;
			long updated;
			do
			{
				previous = p->m_memSizeAndRefCount;
				updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
			} while (_InterlockedCompareExchange(&p->m_memSizeAndRefCount, updated, previous) != previous);
		}
		dest->m_pntr = t->m_pntr;
	}
	++arArray->m_size;
}
}   // namespace f4m_1418b8970

// @f4 0x1418b8a20
namespace f4m_1418b8a20 {
extern uint64_t FUN_1417c8ad0(uint64_t, uint64_t);
extern void FUN_1417c90b0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1418b8a20(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1417c8ad0((uint64_t)(argument1), (uint64_t)(argument3));
  FUN_1417c90b0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_1418b8a20

// @f4 0x1418b8a60
namespace f4m_1418b8a60 {
extern uint64_t FUN_1417c8ad0(uint64_t, uint64_t);
extern void FUN_1417c90b0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1418b8a60(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1417c8ad0((uint64_t)(argument1), (uint64_t)(argument3));
  FUN_1417c90b0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_1418b8a60

// @f4 0x1418b8ad0
namespace f4m_1418b8ad0 {
// src: PC_PDB_2019 0x1418b8ad0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class Unnamed_1418b8ad0 : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1418b8ad0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<Unnamed_1418b8ad0>, hkContainerHeapAllocator>;
}   // namespace f4m_1418b8ad0

// @f4 0x1418b8b60
namespace f4m_1418b8b60 {
void FUN_1416dcbc0(void*, void*);

void* FUN_1418b8b60(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1418b8b60

// @f4 0x1418b8b90
namespace f4m_1418b8b90 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1418b8b90 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1418b8b90
template <>
void hkRefPtr<Obj_1418b8b90>::setAndDontIncrementRefCount(Obj_1418b8b90* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418b8b90

// @f4 0x1418b8c20
namespace f4m_1418b8c20 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142dce238[];

void FUN_1418b8c20(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142dce238);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_1418b8c20

// @f4 0x1418b8c50
namespace f4m_1418b8c50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418b8c50(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418b8c50

// @f4 0x1418b8c60
namespace f4m_1418b8c60 {
// The vtable installed on an hkaAnimationBinding object. src: RTTI (??_7hkaAnimationBinding@@6B@)
extern void* DAT_142dce238;

// The reflection helper's wrapper: a vtable pointer, an unknown qword, then a string subobject at +0x10.
struct hkaAnimationBindingReflection
{
    void* m_vtable;  // 00
    void* m_unknown08;  // 08
    void* m_string;  // 10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* m_unknown50;  // 50
    void* m_unknown58;  // 58
};

// The string constructor, taking the address of the subobject at +0x10.
void FUN_1414b01b0(void* object, int);

// Fills in a local reflection wrapper with the class's vtable and returns its vtable slot.
// src: PC_PDB_2019 0x1418b8c60
void* getVtablehkaAnimationBinding()
{
    hkaAnimationBindingReflection u;
    u.m_vtable = &DAT_142dce238;
    FUN_1414b01b0(&u.m_string, 0);
    return u.m_vtable;
}
}   // namespace f4m_1418b8c60

// @f4 0x1418b8d20
namespace f4m_1418b8d20 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dceb78;

void FUN_1418b8d20(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dceb78;
    }
}
}   // namespace f4m_1418b8d20

// @f4 0x1418b8d40
namespace f4m_1418b8d40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418b8d40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418b8d40

// @f4 0x1418b8d50
namespace f4m_1418b8d50 {
extern unsigned char DAT_142dceb78[];

void* FUN_1418b8d50()
{
    return DAT_142dceb78;
}
}   // namespace f4m_1418b8d50

// @f4 0x1418b8d60
namespace f4m_1418b8d60 {
// FUN_1418b8d60: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1418b8d60(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1418b8d60<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1418b8d60

// @f4 0x1418b8de0
namespace f4m_1418b8de0 {
// FUN_1418b8de0: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1418b8de0(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1418b8de0<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1418b8de0

// @f4 0x1418b8e60
namespace f4m_1418b8e60 {
// FUN_1418b8e60: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1418b8e60(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1418b8e60<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1418b8e60

// @f4 0x1418b8ee0
namespace f4m_1418b8ee0 {
// FUN_1418b8ee0: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1418b8ee0(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1418b8ee0<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1418b8ee0

// @f4 0x1418b8f60
namespace f4m_1418b8f60 {
// FUN_1418b8f60: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1418b8f60(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1418b8f60<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1418b8f60
