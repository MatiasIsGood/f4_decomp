// src/f4staging/f4blk_141390000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14139f010
namespace f4m_14139f010 {
void FUN_141391b60(void* apThis);

void* FUN_14139f010(void* apThis)
{
	FUN_141391b60(apThis);
	return apThis;
}
}   // namespace f4m_14139f010

// @f4 0x14139f030
namespace f4m_14139f030 {
void FUN_141391fc0(void* apThis);

void* FUN_14139f030(void* apThis)
{
	FUN_141391fc0(apThis);
	return apThis;
}
}   // namespace f4m_14139f030

// @f4 0x14139f050
namespace f4m_14139f050 {
void FUN_141392ab0(void* apThis);

void* FUN_14139f050(void* apThis)
{
	FUN_141392ab0(apThis);
	return apThis;
}
}   // namespace f4m_14139f050

// @f4 0x14139f070
namespace f4m_14139f070 {
void FUN_141392880(void* apThis);

void* FUN_14139f070(void* apThis)
{
	FUN_141392880(apThis);
	return apThis;
}
}   // namespace f4m_14139f070

// @f4 0x14139f090
namespace f4m_14139f090 {
void FUN_141392650(void* apThis);

void* FUN_14139f090(void* apThis)
{
	FUN_141392650(apThis);
	return apThis;
}
}   // namespace f4m_14139f090

// @f4 0x14139f0b0
namespace f4m_14139f0b0 {
void FUN_141392420(void* apThis);

void* FUN_14139f0b0(void* apThis)
{
	FUN_141392420(apThis);
	return apThis;
}
}   // namespace f4m_14139f0b0

// @f4 0x14139f0d0
namespace f4m_14139f0d0 {
void FUN_141392ce0(void* apThis);

void* FUN_14139f0d0(void* apThis)
{
	FUN_141392ce0(apThis);
	return apThis;
}
}   // namespace f4m_14139f0d0

// @f4 0x14139f0f0
namespace f4m_14139f0f0 {
void FUN_1426f0fb0(void*);
void FUN_1426f0960(void*);

void* FUN_14139f0f0(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    FUN_1426f0fb0(apArg1);
    FUN_1426f0960(apArg2);
    return apArg1;
}
}   // namespace f4m_14139f0f0

// @f4 0x14139f260
namespace f4m_14139f260 {
namespace BSScript {

// The type of a script value.  src: modding community (Buffout 4 PDB)
class TypeInfo {
public:
    // The raw type codes.  src: reasoned (int 3 and bool 5, read from the code)
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    // BSScript::TypeInfo::GetRawType  // src: modding community (Buffout 4 PDB)
    RawType FUN_1404de1a0() const;

    uint64_t data;
};

// A script value: its type and the value.  src: modding community (Buffout 4 PDB)
class Variable {
public:
    TypeInfo varType;
    union {
        int i;
        uint32_t u;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

// src: RTTI (class key)
class IVirtualMachine;

// Moves values between C++ and scripts.  src: modding community (Buffout 4 PDB)
template <class T>
struct TypeTraits {
    static T ExtractFromVariable(Variable& var, IVirtualMachine& vm);
};

// The script value as an unsigned int: 0 when it is not an int or is negative.  src: modding community (Buffout 4 PDB)
template <>
uint32_t TypeTraits<uint32_t>::ExtractFromVariable(Variable& var, IVirtualMachine& vm)
{
    return var.varType.FUN_1404de1a0() == TypeInfo::kInt ? (var.value.i < 0 ? 0 : var.value.i) : 0;
}

}
}   // namespace f4m_14139f260

// @f4 0x14139f290
namespace f4m_14139f290 {
struct ScriptValue;
struct ScriptObject;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t, ScriptObjectType*);
    void (*getType)();
    bool (*isBound)(ScriptRegistry*, ScriptObjectType*);
    void (*registryMethods[8])();
    uintptr_t (*resolve)(ScriptRegistry*, uint32_t, ScriptObjectType*);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* DAT_14671e578;
uint32_t FUN_1404de1a0(const ScriptValue*);
ScriptObject* const* FUN_1426ef0f0(const ScriptValue*);
ScriptObjectType* FUN_1426ec110(ScriptObject*);

inline bool IsObject(const ScriptValue* value)
{
    return FUN_1404de1a0(value) == 1 ? true : false;
}

uintptr_t FUN_14139f290(const ScriptValue* value)
{
    const uint32_t expectedType = 0x41;
    ScriptObject* object;
    const bool isObject = IsObject(value);
    if (isObject && (object = *FUN_1426ef0f0(value)))
    {
        const ScriptRegistryDispatch* dispatch = DAT_14671e578->dispatch;
        ScriptObjectType* type = FUN_1426ec110(object);
        if (dispatch->hasType(DAT_14671e578, expectedType, type))
        {
            ScriptObject* boundObject = *FUN_1426ef0f0(value);
            if (boundObject)
            {
                ScriptObjectType* boundType = FUN_1426ec110(boundObject);
                if (DAT_14671e578->dispatch->isBound(DAT_14671e578, boundType))
                    return DAT_14671e578->dispatch->resolve(DAT_14671e578, expectedType, boundType);
            }
        }
        return 0;
    }
    return isObject && object;
}
}   // namespace f4m_14139f290

// @f4 0x14139f350
namespace f4m_14139f350 {
struct ScriptObjectRef_14139f350 {
    void* obj;
};

struct HandlePolicy_14139f350 {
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

extern HandlePolicy_14139f350* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f350* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f350(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6)
void* UnpackScriptForm_14139f350(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f350(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x6u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x6u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139f350

// @f4 0x14139f410
namespace f4m_14139f410 {
struct ScriptObjectRef_14139f410 {
    void* obj;
};

struct HandlePolicy_14139f410 {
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

extern HandlePolicy_14139f410* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f410* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f410(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x7f)
void* UnpackScriptForm_14139f410(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f410(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x7fu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x7fu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139f410

// @f4 0x14139f4d0
namespace f4m_14139f4d0 {
struct ScriptObjectRef_14139f4d0 {
    void* obj;
};

struct HandlePolicy_14139f4d0 {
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

extern HandlePolicy_14139f4d0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f4d0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f4d0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xf)
void* UnpackScriptForm_14139f4d0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f4d0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0xfu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0xfu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139f4d0

// @f4 0x14139f590
namespace f4m_14139f590 {
struct ScriptObjectRef_14139f590 {
    void* obj;
};

struct HandlePolicy_14139f590 {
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

extern HandlePolicy_14139f590* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f590* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f590(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4)
void* UnpackScriptForm_14139f590(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f590(var);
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
}   // namespace f4m_14139f590

// @f4 0x14139f650
namespace f4m_14139f650 {
struct ScriptObjectRef_14139f650 {
    void* obj;
};

struct HandlePolicy_14139f650 {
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

extern HandlePolicy_14139f650* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f650* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f650(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x80)
void* UnpackScriptForm_14139f650(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f650(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x80u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x80u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139f650

// @f4 0x14139f710
namespace f4m_14139f710 {
struct ScriptObjectRef_14139f710 {
    void* obj;
};

struct HandlePolicy_14139f710 {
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

extern HandlePolicy_14139f710* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f710* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f710(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5f)
void* UnpackScriptForm_14139f710(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f710(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x5fu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x5fu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139f710

// @f4 0x14139f7d0
namespace f4m_14139f7d0 {
struct ScriptObjectRef_14139f7d0 {
    void* obj;
};

struct HandlePolicy_14139f7d0 {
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

extern HandlePolicy_14139f7d0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f7d0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f7d0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x9)
void* UnpackScriptForm_14139f7d0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f7d0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x9u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x9u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139f7d0

// @f4 0x14139f890
namespace f4m_14139f890 {
struct ScriptValue;
struct ScriptObject;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t, ScriptObjectType*);
    void (*getType)();
    bool (*isBound)(ScriptRegistry*, ScriptObjectType*);
    void (*registryMethods[8])();
    uintptr_t (*resolve)(ScriptRegistry*, uint32_t, ScriptObjectType*);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* DAT_14671e578;
uint32_t FUN_1404de1a0(const ScriptValue*);
ScriptObject* const* FUN_1426ef0f0(const ScriptValue*);
ScriptObjectType* FUN_1426ec110(ScriptObject*);

inline bool IsObject(const ScriptValue* value)
{
    return FUN_1404de1a0(value) == 1 ? true : false;
}

uintptr_t FUN_14139f890(const ScriptValue* value)
{
    const uint32_t expectedType = 0x65;
    ScriptObject* object;
    const bool isObject = IsObject(value);
    if (isObject && (object = *FUN_1426ef0f0(value)))
    {
        const ScriptRegistryDispatch* dispatch = DAT_14671e578->dispatch;
        ScriptObjectType* type = FUN_1426ec110(object);
        if (dispatch->hasType(DAT_14671e578, expectedType, type))
        {
            ScriptObject* boundObject = *FUN_1426ef0f0(value);
            if (boundObject)
            {
                ScriptObjectType* boundType = FUN_1426ec110(boundObject);
                if (DAT_14671e578->dispatch->isBound(DAT_14671e578, boundType))
                    return DAT_14671e578->dispatch->resolve(DAT_14671e578, expectedType, boundType);
            }
        }
        return 0;
    }
    return isObject && object;
}
}   // namespace f4m_14139f890

// @f4 0x14139f950
namespace f4m_14139f950 {
struct ScriptObjectRef_14139f950 {
    void* obj;
};

struct HandlePolicy_14139f950 {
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

extern HandlePolicy_14139f950* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139f950* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139f950(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x15)
void* UnpackScriptForm_14139f950(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139f950(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x15u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x15u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139f950

// @f4 0x14139fa10
namespace f4m_14139fa10 {
struct ScriptObjectRef_14139fa10 {
    void* obj;
};

struct HandlePolicy_14139fa10 {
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

extern HandlePolicy_14139fa10* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139fa10* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139fa10(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x19)
void* UnpackScriptForm_14139fa10(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139fa10(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x19u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x19u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139fa10

// @f4 0x14139fad0
namespace f4m_14139fad0 {
struct ScriptObjectRef_14139fad0 {
    void* obj;
};

struct HandlePolicy_14139fad0 {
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

extern HandlePolicy_14139fad0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139fad0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139fad0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x53)
void* UnpackScriptForm_14139fad0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139fad0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x53u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x53u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139fad0

// @f4 0x14139fb90
namespace f4m_14139fb90 {
struct ScriptObjectRef_14139fb90 {
    void* obj;
};

struct HandlePolicy_14139fb90 {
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

extern HandlePolicy_14139fb90* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139fb90* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139fb90(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xe)
void* UnpackScriptForm_14139fb90(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139fb90(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0xeu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0xeu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139fb90

// @f4 0x14139fc50
namespace f4m_14139fc50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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

// BSScript::Object_14139fc50::GetHandle  // src: PDB 1.10.155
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

// BSScript::TypeTraits<TESForm * __ptr64>::ExtractFromVariable in the 2019 PC symbols; placeholder name kept (template: BSScript::TypeTraits<TESForm * __ptr64>::ExtractFromVariable)
const void* FUN_14139fc50(BSScriptVariable* akVar, void* arVM)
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
}   // namespace f4m_14139fc50

// @f4 0x14139fd10
namespace f4m_14139fd10 {
// The global event source registry dispatches event source notifications through
// a virtual interface; only the slots used here are named.
class EventSourceManager
{
public:
    virtual void Slot00();
    virtual bool AddEventSource(uint32_t type, void* source);
    virtual void Slot02();
    virtual bool RemoveEventSource(void* source);
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual int ProcessEventSource(uint32_t type, void* source);
};

extern EventSourceManager* DAT_14671e578;

extern int FUN_1404de1a0(void* form);
extern void** FUN_1426ef0f0(void* ref);
extern void* FUN_1426ec110(void* object);

int FUN_14139fd10(void* ref)
{
    bool isReference = FUN_1404de1a0(ref) == 1;
    void* source;
    if (isReference && isReference && (source = *FUN_1426ef0f0(ref)) != 0)
    {
        if (!DAT_14671e578->AddEventSource(0x51, FUN_1426ec110(source)))
            return false;

        source = *FUN_1426ef0f0(ref);
        if (!source)
            return false;

        void* handle = FUN_1426ec110(source);
        if (DAT_14671e578->RemoveEventSource(handle))
            return DAT_14671e578->ProcessEventSource(0x51, handle);
        return false;
    }
    return false;
}
}   // namespace f4m_14139fd10

// @f4 0x14139fdd0
namespace f4m_14139fdd0 {
// Forward declarations from PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155

struct BSScriptVariable // src: PDB 1.10.155
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject // src: PDB 1.10.155
{
};

struct ObjectReference // src: PDB 1.10.155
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

// BSScript::TypeTraits<TESObjectREFR * __ptr64>::ExtractFromVariable  // src: PDB 1.10.155
TESObjectREFR* FUN_14139fdd0(BSScriptVariable* akVar, void* arVM)
{
    TESObjectREFR* result = nullptr;
    bool isObject = FUN_1404de1a0(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = FUN_1426ef0f0(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)DAT_14671e578;
            unsigned __int64 handle = FUN_1426ec110(object);
            if (vtable->HandleIsType((void*)DAT_14671e578, 0x40, handle))
            {
                object = FUN_1426ef0f0(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = FUN_1426ec110(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                            ->IsHandleLoaded((void*)DAT_14671e578, handle))
                    {
                        result = (TESObjectREFR*)((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                                     ->GetObjectForHandle((void*)DAT_14671e578, 0x40, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14139fdd0

// @f4 0x14139fe90
namespace f4m_14139fe90 {
struct ScriptObjectRef_14139fe90 {
    void* obj;
};

struct HandlePolicy_14139fe90 {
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

extern HandlePolicy_14139fe90* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14139fe90* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14139fe90(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x11)
void* UnpackScriptForm_14139fe90(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14139fe90(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x11u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x11u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14139fe90

// @f4 0x14139ff50
namespace f4m_14139ff50 {
struct ElementView
{
	ElementView* FUN_14007d340() throw();  // construct empty
};

struct ElementRef
{
	ElementView* FUN_14139f150(void* a_out) throw();
};

struct ElementContainer;

struct ElementStorage
{
	ElementRef* FUN_142704060(ElementContainer* a_container, uint32_t a_index, uint32_t a_arg) throw();
};

extern uint32_t    DAT_145addd80;  // init guard of the shared empty view
extern ElementView DAT_145addc50;  // the shared empty view
void FUN_142bf8490();              // its exit-time destructor
int FUN_142936bcc(void (*a_func)());

// src: reasoned - view of element a_index, or the shared empty view when out of range.
struct ElementContainer
{
	ElementView* FUN_14139ff50(uint32_t a_index, uint32_t a_arg, void* a_out);

	ElementStorage* storage;  // 00
	uint64_t        unk08;    // 08
	uint64_t        unk10;    // 10
	uint64_t        unk18;    // 18
	uint64_t        unk20;    // 20
	uint64_t        unk28;    // 28
	uint64_t        unk30;    // 30
	uint32_t        count;    // 38
};

ElementView* ElementContainer::FUN_14139ff50(uint32_t a_index, uint32_t a_arg, void* a_out)
{
	uint32_t guard = DAT_145addd80;
	if (!(guard & 1)) {
		DAT_145addd80 = guard | 1;
		DAT_145addc50.FUN_14007d340();
		FUN_142936bcc(FUN_142bf8490);
	}
	if (a_index < count)
		return storage->FUN_142704060(this, a_index, a_arg)->FUN_14139f150(a_out);
	return &DAT_145addc50;
}
}   // namespace f4m_14139ff50

// @f4 0x14139ffe0
namespace f4m_14139ffe0 {
void FUN_141b41d40(char*, char*);
void FUN_142936bcc(char*);
char* FUN_142704060(char*, char*, uint32_t, uint32_t);
char* FUN_1426ef030(char*);
extern char DAT_142b57d10[];
extern char DAT_142c4bb83[];
extern char DAT_1458d4170[];
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14139ffe0(char* arg0, uint32_t arg1, uint32_t arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    if (arg1 < value1) {
        char* value6 = *reinterpret_cast<char**>(arg0);
        char* result7 = FUN_142704060(value6, arg0, arg1, arg2);
        return FUN_1426ef030(result7);
    }
    uint32_t value2 = DAT_1458d4178;
    if ((value2 & 1) == 0) {
        uint32_t value3 = value2 | 1;
        DAT_1458d4178 = value3;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_14139ffe0
