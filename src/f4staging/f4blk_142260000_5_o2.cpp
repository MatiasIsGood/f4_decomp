// src/f4staging/f4blk_142260000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142265020
namespace f4m_142265020 {
extern uint64_t FUN_1420ae1d0(void);
extern void FUN_1422a6e40(uint64_t, uint64_t, uint64_t);

void FUN_142265020(uint64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  value1 = FUN_1420ae1d0();
  FUN_1422a6e40((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142265020

// @f4 0x142265050
namespace f4m_142265050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual double unknown0b0();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void FUN_142265050(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown0b0();
}
}   // namespace f4m_142265050

// @f4 0x142265070
namespace f4m_142265070 {
struct Object_142265070;
struct Operations_142265070
{
    void* preceding[21];
    void (*set)(Object_142265070*, double);
};
struct Object_142265070 { Operations_142265070* operations; };
struct Binding_142265070 { unsigned char unknown[0x60]; Object_142265070* target; };

void FUN_142265070(Binding_142265070* self, void*, double value)
{
    Object_142265070* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_142265070

// @f4 0x142265090
namespace f4m_142265090 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual double unknown0c0();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void FUN_142265090(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown0c0();
}
}   // namespace f4m_142265090

// @f4 0x1422650b0
namespace f4m_1422650b0 {
struct Object_1422650b0;
struct Operations_1422650b0
{
    void* preceding[23];
    void (*set)(Object_1422650b0*, double);
};
struct Object_1422650b0 { Operations_1422650b0* operations; };
struct Binding_1422650b0 { unsigned char unknown[0x60]; Object_1422650b0* target; };

void FUN_1422650b0(Binding_1422650b0* self, void*, double value)
{
    Object_1422650b0* target = self->target;
    target->operations->set(target, value);
}
}   // namespace f4m_1422650b0

// @f4 0x1422650d0
namespace f4m_1422650d0 {
extern double DAT_142d46b20;

// Interface whose slot 26 (0xd0) returns the object's z value.
class DisplayObjectCore {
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual double v26();
};

// src: PC_PDB_2019 0x1422650d0 (DisplayObject::zGet)
struct DisplayObject_1422650d0 {
    unsigned char pad00[0x60];
    DisplayObjectCore* pDispObj;
};

void FUN_1422650d0(DisplayObject_1422650d0* self, double& result)
{
    result = self->pDispObj->v26() * DAT_142d46b20;
}
}   // namespace f4m_1422650d0

// @f4 0x142265100
namespace f4m_142265100 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18();
    virtual void SetZ(double z);     // slot 25
};

// The renderer counts in twips, 20 to the pixel.
inline double PixelsToTwips(double pixels)
{
    return pixels * 20.0;
}

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void zSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "z" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::zSet(const Value&, double value)
{
    pDispObj->SetZ(PixelsToTwips(value));
}

}
}
}
}
}
}   // namespace f4m_142265100

// @f4 0x1422651d0
namespace f4m_1422651d0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422651d0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422651d0

// @f4 0x1422652f0
namespace f4m_1422652f0 {
extern const void* const DAT_142edf568[];
extern const void* const DAT_142eb44e0[];

struct AllocatorSource_1422652f0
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
    virtual void* allocate(uint32_t size, uint32_t flags);
};

struct SourceWrapper_1422652f0
{
    AllocatorSource_1422652f0* allocator;   
};

struct RefCounted_1422652f0
{
    void* unk00;              
    uint64_t refCount;        
};

struct AllocatedObject_1422652f0
{
    const void* vtable;       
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
    uint64_t unk68;           
    uint64_t unk70;           
    uint64_t unk78;           
    uint64_t unk80;           
    uint64_t unk88;           
    void* unk90;              
    void* unk98;              
};

struct TargetObject_1422652f0
{
    const void* vtable;                   
    uint32_t count;                       
    uint32_t unk0c;                       
    void* unk10;                          
    void* unk18;                          
    RefCounted_1422652f0* previous;       
    SourceWrapper_1422652f0* source;      
    void* third;                          
    void* unk38;                          
    void* unk40;                          
    void* unk48;                          
    void* unk50;                          
    void* unk58;                          
    void* unk60;                          
    void* unk68;                          
    void* unk70;                          
    uint32_t unk78;                       
    uint32_t unk7c;                       
    uint32_t unk80;                       
    uint32_t unk84[12];                   
    float scale;                          
    uint8_t flagB8;                       
    uint32_t unkbc;                       
    uint32_t unkc0;                       
    uint32_t unkc4;                       
    uint32_t unkc8;                       
    uint8_t flagCC;                       
};

void FUN_14210ebf0(void* obj);
void FUN_142061c50(AllocatedObject_1422652f0* obj, uint32_t flags);
RefCounted_1422652f0* FUN_142141270(SourceWrapper_1422652f0* source, AllocatedObject_1422652f0* obj);
void FUN_142141350(RefCounted_1422652f0* obj);
void FUN_142266080(TargetObject_1422652f0* owner);

TargetObject_1422652f0* FUN_1422652f0(TargetObject_1422652f0* target,
                                      SourceWrapper_1422652f0* source, void* third)
{
    target->vtable = DAT_142edf568;
    target->count = 1;
    (&target->previous)[0] = nullptr;
    target->source = source;

    if (third)
        FUN_14210ebf0(third);

    target->third = third;
    target->unk38 = nullptr;
    target->unk48 = nullptr;
    target->unk68 = nullptr;
    target->unk70 = nullptr;
    uint64_t* qwords = (uint64_t*)target->unk84;
    qwords[0] = 0;
    qwords[1] = 0;
    qwords[2] = 0;
    qwords[3] = 0;
    qwords[4] = 0;
    qwords[5] = 0;
    target->scale = 1.0f;
    (&target->flagB8)[0] = 0;
    SourceWrapper_1422652f0* wrapper = target->source;
    target->flagCC = 1;
    target->unk10 = nullptr;
    target->unk18 = nullptr;

    AllocatedObject_1422652f0* allocated = (AllocatedObject_1422652f0 *)(wrapper->allocator->allocate(0xa0, 0));
    if (allocated) {
        FUN_142061c50(allocated, 2);
        allocated->vtable = DAT_142eb44e0;
        (&allocated->unk98)[0] = nullptr;
        allocated->unk90 = nullptr;
    }

    RefCounted_1422652f0* newRef = FUN_142141270(wrapper, allocated);
    RefCounted_1422652f0* oldRef = target->previous;
    if (oldRef) {
        if (--oldRef->refCount == 0)
            FUN_142141350(oldRef);
    }
    target->previous = newRef;
    FUN_142266080(target);
    return target;
}
}   // namespace f4m_1422652f0

// @f4 0x142265540
namespace f4m_142265540 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

void FUN_1420672e0(void*);
void FUN_1420674f0(void*);
void FUN_14210ead0(void*);

void FUN_142265540(Object* apArg1)
{
    FUN_1420674f0(&apArg1->m48);
    FUN_1420672e0(&apArg1->m30);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142265540

// @f4 0x142265570
namespace f4m_142265570 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    Object3* m18; // +0x18
    Object4* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    uint8_t pad50[0x18];
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

extern unsigned char DAT_142edf568[];
void FUN_14210eae0(void*);
void FUN_14210ec90(void*);
void FUN_142141350(void*);

void FUN_142265570(Object* apArg1)
{
    apArg1->m0 = DAT_142edf568;
    if (apArg1->m10 != 0 && (&apArg1->m18)[0] != 0)
    {
        apArg1->m10->m18 = apArg1->m18;
        apArg1->m18->m10 = apArg1->m10;
        (*(__int64*)&apArg1->m10) = -1;
        (*(__int64*)&apArg1->m18) = -1;
    }
    if (apArg1->m70 != 0)
    {
        FUN_14210ec90(apArg1->m70);
    }
    if (apArg1->m68 != 0)
    {
        FUN_14210ec90(apArg1->m68);
    }
    if (apArg1->m48 != 0)
    {
        FUN_14210ec90(apArg1->m48);
    }
    if (apArg1->m38 != 0)
    {
        FUN_14210ec90(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        FUN_14210ec90(apArg1->m30);
    }
    if (apArg1->m20 != 0)
    {
        void* value8 = apArg1->m20;
        if (--apArg1->m20->m8 == 0)
        {
            FUN_142141350(value8);
        }
    }
    FUN_14210eae0(apArg1);
}
}   // namespace f4m_142265570

// @f4 0x142265620
namespace f4m_142265620 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
};

extern Object* DAT_146577eb0;
void FUN_1420672e0(void*);
void FUN_1420674f0(void*);
void FUN_14210ead0(void*);

void FUN_142265620(Object2* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m60);
    FUN_1420674f0(&apArg1->m48);
    FUN_1420672e0(&apArg1->m30);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142265620

// @f4 0x142265680
namespace f4m_142265680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142265680(Object* apArg1, void* apArg2)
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
}   // namespace f4m_142265680

// @f4 0x1422656c0
namespace f4m_1422656c0 {
// src: PC_PDB_2019 0x1422656c0
namespace Scaleform
{
	namespace GFx
	{
		namespace DrawingContext
		{
			class PackedShape;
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

	template class Ptr<GFx::DrawingContext::PackedShape>;
}
}   // namespace f4m_1422656c0

// @f4 0x142265740
namespace f4m_142265740 {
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

void* FUN_142265740(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265740

// @f4 0x142265780
namespace f4m_142265780 {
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

void* FUN_142265780(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265780

// @f4 0x1422657c0
namespace f4m_1422657c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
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
void FUN_1420672e0(void*);
void FUN_1420674f0(void*, int);
void FUN_14210ead0(void*);

void* FUN_1422657c0(Object* apArg1, int apArg2)
{
    FUN_1420674f0(&apArg1->m48, apArg2);
    FUN_1420672e0(&apArg1->m30);
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422657c0

// @f4 0x142265810
namespace f4m_142265810 {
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
void FUN_142265570(void*, int);

void* FUN_142265810(void* apArg1, int apArg2)
{
    FUN_142265570(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265810

// @f4 0x142265850
namespace f4m_142265850 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
};

extern Object* DAT_146577eb0;
void FUN_1420672e0(void*);
void FUN_1420674f0(void*);
void FUN_14210ead0(void*);

void* FUN_142265850(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m60);
    FUN_1420674f0(&apArg1->m48);
    FUN_1420672e0(&apArg1->m30);
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265850

// @f4 0x1422658b0
namespace f4m_1422658b0 {
struct Object_142266b30;

struct ChildObject_1422658b0
{
    virtual bool unk00();
    virtual bool unk08();
    uint64_t field08;               
    uint64_t unk10;               
    uint8_t unk18[0x14];          
    float unk2c;                  
};

struct MainObject_1422658b0
{
    uint8_t unk00[0x38];          
    ChildObject_1422658b0* child; 
    uint8_t unk40[0x8c];          
    uint8_t flags;                
};

struct Temp_1422658b0
{
    uint64_t unk00;               
    float field08;                  
};
void FUN_142266b30(Object_142266b30*);
void FUN_142268720(Temp_1422658b0* temp);

bool FUN_1422658b0(MainObject_1422658b0* object, bool flag)
{
    ChildObject_1422658b0* child = object->child;
    if (child == 0 || child->unk08())
        return false;

    object->flags |= 0x80;

    if (flag && (object->flags & 0x10) != 0)
        FUN_142266b30(reinterpret_cast<Object_142266b30*>(object));

    if ((object->flags & 8) != 0)
    {
        ChildObject_1422658b0* __restrict current = object->child;
        Temp_1422658b0 temp = { current->unk10, current->unk2c };
        FUN_142268720(&temp);
        object->flags &= 0xf7;
    }

    if (flag)
        object->flags |= 1;
    else
        object->flags &= 0xfe;

    return true;
}
}   // namespace f4m_1422658b0

// @f4 0x1422659d0
namespace f4m_1422659d0 {
extern void FUN_1421d55a0(uint64_t, uint64_t);
extern void FUN_1421d9ea0(uint64_t, uint64_t, uint64_t);

uint32_t FUN_1422659d0(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_1421d9ea0((uint64_t)(argument1 + 0x48), (uint64_t)(argument1 + 0x48), (uint64_t)(*(int64_t *)(argument1 + 0x50) + 1));
  value1 = *(int64_t *)(argument1 + 0x48) + (*(int64_t *)(argument1 + 0x50) * 5 + -5) * 8;
  if (value1 != 0) {
    FUN_1421d55a0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(uint32_t *)(argument1 + 0x50);
}
}   // namespace f4m_1422659d0

// @f4 0x142265dd0
namespace f4m_142265dd0 {
struct Flags142265dd0_142265dd0
{
    char unk00[0xcc];
    uint8_t flags;
};

void FUN_142266990(Flags142265dd0_142265dd0* actor);

void FUN_142265dd0(Flags142265dd0_142265dd0* actor)
{
    if ((actor->flags & 0x10) != 0)
        FUN_142266990(actor);
    actor->flags |= 0x14;
}
}   // namespace f4m_142265dd0

// @f4 0x142265e10
namespace f4m_142265e10 {
namespace Scaleform {

class RefCountVImpl;

}

void FUN_14210ebf0(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void FUN_14210ec90(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            FUN_14210ebf0(p);
        if (pObject)
            FUN_14210ec90(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            FUN_14210ebf0(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    void BeginSolidFill(unsigned int rgba);
    void EndFill() throw();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
    char pad84[0xcc - 0x84];
    uint8_t States;                     // 0xcc
};

// src: PC_PDB_2019 0x142265e10
void DrawingContext::BeginSolidFill(unsigned int rgba)
{
    mFillStyle.Color = rgba;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    if (States & 0x10)
        EndFill();
    States |= 0x14;
}

}}
}   // namespace f4m_142265e10

// @f4 0x142265ec0
namespace f4m_142265ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38;
    uint8_t pad40[0x38];
    int32_t m78;
    uint8_t pad7c[0x50];
    unsigned char mcc;
};

struct Object2
{
    virtual void vf0();
    virtual unsigned char vf1();
    virtual void vf2();
    virtual int vf3();
    uint8_t pad8[0x8];
    void* m10;
    char pad18[0x14];
    float m2c;
};

struct StackObj40
{
    void* m0;
    float m8;
};

extern float DAT_142c54428;

extern "C" bool FUN_142268080(float, float, int, unsigned char, int, uint32_t, unsigned int, float);
extern "C" void FUN_1422681a0(void*, float, int, unsigned char, int, int, int, float);
extern "C" unsigned int FUN_142268720(void*);

void FUN_142265ec0(Object* apArg1, float apArg2, int apArg3, unsigned char apArg4, int apArg5, int apArg6, int apArg7, float apArg8)
{
    StackObj40 tmp;
    unsigned char hinting8 = apArg4;
    int rgba = apArg3;
    if ((rgba & 0xff000000) != 0)
    {
        float lineWidth;
        lineWidth = apArg2;
        if (0.0f >= apArg2)
        {
            lineWidth = DAT_142c54428;
        }
        if (!FUN_142268080(0.0f, lineWidth, rgba, hinting8, apArg5, apArg6, apArg7, apArg8))
        {
            if (apArg1->m38 != 0)
            {
                if (!apArg1->m38->vf1())
                {
                    apArg1->mcc |= -0x80;
                    if ((apArg1->mcc & 8) != 0)
                    {
                        Object2* __restrict shapes = apArg1->m38;
                        tmp.m0 = shapes->m10;
                        (&tmp.m8)[0] = shapes->m2c;
                        FUN_142268720(&tmp);
                        (&apArg1->mcc)[0] &= -9;
                    }
                    apArg1->mcc &= -2;
                }
            }
            FUN_1422681a0(apArg1, lineWidth, rgba, hinting8, apArg5, apArg6, apArg7, apArg8);
        }
        return;
    }
    if (apArg1->m38->vf3() != 0 && apArg1->m78)
    {
        if (0 != (&apArg1->m38)[0])
        {
            if (!apArg1->m38->vf1())
            {
                (&apArg1->mcc)[0] |= -0x80;
                if ((apArg1->mcc & 8) != 0)
                {
                    Object2* __restrict shapes = (&apArg1->m38)[0];
                    tmp.m0 = shapes->m10;
                    tmp.m8 = shapes->m2c;
                    FUN_142268720(&tmp);
                    (&apArg1->mcc)[0] &= -9;
                }
                (&apArg1->mcc)[0] &= -2;
            }
        }
        apArg1->mcc &= -3;
        apArg1->m78 = 0;
    }
}
}   // namespace f4m_142265ec0
