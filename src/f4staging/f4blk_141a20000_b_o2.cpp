// src/f4staging/f4blk_141a20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a2b190
namespace f4m_141a2b190 {
// src: PC_PDB_2019 0x141a2b190
// Havok Script code generator: puts the table expression in a register, builds a constant-string key for the field
// name and turns the expression into an indexed access (table.name).

namespace hkbInternal
{
namespace hks
{
class InternString;

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        ExpDescription() : m_pJumpListHead(m_jumpListSentinel), m_pJumpListEnd(m_jumpListSentinel - 1) {}

        uint8_t unk00[0x40];
        char m_jumpListSentinel[0x10];
        char* m_pJumpListHead;
        char* m_pJumpListEnd;
        uint8_t unk60[0x10];
    };

    void generateField(InternString* name, ExpDescription& exp);

protected:
    unsigned int fixExpressionToAnyRegister(ExpDescription& exp);
    void initConstantString(ExpDescription& exp, InternString* str);
    void indexExpression(ExpDescription& table, ExpDescription& key);
};

void CodeGenerator::generateField(InternString* name, ExpDescription& exp)
{
    fixExpressionToAnyRegister(exp);
    ExpDescription key;
    initConstantString(key, name);
    indexExpression(exp, key);
}
}
}
}   // namespace f4m_141a2b190

// @f4 0x141a2b210
namespace f4m_141a2b210 {
struct Args_141a2b210
{
    int32_t kind;                 
    uint32_t unk04;               
    int32_t unk08;                
    uint8_t unk0c[0x2c];          
    int32_t unk38;                
    uint32_t unk3c;               
};
void FUN_141a29270(void*,void*);
uint32_t FUN_141a29fd0(void*);
int32_t FUN_141a2b330(void* self, Args_141a2b210* args, uint32_t mode);
void FUN_141a2b5f0(void* self, Args_141a2b210* args);
void FUN_141a2b400(void*,uint32_t*,uint32_t);
void FUN_141a2b7e0(void*,uint32_t);

void FUN_141a2b210(void* self, Args_141a2b210* args)
{
    FUN_141a29270(self, (void*)args);

    int32_t value;
    switch (args->kind)
    {
    case 2:
    case 4:
    case 5:
        value = -1;
        break;
    case 3:
        value = FUN_141a29fd0(self);
        break;
    case 11:
        FUN_141a2b5f0(self, args);
        value = args->unk08;
        break;
    default:
        value = FUN_141a2b330(self, args, 0);
        break;
    }

    FUN_141a2b400(self, &args->unk3c, value);
    FUN_141a2b7e0(self, args->unk38);
    args->unk38 = -1;
}
}   // namespace f4m_141a2b210

// @f4 0x141a2b2a0
namespace f4m_141a2b2a0 {
namespace hkbInternal {
namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        enum Kind {
            KIND_NIL = 1,
            KIND_TRUE = 2,
            KIND_FALSE = 3,
            KIND_JUMP = 11
        };

        Kind m_kind;                // 00
        union {
            int m_info;
            double m_number;
            void* m_pointer;
        };                          // 08
        uint8_t unk10[0x38 - 0x10];
        int m_trueJumps;            // 38
        int m_falseJumps;           // 3C
    };

protected:
    void emitGoIfFalse(ExpDescription& e);

    void transformToRegister(ExpDescription& e);
    int emitJumpOnCondition(ExpDescription& e, int condition);
    unsigned int appendCodeJump();
    void concatJumpLists(int& list, int jump);
    void patchJumpsToHere(int list);
};

// src: PC_PDB_2019 0x141a2b2a0
void CodeGenerator::emitGoIfFalse(ExpDescription& e)
{
    int jump;
    transformToRegister(e);
    switch (e.m_kind) {
    case ExpDescription::KIND_NIL:
    case ExpDescription::KIND_FALSE:
        jump = -1;
        break;
    case ExpDescription::KIND_TRUE:
        jump = appendCodeJump();
        break;
    case ExpDescription::KIND_JUMP:
        jump = e.m_info;
        break;
    default:
        jump = emitJumpOnCondition(e, 1);
        break;
    }
    concatJumpLists(e.m_trueJumps, jump);
    patchJumpsToHere(e.m_falseJumps);
    e.m_falseJumps = -1;
}

}
}
}   // namespace f4m_141a2b2a0

// @f4 0x141a2b330
namespace f4m_141a2b330 {
namespace hkbInternal {

struct hksInstruction
{
    unsigned int word;
};

namespace hks {

enum Opcode
{
    OP_A = 1,
    OP_B = 0x3d
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    void decrement() throw();
    T* m_data;
    unsigned int m_size;
};

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        int m_kind;                 // 0x00
        int pad04;
        int m_index;                // 0x08
    };

    class FunctionGenerationState
    {
    public:
        char pad0[0x3a8];
        HksDynamicVector<hksInstruction, 256, 2> m_instructions;    // 0x3a8
        char pad3b8[0x7f0 - 0x3a8 - sizeof(HksDynamicVector<hksInstruction, 256, 2>)];
        HksDynamicVector<unsigned int, 256, 2> m_lines;             // 0x7f0
    };

protected:
    FunctionGenerationState& getTopFun() const throw();
    unsigned int& getTopFunInst(unsigned int index) const throw();
    void transformToAnyRegister(ExpDescription& e) throw();
    void freeExpressionTemporary(ExpDescription& e) throw();
    unsigned int emitBooleanJmp(Opcode op, int a, unsigned int b, int c) throw();
    int emitJumpOnCondition(ExpDescription& exp, int cond);
};

// src: PC_PDB_2019 0x141a2b330
int CodeGenerator::emitJumpOnCondition(ExpDescription& exp, int cond)
{
    if (exp.m_kind == 12)
    {
        unsigned int inst = getTopFunInst(exp.m_index);
        unsigned char opcode = (unsigned char)((inst >> 25) & 0x7f);
        if (opcode == 0x36)
        {
            getTopFun().m_instructions.decrement();
            getTopFun().m_lines.decrement();
            return emitBooleanJmp(OP_A, (inst >> 17) & 0xff, 0, cond == 0);
        }
    }
    transformToAnyRegister(exp);
    freeExpressionTemporary(exp);
    return emitBooleanJmp(OP_B, 0xff, exp.m_index, cond);
}

} }
}   // namespace f4m_141a2b330

// @f4 0x141a2b400
namespace f4m_141a2b400 {
namespace hkbInternal { namespace hks {

// Generates bytecode for one compiled Lua function.
class CodeGenerator {
protected:
    void concatJumpLists(int& list, int newJump);
    int getJumpTarget(unsigned pc);
    void setJumpTarget(unsigned pc, int target);

    uint8_t unk00[0x10];
};

// Appends the jump list newJump to the end of list.
// src: PC_PDB_2019 0x141a2b400
void CodeGenerator::concatJumpLists(int& list, int newJump)
{
    if (newJump == -1)
        return;
    if (list == -1) {
        list = newJump;
    } else {
        int pc = list;
        int next;
        while ((next = getJumpTarget(pc)) != -1)
            pc = next;
        setJumpTarget(pc, newJump);
    }
}

} }
}   // namespace f4m_141a2b400

// @f4 0x141a2b510
namespace f4m_141a2b510 {
struct Object;

struct Object
{
    uint8_t pad0[0x7e8];
    int m7e8; // +0x7e8
    uint8_t pad7ec[0x780];
    int mf6c; // +0xf6c
};

Object* FUN_141a26c70(void*);

int FUN_141a2b510(void* apArg1)
{
    Object* result = (Object*)FUN_141a26c70(apArg1);
    Object* result2 = (Object*)FUN_141a26c70(apArg1);
    result2->mf6c = result->m7e8;
    Object* result3 = (Object*)FUN_141a26c70(apArg1);
    return result3->m7e8;
}
}   // namespace f4m_141a2b510

// @f4 0x141a2b560
namespace f4m_141a2b560 {
// src: PC_PDB_2019 0x141a2b560
//
// CodeGenerator::isTestOpcode: only a handful of the compiler's opcodes compare
// their operands and push a truth value, so the opcode is matched against that
// set.

namespace hkbInternal
{
namespace hks
{
enum Opcode
{
	kOpcode_Test1 = 1,
	kOpcode_Test4 = 4,
	kOpcode_Test5 = 5,
	kOpcode_Test14 = 14,
	kOpcode_Test56 = 56,
	kOpcode_Test57 = 57,
	kOpcode_Test58 = 58,
	kOpcode_Test59 = 59,
	kOpcode_Test61 = 61,
	kOpcode_Last = 0x3d
};

class CodeGenerator
{
public:
	int isTestOpcode(Opcode op) const;
};

int CodeGenerator::isTestOpcode(Opcode op) const
{
	return op == kOpcode_Test1 || op == kOpcode_Test4 || op == kOpcode_Test5 ||
	       op == kOpcode_Test14 || op == kOpcode_Test56 || op == kOpcode_Test57 ||
	       op == kOpcode_Test58 || op == kOpcode_Test59 || op == kOpcode_Test61;
}
}
}
}   // namespace f4m_141a2b560

// @f4 0x141a2b590
namespace f4m_141a2b590 {
namespace hkbInternal {

namespace hks {

enum Opcode : int;

class CodeGenerator {
protected:
    unsigned int* getJumpControlInstruction(unsigned int index);
    unsigned int& getTopFunInst(unsigned int index) const;
    int isTestOpcode(Opcode opcode) const;
};

// src: PC_PDB_2019 0x141a2b590
unsigned int* CodeGenerator::getJumpControlInstruction(unsigned int index)
{
    if (index >= 1) {
        const unsigned int preceding = getTopFunInst(index - 1);
        const Opcode opcode = static_cast<Opcode>(static_cast<signed char>(preceding >> 25) & 0x7f);
        if (isTestOpcode(opcode))
            return &getTopFunInst(index - 1);
    }
    return &getTopFunInst(index);
}

}
}
}   // namespace f4m_141a2b590

// @f4 0x141a2b5f0
namespace f4m_141a2b5f0 {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            MASK_A = 0xff
        };

        class CodeGenerator
        {
        public:
            class ExpDescription
            {
            public:
                int m_kind;
                union
                {
                    unsigned int info;
                    void* ptr;
                } m_data;
            };

            void invertJump(ExpDescription& exp);

        protected:
            unsigned int* getJumpControlInstruction(unsigned int pc);
        };

        // Negates the condition of the test instruction controlling exp's jump (flips its A argument).
        // src: PC_PDB_2019 0x141a2b5f0
        void CodeGenerator::invertJump(ExpDescription& exp)
        {
            unsigned int* pc = getJumpControlInstruction(exp.m_data.info);
            const int a = static_cast<unsigned char>(*pc) == 0;
            *pc = (*pc & ~static_cast<unsigned int>(MASK_A)) | (a & MASK_A);
        }
    }
}
}   // namespace f4m_141a2b5f0

// @f4 0x141a2b620
namespace f4m_141a2b620 {
extern uint64_t FUN_141a26ca0(void);

int FUN_141a2b620(uint64_t argument1,int argument2)
{
  uint32_t *value1;
  int value2;

  value1 = (uint32_t *)FUN_141a26ca0();
  value2 = ((*value1 >> 8) & 0x1ffff) - 0xffff;
  if (value2 == -1) {
    return -1;
  }
  return argument2 + 1 + value2;
}
}   // namespace f4m_141a2b620

// @f4 0x141a2b660
namespace f4m_141a2b660 {
// src: PC_PDB_2019 0x141a2b660
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
  int patchTestsetToRegister(unsigned int node, unsigned int reg);
protected:
  unsigned int* getJumpControlInstruction(unsigned int node);
};
int CodeGenerator::patchTestsetToRegister(unsigned int node, unsigned int reg)
{
  unsigned int* p = getJumpControlInstruction(node);
  unsigned int i = *p;
  if (((unsigned char)(i >> 25) & 0x7f) != 0x3d)
    return 0;
  if (reg == 0xff || reg == (unsigned char)(i >> 17)) {
    unsigned long long b1 = ((unsigned char*)p)[1];
    *p = ((unsigned int)(b1 << 8) & 0x1ff00) | (unsigned char)(i >> 17) | 0x2000000;
    return 1;
  }
  *p = (i ^ reg) & 0xff ^ i;
  return 1;
}
}
}
}   // namespace f4m_141a2b660

// @f4 0x141a2b6f0
namespace f4m_141a2b6f0 {
extern uint32_t FUN_141a2b620(uint64_t, uint32_t);
extern void FUN_141a2b660(uint64_t, uint32_t, uint64_t);

void FUN_141a2b6f0(uint64_t argument1,int argument2)
{
  for (; argument2 != -1; argument2 = FUN_141a2b620((uint64_t)(argument1), (uint32_t)(argument2))) {
    FUN_141a2b660((uint64_t)(argument1), (uint32_t)(argument2), (uint64_t)(0xff));
  }
  return;
}
}   // namespace f4m_141a2b6f0

// @f4 0x141a2b750
namespace f4m_141a2b750 {
// src: PC_PDB_2019 0x141a2b750
// hkbInternal::hks::CodeGenerator::hasJumps
// Reports whether the two exit jump lists of an expression differ, which means the
// expression contains jumps.

namespace hkbInternal
{
namespace hks
{
    class CodeGenerator
    {
    public:
        class ExpDescription
        {
        public:
            int m_kind;                  // 0x00
            unsigned __int64 m_data[6];  // 0x08
            int m_trueExitsJumpList;     // 0x38
            int m_falseExitsJumpList;    // 0x3c
        };

    protected:
        int hasJumps(ExpDescription const& exp) const;
    };
}
}

int hkbInternal::hks::CodeGenerator::hasJumps(hkbInternal::hks::CodeGenerator::ExpDescription const& exp) const
{
    return exp.m_trueExitsJumpList != exp.m_falseExitsJumpList;
}
}   // namespace f4m_141a2b750

// @f4 0x141a2b770
namespace f4m_141a2b770 {
struct Target_141a297f0;

struct Object_141a2b770
{
    uint8_t unk000[0x7e8];
    int field7E8;
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a2b7e0(void*, uint32_t);
void FUN_141a2b8e0(Object_141a2b770* self, int value, int value2, int value3, int value4);

void FUN_141a2b770(Object_141a2b770* self, int value, int compare)
{
    Object_141a2b770* obj = reinterpret_cast<Object_141a2b770*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)));
    if (compare == obj->field7E8) {
        FUN_141a2b7e0(self, value);
    } else {
        FUN_141a2b8e0(self, value, compare, 0xff, compare);
    }
}
}   // namespace f4m_141a2b770

// @f4 0x141a2b7e0
namespace f4m_141a2b7e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc40];
    unsigned char mc40; // +0xc40
};

Object* FUN_141a26c70(void*);
void FUN_141a2b400(void*, void*, int);
void FUN_141a2b510(void*, int);

void FUN_141a2b7e0(void* apArg1, int apArg2)
{
    FUN_141a2b510(apArg1, apArg2);
    FUN_141a2b400(apArg1, &FUN_141a26c70(apArg1)->mc40, apArg2);
}
}   // namespace f4m_141a2b7e0

// @f4 0x141a2b820
namespace f4m_141a2b820 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class CodeGenerator
{
protected:
    unsigned int* getJumpControlInstruction(unsigned int index);
    int getJumpTarget(unsigned int index);
public:
    int FUN_141a2b820(int index);
};

int CodeGenerator::FUN_141a2b820(int index)
{
    while (index != -1)
    {
        unsigned int* instruction = getJumpControlInstruction(index);
        uint8_t control = ((*instruction >> 0x19) & 0x7f);
        if (control != 0x3d)
            return 1;
        index = getJumpTarget(index);
    }
    return 0;
}

}
}
}   // namespace f4m_141a2b820

// @f4 0x141a2b880
namespace f4m_141a2b880 {
namespace hkbInternal { namespace hks {
enum Opcode { OPCODE_LOADBOOL = 13 };
class CodeGenerator {
protected:
    int emitCurrentLabel();
    unsigned appendCodeABC(Opcode op, int a, int b, int c);
public:
    unsigned emitLabelledLoadbool(unsigned reg, int val, int jumpList);
};
}}

// src: PC_PDB_2019 0x141a2b880
unsigned hkbInternal::hks::CodeGenerator::emitLabelledLoadbool(unsigned reg, int val, int jumpList) {
    emitCurrentLabel();
    return appendCodeABC(OPCODE_LOADBOOL, reg, val != 0, jumpList);
}
}   // namespace f4m_141a2b880

// @f4 0x141a2b8e0
namespace f4m_141a2b8e0 {
namespace hkbInternal {
namespace hks {

// Turns the parser's events into bytecode for the behavior Lua VM.  src: PC_PDB_2019
class CodeGenerator {
protected:
    void setJumpTarget(unsigned int pc, int target);
    int getJumpTarget(unsigned int pc);
    int patchTestsetToRegister(unsigned int pc, unsigned int reg);
    void patchJumpListAux(int list, int vtarget, unsigned int reg, int dtarget);
};

// Walks a list of pending jumps, sending each to vtarget when its test-and-set can deliver
// its value into reg and to dtarget otherwise.
// src: PC_PDB_2019 0x141a2b8e0
void CodeGenerator::patchJumpListAux(int list, int vtarget, unsigned int reg, int dtarget)
{
    while (list != -1) {
        int next = getJumpTarget(list);
        if (patchTestsetToRegister(list, reg))
            setJumpTarget(list, vtarget);
        else
            setJumpTarget(list, dtarget);
        list = next;
    }
}

}
}
}   // namespace f4m_141a2b8e0

// @f4 0x141a2b970
namespace f4m_141a2b970 {
// src: PC_PDB_2019 0x141a2b970
struct FunctionGenerationState { char pad0[0x7e8]; int m_a; char pad1[0xc40 - 0x7ec]; int m_pendingJumps; };
struct CodeGenerator { char pad[1]; };
FunctionGenerationState& FUN_141a26c70(const CodeGenerator* cg);
void FUN_141a2b8e0(CodeGenerator* cg, int a, int b, unsigned int c, int d);
void FUN_141a2b970(CodeGenerator* self)
{
  FUN_141a2b8e0(self, FUN_141a26c70(self).m_pendingJumps, FUN_141a26c70(self).m_a, 0xff, FUN_141a26c70(self).m_a);
  FUN_141a26c70(self).m_pendingJumps = -1;
}
}   // namespace f4m_141a2b970

// @f4 0x141a2b9f0
namespace f4m_141a2b9f0 {
uint32_t FUN_141a2b9f0(void* unused, uint32_t value)
{
    uint32_t result = 0;
    uint32_t v = value;

    if (v >= 0x10)
    {
        do
        {
            v = (v + 1) >> 1;
            ++result;
        } while (v >= 0x10);
    }

    if (v < 8)
        return v;

    return (result << 3) + 8 | (v - 8);
}
}   // namespace f4m_141a2b9f0

// @f4 0x141a2ba30
namespace f4m_141a2ba30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void FUN_141a2ba30(Object* apArg1)
{
    apArg1->m20->vf1();
}
}   // namespace f4m_141a2ba30

// @f4 0x141a2ba50
namespace f4m_141a2ba50 {
extern void FUN_141a05f50(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a2ba30(uint64_t, uint64_t);

void FUN_141a2ba50(uint64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint8_t buffer408 [1024];

  FUN_141a05f50((uint64_t)(buffer408), (uint64_t)(0x400), (uint64_t)(argument2), (uint64_t)(argument3 + 0x14));
  FUN_141a2ba30((uint64_t)(argument1), (uint64_t)(buffer408));
  return;
}
}   // namespace f4m_141a2ba50

// @f4 0x141a2ba90
namespace f4m_141a2ba90 {
extern void FUN_141a05f50(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a2ba30(uint64_t, uint64_t);

void FUN_141a2ba90(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t buffer408 [1024];

  FUN_141a05f50((uint64_t)(buffer408), (uint64_t)(0x400), (uint64_t)(argument2), (uint64_t)(argument3));
  FUN_141a2ba30((uint64_t)(argument1), (uint64_t)(buffer408));
  return;
}
}   // namespace f4m_141a2ba90

// @f4 0x141a2bad0
namespace f4m_141a2bad0 {
extern void FUN_141a05f50(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a2ba30(uint64_t, uint64_t);

void FUN_141a2bad0(uint64_t argument1,uint64_t argument2,int64_t argument3,int64_t argument4)
{
  uint8_t buffer408 [1024];

  FUN_141a05f50((uint64_t)(buffer408), (uint64_t)(0x400), (uint64_t)(argument2), (uint64_t)(argument3 + 0x14), (uint64_t)(argument4 + 0x14));
  FUN_141a2ba30((uint64_t)(argument1), (uint64_t)(buffer408));
  return;
}
}   // namespace f4m_141a2bad0

// @f4 0x141a2bb20
namespace f4m_141a2bb20 {
extern void FUN_141a05f50(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a2ba30(uint64_t, uint64_t);

void FUN_141a2bb20(uint64_t argument1,uint64_t argument2,int64_t argument3,int64_t argument4, int64_t argument5)
{
  uint8_t buffer408 [1024];

  FUN_141a05f50((uint64_t)(buffer408), (uint64_t)(0x400), (uint64_t)(argument2), (uint64_t)(argument3 + 0x14), (uint64_t)(argument4 + 0x14), (uint64_t)(argument5 + 0x14));
  FUN_141a2ba30((uint64_t)(argument1), (uint64_t)(buffer408));
  return;
}
}   // namespace f4m_141a2bb20

// @f4 0x141a2bb80
namespace f4m_141a2bb80 {
struct LocalBuffer_141a2bb80
{
    uint8_t data[0x400];
};

extern uint64_t DAT_14383b5e0[];

void FUN_141a05f50(LocalBuffer_141a2bb80* buffer, uint32_t size, void* source, const char* suffix, uint64_t tag);
void FUN_141a2ba30(void*,void*);

void FUN_141a2bb80(void* object, void* source, const char* suffix, int index)
{
    LocalBuffer_141a2bb80 buffer;
    uint64_t tag = DAT_14383b5e0[(int64_t)index];

    FUN_141a05f50(&buffer, 0x400, source, suffix + 0x14, tag);
    FUN_141a2ba30(object, (void*)&buffer);
}
}   // namespace f4m_141a2bb80

// @f4 0x141a2bbe0
namespace f4m_141a2bbe0 {
// src: PC_PDB_2019 0x141a2bbe0
namespace hkbInternal {
namespace hks {

class InternString {
public:
    char m_hdr[8];
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[36];
};

struct LuaImpl;

} // namespace hks

struct lua_State {
    char m_pad[16];
    hks::LuaImpl* m_impl;
};

namespace hks {

struct StringTable {
    InternString* internPinned(lua_State* state, const char* buffer, unsigned __int64 length);
};

struct LuaImpl {
    char m_pad[0x1a8];
    StringTable m_stringTable;
};

template <typename T, int A, int B>
class HksDynamicVector {
public:
    void reset();

    struct Chunk {
        char m_pad[0x40];
        T* m_data;
        Chunk* m_next;
    };

    char m_pad0[96];
    Chunk* m_first;
    Chunk* m_last;
    unsigned __int64 m_count;
    T* m_end;
    char m_pad1[16];
};

class CodeGenerator {
public:
    struct NamePart {
        InternString* m_name;
        int m_kind;
        int m_pad;
    };

    InternString* buildFunctionName();

private:
    char m_pad0[16];
    lua_State* m_state;
    char m_pad1[1240 - 24];
    HksDynamicVector<NamePart, 4, 2> m_functionNameStack;
};

InternString* CodeGenerator::buildFunctionName()
{
    char buffer[512];
    unsigned __int64 length = 0;
    HksDynamicVector<NamePart, 4, 2>* functionNameStack = &m_functionNameStack;

    if (functionNameStack->m_count != 0) {
        HksDynamicVector<NamePart, 4, 2>::Chunk* chunk = functionNameStack->m_first;
        NamePart* elem = chunk->m_data;
        if (elem != nullptr) {
            NamePart* end = functionNameStack->m_end;
            for (;;) {
                switch (elem->m_kind) {
                case 1:
                    buffer[length++] = '.';
                    break;
                case 2:
                    buffer[length++] = ':';
                    break;
                default:
                    break;
                }
                {
                    unsigned __int64 partLength = elem->m_name->m_lengthbits & 0x3fffffffffffffffULL;
                    unsigned __int64 copyLength = 0x200 - length;
                    if (partLength < copyLength)
                        copyLength = partLength;
                    memcpy(buffer + length, elem->m_name->m_data, copyLength);
                    length += copyLength;
                }
                if (elem == chunk->m_data + 3) {
                    chunk = chunk->m_next;
                    if (chunk != nullptr) {
                        elem = chunk->m_data;
                    } else {
                        elem = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++elem;
                }
                if (elem == end)
                    break;
                if (elem == nullptr)
                    break;
            }
        }
    }

    functionNameStack->reset();

    buffer[length < 0x1ff ? length : 0x1ff] = 0;

    if (length != 0)
        return m_state->m_impl->m_stringTable.internPinned(m_state, buffer, length);

    return nullptr;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2bbe0

// @f4 0x141a2bd50
namespace f4m_141a2bd50 {
// hkbInternal::hks::SimpleCompilerState::signalError(const char*, const CompilerToken&)
// src: PC_PDB_2019 0x141a2bd50 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Pushes "<source>:<line>: <message>" (plus " near '<token>'" for a real token) and raises a syntax error.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (lua_Debug, the Lua 5.1 activation record with Havok Script's extra fields)
    struct lua_Debug
    {
        int event;                   // 000
        const char* name;            // 008
        const char* namewhat;        // 010
        const char* what;            // 018
        const char* source;          // 020
        int currentline;             // 028
        int nups;                    // 02c
        int nparams;                 // 030
        int ishksfunc;               // 034
        int linedefined;             // 038
        int lastlinedefined;         // 03c
        char short_src[512];         // 040
        int callstack_level;         // 240
        int is_tail_call;            // 244
    };

    // src: reasoned (Havok Script error codes; the compiler raises -4)
    enum HksError
    {
        HKS_ERRSYNTAX = -4
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
    const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
    void hksi_lua_concat(lua_State* s, int n);
    int hksi_hks_error(lua_State* s, HksError err);

namespace hks
{
    void fillInShortSource(char* out, size_t bufflen, const char* source);

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    // src: Havok Script (CallStack, reduced)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;       // 00
        void* m_lastrecord;    // 08
        void* m_current;       // 10
        void* m_current_lua_pc;   // 18
        void* m_hook_return_addr; // 20
        int m_hook_level;         // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };

    // src: Havok Script (InternString: header, then the characters at +0x14)
    class InternString
    {
    public:
        const char* getData() const { return m_data; }

        void* m_next;            // 00
        size_t m_lengthBits;     // 08
        unsigned int m_hash;     // 10
        char m_data[1];          // 14
    };

    class CompilerToken
    {
    public:
        int m_id;   // 00
        union
        {
            float m_number;
            InternString* m_string;
            unsigned __int64 m_literalInt;
        };          // 08
    };

    class CompilerLexer;

    // src: RTTI (vtable of SimpleCompilerState; slot names from the shared symbol map, 6 and 7 unnamed)
    class CompilerStateInterface
    {
    public:
        virtual ~CompilerStateInterface() {}
        virtual void signalError(const char* message, const CompilerToken& token) = 0;
        virtual void signalError(const char* message) = 0;
        virtual unsigned int getCurrentLine() = 0;
        virtual InternString* getSourceName() = 0;
        virtual unsigned int getLastLine() = 0;
        virtual void VirtualSlot06() = 0;
        virtual void VirtualSlot07() = 0;
        virtual CompilerLexer* getLexer() const = 0;
    };
}

    struct lua_State
    {
        void* m_header[2];            // 00
        void* m_global;               // 10
        hks::CallStack m_callStack;   // 18
        hks::ApiStack m_apistack;     // 48
    };

namespace hks
{
    inline void checkApiStack(lua_State* s, int n)
    {
        if (s->m_apistack.top + n > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, n);
    }

    class SimpleCompilerState : public CompilerStateInterface
    {
    public:
        virtual void signalError(const char* message, const CompilerToken& token);
        virtual void signalError(const char* message);
        virtual unsigned int getCurrentLine();
        virtual InternString* getSourceName();
        virtual unsigned int getLastLine();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual CompilerLexer* getLexer() const;
        virtual void pushTokenText(const CompilerToken& token);

        lua_State* m_state;                    // 08
        CompilerLexer* m_lexer;                // 10
        InternString* m_internedSourceName;    // 18
    };

    void SimpleCompilerState::signalError(const char* message, const CompilerToken& token)
    {
        checkApiStack(m_state, 4);
        lua_Debug ar;
        ar.source = getSourceName()->getData();
        fillInShortSource(ar.short_src, sizeof(ar.short_src), ar.source);
        hksi_lua_pushfstring(m_state, "%s:%d: %s", ar.short_src, getCurrentLine(), message);
        if (token.m_id > 0)
        {
            hksi_lua_pushlstring(m_state, " near '", 7);
            pushTokenText(token);
            hksi_lua_pushlstring(m_state, "'", 1);
            hksi_lua_concat(m_state, 4);
        }
        hksi_hks_error(m_state, HKS_ERRSYNTAX);
    }
}
}
}   // namespace f4m_141a2bd50

// @f4 0x141a2be50
namespace f4m_141a2be50 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_141a2be50(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1;
  value2 = ((Callback0R)(*(uint64_t *)(value1 + 0x38)))();
                     ((Callback3V)(*(uint64_t *)(value1 + 0x10)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value2));
  return;
}
}   // namespace f4m_141a2be50

// @f4 0x141a2be90
namespace f4m_141a2be90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141a1ed10(void*);

void FUN_141a2be90(Object* apArg1)
{
    FUN_141a1ed10(apArg1->m10);
}
}   // namespace f4m_141a2be90

// @f4 0x141a2bea0
namespace f4m_141a2bea0 {
// src: PC_PDB_2019 0x141a2bea0
struct InternString;
struct lua_State;
struct StringTable;
struct CompilerLexer;
struct GlobalState { char pad[0x1a8]; char stringTable; };
struct LuaStateG { char pad[0x10]; GlobalState* m_global; };
const char* FUN_141a1ed00(const CompilerLexer* lexer);
InternString* FUN_141a06a10(void* table, lua_State* L, const char* s, unsigned long long len);

struct SimpleCompilerState {
  virtual void v0();
  lua_State* m_state;
  CompilerLexer* m_lexer;
  InternString* m_internedSourceName;
  InternString* getSourceName();
};
InternString* FUN_141a2bea0(SimpleCompilerState* self)
{
  if (!self->m_internedSourceName) {
    unsigned long long len = strlen(FUN_141a1ed00(self->m_lexer));
    const char* name = FUN_141a1ed00(self->m_lexer);
    lua_State* L = self->m_state;
    self->m_internedSourceName = FUN_141a06a10(&((LuaStateG*)L)->m_global->stringTable, L, name, len);
  }
  return self->m_internedSourceName;
}
}   // namespace f4m_141a2bea0

// @f4 0x141a2bf10
namespace f4m_141a2bf10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x5c];
    int m5c; // +0x5c
};


int FUN_141a2bf10(Object* apArg1)
{
    return apArg1->m10->m5c;
}
}   // namespace f4m_141a2bf10

// @f4 0x141a2bf20
namespace f4m_141a2bf20 {
namespace hkbInternal {
struct lua_State;

void hksi_lua_pushlstring(lua_State* state, const char* text, size_t length);

namespace hks {
struct InternString;

class CompilerToken {
public:
    int m_id;
    int unk04;
    union {
        float m_number;
        InternString* m_string;
        uint64_t m_literalInt;
    };

    void toString(char* buffer, size_t size) const;
};

class HksCharacterBuffer {
public:
    const char* getBuffer() const;
};

class CompilerLexer {
public:
};

class CompilerStateInterface {
public:
    virtual ~CompilerStateInterface();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void pushTokenText(const CompilerToken& token);
};

class SimpleCompilerState : public CompilerStateInterface {
public:
    lua_State* m_state;
    CompilerLexer* m_lexer;
    InternString* m_internedSourceName;

    virtual void pushTokenText(const CompilerToken& token);
};
}
}

hkbInternal::hks::HksCharacterBuffer* FUN_141a1ed20(hkbInternal::hks::CompilerLexer* lexer);
size_t FUN_141a1e720(const hkbInternal::hks::HksCharacterBuffer* buffer);

// src: PC_PDB_2019 0x141a2bf20
void hkbInternal::hks::SimpleCompilerState::pushTokenText(const CompilerToken& token) {
    char outBuffer[129];
    switch (token.m_id) {
    case 0x40001f:
    case 0x400022:
    case 0x400023: {
        HksCharacterBuffer* tokBuffer = FUN_141a1ed20(m_lexer);
        size_t length = FUN_141a1e720(tokBuffer);
        const char* text = tokBuffer->getBuffer();
        hksi_lua_pushlstring(m_state, text, length);
        break;
    }
    default: {
        token.toString(outBuffer, 128);
        hksi_lua_pushlstring(m_state, outBuffer, strlen(outBuffer));
        break;
    }
    }
}
}   // namespace f4m_141a2bf20

// @f4 0x141a2bfe0
namespace f4m_141a2bfe0 {
namespace hkbInternal
{
struct hksInstruction;
union HksValue
{
    void* ptr;
    float number;
};
struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{

class GenericChunkHeader
{
    uintptr_t flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
class HksGlobal;
class CallStack
{
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* last;
    ActivationRecord* current;
    const hksInstruction* currentPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
class InternString : public GenericChunkHeader
{
    uint64_t lengthAndFlags;
    unsigned hash;
public:
    char text[1];
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

const char* hks_obj_tolstring(lua_State*, HksObject*, size_t*);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);

inline void lua_pushstring(lua_State* state, const char* text)
{
    if (!text)
    {
        HksObject* top = state->m_apistack.top;
        top->t = 0;
        state->m_apistack.top = top + 1;
    }
    else
        hksi_lua_pushlstring(state, text, strlen(text));
}

namespace hks
{
class CompilerToken
{
public:
    int m_id;
    union
    {
        float m_number;
        InternString* m_string;
    };
    void toString(char*, size_t) const;
};

class SimpleCompilerState
{
public:
    virtual void pushTokenText(const CompilerToken&);
protected:
    lua_State* state;
};

class Preprocessor
{
public:
    class PreprocessorStateProxy : public SimpleCompilerState
    {
    public:
        virtual void pushTokenText(const CompilerToken& token);
    };
};

// src: PC_PDB_2019 0x141a2bfe0
void Preprocessor::PreprocessorStateProxy::pushTokenText(const CompilerToken& token)
{
    switch (token.m_id)
    {
    case 0x40001f:
    {
        lua_State* s = state;
        float value = token.m_number;
        HksObject* top = s->m_apistack.top;
        top->v.number = value;
        top->t = 3;
        s->m_apistack.top = top + 1;

        HksObject* number = state->m_apistack.top - 1;
        const char* text = number < state->m_apistack.base ? 0 : hks_obj_tolstring(state, number, 0);
        lua_pushstring(state, text);

        s = state;
        top = s->m_apistack.top;
        for (ptrdiff_t i = -2; i < 0; ++i)
            top[i] = top[i + 1];
        s->m_apistack.top = top - 1;
        break;
    }
    case 0x400022:
    case 0x400023:
        lua_pushstring(state, token.m_string->text);
        break;
    default:
        char outBuffer[144];
        token.toString(outBuffer, 128);
        lua_pushstring(state, outBuffer);
    }
}
}
}
}   // namespace f4m_141a2bfe0
