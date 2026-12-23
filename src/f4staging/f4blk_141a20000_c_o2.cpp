// src/f4staging/f4blk_141a20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>

// @f4 0x141a2c140
namespace f4m_141a2c140 {
namespace hkbInternal {

struct HksCompilerSettings {
    uint64_t unk00;
    const char** stripNames;
    size_t getStripSize() const;
};

struct lua_State;

namespace hks {

class InternString;

struct StringTable {
    InternString* internPinned(hkbInternal::lua_State* L, const char* str, size_t len);
};

enum AllocTypes {
    ALLOC_STRIP_NAMES = 0x23
};

void* getMemoryNoHeader(hkbInternal::lua_State* L, size_t size, AllocTypes type);

class CompilerParseAcceptor;

class CompilerStateInterface {
public:
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void* getState() = 0;
};

} // namespace hks

struct GlobalState {
    uint8_t pad00[0x1a8];
    hks::StringTable stringTable;
};

struct lua_State {
    uint8_t pad00[0x10];
    GlobalState* globalState;
};

namespace hks {

struct PreprocessorBuffer {
    uint8_t storage[0x1960];
    uint8_t* ptr;
    size_t size;
    size_t capacity;

    PreprocessorBuffer() : ptr(storage), size(0), capacity(0) {}
};

struct TokenStream {
    lua_State* state;
    PreprocessorBuffer buffer;
    PreprocessorBuffer* bufA;
    PreprocessorBuffer* bufB;
    void* unk10;
    uint8_t* cur;
    uint32_t unk20;
    uint32_t unk24;

    TokenStream(lua_State* L)
        : state(L), buffer(), unk10(nullptr), cur(nullptr), unk20(0), unk24(0) {
        bufA = &buffer;
        bufB = &buffer;
        cur = bufA->ptr;
        unk24 = 4;
    }
};

class StateProxyBase {
public:
    virtual void vfunc0() {}
    lua_State* state;
    void* unk10;
    void* unk18;

    StateProxyBase(lua_State* L)
        : state(L), unk10(nullptr), unk18(nullptr) {}
};

class Preprocessor {
public:
    class PreprocessorStateProxy : public StateProxyBase {
    public:
        virtual void vfunc0();
        Preprocessor* owner;

        PreprocessorStateProxy(lua_State* L, CompilerStateInterface* stateInterface)
            : StateProxyBase(L) {
            unk10 = stateInterface->getState();
        }
    };

    struct StripList {
        InternString** names;
        size_t count;
        void* unk10;

        StripList() : names(nullptr), count(0), unk10(nullptr) {}
    };

    virtual void vfunc0();

    lua_State* state;
    CompilerStateInterface* stateInterface;
    CompilerParseAcceptor* acceptor;
    PreprocessorStateProxy stateProxy;
    StripList stripList;
    TokenStream stream;

    Preprocessor(lua_State* L, CompilerParseAcceptor* acceptor, const HksCompilerSettings* settings, CompilerStateInterface* stateInterface);
};

// src: PC_PDB_2019 0x141a2c140
Preprocessor::Preprocessor(lua_State* L, CompilerParseAcceptor* acceptor, const HksCompilerSettings* settings, CompilerStateInterface* stateInterface)
    : state(L)
    , stateInterface(stateInterface)
    , acceptor(acceptor)
    , stateProxy(L, stateInterface)
    , stripList()
    , stream(L) {
    stateProxy.owner = this;
    size_t count = settings->getStripSize();
    stripList.count = count;
    if (count != 0) {
        stripList.names = reinterpret_cast<InternString**>(
            getMemoryNoHeader(L, count * sizeof(InternString*), ALLOC_STRIP_NAMES));
        for (size_t i = 0; i < count; ++i) {
            const char* name = settings->stripNames[i];
            size_t len = std::strlen(name);
            stripList.names[i] = L->globalState->stringTable.internPinned(L, name, len);
        }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2c140

// @f4 0x141a2c2b0
namespace f4m_141a2c2b0 {
struct Preprocessor_141a2c2b0
{
    void* vtable;                 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;               
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* buffer;                 
    uint64_t bufferCount;         
    uint64_t unk58;
    uint64_t unk60;
};

extern void* DAT_142df7738;
extern void* DAT_142df7628;
extern void* DAT_142df6cc8;

void FUN_141a064d0(void* allocator, void* buffer, uint64_t byteCount, int tag);
void FUN_141a49950(void* object);

void FUN_141a2c2b0(Preprocessor_141a2c2b0* self)
{
    void* buffer = self->buffer;
    self->vtable = &DAT_142df7738;
    if (buffer != 0)
    {
        void* allocator = *(void**)((uint8_t*)self->unk08 + 0x10);
        FUN_141a064d0(allocator, buffer, self->bufferCount << 3, 0x23);
        self->buffer = 0;
    }
    FUN_141a49950((uint8_t*)self + 0x60);
    self->vtable20 = &DAT_142df7628;
    self->vtable = &DAT_142df6cc8;
}
}   // namespace f4m_141a2c2b0

// @f4 0x141a2c320
namespace f4m_141a2c320 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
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
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
};


void FUN_141a2c320(Object* apArg1)
{
    apArg1->m18->vf146();
}
}   // namespace f4m_141a2c320

// @f4 0x141a2c340
namespace f4m_141a2c340 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class CompilerStateInterface
{
};

class Context
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498(CompilerStateInterface* state);
};

class Preprocessor
{
public:
    uint8_t unknown000[0x10];
    CompilerStateInterface* state;
    Context* context;
};

}
}

hkbInternal::hks::CompilerStateInterface* FUN_141a2c340(
    hkbInternal::hks::Preprocessor* object,
    hkbInternal::hks::CompilerStateInterface* state)
{
    hkbInternal::hks::CompilerStateInterface* previous = object->state;
    object->state = state;
    object->context->unknown498(state);
    return previous;
}
}   // namespace f4m_141a2c340

// @f4 0x141a2c370
namespace f4m_141a2c370 {
typedef uint64_t (*Callback1R)(uint64_t);

void FUN_141a2c370(uint32_t *argument1,uint32_t argument2,int64_t *argument3)
{
  uint32_t value1;
  uint64_t *value2;

  *argument1 = argument2;
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x18)))((uint64_t)(argument3)));
  argument1[1] = value1;
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x28)))((uint64_t)(argument3)));
  argument1[2] = value1;
  value2 = (uint64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3));
  *(uint64_t *)(argument1 + 4) = *value2;
  *(uint64_t *)(argument1 + 6) = value2[1];
  return;
}
}   // namespace f4m_141a2c370

// @f4 0x141a2c3d0
namespace f4m_141a2c3d0 {
typedef uint64_t (*Callback1R)(uint64_t);

void FUN_141a2c3d0(uint32_t *argument1,uint32_t argument2,int64_t *argument3,uint32_t argument4)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *argument1 = argument2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x18)))((uint64_t)(argument3)));
  argument1[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x28)))((uint64_t)(argument3)));
  argument1[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3));
  *(uint64_t *)(argument1 + 4) = *value3;
  value1 = value3[1];
  argument1[8] = argument4;
  *(uint64_t *)(argument1 + 6) = value1;
  return;
}
}   // namespace f4m_141a2c3d0

// @f4 0x141a2c440
namespace f4m_141a2c440 {
typedef uint64_t (*Callback1R)(uint64_t);

void FUN_141a2c440(uint32_t *argument1,uint32_t argument2,int64_t *argument3,uint32_t argument4)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *argument1 = argument2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x18)))((uint64_t)(argument3)));
  argument1[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x28)))((uint64_t)(argument3)));
  argument1[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3));
  *(uint64_t *)(argument1 + 4) = *value3;
  value1 = value3[1];
  argument1[8] = argument4;
  *(uint64_t *)(argument1 + 6) = value1;
  return;
}
}   // namespace f4m_141a2c440

// @f4 0x141a2c4b0
namespace f4m_141a2c4b0 {
typedef uint64_t (*Callback1R)(uint64_t);

void FUN_141a2c4b0(uint32_t *argument1,uint32_t argument2,int64_t *argument3,uint64_t argument4)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *argument1 = argument2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x18)))((uint64_t)(argument3)));
  argument1[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x28)))((uint64_t)(argument3)));
  argument1[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3));
  *(uint64_t *)(argument1 + 4) = *value3;
  value1 = value3[1];
  *(uint64_t *)(argument1 + 8) = argument4;
  *(uint64_t *)(argument1 + 6) = value1;
  return;
}
}   // namespace f4m_141a2c4b0

// @f4 0x141a2c520
namespace f4m_141a2c520 {
// src: PC_PDB_2019 0x141a2c520
struct CompilerToken { unsigned long long a; unsigned long long b; };
class CompilerStateInterface {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual unsigned int Slot3();
  virtual void VSlot4();
  virtual unsigned int Slot5();
  virtual void VSlot6();
  virtual const CompilerToken* Slot7();
};
struct Action {
  unsigned int m_type; unsigned int m_currentLine; unsigned int m_lastLine; unsigned int pad;
  CompilerToken m_token; unsigned long long m_arg1; unsigned long long m_arg2;
};
void FUN_141a2c520(Action* self, unsigned int type, CompilerStateInterface* si, unsigned long long arg1, unsigned long long arg2)
{
  self->m_type = type;
  self->m_currentLine = si->Slot3();
  self->m_lastLine = si->Slot5();
  self->m_token = *si->Slot7();
  self->m_arg1 = arg1;
  self->m_arg2 = arg2;
}
}   // namespace f4m_141a2c520

// @f4 0x141a2c590
namespace f4m_141a2c590 {
// src: PC_PDB_2019 0x141a2c590
struct CompilerToken { unsigned long long a; unsigned long long b; };
class CompilerStateInterface {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual unsigned int Slot3();
  virtual void VSlot4();
  virtual unsigned int Slot5();
  virtual void VSlot6();
  virtual const CompilerToken* Slot7();
};
struct Action {
  unsigned int m_type; unsigned int m_currentLine; unsigned int m_lastLine; unsigned int pad;
  CompilerToken m_token; unsigned long long m_arg1; unsigned int m_arg2;
};
void FUN_141a2c590(Action* self, unsigned int type, CompilerStateInterface* si, unsigned long long arg1, int arg2)
{
  self->m_type = type;
  self->m_currentLine = si->Slot3();
  self->m_lastLine = si->Slot5();
  self->m_token = *si->Slot7();
  self->m_arg1 = arg1;
  self->m_arg2 = arg2;
}
}   // namespace f4m_141a2c590

// @f4 0x141a2c600
namespace f4m_141a2c600 {
// src: PC_PDB_2019 0x141a2c600
namespace hkbInternal { namespace hks {
struct CompilerToken { unsigned long long a; unsigned long long b; };
class CompilerStateInterface {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual unsigned int getCurrentLine();
    virtual void v4();
    virtual unsigned int getLastLine();
    virtual void v6();
    virtual const CompilerToken* getToken();
};
struct Preprocessor {
    enum ActionType { T0 };
    struct Action {
        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        int m_arg1;
        unsigned int m_arg2;
        void initBoolUint(ActionType type, CompilerStateInterface* stateInterface, int arg1, unsigned int arg2);
    };
};
void Preprocessor::Action::initBoolUint(ActionType type, CompilerStateInterface* stateInterface, int arg1, unsigned int arg2) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = *stateInterface->getToken();
    m_arg1 = arg1;
    m_arg2 = arg2;
}
}}
}   // namespace f4m_141a2c600

// @f4 0x141a2c670
namespace f4m_141a2c670 {
namespace hkbInternal { namespace hks {

struct CompilerToken
{
    uint64_t a;
    uint64_t b;
};

class CompilerStateInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual uint32_t getCurrentLine();
    virtual void v4();
    virtual uint32_t getLastLine();
    virtual void v6();
    virtual const CompilerToken& getToken();
};

class Preprocessor
{
public:
    enum ActionType { ACTION_NONE };

    struct Action
    {
        void initNumber(ActionType type, CompilerStateInterface* stateInterface, float arg1);

        ActionType m_type;
        uint32_t m_currentLine;
        uint32_t m_lastLine;
        CompilerToken m_token;
        float m_number;
        char m_pad[0x30 - 0x24];
    };
};

} }

// src: PC_PDB_2019 0x141a2c670
void hkbInternal::hks::Preprocessor::Action::initNumber(ActionType type, CompilerStateInterface* stateInterface, float arg1)
{
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getToken();
    m_number = arg1;
}
}   // namespace f4m_141a2c670

// @f4 0x141a2c6e0
namespace f4m_141a2c6e0 {
typedef uint64_t (*Callback1R)(uint64_t);

void FUN_141a2c6e0(uint32_t *argument1,uint32_t argument2,int64_t *argument3,uint32_t argument4)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *argument1 = argument2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x18)))((uint64_t)(argument3)));
  argument1[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x28)))((uint64_t)(argument3)));
  argument1[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3));
  *(uint64_t *)(argument1 + 4) = *value3;
  value1 = value3[1];
  argument1[8] = argument4;
  *(uint64_t *)(argument1 + 6) = value1;
  return;
}
}   // namespace f4m_141a2c6e0

// @f4 0x141a2c750
namespace f4m_141a2c750 {
typedef uint64_t (*Callback1R)(uint64_t);

void FUN_141a2c750(uint32_t *argument1,uint32_t argument2,int64_t *argument3,uint32_t argument4)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *argument1 = argument2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x18)))((uint64_t)(argument3)));
  argument1[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument3 + 0x28)))((uint64_t)(argument3)));
  argument1[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3));
  *(uint64_t *)(argument1 + 4) = *value3;
  value1 = value3[1];
  argument1[8] = argument4;
  *(uint64_t *)(argument1 + 6) = value1;
  return;
}
}   // namespace f4m_141a2c750

// @f4 0x141a2c7c0
namespace f4m_141a2c7c0 {
// src: PC_PDB_2019 0x141a2c7c0 hkbInternal::hks::Preprocessor::Action::dispatchAction
namespace hkbInternal {
namespace hks {
struct CompilerToken { void* a; void* b; }; // src: reasoned (16 bytes, +0x10..+0x20 of Action)
class CompilerParseAcceptor {
public:
  virtual void Slot0(); // src: reasoned
  virtual void OnAction0(); // src: reasoned (action type 0)
  virtual void OnAction1(); // src: reasoned (action type 1)
  virtual void OnAction2(unsigned int); // src: reasoned (action type 2)
  virtual void OnAction3(); // src: reasoned (action type 3)
  virtual void OnAction4(); // src: reasoned (action type 4)
  virtual void OnAction5(); // src: reasoned (action type 5)
  virtual void OnAction6(); // src: reasoned (action type 6)
  virtual void OnAction7(); // src: reasoned (action type 7)
  virtual void OnAction8(); // src: reasoned (action type 8)
  virtual void OnAction9(); // src: reasoned (action type 9)
  virtual void OnAction10(); // src: reasoned (action type 10)
  virtual void OnAction11(); // src: reasoned (action type 11)
  virtual void OnAction12(); // src: reasoned (action type 12)
  virtual void OnAction13(); // src: reasoned (action type 13)
  virtual void OnAction14(); // src: reasoned (action type 14)
  virtual void OnAction15(); // src: reasoned (action type 15)
  virtual void OnAction16(); // src: reasoned (action type 16)
  virtual void OnAction17(); // src: reasoned (action type 17)
  virtual void OnAction18(); // src: reasoned (action type 18)
  virtual void OnAction19(); // src: reasoned (action type 19)
  virtual void OnAction20(); // src: reasoned (action type 20)
  virtual void OnAction21(); // src: reasoned (action type 21)
  virtual void OnAction22(); // src: reasoned (action type 22)
  virtual void OnAction23(unsigned int); // src: reasoned (action type 23)
  virtual void OnAction24(); // src: reasoned (action type 24)
  virtual void OnAction25(void*); // src: reasoned (action type 25)
  virtual void OnAction26(); // src: reasoned (action type 26)
  virtual void OnAction27(); // src: reasoned (action type 27)
  virtual void OnAction28(); // src: reasoned (action type 28)
  virtual void OnAction29(); // src: reasoned (action type 29)
  virtual void OnAction30(); // src: reasoned (action type 30)
  virtual void OnAction31(); // src: reasoned (action type 31)
  virtual void OnAction32(); // src: reasoned (action type 32)
  virtual void OnAction33(); // src: reasoned (action type 33)
  virtual void OnAction34(); // src: reasoned (action type 34)
  virtual void OnAction35(); // src: reasoned (action type 35)
  virtual void OnAction36(); // src: reasoned (action type 36)
  virtual void OnAction37(void*); // src: reasoned (action type 37)
  virtual void OnAction38(); // src: reasoned (action type 38)
  virtual void OnAction39(unsigned int); // src: reasoned (action type 39)
  virtual void OnAction40(); // src: reasoned (action type 40)
  virtual void OnAction41(); // src: reasoned (action type 41)
  virtual void OnAction42(); // src: reasoned (action type 42)
  virtual void OnAction43(); // src: reasoned (action type 43)
  virtual void OnAction44(); // src: reasoned (action type 44)
  virtual void OnAction45(); // src: reasoned (action type 45)
  virtual void OnAction46(); // src: reasoned (action type 46)
  virtual void OnAction47(unsigned int); // src: reasoned (action type 47)
  virtual void OnAction48(void*); // src: reasoned (action type 48)
  virtual void OnAction49(void*); // src: reasoned (action type 49)
  virtual void OnAction50(void*); // src: reasoned (action type 50)
  virtual void OnAction51(); // src: reasoned (action type 51)
  virtual void OnAction52(); // src: reasoned (action type 52)
  virtual void OnAction53(void*); // src: reasoned (action type 53)
  virtual void OnAction54(); // src: reasoned (action type 54)
  virtual void OnAction55(); // src: reasoned (action type 55)
  virtual void OnAction56(); // src: reasoned (action type 56)
  virtual void OnAction57(); // src: reasoned (action type 57)
  virtual void OnAction58(); // src: reasoned (action type 58)
  virtual void OnAction59(); // src: reasoned (action type 59)
  virtual void OnAction60(void*); // src: reasoned (action type 60)
  virtual void OnAction61(); // src: reasoned (action type 61)
  virtual void OnAction62(); // src: reasoned (action type 62)
  virtual void OnAction63(); // src: reasoned (action type 63)
  virtual void OnAction64(void*); // src: reasoned (action type 64)
  virtual void OnAction65(); // src: reasoned (action type 65)
  virtual void OnAction66(unsigned int); // src: reasoned (action type 66)
  virtual void OnAction67(); // src: reasoned (action type 67)
  virtual void OnAction68(); // src: reasoned (action type 68)
  virtual void OnAction69(); // src: reasoned (action type 69)
  virtual void OnAction70(unsigned int); // src: reasoned (action type 70)
  virtual void OnAction71(); // src: reasoned (action type 71)
  virtual void OnAction72(); // src: reasoned (action type 72)
  virtual void OnAction73(); // src: reasoned (action type 73)
  virtual void OnAction74(void*); // src: reasoned (action type 74)
  virtual void OnAction75(); // src: reasoned (action type 75)
  virtual void OnAction76(void*); // src: reasoned (action type 76)
  virtual void OnAction77(); // src: reasoned (action type 77)
  virtual void OnAction78(); // src: reasoned (action type 78)
  virtual void OnAction79(); // src: reasoned (action type 79)
  virtual void OnAction80(unsigned int); // src: reasoned (action type 80)
  virtual void OnAction81(); // src: reasoned (action type 81)
  virtual void OnAction82(); // src: reasoned (action type 82)
  virtual void OnAction83(void*); // src: reasoned (action type 83)
  virtual void OnAction84(); // src: reasoned (action type 84)
  virtual void OnAction85(); // src: reasoned (action type 85)
  virtual void OnAction86(unsigned int, unsigned int); // src: reasoned (action type 86)
  virtual void OnAction87(); // src: reasoned (action type 87)
  virtual void OnAction88(); // src: reasoned (action type 88)
  virtual void OnAction89(); // src: reasoned (action type 89)
  virtual void OnAction90(); // src: reasoned (action type 90)
  virtual void OnAction91(); // src: reasoned (action type 91)
  virtual void OnAction92(); // src: reasoned (action type 92)
  virtual void OnAction93(); // src: reasoned (action type 93)
  virtual void OnAction94(); // src: reasoned (action type 94)
  virtual void OnAction95(); // src: reasoned (action type 95)
  virtual void OnAction96(void*); // src: reasoned (action type 96)
  virtual void OnAction97(); // src: reasoned (action type 97)
  virtual void OnAction98(); // src: reasoned (action type 98)
  virtual void OnAction99(); // src: reasoned (action type 99)
  virtual void OnAction100(float); // src: reasoned (action type 100)
  virtual void OnAction101(void*); // src: reasoned (action type 101)
  virtual void OnAction102(void*, unsigned int); // src: reasoned (action type 102)
  virtual void OnAction103(); // src: reasoned (action type 103)
  virtual void OnAction104(); // src: reasoned (action type 104)
  virtual void OnAction105(); // src: reasoned (action type 105)
  virtual void OnAction106(); // src: reasoned (action type 106)
  virtual void OnAction107(); // src: reasoned (action type 107)
  virtual void OnAction108(); // src: reasoned (action type 108)
  virtual void OnAction109(); // src: reasoned (action type 109)
  virtual void OnAction110(); // src: reasoned (action type 110)
  virtual void OnAction111(unsigned int); // src: reasoned (action type 111)
  virtual void OnAction112(unsigned int); // src: reasoned (action type 112)
  virtual void OnAction113(unsigned int); // src: reasoned (action type 113)
  virtual void OnAction114(unsigned int); // src: reasoned (action type 114)
  virtual void OnAction115(); // src: reasoned (action type 115)
  virtual void OnAction116(); // src: reasoned (action type 116)
  virtual void OnAction117(); // src: reasoned (action type 117)
  virtual void OnAction118(); // src: reasoned (action type 118)
  virtual void OnAction119(); // src: reasoned (action type 119)
  virtual void OnAction120(void*); // src: reasoned (action type 120)
  virtual void OnAction121(unsigned int); // src: reasoned (action type 121)
  virtual void OnAction122(unsigned int); // src: reasoned (action type 122)
  virtual void OnAction123(); // src: reasoned (action type 123)
  virtual void OnAction124(); // src: reasoned (action type 124)
  virtual void OnAction125(); // src: reasoned (action type 125)
  virtual void OnAction126(unsigned int); // src: reasoned (action type 126)
  virtual void OnAction127(); // src: reasoned (action type 127)
  virtual void OnAction128(); // src: reasoned (action type 128)
  virtual void OnAction129(); // src: reasoned (action type 129)
  virtual void OnAction130(); // src: reasoned (action type 130)
  virtual void OnAction131(); // src: reasoned (action type 131)
  virtual void OnAction132(); // src: reasoned (action type 132)
  virtual void OnAction133(); // src: reasoned (action type 133)
  virtual void OnAction141(void*, void*); // src: reasoned (action type 141)
  virtual void OnAction142(void*, void*); // src: reasoned (action type 142)
  virtual void OnAction143(void*, void*); // src: reasoned (action type 143)
  virtual void OnAction144(void*, void*); // src: reasoned (action type 144)
  virtual void OnAction134(void*); // src: reasoned (action type 134)
  virtual void OnAction135(); // src: reasoned (action type 135)
  virtual void OnAction136(void*); // src: reasoned (action type 136)
  virtual void OnAction137(void*, void*); // src: reasoned (action type 137)
  virtual void OnAction138(); // src: reasoned (action type 138)
  virtual void OnAction139(void*); // src: reasoned (action type 139)
  virtual void OnAction140(); // src: reasoned (action type 140)
};
class Preprocessor {
public:
  enum ActionType { ACTION_FIRST = 0 }; // src: reasoned
  struct Action {
    ActionType m_type;
    unsigned int m_currentLine;
    unsigned int m_lastLine;
    CompilerToken m_token;
    union {
      struct { unsigned int a; unsigned int b; } u;
      struct { void* a; void* b; } p;
      struct { void* a; unsigned int b; } pi;
      float f;
    } m_args;
    void dispatchAction(CompilerParseAcceptor* acceptor);
  };
};
void Preprocessor::Action::dispatchAction(CompilerParseAcceptor* acceptor)
{
  switch (m_type) {
  case 0: acceptor->OnAction0(); break;
  case 1: acceptor->OnAction1(); break;
  case 2: acceptor->OnAction2(m_args.u.a); break;
  case 3: acceptor->OnAction3(); break;
  case 4: acceptor->OnAction4(); break;
  case 5: acceptor->OnAction5(); break;
  case 6: acceptor->OnAction6(); break;
  case 7: acceptor->OnAction7(); break;
  case 8: acceptor->OnAction8(); break;
  case 9: acceptor->OnAction9(); break;
  case 10: acceptor->OnAction10(); break;
  case 11: acceptor->OnAction11(); break;
  case 12: acceptor->OnAction12(); break;
  case 13: acceptor->OnAction13(); break;
  case 14: acceptor->OnAction14(); break;
  case 15: acceptor->OnAction15(); break;
  case 16: acceptor->OnAction16(); break;
  case 17: acceptor->OnAction17(); break;
  case 18: acceptor->OnAction18(); break;
  case 19: acceptor->OnAction19(); break;
  case 20: acceptor->OnAction20(); break;
  case 21: acceptor->OnAction21(); break;
  case 22: acceptor->OnAction22(); break;
  case 23: acceptor->OnAction23(m_args.u.a); break;
  case 24: acceptor->OnAction24(); break;
  case 25: acceptor->OnAction25(m_args.p.a); break;
  case 26: acceptor->OnAction26(); break;
  case 27: acceptor->OnAction27(); break;
  case 28: acceptor->OnAction28(); break;
  case 29: acceptor->OnAction29(); break;
  case 30: acceptor->OnAction30(); break;
  case 31: acceptor->OnAction31(); break;
  case 32: acceptor->OnAction32(); break;
  case 33: acceptor->OnAction33(); break;
  case 34: acceptor->OnAction34(); break;
  case 35: acceptor->OnAction35(); break;
  case 36: acceptor->OnAction36(); break;
  case 37: acceptor->OnAction37(m_args.p.a); break;
  case 38: acceptor->OnAction38(); break;
  case 39: acceptor->OnAction39(m_args.u.a); break;
  case 40: acceptor->OnAction40(); break;
  case 41: acceptor->OnAction41(); break;
  case 42: acceptor->OnAction42(); break;
  case 43: acceptor->OnAction43(); break;
  case 44: acceptor->OnAction44(); break;
  case 45: acceptor->OnAction45(); break;
  case 46: acceptor->OnAction46(); break;
  case 47: acceptor->OnAction47(m_args.u.a); break;
  case 48: acceptor->OnAction48(m_args.p.a); break;
  case 49: acceptor->OnAction49(m_args.p.a); break;
  case 50: acceptor->OnAction50(m_args.p.a); break;
  case 51: acceptor->OnAction51(); break;
  case 52: acceptor->OnAction52(); break;
  case 53: acceptor->OnAction53(m_args.p.a); break;
  case 54: acceptor->OnAction54(); break;
  case 55: acceptor->OnAction55(); break;
  case 56: acceptor->OnAction56(); break;
  case 57: acceptor->OnAction57(); break;
  case 58: acceptor->OnAction58(); break;
  case 59: acceptor->OnAction59(); break;
  case 60: acceptor->OnAction60(m_args.p.a); break;
  case 61: acceptor->OnAction61(); break;
  case 62: acceptor->OnAction62(); break;
  case 63: acceptor->OnAction63(); break;
  case 64: acceptor->OnAction64(m_args.p.a); break;
  case 65: acceptor->OnAction65(); break;
  case 66: acceptor->OnAction66(m_args.u.a); break;
  case 67: acceptor->OnAction67(); break;
  case 68: acceptor->OnAction68(); break;
  case 69: acceptor->OnAction69(); break;
  case 70: acceptor->OnAction70(m_args.u.a); break;
  case 71: acceptor->OnAction71(); break;
  case 72: acceptor->OnAction72(); break;
  case 73: acceptor->OnAction73(); break;
  case 74: acceptor->OnAction74(m_args.p.a); break;
  case 75: acceptor->OnAction75(); break;
  case 76: acceptor->OnAction76(m_args.p.a); break;
  case 77: acceptor->OnAction77(); break;
  case 78: acceptor->OnAction78(); break;
  case 79: acceptor->OnAction79(); break;
  case 80: acceptor->OnAction80(m_args.u.a); break;
  case 81: acceptor->OnAction81(); break;
  case 82: acceptor->OnAction82(); break;
  case 83: acceptor->OnAction83(m_args.p.a); break;
  case 84: acceptor->OnAction84(); break;
  case 85: acceptor->OnAction85(); break;
  case 86: acceptor->OnAction86(m_args.u.a, m_args.u.b); break;
  case 87: acceptor->OnAction87(); break;
  case 88: acceptor->OnAction88(); break;
  case 89: acceptor->OnAction89(); break;
  case 90: acceptor->OnAction90(); break;
  case 91: acceptor->OnAction91(); break;
  case 92: acceptor->OnAction92(); break;
  case 93: acceptor->OnAction93(); break;
  case 94: acceptor->OnAction94(); break;
  case 95: acceptor->OnAction95(); break;
  case 96: acceptor->OnAction96(m_args.p.a); break;
  case 97: acceptor->OnAction97(); break;
  case 98: acceptor->OnAction98(); break;
  case 99: acceptor->OnAction99(); break;
  case 100: acceptor->OnAction100(m_args.f); break;
  case 101: acceptor->OnAction101(m_args.p.a); break;
  case 102: acceptor->OnAction102(m_args.pi.a, m_args.pi.b); break;
  case 103: acceptor->OnAction103(); break;
  case 104: acceptor->OnAction104(); break;
  case 105: acceptor->OnAction105(); break;
  case 106: acceptor->OnAction106(); break;
  case 107: acceptor->OnAction107(); break;
  case 108: acceptor->OnAction108(); break;
  case 109: acceptor->OnAction109(); break;
  case 110: acceptor->OnAction110(); break;
  case 111: acceptor->OnAction111(m_args.u.a); break;
  case 112: acceptor->OnAction112(m_args.u.a); break;
  case 113: acceptor->OnAction113(m_args.u.a); break;
  case 114: acceptor->OnAction114(m_args.u.a); break;
  case 115: acceptor->OnAction115(); break;
  case 116: acceptor->OnAction116(); break;
  case 117: acceptor->OnAction117(); break;
  case 118: acceptor->OnAction118(); break;
  case 119: acceptor->OnAction119(); break;
  case 120: acceptor->OnAction120(m_args.p.a); break;
  case 121: acceptor->OnAction121(m_args.u.a); break;
  case 122: acceptor->OnAction122(m_args.u.a); break;
  case 123: acceptor->OnAction123(); break;
  case 124: acceptor->OnAction124(); break;
  case 125: acceptor->OnAction125(); break;
  case 126: acceptor->OnAction126(m_args.u.a); break;
  case 127: acceptor->OnAction127(); break;
  case 128: acceptor->OnAction128(); break;
  case 129: acceptor->OnAction129(); break;
  case 130: acceptor->OnAction130(); break;
  case 131: acceptor->OnAction131(); break;
  case 132: acceptor->OnAction132(); break;
  case 133: acceptor->OnAction133(); break;
  case 134: acceptor->OnAction134(m_args.p.a); break;
  case 135: acceptor->OnAction135(); break;
  case 136: acceptor->OnAction136(m_args.p.a); break;
  case 137: acceptor->OnAction137(m_args.p.a, m_args.p.b); break;
  case 138: acceptor->OnAction138(); break;
  case 139: acceptor->OnAction139(m_args.p.a); break;
  case 140: acceptor->OnAction140(); break;
  case 141: acceptor->OnAction141(m_args.p.a, m_args.p.b); break;
  case 142: acceptor->OnAction142(m_args.p.a, m_args.p.b); break;
  case 143: acceptor->OnAction143(m_args.p.a, m_args.p.b); break;
  case 144: acceptor->OnAction144(m_args.p.a, m_args.p.b); break;
  }
}
}
}
}   // namespace f4m_141a2c7c0
