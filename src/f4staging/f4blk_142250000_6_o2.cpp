// src/f4staging/f4blk_142250000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142256070
namespace f4m_142256070 {
void FUN_1420c6790(void);

uint64_t* FUN_142256070(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142256070

// @f4 0x142256270
namespace f4m_142256270 {
struct Local_142257e00;
struct RefCounted_142257e00;

struct Object_142256270 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint32_t refCount;    
};

struct LookupResult_142256270 {
    void* unk00;                      
    Object_142256270* ptr;  
};

struct ConfigNode_142256270 {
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
    void* unk80;     
};

struct Owner_142256270 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    ConfigNode_142256270* unk28;    
};
void* FUN_14205fb80(Local_142257e00*,int,void*);
void FUN_1420d83e0(void* table, void* value);
void FUN_1421aca00(RefCounted_142257e00*);

int FUN_142256270(Owner_142256270* owner, const char* value)
{
    if (strcmp(value, "never") == 0)
        return 0;
    if (strcmp(value, "always") == 0)
        return 1;
    if (strcmp(value, "auto") == 0)
        return 2;

    LookupResult_142256270 result;
    ConfigNode_142256270* node = owner->unk28;
    void* table = node->unk80;
    void* found = FUN_14205fb80((Local_142257e00*)&result, 0x7d8, table);
    FUN_1420d83e0(table, found);
    Object_142256270* object = result.ptr;
    if (--object->refCount == 0)
        FUN_1421aca00((RefCounted_142257e00*)object);
    return 0;
}
}   // namespace f4m_142256270

// @f4 0x1422563b0
namespace f4m_1422563b0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VMAppDomain
			{
			public:
				bool IsEmpty() const;
			};

			class VM
			{
			public:
				bool RemoveAppDomain(VMAppDomain& appDomain);
			};

			struct Traits
			{
				uint8_t unk00[0x80];
				VM* pVM;  // 80
			};

			namespace Instances
			{
				namespace fl_display
				{
					class LoaderInfo
					{
					public:
						void VerifyAppDomain();
						VM& GetVM() const { return *pTraits->pVM; }

						uint8_t unk00[0x28];
						Traits* pTraits;          // 28
						uint8_t unk30[0x40];
						VMAppDomain* pAppDomain;  // 70
					};

					// src: PC_PDB_2019 0x1422563b0
					void LoaderInfo::VerifyAppDomain()
					{
						if (pAppDomain->IsEmpty())
							GetVM().RemoveAppDomain(*pAppDomain);
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422563b0

// @f4 0x142256400
namespace f4m_142256400 {
extern uint64_t FUN_1420ae1d0(void);
extern void FUN_1422a6e40(uint64_t, uint64_t, uint64_t);

void FUN_142256400(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  value1 = *(uint64_t *)(argument1 + 8);
  value2 = FUN_1420ae1d0();
  FUN_1422a6e40((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142256400

// @f4 0x1422564b0
namespace f4m_1422564b0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_accessibility { class AccessibilityProperties; } }

struct StringConst { char d[8]; };
extern StringConst DAT_142edc640;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject {
public:
    SPtr<fl_accessibility::AccessibilityProperties> accessibilityPropertiesGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_accessibility::AccessibilityProperties> DisplayObject::accessibilityPropertiesGet()
{
    SPtr<fl_accessibility::AccessibilityProperties> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142edc640);
    return result;
}

}}

}}}
}   // namespace f4m_1422564b0

// @f4 0x1422564f0
namespace f4m_1422564f0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_accessibility { class AccessibilityProperties; }
namespace fl_display {

class DisplayObject
{
public:
    void accessibilityPropertiesGet(SPtr<fl_accessibility::AccessibilityProperties>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::DisplayObject::accessibilityPropertiesGet() is not implemented"
void DisplayObject::accessibilityPropertiesGet(SPtr<fl_accessibility::AccessibilityProperties>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::DisplayObject::accessibilityPropertiesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422564f0

// @f4 0x142256520
namespace f4m_142256520 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_accessibility { class AccessibilityProperties; }
namespace fl_display {

class DisplayObject
{
public:
    void accessibilityPropertiesSet(const Value& result, fl_accessibility::AccessibilityProperties* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::DisplayObject::accessibilityPropertiesSet() is not implemented"
void DisplayObject::accessibilityPropertiesSet(const Value&, fl_accessibility::AccessibilityProperties*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::DisplayObject::accessibilityPropertiesSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142256520

// @f4 0x142256550
namespace f4m_142256550 {
void FUN_142256550(void*, unsigned* result)
{
    *result = 3;
}
}   // namespace f4m_142256550

// @f4 0x142256560
namespace f4m_142256560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142256580(void*, Object*);

void* FUN_142256560(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142256580(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256560

// @f4 0x142256580
namespace f4m_142256580 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    void* data;
    void* manager;
    void* lower;
    int refCount;
    void ReleaseNode();
    void Release()
    {
        if (--refCount == 0)
            ReleaseNode();
    }
};

class DisplayObjectBase {
public:
    char pad[0x6d];
    unsigned char avmIndex;
};

namespace AS3 {

class AvmBase {
public:
    virtual void slotA();
    char data[0x40];
};

class AvmSecondary {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
};

class AvmDisplayObjContainer : public AvmBase, public AvmSecondary {
public:
    void AddChild(DisplayObjectBase* child);
};

class AvmInterface {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual AvmSecondary* GetAvmSecondary();
};

class VM {
public:
    enum ErrorID { eNoError };
    class Error {
public:
        int id;
        ASStringNode* msg;
        Error(ErrorID errId, VM& vm) throw();
        ~Error()
        {
            msg->Release();
        }
    };
    void ThrowUninitializedError(const Error& err) throw();
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;
};

class Object {
public:
    virtual ~Object();
    char pad[0x20];
    Traits* pTraits;
};

template <class T>
struct SPtr {
    T* pObject;
};


namespace Instances {
namespace fl_display {

struct DisplayObject : Object {
    char pad2[0x28];
    void* pLoaderInfo;
    DisplayObjectBase* pDispObj;
    void* pReleaseProxy;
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
    virtual void CreateStageObject();
};

struct InteractiveObject : DisplayObject {
};

struct DisplayObjectContainer : InteractiveObject {
    void addChild(SPtr<DisplayObject>& result, DisplayObject* child);
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// Placeholders for callees the symbol map does not bind yet: VM::ThrowError and SPtr<DisplayObject>::SetPtr.
void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err) throw();
void FUN_1420d18b0(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>* ptr,
                   Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* obj);

// src: PC_PDB_2019 0x142256580
void DisplayObjectContainer::addChild(SPtr<DisplayObject>& result, DisplayObject* child)
{
    if (!child) {
        VM* vm = pTraits->pVM;
        vm->ThrowUninitializedError(VM::Error(static_cast<VM::ErrorID>(2007), *vm));
        return;
    }
    if (child == this) {
        VM* vm = pTraits->pVM;
        FUN_1420d83e0(vm, VM::Error(static_cast<VM::ErrorID>(2024), *vm));
        return;
    }
    DisplayObjectBase* parent = pDispObj;
    if (!child->pDispObj)
        child->CreateStageObject();
    DisplayObjectBase* childObj = child->pDispObj;
    AvmDisplayObjContainer* avm = parent ? static_cast<AvmDisplayObjContainer*>(
        reinterpret_cast<AvmInterface*>(reinterpret_cast<unsigned*>(parent) + parent->avmIndex)->GetAvmSecondary()) : 0;
    avm->AddChild(childObj);
    FUN_1420d18b0(&result, child);
}
}   // namespace f4m_142256580

// @f4 0x142256680
namespace f4m_142256680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142256580(void*, Object*);

void* FUN_142256680(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142256580(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256680

// @f4 0x1422566a0
namespace f4m_1422566a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142256580();

void FUN_1422566a0(void)
{
    FUN_142256580();
    return;
}
}   // namespace f4m_1422566a0

// @f4 0x1422566b0
namespace f4m_1422566b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422566d0(void*, Object*);

void* FUN_1422566b0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422566d0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422566b0

// @f4 0x142256850
namespace f4m_142256850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422566d0(void*, Object*);

void* FUN_142256850(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422566d0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256850

// @f4 0x142256870
namespace f4m_142256870 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1422566d0();

void FUN_142256870(void)
{
    FUN_1422566d0();
    return;
}
}   // namespace f4m_142256870

// @f4 0x142256880
namespace f4m_142256880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x30];
    Object6* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x128];
    int m128; // +0x128
};

void FUN_142225860(void*, void*, void*, void*, unsigned char, int, unsigned char);

void FUN_142256880(Object* apArg1, void* apArg2, Object5* apArg3, void* apArg4, unsigned char apArg5, int apArg6, unsigned char apArg7)
{
    FUN_142225860(apArg1, apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    if (apArg3->m0 == apArg1->m28->m80->m2d0->m2d0)
    {
        ++apArg1->m60->m128;
    }
}
}   // namespace f4m_142256880

// @f4 0x142256dd0
namespace f4m_142256dd0 {
extern double DAT_142c68008;

struct Holder_142256dd0 {
    uint8_t unk00[0x60];
    void* unk60;
};

double FUN_1421e5730(void* obj);

void FUN_142256dd0(Holder_142256dd0* self, double* out)
{
    double value = FUN_1421e5730(self->unk60);
    *out = value / DAT_142c68008;
}
}   // namespace f4m_142256dd0

// @f4 0x142256e00
namespace f4m_142256e00 {
namespace Scaleform { namespace GFx { class DisplayObjectBase { public: void SetAlpha(double); }; }}
struct Binding_142256e00 { unsigned char unknown[0x60]; Scaleform::GFx::DisplayObjectBase* target; };

void FUN_142256e00(Binding_142256e00* self, void*, double alpha)
{
    self->target->SetAlpha(alpha * 100.0);
}
}   // namespace f4m_142256e00

// @f4 0x142256e20
namespace f4m_142256e20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142256e40(void*, Object*);

void* FUN_142256e20(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142256e40(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256e20

// @f4 0x142256e40
namespace f4m_142256e40 {
struct Owner_142256e40 {
    uint64_t unk00[5];
    void* subObject;         
};

struct SubObject_142256e40 {
    uint64_t unk00[16];
    void* resolverInput;     
};

struct RefCounted_142256e40 {
    uint64_t unk00[4];
    uint32_t flags;          
    uint64_t unk24[30];
};

struct Slot_142256e40 {
    RefCounted_142256e40* object; 
};

void* FUN_1420a70a0(void* argument);
void* FUN_142080150(void* object);
void* FUN_1422a9070(void* object, void* found);
void FUN_1420c6790();
void FUN_1422aa970(void* object, void* value);

void FUN_142256e40(Owner_142256e40* owner, Slot_142256e40* slot)
{
    SubObject_142256e40* sub = (SubObject_142256e40*)owner->subObject;
    void* input = sub->resolverInput;
    void* found = FUN_1420a70a0(input);
    RefCounted_142256e40* resolved = (RefCounted_142256e40*)FUN_142080150(found);
    RefCounted_142256e40* replacement;
    if (resolved != 0) {
        replacement = (RefCounted_142256e40*)FUN_1422a9070(resolved, found);
    } else {
        replacement = 0;
    }

    RefCounted_142256e40* previous = slot->object;
    if (replacement != previous) {
        if (previous != 0) {
            if (((uintptr_t)previous & 1) != 0) {
                slot->object = (RefCounted_142256e40*)((uintptr_t)previous - 1);
            } else if ((previous->flags & 0x3fffff) != 0) {
                --previous->flags;
                FUN_1420c6790();
            }
        }
        slot->object = replacement;
    }
    FUN_1422aa970(slot->object, (void*)owner->unk00[14]);
}
}   // namespace f4m_142256e40
