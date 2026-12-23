// src/f4staging/f4blk_141a20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a24010
namespace f4m_141a24010 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onPrefixSubExpressionStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onPrefixSubExpressionStart()
{
}
}   // namespace f4m_141a24010

// @f4 0x141a24020
namespace f4m_141a24020 {
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a29270(uint64_t, uint64_t);

void FUN_141a24020(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a26d20();
  FUN_141a29270((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24020

// @f4 0x141a24050
namespace f4m_141a24050 {
struct Object;

struct Object
{
    uint8_t pad0[0x3b0];
    void* m3b0; // +0x3b0
};

Object* FUN_141a26c50(void*, void*);
void FUN_141a283b0(void*, void*, void*);

void FUN_141a24050(void* apArg1, void* apArg2)
{
    FUN_141a283b0(apArg1, apArg2, (FUN_141a26c50(apArg1, apArg2))->m3b0);
}
}   // namespace f4m_141a24050

// @f4 0x141a24090
namespace f4m_141a24090 {
extern uint64_t FUN_141a26c50(uint64_t);
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a291e0(uint64_t, uint64_t);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a24090(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a26d20();
  FUN_141a291e0((uint64_t)(argument1), (uint64_t)(value1));
  value1 = FUN_141a26c50((uint64_t)(argument1));
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24090

// @f4 0x141a240d0
namespace f4m_141a240d0 {
extern uint64_t FUN_141a26c50(void);
extern uint64_t FUN_141a26d20(uint64_t);
extern void FUN_141a28820(uint64_t, uint64_t, uint64_t);
extern void FUN_141a2a6f0(uint64_t, uint64_t, uint64_t);
extern void FUN_141a4df90(uint64_t);

void FUN_141a240d0(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  int64_t value2;
  uint64_t value3;

  value2 = FUN_141a26c50();
  value1 = *(uint64_t *)(value2 + 0x3b0);
  FUN_141a4df90((uint64_t)(value2));
  FUN_141a28820((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  value3 = FUN_141a26d20((uint64_t)(argument1));
  FUN_141a2a6f0((uint64_t)(argument1), (uint64_t)(value3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a240d0

// @f4 0x141a24140
namespace f4m_141a24140 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onIndexStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onIndexStart()
{
}
}   // namespace f4m_141a24140

// @f4 0x141a24150
namespace f4m_141a24150 {
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a28880(uint64_t, uint64_t);

void FUN_141a24150(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a26d20();
  FUN_141a28880((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24150

// @f4 0x141a24180
namespace f4m_141a24180 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a24180(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24180

// @f4 0x141a242c0
namespace f4m_141a242c0 {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* FUN_141a26d20();

void FUN_141a242c0()
{
    FUN_141a26d20()->m0 = 0;
}
}   // namespace f4m_141a242c0

// @f4 0x141a242e0
namespace f4m_141a242e0 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onFunctionArgumentsTable();
};
}
}

void hkbInternal::hks::CodeGenerator::onFunctionArgumentsTable()
{
}
}   // namespace f4m_141a242e0

// @f4 0x141a242f0
namespace f4m_141a242f0 {
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a2a3a0(uint64_t, uint64_t, uint64_t);

void FUN_141a242f0(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = FUN_141a26d20();
  FUN_141a2a3a0((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141a242f0

// @f4 0x141a24330
namespace f4m_141a24330 {
extern uint64_t FUN_141a26c70(void);
extern void FUN_141a489d0(uint64_t, uint64_t);
extern uint64_t FUN_141a54d90(uint64_t);

void FUN_141a24330(int64_t argument1)
{
  int64_t value1;

  value1 = FUN_141a26c70();
  value1 = FUN_141a54d90((uint64_t)(value1 + 0x17c0));
  if (value1 == 0) {
    return;
  }
  FUN_141a489d0((uint64_t)(value1), (uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  return;
}
}   // namespace f4m_141a24330

// @f4 0x141a24370
namespace f4m_141a24370 {
extern uint64_t FUN_141a26c70(uint64_t);
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a286c0(uint64_t, uint64_t, uint32_t);
extern void FUN_141a4a9e0(uint64_t);
extern void FUN_141a4e0f0(uint64_t);

void FUN_141a24370(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = FUN_141a26d20();
  FUN_141a286c0((uint64_t)(argument1), (uint64_t)(value1), (uint32_t)(0xffffffff));
  value2 = FUN_141a26c70((uint64_t)(argument1));
  value1 = *(uint64_t *)(value2 + 0x1d50);
  FUN_141a4e0f0((uint64_t)(value2 + 0x17c0));
  FUN_141a4a9e0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24370

// @f4 0x141a243c0
namespace f4m_141a243c0 {
extern uint8_t DAT_142c56c48[];
extern void FUN_141a26500(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a26bd0(uint64_t);
extern uint64_t FUN_141a26c70(uint64_t);
extern void FUN_141a289f0(uint64_t, uint64_t);
extern void FUN_141a28ae0(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
extern uint64_t FUN_141a2bbe0(void);
extern void FUN_141a54e70(uint64_t);

void FUN_141a243c0(int64_t argument1,int argument2,uint32_t argument3)
{
  uint64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x7dd8);
  if (value2 != 0) {
    value1 = FUN_141a2bbe0();
    FUN_141a26500((uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument1), (uint64_t)(value1));
  }
  FUN_141a54e70((uint64_t)(argument1 + 0x560));
  value2 = FUN_141a26c70((uint64_t)(argument1));
  *(uint32_t *)(value2 + 0xf5c) = argument3;
  value1 = FUN_141a26c70((uint64_t)(argument1));
  FUN_141a26bd0((uint64_t)(value1));
  if (argument2 != 0) {
    FUN_141a28ae0((uint64_t)(argument1), (uint64_t)(DAT_142c56c48), (uint64_t)(0), (uint32_t)(0xffffffff), (uint64_t)(0));
    FUN_141a289f0((uint64_t)(argument1), (uint64_t)(1));
  }
  return;
}
}   // namespace f4m_141a243c0

// @f4 0x141a24630
namespace f4m_141a24630 {
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a28580(uint64_t, uint64_t);

void FUN_141a24630(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a26d20();
  FUN_141a28580((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a24630

// @f4 0x141a24880
namespace f4m_141a24880 {
struct Flags_141a25aa0;
struct Instruction_141a286c0;

struct SourceObject_141a24880
{
    uint64_t unk00;                  
    int unk08;                       
};

struct State_141a24880
{
    int unk00;                       
    uint8_t unk004[0x6c];            
    SourceObject_141a24880* source;  
    int unk78;                       
    int unk7c;                       
    int unk80;                       
    uint8_t unk084[0x7c];            
    int unk100;                      
};

struct Owner_141a24880
{
    uint8_t unk000[0x50];            
    uint8_t unk050;                  
    uint8_t unk051[0x46f];           
    State_141a24880* state;          
};

uint32_t FUN_141a286a0(Owner_141a24880* owner, State_141a24880* state);
void FUN_141a286c0(void*, Instruction_141a286c0*, uint32_t);
void FUN_141a285d0(Owner_141a24880* owner, int first, int second, int third);
void FUN_141a28580(void*, void*);
Flags_141a25aa0* FUN_141a26ca0(void*, uint32_t);
uint32_t FUN_141a2b9f0(void*, uint32_t);
uint32_t FUN_141a4c350(uint32_t, uint32_t);
void FUN_141a4dcc0(void* subobject);

void FUN_141a24880(Owner_141a24880* owner)
{
    State_141a24880* state = owner->state;
    if (state->unk80 != 0)
    {
        if (FUN_141a286a0(owner, state) != 0)
        {
            FUN_141a286c0(owner, reinterpret_cast<Instruction_141a286c0*>(state), -1);
            FUN_141a285d0(owner, state->source->unk08, state->unk7c, -1);
            --state->unk7c;
        }
        else
        {
            if (state->unk00 != 0)
                FUN_141a28580(owner, state);
            FUN_141a285d0(owner, state->source->unk08, state->unk7c, state->unk80);
        }
    }

    int* result = reinterpret_cast<int*>(FUN_141a26ca0(owner, state->unk100));
    int first = FUN_141a2b9f0(owner, state->unk7c);
    int stored = FUN_141a4c350(*result, first);
    *result = stored;

    uint64_t shifted = (uint64_t)(uint32_t)FUN_141a2b9f0(owner, state->unk78) << 8;
    int combined = (int)((uint32_t)shifted ^ (uint32_t)stored);
    combined &= 0xff00;
    combined ^= stored;
    *result = combined;

    FUN_141a4dcc0(&owner->unk050);
}
}   // namespace f4m_141a24880

// @f4 0x141a24980
namespace f4m_141a24980 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4c0];
    Object2* m4c0; // +0x4c0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x6c];
    Object3* m70; // +0x70
    uint8_t pad78[0x4];
    int m7c; // +0x7c
    int m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_141a28580(Object*, void*);
void FUN_141a285d0(Object*, int, int, int);

void FUN_141a24980(Object* apArg1)
{
    void* value2 = apArg1->m4c0;
    if (apArg1->m4c0->m0 != 0)
    {
        Object2* value = apArg1->m4c0;
        FUN_141a28580(apArg1, apArg1->m4c0);
        value->m0 = 0;
        if (value->m80 == 0x32)
        {
            FUN_141a285d0(apArg1, value->m70->m8, value->m7c, 0x32);
            value->m80 = 0;
        }
        value2 = value;
    }
}
}   // namespace f4m_141a24980

// @f4 0x141a249f0
namespace f4m_141a249f0 {
// addr: 0x141a249f0
// src: RTTI hks::CodeGenerator::checkConstructorListAssign / getExpStack / increment

void FUN_141a277d0(void* self, const void* arg);
void* FUN_141a26c50(void* self);
void* FUN_141a54cb0(void* self);

struct Inner_141a249f0
{
    char pad[0x108];
    const void* proto;
};

struct Owner_141a249f0
{
    char pad[0x4c0];
    Inner_141a249f0* inner;
};

void* FUN_141a249f0(Owner_141a249f0* self)
{
    FUN_141a277d0(self, self->inner->proto);
    return FUN_141a54cb0(FUN_141a26c50(self));
}
}   // namespace f4m_141a249f0

// @f4 0x141a24a30
namespace f4m_141a24a30 {
extern uint64_t FUN_141a26c50(uint64_t);
extern void FUN_141a28760(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a4ad60(uint64_t, uint64_t);
extern void FUN_141a4df90(uint64_t);

void FUN_141a24a30(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;

  value1 = *(int64_t *)(argument1 + 0x4c0);
  FUN_141a28760((uint64_t)(argument1), (uint64_t)(*(uint32_t *)(value1 + 0x7c)), (uint64_t)(0x7fffffff), (uint64_t)("array items in a table constructor."));
  value2 = FUN_141a26c50((uint64_t)(argument1));
  FUN_141a4ad60((uint64_t)(value1), (uint64_t)(*(uint64_t *)(value2 + 0x3b0)));
  value3 = FUN_141a26c50((uint64_t)(argument1));
  FUN_141a4df90((uint64_t)(value3));
  *(int *)(value1 + 0x7c) = *(int *)(value1 + 0x7c) + 1;
  *(int *)(value1 + 0x80) = *(int *)(value1 + 0x80) + 1;
  return;
}
}   // namespace f4m_141a24a30

// @f4 0x141a24aa0
namespace f4m_141a24aa0 {
extern uint64_t FUN_141a26c50(uint64_t);
extern uint64_t FUN_141a26c70(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a24aa0(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  value1 = FUN_141a26c70();
  *(uint32_t *)(*(int64_t *)(argument1 + 0x4c0) + 0x84) = *(uint32_t *)(value1 + 0xc44);
  value2 = FUN_141a26c50((uint64_t)(argument1));
  FUN_141a54cb0((uint64_t)(value2));
  return;
}
}   // namespace f4m_141a24aa0

// @f4 0x141a24ae0
namespace f4m_141a24ae0 {
// src: PC_PDB_2019 0x141a24ae0
// hkbInternal::hks::CodeGenerator::onRecordFieldEnd (hkbScriptInternal.cpp): emits the store of one `key = value`
// field of a table constructor, using the struct slot opcodes when the table is a typed struct.

namespace hkbInternal
{
namespace hks
{
    class StructProto;
    class StructSlot
    {
    public:
        unsigned char Pad00[0x11];
        unsigned char m_position;
    };

    class CompilerParseAcceptor
    {
    public:
        virtual ~CompilerParseAcceptor();
    };

    template <class T, int N, int G>
    class HksDynamicVector
    {
    public:
        void decrement();
    };

    template <class T, int N, int G>
    class HksDynamicDestructVector : public HksDynamicVector<T, N, G>
    {
    };

    enum Opcode
    {
        HKS_OPCODE_SETTABLE = 0x14,
        HKS_OPCODE_SETSLOTMT = 0x4c,
        HKS_OPCODE_SETSLOTN = 0x4d,
        HKS_OPCODE_SETSLOTI = 0x4e,
        HKS_OPCODE_SETSLOT = 0x4f,
        HKS_OPCODE_SETSLOTS = 0x50
    };

    enum
    {
        TSTRUCT = 0xc
    };

    class CodeGenerator : public CompilerParseAcceptor
    {
    public:
        enum StructAssignmentType
        {
            SAT_NIL = 0,
            SAT_INLINE = 1,
            SAT_TYPED = 2,
            SAT_NONE = 3,
            SAT_ERROR = 4
        };

        class ExpDescription
        {
        public:
            int m_kind;
            int m_pad04;
            int m_info;
        };

        class FunctionGenerationState
        {
        public:
            unsigned char Pad000[0xc44];
            int m_freeReg;
        };

        class ConstructorState
        {
        public:
            unsigned char Pad00[0x70];
            ExpDescription* m_table;
            int m_numPending;
            int m_pad7c;
            int m_pad80;
            int m_freeReg;
            int m_keyRK;
            int m_pad8c;
            ExpDescription m_key;
            unsigned char Pad9c[0x108 - 0x9c];
            const StructProto* m_structProto;
        };

        class StructResolutionChain
        {
        public:
            struct Link
            {
                const StructProto* m_proto;
                const StructSlot* m_slot;
                int m_index;
            };

            StructResolutionChain() : m_numLinks(1), m_type(-1), m_structProto(0), m_data(m_inline), m_top(m_data - 1) {}

            int m_numLinks;
            int m_type;
            const StructProto* m_structProto;
            Link m_inline[15];
            Link* m_data;
            Link* m_top;
        };

        class TypedProto
        {
        public:
            unsigned char Pad00[0x14];
            unsigned short m_typeId;
        };

        virtual void onRecordFieldEnd();

    protected:
        ExpDescription& getTopExp() const;
        FunctionGenerationState& getTopFun() const;
        HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
        unsigned int transformExpressionToRK(ExpDescription& arExp);
        StructAssignmentType checkStructSlotConstruct(const StructProto* apProto, const ExpDescription& arKey, const ExpDescription& arValue, StructResolutionChain& arChain);
        unsigned int appendCodeABC(Opcode aOp, int a, int b, int c);
        unsigned int appendCodeABx(Opcode aOp, int a, unsigned int bx);

        unsigned char Pad08[0x20];
        int m_structuresEnabled;  // m_settings
        unsigned char Pad2c[0x4c0 - 0x2c];
        ConstructorState* m_currentConstructor;  // m_tableConstructors top
    };

    void CodeGenerator::onRecordFieldEnd()
    {
        ConstructorState* cs = m_currentConstructor;
        unsigned int rkValue = transformExpressionToRK(getTopExp());
        if (m_structuresEnabled && cs->m_structProto)
        {
            StructResolutionChain chain;
            StructAssignmentType type = checkStructSlotConstruct(cs->m_structProto, cs->m_key, getTopExp(), chain);
            if (type != SAT_ERROR)
                --cs->m_numPending;
            if (type == SAT_NIL)
            {
                appendCodeABC(HKS_OPCODE_SETSLOTN, cs->m_table->m_info, 0, chain.m_data->m_slot->m_position);
            }
            else if (type == SAT_INLINE)
            {
                appendCodeABC(HKS_OPCODE_SETSLOTI, cs->m_table->m_info, chain.m_data->m_slot->m_position, rkValue);
            }
            else if (type == SAT_TYPED)
            {
                if (chain.m_type == TSTRUCT)
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTS, cs->m_table->m_info, chain.m_data->m_slot->m_position, rkValue);
                    appendCodeABx(HKS_OPCODE_SETSLOTMT, 0, ((const TypedProto*)chain.m_structProto)->m_typeId);
                }
                else
                {
                    appendCodeABC(HKS_OPCODE_SETSLOT, cs->m_table->m_info, chain.m_data->m_slot->m_position, rkValue);
                    appendCodeABx(HKS_OPCODE_SETSLOTMT, 0, chain.m_type);
                }
            }
            else if (type == SAT_NONE || type == SAT_ERROR)
            {
                appendCodeABC(HKS_OPCODE_SETTABLE, cs->m_table->m_info, cs->m_keyRK, rkValue);
            }
        }
        else
        {
            appendCodeABC(HKS_OPCODE_SETTABLE, cs->m_table->m_info, cs->m_keyRK, rkValue);
        }
        getTopFun().m_freeReg = cs->m_freeReg;
        getExpStack().decrement();
    }
}
}
}   // namespace f4m_141a24ae0

// @f4 0x141a24cb0
namespace f4m_141a24cb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4c0];
    Object2* m4c0; // +0x4c0
};

struct Object2
{
    uint8_t pad0[0x78];
    int m78; // +0x78
    uint8_t pad7c[0x8c];
    void* m108; // +0x108
};

struct Object3
{
    uint8_t pad0[0x3b0];
    void* m3b0; // +0x3b0
};

Object3* FUN_141a26c50(Object*);
void FUN_141a27a00(Object*, void*, void*);
void FUN_141a28760(Object*, int, int, const char*);
void FUN_141a28820(Object*, void*, void*);

void FUN_141a24cb0(Object* apArg1, void* apArg2)
{
    FUN_141a28760(apArg1, apArg1->m4c0->m78, 0x7fffffff, "hash items in a table constructor.");
    FUN_141a27a00(apArg1, apArg1->m4c0->m108, apArg2);
    FUN_141a28820(apArg1, FUN_141a26c50(apArg1)->m3b0, apArg2);
}
}   // namespace f4m_141a24cb0

// @f4 0x141a24d20
namespace f4m_141a24d20 {
namespace hkbInternal {
namespace hks {

class StructProto;

class CodeGenerator
{
public:
enum StructAssignmentType
{
    STRUCT_ASSIGNMENT_NONE = 0
};

// Layout modelled from the stack-local initialisation (not in the PDB dump).
class StructResolutionChain
{
public:
    struct Link
    {
        void* slot;
        int64_t index;
        int64_t extra;
    };

    StructResolutionChain() throw()
        : m_kind(1), m_index(-1), m_proto(0), m_end(m_links), m_begin(m_end - 1)
    {
    }

    int m_kind;                 // 0x00
    int m_index;                // 0x04
    const StructProto* m_proto; // 0x08
    Link m_links[15];           // 0x10
    Link* m_end;                // 0x178
    Link* m_begin;              // 0x180
};

    class ExpDescription
    {
    public:
        ExpDescription(int k, int i) throw()
            : kind(k), nameIndex(-1), pInlineEnd(&inlineBuffer[0]), pInlineBegin(&inlineBuffer[-1]),
              flags(-1), extra(0)
        {
            info = i;
        }
        ExpDescription& operator=(const ExpDescription& other);

        int kind;                       // 0x00
        int pad04;
        int info;                       // 0x08
        char pad0c[0x38 - 0x0c];
        int64_t nameIndex;              // 0x38
        char inlineBuffer[0x10];        // 0x40
        char* pInlineEnd;               // 0x50
        char* pInlineBegin;             // 0x58
        int flags;                      // 0x60
        int64_t extra;                  // 0x68
    };

    class ConstructorState
    {
    public:
        char pad00[0x78];
        int m_numRecords;               // 0x78
        char pad7c[0x88 - 0x7c];
        unsigned int m_keyReg;          // 0x88
        char pad8c[0x90 - 0x8c];
        ExpDescription m_key;           // 0x90
        char pad100[0x108 - 0x100];
        const StructProto* m_proto;     // 0x108
    };

    virtual void onRecordFieldAssignment();

protected:
    ExpDescription& getTopExp() const;
    StructAssignmentType checkStructSlotConstruct(const StructProto* proto, const ExpDescription& table,
                                                  const ExpDescription& key, StructResolutionChain& chain);
    unsigned int transformExpressionToRK(ExpDescription& e);

    char pad08[0x4c0 - 0x08];
    ConstructorState* m_topConstructor; // 0x4c0 (inside m_tableConstructors)
};

// src: PC_PDB_2019 0x141a24d20
void CodeGenerator::onRecordFieldAssignment()
{
    m_topConstructor->m_numRecords++;
    ConstructorState& cs = *m_topConstructor;
    cs.m_keyReg = transformExpressionToRK(getTopExp());
    m_topConstructor->m_key = getTopExp();
    StructResolutionChain chain;
    checkStructSlotConstruct(m_topConstructor->m_proto, getTopExp(), ExpDescription(0, 0), chain);
    getTopExp().kind = 0;
}

}}
}   // namespace f4m_141a24d20

// @f4 0x141a24e50
namespace f4m_141a24e50 {
// src: PC_PDB_2019 0x141a24e50
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onExpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onExpressionEnd()
{
}
}   // namespace f4m_141a24e50

// @f4 0x141a24e60
namespace f4m_141a24e60 {
// src: PC_PDB_2019 0x141a24e60
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void FUN_141a24e60();
};
}
}

void hkbInternal::hks::CodeGenerator::FUN_141a24e60()
{
}
}   // namespace f4m_141a24e60

// @f4 0x141a24e70
namespace f4m_141a24e70 {
struct Object_141a252e0;

struct Node_141a24e70
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    Node_141a24e70* next;            
    uint8_t* prev;                   
};

struct Object_141a24e70
{
    uint32_t kind;                   
    uint32_t unk04;                  
    float value;                     
    uint32_t unk0c;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    Node_141a24e70 node;             
    uint32_t state;                  
    uint32_t unk64;                  
    uint64_t unk68;                  
};
Object_141a252e0* FUN_141a26c50(void*);

void FUN_141a24e70(void* context, float value)
{
    Object_141a24e70* entry = reinterpret_cast<Object_141a24e70**>(FUN_141a26c50(context))[0x76];
    if (!entry)
        return;

    Node_141a24e70* node = &entry->node;
    entry->kind = 5;
    entry->unk38 = (uint64_t)-1;
    node->next = node;
    node->prev = (uint8_t*)node - 1;
    entry->state = 3;
    entry->unk68 = 0;
    entry->value = value;
}
}   // namespace f4m_141a24e70

// @f4 0x141a24ed0
namespace f4m_141a24ed0 {
namespace hkbInternal {
namespace hks {

class InternString;
template <typename T, int A, int B> class HksDynamicDestructVector;

class CodeGenerator {
public:
    class ExpDescription;

    virtual void onExpressionString(InternString* str);

protected:
    HksDynamicDestructVector<CodeGenerator::ExpDescription, 8, 2>& getExpStack() const;
    unsigned int resolveConstant(InternString* str);
};

// src: PC_PDB_2019 0x141a24ed0
void CodeGenerator::onExpressionString(InternString* str)
{
    char* exp = *reinterpret_cast<char**>(reinterpret_cast<char*>(&getExpStack()) + 0x3b0);
    if (exp != nullptr) {
        unsigned int constant = resolveConstant(str);
        char* head = exp + 0x40;
        *reinterpret_cast<int*>(exp) = 4;
        *reinterpret_cast<__int64*>(exp + 0x38) = -1;
        *reinterpret_cast<char**>(head + 0x10) = head;
        *reinterpret_cast<char**>(head + 0x18) = head - 1;
        *reinterpret_cast<__int64*>(exp + 0x68) = 0;
        *reinterpret_cast<int*>(exp + 0x60) = 4;
        *reinterpret_cast<unsigned int*>(exp + 8) = constant;
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a24ed0

// @f4 0x141a24f50
namespace f4m_141a24f50 {
extern uint64_t DAT_145b0a498;
extern uint64_t DAT_145b0a4a0;
extern char DAT_142df80e8;
extern char DAT_142df8118;

void FUN_141a272b0(void* object, uint32_t mask, const char* name);
void FUN_141a2ba30(void* object, const char* name);
void* FUN_141a26c50(void* object);
uint32_t FUN_141a281b0(void* object, void* state);

struct HksObject_141a24f50
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

struct ExpDescription_141a24f50
{
    uint32_t kind;
    uint32_t unk04;
    uint32_t value;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t next;
    uint64_t prev;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t code;
    uint32_t unk64;
    uint64_t unk68;
};

struct CodeGenerator_141a24f50
{
    uint64_t unk00[0x8];
    uint32_t pad40;
    uint32_t options;
    uint64_t unk24[0x7a];
    ExpDescription_141a24f50* result;
};

class hkbInternal
{
public:
    class hks
    {
    public:
        class CodeGenerator
        {
        public:
            virtual void onExpressionIntLiteral(unsigned __int64 n, int tid);
        };
    };
};

// src: PC_PDB_2019 0x141a24f50
void hkbInternal::hks::CodeGenerator::onExpressionIntLiteral(unsigned __int64 n, int tid)
{
    CodeGenerator_141a24f50* owner = (CodeGenerator_141a24f50*)this;
    HksObject_141a24f50* object = (HksObject_141a24f50*)n;

    uint64_t state[2];
    state[0] = DAT_145b0a498;
    state[1] = DAT_145b0a4a0;

    if (tid == 0x400020)
    {
        FUN_141a272b0(owner, owner->options & 1, (const char*)&DAT_142df80e8);
        *(uint64_t*)&state[1] = (uint64_t)object;
        *(uint32_t*)&state[0] = 2;
    }
    else if (tid == 0x400021)
    {
        FUN_141a272b0(owner, owner->options & 2, (const char*)&DAT_142df80e8);
        FUN_141a2ba30(owner, (const char*)&DAT_142df8118);
    }

    void* stack = FUN_141a26c50(owner);
    ExpDescription_141a24f50* result = *(ExpDescription_141a24f50**)((char*)stack + 0x3b0);
    if (result != 0)
    {
        uint32_t code = *(uint32_t*)&state[0] & 0xf;
        uint32_t computed = FUN_141a281b0(owner, &state);
        result->kind = 4;
        *(uint64_t*)((char*)result + 0x38) = 0xffffffffffffffff;
        uint64_t* list = (uint64_t*)((char*)result + 0x40);
        list[2] = (uint64_t)list;
        list[3] = (uint64_t)((char*)list - 1);
        *(uint64_t*)((char*)result + 0x68) = 0;
        *(uint32_t*)((char*)result + 0x60) = code;
        result->value = computed;
    }
}
}   // namespace f4m_141a24f50
