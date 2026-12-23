// src/f4staging/f4blk_141a50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a57000
namespace f4m_141a57000 {
namespace hkbInternal { namespace hks {
class CompilerStateInterface;
class CompilerParseAcceptor
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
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
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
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
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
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
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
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
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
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
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void onAssignmentBodyEnd(unsigned int arg1);
};
class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_TYPE_ASSIGNMENT_BODY_END = 0x7e };
    struct Action
    {
        Action() { unk10 = 0x400024; }
        void initUint(ActionType aeType, CompilerStateInterface* apState, unsigned int auiValue) throw();
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned int unk10;
        unsigned int unk14;
        unsigned long long unk18;
        unsigned long long unk20;
        unsigned long long unk28;
    };
    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
    virtual void onAssignmentBodyEnd(unsigned int arg1);
protected:
    int onIncomingAction(Action aAction) throw();
};
// src: PC_PDB_2019 0x141a57000
void Preprocessor::onAssignmentBodyEnd(unsigned int arg1)
{
    Action t;
    t.initUint(ACTION_TYPE_ASSIGNMENT_BODY_END, m_stateInterface, arg1);
    if (onIncomingAction(t))
        m_nextAcceptor->onAssignmentBodyEnd(arg1);
}
}}
}   // namespace f4m_141a57000

// @f4 0x141a57080
#pragma push_macro("VPAD1")
#pragma push_macro("VPAD25")
#pragma push_macro("VPAD5")
namespace f4m_141a57080 {
struct Token30 {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

#define VPAD1(n) virtual void v_pad_##n() {}
#define VPAD5(n) VPAD1(n##0); VPAD1(n##1); VPAD1(n##2); VPAD1(n##3); VPAD1(n##4)
#define VPAD25(n) VPAD5(n##0); VPAD5(n##1); VPAD5(n##2); VPAD5(n##3); VPAD5(n##4)

struct Obj {
    VPAD25(0);
    VPAD25(1);
    VPAD25(2);
    VPAD25(3);
    VPAD25(4);
    VPAD1(125);
    virtual void OnCallback(); // 0x3f0 = 126 * 8
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

// src: PC_PDB_2019 0x141a57080
void target_141a57080(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x7d, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57080
#pragma pop_macro("VPAD1")
#pragma pop_macro("VPAD25")
#pragma pop_macro("VPAD5")

// @f4 0x141a570f0
namespace f4m_141a570f0 {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
        virtual void Slot122();
            virtual void onAssignmentEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONASSIGNMENTEND = 0x7a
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

            virtual void onAssignmentEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a570f0
        void Preprocessor::onAssignmentEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONASSIGNMENTEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onAssignmentEnd(arg1);
            }
        }
    }
}
}   // namespace f4m_141a570f0

// @f4 0x141a57170
namespace f4m_141a57170 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57170(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x7c, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57170

// @f4 0x141a571e0
namespace f4m_141a571e0 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a571e0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x7b, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a571e0

// @f4 0x141a57250
namespace f4m_141a57250 {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
            virtual void onAssignmentStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONASSIGNMENTSTART = 0x79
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

            virtual void onAssignmentStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57250
        void Preprocessor::onAssignmentStart(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONASSIGNMENTSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onAssignmentStart(arg1);
            }
        }
    }
}
}   // namespace f4m_141a57250

// @f4 0x141a572d0
namespace f4m_141a572d0 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a572d0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x47, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a572d0

// @f4 0x141a57340
namespace f4m_141a57340 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57340(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x85, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57340

// @f4 0x141a573b0
namespace f4m_141a573b0 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a573b0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x84, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a573b0

// @f4 0x141a57420
namespace f4m_141a57420 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57420(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x5a, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57420

// @f4 0x141a57490
namespace f4m_141a57490 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57490(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x5d, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57490

// @f4 0x141a57500
namespace f4m_141a57500 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57500(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x5c, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57500

// @f4 0x141a57570
namespace f4m_141a57570 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57570(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x5b, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57570

// @f4 0x141a575e0
namespace f4m_141a575e0 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a575e0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x59, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a575e0

// @f4 0x141a57650
namespace f4m_141a57650 {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
        virtual void Slot122();
        virtual void Slot123();
        virtual void Slot124();
        virtual void Slot125();
        virtual void Slot126();
        virtual void Slot127();
        virtual void Slot128();
        virtual void Slot129();
        virtual void Slot130();
        virtual void Slot131();
        virtual void Slot132();
        virtual void Slot133();
        virtual void Slot134();
        virtual void Slot135();
        virtual void Slot136();
        virtual void Slot137();
        virtual void Slot138();
            virtual void onDefstruct(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONDEFSTRUCT = 0x86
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

            virtual void onDefstruct(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57650
        void Preprocessor::onDefstruct(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONDEFSTRUCT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onDefstruct(arg1);
            }
        }
    }
}
}   // namespace f4m_141a57650

// @f4 0x141a576e0
namespace f4m_141a576e0 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a576e0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x87, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a576e0

// @f4 0x141a57750
namespace f4m_141a57750 {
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
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void onDefstructDefSlot(InternString* arg1, InternString* arg2);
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
    virtual void onDefstructDefSlot(InternString* arg1, InternString* arg2);

    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

} }

// src: PC_PDB_2019 0x141a57750
void hkbInternal::hks::Preprocessor::onDefstructDefSlot(InternString* arg1, InternString* arg2)
{
    Action t;
    t.initStringString((ActionType)0x89, m_stateInterface, arg1, arg2);
    if (onIncomingAction(t))
        m_nextAcceptor->onDefstructDefSlot(arg1, arg2);
}
}   // namespace f4m_141a57750

// @f4 0x141a577f0
namespace f4m_141a577f0 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
    virtual void v_pad_140() {}
    virtual void v_pad_141() {}
    virtual void v_pad_142() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a577f0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x8a, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a577f0

// @f4 0x141a57860
namespace f4m_141a57860 {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
        virtual void Slot102();
        virtual void Slot103();
        virtual void Slot104();
        virtual void Slot105();
        virtual void Slot106();
        virtual void Slot107();
        virtual void Slot108();
        virtual void Slot109();
        virtual void Slot110();
        virtual void Slot111();
        virtual void Slot112();
        virtual void Slot113();
        virtual void Slot114();
        virtual void Slot115();
        virtual void Slot116();
        virtual void Slot117();
        virtual void Slot118();
        virtual void Slot119();
        virtual void Slot120();
        virtual void Slot121();
        virtual void Slot122();
        virtual void Slot123();
        virtual void Slot124();
        virtual void Slot125();
        virtual void Slot126();
        virtual void Slot127();
        virtual void Slot128();
        virtual void Slot129();
        virtual void Slot130();
        virtual void Slot131();
        virtual void Slot132();
        virtual void Slot133();
        virtual void Slot134();
        virtual void Slot135();
        virtual void Slot136();
        virtual void Slot137();
        virtual void Slot138();
        virtual void Slot139();
        virtual void Slot140();
            virtual void onDefstructMetaslot(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONDEFSTRUCTMETASLOT = 0x88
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

            virtual void onDefstructMetaslot(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57860
        void Preprocessor::onDefstructMetaslot(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONDEFSTRUCTMETASLOT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onDefstructMetaslot(arg1);
            }
        }
    }
}
}   // namespace f4m_141a57860

// @f4 0x141a578f0
namespace f4m_141a578f0 {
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
            virtual void onElseEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSEEND = 0xa
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a578f0
        void Preprocessor::onElseEnd()
        {
            Action t;
            t.init(ACTION_ONELSEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseEnd();
            }
        }
    }
}
}   // namespace f4m_141a578f0

// @f4 0x141a57960
namespace f4m_141a57960 {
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
            virtual void onElseStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSESTART = 0x9
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57960
        void Preprocessor::onElseStart()
        {
            Action t;
            t.init(ACTION_ONELSESTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseStart();
            }
        }
    }
}
}   // namespace f4m_141a57960

// @f4 0x141a579d0
namespace f4m_141a579d0 {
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
            virtual void onElseifStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSEIFSTART = 0x8
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseifStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a579d0
        void Preprocessor::onElseifStart()
        {
            Action t;
            t.init(ACTION_ONELSEIFSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseifStart();
            }
        }
    }
}
}   // namespace f4m_141a579d0

// @f4 0x141a57a40
namespace f4m_141a57a40 {
namespace hkbInternal {
namespace hks {

class lua_State;
class CompilerStateInterface;
class InternString;

class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();
    virtual void onParseStart();
    virtual void onParseEnd();
    virtual void onEnterBlock(int arg1);
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        E_onParseStart = 0,
        E_onParseEnd = 1,
        E_onEnterBlock = 2,
    };

    struct Action
    {
        void initBool(ActionType type, CompilerStateInterface* state, int value);

        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        int m_arg1;
        int m_tokenId;
        unsigned __int64 m_tokenValue;
        unsigned int m_arg2;
        unsigned int m_pad;
        unsigned int m_arg3;
        unsigned int m_pad2;
    };

    virtual void onEnterBlock(int arg1);

protected:
    int onIncomingAction(Action action);

private:
    lua_State* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

}
}

int FUN_141a2d770(hkbInternal::hks::Preprocessor* obj, hkbInternal::hks::Preprocessor::Action action);

// src: PC_PDB_2019 0x141a57a40
void hkbInternal::hks::Preprocessor::onEnterBlock(int arg1)
{
    Action t;
    t.m_tokenId = 0x400024;
    t.initBool(E_onEnterBlock, m_stateInterface, arg1);
    if (FUN_141a2d770(this, t))
        m_nextAcceptor->onEnterBlock(arg1);
}
}   // namespace f4m_141a57a40

// @f4 0x141a57ac0
namespace f4m_141a57ac0 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57ac0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x6a, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57ac0

// @f4 0x141a57b30
namespace f4m_141a57b30 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57b30(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x63, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57b30

// @f4 0x141a57ba0
namespace f4m_141a57ba0 {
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
    virtual void v_pad_105() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57ba0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x69, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57ba0

// @f4 0x141a57c10
namespace f4m_141a57c10 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57c10(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x75, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57c10

// @f4 0x141a57c80
namespace f4m_141a57c80 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57c80(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x74, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57c80

// @f4 0x141a57cf0
namespace f4m_141a57cf0 {
// src: PC_PDB_2019 0x141a57cf0 (symbol map: hkbInternal::hks::Preprocessor::onExpressionIntLiteral(unsigned __int64, int);
//      Action::initUint64Tid, Preprocessor::onIncomingAction(Action) taking the action by value)

namespace hkbInternal {
namespace hks {

class CompilerStateInterface;

class CompilerParseAcceptor
{
public:
    virtual void Slot000() = 0;
    virtual void Slot001() = 0;
    virtual void Slot002() = 0;
    virtual void Slot003() = 0;
    virtual void Slot004() = 0;
    virtual void Slot005() = 0;
    virtual void Slot006() = 0;
    virtual void Slot007() = 0;
    virtual void Slot008() = 0;
    virtual void Slot009() = 0;
    virtual void Slot010() = 0;
    virtual void Slot011() = 0;
    virtual void Slot012() = 0;
    virtual void Slot013() = 0;
    virtual void Slot014() = 0;
    virtual void Slot015() = 0;
    virtual void Slot016() = 0;
    virtual void Slot017() = 0;
    virtual void Slot018() = 0;
    virtual void Slot019() = 0;
    virtual void Slot020() = 0;
    virtual void Slot021() = 0;
    virtual void Slot022() = 0;
    virtual void Slot023() = 0;
    virtual void Slot024() = 0;
    virtual void Slot025() = 0;
    virtual void Slot026() = 0;
    virtual void Slot027() = 0;
    virtual void Slot028() = 0;
    virtual void Slot029() = 0;
    virtual void Slot030() = 0;
    virtual void Slot031() = 0;
    virtual void Slot032() = 0;
    virtual void Slot033() = 0;
    virtual void Slot034() = 0;
    virtual void Slot035() = 0;
    virtual void Slot036() = 0;
    virtual void Slot037() = 0;
    virtual void Slot038() = 0;
    virtual void Slot039() = 0;
    virtual void Slot040() = 0;
    virtual void Slot041() = 0;
    virtual void Slot042() = 0;
    virtual void Slot043() = 0;
    virtual void Slot044() = 0;
    virtual void Slot045() = 0;
    virtual void Slot046() = 0;
    virtual void Slot047() = 0;
    virtual void Slot048() = 0;
    virtual void Slot049() = 0;
    virtual void Slot050() = 0;
    virtual void Slot051() = 0;
    virtual void Slot052() = 0;
    virtual void Slot053() = 0;
    virtual void Slot054() = 0;
    virtual void Slot055() = 0;
    virtual void Slot056() = 0;
    virtual void Slot057() = 0;
    virtual void Slot058() = 0;
    virtual void Slot059() = 0;
    virtual void Slot060() = 0;
    virtual void Slot061() = 0;
    virtual void Slot062() = 0;
    virtual void Slot063() = 0;
    virtual void Slot064() = 0;
    virtual void Slot065() = 0;
    virtual void Slot066() = 0;
    virtual void Slot067() = 0;
    virtual void Slot068() = 0;
    virtual void Slot069() = 0;
    virtual void Slot070() = 0;
    virtual void Slot071() = 0;
    virtual void Slot072() = 0;
    virtual void Slot073() = 0;
    virtual void Slot074() = 0;
    virtual void Slot075() = 0;
    virtual void Slot076() = 0;
    virtual void Slot077() = 0;
    virtual void Slot078() = 0;
    virtual void Slot079() = 0;
    virtual void Slot080() = 0;
    virtual void Slot081() = 0;
    virtual void Slot082() = 0;
    virtual void Slot083() = 0;
    virtual void Slot084() = 0;
    virtual void Slot085() = 0;
    virtual void Slot086() = 0;
    virtual void Slot087() = 0;
    virtual void Slot088() = 0;
    virtual void Slot089() = 0;
    virtual void Slot090() = 0;
    virtual void Slot091() = 0;
    virtual void Slot092() = 0;
    virtual void Slot093() = 0;
    virtual void Slot094() = 0;
    virtual void Slot095() = 0;
    virtual void Slot096() = 0;
    virtual void Slot097() = 0;
    virtual void Slot098() = 0;
    virtual void Slot099() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void onExpressionIntLiteral(uint64_t value, int tid) = 0;
};

// src: PC_PDB_2019 0x141a57cf0
class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        ACTION_EXPRESSION_INT_LITERAL = 0x66
    };

    struct Location141a57cf0
    {
        Location141a57cf0() : m_packed(0x400024) {}

        uint32_t m_packed;
        uint32_t unk04;
        uint64_t unk08;
    };

    struct Action
    {
        void initUint64Tid(ActionType type, CompilerStateInterface* state, uint64_t value, int tid);

        ActionType m_type;          // 00
        int m_line;                 // 04
        int m_column;               // 08
        Location141a57cf0 m_where;  // 10
        uint64_t m_uint64;          // 20
        int m_tid;                  // 28
    };

    virtual void onExpressionIntLiteral(uint64_t value, int tid);

protected:
    int onIncomingAction(Action action);

    void* unk08;
    CompilerStateInterface* m_state;   // 10
    CompilerParseAcceptor* m_acceptor; // 18
};

void Preprocessor::onExpressionIntLiteral(uint64_t value, int tid)
{
    Action action;
    action.initUint64Tid(ACTION_EXPRESSION_INT_LITERAL, m_state, value, tid);
    if (onIncomingAction(action)) {
        m_acceptor->onExpressionIntLiteral(value, tid);
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a57cf0

// @f4 0x141a57d90
namespace f4m_141a57d90 {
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
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57d90(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x6b, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57d90

// @f4 0x141a57e00
namespace f4m_141a57e00 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57e00(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x67, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57e00

// @f4 0x141a57e70
namespace f4m_141a57e70 {
struct CompilerStateInterface_141a57e70;

struct CompilerParseAcceptor_141a57e70 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328(float value) = 0;
};

struct Action_141a57e70 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x0c];
    uint8_t unk20[0x10];
};

struct Preprocessor_141a57e70 {
    uint8_t unk00[0x10];
    CompilerStateInterface_141a57e70* stateInterface;
    CompilerParseAcceptor_141a57e70* nextAcceptor;
};

void FUN_141a2c670(Action_141a57e70* action, int actionType, CompilerStateInterface_141a57e70* stateInterface, float value);
int FUN_141a2d770(Preprocessor_141a57e70* self, Action_141a57e70 action);

void FUN_141a57e70(Preprocessor_141a57e70* self, float value)
{
    Action_141a57e70 action;
    action.unk10 = 0x400024;
    FUN_141a2c670(&action, 100, self->stateInterface, value);
    if (FUN_141a2d770(self, action))
        self->nextAcceptor->unk328(value);
}
}   // namespace f4m_141a57e70

// @f4 0x141a57f00
namespace f4m_141a57f00 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a57f00(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x62, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a57f00

// @f4 0x141a57f70
namespace f4m_141a57f70 {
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
        virtual void Slot084();
        virtual void Slot085();
        virtual void Slot086();
        virtual void Slot087();
        virtual void Slot088();
        virtual void Slot089();
        virtual void Slot090();
        virtual void Slot091();
        virtual void Slot092();
        virtual void Slot093();
        virtual void Slot094();
        virtual void Slot095();
        virtual void Slot096();
        virtual void Slot097();
        virtual void Slot098();
        virtual void Slot099();
        virtual void Slot100();
        virtual void Slot101();
            virtual void onExpressionString(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONEXPRESSIONSTRING = 0x65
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

            virtual void onExpressionString(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57f70
        void Preprocessor::onExpressionString(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONEXPRESSIONSTRING, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onExpressionString(arg1);
            }
        }
    }
}
}   // namespace f4m_141a57f70
