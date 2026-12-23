// src/f4staging/f4blk_142160000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1421674e0
namespace f4m_1421674e0 {
void FUN_142065d50(void* self, void* arg);

struct Node_1421674e0
{
    uint64_t flags;   
    uint64_t unk08;   
};

Node_1421674e0* FUN_1421674e0(Node_1421674e0* self, void* arg, uint64_t flags)
{
    self->flags = flags | 2;
    FUN_142065d50((char*)self + 0x10, arg);
    return self;
}
}   // namespace f4m_1421674e0

// @f4 0x142167510
namespace f4m_142167510 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ebfeb0[];
void FUN_142064560(void*);

void* FUN_142167510(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ebfeb0;
    apArg1->m78 = 0xc;
    return apArg1;
}
}   // namespace f4m_142167510

// @f4 0x142167540
namespace f4m_142167540 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebff10[];
void FUN_14205f840(void*);

void* FUN_142167540(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ebff10;
    return apArg1;
}
}   // namespace f4m_142167540

// @f4 0x142167570
namespace f4m_142167570 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ebfe30[];
void FUN_14205ef80(void*);

void* FUN_142167570(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ebfe30;
    apArg1->m78 = 0xc;
    return apArg1;
}
}   // namespace f4m_142167570

// @f4 0x1421675a0
namespace f4m_1421675a0 {
struct Object_1421675a0;

struct Sub_1421675a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;      
    uint32_t unk1c;
    uint32_t flags;         
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Sub_1421675a0* unk40;
    Sub_1421675a0* unk48;
};

struct Inner_1421675a0
{
    uint64_t unk00;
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
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
};

struct Holder_1421675a0
{
    uint64_t unk00;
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
    Inner_1421675a0* unk80;
};

struct Object_1421675a0
{
    void* vtable;              
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Sub_1421675a0* unk40;
    Sub_1421675a0* unk48;
};

extern void* DAT_142ebfd90;

void FUN_142060270(Object_1421675a0* object, Holder_1421675a0* holder);

Object_1421675a0* FUN_1421675a0(Object_1421675a0* object, Holder_1421675a0* holder)
{
    FUN_142060270(object, holder);
    object->vtable = &DAT_142ebfd90;

    Sub_1421675a0* sub = *(Sub_1421675a0**)((uint8_t*)object + 0x28);
    Inner_1421675a0* inner = *(Inner_1421675a0**)((uint8_t*)sub + 0x80);
    uint8_t* base = *(uint8_t**)((uint8_t*)inner + 0x10);
    Sub_1421675a0* target = (Sub_1421675a0*)(*(uint8_t**)(base + 0x208) + 0x40);
    object->unk40 = target;
    ++target->refCount;

    Sub_1421675a0* other = *(Sub_1421675a0**)((uint8_t*)holder->unk80 + 0x1a8);
    object->unk48 = other;
    if (other != 0)
    {
        uint32_t flags = other->flags;
        ++flags;
        flags &= 0x8fbfffff;
        other->flags = flags;
    }

    return object;
}
}   // namespace f4m_1421675a0

// @f4 0x142167620
namespace f4m_142167620 {
extern uint8_t DAT_142ebfd90[];
extern void FUN_142060270(void);

uint64_t * FUN_142167620(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t argument4)
{
  int *value1;
  int64_t value2;

  FUN_142060270();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebfd90);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument4;
  if (argument4 != 0) {
    *(uint32_t *)(argument4 + 0x20) = *(int *)(argument4 + 0x20) + 1U & 0x8fbfffff;
  }
  return argument1;
}
}   // namespace f4m_142167620

// @f4 0x142167680
namespace f4m_142167680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0e80[];
void FUN_142064560(void*);

void* FUN_142167680(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0e80;
    return apArg1;
}
}   // namespace f4m_142167680

// @f4 0x1421676b0
namespace f4m_1421676b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0ee0[];
void FUN_142064560(void*);

void* FUN_1421676b0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0ee0;
    return apArg1;
}
}   // namespace f4m_1421676b0

// @f4 0x1421676e0
namespace f4m_1421676e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0980[];
void FUN_142064560(void*);

void* FUN_1421676e0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0980;
    return apArg1;
}
}   // namespace f4m_1421676e0

// @f4 0x142167710
namespace f4m_142167710 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec09e0[];
void FUN_14205f840(void*);

void* FUN_142167710(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec09e0;
    return apArg1;
}
}   // namespace f4m_142167710

// @f4 0x142167740
namespace f4m_142167740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0900[];
void FUN_14205ef80(void*);

void* FUN_142167740(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec0900;
    return apArg1;
}
}   // namespace f4m_142167740

// @f4 0x142167770
namespace f4m_142167770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

extern unsigned char DAT_142ec0860[];
void FUN_142060270(void*);
void FUN_142122ec0(void*);

void* FUN_142167770(Object* apArg1)
{
    FUN_142060270(apArg1);
    apArg1->m40 = 0;
    apArg1->m48 = 0xffffffff;
    apArg1->m0 = DAT_142ec0860;
    apArg1->m4c = 0;
    FUN_142122ec0(&apArg1->m50);
    apArg1->m58 = 0;
    apArg1->m5c = 0;
    apArg1->m60 = 0x800;
    apArg1->m64 = 0;
    return apArg1;
}
}   // namespace f4m_142167770

// @f4 0x1421677d0
namespace f4m_1421677d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0f40[];
void FUN_142064560(void*);

void* FUN_1421677d0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0f40;
    return apArg1;
}
}   // namespace f4m_1421677d0

// @f4 0x142167830
namespace f4m_142167830 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec0730[];
void FUN_142064560(void*);

void* FUN_142167830(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0730;
    apArg1->m78 = 5;
    return apArg1;
}
}   // namespace f4m_142167830

// @f4 0x142167860
namespace f4m_142167860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0790[];
void FUN_14205f840(void*);

void* FUN_142167860(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec0790;
    return apArg1;
}
}   // namespace f4m_142167860

// @f4 0x142167890
namespace f4m_142167890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec06b0[];
void FUN_14205ef80(void*);

void* FUN_142167890(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec06b0;
    apArg1->m78 = 5;
    return apArg1;
}
}   // namespace f4m_142167890

// @f4 0x1421678c0
namespace f4m_1421678c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0fa0[];
void FUN_142064560(void*);

void* FUN_1421678c0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0fa0;
    return apArg1;
}
}   // namespace f4m_1421678c0

// @f4 0x1421678f0
namespace f4m_1421678f0 {
extern uint8_t DAT_142ebde80[];
extern uint8_t DAT_142ebdeb0[];
extern uint8_t DAT_142ebf0f0[];
extern uint8_t DAT_1438695d0[];
extern void FUN_14205ef80(uint64_t, uint64_t, uint64_t);
extern void FUN_1420797a0(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_1421678f0(uint64_t *argument1,uint64_t argument2)
{
  uint8_t **value1;
  int64_t value2;

  FUN_14205ef80((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(DAT_142ebdeb0));
  *(uint32_t *)(argument1 + 0xf) = 9;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf0f0);
  value1 = (uint8_t **)DAT_1438695d0;
  value2 = 3;
  do {
    FUN_1420797a0((uint64_t)(argument1), (uint64_t)(DAT_142ebde80), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return argument1;
}
}   // namespace f4m_1421678f0

// @f4 0x142167960
namespace f4m_142167960 {
extern uint8_t DAT_142ebc7d0[];
extern uint8_t DAT_142ebde80[];
extern uint8_t DAT_142ebdee0[];
extern uint8_t DAT_142ebf270[];
extern void FUN_14205ef80(uint64_t, uint64_t, uint64_t);
extern void FUN_1420797a0(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_142167960(uint64_t *argument1,uint64_t argument2)
{
  FUN_14205ef80((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(DAT_142ebdee0));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf270);
  *(uint32_t *)(argument1 + 0xf) = 9;
  FUN_1420797a0((uint64_t)(argument1), (uint64_t)(DAT_142ebde80), (uint64_t)(DAT_142ebc7d0));
  return argument1;
}
}   // namespace f4m_142167960

// @f4 0x1421679b0
namespace f4m_1421679b0 {
struct ConstructedObject_1421679b0
{
    void* vtable;                 
    uint8_t unk08[0x48 - 0x08];
    void* unk48;                  
};

void FUN_142166240(ConstructedObject_1421679b0* object);

extern char DAT_142ebef70;

ConstructedObject_1421679b0* FUN_1421679b0(ConstructedObject_1421679b0* object, void* arg2, void* arg3)
{
    FUN_142166240(object);
    object->vtable = &DAT_142ebef70;
    object->unk48 = arg3;
    return object;
}
}   // namespace f4m_1421679b0

// @f4 0x1421679f0
namespace f4m_1421679f0 {
uint8_t * FUN_1421679f0(uint8_t *self,double a1,double a2)
{
    double v1;
    double v2;
    double v3;

    v3 = a1 + a2;
    *(double *)(self + 0x28) = a2;
    v1 = floor(v3 / 3600000.0);
    v1 = fmod(v1,24.0);
    if (0.0 > v1) {
        v1 = v1 + 24.0;
    }
    *(double *)self = v1;
    v1 = floor(v3 / 60000.0);
    v1 = fmod(v1,60.0);
    if (0.0 > v1) {
        v1 = v1 + 60.0;
    }
    *(double *)(self + 8) = v1;
    v1 = floor(v3 / 1000.0);
    v2 = fmod(v1,60.0);
    v1 = v2;
    if (0.0 > v2) {
        v1 = v2 + 60.0;
    }
    *(double *)(self + 0x10) = v1;
    if (0.0 > v2) {
        v2 = v2 + 60.0;
    }
    *(double *)(self + 0x18) = v2;
    v3 = floor(v3 / 86400000.0);
    *(double *)(self + 0x20) = v3;
    return self;
}
}   // namespace f4m_1421679f0

// @f4 0x142167af0
namespace f4m_142167af0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1000[];
void FUN_142064560(void*);

void* FUN_142167af0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec1000;
    return apArg1;
}
}   // namespace f4m_142167af0

// @f4 0x142167b20
namespace f4m_142167b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1060[];
void FUN_142064560(void*);

void* FUN_142167b20(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec1060;
    return apArg1;
}
}   // namespace f4m_142167b20

// @f4 0x142167b50
namespace f4m_142167b50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1120[];
void FUN_142064560(void*);

void* FUN_142167b50(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec1120;
    return apArg1;
}
}   // namespace f4m_142167b50

// @f4 0x142167b80
namespace f4m_142167b80 {
extern uint8_t DAT_142ec3070[];
extern void FUN_1420646d0(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_142167b80(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_1420646d0((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(0));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec3070);
  argument1[0x1a] = argument2;
  if (argument2 != 0) {
    *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  }
  argument1[0xe] = argument1[0xe] | 0x10;
  argument1[0x1b] = argument4;
  return argument1;
}
}   // namespace f4m_142167b80

// @f4 0x142167bf0
namespace f4m_142167bf0 {
namespace Scaleform
{
	struct ArrayDefaultPolicy;

	// src: symbol map
	template <class T, int SID, class Policy>
	class ArrayDH
	{
	public:
		char pad00[0x20];
	};

	namespace GFx
	{
		namespace AS3
		{
			class Value;
			class Object_142167bf0;

			typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

			namespace Classes
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UserDefined
				class UserDefined;
			}

			struct CheckResult_142167bf0
			{
				bool result;
			};

			struct CallFrame_142167bf0
			{
				char             pad00[8];
				unsigned __int64 scopeStackBase;
				char             pad10[0x78];
			};

			template <class T, int PageShift>
			class Object2_142167bf0
			{
			public:
				unsigned __int64 GetSize() const { return size; }

				T& At(unsigned __int64 aIndex)
				{
					return pages[aIndex >> PageShift][aIndex & ((1 << PageShift) - 1)];
				}

				T& Back() { return At(GetSize() - 1); }

				unsigned __int64 size;
				unsigned __int64 pageCount;
				unsigned __int64 maxPages;
				T**              pages;
			};

			class VM_142167bf0
			{
			public:
				CallFrame_142167bf0& GetCurrentCallFrame() { return callStack.Back(); }

				char                                         pad00[0x88];
				ValueArrayDH                                 scopeStack;
				char                                         padA8[0x48];
				Object2_142167bf0<CallFrame_142167bf0, 6> callStack;
			};

			// src: PC_PDB_2019 Scaleform::GFx::AS3::Traits
			class Traits
			{
				friend class Classes::UserDefined;

			public:
				VM_142167bf0& GetVM() const { return *pVM; }

				char pad00[0x80];
				VM_142167bf0*  pVM;

			private:
				// src: PC_PDB_2019 0x1420d61f0
				void StoreScopeStack(unsigned __int64 aBaseIndex, const ValueArrayDH& arScopeStack);
			};

			namespace ClassTraits
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::ClassTraits::Traits
				class Traits
				{
				public:
					virtual void unk00();
					virtual void unk08();
					virtual void unk10();
					virtual void unk18();
					virtual void unk20();
					virtual void unk28();
					virtual void unk30();
					virtual void unk38();
					virtual CheckResult_142167bf0 unk40(Object_142167bf0& arObject);
				};

				// src: PC_PDB_2019 Scaleform::GFx::AS3::ClassTraits::UserDefined
				class UserDefined : public Traits
				{
				};
			}

			class Object_142167bf0
			{
			public:
				AS3::Traits& GetTraits() const { return *traits; }

				void**       vtable;
				char         pad08[0x20];
				AS3::Traits* traits;
				char         pad30[0x20];
			};

			namespace Classes
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UDBase
				class UDBase : public Object_142167bf0
				{
				public:
					// src: PC_PDB_2019 0x1420647b0
					UDBase(ClassTraits::Traits& t);
				};

				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UserDefined
				class UserDefined : public UDBase
				{
				public:
					UserDefined(ClassTraits::UserDefined& t);
				};
			}
		}
	}
}

extern void* DAT_142ec30d0;

// src: PC_PDB_2019 0x142167bf0
Scaleform::GFx::AS3::Classes::UserDefined::UserDefined(Scaleform::GFx::AS3::ClassTraits::UserDefined& t) : UDBase(t)
{
	vtable = &DAT_142ec30d0;
	if (t.unk40(*this).result) {
		GetTraits().StoreScopeStack(
			GetTraits().GetVM().callStack.GetSize() == 0 ? 0 : GetTraits().GetVM().GetCurrentCallFrame().scopeStackBase,
			GetTraits().GetVM().scopeStack);
	}
}
}   // namespace f4m_142167bf0

// @f4 0x142167e00
namespace f4m_142167e00 {
extern uint8_t DAT_142ebde80[];
extern uint8_t DAT_142ebdeb0[];
extern uint8_t DAT_142ebf1f0[];
extern uint8_t DAT_1438696f0[];
extern void FUN_14205ef80(uint64_t, uint64_t, uint64_t);
extern void FUN_1420797a0(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_142167e00(uint64_t *argument1,uint64_t argument2)
{
  uint8_t **value1;
  int64_t value2;

  FUN_14205ef80((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(DAT_142ebdeb0));
  *(uint32_t *)(argument1 + 0xf) = 9;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf1f0);
  value1 = (uint8_t **)DAT_1438696f0;
  value2 = 3;
  do {
    FUN_1420797a0((uint64_t)(argument1), (uint64_t)(DAT_142ebde80), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return argument1;
}
}   // namespace f4m_142167e00

// @f4 0x142167f10
namespace f4m_142167f10 {
uint32_t * FUN_142167f10(uint32_t *argument1,int64_t argument2)
{
  *argument1 = 0xb;
  *(uint64_t *)(argument1 + 2) = 0;
  *(int64_t *)(argument1 + 4) = argument2;
  if (argument2 != 0) {
    *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  }
  return argument1;
}
}   // namespace f4m_142167f10

// @f4 0x142167f40
namespace f4m_142167f40 {
uint32_t * FUN_142167f40(uint32_t *argument1,int64_t argument2)
{
  *argument1 = 0xf;
  *(uint64_t *)(argument1 + 2) = 0;
  *(int64_t *)(argument1 + 4) = argument2;
  if (argument2 != 0) {
    *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  }
  return argument1;
}
}   // namespace f4m_142167f40

// @f4 0x142167f70
namespace f4m_142167f70 {
// src: PC_PDB_2019 0x142167f70 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct Scaleform_GFx_AS3_Value_Extra
{
    Scaleform_GFx_AS3_Value_Extra() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct Scaleform_GFx_AS3_Value_VU
{
    Scaleform_GFx_AS3_Value_VU(uint32_t aunk00) : unk00(aunk00) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0xc];
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value
{
public:
    Value(unsigned __int64);

    unsigned long Flags;   // 00
    Scaleform_GFx_AS3_Value_Extra Bonus;   // 08 Scaleform::GFx::AS3::Value::Extra
    Scaleform_GFx_AS3_Value_VU value;   // 10 Scaleform::GFx::AS3::Value::VU
};
}
}
}


Scaleform::GFx::AS3::Value::Value(unsigned __int64 v)
    : Flags((unsigned long)0x3), Bonus(), value((uint32_t)v)
{
}
}   // namespace f4m_142167f70

// @f4 0x142167f90
namespace f4m_142167f90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142ebf8b8[];

Object* FUN_142167f90(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142ebf8b8;
    return apArg1;
}
}   // namespace f4m_142167f90

// @f4 0x142167fb0
namespace f4m_142167fb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec10c0[];
void FUN_142064560(void*);

void* FUN_142167fb0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec10c0;
    return apArg1;
}
}   // namespace f4m_142167fb0

// @f4 0x142167fe0
namespace f4m_142167fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec1b90[];
void FUN_142064560(void*);

void* FUN_142167fe0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec1b90;
    apArg1->m78 = 0xd;
    return apArg1;
}
}   // namespace f4m_142167fe0
