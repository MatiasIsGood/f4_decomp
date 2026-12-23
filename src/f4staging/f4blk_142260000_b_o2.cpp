// src/f4staging/f4blk_142260000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14226b010
namespace f4m_14226b010 {
// src: PC_PDB_2019 0x14226b010 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142edf9c8[];
int32_t FUN_1421246d0(uint8_t*, uint8_t*);
uint8_t* FUN_1421236f0(uint8_t*);
void FUN_14210ebf0(uint8_t*);
void FUN_142123970(uint8_t*, uint8_t*);

struct Vol14226b010_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t FUN_14226b010(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3, uint32_t a4)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    int32_t r3;
    ((Vol14226b010_0_uint64_t*)(a0))->f = (uint64_t)DAT_142d274a0;
    *(uint64_t*)(a0 + 0x10) = a1;
    *(uint32_t*)(a0 + 0x8) = 1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142edf9c8;
    *(uint32_t*)((a0 + 0x20) - 0x8) = a4;
    FUN_1421236f0((a0 + 0x20));
    *(uint32_t*)(a0 + 0x28) = 0x3f800000;
    if ((a2 != (uint64_t)0)) {
        FUN_14210ebf0((uint8_t*)a2);
        v0 = a2;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)(a0 + 0x30) = v0;
    if ((a3 != (uint64_t)0)) {
        t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0);
        r1 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8))(v0);
        t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x8);
        r3 = FUN_1421246d0((uint8_t*)r1, (uint8_t*)a3);
        if (((uint32_t)r3 != 0)) {
            FUN_142123970((a0 + 0x20), (uint8_t*)a3);
        }
        v1 = a3;
    } else {
        v1 = (uint64_t)0;
    }
    return (uint64_t)a0;
}
}   // namespace f4m_14226b010

// @f4 0x14226b360
namespace f4m_14226b360 {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
};

struct Interface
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
    virtual void unknown060(Node* node) = 0;
};

extern Interface* DAT_146577eb0;

void FUN_14226b360(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        Interface* iface = DAT_146577eb0;
        Node* next = current->unknown15e0;
        iface->unknown060(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace f4m_14226b360

// @f4 0x14226b3a0
namespace f4m_14226b3a0 {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
};

struct Interface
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
    virtual void unknown060(Node* node) = 0;
};

extern Interface* DAT_146577eb0;

void FUN_14226b3a0(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        Interface* iface = DAT_146577eb0;
        Node* next = current->unknown15e0;
        iface->unknown060(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace f4m_14226b3a0

// @f4 0x14226b420
namespace f4m_14226b420 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x8];
    void* __restrict m10; // +0x10
    uint8_t pad18[0x8];
    void* __restrict m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf7();
    virtual void vf6();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object2*);
};


extern Object3* DAT_146577eb0;
extern unsigned char DAT_142edf9c8[];
extern unsigned char DAT_142edf9d0[];
void FUN_14210ead0(void*);
void* FUN_14210ec90(void*);
void* FUN_142128e20(void*);
void* FUN_1422e19a0(void*, void*);

void FUN_14226b420(Object* apArg1)
{
    apArg1->m0 = DAT_142edf9d0;
    if (apArg1->m10 != 0)
    {
        FUN_1422e19a0((apArg1->m10), apArg1);
    }
    if (apArg1->m30 != 0)
    {
        FUN_14210ec90((apArg1->m30));
    }
    (&apArg1->m30)[0] = 0;
    if (apArg1->m38 != 0)
    {
        FUN_142128e20(apArg1->m38);
    }
    apArg1->m0 = DAT_142edf9c8;
    if ((&apArg1->m30)[0] != 0)
    {
        FUN_14210ec90(apArg1->m30);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m20) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14226b420

// @f4 0x14226b4b0
namespace f4m_14226b4b0 {
struct Allocator_14226b4b0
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

extern void* DAT_146577eb0;
extern uint8_t DAT_142edf9c8;

struct RefBlock_14226b4b0
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Object_14226b4b0
{
    void* vtable;                 
    uint8_t unk08[0x18];
    uintptr_t taggedPtr;          
    uint8_t unk28[0x08];
    void* resource;               
};

void FUN_14210ec90(void* resource);
void FUN_14210ead0(void*);

void FUN_14226b4b0(Object_14226b4b0* object)
{
    object->vtable = reinterpret_cast<void**>(&DAT_142edf9c8);

    if (object->resource != 0)
        FUN_14210ec90(object->resource);

    RefBlock_14226b4b0* block = (RefBlock_14226b4b0*)(object->taggedPtr & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<Allocator_14226b4b0**>(&DAT_146577eb0))->unk60(block);

    FUN_14210ead0(object);
}
}   // namespace f4m_14226b4b0

// @f4 0x14226b510
namespace f4m_14226b510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0xb8];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x37];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    void* m120; // +0x120
    Object2* m128; // +0x128
};

struct Object2
{
    int m0; // +0x0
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
extern unsigned char DAT_142edf5a0[];
extern unsigned char DAT_142edf9a8[];
void FUN_14210ecb0(void*);
void FUN_142128e20(void*);
void FUN_1421e3eb0(void*);
void FUN_1421e84a0(void*);
void FUN_1422054c0(void*, void*);
void FUN_142208840(void*);

void FUN_14226b510(Object* apArg1)
{
    apArg1->m0 = DAT_142edf5a0;
    apArg1->m18 = DAT_142edf9a8;
    FUN_1422054c0(&apArg1->md8, apArg1);
    FUN_1421e84a0(apArg1);
    void* value6 = apArg1->m128;
    if (apArg1->m128 != 0)
    {
        Object2* value3 = apArg1->m128;
        --apArg1->m128->m0;
        if (value3->m0 <= 0)
        {
            FUN_1421e3eb0(value3);
            DAT_146577eb0->vf12(value3);
        }
        value6 = value3;
    }
    if (apArg1->m120 != 0)
    {
        FUN_14210ecb0(apArg1->m120);
    }
    if (apArg1->m110 != 0)
    {
        FUN_142128e20(apArg1->m110);
    }
    FUN_142208840(apArg1);
}
}   // namespace f4m_14226b510

// @f4 0x14226b5b0
namespace f4m_14226b5b0 {
struct ListNode_14226b5b0
{
    ListNode_14226b5b0* unk00;   
    ListNode_14226b5b0* next;    
};

struct Disposable_14226b5b0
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
    virtual void unk60(void* arg);
};

extern void* DAT_146577eb0;

struct ListElement_14226b5b0
{
    uint8_t unk00[0x15e0];         
    ListElement_14226b5b0* next;   
};

struct Owner_14226b5b0
{
    ListElement_14226b5b0* first;  
    uint64_t unk08;                
    uint64_t unk10;                
    ListNode_14226b5b0* target;    
    uint64_t unk20;                
    void* arg;                     
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    ListNode_14226b5b0 sentinel;   
};

void FUN_14226b5b0(Owner_14226b5b0* owner)
{
    ListNode_14226b5b0* node = owner->sentinel.next;
    ListNode_14226b5b0* sentinel = &owner->sentinel;

    while (node != sentinel)
    {
        ListNode_14226b5b0* next = node->next;
        node->unk00 = owner->target;
        owner->target = node;
        node = next;
    }

    sentinel->unk00 = sentinel;
    sentinel->next = sentinel;

    (*reinterpret_cast<Disposable_14226b5b0**>(&DAT_146577eb0))->unk60(owner->arg);

    ListElement_14226b5b0* element = owner->first;
    while (element != 0)
    {
        ListElement_14226b5b0* next = element->next;
        (*reinterpret_cast<Disposable_14226b5b0**>(&DAT_146577eb0))->unk60(element);
        element = next;
    }
}
}   // namespace f4m_14226b5b0

// @f4 0x14226b660
namespace f4m_14226b660 {
// src: PC_PDB_2019 0x14226b660
namespace Scaleform
{
	namespace GFx
	{
		class FontHandle;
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

	template class Ptr<GFx::FontHandle>;
}
}   // namespace f4m_14226b660

// @f4 0x14226b6d0
namespace f4m_14226b6d0 {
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

void* FUN_14226b6d0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14226b6d0

// @f4 0x14226b710
namespace f4m_14226b710 {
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

void* FUN_14226b710(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14226b710

// @f4 0x14226b750
namespace f4m_14226b750 {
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
void FUN_14226b420(void*, int);

void* FUN_14226b750(void* apArg1, int apArg2)
{
    FUN_14226b420(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14226b750

// @f4 0x14226b790
namespace f4m_14226b790 {
extern uint8_t DAT_142edf9c8;
extern void* DAT_146577eb0;

void FUN_14210ec90(void* object);
void FUN_14210ead0(void* object);

struct Object_14226b790
{
    void* vtable;          
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;       
    uint64_t unk28;
    void* unk30;           
};

struct Allocator_14226b790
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
    virtual void unk60(void* object);
};

Object_14226b790* FUN_14226b790(Object_14226b790* self, int deleteFlag)
{
    self->vtable = &DAT_142edf9c8;

    if (self->unk30 != 0)
        FUN_14210ec90(self->unk30);

    uint64_t* refBlock = (uint64_t*)((uintptr_t)self->unk20 & ~(uintptr_t)3);
    if (_InterlockedDecrement((long*)((char*)refBlock + 8)) == 0)
    {
        Allocator_14226b790* allocator = *(Allocator_14226b790**)&DAT_146577eb0;
        allocator->unk60(refBlock);
    }

    FUN_14210ead0(self);

    if (deleteFlag & 1)
    {
        Allocator_14226b790* allocator = *(Allocator_14226b790**)&DAT_146577eb0;
        allocator->unk60(self);
    }

    return self;
}
}   // namespace f4m_14226b790

// @f4 0x14226b800
namespace f4m_14226b800 {
extern void FUN_140003110(void);

uint64_t FUN_14226b800(uint64_t argument1,uint8_t argument2)
{
  if ((argument2 & 1) != 0) {
    FUN_140003110();
  }
  return argument1;
}
}   // namespace f4m_14226b800

// @f4 0x14226b820
namespace f4m_14226b820 {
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
void FUN_14226b510(void*, int);

void* FUN_14226b820(void* apArg1, int apArg2)
{
    FUN_14226b510(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14226b820

// @f4 0x14226b860
namespace f4m_14226b860 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N, class Policy>
class ArrayLH;

namespace GFx {

class DisplayObjectBase;
class CharPosInfo;
class ASString;
class SwfEvent;
struct CharacterCreateInfo;
class InteractiveObject;

} // namespace GFx
} // namespace Scaleform

namespace GFx = Scaleform::GFx;

class DispatchTarget;

class AvmObjectView
{
public:
    virtual void* reserved0();
    virtual void* reserved1();
    virtual DispatchTarget* GetTarget();
};

class VTablePrefix
{
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v10(); virtual void* v11();
    virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19();
    virtual void* v20(); virtual void* v21(); virtual void* v22();
};

class DispatchTarget : public VTablePrefix
{
public:
    virtual GFx::DisplayObjectBase* AddDisplayObject(
        GFx::CharPosInfo const& pos,
        GFx::ASString const& name,
        Scaleform::ArrayLH<GFx::SwfEvent*, 260, Scaleform::ArrayDefaultPolicy> const* peventHandlers,
        void const* pinitSource,
        unsigned int createFrame,
        unsigned long addFlags,
        GFx::CharacterCreateInfo* pcharCreateOverride,
        GFx::InteractiveObject* origChar);
};

namespace Scaleform { namespace GFx {

class Sprite
{
public:
    virtual DisplayObjectBase* AddDisplayObject(
        CharPosInfo const& pos,
        ASString const& name,
        Scaleform::ArrayLH<SwfEvent*, 260, Scaleform::ArrayDefaultPolicy> const* peventHandlers,
        void const* pinitSource,
        unsigned int createFrame,
        unsigned long addFlags,
        CharacterCreateInfo* pcharCreateOverride,
        InteractiveObject* origChar);
};

// src: PC_PDB_2019 0x14226b860
DisplayObjectBase* Sprite::AddDisplayObject(
    CharPosInfo const& pos,
    ASString const& name,
    Scaleform::ArrayLH<SwfEvent*, 260, Scaleform::ArrayDefaultPolicy> const* peventHandlers,
    void const* pinitSource,
    unsigned int createFrame,
    unsigned long addFlags,
    CharacterCreateInfo* pcharCreateOverride,
    InteractiveObject* origChar)
{
    unsigned char avmOffset = *(unsigned char const*)((char const*)this + 0x6d);
    if (avmOffset)
    {
        unsigned int* table = (unsigned int*)this;
        AvmObjectView* view = (AvmObjectView*)(table + avmOffset);
        DispatchTarget* target = view->GetTarget();
        return target->AddDisplayObject(pos, name, peventHandlers, pinitSource,
                                        createFrame, addFlags, pcharCreateOverride, origChar);
    }
    return 0;
}

}} // namespace Scaleform::GFx
}   // namespace f4m_14226b860

// @f4 0x14226b8d0
namespace f4m_14226b8d0 {
// src: PC_PDB_2019 0x14226b8d0
extern "C" void FUN_14210ecb0(void* p);
struct Sprite { char pad[8]; int counter; char pad2[0x20]; int f2c; char pad3[0x3a]; unsigned short f6a; char pad4[1]; unsigned char f6d; char pad5[0x4a]; unsigned char fb8; };
void FUN_14226b8d0(Sprite* self, bool nextFrame, float framePos) {
    if ((self->fb8 & 0xc) != 0) return;
    if ((self->f6a & 0x1000) != 0) return;
    if (self->f2c < -1) return;
    unsigned char n = self->f6d;
    ++self->counter;
    if (n != 0) {
        void** obj = (void**)((uintptr_t)self + (uintptr_t)n*4);
        void** vt = (void**)obj[0];
        obj = (void**)((void*(*)(void**))vt[2])(obj);
        void** vt2 = (void**)obj[0];
        ((void(*)(void*, bool, float))vt2[0xc0/8])(obj, nextFrame, framePos);
    }
    FUN_14210ecb0(self);
}
}   // namespace f4m_14226b8d0

// @f4 0x14226b950
namespace f4m_14226b950 {
// src: PC_PDB_2019 0x14226b950
namespace Scaleform { namespace GFx {

class AvmSpriteBase_14226b950
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual bool vf8_14226b950(); // slot 31
};

class AvmDisplayObjBase
{
public:
    virtual void v00();
    virtual void v08();
    virtual AvmSpriteBase_14226b950* ToAvmSpriteBase(); // slot 2
};

class Sprite
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual void v338();
    virtual void v340();
    virtual void v348();
    virtual void v350();
    virtual void v358();
    virtual void v360();
    virtual void v368();
    virtual void v370();
    virtual void v378();
    virtual void v380();
    virtual void v388();
    virtual void v390();
    virtual int GetPlayState_14226b950() const; // slot 115 (+0x398)
    virtual int CheckAdvanceStatus(bool playingNow);

    char pad08[0x62];
    bool bPad6a : 6;
    bool bFlag6a : 1;       // +0x6a bit 6
    bool bPad6a2 : 1;
    char pad6b[2];
    unsigned char AvmObjOffset;      // +0x6d
    char pad6e[0x4a];
    unsigned char Flags;             // +0xb8

    bool IsAdvanceDisabled() const { return (Flags & 0xc) != 0; }
    bool CanAdvanceChar() const { return (bool)(bFlag6a ^ 1); }
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return (AvmDisplayObjBase*)((unsigned int*)this + AvmObjOffset);
    }
};

int Sprite::CheckAdvanceStatus(bool playingNow)
{
    int rv = 0;
    bool advanceDisabled = IsAdvanceDisabled() || !CanAdvanceChar();
    if (!advanceDisabled && GetPlayState_14226b950() == 0)
    {
        rv = !playingNow;
    }
    else if (playingNow)
    {
        if (advanceDisabled || !AvmObjOffset || !GetAvmObjImpl()->ToAvmSpriteBase()->vf8_14226b950())
            rv = -1;
    }
    else
    {
        if (!advanceDisabled && AvmObjOffset && GetAvmObjImpl()->ToAvmSpriteBase()->vf8_14226b950())
            rv = 1;
    }
    return rv;
}

} }
}   // namespace f4m_14226b950

// @f4 0x14226ba30
namespace f4m_14226ba30 {
namespace Scaleform { namespace GFx {
class InteractiveObject;
class AvmSpriteBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void CloneInternalData(const InteractiveObject* src);
};
class AvmDisplayObjBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual AvmSpriteBase* ToAvmSpriteBase();
};
class InteractiveObject {
public:
    virtual void CloneInternalData(const InteractiveObject* src);
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint32_t*>(const_cast<InteractiveObject*>(this)) + AvmObjOffset); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;   // 6d
};
class Sprite : public InteractiveObject {
public:
    virtual void CloneInternalData(const InteractiveObject* src);
    AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14226ba30
void Sprite::CloneInternalData(const InteractiveObject* src) {
    InteractiveObject::CloneInternalData(src);
    if (HasAvmObject())
        GetAvmSprite()->CloneInternalData(src);
}
}   // namespace f4m_14226ba30

// @f4 0x14226ba80
namespace f4m_14226ba80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x11c];
    int m11c; // +0x11c
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

void FUN_142208e70(void*, void*, void*, Object*);

void FUN_14226ba80(Object2* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    if (apArg4 != 0)
    {
        apArg4->m0 = 0;
    }
    FUN_142208e70(apArg1, apArg2, apArg3, apArg4);
    if (apArg4 != 0)
    {
        if (apArg4->m0 != 0)
        {
            apArg4->m0->m30 = apArg1->m11c;
        }
    }
}
}   // namespace f4m_14226ba80

// @f4 0x14226bad0
namespace f4m_14226bad0 {
extern void FUN_14226bb90(uint64_t, uint64_t);

void FUN_14226bad0(int64_t argument1)
{
  FUN_14226bb90((uint64_t)(argument1), (uint64_t)(0));
  *(uint16_t *)(argument1 + 0x6a) = *(uint16_t *)(argument1 + 0x6a) | 0x20;
  return;
}
}   // namespace f4m_14226bad0

// @f4 0x14226bb10
namespace f4m_14226bb10 {
// src: PC_PDB_2019 0x14226bb10

namespace Scaleform {
namespace GFx {

// Interface for the sub-object reached via the indexed slot. Vtable slots:
//   +0x10 (slot 2)  -> v2
//   +0xc8 (slot 25) -> v25
//   +0xd8 (slot 27) -> v27
struct VObj
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual VObj* v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27(unsigned int arg) = 0;
};

class Sprite
{
    char pad0[0x6d - 8];  // account for the vptr emitted by the virtual method
public:
    unsigned char hitAreaIndex;   // +0x6d
private:
    char pad1[0x138 - 0x6e];
public:
    unsigned char flags;          // +0x138

    void ExecuteFrameTags(unsigned int frame);
    virtual void ExecuteFrame0Events();
};

void Sprite::ExecuteFrame0Events()
{
    unsigned char val = flags;
    if (!(val & 8))
    {
        flags = (val & 8) ? val : val | 8;

        if (hitAreaIndex)
        {
            VObj* obj = (VObj*)((char*)this + (size_t)hitAreaIndex * 4);
            obj->v2()->v27(0);
        }

        ExecuteFrameTags(0);

        if (hitAreaIndex)
        {
            VObj* obj = (VObj*)((char*)this + (size_t)hitAreaIndex * 4);
            obj->v2()->v25();
        }
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14226bb10

// @f4 0x14226bb90
namespace f4m_14226bb90 {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
class RefCountNTSImpl;
namespace GFx {
class Sprite;
}
}
namespace Scaleform {
namespace GFx {
class Sprite {
public:
    void ExecuteFrameTags(unsigned int frame);
};
}
class RefCountNTSImpl {
public:
    void Release() const;
};
}

inline bool bit_11(uint32_t f) { return (f >> 11) & 1; }

// src: PC_PDB_2019 0x14226bb90
void Scaleform::GFx::Sprite::ExecuteFrameTags(unsigned int frame)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t SVar1;
    uint32_t v2;
    int64_t *v3;
    struct { int64_t f0; uint32_t f1; } m_s18;

    if ((bit_11(*(uint16_t *)(self + 0x6a))) || (frame == 0)) {
        *(int *)(self + 8) = *(int *)(self + 8) + 1;
        v2 = (uint32_t)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x378)))(self));
        if (frame < v2) {
            (*(void (**)(int64_t *, int64_t *, uint32_t))(**(int64_t **)(self + 0x110) + 0x58))(*(int64_t **)(self + 0x110),&m_s18.f0,frame);
            for (v2 = 0; v2 < m_s18.f1; v2 = v2 + 1) {
                v3 = *(int64_t **)(m_s18.f0 + (uint64_t)v2 * 8);
                (*(void (**)(int64_t *, uint8_t *, uint64_t))(*v3 + 0x10))(v3,self,4);
            }
            SVar1 = self[0x6d];
            if (SVar1 != (uint8_t)0x0) {
                v3 = (int64_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(self + (uint64_t)(uint8_t)SVar1 * 4) + 0x10))(self + (uint64_t)(uint8_t)SVar1 * 4);
                (*(void (**)(int64_t *, uint32_t))(*v3 + 0xd0))(v3,frame);
            }
        }
        ((Scaleform::RefCountNTSImpl *)((uint8_t *)self))->Release();
    }
    return;
}
}   // namespace f4m_14226bb90

// @f4 0x14226bc50
namespace f4m_14226bc50 {
typedef __int64 (*Callback)(__int64, __int64, int);
typedef unsigned char (*Callback2)(__int64);
typedef void (*Callback3)(__int64, __int64, int);
void FUN_1421f8b30(__int64, __int64, __int64, unsigned char);
__int64 FUN_1421fac80(__int64);

void FUN_14226bc50(__int64 value, __int64 obj)
{
    struct Locals {
        __int64 first;
        int second;
        int third;
    } locals;
    __int64 ptr2;
    __int64 value4;
    unsigned int value5;
    __int64 value6;
    unsigned int index2;
    __int64 ptr3;
    unsigned char flag;
    __int64 value7;
    __int64 ptr = *(__int64*)((char*)*(__int64*)((char*)obj + 0x38) + 0x18);
    __int64 index = 0;
    __int64 value2 = FUN_1421fac80(*(__int64*)((char*)ptr + 0x40));
    __int64 value3 = (unsigned int)value2;
    if ((unsigned int)value2 != 0) {
        do {
            ptr2 = *(__int64*)ptr;
            value4 = (__int64)&locals;
            value5 = (unsigned int)index;
            value6 = ptr;
            locals.first = 0;
            locals.second = (unsigned int)0;
            if ((unsigned char)((Callback)*(__int64*)((char*)ptr2 + 0x60))(value6, value4, (int)value5) != 0) {
                index2 = 0;
                if ((unsigned int)locals.second > index2) {
                    do {
                        ptr3 = *(__int64*)((char*)(__int64)locals.first + (__int64)index2 * 8);
                        flag = ((Callback2)*(__int64*)((char*)*(__int64*)ptr3 + 0x28))(ptr3);
                        value7 = ptr3;
                        if (flag != 0) {
                            FUN_1421f8b30(value7, value, obj, 1);
                        } else {
                            ((Callback3)*(__int64*)((char*)*(__int64*)ptr3 + 0x10))(value7, value, 0);
                        }
                        ++index2;
                    } while (index2 < (unsigned int)locals.second);
                }
            }
            ++index;
        } while ((unsigned __int64)index < (unsigned __int64)value3);
    }
}
}   // namespace f4m_14226bc50

// @f4 0x14226bd40
namespace f4m_14226bd40 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback1V)(uint64_t);
extern void FUN_142204b80(uint64_t);
extern void FUN_142209080(void);

void FUN_14226bd40(int64_t argument1)
{
  uint8_t value1;
  int64_t *value2;

  FUN_142209080();
  value1 = *(uint8_t *)(argument1 + 0x6d);
  if (value1 != 0) {
    value2 = (int64_t *)
             ((Callback1R)(*(uint64_t *)(*(int64_t *)(argument1 + (uint64_t)value1 * 4) + 0x10)))((uint64_t)(argument1 + (uint64_t)value1 * 4));
    ((Callback1V)(*(uint64_t *)(*value2 + 0xe0)))((uint64_t)(value2));
  }
  FUN_142204b80((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14226bd40

// @f4 0x14226bf60
namespace f4m_14226bf60 {
namespace Scaleform
{
namespace GFx
{

class MovieDefRootNode;

// Root-node lookup shared with the display object container.
void* FUN_142209040(const void* self);

class Sprite
{
public:
    unsigned long GetBytesLoaded() const;
};

// src: PC_PDB_2019 0x14226bf60
unsigned long Sprite::GetBytesLoaded() const
{
    const MovieDefRootNode* proot = static_cast<const MovieDefRootNode*>(FUN_142209040(this));
    if (proot)
        return *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(proot) + 0x2c);
    return 0;
}

}
}
}   // namespace f4m_14226bf60

// @f4 0x14226bf80
namespace f4m_14226bf80 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* FUN_14226bf80(Object* apArg1)
{
    return apArg1->m110;
}
}   // namespace f4m_14226bf80

// @f4 0x14226bf90
namespace f4m_14226bf90 {
// FUN_14226bf90: virtual unsigned int Scaleform::GFx::Sprite::GetCurrentFrame() const
// src: PC_PDB_2019 0x14226bf90
struct SpriteStub {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned int unk118;
    unsigned int CurrentFrame; // 0x11c
};

unsigned int FUN_14226bf90(const SpriteStub* self)
{
    return self->CurrentFrame;
}
}   // namespace f4m_14226bf90

// @f4 0x14226bfa0
namespace f4m_14226bfa0 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const;
    char pad[8];
    int RefCount;       // 0x08
};

namespace Render {
class TreeNode;
class TreeContainer
{
public:
    bool Insert(uint64_t index, TreeNode* node);
};
}

namespace GFx {

class DrawingContext;

class MovieImpl
{
public:
    DrawingContext* CreateDrawingContext();
};

class DisplayObjectBase
{
protected:
    Render::TreeContainer* ConvertToTreeContainer();
};

class DisplayObject;

class DisplayObject : public DisplayObjectBase
{
public:
    void SetMask(DisplayObject* pmask);
};

class DrawingContext : public RefCountNTSImpl
{
public:
    char pad10[0x10];
    Render::TreeNode* pTreeContainer;   // 0x20
};

}
}

using namespace Scaleform;
using namespace Scaleform::GFx;

DisplayObject* FUN_1421e5df0(DisplayObject* self);

struct Movie_14226bfa0
{
    char pad[0x10];
    MovieImpl* impl;
};

class Sprite_14226bfa0 : public DisplayObject
{
public:
    DrawingContext* FUN_14226bfa0();

    char pad00[0x20];
    Movie_14226bfa0* movie;             // 0x20
    char pad28[0x120 - 0x28];
    DrawingContext* pDrawingAPI;        // 0x120
};

DrawingContext* Sprite_14226bfa0::FUN_14226bfa0()
{
    if (!pDrawingAPI)
    {
        DisplayObject* maskOwner = FUN_1421e5df0(this);
        if (maskOwner)
        {
            ++((RefCountNTSImpl*)maskOwner)->RefCount;
            SetMask(0);
        }
        DrawingContext* ctx = movie->impl->CreateDrawingContext();
        if (pDrawingAPI)
            pDrawingAPI->Release();
        pDrawingAPI = ctx;
        Render::TreeContainer* tree = ConvertToTreeContainer();
        tree->Insert(0, pDrawingAPI->pTreeContainer);
        if (maskOwner)
        {
            SetMask(maskOwner);
            ((RefCountNTSImpl*)maskOwner)->Release();
        }
    }
    return pDrawingAPI;
}
}   // namespace f4m_14226bfa0
