// src/f4staging/f4blk_141430000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14143b010
namespace f4m_14143b010 {
void FUN_141417e70(void* apThis);

void* FUN_14143b010(void* apThis)
{
	FUN_141417e70(apThis);
	return apThis;
}
}   // namespace f4m_14143b010

// @f4 0x14143b030
namespace f4m_14143b030 {
void FUN_1414180a0(void* apThis);

void* FUN_14143b030(void* apThis)
{
	FUN_1414180a0(apThis);
	return apThis;
}
}   // namespace f4m_14143b030

// @f4 0x14143b050
namespace f4m_14143b050 {
void FUN_141418500(void* apThis);

void* FUN_14143b050(void* apThis)
{
	FUN_141418500(apThis);
	return apThis;
}
}   // namespace f4m_14143b050

// @f4 0x14143b070
namespace f4m_14143b070 {
void FUN_1426f0fb0(void*);
void FUN_1426f0960(void*);

void* FUN_14143b070(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    FUN_1426f0fb0(apArg1);
    FUN_1426f0960(apArg2);
    return apArg1;
}
}   // namespace f4m_14143b070

// @f4 0x14143b0b0
namespace f4m_14143b0b0 {
void FUN_1426f0fb0(void*);
void FUN_1426f0960(void*);

void* FUN_14143b0b0(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    FUN_1426f0fb0(apArg1);
    FUN_1426f0960(apArg2);
    return apArg1;
}
}   // namespace f4m_14143b0b0

// @f4 0x14143b0f0
namespace f4m_14143b0f0 {
void FUN_1426f0fb0(void*);
void FUN_1426f0960(void*);

void* FUN_14143b0f0(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    FUN_1426f0fb0(apArg1);
    FUN_1426f0960(apArg2);
    return apArg1;
}
}   // namespace f4m_14143b0f0

// @f4 0x14143b130
namespace f4m_14143b130 {
extern "C" {
    void FUN_1412d2cd0();
    void FUN_1412ce4c0(void* param_rcx, void* param_rdx, uint8_t param_r8b);
    extern uint64_t DAT_145adc8f8;
}

void FUN_14143b130(void* param_rcx)
{
    void* param_rdx = (void*)FUN_1412d2cd0;
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    uint8_t param_r8b = 1;

    FUN_1412ce4c0(param_rcx_adj, param_rdx, param_r8b);
    DAT_145adc8f8 = 0;
}
}   // namespace f4m_14143b130

// @f4 0x14143b180
namespace f4m_14143b180 {
// Does nothing (an empty override or callback).
void FUN_14143b180()
{
}
}   // namespace f4m_14143b180

// @f4 0x14143b190
namespace f4m_14143b190 {
struct ScriptObjectRef_14143b190 {
    void* obj;
};

struct HandlePolicy_14143b190 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_14143b190* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14143b190* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14143b190(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x68)
void* UnpackScriptForm_14143b190(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14143b190(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x68u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x68u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b190

// @f4 0x14143b250
namespace f4m_14143b250 {
struct ScriptObjectRef_14143b250 {
    void* obj;
};

struct HandlePolicy_14143b250 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_14143b250* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14143b250* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14143b250(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x87)
void* UnpackScriptForm_14143b250(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14143b250(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x87u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x87u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b250

// @f4 0x14143b310
namespace f4m_14143b310 {
struct ScriptObjectRef_14143b310 {
    void* obj;
};

struct HandlePolicy_14143b310 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_14143b310* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14143b310* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14143b310(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x90)
void* UnpackScriptForm_14143b310(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14143b310(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x90u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x90u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b310

// @f4 0x14143b3d0
namespace f4m_14143b3d0 {
struct ScriptObjectRef_14143b3d0 {
    void* obj;
};

struct HandlePolicy_14143b3d0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_14143b3d0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14143b3d0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14143b3d0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4e)
void* UnpackScriptForm_14143b3d0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14143b3d0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x4eu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x4eu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b3d0

// @f4 0x14143b490
namespace f4m_14143b490 {
struct IHandler {
    virtual bool Unk00();
    virtual bool Accept(int id, void* data);
    virtual bool Unk10();
    virtual bool Attach(void* data);
    virtual bool Unk20();
    virtual bool Unk28();
    virtual bool Unk30();
    virtual bool Unk38();
    virtual bool Unk40();
    virtual bool Unk48();
    virtual bool Unk50();
    virtual bool Unk58();
    virtual int Commit(int id, void* data);
};

extern IHandler* DAT_14671e578;
extern int FUN_1404de1a0(void* self);
extern void** FUN_1426ef0f0(void* self);
extern void* FUN_1426ec110(void* self);

int FUN_14143b490(void* self)
{
    bool ok = FUN_1404de1a0(self) == 1;
    if (!ok)
        goto done;
    {
        void* data = *FUN_1426ef0f0(self);
        if (!ok || !data)
            goto done;
        if (!DAT_14671e578->Accept(0x62, FUN_1426ec110(data)))
            goto fail;
        void* again = *FUN_1426ef0f0(self);
        if (!again)
            goto fail;
        void* handle = FUN_1426ec110(again);
        if (DAT_14671e578->Attach(handle))
            return DAT_14671e578->Commit(0x62, handle);
    }
fail:
    return 0;
done:
    return 0;
}
}   // namespace f4m_14143b490

// @f4 0x14143b550
namespace f4m_14143b550 {
struct ScriptObjectRef_14143b550 {
    void* obj;
};

struct HandlePolicy_14143b550 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_14143b550* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14143b550* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14143b550(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4)
void* UnpackScriptForm_14143b550(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14143b550(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x4u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x4u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b550

// @f4 0x14143b610
namespace f4m_14143b610 {
// BSScript::TypeTraits<TESForm const *>::ExtractFromVariable  // src: PDB 1.10.155
struct BSScriptVariable
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject
{
};

struct ObjectReference
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 DAT_14671e578;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int FUN_1404de1a0(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* FUN_1426ef0f0(BSScriptVariable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 FUN_1426ec110(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

const void* FUN_14143b610(BSScriptVariable* akVar, void* arVM)
{
    const void* result = nullptr;
    bool isObject = FUN_1404de1a0(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = FUN_1426ef0f0(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)DAT_14671e578;
            unsigned __int64 handle = FUN_1426ec110(object);
            if (vtable->HandleIsType((void*)DAT_14671e578, 0, handle))
            {
                object = FUN_1426ef0f0(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = FUN_1426ec110(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                            ->IsHandleLoaded((void*)DAT_14671e578, handle))
                    {
                        result = ((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                                     ->GetObjectForHandle((void*)DAT_14671e578, 0, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b610

// @f4 0x14143b6d0
namespace f4m_14143b6d0 {
struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class U>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace GameScript {
class FormOrInventoryObj {
public:
    FormOrInventoryObj();
    FormOrInventoryObj(unsigned __int64 handle);
    void* pFormOrContainer;
    unsigned short usUniqueID;
};
}

namespace BSScript {

class Object {
public:
    unsigned __int64 GetHandle() const;
};

class TypeInfo {
public:
    enum RawType { ObjectType = 1 };
    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
};

class IVirtualMachine;

static __forceinline bool IsObjectType(const Variable& var)
{
    return var.VarType.GetRawType() == TypeInfo::ObjectType;
}

template<class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& aVar, IVirtualMachine& arVM);
};

struct HandlePolicy {
    void** vftable;
};

}

extern "C" unsigned __int64 DAT_14671e578;

// src: PC_PDB_2019 0x14143b6d0
GameScript::FormOrInventoryObj BSScript::TypeTraits<GameScript::FormOrInventoryObj>::ExtractFromVariable(BSScript::Variable const& aVar, BSScript::IVirtualMachine& arVM)
{
    GameScript::FormOrInventoryObj result;
    bool isObject = IsObjectType(aVar);
    if (isObject & isObject) {
        BSScript::Object* object = aVar.AsObjectReference().ptr;
        if (object) {
            BSScript::HandlePolicy* policy = (BSScript::HandlePolicy*)DAT_14671e578;
            void** vtable = policy->vftable;
            unsigned __int64 handle = object->GetHandle();
            typedef bool (__fastcall *HandleIsTypeFn)(BSScript::HandlePolicy*, unsigned int, unsigned __int64);
            bool valid = ((HandleIsTypeFn)vtable[1])((BSScript::HandlePolicy*)DAT_14671e578, 0, handle);
            if (valid) {
                object = aVar.AsObjectReference().ptr;
                if (object) {
                    unsigned __int64 objectHandle = object->GetHandle();
                    result = GameScript::FormOrInventoryObj(objectHandle);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b6d0

// @f4 0x14143b780
namespace f4m_14143b780 {
struct VMRefHandle
{
    uint64_t value0;
    uint64_t value8;
    uint64_t value10;
};

struct Object
{
    uint64_t handle;
};

struct VirtualMachine
{
    uint8_t pad0[0x8];
    uint64_t method8;
};

extern void* DAT_14671e578;

int FUN_1404de1a0(const void*);
void* FUN_1412c6570();
VMRefHandle* FUN_1412c6590(VMRefHandle*, uint64_t);
uint64_t FUN_1426ec110(const Object*);
Object** FUN_1426ef0f0(const void*);

uint64_t* FUN_14143b780(uint64_t* result, const void* aVar)
{
    FUN_1412c6570();

    bool isObject = FUN_1404de1a0(aVar) == 1;
    if ((isObject & isObject))
    {
        Object** reference = FUN_1426ef0f0(aVar);
        Object* object = (&*reference)[0];
        if (object != 0)
        {
            VirtualMachine* vm = *reinterpret_cast<VirtualMachine**>(DAT_14671e578);
            uint64_t handle = FUN_1426ec110(object);
            bool valid = reinterpret_cast<bool(__fastcall*)(void*, int, uint64_t)>(
                vm->method8)(DAT_14671e578, 0x40, handle);
            if (valid)
            {
                reference = FUN_1426ef0f0(aVar);
                object = (&*reference)[0];
                if (object != 0)
                {
                    handle = FUN_1426ec110(object);
                    VMRefHandle storage;
                    VMRefHandle* ref = FUN_1412c6590(&storage, handle);
                    result[0] = ref->value0;
                    result[1] = ref->value8;
                    result[2] = ref->value10;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14143b780

// @f4 0x14143b8f0
namespace f4m_14143b8f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14143b8f0(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_1400431d0(tmp, 0x400, "Limiting max chain length to %u - %u is too large", 0x80, apArg1->m8->m0->m0);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_14143b8f0

// @f4 0x14143b9c0
namespace f4m_14143b9c0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1413a7eb0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143b9c0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1413a7eb0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143b9c0

// @f4 0x14143ba00
namespace f4m_14143ba00 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14143b190(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143ba00(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14143b190(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143ba00

// @f4 0x14143ba40
namespace f4m_14143ba40 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1413b0970(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143ba40(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1413b0970(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143ba40

// @f4 0x14143ba80
namespace f4m_14143ba80 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14143b250(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143ba80(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14143b250(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143ba80

// @f4 0x14143bac0
namespace f4m_14143bac0 {
struct FUN_14143bac0_Source;
struct FUN_14143bac0_Entry;

struct FUN_14143bac0_Container {
    FUN_14143bac0_Source* source;
    uint8_t base[0x30];
    uint32_t count;
};

FUN_14143bac0_Entry* FUN_142704060(FUN_14143bac0_Source* source, FUN_14143bac0_Container* container, uint32_t index, uint32_t flags);
void* FUN_14143b310(FUN_14143bac0_Entry* entry, void* argument);

// Looks up the entry at the index (null when out of range) and forwards it with the argument.
void* FUN_14143bac0(FUN_14143bac0_Container* container, uint32_t index, uint32_t flags, void* argument)
{
    if (index < container->count) {
        return FUN_14143b310(FUN_142704060(container->source, container, index, flags), argument);
    }
    return 0;
}
}   // namespace f4m_14143bac0

// @f4 0x14143bb00
namespace f4m_14143bb00 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14143b3d0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143bb00(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14143b3d0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143bb00

// @f4 0x14143bb40
namespace f4m_14143bb40 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14143b490(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143bb40(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14143b490(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143bb40

// @f4 0x14143bb80
namespace f4m_14143bb80 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14143b550(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143bb80(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14143b550(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143bb80

// @f4 0x14143bbc0
namespace f4m_14143bbc0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_14143b610(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_14143bbc0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_14143b610(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_14143bbc0

// @f4 0x14143bc00
namespace f4m_14143bc00 {
class TESForm;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
	T* pPtr;
};

namespace BSScript {
	class Object {
	public:
		unsigned __int64 GetHandle() const;
	};

	class TypeInfo {
	public:
		enum RawType { RT_NONE, RT_OBJECT };
		RawType GetRawType() const;
		unsigned __int64 uData;
	};

	class Variable {
	public:
		const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
		bool IsObject() const { return VarType.GetRawType() == TypeInfo::RT_OBJECT; }
		TypeInfo VarType;
		unsigned __int64 uiValue;
	};

	class StackFrame;

	class Stack {
	public:
		Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
	};

	class StackFrame {
	public:
		Stack& rkParent;
		StackFrame* pPreviousFrame;
		void* pOwningFunction;
		void* pOwningObjectType;
		unsigned int uiIP;
		Variable kSelf;
		unsigned int uiSize;
		bool bInstructionsValid;
	};

	class IObjectHandlePolicy {
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle) const;
	};

	class IVirtualMachine;

	template <class T>
	struct TypeTraits;
}

extern BSScript::IObjectHandlePolicy* DAT_14671e578;

namespace GameScript {
	class FormOrInventoryObj {
	public:
		FormOrInventoryObj();
		FormOrInventoryObj(unsigned __int64 aHandle);
		TESForm* pFormOrContainer;
		unsigned short usUniqueID;
	};
}

namespace BSScript {
	inline GameScript::FormOrInventoryObj UnpackFormOrInventoryObj(const Variable& var)
	{
		GameScript::FormOrInventoryObj result;
		bool ok = var.IsObject();
		if (ok) {
			Object* obj = var.AsObjectReference().pPtr;
			ok = obj && DAT_14671e578->HandleIsType(0, obj->GetHandle());
		}
		if (ok) {
			Object* obj = var.AsObjectReference().pPtr;
			if (obj)
				result = GameScript::FormOrInventoryObj(obj->GetHandle());
		}
		return result;
	}

	template <>
	struct TypeTraits<GameScript::FormOrInventoryObj> {
		static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM);
	};

	// src: PC_PDB_2019 0x14143bc00
	GameScript::FormOrInventoryObj TypeTraits<GameScript::FormOrInventoryObj>::GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
	{
		return auiIndex < aFrame.uiSize
			? UnpackFormOrInventoryObj(aFrame.rkParent.GetStackFrameVariable(&aFrame, auiIndex, auiPageHint))
			: GameScript::FormOrInventoryObj();
	}
}
}   // namespace f4m_14143bc00

// @f4 0x14143bce0
namespace f4m_14143bce0 {
uint64_t FUN_142704060(uint64_t);
uint64_t FUN_14143b780(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1412c6570(uint64_t);

uint64_t *
FUN_14143bce0(uint64_t *argument1,uint64_t *argument2,uint32_t argument3,uint64_t argument4,
             uint64_t argument5)

{
  uint64_t value1;
  uint64_t *value2;
  uint8_t value3 [24];
  uint8_t value4 [24];
  
  if (argument3 < *(uint32_t *)(argument2 + 7)) {
    value1 = FUN_142704060((uint64_t)(*argument2));
    value2 = (uint64_t *)FUN_14143b780((uint64_t)(value3),(uint64_t)(value1),(uint64_t)(argument5));
  }
  else {
    value2 = (uint64_t *)FUN_1412c6570((uint64_t)(value4));
  }
  *argument1 = *value2;
  argument1[1] = value2[1];
  argument1[2] = value2[2];
  return argument1;
}
}   // namespace f4m_14143bce0

// @f4 0x14143bd40
namespace f4m_14143bd40 {
namespace GameScript {
namespace {
class AddItemFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kAddItemFunctorTypeID = 19;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<AddItemFunctor, kAddItemFunctorTypeID>*)
{
    return kAddItemFunctorTypeID;
}
}
}   // namespace f4m_14143bd40

// @f4 0x14143bd50
namespace f4m_14143bd50 {
namespace GameScript {
namespace {
class ApplyHavokImpulseFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kApplyHavokImpulseFunctorTypeID = 16;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, kApplyHavokImpulseFunctorTypeID>*)
{
    return kApplyHavokImpulseFunctorTypeID;
}
}
}   // namespace f4m_14143bd50

// @f4 0x14143bd60
namespace f4m_14143bd60 {
namespace GameScript {
namespace {
class ClearDestructionFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kClearDestructionFunctorTypeID = 27;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ClearDestructionFunctor, kClearDestructionFunctorTypeID>*)
{
    return kClearDestructionFunctorTypeID;
}
}
}   // namespace f4m_14143bd60

// @f4 0x14143bd70
namespace f4m_14143bd70 {
namespace GameScript {
namespace {
class DamageObjectFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDamageObjectFunctorTypeID = 2;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DamageObjectFunctor, kDamageObjectFunctorTypeID>*)
{
    return kDamageObjectFunctorTypeID;
}
}
}   // namespace f4m_14143bd70

// @f4 0x14143bd80
namespace f4m_14143bd80 {
namespace GameScript {
namespace {
class DeleteFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDeleteFunctorTypeID = 5;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DeleteFunctor, kDeleteFunctorTypeID>*)
{
    return kDeleteFunctorTypeID;
}
}
}   // namespace f4m_14143bd80

// @f4 0x14143bd90
namespace f4m_14143bd90 {
namespace GameScript {
namespace {
class DisableFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDisableFunctorTypeID = 4;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DisableFunctor, kDisableFunctorTypeID>*)
{
    return kDisableFunctorTypeID;
}
}
}   // namespace f4m_14143bd90

// @f4 0x14143bda0
namespace f4m_14143bda0 {
namespace GameScript {
namespace {
class DropObjectFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDropObjectFunctorTypeID = 12;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DropObjectFunctor, kDropObjectFunctorTypeID>*)
{
    return kDropObjectFunctorTypeID;
}
}
}   // namespace f4m_14143bda0

// @f4 0x14143bdb0
namespace f4m_14143bdb0 {
namespace GameScript {
namespace {
class DropRefFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDropRefFunctorTypeID = 30;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DropRefFunctor, kDropRefFunctorTypeID>*)
{
    return kDropRefFunctorTypeID;
}
}
}   // namespace f4m_14143bdb0

// @f4 0x14143bdc0
namespace f4m_14143bdc0 {
namespace GameScript {
namespace {
class EnableFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kEnableFunctorTypeID = 3;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<EnableFunctor, kEnableFunctorTypeID>*)
{
    return kEnableFunctorTypeID;
}
}
}   // namespace f4m_14143bdc0

// @f4 0x14143bdd0
namespace f4m_14143bdd0 {
namespace GameScript {
namespace {
class ForceAddRemoveRagdollFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kForceAddRemoveRagdollFunctorTypeID = 15;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, kForceAddRemoveRagdollFunctorTypeID>*)
{
    return kForceAddRemoveRagdollFunctorTypeID;
}
}
}   // namespace f4m_14143bdd0

// @f4 0x14143bde0
namespace f4m_14143bde0 {
int FUN_14143bde0()
{
    return 0;
}
}   // namespace f4m_14143bde0

// @f4 0x14143bdf0
namespace f4m_14143bdf0 {
namespace GameScript {
namespace {
class MoveToNearestNavmeshLocFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kMoveToNearestNavmeshLocFunctorTypeID = 26;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, kMoveToNearestNavmeshLocFunctorTypeID>*)
{
    return kMoveToNearestNavmeshLocFunctorTypeID;
}
}
}   // namespace f4m_14143bdf0

// @f4 0x14143be00
namespace f4m_14143be00 {
namespace GameScript {
namespace {
class MoveToOwnEditorLocFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kMoveToOwnEditorLocFunctorTypeID = 1;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, kMoveToOwnEditorLocFunctorTypeID>*)
{
    return kMoveToOwnEditorLocFunctorTypeID;
}
}
}   // namespace f4m_14143be00

// @f4 0x14143be10
namespace f4m_14143be10 {
namespace GameScript {
namespace {
class NonLatentDeleteFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kNonLatentDeleteFunctorTypeID = 9;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, kNonLatentDeleteFunctorTypeID>*)
{
    return kNonLatentDeleteFunctorTypeID;
}
}
}   // namespace f4m_14143be10

// @f4 0x14143be20
namespace f4m_14143be20 {
namespace GameScript {
namespace {
class RemoveComponentFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kRemoveComponentFunctorTypeID = 29;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<RemoveComponentFunctor, kRemoveComponentFunctorTypeID>*)
{
    return kRemoveComponentFunctorTypeID;
}
}
}   // namespace f4m_14143be20

// @f4 0x14143be30
namespace f4m_14143be30 {
namespace GameScript {
namespace {
class RemoveItemFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kRemoveItemFunctorTypeID = 23;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<RemoveItemFunctor, kRemoveItemFunctorTypeID>*)
{
    return kRemoveItemFunctorTypeID;
}
}
}   // namespace f4m_14143be30

// @f4 0x14143be40
namespace f4m_14143be40 {
namespace GameScript {
namespace {
class ResetFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kResetFunctorTypeID = 17;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ResetFunctor, kResetFunctorTypeID>*)
{
    return kResetFunctorTypeID;
}
}
}   // namespace f4m_14143be40

// @f4 0x14143be50
namespace f4m_14143be50 {
namespace GameScript {
namespace {
class SetAngleFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetAngleFunctorTypeID = 7;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetAngleFunctor, kSetAngleFunctorTypeID>*)
{
    return kSetAngleFunctorTypeID;
}
}
}   // namespace f4m_14143be50

// @f4 0x14143be60
namespace f4m_14143be60 {
namespace GameScript {
namespace {
class SetMotionTypeFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetMotionTypeFunctorTypeID = 8;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetMotionTypeFunctor, kSetMotionTypeFunctorTypeID>*)
{
    return kSetMotionTypeFunctorTypeID;
}
}
}   // namespace f4m_14143be60

// @f4 0x14143be70
namespace f4m_14143be70 {
namespace GameScript {
namespace {
class SetPositionFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetPositionFunctorTypeID = 6;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetPositionFunctor, kSetPositionFunctorTypeID>*)
{
    return kSetPositionFunctorTypeID;
}
}
}   // namespace f4m_14143be70

// @f4 0x14143be80
namespace f4m_14143be80 {
namespace GameScript {
namespace {
class SetScaleFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetScaleFunctorTypeID = 11;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetScaleFunctor, kSetScaleFunctorTypeID>*)
{
    return kSetScaleFunctorTypeID;
}
}
}   // namespace f4m_14143be80

// @f4 0x14143be90
namespace f4m_14143be90 {
namespace GameScript {
namespace {
class WaitFor3DFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kWaitFor3DFunctorTypeID = 24;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<WaitFor3DFunctor, kWaitFor3DFunctorTypeID>*)
{
    return kWaitFor3DFunctorTypeID;
}
}
}   // namespace f4m_14143be90

// @f4 0x14143bea0
namespace f4m_14143bea0 {
namespace GameScript {
namespace {
class WaitForResourceRecalcFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kWaitForResourceRecalcFunctorTypeID = 28;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, kWaitForResourceRecalcFunctorTypeID>*)
{
    return kWaitForResourceRecalcFunctorTypeID;
}
}
}   // namespace f4m_14143bea0

// @f4 0x14143beb0
namespace f4m_14143beb0 {
typedef uint8_t Entry[8];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count8ByteEntriesFrom8To0_14143beb0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[1];
}
}   // namespace f4m_14143beb0

// @f4 0x14143bec0
namespace f4m_14143bec0 {
int64_t FUN_14143bec0(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_14143bec0

// @f4 0x14143bed0
namespace f4m_14143bed0 {
namespace GameScript {
namespace {
class AddItemFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const AddItemFunctor*)
{
    return 19;
}
}
}   // namespace f4m_14143bed0

// @f4 0x14143bee0
namespace f4m_14143bee0 {
namespace GameScript {
namespace {
class ApplyHavokImpulseFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ApplyHavokImpulseFunctor*)
{
    return 16;
}
}
}   // namespace f4m_14143bee0

// @f4 0x14143bef0
namespace f4m_14143bef0 {
namespace GameScript {
namespace {
class ClearDestructionFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ClearDestructionFunctor*)
{
    return 27;
}
}
}   // namespace f4m_14143bef0

// @f4 0x14143bf00
namespace f4m_14143bf00 {
namespace GameScript {
namespace {
class DamageObjectFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DamageObjectFunctor*)
{
    return 2;
}
}
}   // namespace f4m_14143bf00

// @f4 0x14143bf10
namespace f4m_14143bf10 {
namespace GameScript {
namespace {
class DeleteFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DeleteFunctor*)
{
    return 5;
}
}
}   // namespace f4m_14143bf10

// @f4 0x14143bf20
namespace f4m_14143bf20 {
struct DisableFunctor;

enum DelayFunctorType
{
    DisableFunctorType = 4
};

DelayFunctorType FUN_14143bf20(const DisableFunctor* functor)
{
    return DisableFunctorType;
}
}   // namespace f4m_14143bf20

// @f4 0x14143bf30
namespace f4m_14143bf30 {
namespace GameScript {
namespace {
class DropObjectFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DropObjectFunctor*)
{
    return 12;
}
}
}   // namespace f4m_14143bf30

// @f4 0x14143bf40
namespace f4m_14143bf40 {
namespace GameScript {
namespace {
class DropRefFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DropRefFunctor*)
{
    return 30;
}
}
}   // namespace f4m_14143bf40

// @f4 0x14143bf50
namespace f4m_14143bf50 {
namespace GameScript {
namespace {
class EnableFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const EnableFunctor*)
{
    return 3;
}
}
}   // namespace f4m_14143bf50

// @f4 0x14143bf60
namespace f4m_14143bf60 {
namespace GameScript {
namespace {
class ForceAddRemoveRagdollFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ForceAddRemoveRagdollFunctor*)
{
    return 15;
}
}
}   // namespace f4m_14143bf60

// @f4 0x14143bf70
namespace f4m_14143bf70 {
int FUN_14143bf70()
{
    return 0;
}
}   // namespace f4m_14143bf70

// @f4 0x14143bf80
namespace f4m_14143bf80 {
namespace GameScript {
namespace {
class MoveToNearestNavmeshLocFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const MoveToNearestNavmeshLocFunctor*)
{
    return 26;
}
}
}   // namespace f4m_14143bf80

// @f4 0x14143bf90
namespace f4m_14143bf90 {
namespace GameScript {
namespace {
class MoveToOwnEditorLocFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const MoveToOwnEditorLocFunctor*)
{
    return 1;
}
}
}   // namespace f4m_14143bf90

// @f4 0x14143bfa0
namespace f4m_14143bfa0 {
namespace GameScript {
namespace {
class NonLatentDeleteFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const NonLatentDeleteFunctor*)
{
    return 9;
}
}
}   // namespace f4m_14143bfa0

// @f4 0x14143bfb0
namespace f4m_14143bfb0 {
namespace GameScript {
namespace {
class RemoveComponentFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const RemoveComponentFunctor*)
{
    return 29;
}
}
}   // namespace f4m_14143bfb0

// @f4 0x14143bfc0
namespace f4m_14143bfc0 {
namespace GameScript {
namespace {
class RemoveItemFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const RemoveItemFunctor*)
{
    return 23;
}
}
}   // namespace f4m_14143bfc0

// @f4 0x14143bfd0
namespace f4m_14143bfd0 {
namespace GameScript {
namespace {
class ResetFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ResetFunctor*)
{
    return 17;
}
}
}   // namespace f4m_14143bfd0

// @f4 0x14143bfe0
namespace f4m_14143bfe0 {
namespace GameScript {
namespace {
class SetAngleFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetAngleFunctor*)
{
    return 7;
}
}
}   // namespace f4m_14143bfe0

// @f4 0x14143bff0
namespace f4m_14143bff0 {
namespace GameScript {
namespace {
class SetMotionTypeFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetMotionTypeFunctor*)
{
    return 8;
}
}
}   // namespace f4m_14143bff0
