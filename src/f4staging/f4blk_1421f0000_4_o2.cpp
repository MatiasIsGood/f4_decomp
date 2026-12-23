// src/f4staging/f4blk_1421f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421f4080
namespace f4m_1421f4080 {
struct Allocator_1421f4080
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Allocator_1421f4080* DAT_146577eb0;

struct Block_1421f4080
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Owner_1421f4080
{
    uintptr_t tagged;
    uint8_t unk08[0x10];
    uint8_t sub18;
};

void FUN_1421f29f0(void* sub);

void FUN_1421f4080(Owner_1421f4080* owner)
{
    FUN_1421f29f0(&owner->sub18);

    Block_1421f4080* block = (Block_1421f4080*)(owner->tagged & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        DAT_146577eb0->unk60(block);
}
}   // namespace f4m_1421f4080

// @f4 0x1421f40e0
namespace f4m_1421f40e0 {
// src: PC_PDB_2019 0x1421f40e0
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap_1421f40e0
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap_1421f40e0* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

struct Entry_1421f40e0
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType_1421f40e0
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1421f40e0
{
    Entry_1421f40e0& E(unsigned __int64 index) { return ((Entry_1421f40e0*)(pTable + 1))[index]; }
    ~HashSet_1421f40e0()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry_1421f40e0* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }
    TableType_1421f40e0* pTable;
};

void FUN_1421f40e0(HashSet_1421f40e0* p)
{
    p->~HashSet_1421f40e0();
}
}   // namespace f4m_1421f40e0

// @f4 0x1421f4260
namespace f4m_1421f4260 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_1421f8670(void*, void*);

Object* FUN_1421f4260(Object* apArg1, void* apArg2)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != apArg2)
    {
        void* value3 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            void* value2 = apArg1->m0;
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                FUN_1421f8670(value->m0, value->m8);
                DAT_146577eb0->vf12(value->m0);
                DAT_146577eb0->vf12(value);
                value2 = value;
            }
            value3 = value2;
        }
        apArg1->m0 = (Object2*)apArg2;
        value4 = value3;
    }
    apArg1->m8 = (apArg2 != 0);
    return apArg1;
}
}   // namespace f4m_1421f4260

// @f4 0x1421f42e0
namespace f4m_1421f42e0 {
typedef void (*Callback1V)(uint64_t);

uint64_t * FUN_1421f42e0(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  value1 = argument1[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  argument1[1] = argument2[1];
  return argument1;
}
}   // namespace f4m_1421f42e0

// @f4 0x1421f4340
namespace f4m_1421f4340 {
typedef void (*Callback1V)(uint64_t);

void FUN_1421f4340(uint64_t *argument1,uint64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  value2 = argument1[1];
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 0x10)))((uint64_t)(value2 + 0x10));
  }
  argument1[1] = *value1;
  return;
}
}   // namespace f4m_1421f4340

// @f4 0x1421f43a0
namespace f4m_1421f43a0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void FUN_1421281b0(void*, Object*);
void FUN_142128e20(void*);

void* FUN_1421f43a0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            FUN_1421281b0(apArg2->m10, apArg2);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            FUN_142128e20(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1421f43a0

// @f4 0x1421f4400
namespace f4m_1421f4400 {
// src: PC_PDB_2019 0x1421f4400
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

class ResourceId
{
public:
    class HashOp;
    ResourceId& operator=(const ResourceId& src) { Id = src.Id; return *this; }
    unsigned int Id;
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if (src.HType == RH_Pointer && src.pResource)
            src.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
    HandleType HType;
    union
    {
        Resource* pResource;
        unsigned int BindIndex;
    };
};

}

template <class C, class U, class HashF> struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
    C First;
    U Second;
};

template void HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::operator=(const NodeRef&);

}
}   // namespace f4m_1421f4400

// @f4 0x1421f4460
namespace f4m_1421f4460 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void FUN_142123730(void*, void*);

void* FUN_1421f4460(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    FUN_142123730(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f4460

// @f4 0x1421f44b0
namespace f4m_1421f44b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142123730(void*, void*);

void* FUN_1421f44b0(Object2* apArg1, Object* apArg2)
{
    FUN_142123730(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f44b0

// @f4 0x1421f44e0
namespace f4m_1421f44e0 {
extern void FUN_142123730(uint64_t, uint64_t);

void FUN_1421f44e0(int64_t argument1,uint64_t *argument2)
{
  FUN_142123730((uint64_t)(argument1), (uint64_t)(*argument2));
  *(uint8_t *)(argument1 + 8) = *(uint8_t *)argument2[1];
  return;
}
}   // namespace f4m_1421f44e0

// @f4 0x1421f4510
namespace f4m_1421f4510 {
// src: PC_PDB_2019 0x1421f4510
namespace Scaleform
{
	namespace GFx
	{
		namespace MovieDefImpl
		{
			class BindTaskData;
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

	template class Ptr<GFx::MovieDefImpl::BindTaskData>;
}
}   // namespace f4m_1421f4510

// @f4 0x1421f4550
namespace f4m_1421f4550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421f4550(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4550

// @f4 0x1421f4590
namespace f4m_1421f4590 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421f4590(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4590

// @f4 0x1421f45d0
namespace f4m_1421f45d0 {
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

void* FUN_1421f45d0(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_1421f45d0

// @f4 0x1421f4610
namespace f4m_1421f4610 {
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

void* FUN_1421f4610(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_1421f4610

// @f4 0x1421f4650
namespace f4m_1421f4650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421f4650(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4650

// @f4 0x1421f4690
namespace f4m_1421f4690 {
// src: PC_PDB_2019 0x1421f4690
namespace Scaleform
{
	namespace GFx
	{
		class ImagePacker;
	}
	void FUN_14210ecb0(void* apObject);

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
			FUN_14210ecb0(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImagePacker>;
}
}   // namespace f4m_1421f4690

// @f4 0x1421f46d0
namespace f4m_1421f46d0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1421f46d0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1421f46d0

// @f4 0x1421f4720
namespace f4m_1421f4720 {
// src: PC_PDB_2019 0x1421f4720
namespace Scaleform
{
	class Unnamed_1421f4720;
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

	template class Ptr<Unnamed_1421f4720>;
}
}   // namespace f4m_1421f4720

// @f4 0x1421f4760
namespace f4m_1421f4760 {
// src: PC_PDB_2019 0x1421f4760
namespace Scaleform
{
	class Unnamed_1421f4760;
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

	template class Ptr<Unnamed_1421f4760>;
}
}   // namespace f4m_1421f4760

// @f4 0x1421f47a0
namespace f4m_1421f47a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421f47a0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f47a0

// @f4 0x1421f47e0
namespace f4m_1421f47e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421f47e0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f47e0

// @f4 0x1421f4820
namespace f4m_1421f4820 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421281b0(void*, void*);
void FUN_142128e20(void*);

void* FUN_1421f4820(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1421281b0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_142128e20(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4820

// @f4 0x1421f4860
namespace f4m_1421f4860 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_142123730(void*, void*);

void* FUN_1421f4860(Object2* apArg1, Object* apArg2)
{
    FUN_142123730(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f4860

// @f4 0x1421f4890
namespace f4m_1421f4890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_142123730(void*, void*);

void* FUN_1421f4890(Object3* apArg1, Object* apArg2)
{
    FUN_142123730(apArg1, apArg2->m0);
    void* value = apArg2->m8;
    apArg1->m8 = apArg2->m8->m0;
    return value;
}
}   // namespace f4m_1421f4890

// @f4 0x1421f48c0
namespace f4m_1421f48c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void FUN_142123730(void*, void*);
void FUN_1421281b0(void*);
void FUN_142128e20(void*);

void* FUN_1421f48c0(Object2* apArg1, Object* apArg2)
{
    FUN_142123730(apArg1, apArg2);
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            FUN_1421281b0(apArg2->m10);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            FUN_142128e20(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1421f48c0

// @f4 0x1421f4920
namespace f4m_1421f4920 {
struct Source_1421f4920
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct Wrapper_1421f4920
{
    void* unk00;
    Source_1421f4920* source;
};

struct Target_1421f4920
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

void FUN_142123730(Target_1421f4920* target, void* arg);
void FUN_1421281b0(void* arg);
void FUN_142128e20(void* arg);

void FUN_1421f4920(Target_1421f4920* target, Wrapper_1421f4920* wrapper)
{
    FUN_142123730(target, wrapper->unk00);

    Source_1421f4920* source = wrapper->source;

    if (source->unk00 == 0 && source->unk08 != 0)
        FUN_1421281b0(source->unk08);

    if (target->unk08 == 0 && target->unk10 != 0)
        FUN_142128e20(target->unk10);

    target->unk08 = source->unk00;
    target->unk10 = source->unk08;
}
}   // namespace f4m_1421f4920

// @f4 0x1421f4980
namespace f4m_1421f4980 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1421f4980(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->m2c = apArg2->m2c;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    if (apArg2->m40 != 0)
    {
        FUN_14210ebf0(apArg2->m40, apArg2);
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m4c = apArg2->m4c;
    apArg1->m50 = apArg2->m50;
    apArg1->m58 = apArg2->m58;
    apArg1->m60 = apArg2->m60;
    apArg1->m62 = apArg2->m62;
    apArg1->m64 = apArg2->m64;
    apArg1->m65 = apArg2->m65;
    return apArg1;
}
}   // namespace f4m_1421f4980

// @f4 0x1421f4a50
namespace f4m_1421f4a50 {
namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID, class SizePolicy>
class Array {
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;
};

class String {
public:
    void* pData;
};

namespace GFx {

struct FileTypeConstants {
    enum FileFormatType {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX
    };
};

struct ExporterInfo {
    FileTypeConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    UInt16 Version;
    UInt32 ExportFlags;
};

class ExporterInfoImpl {
public:
    const ExporterInfoImpl& operator=(const ExporterInfoImpl& src);

    void SetData(UInt16 version, FileTypeConstants::FileFormatType format, const char* pname, const char* pprefix,
                 UInt32 flags, const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets);

    ExporterInfo SI;
    String Prefix;
    String SWFName;
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;
};

// src: PC_PDB_2019 0x1421f4a50
const ExporterInfoImpl& ExporterInfoImpl::operator=(const ExporterInfoImpl& src) {
    SetData(src.SI.Version, src.SI.Format, src.SI.pSWFName, src.SI.pPrefix, src.SI.ExportFlags, 0);
    return *this;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f4a50

// @f4 0x1421f4aa0
namespace f4m_1421f4aa0 {
// src: PC_PDB_2019 0x1421f4aa0 (declaration types; members are read and written at byte offsets)

void FUN_14212f660(uint8_t*, uint16_t, int32_t, uint8_t*, uint8_t*, uint32_t, uint8_t*);

uint8_t* FUN_1421f4aa0(uint8_t* self, uint8_t* a1)
{
    float t0;
    float t1;
    float t2;
    *(uint32_t*)(self) = *(uint32_t*)(a1);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x2c) = *(uint32_t*)(a1 + 0x4);
    t0 = *(float*)(a1 + 0x1c);
    t1 = *(float*)(a1 + 0x18);
    t2 = *(float*)(a1 + 0x14);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x20) = *(uint32_t*)(a1 + 0x10);
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x1c) = t2;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x18) = t1;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x14) = t0;
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x10) = *(uint32_t*)(a1 + 0x20);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0xc) = *(uint32_t*)(a1 + 0x24);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x8) = *(uint32_t*)(a1 + 0x28);
    FUN_14212f660((uint8_t*)((uint64_t)self + (uint64_t)0x30), (uint16_t)*(uint16_t*)(a1 + 0x48), (int32_t)*(uint32_t*)(a1 + 0x30), (uint8_t*)*(uint64_t*)(a1 + 0x40), (uint8_t*)*(uint64_t*)(a1 + 0x38), *(uint32_t*)(a1 + 0x4c), 0);
    return self;
}
}   // namespace f4m_1421f4aa0

// @f4 0x1421f4b20
namespace f4m_1421f4b20 {
void FUN_142123730(void*);

void* FUN_1421f4b20(void* apArg1)
{
    FUN_142123730(apArg1);
    return apArg1;
}
}   // namespace f4m_1421f4b20

// @f4 0x1421f4e70
namespace f4m_1421f4e70 {
// src: PC_PDB_2019 0x1421f4e70

// The Scaleform string type is not part of the shared headers, so the pieces this comparison
// needs are declared here.

namespace Scaleform
{

// A reference-counted immutable string. The stored pointer is tagged: its low two bits name
// the heap the characters were allocated from, so the character data is reached by clearing
// them and stepping past the descriptor header.
class String
{
public:
    struct DataDesc
    {
        int RefCount;                     // 0x0
        int Length;                       // 0x4
        int Capacity;                     // 0x8
        char Data[1];                     // 0xc
    };

    // Comparison key that ignores case.
    struct NoCaseKey
    {
        const String* pStr;
    };

    bool operator==(const NoCaseKey& strKey) const;

    // Compares two null-terminated strings without regard to case.
    static int CompareNoCase(const char* a, const char* b);

    const char* GetData() const
    {
        return (const char*)(((unsigned __int64)HeapTypeBits & ~(unsigned __int64)3) + 0xc);
    }

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// A string equals a case-insensitive key when the two character sequences compare equal.
bool String::operator==(const NoCaseKey& strKey) const
{
    const String& rhs = *strKey.pStr;
    return CompareNoCase(GetData(), (const char*)(((unsigned __int64)rhs.HeapTypeBits & ~(unsigned __int64)3) + 0xc)) == 0;
}

}  // namespace Scaleform
}   // namespace f4m_1421f4e70
