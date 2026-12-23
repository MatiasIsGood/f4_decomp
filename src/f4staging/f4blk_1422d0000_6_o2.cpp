// src/f4staging/f4blk_1422d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422d62d0
namespace f4m_1422d62d0 {
extern uint8_t DAT_142ee6ad0;

struct VirtualItem_1422d62d0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

void FUN_14210ec90(void* item);

struct ResettableObject_1422d62d0 {
    void* vtable;                      
    VirtualItem_1422d62d0* item08;     
    VirtualItem_1422d62d0* item10;     
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    void* item30;                      
};

void FUN_1422d62d0(ResettableObject_1422d62d0* self)
{
    if (self->item30)
        FUN_14210ec90(self->item30);

    if (self->item10)
        self->item10->unk10();

    void** slot = &self->vtable;
    *slot++ = &DAT_142ee6ad0;
    VirtualItem_1422d62d0* item = (VirtualItem_1422d62d0*)*slot;
    if (item)
        item->unk10();
}
}   // namespace f4m_1422d62d0

// @f4 0x1422d6380
namespace f4m_1422d6380 {
struct Interface_1422d6380
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Owner_1422d6380
{
    void* vtable;                       
    Interface_1422d6380* field08;       
    Interface_1422d6380* field10;       
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    Interface_1422d6380* field30;       
};

extern uint8_t DAT_142ee6ad0;

void FUN_1422d6380(Owner_1422d6380* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &DAT_142ee6ad0;
    Interface_1422d6380* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace f4m_1422d6380

// @f4 0x1422d6410
namespace f4m_1422d6410 {
struct Interface_1422d6410
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Owner_1422d6410
{
    void* vtable;                       
    Interface_1422d6410* field08;       
    Interface_1422d6410* field10;       
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    Interface_1422d6410* field30;       
};

extern uint8_t DAT_142ee6ad0;

void FUN_1422d6410(Owner_1422d6410* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &DAT_142ee6ad0;
    Interface_1422d6410* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace f4m_1422d6410

// @f4 0x1422d6600
namespace f4m_1422d6600 {
// src: PC_PDB_2019 0x1422d6600

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" char DAT_142ee7740[];
extern "C" char DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {

class RefCountImpl {
public:
    virtual void dtor();
    virtual void AddRef();
    virtual void Release();
};

struct Ptr {
    RefCountImpl* pObject;
    void Release() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct DICommand {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38
};

struct DICommand_PaletteMap {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38

    ~DICommand_PaletteMap();
};

}
}

// src: PC_PDB_2019 0x1422d6600
Scaleform::Render::DICommand_PaletteMap::~DICommand_PaletteMap() {
    unsigned long* ch = Channels;
    vptr = DAT_142ee7740;
    if (ch) {
        DAT_146577eb0->Free(ch);
    }
    Channels = 0;
    pSource.Release();
    vptr = DAT_142ee6ad0;
    pImage.Release();
}
}   // namespace f4m_1422d6600

// @f4 0x1422d69c0
namespace f4m_1422d69c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
    uint8_t pad38[0x110];
    void* m148; // +0x148
    uint8_t pad150[0x8];
    unsigned char m158; // +0x158
    uint8_t pad159[0x27];
    void* m180; // +0x180
    uint8_t pad188[0x10];
    void* m198; // +0x198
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ee69c0[];
extern unsigned char DAT_142ee69d0[];
void FUN_14210ead0(Object*);
void FUN_14210ec90(void*);
void FUN_14211e360(void*);
void FUN_14213e5a0(void*);
void FUN_14213e6f0(void*);
void FUN_142140b20(void*, void*);
void FUN_1422dcf00(Object*);

void FUN_1422d69c0(Object* apArg1)
{
    apArg1->m0 = DAT_142ee69c0;
    apArg1->m10 = DAT_142ee69d0;
    if (apArg1->m30 != 0)
    {
        FUN_1422dcf00(apArg1);
        FUN_14213e5a0(apArg1->m30);
        apArg1->m30 = 0;
    }
    if (apArg1->m148 != 0)
    {
        FUN_142140b20(apArg1->m148, &apArg1->m10);
    }
    if (apArg1->m198 != 0)
    {
        FUN_14210ec90(apArg1->m198);
    }
    DAT_146577eb0->vf12(apArg1->m180);
    FUN_14211e360(&apArg1->m158);
    FUN_14213e6f0(&apArg1->m10);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1422d69c0

// @f4 0x1422d6a80
namespace f4m_1422d6a80 {
// src: PC_PDB_2019 0x1422d6a80
namespace Scaleform
{
	namespace Render
	{
		class DICommandQueue;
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

	template class Ptr<Render::DICommandQueue>;
}
}   // namespace f4m_1422d6a80

// @f4 0x1422d6ac0
namespace f4m_1422d6ac0 {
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

void* FUN_1422d6ac0(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_1422d6ac0

// @f4 0x1422d6b00
namespace f4m_1422d6b00 {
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
    virtual void vf0();
    virtual void vf1(Object*);
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void* FUN_1422d6b00(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422d6b00

// @f4 0x1422d6b40
namespace f4m_1422d6b40 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_1422d6b40(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1422d6b40

// @f4 0x1422d6b80
namespace f4m_1422d6b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422d6b80(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1422d6b80

// @f4 0x1422d6cb0
namespace f4m_1422d6cb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6cb0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6cb0

// @f4 0x1422d6d00
namespace f4m_1422d6d00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6d00(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6d00

// @f4 0x1422d6d50
namespace f4m_1422d6d50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6d50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6d50

// @f4 0x1422d6da0
namespace f4m_1422d6da0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6da0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6da0

// @f4 0x1422d6df0
namespace f4m_1422d6df0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6df0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6df0

// @f4 0x1422d6e40
namespace f4m_1422d6e40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6e40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6e40

// @f4 0x1422d6e90
namespace f4m_1422d6e90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6e90(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6e90

// @f4 0x1422d6ee0
namespace f4m_1422d6ee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6ee0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6ee0

// @f4 0x1422d6f30
namespace f4m_1422d6f30 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6f30(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6f30

// @f4 0x1422d6f80
namespace f4m_1422d6f80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6f80(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6f80

// @f4 0x1422d6fd0
namespace f4m_1422d6fd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d6fd0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d6fd0
