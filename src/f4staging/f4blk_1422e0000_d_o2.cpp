// src/f4staging/f4blk_1422e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422ed060
namespace f4m_1422ed060 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void FUN_142292a20(void*, void*);
void FUN_1422eaee0(void*, void*, void*);
void FUN_1422ec6f0(void*, void*, void*);
void* FUN_1423f2190(void*, void*);
void FUN_1423f3c80(void*, void*, void*, void*);

void FUN_1422ed060(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    FUN_1422eaee0(apArg1->m10, apArg2, apArg3);
    void* value2 = apArg1->m18;
    tmp.m18 = apArg1->m10->m20;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.m10 = 0;
    FUN_1423f3c80(value2, apArg2, apArg3, &tmp);
    if (tmp.m8 != 0)
    {
        void* value4 = apArg1->m10;
        void* result3 = FUN_1423f2190(apArg1->m18, tmp.m8);
        FUN_1422ec6f0(result3, value4, &tmp);
    }
    FUN_142292a20(tmp.m0, tmp.m8);
    DAT_146577eb0->vf12(tmp.m0);
}
}   // namespace f4m_1422ed060

// @f4 0x1422ed110
namespace f4m_1422ed110 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void FUN_142292a20(void*, void*);
void FUN_1422eaee0(void*, void*, void*);
void FUN_1422ec6f0(void*, void*, void*);
void* FUN_1423f2190(void*, void*);
void FUN_1423f3d30(void*, void*, void*, void*);

void FUN_1422ed110(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    FUN_1422eaee0(apArg1->m10, apArg2, apArg3);
    void* value2 = apArg1->m18;
    tmp.m18 = apArg1->m10->m20;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.m10 = 0;
    FUN_1423f3d30(value2, apArg2, apArg3, &tmp);
    if (tmp.m8 != 0)
    {
        void* value4 = apArg1->m10;
        void* result3 = FUN_1423f2190(apArg1->m18, tmp.m8);
        FUN_1422ec6f0(result3, value4, &tmp);
    }
    FUN_142292a20(tmp.m0, tmp.m8);
    DAT_146577eb0->vf12(tmp.m0);
}
}   // namespace f4m_1422ed110

// @f4 0x1422ed1c0
namespace f4m_1422ed1c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f3e80(void*);

void FUN_1422ed1c0(Object* apArg1)
{
    FUN_1423f3e80(apArg1->m18);
}
}   // namespace f4m_1422ed1c0

// @f4 0x1422ed270
namespace f4m_1422ed270 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f3fd0(void*);

void FUN_1422ed270(Object* apArg1)
{
    FUN_1423f3fd0(apArg1->m18);
}
}   // namespace f4m_1422ed270

// @f4 0x1422ed300
namespace f4m_1422ed300 {
extern void FUN_1422eaee0(uint64_t);
extern void FUN_1423f4130(uint64_t, uint64_t, uint64_t);

void FUN_1422ed300(int64_t argument1,uint64_t *argument2)
{
  FUN_1422eaee0((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  FUN_1423f4130((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  return;
}
}   // namespace f4m_1422ed300

// @f4 0x1422ed350
namespace f4m_1422ed350 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_1422eaee0(void*, void*, void*);
void FUN_1423f4130(void*, void*, void*);

void FUN_1422ed350(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1422eaee0(apArg1->m10, apArg2, apArg3);
    FUN_1423f4130(apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_1422ed350

// @f4 0x1422ed390
namespace f4m_1422ed390 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_1422eaee0(void*, void*, void*);
void FUN_1423f41c0(void*, void*, void*);

void FUN_1422ed390(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1422eaee0(apArg1->m10, apArg2, apArg3);
    FUN_1423f41c0(apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_1422ed390

// @f4 0x1422ed5f0
namespace f4m_1422ed5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f4250(void*);

void FUN_1422ed5f0(Object* apArg1)
{
    FUN_1423f4250(apArg1->m18);
}
}   // namespace f4m_1422ed5f0

// @f4 0x1422ed600
namespace f4m_1422ed600 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f43a0(void*);

void FUN_1422ed600(Object* apArg1)
{
    FUN_1423f43a0(apArg1->m18);
}
}   // namespace f4m_1422ed600

// @f4 0x1422ed6c0
namespace f4m_1422ed6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1421cfb40(void*);

void FUN_1422ed6c0(Object* apArg1)
{
    FUN_1421cfb40(apArg1->m18);
}
}   // namespace f4m_1422ed6c0

// @f4 0x1422ed6d0
namespace f4m_1422ed6d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f4460(void*);

void FUN_1422ed6d0(Object* apArg1)
{
    FUN_1423f4460(apArg1->m18);
}
}   // namespace f4m_1422ed6d0

// @f4 0x1422ed6e0
namespace f4m_1422ed6e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void FUN_142140f40(void*);

void FUN_1422ed6e0(Object* apArg1)
{
    FUN_142140f40(&apArg1->m18->m70);
}
}   // namespace f4m_1422ed6e0

// @f4 0x1422ed6f0
namespace f4m_1422ed6f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void FUN_142140f40(void*);

void FUN_1422ed6f0(Object* apArg1)
{
    FUN_142140f40(&apArg1->m70);
}
}   // namespace f4m_1422ed6f0

// @f4 0x1422ed700
namespace f4m_1422ed700 {
// Scaleform's text objects and their manager; the shared headers do not carry them yet.
namespace Scaleform
{
namespace GFx
{
// The display-object part of a drawable text: the slots below the two this unit uses.
class DrawTextBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
};

class DrawText : public DrawTextBase
{
public:
    virtual void SetDepth(int depth);   // vtable slot 37
    virtual int GetDepth();             // vtable slot 38
};

class DrawTextManager
{
public:
    void SwapDepths(DrawText* t1, DrawText* t2) const;
};
}
}

// src: PC_PDB_2019 0x1422ed700
void Scaleform::GFx::DrawTextManager::SwapDepths(Scaleform::GFx::DrawText* t1, Scaleform::GFx::DrawText* t2) const
{
    int const depth1 = t1->GetDepth();
    int const depth2 = t2->GetDepth();
    t2->SetDepth(depth1);
    t1->SetDepth(depth2);
}
}   // namespace f4m_1422ed700

// @f4 0x1422ed770
namespace f4m_1422ed770 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422ed770(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422ed770

// @f4 0x1422ed7b0
namespace f4m_1422ed7b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142ee8a80[];
void* FUN_1421fc420(void*, int, void*);

void* FUN_1422ed7b0(Object* apArg1)
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)apArg1->m38->m18) >= 0x10)
    {
        Object2* value = apArg1->m38;
        void* value2 = apArg1->m38->m18;
        void* value3 = apArg1->m38->m10;
        apArg1->m38->m10 = (Object3*)&apArg1->m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = FUN_1421fc420(&apArg1->m38->m10, 0x10, apArg1->m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m0 = DAT_142ee8a80;
        (&value6->m8)[0] = 0;
        return value6;
    }
    return 0;
}
}   // namespace f4m_1422ed7b0

// @f4 0x1422ed9f0
namespace f4m_1422ed9f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    void* m50; // +0x50
};

extern unsigned char DAT_142eb15d0[];
extern unsigned char DAT_142eb16c0[];
extern unsigned char DAT_142eb1770[];
extern unsigned char DAT_142eb1830[];
void FUN_14205ed20(void*);

void* FUN_1422ed9f0(Object* apArg1)
{
    FUN_14205ed20(apArg1);
    apArg1->m0 = DAT_142eb15d0;
    apArg1->m38 = DAT_142eb16c0;
    apArg1->m48 = DAT_142eb1770;
    apArg1->m50 = DAT_142eb1830;
    return apArg1;
}
}   // namespace f4m_1422ed9f0

// @f4 0x1422edba0
namespace f4m_1422edba0 {
struct RefCountedBlock_1422edba0
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Owner_1422edba0
{
    uint8_t unk00[0x10];
    RefCountedBlock_1422edba0* block10;
    uint8_t unk18[0x08];
    RefCountedBlock_1422edba0* block20;
};

struct Allocator_1422edba0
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
void FUN_14210ead0(void*);

void FUN_1422edba0(Owner_1422edba0* owner)
{
    RefCountedBlock_1422edba0* block20 = (RefCountedBlock_1422edba0*)((uintptr_t)owner->block20 & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block20->refCount) == 0)
        (*reinterpret_cast<Allocator_1422edba0**>(&DAT_146577eb0))->unk60(block20);

    RefCountedBlock_1422edba0* block10 = (RefCountedBlock_1422edba0*)((uintptr_t)owner->block10 & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block10->refCount) == 0)
        (*reinterpret_cast<Allocator_1422edba0**>(&DAT_146577eb0))->unk60(block10);

    FUN_14210ead0(owner);
}
}   // namespace f4m_1422edba0

// @f4 0x1422edc00
namespace f4m_1422edc00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142eba370[];
void FUN_14210ec90(void*);

void* FUN_1422edc00(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8);
    }
    apArg1->m0 = DAT_142eba370;
    return DAT_142eba370;
}
}   // namespace f4m_1422edc00

// @f4 0x1422edc60
namespace f4m_1422edc60 {
extern uint8_t DAT_142ee8a78;
extern void* DAT_142ee8920;
extern uint8_t DAT_142ee89c0;

void FUN_14210ecb0(void* object);
void* FUN_14210ec90(void*);
void FUN_14210ead0(void* object);

struct Interface_1422edc60
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28(int arg) = 0;
};

struct State_1422edc60
{
    void* unk00;                        
    void* unk08;                        
    Interface_1422edc60* unk10;         
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
};

void FUN_1422edc60(State_1422edc60* state)
{
    state->unk00 = &DAT_142ee8a78;
    state->unk10->unk28(0);

    void** slot = &state->unk30;
    *slot = &DAT_142ee8920;

    if (state->unk28)
        FUN_14210ecb0(state->unk28);
    if (state->unk20)
        FUN_14210ec90(state->unk20);
    if (state->unk18)
        FUN_14210ec90(state->unk18);

    state->unk00 = &DAT_142ee89c0;
    return FUN_14210ead0(state);
}
}   // namespace f4m_1422edc60

// @f4 0x1422edde0
namespace f4m_1422edde0 {
// src: PC_PDB_2019 0x1422edde0
namespace Scaleform
{
	class Unnamed_1422edde0;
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

	template class Ptr<Unnamed_1422edde0>;
}
}   // namespace f4m_1422edde0

// @f4 0x1422ede20
namespace f4m_1422ede20 {
// src: PC_PDB_2019 0x1422ede20
namespace Scaleform
{
	class Unnamed_1422ede20;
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

	template class Ptr<Unnamed_1422ede20>;
}
}   // namespace f4m_1422ede20

// @f4 0x1422ede60
namespace f4m_1422ede60 {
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

void* FUN_1422ede60(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_1422ede60

// @f4 0x1422eded0
namespace f4m_1422eded0 {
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

void* FUN_1422eded0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eded0

// @f4 0x1422edf10
namespace f4m_1422edf10 {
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

void* FUN_1422edf10(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edf10

// @f4 0x1422edf50
namespace f4m_1422edf50 {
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

void* FUN_1422edf50(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edf50

// @f4 0x1422edf90
namespace f4m_1422edf90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_1422edf90(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edf90

// @f4 0x1422edfe0
namespace f4m_1422edfe0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_1422edfe0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edfe0
