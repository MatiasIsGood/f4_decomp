// src/f4staging/f4blk_142160000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14216c040
namespace f4m_14216c040 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: Scaleform SDK (garbage-collected ref count: count in the low 22 bits)
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const throw();

    char m_pad[0x20];
    uint32_t RefCount;  // +0x20
};

// src: Scaleform SDK (AS3 strong pointer; a set low bit marks a pointer that holds no reference)
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((size_t)pObject & 1)
                pObject = (T*)((size_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

// src: RTTI
class Traits
{
public:
    virtual ~Traits() throw();

    char m_pad[0xc0];
};

namespace InstanceTraits {
// src: RTTI
class Traits : public RefCountBaseGC<328>
{
};
}

namespace ClassTraits {
// src: RTTI
class Traits : public AS3::Traits
{
public:
    SPtr<InstanceTraits::Traits> ITraits;  // +0xc8
};

namespace fl {
// src: RTTI
class Object : public ClassTraits::Traits
{
};

// src: RTTI
class __declspec(novtable) uint : public fl::Object
{
public:
    virtual ~uint();
};

// src: PC_PDB_2019 0x14216c040
uint::~uint()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace f4m_14216c040

// @f4 0x14216c0e0
namespace f4m_14216c0e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_14216c0e0(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x152;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_14216c0e0

// @f4 0x14216c1a0
namespace f4m_14216c1a0 {
// Scaleform::ArrayBase<ArrayData<SPtr<fl::XML>,AllocatorLH<SPtr<fl::XML>,2>,ArrayDefaultPolicy>>::operator=
// Copy-assignment for an AS3 SPtr<fl::XML> array: resize storage, clear freshly appended slots,
// then per element strong-acquire the source, drop the destination's old reference (skip release
// when GC-tagged), store source pointer. Slots whose addresses coincide are left alone.
// src: PC_PDB_2019 0x14216c1a0   Original: Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp

extern void FUN_1420cbbf0(void*, void*, size_t);
extern void FUN_1420c6790(const void*);

// The GFx AS3 instance header. Only the refcount word at +0x20 is touched by this function.
class XML_Instance_Min
{
public:
    void*             m_vtable;           // +0x00
    unsigned __int64  m_objectIdentity;   // +0x08
    unsigned __int64  m_gcHeader[2];      // +0x10
    int               m_refCountAndFlags; // +0x20, unsigned in practice (low 22 bits = count)
};

// ArrayBase<ArrayData<...>> flattened: the single ArrayData field is at offset 0, so the
// layout is just (array ptr, size, capacity) — 24 bytes total.
struct ScaleformArrayBase_XML
{
    void**   m_Array;      // +0x00
    size_t   m_Size;       // +0x08
    size_t   m_Capacity;   // +0x10

    const ScaleformArrayBase_XML& FUN_14216c1a0(const ScaleformArrayBase_XML& a);
};

const ScaleformArrayBase_XML& ScaleformArrayBase_XML::FUN_14216c1a0(const ScaleformArrayBase_XML& a)
{
    const size_t count = a.m_Size;
    const size_t start = m_Size;

    FUN_1420cbbf0(this, this, count);

    if (count > start)
    {
        void** p = m_Array + start;
        for (size_t i = count - start; i != 0; --i)
        {
            if (p) *p = 0;
            ++p;
        }
    }

    for (size_t i = 0; i < m_Size; ++i)
    {
        void** s = a.m_Array + i;
        void** d = m_Array + i;

        if (s != d)
        {
            XML_Instance_Min* src = (XML_Instance_Min*)*s;
            if (src)
                src->m_refCountAndFlags = (src->m_refCountAndFlags + 1) & ~0x70400000;

            XML_Instance_Min* dst = (XML_Instance_Min*)*d;
            if (dst)
            {
                if ((unsigned __int64)dst & 1)
                    *d = (void*)((char*)dst - 1);
                else if (dst->m_refCountAndFlags & 0x3fffff)
                {
                    --dst->m_refCountAndFlags;
                    FUN_1420c6790(dst);
                }
            }

            *d = *s;
        }
    }

    return *this;
}
}   // namespace f4m_14216c1a0

// @f4 0x14216c280
namespace f4m_14216c280 {
void FUN_142080fd0(uint64_t, uint64_t);
void FUN_1420cbf50(int64_t *a1,uint64_t a2,uint64_t a3);

int64_t * FUN_14216c280(int64_t *a1,int64_t * __restrict a2)
{
  uint64_t u1;
  uint32_t *pu2;
  uint64_t u3;
  uint64_t l4;
  uint64_t u5;

  u5 = (uint64_t)a2[1];
  u1 = (uint64_t)a1[1];
  FUN_1420cbf50(a1,(uint64_t)a1[3],u5);
  u3 = 0;
  if (u5 > u1) {
    pu2 = (uint32_t *)(u1 * 0x20 + *a1);
    for (l4 = u5 - u1; l4; l4 = l4 + -1) {
      if (pu2 != (uint32_t *)0x0) {
        *pu2 = 0;
        *(uint64_t *)(pu2 + 2) = 0;
      }
      pu2 = pu2 + 8;
    }
  }
  if ((uint64_t)a1[1] > u3) {
    u5 = u3;
    do {
      FUN_142080fd0(*a1 + u5,*a2 + u5);
      u3 = u3 + 1;
      u5 = u5 + 0x20;
    } while (u3 < (uint64_t)a1[1]);
  }
  return a1;
}
}   // namespace f4m_14216c280

// @f4 0x14216c330
namespace f4m_14216c330 {
void FUN_14216c280(void*);

void* FUN_14216c330(void* apArg1)
{
    FUN_14216c280(apArg1);
    return apArg1;
}
}   // namespace f4m_14216c330

// @f4 0x14216c350
namespace f4m_14216c350 {
void FUN_14216c1a0(void*);

void* FUN_14216c350(void* apArg1)
{
    FUN_14216c1a0(apArg1);
    return apArg1;
}
}   // namespace f4m_14216c350

// @f4 0x14216c370
namespace f4m_14216c370 {
extern void FUN_142180c40(uint64_t, uint64_t, uint64_t);

void FUN_14216c370(int64_t argument1,int64_t argument2)
{
  FUN_142180c40((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 8)), (uint64_t)(argument2));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return;
}
}   // namespace f4m_14216c370

// @f4 0x14216c3a0
namespace f4m_14216c3a0 {
extern void FUN_142180c40(uint64_t, uint64_t, uint64_t);

void FUN_14216c3a0(int64_t argument1,int64_t argument2)
{
  FUN_142180c40((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 8)), (uint64_t)(argument2));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return;
}
}   // namespace f4m_14216c3a0

// @f4 0x14216c3f0
namespace f4m_14216c3f0 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_142080fd0(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_14216c3f0(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_142080fd0(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_14216c3f0

// @f4 0x14216c440
namespace f4m_14216c440 {
extern void FUN_142180c40(uint64_t, uint64_t, uint64_t);

void FUN_14216c440(int64_t argument1,int64_t argument2)
{
  FUN_142180c40((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 8)), (uint64_t)(argument2));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return;
}
}   // namespace f4m_14216c440

// @f4 0x14216c470
namespace f4m_14216c470 {
namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00, unk08, unk10;
    unsigned RefCount;   // 18
};
class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    void AssignNode(ASStringNode* pnode) { pnode->AddRef(); pNode->Release(); pNode = pnode; }
    ASStringNode* pNode;
};
}
namespace GFx { namespace AS3 { class Value; } }
template <class T1, class T2> struct Pair {
    Pair& operator=(const Pair& src);
    T1 First;
    T2 Second;
};
}

using namespace Scaleform;

typedef Pair<GFx::ASString, const GFx::AS3::Value*> StrValPair;

// src: PC_PDB_2019 0x14216c470
template <>
StrValPair& StrValPair::operator=(const StrValPair& src) {
    First = src.First;
    Second = src.Second;
    return *this;
}
}   // namespace f4m_14216c470

// @f4 0x14216c4e0
namespace f4m_14216c4e0 {
// src: PC_PDB_2019 0x14216c4e0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class NamespaceInstanceFactory;
		}
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::AS3::NamespaceInstanceFactory>;
}
}   // namespace f4m_14216c4e0

// @f4 0x14216c520
namespace f4m_14216c520 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_14216c520(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_14216c520

// @f4 0x14216c560
namespace f4m_14216c560 {
// src: PC_PDB_2019 0x14216c560
// Scaleform AS3 SPtr<Namespace>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Namespace : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Namespace const>& SPtr<Instances::fl::Namespace const>::operator=(Pickable<Instances::fl::Namespace const> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c560

// @f4 0x14216c5d0
namespace f4m_14216c5d0 {
// src: PC_PDB_2019 0x14216c5d0
// Scaleform AS3 SPtr<Domain>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Domain : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Domain>& SPtr<Instances::fl::Domain>::operator=(Pickable<Instances::fl::Domain> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c5d0

// @f4 0x14216c630
namespace f4m_14216c630 {
// src: PC_PDB_2019 0x14216c630
// Scaleform AS3 SPtr<MethodInd>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class MethodInd : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::MethodInd>& SPtr<InstanceTraits::MethodInd>::operator=(Pickable<InstanceTraits::MethodInd> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c630

// @f4 0x14216c690
namespace f4m_14216c690 {
// src: PC_PDB_2019 0x14216c690
// Scaleform AS3 SPtr<Namespace>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Namespace : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Namespace>& SPtr<Instances::fl::Namespace>::operator=(Pickable<Instances::fl::Namespace> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c690

// @f4 0x14216c6f0
namespace f4m_14216c6f0 {
// src: PC_PDB_2019 0x14216c6f0
// Scaleform AS3 SPtr<Object>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::Object>& SPtr<Instances::fl::Object>::operator=(Pickable<Instances::fl::Object> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c6f0

// @f4 0x14216c750
namespace f4m_14216c750 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class QName
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
};
}
}

void FUN_1420c6790(Instances::fl::QName*, const void*);

template <class T>
class SPtr
{
public:
    SPtr& operator=(const SPtr& other);
    T* pObject;
};

// src: PC_PDB_2019 0x14216c750
template <>
SPtr<Instances::fl::QName>& SPtr<Instances::fl::QName>::operator=(const SPtr& other)
{
    if (&other != this)
    {
        if (other.pObject != 0)
        {
            other.pObject->RefCount = (other.pObject->RefCount + 1) & 0x8fbfffff;
        }
        if (pObject != 0)
        {
            if ((((unsigned __int64)pObject) & 1) != 0)
            {
                pObject = (Instances::fl::QName*)((uint8_t*)pObject - 1);
            }
            else
            {
                if ((pObject->RefCount & 0x3fffff) != 0)
                {
                    Instances::fl::QName* old = pObject;
                    pObject->RefCount = pObject->RefCount - 1;
                    FUN_1420c6790(old, &other);
                }
            }
        }
        pObject = other.pObject;
    }
    return *this;
}
}
}
}
}   // namespace f4m_14216c750

// @f4 0x14216c7e0
namespace f4m_14216c7e0 {
// src: PC_PDB_2019 0x14216c7e0
// Scaleform AS3 SPtr<Thunk>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class Thunk : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::Thunk>& SPtr<InstanceTraits::Thunk>::operator=(Pickable<InstanceTraits::Thunk> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c7e0

// @f4 0x14216c840
namespace f4m_14216c840 {
// src: PC_PDB_2019 0x14216c840
// Scaleform AS3 SPtr<ThunkFunction>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class ThunkFunction : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::ThunkFunction>& SPtr<InstanceTraits::ThunkFunction>::operator=(Pickable<InstanceTraits::ThunkFunction> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c840

// @f4 0x14216c8a0
namespace f4m_14216c8a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*, Object*);

void* FUN_14216c8a0(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    FUN_1420c6790(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace f4m_14216c8a0

// @f4 0x14216c920
namespace f4m_14216c920 {
// src: PC_PDB_2019 0x14216c920
// Scaleform AS3 SPtr<VTableInd>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace InstanceTraits
{
class VTableInd : public Object
{
};
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<InstanceTraits::VTableInd>& SPtr<InstanceTraits::VTableInd>::operator=(Pickable<InstanceTraits::VTableInd> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216c920

// @f4 0x14216c980
namespace f4m_14216c980 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*, Object*);

void* FUN_14216c980(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    FUN_1420c6790(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace f4m_14216c980

// @f4 0x14216ca00
namespace f4m_14216ca00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*, Object*);

void* FUN_14216ca00(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    FUN_1420c6790(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace f4m_14216ca00

// @f4 0x14216ca70
namespace f4m_14216ca70 {
// src: PC_PDB_2019 0x14216ca70
// Scaleform AS3 SPtr<XMLAttr>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class XMLAttr : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::XMLAttr>& SPtr<Instances::fl::XMLAttr>::operator=(Pickable<Instances::fl::XMLAttr> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216ca70

// @f4 0x14216cae0
namespace f4m_14216cae0 {
// src: PC_PDB_2019 0x14216cae0
// Scaleform AS3 SPtr<XMLList>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class XMLList : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl::XMLList>& SPtr<Instances::fl::XMLList>::operator=(Pickable<Instances::fl::XMLList> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14216cae0

// @f4 0x14216cb40
namespace f4m_14216cb40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_1421aca00(void*, Object*);

void* FUN_14216cb40(Object3* apArg1, Object* apArg2)
{
    void* value = apArg2->m0;
    ++apArg2->m0->m18;
    void* value2 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        FUN_1421aca00(value2, apArg2);
    }
    apArg1->m0 = (Object4*)value;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_14216cb40

// @f4 0x14216cb90
namespace f4m_14216cb90 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14216cb90
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    FUN_14210ebf0();
     void    FUN_14210ec90();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->FUN_14210ebf0();
        if (pObject) pObject->FUN_14210ec90();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    FUN_14210ebf0()
    {
        RefCount++;
    }
    void    FUN_14210ec90()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    void        operator = (const ASString& src)
    {
        AssignNode(src.pNode);
    }
    inline void    AssignNode(ASStringNode *pnode)
    {
        pnode->FUN_14210ebf0();
        pNode->FUN_14210ec90();
        pNode = pnode;
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        Namespace& operator =(const Namespace& other);
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
        Ptr<NamespaceInstanceFactory>   pFactory;
        Value                           Prefix;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
struct NamespaceKey
{
};
class NamespaceInstanceFactory : public RefCountBase<NamespaceInstanceFactory, StatMV_VM_ITraits_Mem>
{
};
namespace Instances { namespace fl
{
    Namespace& Namespace::operator =(const Namespace& other)
    {
        if (this != &other)
        {
            Prefix = other.Prefix;
            Uri = other.Uri;
            Kind = other.Kind;
            pFactory = other.pFactory;
        }
        return *this;
    }
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
}   // namespace f4m_14216cb90

// @f4 0x14216cc20
namespace f4m_14216cc20 {
void FUN_142180dd0(void*);

void* FUN_14216cc20(void* apArg1)
{
    FUN_142180dd0(apArg1);
    return apArg1;
}
}   // namespace f4m_14216cc20

// @f4 0x14216cc40
namespace f4m_14216cc40 {
extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class GASRefCountBase {
public:
    char pad[0x20];
    mutable uint32_t RefCount;
    char pad2[4];
};

namespace Instances {
namespace fl {
class Namespace : public GASRefCountBase {
public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
};
} // namespace fl
} // namespace Instances

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    enum {
        kindMask = 0x1F,
        weakRefMask = 0x200
    };

    union V1U {
        Instances::fl::Namespace* VNs;
        uint64_t dummy;
    };
    union V2U {
        void* p;
        uint64_t dummy;
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
        VStruct VS;
        uint64_t dummy[2];

        VU() {}
        VU(Instances::fl::Namespace* v) {
            VS._1.VNs = v;
        }
    };

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsRefCounted() const {
        return GetKind() > kClassTraits;
    }
    bool IsWeakRef() const {
        return (Flags & weakRefMask) != 0;
    }

    void SetKind(KindType v) {
        Flags = (Flags & ~kindMask) | static_cast<uint32_t>(v);
    }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void Assign(Instances::fl::Namespace* v) {
        Release();
        SetKind(kNamespace);
        value = v;
        if (v)
            v->AddRef();
    }

    // src: PC_PDB_2019 0x14216cc40
    Value& operator=(Instances::fl::Namespace* v);
};

Value& Value::operator=(Instances::fl::Namespace* v) {
    Assign(v);
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216cc40
