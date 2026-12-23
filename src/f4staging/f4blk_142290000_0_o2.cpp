// src/f4staging/f4blk_142290000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142290040
namespace f4m_142290040 {
struct Heap_142290040 {
    void (**vtbl)(...);
    void Free(void* p) {
        reinterpret_cast<void (*)(Heap_142290040*, void*)>(vtbl[0x60 / 8])(this, p);
    }
};

extern "C" {
extern Heap_142290040* DAT_146577eb0;
}
extern "C" void FUN_14210ecb0(void* p);

struct StrData_142290040 {
    uint64_t pad00;
    volatile long uiRefCount;
};

struct Entry_142290040 {
    int64_t iNext;
    uint64_t pad08;
    uintptr_t uStrPtr;
    void* pVal;
};

struct Table_142290040 {
    uint64_t uiEntryCount;
    uint64_t uiSizeMask;
    Entry_142290040 aEntries[1];
};

struct HashSetBase_142290040 {
    Table_142290040* pTable;

    ~HashSetBase_142290040();
};

// Destroys all occupied entries in the hash set and frees its backing table.
// src: PC_PDB_2019 0x142290040
HashSetBase_142290040::~HashSetBase_142290040() {
    if (pTable) {
        for (uint64_t i = 0, n = pTable->uiSizeMask; i <= n; ++i) {
            Entry_142290040* e = &pTable->aEntries[i];
            if (e->iNext != -2) {
                if (e->pVal) {
                    FUN_14210ecb0(e->pVal);
                }
                StrData_142290040* sd = reinterpret_cast<StrData_142290040*>(e->uStrPtr & ~uintptr_t(3));
                if (_InterlockedDecrement(&sd->uiRefCount) == 0) {
                    DAT_146577eb0->Free(sd);
                }
                e->iNext = -2;
            }
        }
        DAT_146577eb0->Free(pTable);
        pTable = 0;
    }
}
}   // namespace f4m_142290040

// @f4 0x142290190
namespace f4m_142290190 {
// src: PC_PDB_2019 0x142290190
class MemoryHeap {
public:
  virtual void VS0(); virtual void VS1(); virtual void VS2(); virtual void VS3(); virtual void VS4(); virtual void VS5();
  virtual void VS6(); virtual void VS7(); virtual void VS8(); virtual void VS9(); virtual void VS10(); virtual void VS11();
  virtual void Free(void* p);
};
extern MemoryHeap* DAT_146577eb0;
namespace Scaleform { struct RefCountNTSImpl { void Release() const; }; }
using Scaleform::RefCountNTSImpl;
struct StrData { __int64 Size; long RefCount; };
struct HashNode { unsigned __int64 First; RefCountNTSImpl* Second; };
void FUN_142290190(HashNode* self)
{
  if (self->Second) self->Second->Release();
  StrData* d = (StrData*)(self->First & ~3ULL);
  if (_InterlockedDecrement(&d->RefCount) == 0)
    DAT_146577eb0->Free(d);
}
}   // namespace f4m_142290190

// @f4 0x142290220
namespace f4m_142290220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object3* DAT_146577eb0;
void FUN_14210ecb0(void*);

void FUN_142290220(Object* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    Object4* sub2 = (Object4*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub2->m8) == 0)
    {
        DAT_146577eb0->vf12(sub2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ecb0(apArg1->m0);
    }
}
}   // namespace f4m_142290220

// @f4 0x142290290
namespace f4m_142290290 {
struct RefCounted_142290290 {
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint32_t refCount;            
};

struct Manager_142290290 {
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
    virtual void unk60(void* arg);
};

struct State_142290290 {
    void* unk00;                  
    RefCounted_142290290* refObj; 
    void* unk10;                  
    void* unk18;                  
    void* unk20;                  
    void* unk28;                  
};

extern Manager_142290290* DAT_146577eb0;

void FUN_1421aca00(RefCounted_142290290* obj);

void FUN_142290290(State_142290290* state)
{
    DAT_146577eb0->unk60(state->unk28);
    DAT_146577eb0->unk60(state->unk10);

    RefCounted_142290290* obj = state->refObj;
    if (--obj->refCount == 0)
        FUN_1421aca00(obj);
}
}   // namespace f4m_142290290

// @f4 0x1422902f0
namespace f4m_1422902f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    uint8_t pad20[0xb8];
    void* md8;
    void* me0;
    uint8_t pade8[0x8];
    void* mf0;
    uint8_t padf8[0x8];
    void* m100;
    Object5* m108;
    unsigned char m110;
    uint8_t pad111[0x7];
    Object3* m118;
    void* m120;
    uint8_t pad128[0x8];
    unsigned char m130;
};

struct Object2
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
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    void* m10;
    uint8_t pad18[0x10];
    void* m28;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ee0350[];
extern unsigned char DAT_142ee0700[];
void FUN_14210eae0(void*);
void FUN_14210ec90(void*);
void FUN_142128e20(void*);
void FUN_1421aca00(void*);
void FUN_142203e10(Object*);
void FUN_142284890(void*);
void FUN_142290040(void*);

void FUN_1422902f0(Object* apArg1)
{
    void* value = apArg1->m120;
    (&apArg1->m0)[0] = DAT_142ee0350;
    (&apArg1->m18)[0] = DAT_142ee0700;
    if (value != 0)
    {
        FUN_142290040(value);
        DAT_146577eb0->vf12(value);
    }
    void* value4 = apArg1->me0;
    (&apArg1->m120)[0] = 0;
    FUN_142284890(value4);
    void* value12 = apArg1->m118;
    if (apArg1->m118 != 0)
    {
        Object3* value6 = apArg1->m118;
        DAT_146577eb0->vf12(apArg1->m118->m28);
        DAT_146577eb0->vf12(value6->m10);
        void* value9 = value6->m8;
        if (--value6->m8->m18 == 0)
        {
            FUN_1421aca00(value9);
        }
        DAT_146577eb0->vf12(value6);
        value12 = value6;
    }
    FUN_14210eae0(&apArg1->m130);
    if (apArg1->m108 != 0)
    {
        if (apArg1->m110 != 0)
        {
            Object5* value14 = apArg1->m108;
            (&apArg1->m110)[0] = 0;
            value14->vf0(1);
        }
        (&apArg1->m108)[0] = 0;
    }
    (&apArg1->m110)[0] = 0;
    Object6* sub = (Object6*)(((unsigned __int64)apArg1->m100) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if (apArg1->mf0 != 0)
    {
        FUN_14210ec90(apArg1->mf0);
    }
    if (apArg1->me0 != 0)
    {
        FUN_14210ec90(apArg1->me0);
    }
    if (apArg1->md8 != 0)
    {
        FUN_142128e20(apArg1->md8);
    }
    FUN_142203e10(apArg1);
}
}   // namespace f4m_1422902f0

// @f4 0x142290440
namespace f4m_142290440 {
struct Object;

struct Object
{
    uint8_t pad0[0x840];
    unsigned char m840; // +0x840
    uint8_t pad841[0x1f];
    unsigned char m860; // +0x860
};

void FUN_1422f69c0(void*);

void FUN_142290440(Object* apArg1)
{
    FUN_1422f69c0(&apArg1->m860);
    FUN_1422f69c0(&apArg1->m840);
}
}   // namespace f4m_142290440

// @f4 0x142290480
namespace f4m_142290480 {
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

void FUN_142290480(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x143;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142290480

// @f4 0x1422904d0
namespace f4m_1422904d0 {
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

void FUN_1422904d0(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x4a;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1422904d0

// @f4 0x142290500
namespace f4m_142290500 {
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

void FUN_142290500(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 2;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142290500

// @f4 0x142290550
namespace f4m_142290550 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
};


void* FUN_142290550(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != apArg2)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                value->vf0(1);
            }
        }
        apArg1->m0 = (Object2*)apArg2;
    }
    apArg1->m8 = (apArg2 != 0);
    return apArg1;
}
}   // namespace f4m_142290550

// @f4 0x1422905a0
namespace f4m_1422905a0 {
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

Holder* FUN_1422905a0(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422905a0

// @f4 0x1422905e0
namespace f4m_1422905e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422905e0(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1422905e0

// @f4 0x142290620
namespace f4m_142290620 {
// src: PC_PDB_2019 0x142290620
namespace Scaleform
{
	class Unnamed_142290620;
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

	template class Ptr<Unnamed_142290620>;
}
}   // namespace f4m_142290620

// @f4 0x142290660
namespace f4m_142290660 {
class ScaleformEditorKit;

class ScaleformPtr
{
public:
    ScaleformEditorKit* m_pObject; // 0x00
};

void FUN_14210ec90(void* apObject);

// src: PC_PDB_2019 0x142290660
ScaleformPtr* FUN_142290660(ScaleformPtr* apThis, ScaleformEditorKit& arSrc)
{
    if (apThis->m_pObject != 0)
        FUN_14210ec90(apThis->m_pObject);
    apThis->m_pObject = &arSrc;
    return apThis;
}
}   // namespace f4m_142290660

// @f4 0x1422906a0
namespace f4m_1422906a0 {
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

void* FUN_1422906a0(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_1422906a0

// @f4 0x1422906e0
namespace f4m_1422906e0 {
// src: PC_PDB_2019 0x1422906e0
namespace Scaleform
{
	namespace Render
	{
		class FilterSet;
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

	template class Ptr<Render::FilterSet>;
}
}   // namespace f4m_1422906e0

// @f4 0x142290720
namespace f4m_142290720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142290720(Object* apArg1, void* apArg2)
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
}   // namespace f4m_142290720

// @f4 0x142290760
namespace f4m_142290760 {
// src: PC_PDB_2019 0x142290760
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class StyledText;
		}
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

	template class Ptr<Render::Text::StyledText>;
}
}   // namespace f4m_142290760

// @f4 0x1422907a0
namespace f4m_1422907a0 {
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

Holder* FUN_1422907a0(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422907a0

// @f4 0x1422907e0
namespace f4m_1422907e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422907e0(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1422907e0

// @f4 0x142290820
namespace f4m_142290820 {
void FUN_14210ecb0(void* ptr);

struct RefCounted_142290820
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;   
};

struct CopyTarget_142290820
{
    void* unk00;                        
    void* unk08;                        
    RefCounted_142290820* unk10;        
    uint32_t unk18;                     
    uint32_t unk1c;                     
};

CopyTarget_142290820* FUN_142290820(CopyTarget_142290820* self, const CopyTarget_142290820* rhs)
{
    self->unk00 = rhs->unk00;
    self->unk08 = rhs->unk08;

    RefCounted_142290820* incoming = rhs->unk10;
    if (incoming != nullptr)
        ++incoming->refCount;

    if (self->unk10 != nullptr)
        FUN_14210ecb0(self->unk10);

    self->unk10 = rhs->unk10;
    self->unk18 = rhs->unk18;
    self->unk1c = rhs->unk1c;

    return self;
}
}   // namespace f4m_142290820

// @f4 0x1422908a0
namespace f4m_1422908a0 {
struct HandleObject_1422908a0
{
    uint64_t unk00;
    long refCount;
};

struct HandleSlot_1422908a0
{
    uint64_t unk00;
    HandleObject_1422908a0* object;
};

void FUN_142123730();
void FUN_14210ecb0(void*);

HandleSlot_1422908a0* FUN_1422908a0(HandleSlot_1422908a0* self, const HandleSlot_1422908a0* source)
{
    FUN_142123730();

    HandleObject_1422908a0* incoming = source->object;
    if (incoming)
        ++incoming->refCount;

    HandleObject_1422908a0* previous = self->object;
    if (previous)
        FUN_14210ecb0((void*)previous);

    self->object = source->object;
    return self;
}
}   // namespace f4m_1422908a0

// @f4 0x1422908f0
namespace f4m_1422908f0 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
    int RefCount;                       // 0x08
};

class String
{
public:
    struct NoCaseHashFunctor {};
    void operator=(const String& src);
    void* pData;
};

class StringLH : public String { public: using String::operator=; };

namespace Render { namespace Text {
struct ImageDesc : public RefCountNTSImpl {};
} }

template <class C>
class Ptr
{
public:
    void operator=(const Ptr& other)
    {
        if (other.pObject)
            ++other.pObject->RefCount;
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
    }
    C* pObject;
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeRef
    {
        const String* pFirst;
        const C* pSecond;
    };
    StringLH First;
    C Second;
    void operator=(const NodeRef& src);
};

// src: PC_PDB_2019 0x1422908f0
template <>
void StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor>::operator=(const NodeRef& src)
{
    First = *src.pFirst;
    Second = *src.pSecond;
}

}
}   // namespace f4m_1422908f0

// @f4 0x142290a10
namespace f4m_142290a10 {
void FUN_14210ecb0(void* ptr);

struct RefCounted_142290a10
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;   
};

struct SmartPtr_142290a10
{
    RefCounted_142290a10* ptr;   
    uint32_t unk08;              
    uint32_t unk0c;              
};

SmartPtr_142290a10* FUN_142290a10(SmartPtr_142290a10* self, const SmartPtr_142290a10* rhs)
{
    RefCounted_142290a10* incoming = rhs->ptr;
    if (incoming != nullptr)
        ++incoming->refCount;

    RefCounted_142290a10* previous = self->ptr;
    if (previous != nullptr)
        FUN_14210ecb0(previous);

    self->ptr = rhs->ptr;
    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
    return self;
}
}   // namespace f4m_142290a10

// @f4 0x142290ac0
namespace f4m_142290ac0 {
extern "C" bool FUN_142292da0(const void*, const void*);
struct Params { char pad[0x10]; float a, b, c; char pad2[0x24]; int d; float f, g; unsigned char e; };
// src: PC_PDB_2019 0x142290ac0
bool Equals(const Params* self, const Params* other) {

    if (self->a != other->a) return false;
    if (self->b != other->b) return false;
    if (self->c != other->c) return false;
    if (!FUN_142292da0((char*)self + 0x1c, (char*)other + 0x1c)) return false;
    if (self->d != other->d) return false;
    if (self->e != other->e) return false;
    if (self->f != other->f) return false;
    if (self->g != other->g) return false;
    return true;
}
}   // namespace f4m_142290ac0

// @f4 0x142290db0
namespace f4m_142290db0 {
// src: reasoned from the secondary virtual dispatch and the primary base size.
// The concrete types and the purpose of the shared virtual are unknown.
namespace Scaleform
{
    struct PrimaryReceiver
    {
        virtual void FUN_1422911d0() = 0;

        int RefCount;
        void* pWeakProxy;
    };

    struct SecondaryReceiver
    {
        virtual void FUN_1422911d0() = 0;
    };

    template <class Primary, class Secondary>
    struct CombinedReceiver : Primary, Secondary
    {
        CombinedReceiver() {}
        virtual void FUN_1422911d0() override;
    };

    static_assert(sizeof(PrimaryReceiver) == 24, "Unexpected secondary base offset");
    template CombinedReceiver<PrimaryReceiver, SecondaryReceiver>::CombinedReceiver();
}
}   // namespace f4m_142290db0

// @f4 0x142290dc0
namespace f4m_142290dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_140003110(void*);
void FUN_14210ecb0(void*, int);

void* FUN_142290dc0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        FUN_14210ecb0(apArg1->m10, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290dc0

// @f4 0x142290e00
namespace f4m_142290e00 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142290e00(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290e00

// @f4 0x142290e40
namespace f4m_142290e40 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142290e40(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290e40

// @f4 0x142290e80
namespace f4m_142290e80 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142290040(void*, int);

void* FUN_142290e80(void* apArg1, int apArg2)
{
    FUN_142290040(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290e80

// @f4 0x142290ec0
namespace f4m_142290ec0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct ImageDescHashNode;
struct StringDataDesc;
struct MemoryHeap;

struct ImageDescHashNode
{
    void* First; // StringLH
    void* Second; // Ptr<ImageDesc>
};

struct StringDataDesc
{
    uint8_t pad0[0x8];
    long RefCount; // +0x8
};

struct MemoryHeap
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
    virtual void Free(StringDataDesc*);
};


extern MemoryHeap* DAT_146577eb0;
void FUN_140003110(void*);
void FUN_14210ecb0(void*, int);

// src: PC_PDB_2019 0x142290ec0 (Scaleform::StringLH_HashNode<Ptr<Text::ImageDesc>, String::NoCaseHashFunctor> scalar deleting destructor)
void* ImageDescHashNode_ScalarDeletingDestructor(ImageDescHashNode* self, int flags)
{
    if (self->Second != 0)
    {
        FUN_14210ecb0(self->Second, flags);
    }
    StringDataDesc* sub = (StringDataDesc*)(((unsigned __int64)self->First) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->RefCount) == 0)
    {
        DAT_146577eb0->Free(sub);
    }
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142290ec0

// @f4 0x142290f20
namespace f4m_142290f20 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142290f20(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290f20

// @f4 0x142290f60
namespace f4m_142290f60 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142290f60(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290f60

// @f4 0x142290fa0
namespace f4m_142290fa0 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142290fa0(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290fa0

// @f4 0x142290fe0
namespace f4m_142290fe0 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142290fe0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142290fe0
