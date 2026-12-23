// src/f4staging/f4blk_141a20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <new>

// @f4 0x141a25040
namespace f4m_141a25040 {
struct InitTarget_141a25040
{
    uint32_t unk00;              
    uint32_t unk04;
    uint32_t unk08;              
    uint32_t unk0c;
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
    uint32_t unk60;              
    uint32_t unk64;
    uint64_t unk68;              
};

struct GlobalHolder_141a25040
{
    uint8_t unk00[0x3b0];
    InitTarget_141a25040* target;
};

GlobalHolder_141a25040* FUN_141a26c50();

void FUN_141a25040()
{
    GlobalHolder_141a25040* holder = FUN_141a26c50();
    InitTarget_141a25040* target = holder->target;
    if (target == 0)
        return;

    uint8_t* base = (uint8_t*)target + 0x40;
    target->unk00 = 1;
    target->unk38 = 0xffffffffffffffffULL;
    *(uint64_t*)(base + 0x10) = (uint64_t)base;
    *(uint64_t*)(base + 0x18) = (uint64_t)(base - 1);
    target->unk68 = 0;
    target->unk60 = 0;
    target->unk08 = 0;
}
}   // namespace f4m_141a25040

// @f4 0x141a25090
namespace f4m_141a25090 {
struct Global_141a25090;

struct Node_141a25090
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint8_t unk10[0x28];            
    uint64_t unk38;                 
    uint8_t unk40[0x20];            
    uint32_t unk60;                 
    uint32_t unk64;                 
    uint64_t unk68;                 
};

struct Global_141a25090
{
    uint8_t unk00[0x3b0];           
    Node_141a25090* node;           
};

Global_141a25090* FUN_141a26c50();

void FUN_141a25090()
{
    Global_141a25090* global = FUN_141a26c50();
    Node_141a25090* node = global->node;
    if (node != 0)
    {
        uint8_t* inner = (uint8_t*)node + 0x40;
        node->unk00 = 2;
        node->unk38 = 0xffffffffffffffffULL;
        *(uint64_t*)(inner + 0x10) = (uint64_t)inner;
        *(uint64_t*)(inner + 0x18) = (uint64_t)inner - 1;
        node->unk60 = 1;
        node->unk68 = 0;
        node->unk08 = 0;
    }
}
}   // namespace f4m_141a25090

// @f4 0x141a250e0
namespace f4m_141a250e0 {
struct Global_141a250e0
{
    uint8_t unk00[0x3b0];
    void* unk3b0;
};

struct Target_141a250e0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[0x2c];
    uint64_t unk38;
    uint8_t unk40[0x10];
    void* unk50;
    void* unk58;
    uint8_t unk60[0x8];
    uint64_t unk68;
};

extern Global_141a250e0* FUN_141a26c50();

void FUN_141a250e0()
{
    Global_141a250e0* global = FUN_141a26c50();
    Target_141a250e0* target = (Target_141a250e0*)global->unk3b0;
    if (target != 0)
    {
        uint8_t* base = (uint8_t*)target + 0x40;
        target->unk00 = 3;
        target->unk38 = 0xffffffffffffffff;
        *(void**)(base + 0x10) = base;
        *(void**)(base + 0x18) = base - 1;
        *(uint32_t*)((uint8_t*)target + 0x60) = 1;
        target->unk68 = 0;
        target->unk08 = 0;
    }
}
}   // namespace f4m_141a250e0

// @f4 0x141a251e0
namespace f4m_141a251e0 {
struct Key_141a25aa0;
struct Target_141a297f0;

struct Object_141a251e0;
struct Holder_141a251e0;
struct Value_141a251e0;
struct Context_141a251e0;

struct Item_141a251e0 {
    uint8_t unk00[0x60];      
    int32_t code;             
    void* payload;            
};

struct Value_141a251e0 {
    int32_t kind;             
    int32_t unk04;            
    void* object;             
    int32_t flag;             
    int32_t unk14;            
};

struct Holder_141a251e0 {
    uint8_t unk00[0x98];      
    Value_141a251e0* value;   
};

struct Context_141a251e0 {
    uint8_t unk00[0x1d50];    
    Holder_141a251e0* holder; 
};
Key_141a25aa0* FUN_141a26d20(void*);
void FUN_141a28580(void*, void*);
void FUN_141a27b70(Object_141a251e0* object, Item_141a251e0* item);
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
void FUN_141a55010(Holder_141a251e0* holder, Value_141a251e0* value);

static inline void writeValue_141a251e0(Object_141a251e0* object, Value_141a251e0 params)
{
    Context_141a251e0* context = reinterpret_cast<Context_141a251e0*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(object)));
    Holder_141a251e0* holder = context->holder;
    Value_141a251e0* value = holder->value;
    *value = params;
    FUN_141a55010(holder, value);
}

void FUN_141a251e0(Object_141a251e0* object)
{
    Item_141a251e0* item;
    Value_141a251e0 params;

    item = reinterpret_cast<Item_141a251e0*>(FUN_141a26d20(object));
    FUN_141a28580(object, item);
    item = reinterpret_cast<Item_141a251e0*>(FUN_141a26d20(object));
    FUN_141a27b70(object, item);
    item = reinterpret_cast<Item_141a251e0*>(FUN_141a26d20(object));

    if (item->code != -1) {
        item = reinterpret_cast<Item_141a251e0*>(FUN_141a26d20(object));
        if (item->code == 12) {
            params.kind = 12;
            item = reinterpret_cast<Item_141a251e0*>(FUN_141a26d20(object));
            params.flag = 1;
            params.object = item->payload;
            writeValue_141a251e0(object, params);
        } else {
            item = reinterpret_cast<Item_141a251e0*>(FUN_141a26d20(object));
            params.kind = item->code;
            params.object = 0;
            params.flag = 1;
            writeValue_141a251e0(object, params);
        }
    } else {
        params.object = 0;
        params.kind = -1;
        params.flag = 0;
        writeValue_141a251e0(object, params);
    }
}
}   // namespace f4m_141a251e0

// @f4 0x141a252c0
namespace f4m_141a252c0 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a252c0(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a252c0

// @f4 0x141a252e0
namespace f4m_141a252e0 {
struct Object_141a252e0 {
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
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
    uint64_t unk250;  
    uint64_t unk258;  
    uint64_t unk260;  
    uint64_t unk268;  
    uint64_t unk270;  
    uint64_t unk278;  
    uint64_t unk280;  
    uint64_t unk288;  
    uint64_t unk290;  
    uint64_t unk298;  
    uint64_t unk2a0;  
    uint64_t unk2a8;  
    uint64_t unk2b0;  
    uint64_t unk2b8;  
    uint64_t unk2c0;  
    uint64_t unk2c8;  
    uint64_t unk2d0;  
    uint64_t unk2d8;  
    uint64_t unk2e0;  
    uint64_t unk2e8;  
    uint64_t unk2f0;  
    uint64_t unk2f8;  
    uint64_t unk300;  
    uint64_t unk308;  
    uint64_t unk310;  
    uint64_t unk318;  
    uint64_t unk320;  
    uint64_t unk328;  
    uint64_t unk330;  
    uint64_t unk338;  
    uint64_t unk340;  
    uint64_t unk348;  
    uint64_t unk350;  
    uint64_t unk358;  
    uint64_t unk360;  
    uint64_t unk368;  
    uint64_t unk370;  
    uint64_t unk378;  
    uint64_t unk380;  
    uint64_t unk388;  
    uint64_t unk390;  
    uint64_t unk398;  
    uint64_t unk3a0;  
    uint64_t unk3a8;  
    void* value;      
};

Object_141a252e0* FUN_141a26c50(void* self);
void FUN_141a28580(void* self, void* value);
void FUN_141a4df90(Object_141a252e0* obj);

void FUN_141a252e0(void* self)
{
    Object_141a252e0* first = FUN_141a26c50(self);
    FUN_141a28580(self, first->value);
    Object_141a252e0* second = FUN_141a26c50(self);
    FUN_141a4df90(second);
}
}   // namespace f4m_141a252e0

// @f4 0x141a25320
namespace f4m_141a25320 {
// src: PC_PDB_2019 0x141a25320
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onUnaryOperatorStart(unsigned int);
};
}
}

void hkbInternal::hks::CodeGenerator::onUnaryOperatorStart(unsigned int)
{
}
}   // namespace f4m_141a25320

// @f4 0x141a25330
namespace f4m_141a25330 {
// src: PC_PDB_2019 0x141a25330
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void FUN_141a25330(unsigned int);
};
}
}

void hkbInternal::hks::CodeGenerator::FUN_141a25330(unsigned int)
{
}
}   // namespace f4m_141a25330

// @f4 0x141a25340
namespace f4m_141a25340 {
void FUN_141a29960();

void FUN_141a25340(void)
{
    FUN_141a29960();
    return;
}
}   // namespace f4m_141a25340

// @f4 0x141a25350
namespace f4m_141a25350 {
extern uint64_t FUN_141a26c50(uint64_t);
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a29a40(uint64_t, uint64_t, uint64_t);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a25350(uint64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  value1 = FUN_141a26d20();
  FUN_141a29a40((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  value1 = FUN_141a26c50((uint64_t)(argument1));
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25350

// @f4 0x141a253a0
namespace f4m_141a253a0 {
struct Key_141a25aa0;
struct Object_141a252e0;
Object_141a252e0* FUN_141a26c50(void*);
void FUN_141a4df90(Object_141a252e0*);
Key_141a25aa0* FUN_141a26d20(void*);
void FUN_141a29af0(void* self, int value, void* arg, void* extra);

void FUN_141a253a0(void* self, int value)
{
    void* global = FUN_141a26c50(self);
    void* extra = *(void**)((uint8_t*)global + 0x3b0);
    FUN_141a4df90((Object_141a252e0*)global);
    void* arg = FUN_141a26d20(self);
    FUN_141a29af0(self, value, arg, extra);
}
}   // namespace f4m_141a253a0

// @f4 0x141a25400
namespace f4m_141a25400 {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onSubexpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onSubexpressionEnd()
{
}
}   // namespace f4m_141a25400

// @f4 0x141a25410
namespace f4m_141a25410 {
extern uint64_t FUN_141a26c50(uint64_t);
extern uint64_t FUN_141a26d20(void);
extern void FUN_141a291e0(uint64_t, uint64_t);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a25410(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a26d20();
  FUN_141a291e0((uint64_t)(argument1), (uint64_t)(value1));
  value1 = FUN_141a26c50((uint64_t)(argument1));
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25410

// @f4 0x141a25450
namespace f4m_141a25450 {
namespace hkbInternal {
namespace hks {

template <typename T, int N, int M>
class HksDynamicVector {
public:
    void decrement();

    T& top() {
        return *m_top;
    }

    T& pop() {
        T& elem = *m_top;
        decrement();
        return elem;
    }

    uint8_t m_pad[0x3b0];
    T* m_top;
};

template <typename T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M> {
};

class CodeGenerator {
public:
    class ExpDescription;

    virtual void onExpressionIndexEnd();

protected:
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    void indexExpression(ExpDescription& table, ExpDescription& index);
};

// src: PC_PDB_2019 0x141a25450
void CodeGenerator::onExpressionIndexEnd() {
    ExpDescription& index = getExpStack().pop();
    indexExpression(getExpStack().top(), index);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a25450

// @f4 0x141a254a0
namespace f4m_141a254a0 {
struct Obj_141a254a0
{
    void FUN_141a254a0();
};

void Obj_141a254a0::FUN_141a254a0()
{
}
}   // namespace f4m_141a254a0

// @f4 0x141a254b0
namespace f4m_141a254b0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onPrimaryExpressionEnd();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a254b0
void hkbInternal::hks::CodeGenerator::onPrimaryExpressionEnd()
{
}
}   // namespace f4m_141a254b0

// @f4 0x141a254c0
namespace f4m_141a254c0 {
struct Key_141a25aa0;

struct Scratch_141a254c0
{
    uint8_t unk00[0x3f];               
    char text[0x11];                   
    char* textEnd;                     
    char* textBegin;                   
    uint64_t unk60;                    
    uint64_t unk68;                    
};

void FUN_141a28820(void* object, Scratch_141a254c0* scratch, void* arg);
Key_141a25aa0* FUN_141a26d20(void*);
void FUN_141a2a400(void* object, void* result, Scratch_141a254c0* scratch);

void FUN_141a254c0(void* object, void* arg)
{
    Scratch_141a254c0 scratch;
    scratch.textEnd = &scratch.text[1];
    scratch.textBegin = &scratch.text[0];
    FUN_141a28820(object, &scratch, arg);
    void* result = FUN_141a26d20(object);
    FUN_141a2a400(object, result, &scratch);
}
}   // namespace f4m_141a254c0

// @f4 0x141a25520
namespace f4m_141a25520 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1138];
    uint8_t m1138; // +0x1138
    uint8_t pad1139[0x1ef];
    Object4* m1328; // +0x1328
};

struct Object3
{
    uint8_t pad0[0x1f8];
    void* __restrict m1f8; // +0x1f8
};

struct Object4
{
    int m0; // +0x0
};

void* FUN_141a26c50(void*);
Object2* FUN_141a26c70(void*) throw();
Object* FUN_141a26d20(void*) throw();
void* FUN_141a272b0(void*, int, const char*);
void* FUN_141a4ad60(void*, Object*);
void* FUN_141a54bd0(Object3*);
void FUN_141a54cb0(void*);

void FUN_141a25520(void* apArg1, int apArg2)
{
    Object* __restrict value3;
    void* value16;
    Object2* value15;
    Object* result;
    Object* result2;
    void* result3;
    Object2* __restrict result4;
    Object* result5;
    Object3* sub;
    void* result7;
    void* result6;
    void* result8;
    Object2* result9;
    Object2* result10;
    if (1 == apArg2)
    {
        int value5;
        result = (Object*)FUN_141a26d20(apArg1);
        if (6 > result->m0) {
            value3 = result;
            L_31: ;
            value5 = 0;
        } else {
            result2 = (Object*)FUN_141a26d20(apArg1);
            if (0xa < result2->m0)
            {
                value3 = result2;
                goto L_31;
            }
            value5 = 1;
        }
        result3 = FUN_141a272b0(apArg1, value5, "syntax error (non-variable on the right hand side of an assignment)");
        result4 = (Object2*)FUN_141a26c70(apArg1);
        sub = (Object3*)&result4->m1138;
        result5 = (Object*)FUN_141a26d20(apArg1);
        result6 = FUN_141a4ad60((sub->m1f8), result5);
        result7 = FUN_141a54bd0(sub);
        result8 = FUN_141a26c50(apArg1);
        FUN_141a54cb0(result8);
        return;
    }
    result9 = (Object2*)FUN_141a26c70(apArg1);
    int value19;
    if ((&result9->m1328->m0)[0] < 6) {
        value16 = result9->m1328;
        value15 = result9;
        L_b6: ;
        value19 = 0;
    } else {
        result10 = (Object2*)FUN_141a26c70(apArg1);
        if (0xa < result10->m1328->m0)
        {
            value15 = result10;
            value16 = result10->m1328;
            goto L_b6;
        }
        value19 = 1;
    }
    FUN_141a272b0(apArg1, value19, "syntax error (non-variable on the right hand side of an assignment)");
}
}   // namespace f4m_141a25520

// @f4 0x141a25600
namespace f4m_141a25600 {
namespace hkbInternal {
struct lua_State;

struct HksCompilerSettings {
    char pad[40];
};

namespace hks {

struct Method;
struct StructProto;
struct StructSlot {
    char pad[1];
};

class CompilerParseAcceptor {
public:
    virtual ~CompilerParseAcceptor() {}
};

class BinOperatorEnum {
public:
    uint8_t pad0;
};

class UnOperatorEnum {
public:
    uint8_t pad0;
};

template <typename T, int N, int M>
class HksDynamicVector {
public:
    void decrement();
};

template <typename T, int N, int M>
class HksDynamicDestructVector {
public:
    char pad[1];
};

class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum {
public:
    struct ConstructorState {
        char pad[1];
    };
    struct NamePart {
        char pad[1];
    };
    class ExpDescription {
    public:
        ExpDescription(int t, int r)
            : type(t)
            , reg(r)
            , unk38(-1)
            , vecBegin(buf)
            , vecTop(buf - 1)
        {
            unk68 = 0;
            unk60 = -1;
        }

        int type;           // 0x00
        int pad04;          // 0x04
        int reg;            // 0x08
        char pad0c[0x2c];   // 0x0c
        int64_t unk38;      // 0x38
        char buf[0x10];     // 0x40
        char* vecBegin;     // 0x50
        char* vecTop;       // 0x58
        int unk60;          // 0x60
        int pad64;          // 0x64
        void* unk68;        // 0x68
    };

    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            int unk00;
            int pad04;
            void* unk08;
        };

        class ExpListEntry {
        public:
            ~ExpListEntry();

            HksDynamicVector<TypeInfo, 4, 2> types; // 0x00
            char pad01[0x90 - 1];                   // 0x01
            TypeInfo* topType;                      // 0x90
        };

        char pad00[0xc44];                                          // 0x0000
        int unkC44;                                                 // 0x0c44
        char padC48[0x1138 - 0xc48];                                // 0x0c48
        HksDynamicVector<ExpDescription, 4, 2> expDescList;         // 0x1138
        char pad1139[0x1328 - 0x1138 - 1];                          // 0x1139
        ExpDescription* topExpDesc;                                 // 0x1328
        char pad1330[0x17c0 - 0x1330];                              // 0x1330
        HksDynamicVector<ExpListEntry, 4, 2> expList;               // 0x17c0
        char pad17c1[0x1d50 - 0x17c0 - 1];                          // 0x17c1
        ExpListEntry* topExpList;                                   // 0x1d50
    };

    virtual void onAssignmentEnd(unsigned int varsSoFar);

protected:
    FunctionGenerationState& getTopFun() const;
    void storeVariable(ExpDescription& dst, ExpDescription& src);

    uint8_t pad0a[6];                                                       // 0x0a
    lua_State* m_state;                                                     // 0x10
    CodeGenerator* m_next;                                                  // 0x18
    void* m_stateInterface;                                                 // 0x20
    HksCompilerSettings m_settings;                                         // 0x28
    HksDynamicDestructVector<ConstructorState, 4, 2> m_tableConstructors;   // 0x50
    char pad51[1240 - 80 - 1];
    HksDynamicVector<NamePart, 4, 2> m_functionNameStack;                   // 0x4d8
    char pad4d9[1376 - 1240 - 1];
    HksDynamicDestructVector<FunctionGenerationState, 4, 4> m_fungenStack;  // 0x560
    char pad561[32232 - 1376 - 1];
    int m_assignmentSkipStore;                                              // 0x7de8
    unsigned int m_assignmentNumExpressions;                                // 0x7dec
    Method* m_parseResult;                                                  // 0x7df0
    char m_structProto[32304 - 32248];                                      // 0x7df8
    StructSlot m_dummySlots[5352];                                          // 0x7e30
    const StructProto* m_mkStructProto;                                     // 0x9318
};

// src: PC_PDB_2019 0x141a25600
void CodeGenerator::onAssignmentEnd(unsigned int varsSoFar)
{
    if (!m_assignmentSkipStore) {
        ExpDescription exp(13, getTopFun().unkC44 - 1);
        FunctionGenerationState::ExpListEntry* entry = getTopFun().topExpList;
        exp.unk60 = entry->topType->unk00;
        exp.unk68 = entry->topType->unk08;
        storeVariable(*getTopFun().topExpDesc, exp);
        entry->types.decrement();
    }
    m_assignmentSkipStore = 0;
    getTopFun().expDescList.decrement();
    if (varsSoFar == 1) {
        FunctionGenerationState& topFun = getTopFun();
        FunctionGenerationState::ExpListEntry* entry = topFun.topExpList;
        topFun.expList.decrement();
        entry->~ExpListEntry();
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a25600

// @f4 0x141a25740
namespace f4m_141a25740 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a25740(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25740

// @f4 0x141a25760
namespace f4m_141a25760 {
// src: PC_PDB_2019 0x141a25760 (symbol map: hkbInternal::hks::CodeGenerator::onAssignmentNextEnd(); getTopExp, getTopFun,
//      getExpStack, fixAssignmentConflicts, ExpDescription::operator=, HksDynamicVector increment/decrement)

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a54bd0
template <class T, int A, int B>
class HksDynamicVector
{
public:
    T& increment();
    void decrement();

    void push(const T& value)
    {
        *m_next = value;
        increment();
    }

    uint8_t unk00[0x1f0];
    T* m_current;   // 1f0
    T* m_next;      // 1f8
    int m_size;     // 200
    int m_capacity; // 204
};

template <class T, int A, int B>
class HksDynamicDestructVector : public HksDynamicVector<T, A, B>
{
};

// src: PC_PDB_2019 0x141a25760
class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        ExpDescription& operator=(const ExpDescription& other);

        int m_kind;   // 00
    };

    class FunctionGenerationState
    {
    public:
        uint8_t unk00[0x1138];
        HksDynamicVector<ExpDescription, 4, 2> m_assignTargets;   // 1138
    };

    virtual void onAssignmentNextEnd();

protected:
    ExpDescription& getTopExp() const;
    FunctionGenerationState& getTopFun() const;
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    void fixAssignmentConflicts();
};

void CodeGenerator::onAssignmentNextEnd()
{
    ExpDescription& e = getTopExp();
    if (e.m_kind == 6) {
        fixAssignmentConflicts();
    }
    getTopFun().m_assignTargets.push(e);
    getExpStack().decrement();
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a25760

// @f4 0x141a257e0
namespace f4m_141a257e0 {
extern uint64_t FUN_141a26c70(void);
extern void FUN_141a489d0(uint64_t, uint64_t);
extern uint64_t FUN_141a54d90(uint64_t);

void FUN_141a257e0(int64_t argument1)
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
}   // namespace f4m_141a257e0

// @f4 0x141a25820
namespace f4m_141a25820 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TSTRUCT = 12
    };

    namespace hks
    {
        class StructProto;
        struct Method;

        enum Opcode
        {
            OP_MOVE = 7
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
                T* get() const { return m_ptr; }

                T* next()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data + (N - 1))
                        {
                            m_node = m_node->m_next;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data;
                                ++m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            ++m_ptr;
                            ++m_index;
                        }
                        if (m_ptr == m_vector->m_end)
                            m_ptr = 0;
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getStartIterator()
            {
                iterator it;
                it.m_vector = this;
                if (m_top)
                {
                    it.m_node = m_head;
                    it.m_ptr = m_head->m_data;
                    it.m_index = 0;
                }
                else
                {
                    it.m_node = 0;
                    it.m_ptr = 0;
                    it.m_index = 0;
                }
                return it;
            }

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

            T& increment();
            void decrement();

            void push(const T& value)
            {
                *m_end = value;
                increment();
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

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            HksStaticVector() : m_data(m_storage), m_top(m_storage - 1) {}

            T m_storage[N];
            T* m_data;
            T* m_top;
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
            enum ExpressionKind
            {
                EXP_VOID = 0
            };

            class ExpDescription
            {
            public:
                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                    } m_s;
                    void* m_ptr;
                    char m_raw[0x30];
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    TypeInfo() : m_type(TNONE), m_proto(0), m_known(0) {}
                    TypeInfo(HksObjectType type, const StructProto* proto) : m_type(type), m_proto(proto), m_known(1) {}

                    HksObjectType m_type;
                    const StructProto* m_proto;
                    int m_known;
                };

                class ExpListEntry
                {
                public:
                    HksDynamicVector<TypeInfo, 4, 2> m_types;
                    char m_padA8[0x158 - 0xa8];
                };

                char m_header[0xc44];
                unsigned int m_firstFreeReg;
                char m_padc48[0x1138 - 0xc48];
                HksDynamicDestructVector<ExpDescription, 4, 2> m_assignLHS;
                char m_pad1340[0x17c0 - 0x1340];
                HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
            };

            virtual void onAssignmentBodyEnd(unsigned int numExpressions);

        protected:
            HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
            FunctionGenerationState& getTopFun() const;
            ExpDescription& getTopExp() const;
            int fixExpressionForAssignment(unsigned int numVariables, unsigned int numExpressions);
            void setOneReturn(ExpDescription& exp);
            void storeVariable(ExpDescription& var, ExpDescription& exp);

            lua_State* m_state;
            char m_pad18[0x7de8 - 0x18];
            int m_assignmentSkipStore;
            unsigned int m_assignmentNumExpressions;
        };

        // src: PC_PDB_2019 0x141a25820
        void CodeGenerator::onAssignmentBodyEnd(unsigned int numExpressions)
        {
            m_assignmentSkipStore = 0;
            const unsigned int numVariables = getTopFun().m_assignLHS.m_size;
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>& types = getTopFun().m_expListStack.m_top->m_types;
            if (numExpressions != numVariables)
            {
                const int nilFill = fixExpressionForAssignment(numVariables, numExpressions);
                if (getTopExp().m_inferredType == TSTRUCT)
                    types.push(FunctionGenerationState::TypeInfo(TSTRUCT, getTopExp().m_inferredProto));
                else if (getTopExp().m_inferredType != TNONE)
                    types.push(FunctionGenerationState::TypeInfo(getTopExp().m_inferredType, 0));
                else
                    types.push(FunctionGenerationState::TypeInfo());
                if (numExpressions > numVariables)
                {
                    getTopFun().m_firstFreeReg -= numExpressions - numVariables;
                    for (unsigned int i = 0; i < numExpressions - numVariables; ++i)
                        types.decrement();
                }
                else
                {
                    for (unsigned int i = 0; i < numVariables - numExpressions; ++i)
                    {
                        if (nilFill)
                            types.push(FunctionGenerationState::TypeInfo(TNIL, 0));
                        else
                            types.push(FunctionGenerationState::TypeInfo());
                    }
                }
            }
            else
            {
                setOneReturn(getTopExp());
                storeVariable(*getTopFun().m_assignLHS.m_top, getTopExp());
                m_assignmentSkipStore = 1;
            }
            getExpStack().decrement();
        }
    }
}
}   // namespace f4m_141a25820

// @f4 0x141a25a10
namespace f4m_141a25a10 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onStatementStart();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a25a10
void hkbInternal::hks::CodeGenerator::onStatementStart()
{
}
}   // namespace f4m_141a25a10

// @f4 0x141a25a20
namespace f4m_141a25a20 {
struct Object;

struct Object
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
    uint8_t padc48[0x240];
    int me88; // +0xe88
};

Object* FUN_141a26c70(void*);

Object* FUN_141a25a20(void* apArg1)
{
    Object* result = FUN_141a26c70(apArg1);
    Object* result2 = FUN_141a26c70(apArg1);
    result2->mc44 = result->me88;
    return result2;
}
}   // namespace f4m_141a25a20

// @f4 0x141a25a60
namespace f4m_141a25a60 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a25a60(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25a60

// @f4 0x141a25a80
namespace f4m_141a25a80 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a4df90(uint64_t);

void FUN_141a25a80(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a4df90((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25a80

// @f4 0x141a25aa0
namespace f4m_141a25aa0 {
struct Key_141a25aa0 {
    uint64_t unk00;              
    uint32_t index;              
};

struct Flags_141a25aa0 {
    uint32_t flags;              
};

Key_141a25aa0* FUN_141a26d20(void* self);
Flags_141a25aa0* FUN_141a26ca0(void* self, uint32_t index);

void FUN_141a25aa0(void* self)
{
    Key_141a25aa0* key = FUN_141a26d20(self);
    Flags_141a25aa0* first = FUN_141a26ca0(self, key->index);

    key = FUN_141a26d20(self);
    Flags_141a25aa0* second = FUN_141a26ca0(self, key->index);

    uint32_t flags = first->flags;
    flags &= 0xffff01ff;
    flags |= 0x100;
    second->flags = flags;
}
}   // namespace f4m_141a25aa0

// @f4 0x141a25b00
namespace f4m_141a25b00 {
extern uint64_t FUN_141a26c50(void);
extern void FUN_141a54cb0(uint64_t);

void FUN_141a25b00(void)
{
  uint64_t value1;

  value1 = FUN_141a26c50();
  FUN_141a54cb0((uint64_t)(value1));
  return;
}
}   // namespace f4m_141a25b00

// @f4 0x141a25b20
namespace f4m_141a25b20 {
extern uint64_t FUN_141a26c50(void);
extern uint64_t FUN_141a26c70(uint64_t);
extern void FUN_141a2b210(uint64_t, uint64_t);
extern void FUN_141a4df90(uint64_t);

void FUN_141a25b20(uint64_t argument1)
{
  int *value1;
  int64_t value2;

  value2 = FUN_141a26c50();
  value1 = *(int **)(value2 + 0x3b0);
  FUN_141a4df90((uint64_t)(value2));
  if (*value1 == 1) {
    *value1 = 3;
  }
  FUN_141a2b210((uint64_t)(argument1), (uint64_t)(value1));
  value2 = FUN_141a26c70((uint64_t)(argument1));
  *(int *)(*(int64_t *)(value2 + 0x1798) + 0x14) = value1[0xf];
  return;
}
}   // namespace f4m_141a25b20

// @f4 0x141a25b80
namespace f4m_141a25b80 {
extern uint64_t DAT_14383b5e0[];
extern uint8_t DAT_142df8970;

void FUN_141a27c60(void* self, void* arg, int* outIndex, void* outValue);
void FUN_141a2ba90(void* self, void* name, void* value);
void FUN_141a28b50(void* self, void* arg, int a3, int a4, void* value);

void FUN_141a25b80(void* self, void* arg, void* value)
{
    int index = -1;
    uint64_t outValue;
    FUN_141a27c60(self, value, &index, &outValue);

    int idx = index;
    if ((uint32_t)(idx + 1) > 1 && idx != 3)
        FUN_141a2ba90(self, &DAT_142df8970, reinterpret_cast<void**>(DAT_14383b5e0)[idx]);

    FUN_141a28b50(self, arg, 3, idx, (void*)outValue);
}
}   // namespace f4m_141a25b80

// @f4 0x141a25c20
namespace f4m_141a25c20 {
// src: PC_PDB_2019 0x141a25c20
struct InternString;
struct StructProto;
struct Method { char pad[0xe]; unsigned short m_numLocals; };
struct FunctionGenerationState { char pad[0x1798]; Method* m_method; };
struct CodeGenerator { char pad[1]; };
FunctionGenerationState& FUN_141a26c70(const CodeGenerator* cg);
void FUN_141a27c60(CodeGenerator* cg, InternString* typestr, int* outType, const StructProto** outProto);
void FUN_141a28b50(CodeGenerator* cg, InternString* name, unsigned int reg, int type, const StructProto* proto);
void FUN_141a25c20(CodeGenerator* self, InternString* name, InternString* typestr)
{
  int type = -1;
  const StructProto* proto = 0;
  FUN_141a27c60(self, typestr, &type, &proto);
  unsigned int reg = FUN_141a26c70(self).m_method->m_numLocals++;
  FUN_141a28b50(self, name, reg, type, proto);
}
}   // namespace f4m_141a25c20

// @f4 0x141a25ca0
namespace f4m_141a25ca0 {
extern uint64_t FUN_141a26c70(uint64_t);
extern void FUN_141a27c60(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a28b50(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);

void FUN_141a25ca0(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  uint32_t buffer20 [2];
  uint64_t buffer18 [2];

  buffer20[0] = 0xffffffff;
  buffer18[0] = 0;
  FUN_141a27c60((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(buffer20), (uint64_t)(buffer18));
  value1 = FUN_141a26c70((uint64_t)(argument1));
  FUN_141a28b50((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(*(uint32_t *)(value1 + 0xf60)), (uint32_t)(buffer20[0]), (uint64_t)(buffer18[0]));
  value1 = FUN_141a26c70((uint64_t)(argument1));
  *(int *)(value1 + 0xf60) = *(int *)(value1 + 0xf60) + 1;
  return;
}
}   // namespace f4m_141a25ca0

// @f4 0x141a25d20
namespace f4m_141a25d20 {
// src: PC_PDB_2019 0x141a25d20

namespace hkbInternal {

enum HksObjectType
{
    HKS_TNONE = -1,
    HKS_TSTRUCT = 12
};

namespace hks {

class InternString;
class StructProto;

template<class T, int N, int M>
class HksDynamicVector
{
public:
    T& increment();
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isLocal;

            TypeInfo(HksObjectType type, const StructProto* proto)
                : m_type(type), m_proto(proto), m_isLocal(1)
            {
            }
        };

        uint8_t unk0000[0x17b0];
        unsigned int m_numActiveLocals;                         // +0x17b0
        uint8_t unk17b4[0x1d68 - 0x17b4];
        HksDynamicVector<TypeInfo, 4, 2> m_localTypes;          // +0x1d68
    };

    virtual void onLocalDefinedTyped(InternString* name, InternString* typestr);

protected:
    void resolveTypeDecoration(InternString* typestr, HksObjectType& type, const StructProto*& proto);
    FunctionGenerationState& getTopFun() const;
    void createLocalVariable(InternString* name, unsigned int index, HksObjectType type, const StructProto* proto);
};

void CodeGenerator::onLocalDefinedTyped(InternString* name, InternString* typestr)
{
    HksObjectType resolvedType = HKS_TNONE;
    const StructProto* resolvedProto;
    resolveTypeDecoration(typestr, resolvedType, resolvedProto);
    FunctionGenerationState& topFun = getTopFun();
    const HksObjectType paramType = resolvedType;
    const StructProto* const proto = resolvedProto;
    createLocalVariable(name, topFun.m_numActiveLocals, paramType, proto);
    if (paramType == HKS_TSTRUCT)
        getTopFun().m_localTypes.increment() = FunctionGenerationState::TypeInfo(paramType, proto);
    else
        getTopFun().m_localTypes.increment() = FunctionGenerationState::TypeInfo(paramType, 0);
    ++getTopFun().m_numActiveLocals;
}

} }
}   // namespace f4m_141a25d20

// @f4 0x141a25e10
namespace f4m_141a25e10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    uint8_t pad2c[0x7dcc];
    unsigned char m7df8; // +0x7df8
};

void FUN_141a0c100(void*, void*, void*);
int FUN_141a0e2f0(void*, void*);
void FUN_141a2ba50(Object*, const char*, void*);

void FUN_141a25e10(Object* apArg1, void* apArg2)
{
    if (apArg1->m28 != 0)
    {
        if (FUN_141a0e2f0(apArg2, apArg2) != -1)
        {
            FUN_141a2ba50(apArg1, "Cannot use '%s' as a structure name.", apArg2);
        }
        if (&apArg1->m7df8 != 0)
        {
            FUN_141a0c100(&apArg1->m7df8, apArg1->m10, apArg2);
        }
    }
}
}   // namespace f4m_141a25e10

// @f4 0x141a25e70
namespace f4m_141a25e70 {
extern void FUN_141a0c240(void* arg);
void FUN_141a2ba30(void*,void*);

struct Parser_141a25e70
{
    uint8_t unk00[0x28];
    int hasProxyTable;                  
    uint8_t unk2C[0x7DF8 - 0x2C];
    uint8_t proxyTableBlock[0x7E04 - 0x7DF8];
    int proxyTableDefined;              
};

void FUN_141a25e70(Parser_141a25e70* parser)
{
    if (parser->hasProxyTable == 0)
        return;

    if (parser->proxyTableDefined == 0)
    {
        FUN_141a0c240(parser->proxyTableBlock);
    }
    else
    {
        FUN_141a2ba30(parser, (void*)("Duplicate 'proxytable' slot definition."));
    }
}
}   // namespace f4m_141a25e70

// @f4 0x141a25ea0
namespace f4m_141a25ea0 {
namespace hkbInternal
{
	struct lua_State;
	enum HksObjectType { TANY = 0, TTABLE = 5 };

	extern const char DAT_142df8480[];
	extern const char DAT_142df84d0[];

	namespace hks
	{
		class InternString;

		class StructProto
		{
		public:
			void enableMeta(HksObjectType type);
			void enableMeta(const StructProto* proto);
			bool hasMeta() const { return m_metaSlot != 0; }
			uint64_t unk00;
			int m_metaSlot;           // 08
			int pad0C;
			uint64_t unk10;
			InternString* m_name;     // 18
		};

		namespace StructUtil
		{
			HksObjectType resolveType(InternString* name);
			const StructProto* findProto(lua_State* s, InternString* name);
		}

		class CodeGenerator
		{
		public:
			virtual void onDefstructMetaslot(InternString* typeName);
		protected:
			void signalError(const char* msg);
			void signalError(const char* msg, InternString* name);
		public:
			uint8_t unk08[8];
			lua_State* m_state;       // 10
			uint8_t unk18[0x10];
			int m_inStructDef;        // 28
			uint8_t unk2C[0x7DCC];
			StructProto m_currentProto;  // 7DF8
		};

		// src: PC_PDB_2019 0x141a25ea0
		void CodeGenerator::onDefstructMetaslot(InternString* typeName)
		{
			if (!m_inStructDef)
				return;
			if (m_currentProto.hasMeta())
				signalError("Duplicate 'meta' slot definition.");
			HksObjectType type = StructUtil::resolveType(typeName);
			if (type != (HksObjectType)-1) {
				if (type == (HksObjectType)-2)
					type = TANY;
				else if (type != TTABLE)
					signalError(DAT_142df8480, typeName);
				m_currentProto.enableMeta(type);
			} else {
				const StructProto* proto = StructUtil::findProto(m_state, typeName);
				if (!proto) {
					if (typeName == m_currentProto.m_name)
						proto = &m_currentProto;
					else
						signalError(DAT_142df84d0, typeName);
				}
				m_currentProto.enableMeta(proto);
			}
		}
	}
}
}   // namespace f4m_141a25ea0

// @f4 0x141a25fa0
namespace f4m_141a25fa0 {
namespace hkbInternal {

struct lua_State;

enum HksObjectType {
    TYPE_ANY = -2,
    TYPE_UNKNOWN = -1,
    TYPE_NIL = 0,
    TYPE_UI64 = 11,
    TYPE_STRUCT = 12
};

namespace hks {

class InternString;

class StructProto {
public:
    uint8_t pad00[0x18];
    InternString* m_name;

    int checkNewSlotName(InternString* name) const;
    int canAddSlot() const;
    void addSlot(InternString* name, HksObjectType type);
    void addSlot(InternString* name, const StructProto* proto);
};

namespace StructUtil {
HksObjectType resolveType(InternString* typeName);
const StructProto* findProto(lua_State* s, InternString* typeName);
} // namespace StructUtil

class CodeGenerator {
public:
    virtual ~CodeGenerator();
    uint8_t pad08[0x08];
    lua_State* m_state;           // +0x10
    uint8_t pad18[0x10];
    int m_inStruct;               // +0x28
    uint8_t pad2C[0x7DCC];
    StructProto m_currentProto;   // +0x7DF8

    virtual void onDefstructDefSlot(InternString* name, InternString* typeName);

protected:
    void signalError(const char* msg);
    void signalError(const char* fmt, InternString* arg);
};

// src: PC_PDB_2019 0x141a25fa0
void CodeGenerator::onDefstructDefSlot(InternString* name, InternString* typeName) {
    if (!m_inStruct) {
        return;
    }

    if (!m_currentProto.checkNewSlotName(name)) {
        signalError("Duplicate slot name.");
    }
    if (!m_currentProto.canAddSlot()) {
        signalError("Too many slots in the structure. Cannot add any more.");
    }

    HksObjectType type = StructUtil::resolveType(typeName);
    if (type != TYPE_UNKNOWN) {
        if (type == TYPE_ANY) {
            type = TYPE_NIL;
        } else if (type == TYPE_STRUCT) {
            signalError("Cannot use 'struct' as a type name. Must be a structure name.");
        } else if (type == TYPE_UI64) {
            signalError("Unable to store UI64 values in a structure.");
        }
        m_currentProto.addSlot(name, type);
    } else {
        const StructProto* proto = StructUtil::findProto(m_state, typeName);
        if (!proto) {
            if (typeName == m_currentProto.m_name) {
                proto = &m_currentProto;
            } else {
                signalError("Undefined structure type '%s' in slot definition.", typeName);
            }
        }
        m_currentProto.addSlot(name, proto);
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a25fa0
