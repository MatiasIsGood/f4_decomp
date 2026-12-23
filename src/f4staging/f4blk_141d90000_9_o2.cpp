// src/f4staging/f4blk_141d90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d99010
namespace f4m_141d99010 {
class TargetObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int32_t GetKind();

    uint8_t unk08[0xc];
    float value;
};

struct TargetHolder
{
    uint8_t unk00[0x360];
    TargetObject* target;
    uint8_t unk368[8];
    float defaultValue;

    float FUN_141d99010();
};

float TargetHolder::FUN_141d99010()
{
    float result = defaultValue;
    if (target && target->GetKind() == 3)
    {
        result = target->value;
    }
    return result;
}
}   // namespace f4m_141d99010

// @f4 0x141d99080
namespace f4m_141d99080 {
// Fallout 4 x64: FUN_141d99080 = bhkCharacterController::SetShapeType (94 bytes)
// src: PDB 1.10.155 bhkCharacterController::SetShapeType

// hkVector4f: 4-component vector from hkmath.  src: PDB 1.10.155
struct hkVector4f {
    float x, y, z, w;
};

// SHAPE_TYPES enum of the character controller.  src: PDB 1.10.155
typedef int SHAPE_TYPES;

// hknpShape: physics shape object.  src: PDB 1.10.155
struct hknpShape;

// hkRefPtr<hknpShape>: reference-counted shape pointer.  src: PDB 1.10.155
struct hkRefPtr {
    hknpShape* m_pntr;
};

// The virtual interface of the character controller: only the slots the
// function reaches are named; the rest pad the table.  src: PDB 1.10.155
struct bhkCharacterController_vtbl {
    virtual void Reserved00() {}  // 0x000
    virtual void Reserved01() {}
    virtual void Reserved02() {}
    virtual void Reserved03() {}
    virtual void Reserved04() {}
    virtual void Reserved05() {}
    virtual void Reserved06() {}
    virtual void Reserved07() {}
    virtual void Reserved08() {}
    virtual void Reserved09() {}
    virtual void Reserved10() {}
    virtual void Reserved11() {}
    virtual void Reserved12() {}
    virtual void Reserved13() {}
    virtual void Reserved14() {}
    virtual void Reserved15() {}
    virtual void Reserved16() {}
    virtual void Reserved17() {}
    virtual void Reserved18() {}
    virtual void Reserved19() {}
    virtual void Reserved20() {}
    virtual void Reserved21() {}
    virtual void Reserved22() {}
    virtual void Reserved23() {}
    virtual void Reserved24() {}
    virtual void Reserved25() {}
    virtual void Reserved26() {}
    virtual void Reserved27() {}
    virtual void Reserved28() {}
    virtual void Reserved29() {}
    virtual void Reserved30() {}
    virtual void Reserved31() {}
    virtual void Reserved32() {}
    virtual void Reserved33() {}
    virtual void Reserved34() {}
    virtual void Reserved35() {}
    virtual void Reserved36() {}
    virtual void Reserved37() {}
    virtual void Reserved38() {}
    virtual void Reserved39() {}
    virtual void Reserved40() {}
    virtual void Reserved41() {}
    virtual void Reserved42() {}
    virtual void Reserved43() {}
    virtual void Reserved44() {}
    virtual void Reserved45() {}
    virtual void Reserved46() {}
    virtual void Reserved47() {}
    virtual void Reserved48() {}
    virtual void Reserved49() {}
    virtual void Reserved50() {}
    virtual void GetPositionImpl(hkVector4f* apOut, bool abExtra) {}  // 0x198 (slot 51)
    virtual void Reserved52() {}
    virtual void Reserved53() {}
    virtual void Reserved54() {}
    virtual void Reserved55() {}
    virtual void Reserved56() {}
    virtual void Reserved57() {}
    virtual void Reserved58() {}
    virtual void Reserved59() {}
    virtual void Reserved60() {}
    virtual void Reserved61() {}
    virtual void Reserved62() {}
    virtual void Reserved63() {}
    virtual void Reserved64() {}
    virtual void Reserved65() {}
    virtual void Reserved66() {}
    virtual void SetShapeImpl(hknpShape* apShape, hkVector4f* apPos) {}  // 0x218 (slot 67)
};

// bhkCharacterController key members from PDB 1.10.155
struct bhkCharacterController : bhkCharacterController_vtbl {
    char pad_0x0[0x34c];                // padding from vtable end (8) to eShapeType (0x354)
    unsigned int eShapeType;            // 0x354
    unsigned int eSizedShapeType;       // 0x358
    hkRefPtr spShapes[2];               // 0x360
    // GetShape is a non-virtual member reached directly
    hknpShape* GetShape();
};

// bhkCharacterController::GetShape  (0x14082c130)
__int64 FUN_14082c130(__int64);

// bhkCharacterController::SetShapeType  // src: PDB 1.10.155
void FUN_141d99080(bhkCharacterController* controller, SHAPE_TYPES aeType)
{
    if (controller->eShapeType != aeType && aeType < 2 && controller->spShapes[aeType].m_pntr != nullptr) {
        controller->eShapeType = aeType;

        hkVector4f hkpos;
        controller->GetPositionImpl(&hkpos, false);

        hknpShape* shape = (hknpShape*)FUN_14082c130((__int64)controller);
        controller->SetShapeImpl(shape, &hkpos);
    }
}
}   // namespace f4m_141d99080

// @f4 0x141d99390
namespace f4m_141d99390 {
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
};


void FUN_141d99390(Object* apArg1)
{
    apArg1->vf40();
}
}   // namespace f4m_141d99390

// @f4 0x141d993a0
namespace f4m_141d993a0 {
struct FUN_141d993a0_Object;

typedef void (*FUN_141d993a0_Method208)(FUN_141d993a0_Object* self, uint32_t* out);
typedef void* (*FUN_141d993a0_Method210)(FUN_141d993a0_Object* self);

struct FUN_141d993a0_VTable {
    uint8_t unk000[0x208];
    FUN_141d993a0_Method208 method208;
    FUN_141d993a0_Method210 method210;
};

struct FUN_141d993a0_Object {
    FUN_141d993a0_VTable* vtable;
};

extern "C" bool FUN_141d993a0(FUN_141d993a0_Object* self)
{
    uint32_t value;
    self->vtable->method208(self, &value);
    if (value != 0x7FFFFFFF) {
        void* result = self->vtable->method210(self);
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x72) == 0x10) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141d993a0

// @f4 0x141d99710
namespace f4m_141d99710 {
struct Info_141d99710
{
	char pad00[0x60];
	void* handle;               // 0x60
};

struct Result_141d99710
{
	void* data;
};

void* FUN_141d9b700(uint32_t id, void* handle, Result_141d99710* result) throw();

class Object_141d99710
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
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual Info_141d99710* GetInfo();
	virtual void GetResult(Result_141d99710* result);

	void* FUN_141d99710(uint32_t id);
};

void* Object_141d99710::FUN_141d99710(uint32_t id)
{
	void* handle = GetInfo() ? GetInfo()->handle : 0;
	Result_141d99710 result;
	GetResult(&result);
	if (handle)
		return FUN_141d9b700(id, handle, &result);
	return 0;
}
}   // namespace f4m_141d99710

// @f4 0x141d99810
namespace f4m_141d99810 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt37CToBF800000(uint32_t* fields) {
    fields[223] = 0xbf800000;
}
}   // namespace f4m_141d99810
