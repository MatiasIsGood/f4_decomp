// src/f4staging/f4blk_1422b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b93e0
namespace f4m_1422b93e0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142ee54d0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1422b93e0(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142ee54d0;
    return object;
}
}   // namespace f4m_1422b93e0

// @f4 0x1422b9410
namespace f4m_1422b9410 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5530[];
void FUN_14205f840(void*);

void* FUN_1422b9410(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee5530;
    return apArg1;
}
}   // namespace f4m_1422b9410

// @f4 0x1422b9440
namespace f4m_1422b9440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5ef0[];
void FUN_142166e80(void*);

void* FUN_1422b9440(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee5ef0;
    return apArg1;
}
}   // namespace f4m_1422b9440

// @f4 0x1422b9470
namespace f4m_1422b9470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5f50[];
void FUN_14205f840(void*);

void* FUN_1422b9470(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee5f50;
    return apArg1;
}
}   // namespace f4m_1422b9470

// @f4 0x1422b94a0
namespace f4m_1422b94a0 {
extern uint8_t DAT_142ee5e70[];
extern void FUN_142166ee0(void);

uint64_t * FUN_1422b94a0(uint64_t *argument1)
{
  FUN_142166ee0();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee5e70);
  return argument1;
}
}   // namespace f4m_1422b94a0

// @f4 0x1422b94d0
namespace f4m_1422b94d0 {
struct Object;
struct Object2;
struct Object3;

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

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char DAT_142ee5648[];
extern unsigned char DAT_142ee5dd0[];
void FUN_142166f40(void*, void*);

void* FUN_1422b94d0(Object* apArg1, Object2* apArg2)
{
    FUN_142166f40(apArg1, apArg2);
    apArg1->m0 = DAT_142ee5dd0;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5648;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = value;
    return apArg1;
}
}   // namespace f4m_1422b94d0

// @f4 0x1422b9530
namespace f4m_1422b9530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5ca0[];
void FUN_142166e80(void*);

void* FUN_1422b9530(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee5ca0;
    return apArg1;
}
}   // namespace f4m_1422b9530

// @f4 0x1422b9560
namespace f4m_1422b9560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5d00[];
void FUN_14205f840(void*);

void* FUN_1422b9560(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee5d00;
    return apArg1;
}
}   // namespace f4m_1422b9560

// @f4 0x1422b9590
namespace f4m_1422b9590 {
extern uint8_t DAT_142ee5c20[];
extern void FUN_142166ee0(void);

uint64_t * FUN_1422b9590(uint64_t *argument1)
{
  FUN_142166ee0();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee5c20);
  return argument1;
}
}   // namespace f4m_1422b9590

// @f4 0x1422b95c0
namespace f4m_1422b95c0 {
struct Object;
struct Object2;
struct Object3;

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

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char DAT_142ee5b58[];
extern unsigned char DAT_142ee5b80[];
void FUN_142166f40(void*, void*);

void* FUN_1422b95c0(Object* apArg1, Object2* apArg2)
{
    FUN_142166f40(apArg1, apArg2);
    apArg1->m0 = DAT_142ee5b80;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5b58;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = value;
    return apArg1;
}
}   // namespace f4m_1422b95c0

// @f4 0x1422b9620
namespace f4m_1422b9620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee57c0[];
void FUN_142166e80(void*);

void* FUN_1422b9620(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee57c0;
    return apArg1;
}
}   // namespace f4m_1422b9620

// @f4 0x1422b9650
namespace f4m_1422b9650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5820[];
void FUN_14205f840(void*);

void* FUN_1422b9650(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee5820;
    return apArg1;
}
}   // namespace f4m_1422b9650

// @f4 0x1422b9680
namespace f4m_1422b9680 {
extern uint8_t DAT_142ee5740[];
extern void FUN_142166ee0(void);

uint64_t * FUN_1422b9680(uint64_t *argument1)
{
  FUN_142166ee0();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee5740);
  return argument1;
}
}   // namespace f4m_1422b9680

// @f4 0x1422b96b0
namespace f4m_1422b96b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee5670[];
extern unsigned char DAT_142ee56a0[];
void FUN_142166f40(void*, void*);

void* FUN_1422b96b0(Object* apArg1, Object2* apArg2)
{
    FUN_142166f40(apArg1, apArg2);
    apArg1->m0 = DAT_142ee56a0;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5670;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m70)[0] = value;
    return apArg1;
}
}   // namespace f4m_1422b96b0

// @f4 0x1422b9710
namespace f4m_1422b9710 {
struct ConstructedObject;

struct ConstructedObject_1422b9710
{
    const void* vtable;             
    uint8_t unk08[0x70];            
    int32_t typeId;                 
    uint8_t unk7c[0x54];            
    void* unkd0;                    
};
void FUN_142166e80(ConstructedObject*);

extern const char DAT_142ee6140;

ConstructedObject_1422b9710* FUN_1422b9710(ConstructedObject_1422b9710* object)
{
    FUN_142166e80((ConstructedObject*)object);
    object->vtable = &DAT_142ee6140;
    object->unkd0 = 0;
    object->typeId = 0xb;
    return object;
}
}   // namespace f4m_1422b9710

// @f4 0x1422b9750
namespace f4m_1422b9750 {
// Vector_object class traits: the AS3 class "Vector.<*>".

// ClassInfo of Vector.<*> passed to the base constructor.
extern const char DAT_142ee5270[];
// Virtual function tables of the class traits and of the class object.
extern const void* const DAT_142ee6140[];
extern const void* const DAT_142ee61a0[];
// URI of the namespace the instance traits live in.
extern const char* DAT_143866668;

namespace Scaleform
{
	// Memory heap; only the allocation slot is used here.
	class MemoryHeap
	{
	public:
		virtual void Slot00() throw();
		virtual void Slot01() throw();
		virtual void Slot02() throw();
		virtual void Slot03() throw();
		virtual void Slot04() throw();
		virtual void Slot05() throw();
		virtual void Slot06() throw();
		virtual void Slot07() throw();
		virtual void Slot08() throw();
		virtual void Slot09() throw();
		virtual void* Alloc(unsigned __int64 size, const void* info) throw();
	};

	namespace GFx
	{
		class ASString;

		namespace AS3
		{
			class VM;

			namespace Instances
			{
				namespace fl
				{
					class Namespace;
				}
			}

			namespace InstanceTraits
			{
				class Traits;
			}

			// Garbage-collected, reference-counted object.
			class RefCountBaseGC
			{
			public:
				const void* const* vfptr;	// 00
				char pad08[0x18];
				mutable unsigned RefCount;	// 20

				void AddRef() const
				{
					RefCount = (RefCount + 1) & 0x8FBFFFFF;
				}
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				void Init(T* p)
				{
					pObject = p;
					if (pObject)
						pObject->AddRef();
				}
			};

			// Freshly created object handed over without a reference count change.
			template <class T>
			class Pickable
			{
			public:
				T* pV;

				Pickable(T* p) : pV(p)
				{
				}

				T& operator*() const
				{
					return *pV;
				}
			};

			namespace ClassTraits
			{
				class Traits : public RefCountBaseGC
				{
				public:
					char pad28[0x78 - 0x28];
					int TraitsType;							// 78
					char pad7C[0xc8 - 0x7c];
					InstanceTraits::Traits* ITraits;		// C8

					// Scaleform::GFx::AS3::ClassTraits::Traits::SetInstanceTraits
					void FUN_1420cfe40(InstanceTraits::Traits* itraits) throw();
				};

				namespace fl
				{
					class Object : public Traits
					{
					public:
						// Scaleform::GFx::AS3::ClassTraits::fl::Object::Object
						void FUN_142166e80(VM& vm, const char* ci) throw();
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						SPtr<const Traits> EnclosedClassTraits;	// D0

						Vector_object(VM& vm, const ASString& n, const Traits& ect) throw();
					};
				}
			}

			class VM
			{
			public:
				char pad000[0x30];
				MemoryHeap* MHeap;							// 30
				char pad038[0x1d8 - 0x38];
				ClassTraits::Traits* TraitsObject;		// 1D8

				// Scaleform::GFx::AS3::VM::MakeInternedNamespace
				Pickable<Instances::fl::Namespace> FUN_1420b73e0(int kind, const char* uri) throw();
			};

			namespace InstanceTraits
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::Vector_object
						Traits* FUN_1422b9890(VM& vm, const ASString& n, Instances::fl::Namespace& ns, Traits* parent, bool isDynamic, bool isFinal) throw();
					};
				}
			}

			namespace Classes
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						const void* const* vfptr;	// 00

						// Scaleform::GFx::AS3::Class::Class
						void FUN_14205f840(ClassTraits::Traits& traits) throw();
					};
				}
			}
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422b9750
ClassTraits::fl_vec::Vector_object::Vector_object(VM& vm, const ASString& n, const Traits& ect) throw()
{
	FUN_142166e80(vm, DAT_142ee5270);
	vfptr = DAT_142ee6140;
	EnclosedClassTraits.Init(&ect);
	TraitsType = 11;

	// Instance traits of Vector.<*>: dynamic and final, derived from Object.
	InstanceTraits::fl_vec::Vector_object* itraits = static_cast<InstanceTraits::fl_vec::Vector_object*>(vm.MHeap->Alloc(0xd8, 0));
	InstanceTraits::Traits* it;
	if (itraits)
	{
		InstanceTraits::Traits* parent = vm.TraitsObject->ITraits;
		it = itraits->FUN_1422b9890(vm, n, *vm.FUN_1420b73e0(0, DAT_143866668), parent, true, true);
	}
	else
	{
		it = 0;
	}
	FUN_1420cfe40(it);

	// The class object registers itself with these traits.
	Classes::fl_vec::Vector_object* cls = static_cast<Classes::fl_vec::Vector_object*>(vm.MHeap->Alloc(0x50, 0));
	if (cls)
	{
		cls->FUN_14205f840(*this);
		cls->vfptr = DAT_142ee61a0;
	}
}
}   // namespace f4m_1422b9750

// @f4 0x1422b9860
namespace f4m_1422b9860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee61a0[];
void FUN_14205f840(void*);

void* FUN_1422b9860(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee61a0;
    return apArg1;
}
}   // namespace f4m_1422b9860

// @f4 0x1422b9890
namespace f4m_1422b9890 {
extern unsigned char DAT_142ee5270[];
extern __int64 DAT_142ee5290;
extern unsigned char DAT_142ee60c0[];
void FUN_1420621d0(__int64, __int64, __int64, __int64, __int64, unsigned char, unsigned char);
void FUN_1420797a0(__int64, __int64, __int64);
void FUN_14207e100(__int64, __int64);

__int64 FUN_1422b9890(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 value4, unsigned char flag, unsigned char flag2)
{
    __int64 value6;
    __int64 value8;
    FUN_1420621d0(obj, value, value2, value3, value4, (unsigned char)(unsigned int)flag, (unsigned char)(unsigned int)flag2);
    *(__int64*)((char*)obj + 0x70) |= (__int64)1;
    *(int*)((char*)obj + 0x78) = 11;
    *(int*)((char*)obj + 0x68) = 120;
    *(__int64*)obj = (__int64)DAT_142ee60c0;
    __int64 ptr = *(__int64*)DAT_142ee5270;
    unsigned char flag3 = 0;
    unsigned int value5 = *(unsigned short*)((char*)ptr + 0xc);
    if ((int)value5 > 0) {
        do {
            value6 = (unsigned int)flag3;
            FUN_14207e100(obj, (value6 + (value6 << 1)) << 3);
            flag3 = (unsigned char)(flag3 + 1);
        } while ((int)(unsigned int)flag3 < (int)value5);
        ptr = *(__int64*)DAT_142ee5270;
    }
    unsigned int value7 = *(unsigned short*)((char*)ptr + 0xa);
    unsigned char flag4 = 0;
    if ((int)value7 > 0) {
        do {
            value8 = (unsigned int)flag4;
            FUN_1420797a0(obj, (__int64)DAT_142ee5270, ((value8 + (value8 << 1)) << 4) + DAT_142ee5290);
            flag4 = (unsigned char)(flag4 + 1);
        } while ((int)(unsigned int)flag4 < (int)value7);
    }
    return obj;
}
}   // namespace f4m_1422b9890

// @f4 0x1422b9970
namespace f4m_1422b9970 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee5620[];
extern unsigned char DAT_142ee6020[];
void FUN_142166f40(void*, void*);

void* FUN_1422b9970(Object* apArg1, Object2* apArg2)
{
    FUN_142166f40(apArg1, apArg2);
    apArg1->m0 = DAT_142ee6020;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5620;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m70)[0] = value;
    return apArg1;
}
}   // namespace f4m_1422b9970

// @f4 0x1422b99d0
namespace f4m_1422b99d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5a30[];
void FUN_142166e80(void*);

void* FUN_1422b99d0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee5a30;
    return apArg1;
}
}   // namespace f4m_1422b99d0

// @f4 0x1422b9a00
namespace f4m_1422b9a00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5a90[];
void FUN_14205f840(void*);

void* FUN_1422b9a00(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee5a90;
    return apArg1;
}
}   // namespace f4m_1422b9a00

// @f4 0x1422b9a30
namespace f4m_1422b9a30 {
extern uint8_t DAT_142ee59b0[];
extern void FUN_142166ee0(void);

uint64_t * FUN_1422b9a30(uint64_t *argument1)
{
  FUN_142166ee0();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee59b0);
  return argument1;
}
}   // namespace f4m_1422b9a30

// @f4 0x1422b9a60
namespace f4m_1422b9a60 {
extern const void* DAT_142ee5910[];
extern const void* DAT_142ee58e8[];

namespace Scaleform
{
    class MemoryHeap;

namespace GFx
{
namespace AS3
{
    class VM
    {
    public:
        const void* const* vtable;
        bool Initialized;
        bool InDestructor;
        bool LoadingAbcFile;
        void* StringManagerRef;
        void* GC;
        void* UI;
        int InInitializer;
        MemoryHeap* MHeap;

        MemoryHeap* GetMemoryHeap() const { return MHeap; }
    };

    class Traits
    {
    public:
        const void* const* vtable;
        uint8_t unk08[0x78];
        VM* pVM;

        VM& GetVM() const { return *pVM; }
    };

    namespace InstanceTraits
    {
        class Traits : public AS3::Traits
        {
        };
    }

    template <class T>
    class ArrayDH
    {
    public:
        T* Data;
        uint64_t Size;
        uint64_t Policy;
        MemoryHeap* pHeap;

        void Init(MemoryHeap* heap) { Data = 0; Size = 0; Policy = 0; MemoryHeap** slot = &pHeap; *slot = heap; }
    };

    template <class T>
    class VectorBase
    {
    public:
        const void* const* vtable;
        bool Fixed;
        VM& VMRef;
        ArrayDH<T> V;

        VectorBase(VM& vm, MemoryHeap* heap);
    };

    template <>
    inline VectorBase<unsigned long>::VectorBase(VM& vm, MemoryHeap* heap) : Fixed(false), VMRef(vm) { vtable = DAT_142ee58e8; V.Init(heap); }

namespace Instances
{
namespace fl
{
    class Object
    {
    public:
        const void* const* vtable;
        void* unk08;
        void* unk10;
        void* unk18;
        uint32_t RefCount;
        void* pTraits;
        void* unk30;
        void* unk38;

    protected:
        Object(InstanceTraits::Traits& t);
    };
}

namespace fl_vec
{
    // Object part with the instance vtable set right after the base constructor.
    class VectorObject : public fl::Object
    {
    protected:
        VectorObject(InstanceTraits::Traits& t, const void* const* table) : fl::Object(t) { vtable = table; }
    };

    class Vector_uint : public VectorObject
    {
    public:
        VectorBase<unsigned long> V;

    protected:
        Vector_uint(InstanceTraits::Traits& t);
    };

    // Builds an empty uint vector on the VM's heap.
    // src: PC_PDB_2019 0x1422b9a60
    Vector_uint::Vector_uint(InstanceTraits::Traits& t) : VectorObject(t, DAT_142ee5910), V(t.GetVM(), t.GetVM().GetMemoryHeap())
    {
    }
}
}
}
}
}
}   // namespace f4m_1422b9a60

// @f4 0x1422b9bd0
namespace f4m_1422b9bd0 {
struct RefCounted_1422b9bd0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Manager_1422b9bd0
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
    virtual void unk60(void* owner);
};

struct ListOwner_1422b9bd0
{
    RefCounted_1422b9bd0** data;
    uint64_t count;
};

void FUN_1421aca00(RefCounted_1422b9bd0* item);

extern Manager_1422b9bd0* DAT_146577eb0;

void FUN_1422b9bd0(ListOwner_1422b9bd0* owner)
{
    uint64_t remaining = owner->count;
    RefCounted_1422b9bd0** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        RefCounted_1422b9bd0* item = *cursor;
        if (item != 0)
        {
            if (--item->refCount == 0)
                FUN_1421aca00(item);
        }
        --cursor;
        --remaining;
    }
    DAT_146577eb0->unk60(owner->data);
}
}   // namespace f4m_1422b9bd0

// @f4 0x1422b9d50
namespace f4m_1422b9d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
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

extern Object4* DAT_146577eb0;
void FUN_1421aca00(void*);

void FUN_1422b9d50(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            void* value6 = cur->m0;
            if (--cur->m0->m18 == 0)
            {
                FUN_1421aca00(value6);
            }
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1422b9d50

// @f4 0x1422b9ec0
namespace f4m_1422b9ec0 {
struct Manager_1422b9bd0;
struct RefCounted_1422b9bd0;

struct RefCounted_1422b9ec0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Item16_1422b9ec0
{
    RefCounted_1422b9ec0* object;
    uint64_t unk08;
};

struct ItemListOwner_1422b9ec0
{
    Item16_1422b9ec0* data;
    uint64_t count;
};

struct Manager_1422b9ec0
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
    virtual void unk60(void* data);
};
void FUN_1421aca00(RefCounted_1422b9bd0*);

extern Manager_1422b9bd0* DAT_146577eb0;

void FUN_1422b9ec0(ItemListOwner_1422b9ec0* owner)
{
    uint64_t remaining = owner->count;
    Item16_1422b9ec0* cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        RefCounted_1422b9ec0* object = cursor->object;
        if (--object->refCount == 0)
            FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(object));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<Manager_1422b9ec0**>(&DAT_146577eb0))->unk60(owner->data);
}
}   // namespace f4m_1422b9ec0

// @f4 0x1422b9f30
namespace f4m_1422b9f30 {
struct Manager_1422b9bd0;
struct RefCounted_1422b9bd0;

struct RefCounted_1422b9f30
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Manager_1422b9f30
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
    virtual void unk60(void* owner);
};

struct ListOwner_1422b9f30
{
    RefCounted_1422b9f30** data;
    uint64_t count;
};
void FUN_1421aca00(RefCounted_1422b9bd0*);

extern Manager_1422b9bd0* DAT_146577eb0;

void FUN_1422b9f30(ListOwner_1422b9f30* owner)
{
    uint64_t remaining = owner->count;
    RefCounted_1422b9f30** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        RefCounted_1422b9f30* item = *cursor;
        if (item != 0)
        {
            if (--item->refCount == 0)
                FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(item));
        }
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<Manager_1422b9f30**>(&DAT_146577eb0))->unk60(owner->data);
}
}   // namespace f4m_1422b9f30
