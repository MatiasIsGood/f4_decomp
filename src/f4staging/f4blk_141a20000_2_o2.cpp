// src/f4staging/f4blk_141a20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a22000
namespace f4m_141a22000 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_141a1ec80(void*);
void FUN_141a22030(void*);

void FUN_141a22000(Object* apArg1)
{
    FUN_141a22030(apArg1);
    FUN_141a1ec80(apArg1->m18);
}
}   // namespace f4m_141a22000

// @f4 0x141a22030
namespace f4m_141a22030 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

Object2* FUN_141a1ecf0(void*, int);
void FUN_141a21f90(void*, int);

void FUN_141a22030(Object* apArg1, int apArg2)
{
    if ((FUN_141a1ecf0(apArg1->m18, apArg2))->m0 != apArg2)
    {
        FUN_141a21f90(apArg1, apArg2);
    }
}
}   // namespace f4m_141a22030

// @f4 0x141a22070
namespace f4m_141a22070 {
extern const char DAT_142df7eb8[]; // src: STRING "%s expected (to close %s at line %i)"

namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 0x141a05f50
int hkss_stringPrint(char* buffer, size_t capacity, const char* format, ...);

namespace hks
{
class CompilerStateInterface;
class CompilerParseAcceptor;
class InternString;

// src: PC_PDB_2019, Parser base classes
class CompilerTokens {};
class BinOperatorEnum {};
class UnOperatorEnum {};

// src: PC_PDB_2019 0x141a1e8d0
class CompilerToken
{
public:
    explicit CompilerToken(int tokenType) : type(tokenType) {}
    bool operator!=(int tokenType) const { return type != tokenType; } // src: PC_PDB_2019 0x141a4ae00

    int type; // src: reasoned name for the token discriminator

    // src: reasoned token payload for number and string literals
    union
    {
        double number;
        InternString* string;
    } value;

    void toString(char* buffer, size_t capacity) const;
};

// src: PC_PDB_2019 0x141a1ec80, 0x141a1ed10
class CompilerLexer
{
public:
    const CompilerToken& FUN_141a1ecf0();
    void readToken();
    unsigned int getLineNumber() const;
};

// src: PC_PDB_2019 0x141a22070
class Parser : public CompilerTokens, public BinOperatorEnum, public UnOperatorEnum
{
public:
    void signalError(const char* message); // src: PC_PDB_2019 0x141a20030

protected:
    void signalTokenExpectedError(int expected); // src: PC_PDB_2019 0x141a21f90
    void checkExectedClosing(int openToken, int expectedClose, unsigned int lineStarted);

private:
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
}
}

// src: PC_PDB_2019 0x141a22070
void hkbInternal::hks::Parser::checkExectedClosing(
    int openToken, int expectedClose, unsigned int lineStarted)
{
    Parser* __restrict parser = this;
    const CompilerToken& currentToken = parser->m_lexer->FUN_141a1ecf0();
    CompilerLexer& lexer = *parser->m_lexer;
    if (currentToken != expectedClose)
    {
        const unsigned int currentLine = lexer.getLineNumber();
        if (currentLine == lineStarted)
        {
            parser->signalTokenExpectedError(expectedClose);
            return;
        }

        char errorMessage[256];
        char openTokenStr[128];
        char closeTokenStr[128];
        CompilerToken(openToken).toString(openTokenStr, sizeof openTokenStr);
        CompilerToken(expectedClose).toString(closeTokenStr, sizeof closeTokenStr);
        hkss_stringPrint(errorMessage, sizeof errorMessage,
            DAT_142df7eb8, closeTokenStr, openTokenStr, static_cast<int>(lineStarted));
        parser->signalError(errorMessage);
        return;
    }

    lexer.readToken();
}
}   // namespace f4m_141a22070

// @f4 0x141a22160
namespace f4m_141a22160 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

void FUN_141a1ec80(void*);
Object2* FUN_141a1ecf0(void*, int);

void FUN_141a22160(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    if ((FUN_141a1ecf0(apArg1->m18, apArg2))->m0 == apArg2)
    {
        FUN_141a1ec80(value);
    }
}
}   // namespace f4m_141a22160

// @f4 0x141a221a0
namespace f4m_141a221a0 {
void FUN_141a20030(void* context, const char* message);

struct SyntaxLevel_141a221a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t level;
};

void FUN_141a221a0(SyntaxLevel_141a221a0* context)
{
    if (context->level > 0x7f)
        FUN_141a20030(context, "chunk has too many syntax levels");
    context->level++;
}
}   // namespace f4m_141a221a0

// @f4 0x141a221e0
namespace f4m_141a221e0 {
// src: PC_PDB_2019 0x141a221e0  void hkbInternal::hks::Parser::leaveLevel()
struct FUN_141a221e0
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void FUN_141a221e0::dec()
{
    --value;
}
}   // namespace f4m_141a221e0

// @f4 0x141a221f0
namespace f4m_141a221f0 {
namespace hkbInternal {
namespace hks {class CodeGenerator;class HksGlobal;class InternString;class Method;}
struct lua_State {uint64_t chunkHeader[2];hks::HksGlobal* m_global;};
struct HksCompilerSettings {int m_emitStructCode;const char** m_stripNames;int m_emitGlobalMemoization,_m_isHksGlobalMemoTestingMode,m_bytecodeSharingFormat,m_enableIntLiterals;void* m_debugMap;};
namespace hks {
class HksGlobal {public:unsigned char globalState[0x150];CodeGenerator* m_codeGenerator;};
class CompilerStateInterface;
class __declspec(novtable) CompilerParseAcceptor {public:virtual ~CompilerParseAcceptor();};
class BinOperatorEnum {};class UnOperatorEnum {};
struct StructSlot {StructSlot():m_name(0),m_protoIndex(0),m_type(0),m_specialSlot(0){}InternString* m_name;unsigned short m_protoIndex;unsigned char m_type;int m_specialSlot;unsigned char m_slotIndex,m_slotPosIndex;};
struct StructProto {uint64_t m_slotsSize;int m_hasMeta,m_hasBacking,m_isForward;unsigned short m_protoIndex;InternString* m_name;StructSlot m_slots[1];};
template<class T,int Initial,int Growth> class HksDynamicVector {
public:
    struct Node {
        Node():m_buffer(reinterpret_cast<T*>(m_bufferStorage)),m_nextNode(0),m_prevNode(0){}
        uint64_t m_bufferStorage[sizeof(T)*Initial/8];
        T* m_buffer;
        Node* m_nextNode;Node* m_prevNode;
    };
    HksDynamicVector(lua_State* state):m_state(state),m_firstNode(0),m_currentNode(0),m_bufferCurrentPlace(0),m_bufferNextPlace(0),m_size(0),m_storageSize(0) {m_firstNode=&m_stackNode;m_currentNode=m_firstNode;m_bufferNextPlace=m_currentNode->m_buffer;m_storageSize=Initial;}
    lua_State* m_state;
    Node m_stackNode;
    Node *m_firstNode,*m_currentNode;
    T *m_bufferCurrentPlace,*m_bufferNextPlace;
    unsigned int m_size,m_storageSize;
};
template<class T,int Initial,int Growth> class HksDynamicDestructVector : public HksDynamicVector<T,Initial,Growth> {public:HksDynamicDestructVector(lua_State* state):HksDynamicVector<T,Initial,Growth>(state){}};
class CodeGenerator : public CompilerParseAcceptor,public BinOperatorEnum,public UnOperatorEnum {
public:
    struct ConstructorState {uint64_t stateStorage[34];};
    struct NamePart {InternString* m_name;int m_type;};
    struct FunctionGenerationState {uint64_t stateStorage[962];};
    CodeGenerator(lua_State*,CompilerStateInterface*,const HksCompilerSettings&);
    virtual ~CodeGenerator();
    lua_State* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;
    HksCompilerSettings m_settings;
    HksDynamicDestructVector<ConstructorState,4,2> m_tableConstructors;
    HksDynamicVector<NamePart,4,2> m_functionNameStack;
    HksDynamicDestructVector<FunctionGenerationState,4,4> m_fungenStack;
    int m_assignmentSkipStore;
    unsigned int m_assignmentNumExpressions;
    Method* m_parseResult;
    StructProto m_structProto;
    StructSlot m_dummySlots[223];
    const StructProto* m_mkStructProto;
};
// src: PC_PDB_2019 0x141a221f0
CodeGenerator::CodeGenerator(lua_State* s,CompilerStateInterface* stateInterface,const HksCompilerSettings& settings):m_state(s),m_stateInterface(stateInterface),m_settings(settings),m_tableConstructors(m_state),m_functionNameStack(m_state),m_fungenStack(m_state),m_parseResult(0),m_mkStructProto(0) {
    m_next=s->m_global->m_codeGenerator;
    s->m_global->m_codeGenerator=this;
}
}}
}   // namespace f4m_141a221f0

// @f4 0x141a223c0
namespace f4m_141a223c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x30];
    unsigned char m50; // +0x50
    uint8_t pad51[0x487];
    Object6* m4d8; // +0x4d8
    uint8_t pad4e0[0x58];
    Object4* m538; // +0x538
    uint8_t pad540[0x20];
    unsigned char m560; // +0x560
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
};

struct Object4
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern unsigned char DAT_142df6cc8[];
extern unsigned char DAT_142df7178[];
void FUN_141a064d0(void*, void*, int, int);
void FUN_141a49b50(void*);
void FUN_141a49ea0(void*, void*);

void* FUN_141a223c0(Object* apArg1)
{
    apArg1->m0 = DAT_142df7178;
    void* value = apArg1->m10->m10;
    apArg1->m10->m10->m150 = apArg1->m18;
    FUN_141a49ea0(&apArg1->m560, value);
    if (apArg1->m538->m48 != 0)
    {
        void* value3 = apArg1->m538->m48;
        Object5* cur = (Object5*)value3;
        void* value5;
        do
        {
            value5 = cur->m48;
            FUN_141a064d0(apArg1->m4d8->m10, cur, 0x21 + 0x37, 0x21);
            cur = (Object5*)value5;
        } while (cur != 0);
    }
    FUN_141a49b50(&apArg1->m50);
    apArg1->m0 = DAT_142df6cc8;
    return DAT_142df6cc8;
}
}   // namespace f4m_141a223c0

// @f4 0x141a22460
namespace f4m_141a22460 {
typedef void (*Callback)(__int64, __int64);
void FUN_141a22460(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 ptr;
    __int64 cursor;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    __int64 cursor2;
    value2 = *(__int64*)((char*)obj + 0x7df0);
    if (value2 != 0) {
        ((Callback)value)(*(__int64*)((char*)obj + 0x10), value2);
        return;
    }
    if (*(__int64*)((char*)obj + 0x7dd0) != 0) {
        ptr = *(__int64*)((char*)obj + 0x7dc0);
        cursor = *(__int64*)((char*)ptr + 0x7840);
        if (cursor != 0) {
            again:
            value3 = *(__int64*)((char*)cursor + 8);
            if (value3 != 0) {
                ((Callback)value)(*(__int64*)((char*)obj + 0x10), value3);
            }
            ptr2 = *(__int64*)((char*)cursor + 8);
            if (ptr2 != 0) {
                if (*(__int64*)((char*)ptr2 + 0x40) != 0) goto done2;
            }
            if (*(__int64*)((char*)cursor + 0xcc0) != 0) {
                ptr3 = *(__int64*)((char*)cursor + 0xcb0);
                cursor2 = *(__int64*)((char*)ptr3 + 0x40);
                if (cursor2 != 0) {
                    again2:
                    ((Callback)value)(*(__int64*)((char*)obj + 0x10), *(__int64*)cursor2);
                    if (cursor2 == *(__int64*)((char*)ptr3 + 0x40) + 56) {
                        ptr3 = *(__int64*)((char*)ptr3 + 0x48);
                        if (ptr3 != 0) {
                            cursor2 = *(__int64*)((char*)ptr3 + 0x40);
                            goto done;
                        }
                        cursor2 = 0;
                        ptr3 = 0;
                        goto done;
                    }
                    cursor2 += 8;
                    done:
                    if (cursor2 != *(__int64*)((char*)cursor + 0xcc8)) {
                        if (cursor2 != 0) goto again2;
                    }
                }
            }
            done2:
            if (cursor == *(__int64*)((char*)ptr + 0x7840) + 23088) {
                ptr = *(__int64*)((char*)ptr + 0x7848);
                if (ptr != 0) {
                    cursor = *(__int64*)((char*)ptr + 0x7840);
                    goto done3;
                }
                cursor = 0;
                ptr = 0;
                goto done3;
            }
            cursor += 7696;
            done3:
            if (cursor != *(__int64*)((char*)obj + 0x7dd8)) {
                if (cursor != 0) goto again;
            }
        }
    }
}
}   // namespace f4m_141a22460

// @f4 0x141a225b0
namespace f4m_141a225b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x24];
    int m3c; // +0x3c
    uint8_t pad40[0x520];
    unsigned char m560; // +0x560
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x1a8];
    unsigned char m1a8; // +0x1a8
};

struct Object4
{
    uint8_t pad0[0xf58];
    unsigned char mf58; // +0xf58
};

void* FUN_141a06a10(void*, void*, const char*, int);
void FUN_141a26500(void*, void*, Object*, void*);
void FUN_141a26bd0(Object4*);
Object4* FUN_141a26c70(Object*);
void FUN_141a26f80(Object*, int, int, int, int);
void* FUN_141a54e70(void*);

void FUN_141a225b0(Object* apArg1)
{
    void* result = FUN_141a06a10(&apArg1->m10->m10->m1a8, apArg1->m10, "(main chunk)", 0xc);
    void* result2 = FUN_141a54e70(&apArg1->m560);
    if (result2 != 0)
    {
        FUN_141a26500(result2, apArg1->m10, apArg1, result);
    }
    Object4* result4 = (Object4*)FUN_141a26c70(apArg1);
    result4->mf58 = 2;
    Object4* result5 = (Object4*)FUN_141a26c70(apArg1);
    FUN_141a26bd0(result5);
    if (apArg1->m3c != 0)
    {
        FUN_141a26f80(apArg1, 1 + 8, 0, 1, 0);
    }
}
}   // namespace f4m_141a225b0

// @f4 0x141a22660
namespace f4m_141a22660 {
namespace hkbInternal {
namespace hks {

struct Method;

template <class T, unsigned int BlockSize, unsigned int RetainedBlocks>
class HksDynamicVector {
public:
    void decrement();

    void popBack()
    {
        const size_t topOffset = 0x7870;
        T* finished = *reinterpret_cast<T**>(reinterpret_cast<unsigned char*>(this) + topOffset);
        decrement();
        finished->~T();
    }
};

class CodeGenerator {
public:
    virtual void onParseEnd();

protected:
    class FunctionGenerationState {
    public:
        ~FunctionGenerationState();
        void popConstantsHash();
    };

    FunctionGenerationState& getTopFun() const;
    void closeFunction();
};

// src: PC_PDB_2019 0x141a22660
void CodeGenerator::onParseEnd()
{
    const size_t methodOffset = 0x8;
    const size_t functionsOffset = 0x560;
    const size_t resultOffset = 0x7df0;
    typedef HksDynamicVector<FunctionGenerationState, 4, 4> FunctionStack;

    closeFunction();
    unsigned char* generator = reinterpret_cast<unsigned char*>(this);
    const unsigned char* state = reinterpret_cast<const unsigned char*>(&getTopFun());
    *reinterpret_cast<Method**>(generator + resultOffset) = *reinterpret_cast<Method* const*>(state + methodOffset);
    getTopFun().popConstantsHash();

    reinterpret_cast<FunctionStack*>(generator + functionsOffset)->popBack();
}

}
}
}   // namespace f4m_141a22660

// @f4 0x141a226c0
namespace f4m_141a226c0 {
void FUN_141a26d40();

void FUN_141a226c0(void)
{
    FUN_141a26d40();
    return;
}
}   // namespace f4m_141a226c0

// @f4 0x141a226d0
namespace f4m_141a226d0 {
void FUN_141a26ee0();

void FUN_141a226d0(void)
{
    FUN_141a26ee0();
    return;
}
}   // namespace f4m_141a226d0

// @f4 0x141a226e0
namespace f4m_141a226e0 {
struct Obj_141a226e0
{
    void FUN_141a226e0();
};

void Obj_141a226e0::FUN_141a226e0()
{
}
}   // namespace f4m_141a226e0

// @f4 0x141a226f0
namespace f4m_141a226f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1798];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x8];
    int m14; // +0x14
};

Object* FUN_141a26c70(void*);

void FUN_141a226f0(void* apArg1)
{
    Object2* value = FUN_141a26c70(apArg1)->m1798;
    FUN_141a26c70(apArg1)->m1798->m8 = value->m14;
}
}   // namespace f4m_141a226f0

// @f4 0x141a22730
namespace f4m_141a22730 {
struct Obj_141a22730
{
    void FUN_141a22730();
};

void Obj_141a22730::FUN_141a22730()
{
}
}   // namespace f4m_141a22730

// @f4 0x141a22740
namespace f4m_141a22740 {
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
    unsigned int m4; // +0x4
};

Object* FUN_141a26c70(void*);
Object2* FUN_141a54f50(void*);

Object* FUN_141a22740(void* apArg1)
{
    Object* result = FUN_141a26c70(apArg1);
    Object2* result2 = FUN_141a54f50(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 3;
        result2->m14 = 0xffffffff;
    }
    Object* result3 = FUN_141a26c70(apArg1);
    result3->m1798->m4 = 0xffffffff;
    return result3;
}
}   // namespace f4m_141a22740

// @f4 0x141a22790
namespace f4m_141a22790 {
struct Target_141a297f0;

struct Inner_141a22790
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer_141a22790
{
    uint8_t unk00[0x1798];
    Inner_141a22790* inner;
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
uint32_t FUN_141a29fd0(void* self);
void FUN_141a2b400(void* self, uint32_t* ptr, uint32_t value);
void FUN_141a2b7e0(void* self, uint32_t value);

void FUN_141a22790(void* self)
{
    Outer_141a22790* outer = (Outer_141a22790*)FUN_141a26c70((Target_141a297f0*)self);
    Inner_141a22790* inner = outer->inner;
    uint32_t value = FUN_141a29fd0(self);
    FUN_141a2b400(self, &inner->unk04, value);

    Outer_141a22790* outer2 = (Outer_141a22790*)FUN_141a26c70((Target_141a297f0*)self);
    FUN_141a2b7e0(self, outer2->inner->unk08);
}
}   // namespace f4m_141a22790

// @f4 0x141a227f0
namespace f4m_141a227f0 {
struct Target_141a297f0;

struct Inner_141a227f0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer_141a227f0
{
    uint8_t unk00[0x1798];
    Inner_141a227f0* inner;
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
uint32_t FUN_141a29fd0(void* self);
void FUN_141a2b400(void* self, uint32_t* ptr, uint32_t value);
void FUN_141a2b7e0(void* self, uint32_t value);

void FUN_141a227f0(void* self)
{
    Outer_141a227f0* outer = (Outer_141a227f0*)FUN_141a26c70((Target_141a297f0*)self);
    Inner_141a227f0* inner = outer->inner;
    uint32_t value = FUN_141a29fd0(self);
    FUN_141a2b400(self, &inner->unk04, value);

    Outer_141a227f0* outer2 = (Outer_141a227f0*)FUN_141a26c70((Target_141a297f0*)self);
    FUN_141a2b7e0(self, outer2->inner->unk08);
}
}   // namespace f4m_141a227f0

// @f4 0x141a22850
namespace f4m_141a22850 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

Object* FUN_141a26c70(void*);
void FUN_141a2b7e0(void*, int);
void FUN_141a4e3d0(void*);

void FUN_141a22850(void* apArg1)
{
    FUN_141a2b7e0(apArg1, FUN_141a26c70(apArg1)->m1798->m4);
    FUN_141a4e3d0(&FUN_141a26c70(apArg1)->m1708);
}
}   // namespace f4m_141a22850

// @f4 0x141a22890
namespace f4m_141a22890 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    int m8; // +0x8
};

Object* FUN_141a26c70(void*);
void* FUN_141a2b400(void*, void*, int);
void* FUN_141a2b7e0(void*, int);
void FUN_141a4e3d0(void*);

void FUN_141a22890(void* apArg1)
{
    Object* result = (Object*)FUN_141a26c70(apArg1);
    Object2* value2 = result->m1798;
    Object* result2 = (Object*)FUN_141a26c70(apArg1);
    FUN_141a2b400(apArg1, &result2->m1798->m4, value2->m8);
    Object* result4 = (Object*)FUN_141a26c70(apArg1);
    FUN_141a2b7e0(apArg1, result4->m1798->m4);
    Object* result6 = (Object*)FUN_141a26c70(apArg1);
    FUN_141a4e3d0(&result6->m1708);
}
}   // namespace f4m_141a22890

// @f4 0x141a22910
namespace f4m_141a22910 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

Object* FUN_141a26c70();
Object2* FUN_141a54f50(void*);

Object2* FUN_141a22910()
{
    Object* result = FUN_141a26c70();
    Object2* result2 = FUN_141a54f50(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 1;
        result2->m14 = 0xffffffff;
    }
    return result2;
}
}   // namespace f4m_141a22910

// @f4 0x141a22950
namespace f4m_141a22950 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

Object* FUN_141a26c70(void*);
void FUN_141a26ee0(void*);
void FUN_141a2b7e0(void*, int);
void FUN_141a4e3d0(void*);

void FUN_141a22950(void* apArg1)
{
    FUN_141a26ee0(apArg1);
    FUN_141a2b7e0(apArg1, FUN_141a26c70(apArg1)->m1798->m14);
    FUN_141a4e3d0(&FUN_141a26c70(apArg1)->m1708);
}
}   // namespace f4m_141a22950

// @f4 0x141a229a0
namespace f4m_141a229a0 {
struct Target_141a297f0;

struct Stats_141a229a0 {
    int32_t unk00;    
    int32_t value4;   
    int32_t value8;   
};

struct GlobalState_141a229a0 {
    uint8_t unk00[0x1798];    
    Stats_141a229a0* stats;   
};

struct VirtualObject_141a229a0 {
    virtual int32_t unk00();  
    virtual int32_t unk08();  
    virtual int32_t unk10();  
    virtual int32_t unk18();  
};

struct Self_141a229a0 {
    uint8_t unk00[0x20];                  
    VirtualObject_141a229a0* subObject;   
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
int32_t FUN_141a2b510(Self_141a229a0* self);

void FUN_141a229a0(Self_141a229a0* self)
{
    Stats_141a229a0* stats = reinterpret_cast<GlobalState_141a229a0*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->stats;
    stats->value8 = FUN_141a2b510(self);
    stats = reinterpret_cast<GlobalState_141a229a0*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)))->stats;
    stats->value4 = self->subObject->unk18();
}
}   // namespace f4m_141a229a0

// @f4 0x141a22a00
namespace f4m_141a22a00 {
void FUN_141a26d40(void*, int);

void FUN_141a22a00(void* apArg1)
{
    FUN_141a26d40(apArg1, 1);
}
}   // namespace f4m_141a22a00

// @f4 0x141a22a10
namespace f4m_141a22a10 {
struct Obj_141a22a10
{
    void FUN_141a22a10();
};

void Obj_141a22a10::FUN_141a22a10()
{
}
}   // namespace f4m_141a22a10

// @f4 0x141a22a20
namespace f4m_141a22a20 {
struct Object_141a2b770;
struct Target_141a297f0;

struct Inner_141a22a20 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer_141a22a20 {
    uint8_t unk00[0x1798];
    Inner_141a22a20* inner;
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
uint32_t FUN_141a29fd0(void*);
void FUN_141a2b770(Object_141a2b770*, int, int);
void FUN_141a2a370(void* self, uint32_t value);

void FUN_141a22a20(void* self)
{
    Outer_141a22a20* outer = reinterpret_cast<Outer_141a22a20*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)));
    Inner_141a22a20* inner = outer->inner;

    int value = FUN_141a29fd0(self);
    FUN_141a2b770(reinterpret_cast<Object_141a2b770*>(self), value, inner->unk08);

    Outer_141a22a20* outer2 = reinterpret_cast<Outer_141a22a20*>(FUN_141a26c70(reinterpret_cast<Target_141a297f0*>(self)));
    FUN_141a2a370(self, outer2->inner->unk04);
}
}   // namespace f4m_141a22a20

// @f4 0x141a22a80
namespace f4m_141a22a80 {
void FUN_141a26d40(void*, int);

void FUN_141a22a80(void* apArg1)
{
    FUN_141a26d40(apArg1, 1);
}
}   // namespace f4m_141a22a80

// @f4 0x141a22a90
namespace f4m_141a22a90 {
void FUN_141a26ee0();

void FUN_141a22a90(void)
{
    FUN_141a26ee0();
    return;
}
}   // namespace f4m_141a22a90

// @f4 0x141a22aa0
namespace f4m_141a22aa0 {
void FUN_141a289f0(void*, int);

void FUN_141a22aa0(void* apArg1)
{
    FUN_141a289f0(apArg1, 3);
}
}   // namespace f4m_141a22aa0

// @f4 0x141a22ab0
namespace f4m_141a22ab0 {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct lua_State;

enum HksObjectType {
    HKS_OBJECT_TYPE_NONE
};

enum Opcode {
    HKS_OPCODE_FORPREP = 62
};

struct TypeInfo {
    HksObjectType m_type;
    const StructProto* m_proto;
    int m_isStaticType;
};

template <typename T, unsigned int N>
struct DynamicVectorNode {
    unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
    T* m_buffer;
    DynamicVectorNode* m_nextNode;
    DynamicVectorNode* m_prevNode;
};

template <typename T, unsigned int N>
struct DynamicVector {
    lua_State* const m_state;
    DynamicVectorNode<T, N> m_stackNode;
    DynamicVectorNode<T, N>* m_firstNode;
    DynamicVectorNode<T, N>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    const T& operator[](unsigned int index) const {
        unsigned int nodeIndex = index >> 4;
        unsigned int elementIndex = index & 0xF;
        if (m_size >> 4 == nodeIndex)
            return m_currentNode->m_buffer[elementIndex];
        DynamicVectorNode<T, N>* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
            node = node->m_nextNode;
        return node->m_buffer[elementIndex];
    }
};

struct ForData {
    unsigned int m_firstLine;
    unsigned int m_prepInstructionPC;
    unsigned __int16 m_firstRegister;
    unsigned __int16 m_numVars;
    int m_isNumeric;
};

struct LoopState {
    int m_kind;
    ForData m_fordata;
    int m_conditionalFalseJump;
};

class CodeGenerator;

struct FunctionGenerationState {
    unsigned __int8 m_reserved000[0xE88];
    unsigned int m_numActiveLocals;
    unsigned __int8 m_reservedE8C[0xF70 - 0xE8C];
    DynamicVector<TypeInfo, 16> m_localVarsTyping;
    unsigned __int8 m_reserved1138[0x1708 - 0x1138];
    DynamicVector<LoopState, 4> m_loopStack;
    unsigned int m_localsLHSCount;
    CodeGenerator* m_owner;
};

class CodeGenerator {
public:
    virtual void onForBodyStart();
};

}  // namespace hks
}  // namespace hkbInternal

extern "C" {
hkbInternal::hks::FunctionGenerationState* FUN_141a26c70(hkbInternal::hks::CodeGenerator* self);
void FUN_141a26d40(hkbInternal::hks::CodeGenerator* self, int isFunc);
unsigned int FUN_141a270b0(hkbInternal::hks::CodeGenerator* self, int op, unsigned int firstRegister, int sBx);
void FUN_141a27c20(hkbInternal::hks::CodeGenerator* self, const hkbInternal::hks::TypeInfo* info, unsigned int reg);
void FUN_141a289f0(hkbInternal::hks::CodeGenerator* self, unsigned __int16 numVars);
void FUN_141a28ce0(hkbInternal::hks::CodeGenerator* self, unsigned __int16 numVars);
unsigned int FUN_141a29fd0(hkbInternal::hks::CodeGenerator* self);
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a22ab0
void CodeGenerator::onForBodyStart() {
    LoopState* forData = FUN_141a26c70(this)->m_loopStack.m_bufferCurrentPlace;
    if (forData->m_fordata.m_isNumeric != 0)
        forData->m_fordata.m_prepInstructionPC = FUN_141a270b0(this, HKS_OPCODE_FORPREP, forData->m_fordata.m_firstRegister, -1);
    else
        forData->m_fordata.m_prepInstructionPC = FUN_141a29fd0(this);
    FUN_141a26d40(this, 0);
    FUN_141a289f0(this, forData->m_fordata.m_numVars);
    FUN_141a28ce0(this, forData->m_fordata.m_numVars);

    FunctionGenerationState* topFun = FUN_141a26c70(this);
    FunctionGenerationState* func = FUN_141a26c70(this);
    unsigned __int64 count = 0;
    int localIndex = func->m_numActiveLocals - 1;

    for (; count < forData->m_fordata.m_numVars; ++count) {
        FUN_141a27c20(this, &topFun->m_localVarsTyping[localIndex], localIndex);
        --localIndex;
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a22ab0

// @f4 0x141a22bf0
namespace f4m_141a22bf0 {
namespace hkbInternal
{
enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks
{
class StructProto;

enum Opcode { OP_FOR_LOOP_GENERIC = 0x0e, OP_FOR_LOOP_NUMERIC = 0x3f };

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
    virtual void onForBodyEnd();

protected:
    class FunctionState
    {
    public:
        char pad00[4];
        unsigned int m_line;            // 0x04
        int m_jumpList;                 // 0x08
        uint16_t m_baseRegister;        // 0x0c
        uint16_t m_numVars;             // 0x0e
        int m_isNumeric;                // 0x10
    };

    class FunctionGenerationState
    {
    public:
        char pad00[0x1798];
        FunctionState* m_fs;            // 0x1798
    };

    FunctionGenerationState& getTopFun() const;
    void leaveBlock();
    unsigned int appendCodeABC(Opcode op, int a, int b, int c);
    unsigned int appendCodeAsBx(Opcode op, int a, int sbx);
    unsigned int appendCodeJump();
    void setLastInstructionLine(unsigned int line);
    void patchJumpList(int list, int target);
    void patchJumpsToHere(int list);
};

// src: PC_PDB_2019 0x141a22bf0
void CodeGenerator::onForBodyEnd()
{
    FunctionState* fs = getTopFun().m_fs;
    leaveBlock();
    patchJumpsToHere(fs->m_jumpList);
    unsigned int pc;
    if (fs->m_isNumeric)
        pc = appendCodeAsBx(OP_FOR_LOOP_NUMERIC, fs->m_baseRegister, -1);
    else
        pc = appendCodeABC(OP_FOR_LOOP_GENERIC, fs->m_baseRegister, 0, fs->m_numVars);
    setLastInstructionLine(fs->m_line);
    if (!fs->m_isNumeric)
        pc = appendCodeJump();
    patchJumpList(pc, fs->m_jumpList + 1);
}
}
}
}   // namespace f4m_141a22bf0

// @f4 0x141a22ca0
namespace f4m_141a22ca0 {
namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksObjectType)
    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TBOOLEAN = 1,
        TLIGHTUSERDATA = 2,
        TNUMBER = 3
    };

    namespace hks
    {
        class StructProto;

        // src: PC_PDB_2019 (hkbInternal::hks::HksDynamicVector<T, N, G>)
        template <class T, int N, int G>
        class HksDynamicVector
        {
        public:
            T& increment();
        };

        // src: PC_PDB_2019 (hkbInternal::hks::CompilerParseAcceptor)
        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        // src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator, the parts used here)
        class CodeGenerator : public CompilerParseAcceptor
        {
        public:
            // One open loop of the function being generated.
            class LoopState
            {
            public:
                LoopState() : m_breakJumps(0), m_continueLabel(-1) {}

                int            m_breakJumps;     // 00
                unsigned int   m_firstLine;      // 04
                int            m_unk08;          // 08
                unsigned short m_firstRegister;  // 0c
                int            m_loopType;       // 10
                int            m_continueLabel;  // 14
            };

            class FunctionGenerationState
            {
            public:
                char                                 m_unk0000[0xc44];
                unsigned short                       m_numActiveVariables;  // c44
                char                                 m_unk0c46[0x1708 - 0xc46];
                HksDynamicVector<LoopState, 4, 2>    m_loops;               // 1708
            };

            virtual void onForNumericStart(unsigned int firstLine);

        protected:
            FunctionGenerationState& getTopFun() const;
            void createLocalVariable(const char* name, unsigned int index, HksObjectType type, const StructProto* structProto);
        };

        // src: PC_PDB_2019 0x141a22ca0
        void CodeGenerator::onForNumericStart(unsigned int firstLine)
        {
            LoopState* loop = new (&getTopFun().m_loops.increment()) LoopState;
            loop->m_firstRegister = getTopFun().m_numActiveVariables;
            loop->m_firstLine = firstLine;
            loop->m_loopType = 1;
            createLocalVariable("(for index)", 0, TNUMBER, 0);
            createLocalVariable("(for limit)", 1, TNUMBER, 0);
            createLocalVariable("(for step)", 2, TNUMBER, 0);
        }
    }
}
}   // namespace f4m_141a22ca0

// @f4 0x141a22d80
namespace f4m_141a22d80 {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* FUN_141a26c70();
void FUN_141a4e3d0(void*);

void FUN_141a22d80()
{
    FUN_141a4e3d0(&FUN_141a26c70()->m1708);
}
}   // namespace f4m_141a22d80

// @f4 0x141a22da0
namespace f4m_141a22da0 {
void FUN_141a28b50(void* owner, void* arg2, int arg3, int arg4, void* arg5);

void FUN_141a22da0(void* owner, void* arg2)
{
    FUN_141a28b50(owner, arg2, 3, -1, 0);
}
}   // namespace f4m_141a22da0

// @f4 0x141a22dd0
namespace f4m_141a22dd0 {
struct Obj_141a22dd0
{
    void FUN_141a22dd0();
};

void Obj_141a22dd0::FUN_141a22dd0()
{
}
}   // namespace f4m_141a22dd0

// @f4 0x141a22de0
namespace f4m_141a22de0 {
struct Obj_141a22de0
{
    void FUN_141a22de0();
};

void Obj_141a22de0::FUN_141a22de0()
{
}
}   // namespace f4m_141a22de0

// @f4 0x141a22df0
namespace f4m_141a22df0 {
struct Obj_141a22df0
{
    void FUN_141a22df0();
};

void Obj_141a22df0::FUN_141a22df0()
{
}
}   // namespace f4m_141a22df0

// @f4 0x141a22e00
namespace f4m_141a22e00 {
struct Obj_141a22e00
{
    void FUN_141a22e00();
};

void Obj_141a22e00::FUN_141a22e00()
{
}
}   // namespace f4m_141a22e00

// @f4 0x141a22e10
namespace f4m_141a22e10 {
struct Obj_141a22e10
{
    void FUN_141a22e10();
};

void Obj_141a22e10::FUN_141a22e10()
{
}
}   // namespace f4m_141a22e10

// @f4 0x141a22e20
namespace f4m_141a22e20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1798];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
};

Object* FUN_141a26c70();

int FUN_141a22e20()
{
    FUN_141a26c70()->m1798->me = 1;
    return 1;
}
}   // namespace f4m_141a22e20

// @f4 0x141a22e50
namespace f4m_141a22e50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
    uint8_t padc48[0xb50];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
};

Object* FUN_141a26c70(void*);
void FUN_141a27000(void*, int, int, int);
int FUN_141a28150(void*, float);
void FUN_141a28ce0(void*, int);

Object* FUN_141a22e50(void* apArg1)
{
    int result = FUN_141a28150(apArg1, 1.0f);
    Object* result2 = FUN_141a26c70(apArg1);
    FUN_141a27000(apArg1, 0x19, result2->mc44, result);
    FUN_141a28ce0(apArg1, 1);
    Object* result5 = FUN_141a26c70(apArg1);
    result5->m1798->me = 1;
    return result5;
}
}   // namespace f4m_141a22e50

// @f4 0x141a22ec0
namespace f4m_141a22ec0 {
namespace hkbInternal {
namespace hks {

struct LoopState
{
    int m_kind;                      // +0x00
    char pad0[8];                    // +0x04
    unsigned short m_firstRegister;  // +0x0c
    char pad1[2];                    // +0x0e
    int m_isNumeric;                 // +0x10
    int m_conditionalFalseJump;      // +0x14
};

struct LoopStackVector {};

struct FunctionGenerationState
{
    char pad0[0xc44];
    unsigned short m_firstFreeReg;   // +0xc44
    char pad1[0x1708 - 0xc44 - 2];
    LoopStackVector m_loopStack;     // +0x1708
};

class CodeGenerator
{
public:
    virtual void onForListStart();
};

extern "C" {
FunctionGenerationState* FUN_141a26c70(void* self);
LoopState* FUN_141a54f50(LoopStackVector* stack);
}

// src: PC_PDB_2019 0x141a22ec0
void CodeGenerator::onForListStart()
{
    FunctionGenerationState* topFun = FUN_141a26c70(this);
    LoopState* v3 = FUN_141a54f50(&topFun->m_loopStack);
    LoopState* v4;
    if (v3 != nullptr)
    {
        v4 = v3;
        v3->m_kind = 0;
        v3->m_conditionalFalseJump = -1;
    }
    else
    {
        v4 = nullptr;
    }
    unsigned short firstReg = FUN_141a26c70(this)->m_firstFreeReg;
    v4->m_isNumeric = 0;
    v4->m_firstRegister = firstReg;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a22ec0

// @f4 0x141a22f30
namespace f4m_141a22f30 {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* FUN_141a26c70();
void FUN_141a4e3d0(void*);

void FUN_141a22f30()
{
    FUN_141a4e3d0(&FUN_141a26c70()->m1708);
}
}   // namespace f4m_141a22f30

// @f4 0x141a22f50
namespace f4m_141a22f50 {
namespace hkbInternal
{
enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks
{
class StructProto;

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
    virtual void onForListIteratorsStart();

protected:
    class FunctionState
    {
    public:
        char pad00[0xe];
        uint16_t m_numRegisters;    // 0x0e
    };

    class FunctionGenerationState
    {
    public:
        char pad00[0x1798];
        FunctionState* m_fs;        // 0x1798
    };

    FunctionGenerationState& getTopFun() const;
    void createLocalVariable(const char* name, unsigned int reg, HksObjectType type, const StructProto* proto);
};

// src: PC_PDB_2019 0x141a22f50
void CodeGenerator::onForListIteratorsStart()
{
    FunctionState* fs = getTopFun().m_fs;
    fs->m_numRegisters = 0;
    createLocalVariable("(for generator)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
    createLocalVariable("(for state)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
    createLocalVariable("(for control)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
}
}
}
}   // namespace f4m_141a22f50
