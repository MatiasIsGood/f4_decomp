// src/f4staging/f4blk_142730000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142737530
namespace f4m_142737530 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_142737530(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737530

// @f4 0x142737540
namespace f4m_142737540 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* FUN_142737540(Obj* self) { return self->m_value; }
}   // namespace f4m_142737540

// @f4 0x142737550
namespace f4m_142737550 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* FUN_142737550(Obj* self) { return self->m_value; }
}   // namespace f4m_142737550

// @f4 0x142737560
namespace f4m_142737560 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_142737560(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737560

// @f4 0x142737570
namespace f4m_142737570 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_142737570(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737570

// @f4 0x142737580
namespace f4m_142737580 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_142737580(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737580

// @f4 0x142737590
namespace f4m_142737590 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct Inner_142737590 {
    char pad00[8];
    char member[8];  // 08
};
struct Object_142737590 {
    char pad00[0x80];
    Inner_142737590* inner;  // 80
};
void FUN_1427688c0(void* member, void* argument);

// Runs FUN_1427688c0 on the inner object's member at +8 in allocation context 0x12.
void FUN_142737590(Object_142737590* object, void* argument)
{
    const uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    FUN_1427688c0(object->inner->member, argument);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_142737590

// @f4 0x1427375f0
namespace f4m_1427375f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct Inner_1427375f0 {
    char pad00[8];
    char member[8];  // 08
};
struct Object_1427375f0 {
    char pad00[0x80];
    Inner_1427375f0* inner;  // 80
};
void FUN_14276c890(void* member, void* argument);

// Runs FUN_14276c890 on the inner object's member at +8 in allocation context 0x12.
void FUN_1427375f0(Object_1427375f0* object, void* argument)
{
    const uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    FUN_14276c890(object->inner->member, argument);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_1427375f0

// @f4 0x142737650
namespace f4m_142737650 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct Object_142737650 {
    char pad00[0x28];
    char member[8];  // 28
};
void FUN_142768a70(void* member, void* argument);

// Runs FUN_142768a70 on the member at +0x28 in allocation context 0x12.
void FUN_142737650(Object_142737650* object, void* argument)
{
    const uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    FUN_142768a70(object->member, argument);
    DAT_146a8c9c0 = savedContext;
}
}   // namespace f4m_142737650

// @f4 0x1427376a0
namespace f4m_1427376a0 {
struct ScriptTaskQueue;
struct ScriptTask;

extern __declspec(thread) int32_t DAT_146a8c9c0;
void FUN_14276ca30(ScriptTaskQueue* queue, ScriptTask* task);

struct ScriptVirtualMachine
{
    ScriptTaskQueue* GetTaskQueue()
    {
        return reinterpret_cast<ScriptTaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x28);
    }
};

void FUN_1427376a0(ScriptVirtualMachine* machine, ScriptTask* task)
{
    const int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    FUN_14276ca30(machine->GetTaskQueue(), task);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1427376a0

// @f4 0x1427376f0
namespace f4m_1427376f0 {
// Object::GetHandle returns the bound handle for a script object. // src: PDB 1.10.155
extern "C" unsigned __int64 FUN_1426ec110(void* apObject);

// Smart pointer to a script object; pPtr is the owned object. // src: PDB 1.10.155
struct ObjectSmartPointer {
    void* pPtr;
};

// Error logger. The handle-lookup failure is the virtual at vtable slot 6.
struct ErrorLogger {
    virtual unsigned __int64 unused0() { return 0; }
    virtual unsigned __int64 unused1() { return 0; }
    virtual unsigned __int64 unused2() { return 0; }
    virtual unsigned __int64 unused3() { return 0; }
    virtual unsigned __int64 unused4() { return 0; }
    virtual unsigned __int64 unused5() { return 0; }
    virtual unsigned __int64 getErrorHandle() { return 0; }
};

// Virtual machine. rkErrorLogger is the error handler at offset 0x80. // src: PDB 1.10.155
struct VirtualMachine {
    char pad[0x80];
    ErrorLogger* rkErrorLogger;
};

unsigned __int64 FUN_1427376f0(VirtualMachine* self, const ObjectSmartPointer* apObj)
{
    void* object = apObj->pPtr;
    if (object != nullptr)
        return FUN_1426ec110(object);
    return self->rkErrorLogger->getErrorHandle();
}
}   // namespace f4m_1427376f0
