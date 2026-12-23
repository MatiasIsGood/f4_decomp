// src/f4staging/f4blk_141a20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a23000
namespace f4m_141a23000 {
struct Obj_141a23000
{
    void FUN_141a23000();
};

void Obj_141a23000::FUN_141a23000()
{
}
}   // namespace f4m_141a23000

// @f4 0x141a23010
namespace f4m_141a23010 {
struct Target_141a297f0;

struct CounterHolder
{
    uint8_t unk00[0xe];
    uint16_t counter;             
};

struct Manager
{
    uint8_t unk00[0x1798];
    CounterHolder* holder;        
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a28b50(void*, void*, int, int, void*);

void FUN_141a23010(void* self, void* arg)
{
    Manager* manager = reinterpret_cast<Manager*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)));
    CounterHolder* holder = manager->holder;
    uint16_t count = holder->counter;
    holder->counter = (uint16_t)(count + 1);
    FUN_141a28b50(self, arg, count, -1, 0);
}
}   // namespace f4m_141a23010

// @f4 0x141a23070
namespace f4m_141a23070 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x1798];
    Object4* m1798; // +0x1798
    uint8_t pad17a0[0x20];
    unsigned char m17c0; // +0x17c0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
};

struct Object4
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

void* FUN_141a26c50(void*);
Object2* FUN_141a26c70(void*);
void FUN_141a489d0(void*, void*);
void FUN_141a54cb0(void*);
void* FUN_141a54d90(void*);

void FUN_141a23070(Object* apArg1)
{
    Object2* result = FUN_141a26c70(apArg1);
    Object4* value2 = result->m1798;
    int result2 = apArg1->m20->vf3();
    value2->m4 = result2;
    void* result3 = FUN_141a26c50(apArg1);
    FUN_141a54cb0(result3);
    Object2* result5 = FUN_141a26c70(apArg1);
    void* result6 = FUN_141a54d90(&result5->m17c0);
    if (result6 != 0)
    {
        FUN_141a489d0(result6, apArg1->m10);
    }
}
}   // namespace f4m_141a23070

// @f4 0x141a230e0
namespace f4m_141a230e0 {
struct Object_141a252e0;
struct Target_141a297f0;

void FUN_141a2aae0(void* self, int mode, int value);
void FUN_141a298f0(void* self, int mode);
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
Object_141a252e0* FUN_141a26c50(void*);
void FUN_141a4df90(Object_141a252e0*);
void FUN_141a4e0f0(void* self);
void FUN_141a4a9e0(void* self);

struct World_141a230e0
{
    uint8_t unk0000[0x1798];
    uint16_t* unk1798;               
    uint8_t unk17A0[0x17C0 - 0x17A0];
    uint8_t unk17C0;                 
    uint8_t unk17C1[0x1D50 - 0x17C1];
    void* unk1D50;                   
};

void FUN_141a230e0(void* self, int value)
{
    FUN_141a2aae0(self, 3, value);
    FUN_141a298f0(self, 3);

    World_141a230e0* world = (World_141a230e0*)FUN_141a26c70((Target_141a297f0*)self);
    uint16_t* field = world->unk1798;
    field[7] = (uint16_t)(field[7] + 0xFFFD);

    FUN_141a4df90((Object_141a252e0*)(FUN_141a26c50(self)));

    World_141a230e0* world2 = (World_141a230e0*)FUN_141a26c70((Target_141a297f0*)self);
    void* target = world2->unk1D50;
    FUN_141a4e0f0(&world2->unk17C0);
    FUN_141a4a9e0(target);
}
}   // namespace f4m_141a230e0

// @f4 0x141a23160
namespace f4m_141a23160 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object3* m1798; // +0x1798
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

Object* FUN_141a26c70(void*);
void FUN_141a26d40(void*, int);
int FUN_141a2b510(void*);
Object2* FUN_141a54f50(void*);

void FUN_141a23160(void* apArg1)
{
    Object* result = FUN_141a26c70(apArg1);
    Object2* result2 = FUN_141a54f50(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 2;
        result2->m14 = 0xffffffff;
    }
    Object* result3 = FUN_141a26c70(apArg1);
    Object3* value4 = result3->m1798;
    int result4 = FUN_141a2b510(apArg1);
    value4->m4 = result4;
    FUN_141a26d40(apArg1, 1);
    FUN_141a26d40(apArg1, 0);
}
}   // namespace f4m_141a23160

// @f4 0x141a231e0
namespace f4m_141a231e0 {
// src: PC_PDB_2019 0x141a231e0

class CodeGeneratorVTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
};

extern void* FUN_141a26c70(void* self);
extern void* FUN_141a26c80(void* self);
extern void FUN_141a26ee0(void* self);
extern void FUN_141a2b770(void* self, int first, int second);
extern void FUN_141a2b7e0(void* self, int value);
extern unsigned int FUN_141a29fd0(void* self);
extern void FUN_141a4e3d0(void* self);

void FUN_141a231e0(void* self) {
    char* block = static_cast<char*>(FUN_141a26c80(self));
    if (*reinterpret_cast<int*>(block + 4) == 0) {
        FUN_141a26ee0(self);
        char* functionA = static_cast<char*>(FUN_141a26c70(self));
        char* loopA = *reinterpret_cast<char**>(functionA + 0x1798);
        char* functionB = static_cast<char*>(FUN_141a26c70(self));
        char* loopB = *reinterpret_cast<char**>(functionB + 0x1798);
        FUN_141a2b770(self, *reinterpret_cast<int*>(loopB + 0x14),
            *reinterpret_cast<int*>(loopA + 4));
    } else {
        reinterpret_cast<CodeGeneratorVTable*>(self)->Slot72();
        char* functionC = static_cast<char*>(FUN_141a26c70(self));
        char* loopC = *reinterpret_cast<char**>(functionC + 0x1798);
        FUN_141a2b7e0(self, *reinterpret_cast<int*>(loopC + 0x14));
        FUN_141a26ee0(self);
        char* functionD = static_cast<char*>(FUN_141a26c70(self));
        char* loopD = *reinterpret_cast<char**>(functionD + 0x1798);
        int jump = static_cast<int>(FUN_141a29fd0(self));
        FUN_141a2b770(self, jump, *reinterpret_cast<int*>(loopD + 4));
    }
    FUN_141a26ee0(self);
    char* functionE = static_cast<char*>(FUN_141a26c70(self));
    FUN_141a4e3d0(functionE + 0x1708);
}
}   // namespace f4m_141a231e0

// @f4 0x141a232a0
namespace f4m_141a232a0 {
struct Obj_141a232a0
{
    void FUN_141a232a0();
};

void Obj_141a232a0::FUN_141a232a0()
{
}
}   // namespace f4m_141a232a0

// @f4 0x141a232b0
namespace f4m_141a232b0 {
// src: PC_PDB_2019 0x141a232b0
class hkBaseObject { public: virtual void FUN_141a232b0(); };
void hkBaseObject::FUN_141a232b0() {}
}   // namespace f4m_141a232b0

// @f4 0x141a232c0
namespace f4m_141a232c0 {
struct Obj_141a232c0
{
    void FUN_141a232c0();
};

void Obj_141a232c0::FUN_141a232c0()
{
}
}   // namespace f4m_141a232c0

// @f4 0x141a232d0
namespace f4m_141a232d0 {
// src: PC_PDB_2019 0x141a232d0
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onRepeatConditionalEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onRepeatConditionalEnd()
{
}
}   // namespace f4m_141a232d0

// @f4 0x141a232e0
namespace f4m_141a232e0 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a232e0(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a232e0

// @f4 0x141a23300
namespace f4m_141a23300 {
namespace hkbInternal { namespace hks {

class CodeGenerator;

template <class T, int N, int M>
class HksDynamicVector
{
public:
    void decrement();
    T& last() { return *m_bufferCurrentPlace; }

    char pad00[0x3b0];
    T* m_bufferCurrentPlace;        // 0x3b0
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
};

class CompilerParseAcceptor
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
    virtual void onFunctionEnd(unsigned int lineNumber);
};

class CodeGenerator : public CompilerParseAcceptor
{
public:
    class ExpDescription
    {
    public:
        char data[0x40];
    };

    virtual void onFunctionEnd(unsigned int lineNumber);

protected:
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    void storeVariable(ExpDescription& target, ExpDescription& value);
    void setLastInstructionLine(unsigned int lineNumber);
};

// src: PC_PDB_2019 0x141a23300
void CodeGenerator::onFunctionEnd(unsigned int lineNumber)
{
    HksDynamicDestructVector<ExpDescription, 8, 2>& stack = getExpStack();
    ExpDescription& value = stack.last();
    stack.decrement();
    storeVariable(getExpStack().last(), value);
    setLastInstructionLine(lineNumber);
    getExpStack().decrement();
}


} }
}   // namespace f4m_141a23300

// @f4 0x141a23380
namespace f4m_141a23380 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void* FUN_141a26d20(void*);
void FUN_141a283b0(void*, void*, void*);
Object2* FUN_141a547b0(void*, void*);

void FUN_141a23380(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_141a547b0(&apArg1->m4d8, apArg2);
    if (result != 0)
    {
        result->m0 = apArg2;
        result->m8 = 0;
    }
    void* result2 = FUN_141a26d20(apArg1);
    FUN_141a283b0(apArg1, apArg2, result2);
}
}   // namespace f4m_141a23380

// @f4 0x141a233e0
namespace f4m_141a233e0 {
extern uint64_t FUN_141a26d20(uint64_t);
extern void FUN_141a2b190(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141a547b0(uint64_t);

void FUN_141a233e0(int64_t argument1,uint64_t argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)FUN_141a547b0((uint64_t)(argument1 + 0x4d8));
  if (value1 != (uint64_t *)0x0) {
    *value1 = argument2;
    *(uint32_t *)(value1 + 1) = 1;
  }
  value2 = FUN_141a26d20((uint64_t)(argument1));
  FUN_141a2b190((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value2));
  return;
}
}   // namespace f4m_141a233e0

// @f4 0x141a23440
namespace f4m_141a23440 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a23440(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a23440

// @f4 0x141a23460
namespace f4m_141a23460 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void* FUN_141a26d20(void*);
void FUN_141a2b190(void*, void*, void*);
Object2* FUN_141a547b0(void*, void*);

void FUN_141a23460(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_141a547b0(&apArg1->m4d8, apArg2);
    if (result != 0)
    {
        result->m0 = apArg2;
        result->m8 = 2;
    }
    void* result2 = FUN_141a26d20(apArg1);
    FUN_141a2b190(apArg1, apArg2, result2);
}
}   // namespace f4m_141a23460

// @f4 0x141a234c0
namespace f4m_141a234c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xf58];
    unsigned char mf58; // +0xf58
    uint8_t padf59[0x7];
    int mf60; // +0xf60
};

Object* FUN_141a26c70(void*);

void FUN_141a234c0(void* apArg1)
{
    FUN_141a26c70(apArg1)->mf58 = 0;
    FUN_141a26c70(apArg1)->mf60 = 0;
}
}   // namespace f4m_141a234c0

// @f4 0x141a23500
namespace f4m_141a23500 {
struct Target_141a297f0;

struct State_141a23500 {
    uint8_t unk00[0xe88];
    uint32_t valueE88;
    uint8_t unkE8C[0xcc];
    uint8_t flagF58;
    uint8_t unkF59[0x7];
    uint32_t valueF60;
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a289f0(void* self, uint32_t value);
void FUN_141a28ce0(void* self, uint32_t value);

void FUN_141a23500(void* self)
{
    FUN_141a289f0(self, reinterpret_cast<State_141a23500*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->valueF60);

    uint32_t flag = reinterpret_cast<State_141a23500*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->flagF58 & 1;
    uint32_t diff = reinterpret_cast<State_141a23500*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->valueE88 - flag;
    reinterpret_cast<State_141a23500*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->valueF60 = diff;

    FUN_141a28ce0(self, reinterpret_cast<State_141a23500*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->valueE88);
}
}   // namespace f4m_141a23500

// @f4 0x141a23580
namespace f4m_141a23580 {
struct Target_141a297f0;

struct Context_141a23580;

struct State_141a23580
{
    uint8_t unk00[0xf60];
    uint32_t counter;                  
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a28b50(void*, void*, int, int, void*);

void FUN_141a23580(Context_141a23580* context, void* arg)
{
    State_141a23580* state = reinterpret_cast<State_141a23580*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(context)));
    uint32_t counter = state->counter;
    FUN_141a28b50(context, arg, counter, -1, 0);
    state = reinterpret_cast<State_141a23580*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(context)));
    ++state->counter;
}
}   // namespace f4m_141a23580

// @f4 0x141a235e0
namespace f4m_141a235e0 {
struct Target_141a297f0;

struct StateBlock
{
    uint8_t unk00[0xf58];
    uint8_t unkF58;      
    uint8_t unkF59[7];
    uint32_t unkF60;     
};

struct Owner
{
    uint8_t unk00[0x10];
};

extern uint8_t DAT_142df81cc;
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a28ae0(Owner* owner, uint8_t* data, uint32_t count, int index, uint64_t extra);

void FUN_141a235e0(Owner* owner)
{
    StateBlock* state = reinterpret_cast<StateBlock*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(owner)));
    uint32_t count = state->unkF60;

    FUN_141a28ae0(owner, &DAT_142df81cc, count, -1, 0);

    state = reinterpret_cast<StateBlock*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(owner)));
    ++state->unkF60;

    state = reinterpret_cast<StateBlock*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(owner)));
    state->unkF58 = 7;
}
}   // namespace f4m_141a235e0

// @f4 0x141a23640
namespace f4m_141a23640 {
struct Target_141a297f0;

struct State_141a23640 {
    uint8_t unk0000[0xe88];
    uint32_t unk0e88;          
    uint8_t unk0e8c[0xf58 - 0xe8c];
    uint8_t unk0f58;           
    uint8_t unk0f59[0xf60 - 0xf59];
    uint32_t unk0f60;          
};
void FUN_141a289f0(void*, uint32_t);
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a28ce0(void* obj, uint32_t value);

void FUN_141a23640(void* obj)
{
    void* self = obj;
    FUN_141a289f0(self, 0);

    uint32_t flag = reinterpret_cast<State_141a23640*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->unk0f58 & 1;
    uint32_t count = reinterpret_cast<State_141a23640*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->unk0e88;
    uint32_t value = count - flag;
    reinterpret_cast<State_141a23640*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->unk0f60 = value;
    uint32_t total = reinterpret_cast<State_141a23640*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->unk0e88;
    FUN_141a28ce0(self, total);
}
}   // namespace f4m_141a23640

// @f4 0x141a236c0
namespace f4m_141a236c0 {
namespace hkbInternal {
namespace hks {

struct TypeInfo141a236c0 {
    uint8_t data[0x18];
};

struct TypeList141a236c0 {
    uint8_t pad00[0x180];
    TypeInfo141a236c0* begin;
    TypeList141a236c0* next;
};

struct FunctionGenerationState141a236c0 {
    uint8_t pad00[0x1110];
    TypeList141a236c0* typeList;
    uint8_t pad1118[8];
    TypeInfo141a236c0* endMarker;
    TypeInfo141a236c0* end;
};

enum Opcode141a236c0 {
    OPCODE_141A236C0_9 = 9
};

class CodeGenerator_a236c0 {
public:
    virtual void onFunctionBodyStart();

private:
    uint8_t pad08[0x34];
    int field3C;
};

extern "C" FunctionGenerationState141a236c0* FUN_141a26c70(const CodeGenerator_a236c0* obj) throw();
extern "C" void FUN_141a27c20(CodeGenerator_a236c0* obj, const TypeInfo141a236c0* type, uint32_t index) throw();
extern "C" void FUN_141a26f80(CodeGenerator_a236c0* obj, Opcode141a236c0 opcode, int a, int b, int c) throw();

// src: PC_PDB_2019 0x141a236c0
void CodeGenerator_a236c0::onFunctionBodyStart()
{
    uint32_t index = 0;
    FunctionGenerationState141a236c0* state = FUN_141a26c70(this);
    if (state->endMarker) {
        TypeList141a236c0* list = state->typeList;
        TypeInfo141a236c0* current = list->begin;
        if (current) {
            do {
                FUN_141a27c20(this, current, index);
                ++index;
                TypeInfo141a236c0* blockBegin = list->begin;
                TypeInfo141a236c0* blockEnd = blockBegin + 0x168 / 0x18;
                if (current == blockEnd) {
                    list = list->next;
                    if (list)
                        current = list->begin;
                    else {
                        current = 0;
                        list = 0;
                    }
                } else {
                    current += 1;
                }
            } while (current != state->end && current);
        }
    }
    if (field3C)
        FUN_141a26f80(this, OPCODE_141A236C0_9, 0, 1, 0);
}

}
}
}   // namespace f4m_141a236c0

// @f4 0x141a237b0
namespace f4m_141a237b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
};

struct Object3
{
    uint8_t pad0[0xf64];
    int mf64; // +0xf64
};

Object3* FUN_141a26c70(void*);

Object3* FUN_141a237b0(Object* apArg1)
{
    int result = apArg1->m20->vf3();
    Object3* result2 = FUN_141a26c70(apArg1);
    result2->mf64 = result;
    return result2;
}
}   // namespace f4m_141a237b0

// @f4 0x141a237f0
namespace f4m_141a237f0 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onLocalFunctionStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onLocalFunctionStart()
{
}
}   // namespace f4m_141a237f0

// @f4 0x141a23800
namespace f4m_141a23800 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct CodeGenerator;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct CodeGenerator
{
    void onLocalFunctionName(void* name);
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x2c];
    __int64 m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x1f];
    int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void* FUN_141a26c50(void*);
Object4* FUN_141a26c70(void*);
void* FUN_141a289f0(void*, int);
void* FUN_141a28b50(void*, void*, int, int, __int64);
void* FUN_141a28ce0(void*, int);
Object2* FUN_141a547b0(void*, void*);
Object3* FUN_141a54cb0(void*);

// src: PC_PDB_2019 0x141a23800
void CodeGenerator::onLocalFunctionName(void* name)
{
    Object2* result = (Object2*)(FUN_141a547b0(&this->m4d8, name));
    if (result != 0)
    {
        result->m0 = name;
        result->m8 = 0;
    }
    FUN_141a28b50(this, name, 0, 9, 0);
    void* result3 = FUN_141a26c50(this);
    Object3* result4 = (Object3*)FUN_141a54cb0(result3);
    if (result4 != 0)
    {
        Object4* result5 = (Object4*)FUN_141a26c70(this);
        int value6 = result5->mc44;
        result4->m0 = 6;
        result4->m38 = -1;
        Object5* sub = (Object5*)&result4->m40;
        sub->m10 = &result4->m40;
        sub->m18 = ((uint8_t*)sub - 1);
        result4->m60 = 9;
        result4->m68 = 0;
        result4->m8 = value6;
    }
    FUN_141a28ce0(this, 1);
    FUN_141a289f0(this, 1);
    void* result8 = FUN_141a26c50(this);
    FUN_141a54cb0(result8);
}
}   // namespace f4m_141a23800

// @f4 0x141a238e0
namespace f4m_141a238e0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            T& operator[](unsigned int index) const
            {
                const unsigned int block = index / N;
                const unsigned int offset = index % N;
                if (m_size / N == block)
                    return m_current->m_data[offset];
                Node* node = m_head;
                for (unsigned int i = 0; i < block; ++i)
                    node = node->m_next;
                return node->m_data[offset];
            }

            unsigned int size() const { return m_size; }
            void decrement();

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        struct Method
        {
            struct LocalInfo
            {
                void* m_name;
                int m_startpc;
                int m_endpc;
            };
        };

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            class ExpDescription
            {
            public:
                char m_data[0x70];
            };

            class FunctionGenerationState
            {
            public:
                char m_header[0x3a8];
                HksDynamicVector<unsigned int, 256, 2> m_code;
                char m_pad7f0[0xcd8 - 0x7f0];
                HksDynamicVector<Method::LocalInfo, 16, 2> m_localInfos;
                HksDynamicVector<unsigned short, 16, 2> m_activeLocals;
                unsigned int m_numActiveLocals;
            };

            virtual void onLocalFunctionEnd();

        protected:
            HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
            FunctionGenerationState& getTopFun() const;
            void storeVariable(ExpDescription& var, ExpDescription& exp);
        };

        // src: PC_PDB_2019 0x141a238e0
        void CodeGenerator::onLocalFunctionEnd()
        {
            HksDynamicDestructVector<ExpDescription, 8, 2>& expStack = getExpStack();
            ExpDescription& body = *expStack.m_top;
            expStack.decrement();
            storeVariable(*getExpStack().m_top, body);
            const int pc = getTopFun().m_code.size();
            getTopFun().m_localInfos[getTopFun().m_activeLocals[getTopFun().m_numActiveLocals - 1]].m_startpc = pc;
            getExpStack().decrement();
        }
    }
}
}   // namespace f4m_141a238e0

// @f4 0x141a23a10
namespace f4m_141a23a10 {
extern uint64_t FUN_141a26c50(void);
extern uint64_t FUN_141a26c70(uint64_t);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a23a10(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  value2 = FUN_141a26c70((uint64_t)(argument1));
  *(uint32_t *)(value2 + 0x17b0) = 0;
  return;
}
}   // namespace f4m_141a23a10

// @f4 0x141a23a50
namespace f4m_141a23a50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x7dec];
    int m7dec; // +0x7dec
};

struct Object2
{
    uint8_t pad0[0x17b0];
    int m17b0; // +0x17b0
    uint8_t pad17b4[0xc];
    unsigned char m17c0; // +0x17c0
    uint8_t pad17c1[0x58f];
    void* m1d50; // +0x1d50
    uint8_t pad1d58[0x10];
    unsigned char m1d68; // +0x1d68
};

void* FUN_141a26c50(void*);
Object2* FUN_141a26c70(void*);
void FUN_141a289f0(void*, int);
void FUN_141a2aae0(void*, int, int);
void FUN_141a4a9e0(void*);
void FUN_141a4df90(void*);
void FUN_141a4e0f0(void*);
void FUN_141a5c740(void*);

void FUN_141a23a50(Object* apArg1)
{
    Object2* result = (Object2*)FUN_141a26c70(apArg1);
    FUN_141a2aae0(apArg1, result->m17b0, apArg1->m7dec);
    Object2* result3 = (Object2*)FUN_141a26c70(apArg1);
    FUN_141a289f0(apArg1, result3->m17b0);
    void* result5 = FUN_141a26c50(apArg1);
    FUN_141a4df90(result5);
    Object2* result7 = (Object2*)FUN_141a26c70(apArg1);
    FUN_141a5c740(&result7->m1d68);
    if (apArg1->m7dec != 0)
    {
        Object2* result9 = (Object2*)FUN_141a26c70(apArg1);
        void* value10 = result9->m1d50;
        FUN_141a4e0f0(&result9->m17c0);
        FUN_141a4a9e0(value10);
        return;
    }
}
}   // namespace f4m_141a23a50

// @f4 0x141a23af0
namespace f4m_141a23af0 {
namespace hkbInternal {

enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks {

class StructProto;
class InternString;

template <class T, int N, int M>
class HksDynamicVector
{
public:
    T& increment() throw();
    T* m_data;
    unsigned int m_size;
};

class CodeGenerator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void onLocalDefined(InternString* name);

protected:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            TypeInfo(HksObjectType type) throw() : m_type(type), m_proto(0), m_flag(0) {}
            HksObjectType m_type;
            int pad04;
            const StructProto* m_proto;
            int m_flag;
            int pad14;
        };

        char pad0000[0x17b0];
        unsigned int m_numLocals;       // 0x17b0
        char pad17b4[0x1d68 - 0x17b4];
        HksDynamicVector<TypeInfo, 4, 2> m_types;   // 0x1d68
    };

    FunctionGenerationState& getTopFun() const throw();
    void createLocalVariable(InternString* name, unsigned int reg, HksObjectType type, const StructProto* proto) throw();
};

// src: PC_PDB_2019 0x141a23af0
void CodeGenerator::onLocalDefined(InternString* name)
{
    createLocalVariable(name, getTopFun().m_numLocals, HKS_OBJECT_ANY, 0);
    ++getTopFun().m_numLocals;
    getTopFun().m_types.increment() = FunctionGenerationState::TypeInfo(HKS_OBJECT_ANY);
}

} }
}   // namespace f4m_141a23af0

// @f4 0x141a23d30
namespace f4m_141a23d30 {
namespace hkbInternal { namespace hks {
class CodeGenerator { public: unsigned int unmodeledState[8057]; unsigned int numExpressions; virtual void onLocalDefAssignmentEnd(unsigned int numExpressions); };
// src: PC_PDB_2019 0x141a23d30
void CodeGenerator::onLocalDefAssignmentEnd(unsigned int count) { numExpressions = count; }
} }
}   // namespace f4m_141a23d30

// @f4 0x141a23d40
namespace f4m_141a23d40 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x7dec];
    int m7dec; // +0x7dec
};

Object* FUN_141a26d20(void*);

void FUN_141a23d40(Object2* apArg1)
{
    FUN_141a26d20(apArg1)->m0 = 0;
    apArg1->m7dec = 0;
}
}   // namespace f4m_141a23d40

// @f4 0x141a23d70
namespace f4m_141a23d70 {
void FUN_141a271f0(void*, int, int);

void FUN_141a23d70(void* apArg1)
{
    FUN_141a271f0(apArg1, 0, 0);
}
}   // namespace f4m_141a23d70

// @f4 0x141a23d80
namespace f4m_141a23d80 {
extern uint64_t FUN_141a26c50(void);
extern uint64_t FUN_141a26c70(uint64_t);
extern void FUN_141a489d0(uint64_t, uint64_t);
extern void FUN_141a54cb0(uint64_t);
extern uint64_t FUN_141a54d90(uint64_t);

void FUN_141a23d80(int64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  value2 = FUN_141a26c70((uint64_t)(argument1));
  value2 = FUN_141a54d90((uint64_t)(value2 + 0x17c0));
  if (value2 == 0) {
    return;
  }
  FUN_141a489d0((uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  return;
}
}   // namespace f4m_141a23d80

// @f4 0x141a23ec0
namespace f4m_141a23ec0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum Opcode
        {
            OP_CLOSE = 65
        };

        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            class iterator
            {
            public:
                iterator(HksDynamicVector* vector, Node* node, T* ptr, unsigned int index)
                    : m_vector(vector), m_node(node), m_ptr(ptr), m_index(index)
                {
                }

                T* get() const { return m_ptr; }

                T* prev()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data)
                        {
                            m_node = m_node->m_prev;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data + (N - 1);
                                --m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            --m_ptr;
                            --m_index;
                        }
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getEndIterator()
            {
                if (m_top)
                {
                    iterator it(this, m_current, m_end, m_size);
                    it.prev();
                    return it;
                }
                return iterator(this, 0, 0, 0);
            }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            class BlockState
            {
            public:
                int m_breakList;
                int m_hasUpvalue;
                int m_isBreakable;
                unsigned short m_numActiveLocals;
            };

            class FunctionGenerationState
            {
            public:
                char m_header[0x260];
                HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
            };

            virtual void onBreak();

        protected:
            FunctionGenerationState& getTopFun() const;
            unsigned int appendCodeABC(Opcode op, int a, int b, int c);
            unsigned int appendCodeJump();
            void concatJumpLists(int& list, int jump);
            void signalError(const char* message);
        };

        // src: PC_PDB_2019 0x141a23ec0
        // Lua 5.1 breakstat: walk the blocks outwards to the nearest breakable one, closing upvalues on the way.
        void CodeGenerator::onBreak()
        {
            HksDynamicVector<BlockState, 16, 2>::iterator i = getTopFun().m_localBlocks.getEndIterator();
            int upval = 0;
            while (i.get() && !i.get()->m_isBreakable)
            {
                upval |= i.get()->m_hasUpvalue;
                i.prev();
            }
            BlockState* bl = i.get();
            if (!bl)
            {
                signalError("Break instruction not allowed: no enclosing loop to break.");
                return;
            }
            if (upval)
                appendCodeABC(OP_CLOSE, bl->m_numActiveLocals, 0, 0);
            concatJumpLists(bl->m_breakList, appendCodeJump());
        }
    }
}
}   // namespace f4m_141a23ec0
