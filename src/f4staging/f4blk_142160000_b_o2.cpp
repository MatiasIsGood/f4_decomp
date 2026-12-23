// src/f4staging/f4blk_142160000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14216b0e0
namespace f4m_14216b0e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xe8];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern unsigned char DAT_142ebf540[];
void FUN_14206ba40(void*);
void FUN_14210ec90(void*);

void FUN_14216b0e0(Object* apArg1)
{
    apArg1->m0 = DAT_142ebf540;
    apArg1->mf0->m18 = 0;
    if (apArg1->mf0 != 0)
    {
        FUN_14210ec90(apArg1->mf0);
    }
    FUN_14206ba40(apArg1);
}
}   // namespace f4m_14216b0e0

// @f4 0x14216b120
namespace f4m_14216b120 {
struct Object_16b120;
struct Object2_16b120;
struct Object3_16b120;

struct Object_16b120
{
    void* m0;
    uint8_t pad8[0x30];
    Object3_16b120* m38;
    Object2_16b120* m40;
    int m48;
};

struct Object2_16b120
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3_16b120
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" unsigned char DAT_142ebf518[];
extern "C" void FUN_14206bfe0(void*);
extern "C" void FUN_1420c6890(void*, unsigned int);
extern "C" void FUN_1420c6b30(void*, unsigned int);
extern "C" void FUN_14210ec90(void*);
extern "C" void FUN_1421610c0(void*, void*);
extern "C" void FUN_1421aca00(void*);

// src: PC_PDB_2019 0x14216b120
void FUN_14216b120(Object_16b120* apArg1)
{
    apArg1->m0 = DAT_142ebf518;
    {
        void* tmp;
        if (apArg1->m40 != 0)
        {
            void* value = &apArg1->m40->m10;
            tmp = apArg1;
            FUN_1421610c0(value, &tmp);
        }
    }
    int flags = apArg1->m48;
    if ((flags & 0x1f) > 9)
    {
        if ((((unsigned int)flags >> 9) & 1) != 0)
        {
            FUN_1420c6b30(&apArg1->m48, (unsigned int)flags >> 9);
        }
        else
        {
            FUN_1420c6890(&apArg1->m48, (unsigned int)flags >> 9);
        }
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    void* value7 = apArg1->m38;
    if (--apArg1->m38->m18 == 0)
    {
        FUN_1421aca00(value7);
    }
    FUN_14206bfe0(apArg1);
}
}   // namespace f4m_14216b120

// @f4 0x14216b1b0
namespace f4m_14216b1b0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    uint8_t* unknown000;
    uint64_t unknown008;
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;
extern uint8_t DAT_142ebffe8[];

void FUN_14210ead0(Object* object);

void FUN_14216b1b0(Object* object)
{
    object->unknown000 = DAT_142ebffe8;
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
    FUN_14210ead0(object);
}
}   // namespace f4m_14216b1b0

// @f4 0x14216b240
namespace f4m_14216b240 {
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
class __declspec(novtable) Number : public Object
{
public:
    virtual ~Number();
};

// src: PC_PDB_2019 0x14216b240
Number::~Number()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace f4m_14216b240

// @f4 0x14216b2c0
namespace f4m_14216b2c0 {
// src: PC_PDB_2019 0x14216b2c0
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
					class __declspec(novtable) Object : public Traits
					{
					public:
						~Object();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b2c0
Scaleform::GFx::AS3::ClassTraits::fl::Object::~Object()
{
}
}   // namespace f4m_14216b2c0

// @f4 0x14216b350
namespace f4m_14216b350 {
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
class __declspec(novtable) QName : public fl::Object
{
public:
    virtual ~QName();
};

// src: PC_PDB_2019 0x14216b350
QName::~QName()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace f4m_14216b350

// @f4 0x14216b3d0
namespace f4m_14216b3d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_14206c290(void*);
void FUN_1420c6790(void*);
void FUN_1421aca00(void*);

void FUN_14216b3d0(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object2*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    void* value4 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        FUN_1421aca00(value4);
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_14216b3d0

// @f4 0x14216b420
namespace f4m_14216b420 {
// src: PC_PDB_2019 0x14216b420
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
					class __declspec(novtable) RangeError : public Traits
					{
					public:
						~RangeError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b420
Scaleform::GFx::AS3::ClassTraits::fl::RangeError::~RangeError()
{
}
}   // namespace f4m_14216b420

// @f4 0x14216b480
namespace f4m_14216b480 {
// src: PC_PDB_2019 0x14216b480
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
					class __declspec(novtable) ReferenceError : public Traits
					{
					public:
						~ReferenceError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b480
Scaleform::GFx::AS3::ClassTraits::fl::ReferenceError::~ReferenceError()
{
}
}   // namespace f4m_14216b480

// @f4 0x14216b560
namespace f4m_14216b560 {
struct Handler_14216b560 {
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
    virtual void unk60();
};

struct Owner_14216b560 {
    void* vtable;                        
    uint8_t unk08[0x38];                 
    Handler_14216b560* handler;          
    uint8_t unk48[0x08];                 
    uint64_t refObject;                  
};

struct RefCounted_14216b560 {
    uint64_t unk00;                      
    long refCount;                       
};

struct Manager_14216b560 {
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
    virtual void unk60();
};

extern void* DAT_142ec0860;
extern void (*DAT_1438a0488)(Handler_14216b560* handler);
extern Manager_14216b560* DAT_146577eb0;

void FUN_14206c290(Owner_14216b560* owner);

void FUN_14216b560(Owner_14216b560* owner)
{
    owner->vtable = &DAT_142ec0860;
    DAT_1438a0488(owner->handler);
    owner->handler = 0;

    RefCounted_14216b560* ref = (RefCounted_14216b560*)(owner->refObject & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        Manager_14216b560* manager = DAT_146577eb0;
        manager->unk60();
    }

    FUN_14206c290(owner);
}
}   // namespace f4m_14216b560

// @f4 0x14216b5b0
namespace f4m_14216b5b0 {
// src: PC_PDB_2019 0x14216b5b0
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
					class __declspec(novtable) SecurityError : public Traits
					{
					public:
						~SecurityError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b5b0
Scaleform::GFx::AS3::ClassTraits::fl::SecurityError::~SecurityError()
{
}
}   // namespace f4m_14216b5b0

// @f4 0x14216b610
namespace f4m_14216b610 {
struct SubPart_14216b610
{
    uint64_t unk00;                 
};

struct State_14216b610
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t flags;                 
    uint32_t unk1C;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    SubPart_14216b610 part38;       
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    SubPart_14216b610 part58;       
};

void FUN_1421691a0(SubPart_14216b610* part);
void FUN_142067be0(SubPart_14216b610* part);
void FUN_1420c6b30(uint32_t* flags);
void FUN_1420c6890(uint32_t* flags);

void FUN_14216b610(State_14216b610* object)
{
    FUN_1421691a0(&object->part58);
    FUN_142067be0(&object->part38);
    uint32_t flags = object->flags;
    if ((int)(flags & 0x1f) <= 9)
        return;
    if ((uint8_t)(flags >> 9) & 1)
        return FUN_1420c6b30(&object->flags);
    return FUN_1420c6890(&object->flags);
}
}   // namespace f4m_14216b610

// @f4 0x14216b660
namespace f4m_14216b660 {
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
class __declspec(novtable) String : public fl::Object
{
public:
    virtual ~String();
};

// src: PC_PDB_2019 0x14216b660
String::~String()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace f4m_14216b660

// @f4 0x14216b6e0
namespace f4m_14216b6e0 {
// src: PC_PDB_2019 0x14216b6e0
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
					class __declspec(novtable) SyntaxError : public Traits
					{
					public:
						~SyntaxError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b6e0
Scaleform::GFx::AS3::ClassTraits::fl::SyntaxError::~SyntaxError()
{
}
}   // namespace f4m_14216b6e0

// @f4 0x14216b740
namespace f4m_14216b740 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_14216b740(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14216b740

// @f4 0x14216b790
namespace f4m_14216b790 {
struct Owner_14216b560;

extern void* DAT_142ebed30;
void FUN_14206c290(Owner_14216b560*);
void FUN_1420c6790(void* object);

struct RefCounted_14216b790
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

struct Object_14216b790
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

void FUN_14216b790(Object_14216b790* object)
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

        RefCounted_14216b790* ref = (RefCounted_14216b790*)handle;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0)
        {
            ref->refCount = count - 1;
            FUN_1420c6790(ref);
        }
    }

    FUN_14206c290((Owner_14216b560*)object);
}
}   // namespace f4m_14216b790

// @f4 0x14216b7f0
namespace f4m_14216b7f0 {
// src: PC_PDB_2019 0x14216b7f0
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
					class __declspec(novtable) TypeError : public Traits
					{
					public:
						~TypeError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b7f0
Scaleform::GFx::AS3::ClassTraits::fl::TypeError::~TypeError()
{
}
}   // namespace f4m_14216b7f0

// @f4 0x14216b850
namespace f4m_14216b850 {
// src: PC_PDB_2019 0x14216b850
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
					class __declspec(novtable) URIError : public Traits
					{
					public:
						~URIError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b850
Scaleform::GFx::AS3::ClassTraits::fl::URIError::~URIError()
{
}
}   // namespace f4m_14216b850

// @f4 0x14216b8b0
namespace f4m_14216b8b0 {
// src: PC_PDB_2019 0x14216b8b0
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
					class __declspec(novtable) UninitializedError : public Traits
					{
					public:
						~UninitializedError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216b8b0
Scaleform::GFx::AS3::ClassTraits::fl::UninitializedError::~UninitializedError()
{
}
}   // namespace f4m_14216b8b0

// @f4 0x14216b910
namespace f4m_14216b910 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    Object3* mc8; // +0xc8
    Object2* md0; // +0xd0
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

extern unsigned char DAT_142ec3070[];
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*);

void FUN_14216b910(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3070;
    if (apArg1->md0 != 0)
    {
        if ((((unsigned __int64)apArg1->md0) & 1) != 0)
        {
            apArg1->md0 = (Object2*)((uint8_t*)apArg1->md0 - 1);
        }
        else
        {
            if ((apArg1->md0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->md0;
                apArg1->md0->m20 = apArg1->md0->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object3*)((uint8_t*)apArg1->mc8 - 1);
            FUN_14206e3c0(apArg1);
            return;
        }
        if ((apArg1->mc8->m20 & 0x3fffff) != 0)
        {
            void* value4 = apArg1->mc8;
            apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
            FUN_1420c6790(value4);
        }
    }
    FUN_14206e3c0(apArg1);
}
}   // namespace f4m_14216b910

// @f4 0x14216b9b0
namespace f4m_14216b9b0 {
struct Handle_14216b9b0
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

struct Object_14216b9b0
{
    uint8_t unk000[0xd8];
    uintptr_t handle;            
};

void FUN_14206cfd0(Object_14216b9b0* object);
void FUN_1420c6790(void*);

void FUN_14216b9b0(Object_14216b9b0* object)
{
    uintptr_t handle = object->handle;
    if (handle != 0)
    {
        if (handle & 1)
        {
            object->handle = handle - 1;
            FUN_14206cfd0(object);
            return;
        }

        Handle_14216b9b0* ptr = (Handle_14216b9b0*)handle;
        uint32_t flags = ptr->flags;
        if ((flags & 0x3fffff) != 0)
        {
            ptr->flags = flags - 1;
            FUN_1420c6790((void*)ptr);
        }
    }
    FUN_14206cfd0(object);
}
}   // namespace f4m_14216b9b0

// @f4 0x14216ba50
namespace f4m_14216ba50 {
// src: PC_PDB_2019 0x14216ba50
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
					class __declspec(novtable) VerifyError : public Traits
					{
					public:
						~VerifyError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216ba50
Scaleform::GFx::AS3::ClassTraits::fl::VerifyError::~VerifyError()
{
}
}   // namespace f4m_14216ba50

// @f4 0x14216bab0
namespace f4m_14216bab0 {
// src: PC_PDB_2019 0x14216bab0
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
					class __declspec(novtable) XML : public Traits
					{
					public:
						~XML();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bab0
Scaleform::GFx::AS3::ClassTraits::fl::XML::~XML()
{
}
}   // namespace f4m_14216bab0

// @f4 0x14216bb30
namespace f4m_14216bb30 {
// src: PC_PDB_2019 0x14216bb30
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
		}
	}
}

namespace Scaleform
{
	namespace GFx
	{
		class ASStringNode
		{
		public:
			char m_pad[0x18];
			int m_uiRefCount;

			void ReleaseNode() throw();
		};
	}
}

void FUN_14206c290(void* apObject);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					extern char DAT_142ec1950;

					class __declspec(novtable) XML
					{
					public:
						~XML();

						void* m_pad0[8];
						GFx::ASStringNode* m_pNode;
						RefCountBaseGC<328>* m_pObject;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bb30
Scaleform::GFx::AS3::Instances::fl::XML::~XML()
{
	*(const void**)this = &Scaleform::GFx::AS3::Instances::fl::DAT_142ec1950;

	if (m_pObject != 0)
	{
		if (reinterpret_cast<uintptr_t>(m_pObject) & 1)
			m_pObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC<328>*>(
				reinterpret_cast<uintptr_t>(m_pObject) - 1);
		else
			m_pObject->Release();
	}

	Scaleform::GFx::ASStringNode* pNode = m_pNode;
	if (--pNode->m_uiRefCount == 0)
		pNode->ReleaseNode();

	FUN_14206c290(this);
}
}   // namespace f4m_14216bb30

// @f4 0x14216bb90
namespace f4m_14216bb90 {
struct Owner_14216b560;
struct RefCounted_142161530;

extern uint8_t DAT_142ec1cc0;
extern uint8_t DAT_142ec1950;
void FUN_1421aca00(RefCounted_142161530*);
void FUN_1420c6790(void* ref);
void FUN_14206c290(Owner_14216b560*);

struct RefCounted_14216bb90 {
    uint8_t unk00[0x18];
    int refCount;   
};

struct Object2_14216bb90 {
    uint8_t unk00[0x20];
    int refCount;   
};

struct Object_14216bb90 {
    void* vtable;           
    uint8_t unk08[0x38];
    void* field40;          
    void* field48;          
    void* field50;          
    void* field58;          
};

static void ReleaseSmart_14216bb90(void** slot)
{
    void* p = *slot;
    if (p == 0)
        return;
    if (((uintptr_t)p) & 1) {
        *slot = (void*)((uintptr_t)p - 1);
        return;
    }
    Object2_14216bb90* sp = (Object2_14216bb90*)p;
    if ((sp->refCount & 0x3FFFFF) == 0)
        return;
    --sp->refCount;
    FUN_1420c6790(sp);
}

static void ReleaseRef_14216bb90(void* p)
{
    RefCounted_14216bb90* ref = (RefCounted_14216bb90*)p;
    if (--ref->refCount == 0)
        FUN_1421aca00((RefCounted_142161530*)ref);
}

void FUN_14216bb90(Object_14216bb90* object)
{
    object->vtable = &DAT_142ec1cc0;
    ReleaseRef_14216bb90(object->field58);
    ReleaseSmart_14216bb90(&object->field50);
    object->vtable = &DAT_142ec1950;
    ReleaseSmart_14216bb90(&object->field48);
    ReleaseRef_14216bb90(object->field40);
    FUN_14206c290((Owner_14216b560*)object);
}
}   // namespace f4m_14216bb90

// @f4 0x14216bc30
namespace f4m_14216bc30 {
// src: PC_PDB_2019 0x14216bc30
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
		}
	}
}

namespace Scaleform
{
	namespace GFx
	{
		class ASStringNode
		{
		public:
			char m_pad[0x18];
			int m_uiRefCount;

			void ReleaseNode() throw();
		};
	}
}

void FUN_14206c290(void* apObject);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					extern char DAT_142ec1950;

					class __declspec(novtable) XMLComment
					{
					public:
						~XMLComment();

						void* m_pad0[8];
						GFx::ASStringNode* m_pNode;
						RefCountBaseGC<328>* m_pObject;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bc30
Scaleform::GFx::AS3::Instances::fl::XMLComment::~XMLComment()
{
	*(const void**)this = &Scaleform::GFx::AS3::Instances::fl::DAT_142ec1950;

	if (m_pObject != 0)
	{
		if (reinterpret_cast<uintptr_t>(m_pObject) & 1)
			m_pObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC<328>*>(
				reinterpret_cast<uintptr_t>(m_pObject) - 1);
		else
			m_pObject->Release();
	}

	Scaleform::GFx::ASStringNode* pNode = m_pNode;
	if (--pNode->m_uiRefCount == 0)
		pNode->ReleaseNode();

	FUN_14206c290(this);
}
}   // namespace f4m_14216bc30

// @f4 0x14216bc90
namespace f4m_14216bc90 {
// XMLElement's base list, member arrays and the two ref-counted pointers it
// releases, at the offsets the class layout gives them.
struct RefCounted14216bc90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;       // 0x20, GC reference count
};

struct ASStringNode14216bc90
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    int32_t  refCount;      // 0x18
};

extern const char DAT_142ec1e90;
extern const char DAT_142ec1950;

void FUN_142168c10(void* member);
void FUN_142168c90(void* member);
void FUN_142067720(void* member);
void FUN_1420c6790();
void FUN_1421aca00(ASStringNode14216bc90* node);
void FUN_14206c290(void* object);

static inline void ReleaseRef14216bc90(RefCounted14216bc90*& ref)
{
    if (ref)
    {
        if ((uintptr_t)ref & 1)
            ref = (RefCounted14216bc90*)((uintptr_t)ref - 1);
        else if (ref->counter & 0x3fffff)
        {
            --ref->counter;
            FUN_1420c6790();
        }
    }
}

struct XMLElement14216bc90
{
    const void* vtable;                    // 0x00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode14216bc90* name;           // 0x40
    RefCounted14216bc90* nodeRef;          // 0x48
    RefCounted14216bc90* ns;               // 0x50
    uint8_t namespaces[0x18];              // 0x58
    uint8_t attrs[0x18];                   // 0x70
    uint8_t children[0x18];                // 0x88
};

void FUN_14216bc90(XMLElement14216bc90* object)
{
    object->vtable = &DAT_142ec1e90;
    FUN_142168c10(&object->children);
    FUN_142168c90(&object->attrs);
    FUN_142067720(&object->namespaces);
    ReleaseRef14216bc90(object->ns);
    object->vtable = &DAT_142ec1950;
    ReleaseRef14216bc90(object->nodeRef);
    ASStringNode14216bc90* name = object->name;
    if (--name->refCount == 0)
        FUN_1421aca00(name);
    FUN_14206c290(object);
}
}   // namespace f4m_14216bc90

// @f4 0x14216bd50
namespace f4m_14216bd50 {
// src: PC_PDB_2019 0x14216bd50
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
					class __declspec(novtable) XMLList : public Traits
					{
					public:
						~XMLList();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bd50
Scaleform::GFx::AS3::ClassTraits::fl::XMLList::~XMLList()
{
}
}   // namespace f4m_14216bd50

// @f4 0x14216bdd0
namespace f4m_14216bdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object4* m40; // +0x40
    Object2* m48; // +0x48
    Object3* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec25a0[];
void FUN_14206c290(void*);
void FUN_1420c6790(void*);
void FUN_142168c10(void*);
void FUN_1421aca00(void*);

void FUN_14216bdd0(Object* apArg1)
{
    apArg1->m0 = DAT_142ec25a0;
    if (apArg1->m48 != 0)
    {
        void* value = apArg1->m48;
        if (--apArg1->m48->m18 == 0)
        {
            FUN_1421aca00(value);
        }
    }
    FUN_142168c10(&apArg1->m58);
    if (apArg1->m50 != 0)
    {
        if ((((unsigned __int64)apArg1->m50) & 1) != 0)
        {
            apArg1->m50 = (Object3*)((uint8_t*)apArg1->m50 - 1);
        }
        else
        {
            if ((apArg1->m50->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m50;
                apArg1->m50->m20 = apArg1->m50->m20 - 1;
                FUN_1420c6790(value5);
            }
        }
    }
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object4*)((uint8_t*)apArg1->m40 - 1);
            FUN_14206c290(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value7 = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            FUN_1420c6790(value7);
        }
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_14216bdd0

// @f4 0x14216be70
namespace f4m_14216be70 {
// src: PC_PDB_2019 0x14216be70
//
// Scaleform::GFx::AS3::XMLParser::~XMLParser destroys the expat parser the
// object opened and the containers it filled while it walked a document: the
// node kind stack, the text of the current node, the root elements and the
// element the parser stopped on.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
    // The interface of the process-wide heap the engine's containers hand their
    // blocks back to. Its twelfth entry is Free.
    struct HeapInterface
    {
        void* (*Entries[12])(void);
        void  (*Free)(void* self, void* p);   // +0x60
    };

    class Heap
    {
    public:
        HeapInterface* pVtbl;   // +0x00

        void Free(void* p)
        {
            pVtbl->Free(this, p);
        }
    };

    extern Heap* DAT_146577eb0;

    inline void MemFree(void* p)
    {
        DAT_146577eb0->Free(p);
    }

    // How an array grows: the block size it last reserved.
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;   // +0x00
    };

    // The allocator an ActionScript array uses: the memory context the elements
    // of the container are handed out of. Its elements are objects that give a
    // reference back when the block goes away.
    template <class T, int SID = 2>
    struct AllocatorDH
    {
        void* pContext;   // +0x00

        void DestroyElements(T* p, UPInt count)
        {
            for (UPInt i = count; i > 0; --i)
                p[i - 1].~T();
        }
    };

    // The allocator of an array whose elements need no construction, so
    // dropping the block is all there is to do.
    template <class T, int SID = 2>
    struct AllocatorDH_POD
    {
        void* pContext;   // +0x00

        void DestroyElements(T*, UPInt)
        {
        }
    };

    // A dynamic array: its block, its element count, its growth policy and the
    // allocator its elements were created with.
    template <class T, class Allocator, class P = ArrayDefaultPolicy>
    class ArrayDataBase
    {
    public:
        T*        Data;    // +0x00
        UPInt     Size;    // +0x08
        P         Policy;  // +0x10
        Allocator Alloc;   // +0x18

        ~ArrayDataBase()
        {
            Alloc.DestroyElements(Data, Size);
            MemFree(Data);
        }
    };

    template <class T, class Allocator, class P>
    class ArrayDataDH : public ArrayDataBase<T, Allocator, P>
    {
    };

    template <class T, int SID, class P>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, P>
    {
    };

    template <class T, int SID, class P>
    class ArrayDH_POD : public ArrayDataDH<T, AllocatorDH_POD<T, SID>, P>
    {
    };
}

namespace Scaleform { namespace GFx {

    // The heap block behind a Scaleform string: the text and the number of
    // strings that still point at it.
    class ASStringNode
    {
    public:
        void*  pHeap;      // +0x00
        char*  pData;      // +0x08
        UPInt  Size;       // +0x10
        unsigned RefCount; // +0x18

        void ReleaseNode();
    };

    // A string: one reference to a shared node.
    class ASString
    {
    public:
        ASStringNode* pNode;   // +0x00

        ~ASString()
        {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0)
                p->ReleaseNode();
        }
    };

}}

namespace Scaleform { namespace GFx { namespace AS3 {

    template <class T> class SPtr;

    // Reference-counted base of every garbage-collected ActionScript object.
    // The low bits of the count carry the collector's flags.
    template <unsigned Stat>
    class RefCountBaseGC
    {
    public:
        const void* vfptr;    // +0x00
        void*       unk08;    // +0x08
        void*       unk10;    // +0x10
        void*       unk18;    // +0x18
        unsigned    RefCount; // +0x20
        unsigned    unk24;    // +0x24

    private:
        void ReleaseInternal() const;
        template <class T> friend class SPtr;
    };

    namespace InstanceTraits { namespace fl { class XML; } }

    namespace Instances { namespace fl
    {
        // The XML instance an XMLParser builds while it parses.
        class XML : public Scaleform::GFx::AS3::RefCountBaseGC<328>
        {
        public:
            void* pTraits;    // +0x28
        };
    }}

    // A counted reference to a garbage-collected object. A tagged pointer (low
    // bit set) names a static object and is only untagged; other objects lose a
    // reference and release themselves when they held the last one.
    template <class T>
    class SPtr
    {
    public:
        T* pObject;   // +0x00

        ~SPtr()
        {
            T* p = pObject;
            if (p)
            {
                if ((uintptr_t)p & 1)
                    pObject = (T*)((uintptr_t)p - 1);
                else if (p->RefCount & 0x3fffff)
                {
                    p->RefCount = p->RefCount - 1;
                    p->ReleaseInternal();
                }
            }
        }
    };

    // libexpat's parser state.
    struct XML_ParserStruct;

    // XML_ParserFree: close the parser and free its state.
    void FUN_142358680(XML_ParserStruct* p);

    // Turns the text of one XML document into the instance tree of the
    // ActionScript XML class.
    class XMLParser
    {
    public:
        enum Kind
        {
            Kind_Document = 0,
            Kind_Element,
            Kind_Text,
            Kind_CData,
            Kind_Comment,
            Kind_ProcessingInstruction
        };

        ~XMLParser() throw();

    private:
        const char        NsSep;        // +0x00 the namespace separator, ':'
        Kind              NodeKind;     // +0x04 the kind of the current node
        InstanceTraits::fl::XML& ITr;   // +0x08 the traits of the XML instance
        XML_ParserStruct* Parser;       // +0x10 the expat parser
        SPtr<Instances::fl::XML> pCurrElem;  // +0x18 the element being built

        // the elements the document opened at the top level
        Scaleform::ArrayDH<SPtr<Instances::fl::XML>, 2, Scaleform::ArrayDefaultPolicy> RootElements;

        Scaleform::GFx::ASString Text;  // +0x40 the text collected for the node
        Scaleform::ArrayDH_POD<Kind, 2, Scaleform::ArrayDefaultPolicy> KindStack;  // +0x48
    };

    XMLParser::~XMLParser() throw()
    {
        FUN_142358680(Parser);
    }

}}}
}   // namespace f4m_14216be70

// @f4 0x14216bef0
namespace f4m_14216bef0 {
struct Owner_14216b560;
struct RefCounted_142161530;

struct RefCounted_14216bef0
{
    uint8_t unk00[0x18];    
    int32_t refCount;       
};

struct Handle_14216bef0
{
    uint32_t unk00;    
    uint32_t unk04;    
    uint32_t unk08;    
    uint32_t unk0c;    
    uint32_t unk10;    
    uint32_t unk14;    
    uint32_t unk18;    
    uint32_t unk1c;    
    uint32_t unk20;    
};

struct Object_14216bef0
{
    void* vtable;                        
    uint8_t unk08[0x38];                 
    RefCounted_14216bef0* field40;       
    uint64_t field48;                    
    RefCounted_14216bef0* field50;       
};

extern uint8_t DAT_142ec1950;
void FUN_1421aca00(RefCounted_142161530*);
void FUN_1420c6790(void*);
void FUN_14206c290(Owner_14216b560*);

void FUN_14216bef0(Object_14216bef0* object)
{
    RefCounted_14216bef0* first = object->field50;
    if (--first->refCount == 0)
        FUN_1421aca00((RefCounted_142161530*)first);

    uint64_t* field48Slot = &object->field48;
    object->vtable = &DAT_142ec1950;
    uint64_t handle = *field48Slot;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->field48 = handle - 1;
        }
        else
        {
            Handle_14216bef0* h = (Handle_14216bef0*)handle;
            uint32_t flags = h->unk20;
            if ((flags & 0x3fffff) != 0)
            {
                h->unk20 = flags - 1;
                FUN_1420c6790((void*)h);
            }
        }
    }

    RefCounted_14216bef0* second = object->field40;
    if (--second->refCount == 0)
        FUN_1421aca00((RefCounted_142161530*)second);

    FUN_14206c290((Owner_14216b560*)object);
}
}   // namespace f4m_14216bef0

// @f4 0x14216bf60
namespace f4m_14216bf60 {
// src: PC_PDB_2019 0x14216bf60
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
		}
	}
}

namespace Scaleform
{
	namespace GFx
	{
		class ASStringNode
		{
		public:
			char m_pad[0x18];
			int m_uiRefCount;

			void ReleaseNode() throw();
		};
	}
}

void FUN_14206c290(void* apObject);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					extern char DAT_142ec1950;

					class __declspec(novtable) XMLText
					{
					public:
						~XMLText();

						void* m_pad0[8];
						GFx::ASStringNode* m_pNode;
						RefCountBaseGC<328>* m_pObject;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bf60
Scaleform::GFx::AS3::Instances::fl::XMLText::~XMLText()
{
	*(const void**)this = &Scaleform::GFx::AS3::Instances::fl::DAT_142ec1950;

	if (m_pObject != 0)
	{
		if (reinterpret_cast<uintptr_t>(m_pObject) & 1)
			m_pObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC<328>*>(
				reinterpret_cast<uintptr_t>(m_pObject) - 1);
		else
			m_pObject->Release();
	}

	Scaleform::GFx::ASStringNode* pNode = m_pNode;
	if (--pNode->m_uiRefCount == 0)
		pNode->ReleaseNode();

	FUN_14206c290(this);
}
}   // namespace f4m_14216bf60
