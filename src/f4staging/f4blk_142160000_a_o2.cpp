// src/f4staging/f4blk_142160000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14216a0c0
namespace f4m_14216a0c0 {
struct RefCountedItem_14216a0c0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct OwnerObject_14216a0c0
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Holder_14216a0c0
{
    OwnerObject_14216a0c0* owner;
    void* context;
    RefCountedItem_14216a0c0* second;
    RefCountedItem_14216a0c0* first;
};

extern "C" void FUN_1421aca00(RefCountedItem_14216a0c0* item);
extern "C" void FUN_142081480(void* context, void* key);

void FUN_14216a0c0(Holder_14216a0c0* holder)
{
    RefCountedItem_14216a0c0* first = holder->first;
    if (--first->refCount == 0)
        FUN_1421aca00(first);

    if (holder->owner->flagA8 == 0)
        FUN_142081480(holder->context, &holder->second);

    RefCountedItem_14216a0c0* second = holder->second;
    if (--second->refCount == 0)
        FUN_1421aca00(second);
}
}   // namespace f4m_14216a0c0

// @f4 0x14216a110
namespace f4m_14216a110 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_14216a110(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_14216a110

// @f4 0x14216a150
namespace f4m_14216a150 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_14216a150(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_14216a150

// @f4 0x14216a1b0
namespace f4m_14216a1b0 {
struct RefCounted_142161530;

struct RefCounted_14216a1b0 {
    uint8_t unk00[0x18];          
    uint32_t refCount;            
};
void FUN_1421aca00(RefCounted_142161530*);

struct Observed_14216a1b0 {
    uint8_t unk00[0xa8];          
    uint8_t flagA8;               
};

struct Payload_14216a1b0 {
    uint8_t first;                
    uint8_t unk01[0xf];           
};

struct Target_14216a1b0 {
    uint32_t flags;               
    uint8_t unk04[0xc];           
    Payload_14216a1b0 payload;    
};

struct Context_14216a1b0 {
    Observed_14216a1b0* observed; 
    Target_14216a1b0* target;     
    uint8_t byte10;               
    uint8_t unk11[7];             
    RefCounted_14216a1b0* refObj; 
};

void FUN_14216a1b0(Context_14216a1b0* context)
{
    RefCounted_14216a1b0* ref = context->refObj;
    if (--ref->refCount == 0)
        FUN_1421aca00((RefCounted_142161530*)ref);

    if (context->observed->flagA8 == 0)
    {
        Target_14216a1b0* target = context->target;
        uint8_t first = context->byte10;
        target->flags = (target->flags & 0xffffffe1u) | 1u;
        Payload_14216a1b0 payload;
        payload.first = first;
        target->payload = payload;
    }
}
}   // namespace f4m_14216a1b0

// @f4 0x14216a210
namespace f4m_14216a210 {
// src: PC_PDB_2019 0x14216a210 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void FUN_14216a210(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14216a210

// @f4 0x14216a250
namespace f4m_14216a250 {
// src: PC_PDB_2019 0x14216a250 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void FUN_14216a250(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14216a250

// @f4 0x14216a2c0
namespace f4m_14216a2c0 {
// src: PC_PDB_2019 0x14216a2c0
// Scaleform AS3 UnboxArgV2<long, Scaleform::GFx::AS3::Value const&, long>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<long, Scaleform::GFx::AS3::Value const&, long>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_14216a2c0

// @f4 0x14216a300
namespace f4m_14216a300 {
// src: PC_PDB_2019 0x14216a300
// Scaleform AS3 UnboxArgV2<double, double, double>'s destructor: unless the VM is handling an exception, stores the returned double into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<double, double, double>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_14216a300

// @f4 0x14216a380
namespace f4m_14216a380 {
// src: PC_PDB_2019 0x14216a380
// Scaleform AS3 UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>'s destructor: unless the VM is handling an exception, stores the returned bool into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_14216a380

// @f4 0x14216a3d0
namespace f4m_14216a3d0 {
// src: PC_PDB_2019 0x14216a3d0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) ArgumentError : public Traits
					{
					public:
						~ArgumentError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a3d0
Scaleform::GFx::AS3::ClassTraits::fl::ArgumentError::~ArgumentError()
{
}
}   // namespace f4m_14216a3d0

// @f4 0x14216a430
namespace f4m_14216a430 {
// src: PC_PDB_2019 0x14216a430
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Array : public Traits
					{
					public:
						~Array();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a430
Scaleform::GFx::AS3::ClassTraits::fl::Array::~Array()
{
}
}   // namespace f4m_14216a430

// @f4 0x14216a4b0
namespace f4m_14216a4b0 {
struct Owner_14216b560;
struct SubPart_14216b610;

struct Object_14216a4b0 {
    uint8_t unk00[0x58];  
    int32_t flags;        
    uint8_t unk5c[0x1c];  
    uint8_t unk78;        
    uint8_t unk79[0x1f];  
    uint8_t unk98;        
};
void FUN_1421691a0(SubPart_14216b610*);
void FUN_142067be0(SubPart_14216b610*);
void FUN_1420c6b30(uint32_t*);
void FUN_1420c6890(uint32_t*);
void FUN_14206c290(Owner_14216b560*);

void FUN_14216a4b0(Object_14216a4b0* object)
{
    FUN_1421691a0((SubPart_14216b610*)&object->unk98);
    FUN_142067be0((SubPart_14216b610*)&object->unk78);

    int32_t flags = object->flags;
    if ((flags & 0x1f) > 9)
    {
        uint8_t highBit = static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 9);
        if (highBit & 1)
            FUN_1420c6b30((uint32_t*)&object->flags);
        else
            FUN_1420c6890((uint32_t*)&object->flags);
    }
    return FUN_14206c290((Owner_14216b560*)object);
}
}   // namespace f4m_14216a4b0

// @f4 0x14216a530
namespace f4m_14216a530 {
extern char DAT_142ec27f8;
extern char DAT_142ec1e78;

void FUN_1420c6790(void* object);

struct RefCounted_14216a530 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Object_14216a530 {
    void* vtable;
    char unk08[8];
    void* ref;
};

void FUN_14216a530(Object_14216a530* self)
{
    self->vtable = &DAT_142ec27f8;

    void* ref = self->ref;
    if (ref != 0)
    {
        if (((uintptr_t)ref & 1) != 0)
        {
            self->ref = (void*)((uintptr_t)ref - 1);
        }
        else
        {
            RefCounted_14216a530* obj = (RefCounted_14216a530*)ref;
            uint32_t flags = obj->flags;
            if ((flags & 0x3fffff) != 0)
            {
                obj->flags = flags - 1;
                FUN_1420c6790(obj);
            }
        }
    }

    self->vtable = &DAT_142ec1e78;
}
}   // namespace f4m_14216a530

// @f4 0x14216a590
namespace f4m_14216a590 {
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
class __declspec(novtable) Boolean : public fl::Object
{
public:
    virtual ~Boolean();
};

// src: PC_PDB_2019 0x14216a590
Boolean::~Boolean()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace f4m_14216a590

// @f4 0x14216a630
namespace f4m_14216a630 {
// src: PC_PDB_2019 0x14216a630
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Catch : public Traits
					{
					public:
						~Catch();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a630
Scaleform::GFx::AS3::ClassTraits::fl::Catch::~Catch()
{
}
}   // namespace f4m_14216a630

// @f4 0x14216a6c0
namespace f4m_14216a6c0 {
struct Owner_14216b560;

extern void* DAT_142ebed30;
void FUN_14206c290(Owner_14216b560*);
void FUN_1420c6790(void* object);

struct RefCounted_14216a6c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;      
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Object_14216a6c0
{
    void* vtable;                   
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;                 
};

void FUN_14216a6c0(Object_14216a6c0* object)
{
    object->vtable = &DAT_142ebed30;

    uint64_t handle = object->unk40;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk40 = handle - 1;
            FUN_14206c290((Owner_14216b560*)object);
            return;
        }

        RefCounted_14216a6c0* ref = (RefCounted_14216a6c0*)handle;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0)
        {
            ref->refCount = count - 1;
            FUN_1420c6790(ref);
        }
    }

    FUN_14206c290((Owner_14216b560*)object);
}
}   // namespace f4m_14216a6c0

// @f4 0x14216a730
namespace f4m_14216a730 {
extern char DAT_142ec2808;
extern char DAT_142ec1e78;

void FUN_1420c6790(void* object);

struct RefCounted_14216a730 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Object_14216a730 {
    void* vtable;
    char unk08[8];
    void* ref;
};

void FUN_14216a730(Object_14216a730* self)
{
    self->vtable = &DAT_142ec2808;

    void* ref = self->ref;
    if (ref != 0)
    {
        if (((uintptr_t)ref & 1) != 0)
        {
            self->ref = (void*)((uintptr_t)ref - 1);
        }
        else
        {
            RefCounted_14216a730* obj = (RefCounted_14216a730*)ref;
            uint32_t flags = obj->flags;
            if ((flags & 0x3fffff) != 0)
            {
                obj->flags = flags - 1;
                FUN_1420c6790(obj);
            }
        }
    }

    self->vtable = &DAT_142ec1e78;
}
}   // namespace f4m_14216a730

// @f4 0x14216a820
namespace f4m_14216a820 {
// src: PC_PDB_2019 0x14216a820
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Date : public Traits
					{
					public:
						~Date();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a820
Scaleform::GFx::AS3::ClassTraits::fl::Date::~Date()
{
}
}   // namespace f4m_14216a820

// @f4 0x14216a8b0
namespace f4m_14216a8b0 {
// src: PC_PDB_2019 0x14216a8b0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) DefinitionError : public Traits
					{
					public:
						~DefinitionError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a8b0
Scaleform::GFx::AS3::ClassTraits::fl::DefinitionError::~DefinitionError()
{
}
}   // namespace f4m_14216a8b0

// @f4 0x14216a910
namespace f4m_14216a910 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_14216a910(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14216a910

// @f4 0x14216a940
namespace f4m_14216a940 {
// src: PC_PDB_2019 0x14216a940
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Domain : public Traits
					{
					public:
						~Domain();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a940
Scaleform::GFx::AS3::ClassTraits::fl::Domain::~Domain()
{
}
}   // namespace f4m_14216a940

// @f4 0x14216a9c0
namespace f4m_14216a9c0 {
struct Manager_14216b560;
struct Owner_14216b560;

struct Allocator_14216a9c0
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

extern Manager_14216b560* DAT_146577eb0;

struct RefBlock_14216a9c0
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedBlock_14216a9c0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Object_14216a9c0
{
    uint8_t unk00[0x40];
    uint64_t handle;
    uint64_t shared;
    void* unk50;
};
void FUN_14206c290(Owner_14216b560*);
void FUN_1420c6790(void*);

void FUN_14216a9c0(Object_14216a9c0* object)
{
    (*reinterpret_cast<Allocator_14216a9c0**>(&DAT_146577eb0))->unk60(object->unk50);

    RefBlock_14216a9c0* refBlock = (RefBlock_14216a9c0*)(object->shared & ~(uint64_t)3);
    if (_InterlockedDecrement(&refBlock->refCount) == 0)
        (*reinterpret_cast<Allocator_14216a9c0**>(&DAT_146577eb0))->unk60(refBlock);

    uint64_t handle = object->handle;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->handle = handle - 1;
            FUN_14206c290(reinterpret_cast<Owner_14216b560*>(object));
            return;
        }

        SharedBlock_14216a9c0* block = (SharedBlock_14216a9c0*)handle;
        uint32_t flags = block->flags;
        if ((flags & 0x3fffff) != 0)
        {
            block->flags = flags - 1;
            FUN_1420c6790(block);
        }
    }

    FUN_14206c290(reinterpret_cast<Owner_14216b560*>(object));
}
}   // namespace f4m_14216a9c0

// @f4 0x14216aa60
namespace f4m_14216aa60 {
// src: PC_PDB_2019 0x14216aa60
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Error : public Traits
					{
					public:
						~Error();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216aa60
Scaleform::GFx::AS3::ClassTraits::fl::Error::~Error()
{
}
}   // namespace f4m_14216aa60

// @f4 0x14216aae0
namespace f4m_14216aae0 {
// addr: 0x14216aae0
// src: FUN

struct ASStringNode_14216aae0
{
    char pad00[0x18];
    uint32_t refCount;
};

void FUN_1421aca00(ASStringNode_14216aae0* node);

struct Holder_14216aae0
{
    char pad00[0x40];
    ASStringNode_14216aae0* second;
    ASStringNode_14216aae0* first;
};

void FUN_14206c290(Holder_14216aae0* holder);

void FUN_14216aae0(Holder_14216aae0* holder)
{
    auto v1 = holder->first;
    if (--v1->refCount == 0)
    {
        FUN_1421aca00(v1);
    }
    auto v2 = holder->second;
    if (--v2->refCount == 0)
    {
        FUN_1421aca00(v2);
    }
    FUN_14206c290(holder);
}
}   // namespace f4m_14216aae0

// @f4 0x14216ab20
namespace f4m_14216ab20 {
// src: PC_PDB_2019 0x14216ab20
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) EvalError : public Traits
					{
					public:
						~EvalError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216ab20
Scaleform::GFx::AS3::ClassTraits::fl::EvalError::~EvalError()
{
}
}   // namespace f4m_14216ab20

// @f4 0x14216ab80
namespace f4m_14216ab80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{

struct Function;
struct Object2_14216ab80;
struct Object3_14216ab80;
struct Object4_14216ab80;
struct Object5_14216ab80;
struct Object6_14216ab80;

struct Function
{
    ~Function();
    uint8_t pad0[0xc8];
    Object6_14216ab80* mc8; // +0xc8
    Object5_14216ab80* md0; // +0xd0
    Object4_14216ab80* md8; // +0xd8
    Object3_14216ab80* me0; // +0xe0
    Object2_14216ab80* me8; // +0xe8
};

struct Object2_14216ab80
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3_14216ab80
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4_14216ab80
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5_14216ab80
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6_14216ab80
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_14206e3c0(void*);
void* FUN_1420c6790(void*);

// src: PC_PDB_2019 0x14216ab80
Function::~Function()
{
    if (this->me8 != 0)
    {
        if ((((unsigned __int64)this->me8) & 1) != 0)
        {
            this->me8 = (Object2_14216ab80*)((uint8_t*)this->me8 - 1);
        }
        else
        {
            if ((this->me8->m20 & 0x3fffff) != 0)
            {
                void* value2 = this->me8;
                this->me8->m20 = this->me8->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    if (this->me0 != 0)
    {
        if ((((unsigned __int64)this->me0) & 1) != 0)
        {
            this->me0 = (Object3_14216ab80*)((uint8_t*)this->me0 - 1);
        }
        else
        {
            if ((this->me0->m20 & 0x3fffff) != 0)
            {
                void* value5 = this->me0;
                this->me0->m20 = this->me0->m20 - 1;
                FUN_1420c6790(value5);
            }
        }
    }
    if (this->md8 != 0)
    {
        if ((((unsigned __int64)this->md8) & 1) != 0)
        {
            this->md8 = (Object4_14216ab80*)((uint8_t*)this->md8 - 1);
        }
        else
        {
            if ((this->md8->m20 & 0x3fffff) != 0)
            {
                void* value8 = this->md8;
                this->md8->m20 = this->md8->m20 - 1;
                FUN_1420c6790(value8);
            }
        }
    }
    if (this->md0 != 0)
    {
        if ((((unsigned __int64)this->md0) & 1) != 0)
        {
            this->md0 = (Object5_14216ab80*)((uint8_t*)this->md0 - 1);
        }
        else
        {
            if ((this->md0->m20 & 0x3fffff) != 0)
            {
                void* value11 = this->md0;
                this->md0->m20 = this->md0->m20 - 1;
                FUN_1420c6790(value11);
            }
        }
    }
    if (this->mc8 != 0)
    {
        if ((((unsigned __int64)this->mc8) & 1) != 0)
        {
            this->mc8 = (Object6_14216ab80*)((uint8_t*)this->mc8 - 1);
            FUN_14206e3c0(this);
            return;
        }
        if ((this->mc8->m20 & 0x3fffff) != 0)
        {
            void* value13 = this->mc8;
            this->mc8->m20 = this->mc8->m20 - 1;
            FUN_1420c6790(value13);
        }
    }
    FUN_14206e3c0(this);
}
}
}
}
}
}   // namespace f4m_14216ab80

// @f4 0x14216acb0
namespace f4m_14216acb0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Function;
struct Object2;
struct Object3;

struct Function
{
    ~Function();
    uint8_t pad0[0xf8];
    Object3* mf8; // +0xf8
    Object2* m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_14206ba40(void*);
void* FUN_1420c6790(void*);

// src: PC_PDB_2019 0x14216acb0
Function::~Function()
{
    if (this->m100 != 0)
    {
        if ((((unsigned __int64)this->m100) & 1) != 0)
        {
            this->m100 = (Object2*)((uint8_t*)this->m100 - 1);
        }
        else
        {
            if ((this->m100->m20 & 0x3fffff) != 0)
            {
                void* value2 = this->m100;
                this->m100->m20 = this->m100->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    if (this->mf8 != 0)
    {
        if ((((unsigned __int64)this->mf8) & 1) != 0)
        {
            this->mf8 = (Object3*)((uint8_t*)this->mf8 - 1);
            FUN_14206ba40(this);
            return;
        }
        if ((this->mf8->m20 & 0x3fffff) != 0)
        {
            void* value4 = this->mf8;
            this->mf8->m20 = this->mf8->m20 - 1;
            FUN_1420c6790(value4);
        }
    }
    FUN_14206ba40(this);
}
}   // namespace f4m_14216acb0

// @f4 0x14216ad40
namespace f4m_14216ad40 {
// Scaleform::GFx::AS3::Instances::Function::~Function
// src: PC_PDB_2019 0x14216ad40

struct FunctionPrototype {
    void* pObject;  // 0x00
};

struct ArrayDH_Value {
    void* Data;     // 0x00
};

struct GASRefCountBase {
    void* vftable;            // 0x00
    unsigned char pad0[0x18]; // 0x08
    unsigned int RefCount;    // 0x20
};

struct Function {
    void* vftable;                  // 0x00
    unsigned char pad0[0x38];       // 0x08
    FunctionPrototype Prototype;    // 0x40
    ArrayDH_Value StoredScopeStack; // 0x48
};

extern "C" const unsigned char DAT_142ebeeb0[];
extern "C" const unsigned char DAT_142ebed30[];

extern "C" {
extern void FUN_142067be0(ArrayDH_Value* pArrayData);
extern void FUN_14206c290(Function* pInstance);
extern void FUN_1420c6790(GASRefCountBase* pObject);
}

void __fastcall FUN_14216ad40(Function* self) {
    void** pVftable = &self->vftable;
    *pVftable = (void*)DAT_142ebeeb0;
    FUN_142067be0(&self->StoredScopeStack);
    *pVftable = (void*)DAT_142ebed30;
    void* pObject = self->Prototype.pObject;
    if (pObject != nullptr) {
        if ((reinterpret_cast<unsigned __int64>(pObject) & 1) != 0) {
            self->Prototype.pObject = (char*)pObject - 1;
        } else {
            unsigned int refCount = ((GASRefCountBase*)pObject)->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                ((GASRefCountBase*)pObject)->RefCount = refCount - 1;
                FUN_1420c6790((GASRefCountBase*)pObject);
            }
        }
    }
    FUN_14206c290(self);
}
}   // namespace f4m_14216ad40

// @f4 0x14216adb0
namespace f4m_14216adb0 {
extern uint8_t DAT_142ebed30[];
extern void FUN_142067be0(uint64_t);
extern void FUN_14206c290(uint64_t);
extern void FUN_1420c6790(void);

void FUN_14216adb0(uint64_t *argument1)
{
  uint64_t value1;

  FUN_142067be0((uint64_t)(argument1 + 10));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebed30);
  value1 = argument1[8];
  if (value1 != 0) {
    if ((value1 & 1) != 0) {
      argument1[8] = value1 - 1;
      FUN_14206c290((uint64_t)(argument1));
      return;
    }
    if ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) != 0) {
      *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
      FUN_1420c6790();
    }
  }
  FUN_14206c290((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14216adb0

// @f4 0x14216ae10
namespace f4m_14216ae10 {
struct Owner_14216b560;

extern void* DAT_142ebed30;
void FUN_14206c290(Owner_14216b560*);
void FUN_1420c6790(void* object);

struct RefCounted_14216ae10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;      
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Object_14216ae10
{
    void* vtable;                   
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;                 
};

void FUN_14216ae10(Object_14216ae10* object)
{
    object->vtable = &DAT_142ebed30;

    uint64_t handle = object->unk40;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk40 = handle - 1;
            FUN_14206c290((Owner_14216b560*)object);
            return;
        }

        RefCounted_14216ae10* ref = (RefCounted_14216ae10*)handle;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0)
        {
            ref->refCount = count - 1;
            FUN_1420c6790(ref);
        }
    }

    FUN_14206c290((Owner_14216b560*)object);
}
}   // namespace f4m_14216ae10

// @f4 0x14216ae90
namespace f4m_14216ae90 {
// src: PC_PDB_2019 0x14216ae90

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

class Value;
void FUN_1420c6890(Value* value) throw();  // Value::ReleaseInternal

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                FUN_1420c6b30();
            else
                FUN_1420c6890(this);
        }
    }

    void FUN_1420c6b30() throw();  // ReleaseWeakRef

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    void* proxy;    // 08
    void* value;    // 10
    void* value2;   // 18
};

void FUN_142067c50(void* values) throw();   // ArrayDataBase<Value>::~ArrayDataBase
void FUN_142168b10(void* traits) throw();   // ArrayDataBase<SPtr<ClassTraits::Traits>>::~ArrayDataBase

// src: Scaleform SDK (ArrayLH: data, size, capacity)
template <class T, int SID>
struct ArrayLH
{
    T* Data;
    size_t Size;
    size_t Policy;
};

class ValueArray : public ArrayLH<Value, 2>
{
public:
    ~ValueArray() throw() { FUN_142067c50(this); }
};

class TraitsArray : public ArrayLH<void*, 2>
{
public:
    ~TraitsArray() throw() { FUN_142168b10(this); }
};

// src: Scaleform SDK (HashSetBase table: entry count, size mask, then the entries)
struct ClassInfo;
struct ConstStringHashEntry
{
    size_t NextInChain;          // 00 (-2 marks an empty slot)
    size_t HashValue;            // 08
    const char* Key;             // 10
    const ClassInfo* Value;      // 18
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
    void Clear() { NextInChain = (size_t)-2; }
};

struct ConstStringHashTable
{
    size_t EntryCount;
    size_t SizeMask;
    ConstStringHashEntry Entries[1];
};

// src: PC_PDB_2019 (Instances::fl::ConstStringHash<ClassInfo const*>)
class ConstStringHash
{
public:
    ~ConstStringHash() throw()
    {
        if (pTable)
        {
            size_t sizeMask = pTable->SizeMask;
            for (size_t i = 0; i <= sizeMask; ++i)
            {
                ConstStringHashEntry* e = &pTable->Entries[i];
                if (!e->IsEmpty())
                    e->Clear();
            }
            if (pTable)
                DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }

    ConstStringHashTable* pTable;
};

namespace Instances { namespace fl {

// src: PC_PDB_2019 (Instances::fl::Object, base of GlobalObject)
class __declspec(novtable) Object
{
public:
    virtual ~Object() {}
    void SetVTable(const void* vtable) { *reinterpret_cast<const void**>(this) = vtable; }
    char objectData[0x38];
};

extern const void* DAT_142ec2ce0;   // GlobalObject vftable
extern const void* DAT_142ec2e40;   // GlobalObjectCPP vftable
void FUN_14206c290(Object* object) throw();   // Instances::fl::Object::~Object

class __declspec(novtable) GlobalObject : public Object
{
public:
    virtual ~GlobalObject()
    {
        SetVTable(&DAT_142ec2ce0);
        FUN_14206c290(this);
    }
};

class __declspec(novtable) GlobalObjectCPP : public GlobalObject
{
public:
    virtual ~GlobalObjectCPP();

    ConstStringHash CIRegistrationHash;    // 40
    double PositiveInfinity;               // 48
    double NegativeInfinity;               // 50
    double NaN;                            // 58
    Value undefinedValue;                      // 60
    unsigned long flagConstants[12];       // 80
    ValueArray Values;                     // B0
    TraitsArray CTraits;                   // C8
};

// src: PC_PDB_2019 0x14216ae90
GlobalObjectCPP::~GlobalObjectCPP()
{
    SetVTable(&DAT_142ec2e40);
}

}}}}}
}   // namespace f4m_14216ae90

// @f4 0x14216af60
namespace f4m_14216af60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xf0];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_14206ba40(void*);
void FUN_1420c6790(void*);

void FUN_14216af60(Object* apArg1)
{
    if (apArg1->mf0 != 0)
    {
        if ((((unsigned __int64)apArg1->mf0) & 1) != 0)
        {
            apArg1->mf0 = (Object2*)((uint8_t*)apArg1->mf0 - 1);
            FUN_14206ba40(apArg1);
            return;
        }
        if ((apArg1->mf0->m20 & 0x3fffff) != 0)
        {
            void* value = apArg1->mf0;
            apArg1->mf0->m20 = apArg1->mf0->m20 - 1;
            FUN_1420c6790(value);
        }
    }
    FUN_14206ba40(apArg1);
}
}   // namespace f4m_14216af60

// @f4 0x14216aff0
namespace f4m_14216aff0 {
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
class __declspec(novtable) Math : public fl::Object
{
public:
    virtual ~Math();
};

// src: PC_PDB_2019 0x14216aff0
Math::~Math()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace f4m_14216aff0
