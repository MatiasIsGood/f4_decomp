// src/f4staging/f4blk_141a50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141a58000
namespace f4m_141a58000 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58000(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x68, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58000

// @f4 0x141a58070
namespace f4m_141a58070 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
        virtual void Slot040();
        virtual void Slot041();
        virtual void Slot042();
        virtual void Slot043();
        virtual void Slot044();
        virtual void Slot045();
        virtual void Slot046();
        virtual void Slot047();
        virtual void Slot048();
        virtual void Slot049();
        virtual void Slot050();
        virtual void Slot051();
        virtual void Slot052();
        virtual void Slot053();
        virtual void Slot054();
        virtual void Slot055();
        virtual void Slot056();
        virtual void Slot057();
        virtual void Slot058();
        virtual void Slot059();
        virtual void Slot060();
        virtual void Slot061();
        virtual void Slot062();
        virtual void Slot063();
        virtual void Slot064();
        virtual void Slot065();
        virtual void Slot066();
        virtual void Slot067();
        virtual void Slot068();
        virtual void Slot069();
        virtual void Slot070();
        virtual void Slot071();
        virtual void Slot072();
        virtual void Slot073();
        virtual void Slot074();
        virtual void Slot075();
        virtual void Slot076();
            virtual void onField(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFIELD = 0x4c
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onField(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58070
        void Preprocessor::onField(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFIELD, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onField(arg1);
            }
        }
    }
}
}   // namespace f4m_141a58070

// @f4 0x141a58100
namespace f4m_141a58100 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58100(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x4b, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58100

// @f4 0x141a58170
namespace f4m_141a58170 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58170(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x14, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58170

// @f4 0x141a581e0
namespace f4m_141a581e0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a581e0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x16, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a581e0

// @f4 0x141a58250
namespace f4m_141a58250 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58250(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x15, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58250

// @f4 0x141a582c0
namespace f4m_141a582c0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a582c0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x13, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a582c0

// @f4 0x141a58330
namespace f4m_141a58330 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58330(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x22, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58330

// @f4 0x141a583a0
namespace f4m_141a583a0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
            virtual void onForListIterSourceEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORLISTITERSOURCEEND = 0x27
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForListIterSourceEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a583a0
        void Preprocessor::onForListIterSourceEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFORLISTITERSOURCEEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForListIterSourceEnd(arg1);
            }
        }
    }
}
}   // namespace f4m_141a583a0

// @f4 0x141a58420
namespace f4m_141a58420 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58420(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x26, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58420

// @f4 0x141a58490
namespace f4m_141a58490 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
            virtual void onForListIterator(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORLISTITERATOR = 0x25
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForListIterator(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58490
        void Preprocessor::onForListIterator(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFORLISTITERATOR, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForListIterator(arg1);
            }
        }
    }
}
}   // namespace f4m_141a58490

// @f4 0x141a58520
namespace f4m_141a58520 {
namespace hkbInternal { namespace hks {

class InternString;
struct CompilerToken
{
    uint32_t a;
    uint32_t a2;
    uint64_t b;
    CompilerToken() : a(0x400024) {}
};

class CompilerStateInterface
{
public:
    virtual void v0();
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
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void onForListIteratorTyped(InternString* arg1, InternString* arg2);
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_NONE };

    struct Action
    {
        void initStringString(ActionType type, CompilerStateInterface* stateInterface, InternString* arg1, InternString* arg2);

        ActionType m_type;
        uint32_t m_currentLine;
        uint32_t m_lastLine;
        CompilerToken m_token;
        char m_pad[0x30 - 0x20];
    };

protected:
    int onIncomingAction(Action action);
public:
    virtual void onForListIteratorTyped(InternString* arg1, InternString* arg2);

    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

} }

// src: PC_PDB_2019 0x141a58520
void hkbInternal::hks::Preprocessor::onForListIteratorTyped(InternString* arg1, InternString* arg2)
{
    Action t;
    t.initStringString((ActionType)0x8e, m_stateInterface, arg1, arg2);
    if (onIncomingAction(t))
        m_nextAcceptor->onForListIteratorTyped(arg1, arg2);
}
}   // namespace f4m_141a58520

// @f4 0x141a585c0
namespace f4m_141a585c0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a585c0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x24, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a585c0

// @f4 0x141a58630
namespace f4m_141a58630 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58630(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x23, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58630

// @f4 0x141a586a0
namespace f4m_141a586a0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a586a0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x21, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a586a0

// @f4 0x141a58710
namespace f4m_141a58710 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58710(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x20, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58710

// @f4 0x141a58780
namespace f4m_141a58780 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58780(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x18, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58780

// @f4 0x141a587f0
namespace f4m_141a587f0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a587f0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x1b, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a587f0

// @f4 0x141a58860
namespace f4m_141a58860 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58860(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x1a, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58860

// @f4 0x141a588d0
namespace f4m_141a588d0 {
namespace hkbInternal {
namespace hks {

class InternString;

class CompilerParseAcceptor {
public:
    virtual void pre00() = 0;
    virtual void pre01() = 0;
    virtual void pre02() = 0;
    virtual void pre03() = 0;
    virtual void pre04() = 0;
    virtual void pre05() = 0;
    virtual void pre06() = 0;
    virtual void pre07() = 0;
    virtual void pre08() = 0;
    virtual void pre09() = 0;
    virtual void pre10() = 0;
    virtual void pre11() = 0;
    virtual void pre12() = 0;
    virtual void pre13() = 0;
    virtual void pre14() = 0;
    virtual void pre15() = 0;
    virtual void pre16() = 0;
    virtual void pre17() = 0;
    virtual void pre18() = 0;
    virtual void pre19() = 0;
    virtual void pre20() = 0;
    virtual void pre21() = 0;
    virtual void pre22() = 0;
    virtual void pre23() = 0;
    virtual void pre24() = 0;
    virtual void pre25() = 0;
    virtual void onForNumericIterator(InternString* arg1) = 0;
};

class Preprocessor : public CompilerParseAcceptor {
public:
    struct CompilerToken {
        int m_id;
        union {
            float m_number;
            void* m_string;
            unsigned __int64 m_literalInt;
        } u;
    };

    struct ActionArgs {
        union {
            struct { int arg1; } ArgBool;
            struct { unsigned int arg1; } ArgUint;
            struct { void* arg1; } ArgString;
            struct { void* arg1; void* arg2; } ArgStringString;
            struct { unsigned __int64 arg1; int arg2; } ArgUint64Tid;
        };
    };

    struct Action {
        int m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        ActionArgs m_args;
    };
    struct __declspec(align(16)) AlignedAction {
        __m128 m_vec[3];
    };

    void* m_state;
    void* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;

    virtual void onForNumericIterator(InternString* arg1);
};

extern "C" {
void FUN_141a2c4b0(void* action, int kind, void* state, void* name);
int FUN_141a2d770(void* self, void* action);
}

void Preprocessor::onForNumericIterator(InternString* arg1) // src: PC_PDB_2019 0x141a588d0
{
    Action t;
    AlignedAction e;
    t.m_token.m_id = 0x400024;
    FUN_141a2c4b0(&t, 0x19, m_stateInterface, arg1);
    // Copy the dispatch action into the callback's action object.
    const __m128 __unaligned* src = (const __m128 __unaligned*)&t;
    e.m_vec[0] = src[0];
    e.m_vec[1] = src[1];
    e.m_vec[2] = src[2];
    if (FUN_141a2d770(this, &e) != 0)
        m_nextAcceptor->onForNumericIterator(arg1);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a588d0

// @f4 0x141a58960
namespace f4m_141a58960 {
struct LocalData_141a58960
{
    uint64_t unk00;                                                    
    uint64_t unk08;                                                    
    uint32_t flags;                                                    
    uint32_t unk14;                                                    
    uint64_t unk18;                                                    
    uint64_t unk20;                                                    
    uint64_t unk28;                                                    
};

struct TargetObject_141a58960;

struct TargetVTable_141a58960
{
    void* unk000[0x87];                                                
    uint32_t (*unk438)(TargetObject_141a58960* self, void* arg2, void* arg3); 
};

struct TargetObject_141a58960
{
    TargetVTable_141a58960* vtable;                                    
};

struct Context_141a58960
{
    uint64_t unk00;                                                    
    uint64_t unk08;                                                    
    void* source;                                                      
    TargetObject_141a58960* target;                                    
};

void FUN_141a2c520(LocalData_141a58960* data, uint32_t code, void* source, void* arg2, void* arg3);
uint32_t FUN_141a2d770(Context_141a58960* context, LocalData_141a58960 data);

uint32_t FUN_141a58960(Context_141a58960* context, void* arg2, void* arg3)
{
    LocalData_141a58960 data;
    data.flags = 0x400024;
    FUN_141a2c520(&data, 0x8d, context->source, arg2, arg3);

    uint32_t status = FUN_141a2d770(context, data);
    if (status != 0)
    {
        TargetObject_141a58960* target = context->target;
        status = target->vtable->unk438(target, arg2, arg3);
    }
    return status;
}
}   // namespace f4m_141a58960

// @f4 0x141a58a00
namespace f4m_141a58a00 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58a00(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x1d, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58a00

// @f4 0x141a58a70
namespace f4m_141a58a70 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58a70(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x1c, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58a70

// @f4 0x141a58ae0
namespace f4m_141a58ae0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
            virtual void onForNumericStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORNUMERICSTART = 0x17
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForNumericStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58ae0
        void Preprocessor::onForNumericStart(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFORNUMERICSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForNumericStart(arg1);
            }
        }
    }
}
}   // namespace f4m_141a58ae0

// @f4 0x141a58b60
namespace f4m_141a58b60 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58b60(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x1f, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58b60

// @f4 0x141a58bd0
namespace f4m_141a58bd0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58bd0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x1e, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58bd0

// @f4 0x141a58c40
namespace f4m_141a58c40 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58c40(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x12, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58c40

// @f4 0x141a58cb0
namespace f4m_141a58cb0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58cb0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x37, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58cb0

// @f4 0x141a58d20
namespace f4m_141a58d20 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58d20(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x34, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58d20

// @f4 0x141a58d90
namespace f4m_141a58d90 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58d90(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x33, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58d90

// @f4 0x141a58e00
namespace f4m_141a58e00 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58e00(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x51, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58e00

// @f4 0x141a58e70
namespace f4m_141a58e70 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
        virtual void Slot040();
        virtual void Slot041();
        virtual void Slot042();
        virtual void Slot043();
        virtual void Slot044();
        virtual void Slot045();
        virtual void Slot046();
        virtual void Slot047();
        virtual void Slot048();
        virtual void Slot049();
        virtual void Slot050();
        virtual void Slot051();
        virtual void Slot052();
        virtual void Slot053();
        virtual void Slot054();
        virtual void Slot055();
        virtual void Slot056();
        virtual void Slot057();
        virtual void Slot058();
        virtual void Slot059();
        virtual void Slot060();
        virtual void Slot061();
        virtual void Slot062();
        virtual void Slot063();
        virtual void Slot064();
        virtual void Slot065();
        virtual void Slot066();
        virtual void Slot067();
        virtual void Slot068();
        virtual void Slot069();
        virtual void Slot070();
        virtual void Slot071();
        virtual void Slot072();
        virtual void Slot073();
        virtual void Slot074();
        virtual void Slot075();
        virtual void Slot076();
        virtual void Slot077();
        virtual void Slot078();
        virtual void Slot079();
        virtual void Slot080();
            virtual void onFunctionArgumentsEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONARGUMENTSEND = 0x50
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionArgumentsEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58e70
        void Preprocessor::onFunctionArgumentsEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFUNCTIONARGUMENTSEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionArgumentsEnd(arg1);
            }
        }
    }
}
}   // namespace f4m_141a58e70

// @f4 0x141a58ef0
namespace f4m_141a58ef0 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58ef0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x55, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58ef0

// @f4 0x141a58f60
namespace f4m_141a58f60 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct Obj {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a58f60(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x54, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a58f60

// @f4 0x141a58fd0
namespace f4m_141a58fd0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
        virtual void Slot010();
        virtual void Slot011();
        virtual void Slot012();
        virtual void Slot013();
        virtual void Slot014();
        virtual void Slot015();
        virtual void Slot016();
        virtual void Slot017();
        virtual void Slot018();
        virtual void Slot019();
        virtual void Slot020();
        virtual void Slot021();
        virtual void Slot022();
        virtual void Slot023();
        virtual void Slot024();
        virtual void Slot025();
        virtual void Slot026();
        virtual void Slot027();
        virtual void Slot028();
        virtual void Slot029();
        virtual void Slot030();
        virtual void Slot031();
        virtual void Slot032();
        virtual void Slot033();
        virtual void Slot034();
        virtual void Slot035();
        virtual void Slot036();
        virtual void Slot037();
        virtual void Slot038();
        virtual void Slot039();
        virtual void Slot040();
        virtual void Slot041();
        virtual void Slot042();
        virtual void Slot043();
        virtual void Slot044();
        virtual void Slot045();
        virtual void Slot046();
        virtual void Slot047();
        virtual void Slot048();
        virtual void Slot049();
        virtual void Slot050();
        virtual void Slot051();
        virtual void Slot052();
        virtual void Slot053();
        virtual void Slot054();
        virtual void Slot055();
        virtual void Slot056();
        virtual void Slot057();
        virtual void Slot058();
        virtual void Slot059();
        virtual void Slot060();
        virtual void Slot061();
        virtual void Slot062();
        virtual void Slot063();
        virtual void Slot064();
        virtual void Slot065();
        virtual void Slot066();
        virtual void Slot067();
        virtual void Slot068();
        virtual void Slot069();
        virtual void Slot070();
        virtual void Slot071();
        virtual void Slot072();
        virtual void Slot073();
        virtual void Slot074();
        virtual void Slot075();
        virtual void Slot076();
        virtual void Slot077();
        virtual void Slot078();
        virtual void Slot079();
        virtual void Slot080();
        virtual void Slot081();
        virtual void Slot082();
        virtual void Slot083();
            virtual void onFunctionArgumentsLiteral(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONARGUMENTSLITERAL = 0x53
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionArgumentsLiteral(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58fd0
        void Preprocessor::onFunctionArgumentsLiteral(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONARGUMENTSLITERAL, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionArgumentsLiteral(arg1);
            }
        }
    }
}
}   // namespace f4m_141a58fd0
