// src/f4staging/f4blk_141a50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a5b040
namespace f4m_141a5b040 {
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
            virtual void onUnaryOperatorEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONUNARYOPERATOREND = 0x70
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUnOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onUnaryOperatorEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b040
        void Preprocessor::onUnaryOperatorEnd(unsigned int arg1)
        {
            Action t;
            t.initUnOpr(ACTION_ONUNARYOPERATOREND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onUnaryOperatorEnd(arg1);
            }
        }
    }
}
}   // namespace f4m_141a5b040

// @f4 0x141a5b0c0
namespace f4m_141a5b0c0 {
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
            virtual void onUnaryOperatorStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONUNARYOPERATORSTART = 0x6f
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUnOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onUnaryOperatorStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b0c0
        void Preprocessor::onUnaryOperatorStart(unsigned int arg1)
        {
            Action t;
            t.initUnOpr(ACTION_ONUNARYOPERATORSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onUnaryOperatorStart(arg1);
            }
        }
    }
}
}   // namespace f4m_141a5b0c0

// @f4 0x141a5b180
namespace f4m_141a5b180 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a5b180(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x11, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a5b180

// @f4 0x141a5b1f0
namespace f4m_141a5b1f0 {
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
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    Obj* obj18;
};

extern "C" void FUN_141a2c370(Token30* tok, uint32_t code, void* p);
extern "C" int32_t FUN_141a2d770(Prep* self, Token30 tok);

void target_141a5b1f0(Prep* self) {
    Token30 tok;
    tok.val10 = 0x400024;
    FUN_141a2c370(&tok, 0x10, self->p10);
    if (FUN_141a2d770(self, tok)) {
        self->obj18->OnCallback();
    }
}
}   // namespace f4m_141a5b1f0

// @f4 0x141a5b260
namespace f4m_141a5b260 {
namespace hkbInternal
{
	namespace hks
	{
		class CompilerStateInterface;

		class CodeGenerator
		{
		public:
			virtual void Unk00();
			virtual void Unk01();
			virtual void Unk02();
			virtual void Unk03();
			virtual void Unk04();
			virtual void Unk05();
			virtual void Unk06();
			virtual void Unk07();
			virtual void Unk08();
			virtual void Unk09();
			virtual void Unk0A();
			virtual void Unk0B();
			virtual void Unk0C();
			virtual void Unk0D();
			virtual void Unk0E();
			virtual void Unk0F();
			virtual void onWhileConditionEnd();  // 80
		};

		class Preprocessor
		{
		public:
			enum ActionType { ACTION_WHILE_CONDITION_END = 15 };

			struct Action
			{
				Action() : m_location(0x400024) {}
				void init(ActionType type, CompilerStateInterface* state);

				uint64_t m_type;      // 00
				uint64_t m_state;     // 08
				uint32_t m_location;  // 10
				uint32_t unk14;       // 14
				uint64_t unk18;       // 18
				uint64_t unk20;       // 20
				uint64_t unk28;       // 28
			};

			virtual void onWhileConditionEnd();

		protected:
			int onIncomingAction(Action t);

		public:
			uint64_t unk08;                   // 08
			CompilerStateInterface* m_state;  // 10
			CodeGenerator* m_next;            // 18
		};
	}
}

using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a5b260
void Preprocessor::onWhileConditionEnd()
{
	Action t;
	t.init(ACTION_WHILE_CONDITION_END, m_state);
	if (onIncomingAction(t))
		m_next->onWhileConditionEnd();
}
}   // namespace f4m_141a5b260

// @f4 0x141a5b2d0
namespace f4m_141a5b2d0 {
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
            virtual void onWhileConditionStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILECONDITIONSTART = 0xe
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

            virtual void onWhileConditionStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b2d0
        void Preprocessor::onWhileConditionStart()
        {
            Action t;
            t.init(ACTION_ONWHILECONDITIONSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileConditionStart();
            }
        }
    }
}
}   // namespace f4m_141a5b2d0

// @f4 0x141a5b340
namespace f4m_141a5b340 {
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
            virtual void onWhileEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILEEND = 0xd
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

            virtual void onWhileEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b340
        void Preprocessor::onWhileEnd()
        {
            Action t;
            t.init(ACTION_ONWHILEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileEnd();
            }
        }
    }
}
}   // namespace f4m_141a5b340

// @f4 0x141a5b3b0
namespace f4m_141a5b3b0 {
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
            virtual void onWhileStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILESTART = 0xc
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

            virtual void onWhileStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b3b0
        void Preprocessor::onWhileStart()
        {
            Action t;
            t.init(ACTION_ONWHILESTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileStart();
            }
        }
    }
}
}   // namespace f4m_141a5b3b0

// @f4 0x141a5b430
namespace f4m_141a5b430 {
// FUN_141a5b430: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_141a5b430(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141a5b430

// @f4 0x141a5b440
namespace f4m_141a5b440 {
namespace hkbInternal
{
	namespace hks
	{
		class GettableProfiler
		{
		public:
			virtual ~GettableProfiler();
			virtual unsigned __int64 opcodeFrequency() const;

			unsigned char pad08[0x10 - 8];
			unsigned __int64* m_opcodeCounts[14];
		};
	}
}

// src: PC_PDB_2019 0x141a5b440
static inline unsigned __int64 SumCounts(const unsigned __int64* apCounts)
{
	unsigned __int64 sum = 0;
	for (int i = 0; i < 14; ++i)
	{
		sum += apCounts[i];
	}
	return sum;
}

unsigned __int64 hkbInternal::hks::GettableProfiler::opcodeFrequency() const
{
	unsigned __int64 total = 0;
	for (int i = 0; i < 14; ++i)
	{
		if (m_opcodeCounts[i])
		{
			total += SumCounts(m_opcodeCounts[i]);
		}
	}
	return total;
}
}   // namespace f4m_141a5b440

// @f4 0x141a5b4a0
namespace f4m_141a5b4a0 {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes { AllocTypes_Dummy = 0 };
void* getMemoryNoHeader(lua_State* L, size_t size, AllocTypes type);

// src: reasoned
class InternString {
public:
    uint64_t pad0;
    unsigned __int64 m_lengthbits;
};

// src: PC_PDB_2019 0x141a5b4a0
class StringPinner {
public:
    struct Node {
        InternString* m_strings[32];
        Node* m_prev;
    };
    lua_State* m_state;
    StringPinner* m_prev;
    InternString** m_nextStringsPlace;
    Node m_firstNode;
    Node* m_currentNode;
    void pin(InternString* str);
};

void StringPinner::pin(InternString* str) {
    unsigned char pinned = (unsigned char)(str->m_lengthbits >> 62) & 1;
    if (!pinned) {
        *m_nextStringsPlace = str;
        str->m_lengthbits |= 0x4000000000000000ULL;
        if (m_nextStringsPlace == &m_currentNode->m_strings[31]) {
            Node* n = (Node*)getMemoryNoHeader(m_state, 0x108, (AllocTypes)0x1f);
            n->m_prev = m_currentNode;
            m_currentNode = n;
            m_nextStringsPlace = n->m_strings;
        } else {
            m_nextStringsPlace = m_nextStringsPlace + 1;
        }
    }
}
} }
}   // namespace f4m_141a5b4a0

// @f4 0x141a5b520
namespace f4m_141a5b520 {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
};

void FUN_141a4db60(Object*);

void* FUN_141a5b520(Object* apArg1)
{
    void* value = apArg1->m130;
    FUN_141a4db60(apArg1);
    return value;
}
}   // namespace f4m_141a5b520

// @f4 0x141a5b540
namespace f4m_141a5b540 {
struct Object;

struct Object
{
    uint8_t pad0[0x470];
    void* m470; // +0x470
};

void FUN_141a4dcc0(Object*);

void* FUN_141a5b540(Object* apArg1)
{
    void* value = apArg1->m470;
    FUN_141a4dcc0(apArg1);
    return value;
}
}   // namespace f4m_141a5b540

// @f4 0x141a5b560
namespace f4m_141a5b560 {
extern void FUN_141a4df90(void);

uint64_t FUN_141a5b560(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x3b0);
  FUN_141a4df90();
  return value1;
}
}   // namespace f4m_141a5b560

// @f4 0x141a5b580
namespace f4m_141a5b580 {
struct Object;

struct Object
{
    uint8_t pad0[0x590];
    void* m590; // +0x590
};

void FUN_141a4e0f0(Object*);

void* FUN_141a5b580(Object* apArg1)
{
    void* value = apArg1->m590;
    FUN_141a4e0f0(apArg1);
    return value;
}
}   // namespace f4m_141a5b580

// @f4 0x141a5b5a0
namespace f4m_141a5b5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x7870];
    void* m7870; // +0x7870
};

void FUN_141a4e260(Object*);

void* FUN_141a5b5a0(Object* apArg1)
{
    void* value = apArg1->m7870;
    FUN_141a4e260(apArg1);
    return value;
}
}   // namespace f4m_141a5b5a0

// @f4 0x141a5b5c0
namespace f4m_141a5b5c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

void FUN_141a4e3d0(Object*);

void* FUN_141a5b5c0(Object* apArg1)
{
    void* value = apArg1->m90;
    FUN_141a4e3d0(apArg1);
    return value;
}
}   // namespace f4m_141a5b5c0

// @f4 0x141a5b5e0
namespace f4m_141a5b5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

void FUN_141a4e510(Object*);

void* FUN_141a5b5e0(Object* apArg1)
{
    void* value = apArg1->m90;
    FUN_141a4e510(apArg1);
    return value;
}
}   // namespace f4m_141a5b5e0

// @f4 0x141a5b670
namespace f4m_141a5b670 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<const hksInstruction>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b670
void hkbInternal::hks::Visitor::post(Method::Array<const hksInstruction>& obj)
{
}
}   // namespace f4m_141a5b670

// @f4 0x141a5b680
namespace f4m_141a5b680 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(ResumeData_Entry& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b680
void hkbInternal::hks::Visitor::post(ResumeData_Entry& obj)
{
}
}   // namespace f4m_141a5b680

// @f4 0x141a5b690
namespace f4m_141a5b690 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<Method*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b690
void hkbInternal::hks::Visitor::post(Method::Array<Method*>& obj)
{
}
}   // namespace f4m_141a5b690

// @f4 0x141a5b6a0
namespace f4m_141a5b6a0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<unsigned int>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6a0
void hkbInternal::hks::Visitor::post(Method::Array<unsigned int>& obj)
{
}
}   // namespace f4m_141a5b6a0

// @f4 0x141a5b6b0
namespace f4m_141a5b6b0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<HksObject>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6b0
void hkbInternal::hks::Visitor::post(Method::Array<HksObject>& obj)
{
}
}   // namespace f4m_141a5b6b0

// @f4 0x141a5b6c0
namespace f4m_141a5b6c0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<InternString*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6c0
void hkbInternal::hks::Visitor::post(Method::Array<InternString*>& obj)
{
}
}   // namespace f4m_141a5b6c0

// @f4 0x141a5b6d0
namespace f4m_141a5b6d0 {
struct Obj_141a5b6d0
{
    void FUN_141a5b6d0();
};

void Obj_141a5b6d0::FUN_141a5b6d0()
{
}
}   // namespace f4m_141a5b6d0

// @f4 0x141a5b6e0
namespace f4m_141a5b6e0 {
struct Obj_141a5b6e0
{
    void FUN_141a5b6e0();
};

void Obj_141a5b6e0::FUN_141a5b6e0()
{
}
}   // namespace f4m_141a5b6e0

// @f4 0x141a5b6f0
namespace f4m_141a5b6f0 {
struct Obj_141a5b6f0
{
    void FUN_141a5b6f0();
};

void Obj_141a5b6f0::FUN_141a5b6f0()
{
}
}   // namespace f4m_141a5b6f0

// @f4 0x141a5b700
namespace f4m_141a5b700 {
// Base visitor for the script stack machine; post() is the callback invoked
// after a stack frame is visited. It has no work to do in this implementation.
// src: PC_PDB_2019 0x141a5b700
namespace hkbInternal {
namespace hks {

struct ApiStack;

class Visitor {
public:
    virtual void post(ApiStack& stack);
};

void Visitor::post(ApiStack& stack) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5b700

// @f4 0x141a5b710
namespace f4m_141a5b710 {
struct Obj_141a5b710
{
    void FUN_141a5b710();
};

void Obj_141a5b710::FUN_141a5b710()
{
}
}   // namespace f4m_141a5b710

// @f4 0x141a5b720
namespace f4m_141a5b720 {
struct Obj_141a5b720
{
    void FUN_141a5b720();
};

void Obj_141a5b720::FUN_141a5b720()
{
}
}   // namespace f4m_141a5b720

// @f4 0x141a5b730
namespace f4m_141a5b730 {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct ProtoList {
    StructProto** m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

class Visitor {
protected:
    struct Node;
    virtual void post(ProtoList& a_protoList);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5b730
void hkbInternal::hks::Visitor::post(hkbInternal::hks::ProtoList& a_protoList) {
}
}   // namespace f4m_141a5b730

// @f4 0x141a5b740
namespace f4m_141a5b740 {
struct Obj_141a5b740
{
    void FUN_141a5b740();
};

void Obj_141a5b740::FUN_141a5b740()
{
}
}   // namespace f4m_141a5b740

// @f4 0x141a5b750
namespace f4m_141a5b750 {
struct Obj_141a5b750
{
    void FUN_141a5b750();
};

void Obj_141a5b750::FUN_141a5b750()
{
}
}   // namespace f4m_141a5b750

// @f4 0x141a5b760
namespace f4m_141a5b760 {
struct Obj_141a5b760
{
    void FUN_141a5b760();
};

void Obj_141a5b760::FUN_141a5b760()
{
}
}   // namespace f4m_141a5b760

// @f4 0x141a5b770
namespace f4m_141a5b770 {
struct Obj_141a5b770
{
    void FUN_141a5b770();
};

void Obj_141a5b770::FUN_141a5b770()
{
}
}   // namespace f4m_141a5b770

// @f4 0x141a5b780
namespace f4m_141a5b780 {
struct Obj_141a5b780
{
    void FUN_141a5b780();
};

void Obj_141a5b780::FUN_141a5b780()
{
}
}   // namespace f4m_141a5b780

// @f4 0x141a5b790
namespace f4m_141a5b790 {
struct Obj_141a5b790
{
    void FUN_141a5b790();
};

void Obj_141a5b790::FUN_141a5b790()
{
}
}   // namespace f4m_141a5b790

// @f4 0x141a5b7a0
namespace f4m_141a5b7a0 {
struct Obj_141a5b7a0
{
    void FUN_141a5b7a0();
};

void Obj_141a5b7a0::FUN_141a5b7a0()
{
}
}   // namespace f4m_141a5b7a0

// @f4 0x141a5b7b0
namespace f4m_141a5b7b0 {
struct Obj_141a5b7b0
{
    void FUN_141a5b7b0();
};

void Obj_141a5b7b0::FUN_141a5b7b0()
{
}
}   // namespace f4m_141a5b7b0

// @f4 0x141a5b7c0
namespace f4m_141a5b7c0 {
struct Obj_141a5b7c0
{
    void FUN_141a5b7c0();
};

void Obj_141a5b7c0::FUN_141a5b7c0()
{
}
}   // namespace f4m_141a5b7c0

// @f4 0x141a5b7d0
namespace f4m_141a5b7d0 {
struct Obj_141a5b7d0
{
    void FUN_141a5b7d0();
};

void Obj_141a5b7d0::FUN_141a5b7d0()
{
}
}   // namespace f4m_141a5b7d0

// @f4 0x141a5b7e0
namespace f4m_141a5b7e0 {
struct Obj_141a5b7e0
{
    void FUN_141a5b7e0();
};

void Obj_141a5b7e0::FUN_141a5b7e0()
{
}
}   // namespace f4m_141a5b7e0

// @f4 0x141a5b7f0
namespace f4m_141a5b7f0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    // src: PC_PDB_2019 (hkbInternal::hks::Method::DebugInfo)
    struct DebugInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::DebugInfo* obj);
};

}
}

// The base visitor ignores debug info nodes.
// src: PC_PDB_2019 0x141a5b7f0
void hkbInternal::hks::Visitor::post(Method::DebugInfo* obj)
{
}
}   // namespace f4m_141a5b7f0

// @f4 0x141a5b800
namespace f4m_141a5b800 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::StringTable), a class
class StringTable {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(StringTable& obj);
};

}
}

// The base visitor ignores string tables.
// src: PC_PDB_2019 0x141a5b800
void hkbInternal::hks::Visitor::post(StringTable& obj)
{
}
}   // namespace f4m_141a5b800

// @f4 0x141a5b810
namespace f4m_141a5b810 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HksClosure* obj);
};

}
}

// The base visitor ignores closures.
// src: PC_PDB_2019 0x141a5b810
void hkbInternal::hks::Visitor::post(HksClosure* obj)
{
}
}   // namespace f4m_141a5b810

// @f4 0x141a5b820
namespace f4m_141a5b820 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HashTable), a struct
struct HashTable {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HashTable* obj);
};

}
}

// The base visitor ignores hash tables.
// src: PC_PDB_2019 0x141a5b820
void hkbInternal::hks::Visitor::post(HashTable* obj)
{
}
}   // namespace f4m_141a5b820

// @f4 0x141a5b830
namespace f4m_141a5b830 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method* obj);
};

}
}

// The base visitor ignores methods.
// src: PC_PDB_2019 0x141a5b830
void hkbInternal::hks::Visitor::post(Method* obj)
{
}
}   // namespace f4m_141a5b830

// @f4 0x141a5b840
namespace f4m_141a5b840 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksGlobal), a struct
struct HksGlobal {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HksGlobal* obj);
};

}
}

// The base visitor ignores global objects.
// src: PC_PDB_2019 0x141a5b840
void hkbInternal::hks::Visitor::post(HksGlobal* obj)
{
}
}   // namespace f4m_141a5b840

// @f4 0x141a5b850
namespace f4m_141a5b850 {
struct Obj_141a5b850
{
    void FUN_141a5b850();
};

void Obj_141a5b850::FUN_141a5b850()
{
}
}   // namespace f4m_141a5b850

// @f4 0x141a5b860
namespace f4m_141a5b860 {
namespace hkbInternal
{
namespace hks
{
struct UserData;

class Visitor
{
protected:
    virtual void post(UserData*);
};
}
}

// src: PC_PDB_2019 0x141a5b860
void hkbInternal::hks::Visitor::post(hkbInternal::hks::UserData*)
{
}
}   // namespace f4m_141a5b860

// @f4 0x141a5b870
namespace f4m_141a5b870 {
struct Obj_141a5b870
{
    void FUN_141a5b870();
};

void Obj_141a5b870::FUN_141a5b870()
{
}
}   // namespace f4m_141a5b870

// @f4 0x141a5b880
namespace f4m_141a5b880 {
struct Obj_141a5b880
{
    void FUN_141a5b880();
};

void Obj_141a5b880::FUN_141a5b880()
{
}
}   // namespace f4m_141a5b880

// @f4 0x141a5b890
namespace f4m_141a5b890 {
struct Obj_141a5b890
{
    void FUN_141a5b890();
};

void Obj_141a5b890::FUN_141a5b890()
{
}
}   // namespace f4m_141a5b890

// @f4 0x141a5b8a0
namespace f4m_141a5b8a0 {
namespace hkbInternal {
namespace hks {

class InternString;

class Visitor {
protected:
    virtual void post(InternString* string);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5b8a0
void hkbInternal::hks::Visitor::post(hkbInternal::hks::InternString*) {}
}   // namespace f4m_141a5b8a0

// @f4 0x141a5b8b0
namespace f4m_141a5b8b0 {
struct Obj_141a5b8b0
{
    void FUN_141a5b8b0();
};

void Obj_141a5b8b0::FUN_141a5b8b0()
{
}
}   // namespace f4m_141a5b8b0

// @f4 0x141a5b8c0
namespace f4m_141a5b8c0 {
struct Obj_141a5b8c0
{
    void FUN_141a5b8c0();
};

void Obj_141a5b8c0::FUN_141a5b8c0()
{
}
}   // namespace f4m_141a5b8c0

// @f4 0x141a5b8d0
namespace f4m_141a5b8d0 {
struct Obj_141a5b8d0
{
    void FUN_141a5b8d0();
};

void Obj_141a5b8d0::FUN_141a5b8d0()
{
}
}   // namespace f4m_141a5b8d0

// @f4 0x141a5b8e0
namespace f4m_141a5b8e0 {
struct Object;

struct Object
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
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void FUN_141a5b8e0(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace f4m_141a5b8e0

// @f4 0x141a5b8f0
namespace f4m_141a5b8f0 {
struct Object;

struct Object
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
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void FUN_141a5b8f0(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace f4m_141a5b8f0

// @f4 0x141a5b900
namespace f4m_141a5b900 {
class hkBaseObject { public: virtual void zz_vfun(); };

// src: PC_PDB_2019 0x141a5b900
void hkBaseObject::zz_vfun() {}
}   // namespace f4m_141a5b900

// @f4 0x141a5b910
namespace f4m_141a5b910 {
struct Object;

struct Object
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
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void FUN_141a5b910(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace f4m_141a5b910

// @f4 0x141a5b920
namespace f4m_141a5b920 {
struct Object;

struct Object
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
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void FUN_141a5b920(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace f4m_141a5b920

// @f4 0x141a5b930
namespace f4m_141a5b930 {
struct Object;

struct Object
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
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void FUN_141a5b930(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace f4m_141a5b930

// @f4 0x141a5b940
namespace f4m_141a5b940 {
struct Object;

struct Object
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
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void FUN_141a5b940(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace f4m_141a5b940

// @f4 0x141a5b950
namespace f4m_141a5b950 {
typedef void (*Callback0V)(void);

void FUN_141a5b950(int64_t *argument1,int64_t argument2)
{
  if ((argument2 == 0) || ((*(uint64_t *)(argument2 + 8) & 0x8000000000000000) != 0)) {
    return;
  }
                     ((Callback0V)(*(uint64_t *)(*argument1 + 0x4f0)))();
  return;
}
}   // namespace f4m_141a5b950

// @f4 0x141a5b980
namespace f4m_141a5b980 {
// src: PC_PDB_2019 0x141a5b980
namespace hkbInternal {
namespace LuaPlus {
class LuaObject;
}
namespace hks {
class ChunkVisitor {
public:
    virtual void pre(LuaPlus::LuaObject* p);
};
}
}

void hkbInternal::hks::ChunkVisitor::pre(hkbInternal::LuaPlus::LuaObject* p)
{
    (void)p;
}
}   // namespace f4m_141a5b980

// @f4 0x141a5b990
namespace f4m_141a5b990 {
struct Object;

struct Object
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
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void FUN_141a5b990(Object* apArg1)
{
    apArg1->vf158();
}
}   // namespace f4m_141a5b990

// @f4 0x141a5b9a0
namespace f4m_141a5b9a0 {
struct Counter
{
    uint8_t unknown000[0xb8];
    uint64_t unknown0b8;
    uint8_t unknown0c0[0xb0];
    uint64_t unknown170;
};

void FUN_141a5b9a0(Counter* counter, const uint32_t& value)
{
    uint64_t amount = (uint64_t)value << 2;
    if (amount != 0)
    {
        counter->unknown0b8 += amount;
        counter->unknown170++;
    }
}
}   // namespace f4m_141a5b9a0

// @f4 0x141a5b9c0
namespace f4m_141a5b9c0 {
struct Counter
{
    uint8_t unknown000[0xa0];
    uint64_t unknown0a0;
    uint8_t unknown0a8[0xb0];
    uint64_t unknown158;
};

void FUN_141a5b9c0(Counter* object, const uint32_t& count)
{
    uint64_t amount = (uint64_t)count << 2;
    if (amount != 0)
    {
        object->unknown0a0 += amount;
        ++object->unknown158;
    }
}
}   // namespace f4m_141a5b9c0

// @f4 0x141a5b9e0
namespace f4m_141a5b9e0 {
struct Container
{
    uint8_t unknown000[0xc8];
    uint64_t unknown0c8;
    uint8_t unknown0d0[0xb0];
    uint64_t unknown180;
};

void FUN_141a5b9e0(Container* container, const uint32_t& count)
{
    uint64_t bytes = uint64_t(count) << 3;
    if (bytes != 0)
    {
        container->unknown0c8 += bytes;
        ++container->unknown180;
    }
}
}   // namespace f4m_141a5b9e0

// @f4 0x141a5ba00
namespace f4m_141a5ba00 {
struct Unknown
{
    uint8_t unknown000[0xa8];
    uint64_t unknown0a8;
    uint8_t unknown0b0[0xb0];
    uint64_t unknown160;
};

void FUN_141a5ba00(Unknown* object, const uint32_t& count)
{
    uint64_t bytes = (uint64_t)count << 3;
    if (bytes != 0)
    {
        object->unknown0a8 += bytes;
        object->unknown160++;
    }
}
}   // namespace f4m_141a5ba00

// @f4 0x141a5ba20
namespace f4m_141a5ba20 {
struct Counter
{
    uint8_t unknown000[0xc0];
    uint64_t unknown0c0;
    uint8_t unknown0c8[0xb0];
    uint64_t unknown178;
};

void FUN_141a5ba20(Counter* object, const uint32_t& count)
{
    uint64_t amount = (uint64_t)count << 4;
    if (amount != 0)
    {
        object->unknown0c0 += amount;
        ++object->unknown178;
    }
}
}   // namespace f4m_141a5ba20

// @f4 0x141a5ba40
namespace f4m_141a5ba40 {
struct Object
{
    uint8_t unknown000[0xb0];
    uint64_t unknown0b0;
    uint8_t unknown0b8[0xb0];
    uint64_t unknown168;
};

void FUN_141a5ba40(Object* object, const uint32_t& count)
{
    uint64_t bytes = (uint64_t)count << 4;
    if (bytes != 0)
    {
        object->unknown0b0 += bytes;
        ++object->unknown168;
    }
}
}   // namespace f4m_141a5ba40

// @f4 0x141a5ba60
namespace f4m_141a5ba60 {
namespace hkbInternal {

struct HksObject { char data[16]; };

namespace hks {

struct ApiStack
{
    HksObject* top;         // 0x00
    HksObject* base;        // 0x08
    HksObject* alloc_top;   // 0x10
    HksObject* bottom;      // 0x18
};

class Visitor
{
public:
    virtual ~Visitor();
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
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void pre(ApiStack& obj);
    char pad08[0x10];
};

class MemoryAllocationsByType : public Visitor
{
public:
    virtual void pre(ApiStack& obj);
    unsigned long long m_bytes[23];     // 0x18
    unsigned long long m_count[23];     // 0xd0
};
// src: PC_PDB_2019 0x141a5ba60
void MemoryAllocationsByType::pre(ApiStack& obj)
{
    unsigned int size = !obj.bottom ? 0 : (unsigned int)((obj.alloc_top - obj.bottom) + 5) * (unsigned int)sizeof(HksObject);
    size_t bytes = size;
    if (bytes)
    {
        m_bytes[2] += bytes;
        m_count[2]++;
    }
}
}}
}   // namespace f4m_141a5ba60

// @f4 0x141a5baa0
namespace f4m_141a5baa0 {
namespace hkbInternal { namespace hks { namespace GarbageCollector {

struct GreyStack
{
    int m_first;
    int m_field4;
    int m_field8;
    int m_fieldC;
    unsigned __int64 m_field10;
};

struct MemoryAllocationsByType
{
    void pre(GreyStack& stack);
};

void MemoryAllocationsByType::pre(GreyStack& stack)
{
    unsigned __int64 delta = stack.m_field10 << 4;
    if (delta == 0)
        return;
    *(__int64*)((char*)this + 0x40) += delta;
    ++*(unsigned __int64*)((char*)this + 0xf8);
}

} } }
}   // namespace f4m_141a5baa0

// @f4 0x141a5bac0
namespace f4m_141a5bac0 {
// src: PC_PDB_2019 0x141a5bac0
void FUN_141a5bac0(void* self, void* other) {
    unsigned long long count = (unsigned long long)*(unsigned int*)((char*)other + 0xc) << 5;
    if (count) {
        *(long long*)((char*)self + 0x48) += count;
        ++*(long long*)((char*)self + 0x100);
    }
}
}   // namespace f4m_141a5bac0

// @f4 0x141a5bae0
namespace f4m_141a5bae0 {
// src: PC_PDB_2019 0x141a5bae0
void FUN_141a5bae0(void* self, void* other) {
    unsigned long long count = (unsigned long long)(unsigned int)*(int*)((char*)other + 0xc) << 4;
    if (count) {
        *(long long*)((char*)self + 0x50) += count;
        ++*(long long*)((char*)self + 0x108);
    }
}
}   // namespace f4m_141a5bae0

// @f4 0x141a5bb00
namespace f4m_141a5bb00 {
void FUN_141a5bb00(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  if (*argument2 != 0) {
    value1 = ((argument2[1] - *argument2) / 0x18) * 0x18;
    if (value1 != 0) {
      *(int64_t *)(argument1 + 0x20) = *(int64_t *)(argument1 + 0x20) + value1;
      *(int64_t *)(argument1 + 0xd8) = *(int64_t *)(argument1 + 0xd8) + 1;
    }
  }
  return;
}
}   // namespace f4m_141a5bb00

// @f4 0x141a5bb50
namespace f4m_141a5bb50 {
void FUN_141a5bb50(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x98) * 8;
  if (value1 != 0) {
    *(int64_t *)(argument1 + 0x40) = *(int64_t *)(argument1 + 0x40) + value1;
    *(int64_t *)(argument1 + 0xf8) = *(int64_t *)(argument1 + 0xf8) + 1;
  }
  return;
}
}   // namespace f4m_141a5bb50

// @f4 0x141a5bb70
namespace f4m_141a5bb70 {
struct Counter_141a5bb70
{
    uint8_t pad00[0x30];
    uint64_t total;      
    uint8_t pad38[0xe8 - 0x38];
    uint64_t count;      
};

struct Source_141a5bb70
{
    uint8_t pad00[0xc];
    uint32_t value;      
};

void FUN_141a5bb70(Counter_141a5bb70* counter, Source_141a5bb70* source)
{
    uint64_t amount = (uint64_t)(source->value + 1) << 3;
    if (amount != 0)
    {
        counter->total += amount;
        ++counter->count;
    }
}
}   // namespace f4m_141a5bb70

// @f4 0x141a5bb90
namespace f4m_141a5bb90 {
unsigned __int64 FUN_141a1c240(unsigned int part);

struct HashTable
{
    unsigned __int64 m_allocated;
    int m_f8;
    int m_fc;
    int m_f10;
    int m_f14;
    int m_f18;
    unsigned int m_part;
    int m_f20;
    int m_f24;
    int m_f28;
    int m_f2c;
    unsigned int m_buckets;
};

namespace hkbInternal {
namespace hks {

struct MemoryAllocationsByType
{
    virtual void pre(HashTable* table);
};

}

}

// src: PC_PDB_2019 0x141a5bb90
void hkbInternal::hks::MemoryAllocationsByType::pre(HashTable* table)
{
    if (table)
    {
        unsigned __int64 bytes = table->m_allocated >> 10;
        if (bytes)
        {
            *(unsigned __int64*)((char*)this + 0x60) += bytes;
            ++*(unsigned __int64*)((char*)this + 0x118);
        }
    }
    unsigned __int64 tableBytes = (unsigned __int64)table->m_buckets << 4;
    if (tableBytes)
    {
        *(unsigned __int64*)((char*)this + 0x70) += tableBytes;
        ++*(unsigned __int64*)((char*)this + 0x128);
    }
    unsigned int part = table->m_part + 1;
    unsigned __int64 partBytes = FUN_141a1c240(part);
    if (partBytes)
    {
        *(unsigned __int64*)((char*)this + 0x68) += partBytes;
        ++*(unsigned __int64*)((char*)this + 0x120);
    }
}
}   // namespace f4m_141a5bb90

// @f4 0x141a5bbf0
namespace f4m_141a5bbf0 {
void FUN_141a5bbf0(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x88) = *(int64_t *)(argument1 + 0x88) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x140) = *(int64_t *)(argument1 + 0x140) + 1;
  }
  return;
}
}   // namespace f4m_141a5bbf0

// @f4 0x141a5bc20
namespace f4m_141a5bc20 {
struct Obj_141a5bc20
{
    void FUN_141a5bc20();
};

void Obj_141a5bc20::FUN_141a5bc20()
{
}
}   // namespace f4m_141a5bc20

// @f4 0x141a5bc30
namespace f4m_141a5bc30 {
void FUN_141a5bc30(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x98) = *(int64_t *)(argument1 + 0x98) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x150) = *(int64_t *)(argument1 + 0x150) + 1;
  }
  return;
}
}   // namespace f4m_141a5bc30

// @f4 0x141a5bc60
namespace f4m_141a5bc60 {
// src: PC_PDB_2019 0x141a5bc60
void FUN_141a5bc60(void* self, void* other) {
    unsigned long long count = *(unsigned long long*)other >> 0xa;
    if (count) {
        *(long long*)((char*)self + 0x58) += count;
        ++*(long long*)((char*)self + 0x110);
    }
}
}   // namespace f4m_141a5bc60

// @f4 0x141a5bc80
namespace f4m_141a5bc80 {
void FUN_141a5bc80(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x80) = *(int64_t *)(argument1 + 0x80) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x138) = *(int64_t *)(argument1 + 0x138) + 1;
  }
  return;
}
}   // namespace f4m_141a5bc80

// @f4 0x141a5bcb0
namespace f4m_141a5bcb0 {
void FUN_141a5bcb0(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x18) = *(int64_t *)(argument1 + 0x18) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0xd0) = *(int64_t *)(argument1 + 0xd0) + 1;
  }
  return;
}
}   // namespace f4m_141a5bcb0

// @f4 0x141a5bcd0
namespace f4m_141a5bcd0 {
struct Counter_141a5bcd0
{
    char pad00[0x38];
    uint64_t total;      
    char pad40[0xf0 - 0x40];
    uint64_t count;      
};

struct Object_141a5bcd0
{
    uint64_t unk00;
    uint64_t value;      
};

void FUN_141a5bcd0(Counter_141a5bcd0* counter, Object_141a5bcd0* entry)
{
    uint64_t value = entry->value;
    if (value & 0x8000000000000000ULL)
        return;

    value &= 0x3FFFFFFFFFFFFFFFULL;
    value += 0x1b;
    if (value == 0)
        return;

    counter->total += value;
    ++counter->count;
}
}   // namespace f4m_141a5bcd0

// @f4 0x141a5bd10
namespace f4m_141a5bd10 {
struct Obj_141a5bd10
{
    void FUN_141a5bd10();
};

void Obj_141a5bd10::FUN_141a5bd10()
{
}
}   // namespace f4m_141a5bd10

// @f4 0x141a5bd20
namespace f4m_141a5bd20 {
void FUN_141a5bd20(int64_t argument1,uint64_t *argument2)
{
  int64_t value1;

  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x78) = *(int64_t *)(argument1 + 0x78) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x130) = *(int64_t *)(argument1 + 0x130) + 1;
  }
  value1 = (uint64_t)*(uint8_t *)((int64_t)argument2[3] + *(int64_t *)argument2[3] * 0x18 + 0x19) * 8 +
          0x18;
  if (value1 != 0) {
    *(int64_t *)(argument1 + 0x78) = *(int64_t *)(argument1 + 0x78) + value1;
    *(int64_t *)(argument1 + 0x130) = *(int64_t *)(argument1 + 0x130) + 1;
  }
  return;
}
}   // namespace f4m_141a5bd20

// @f4 0x141a5bd70
namespace f4m_141a5bd70 {
void FUN_141a5bd70(int64_t argument1,uint64_t *argument2)
{
  if ((argument2 != (uint64_t *)0x0) && ((*argument2 >> 10) != 0)){
    *(int64_t *)(argument1 + 0x90) = *(int64_t *)(argument1 + 0x90) + (*argument2 >> 10);
    *(int64_t *)(argument1 + 0x148) = *(int64_t *)(argument1 + 0x148) + 1;
  }
  return;
}
}   // namespace f4m_141a5bd70

// @f4 0x141a5bda0
namespace f4m_141a5bda0 {
struct Obj_141a5bda0
{
    void FUN_141a5bda0();
};

void Obj_141a5bda0::FUN_141a5bda0()
{
}
}   // namespace f4m_141a5bda0

// @f4 0x141a5bdb0
namespace f4m_141a5bdb0 {
struct Obj_141a5bdb0
{
    void FUN_141a5bdb0();
};

void Obj_141a5bdb0::FUN_141a5bdb0()
{
}
}   // namespace f4m_141a5bdb0

// @f4 0x141a5bdc0
namespace f4m_141a5bdc0 {
struct Obj_141a5bdc0
{
    void FUN_141a5bdc0();
};

void Obj_141a5bdc0::FUN_141a5bdc0()
{
}
}   // namespace f4m_141a5bdc0

// @f4 0x141a5bdd0
namespace f4m_141a5bdd0 {
class hkVisitorTag141a5bdd0
{
public:
    virtual void FUN_141a5bdd0();
};

// src: PC_PDB_2019 0x141a5bdd0
void hkVisitorTag141a5bdd0::FUN_141a5bdd0()
{
}
}   // namespace f4m_141a5bdd0

// @f4 0x141a5bde0
namespace f4m_141a5bde0 {
struct Obj_141a5bde0
{
    void FUN_141a5bde0();
};

void Obj_141a5bde0::FUN_141a5bde0()
{
}
}   // namespace f4m_141a5bde0

// @f4 0x141a5bdf0
namespace f4m_141a5bdf0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::Array<InternString*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bdf0
void hkbInternal::hks::Visitor::pre(Method::Array<InternString*>& obj)
{
}
}   // namespace f4m_141a5bdf0

// @f4 0x141a5be00
namespace f4m_141a5be00 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CallStack)
class CallStack {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::CallStack::ActivationRecord)
    struct ActivationRecord {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(CallStack::ActivationRecord& obj);
};

}
}

// The base visitor ignores activation records.
// src: PC_PDB_2019 0x141a5be00
void hkbInternal::hks::Visitor::pre(CallStack::ActivationRecord& obj)
{
}
}   // namespace f4m_141a5be00

// @f4 0x141a5be10
namespace f4m_141a5be10 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };

    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::Array<Method::LocalInfo>& obj);
};

}
}

// The base visitor ignores local-info arrays.
// src: PC_PDB_2019 0x141a5be10
void hkbInternal::hks::Visitor::pre(Method::Array<Method::LocalInfo>& obj)
{
}
}   // namespace f4m_141a5be10

// @f4 0x141a5be20
namespace f4m_141a5be20 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector::GreyStack)
    struct GreyStack {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(GarbageCollector::GreyStack& obj);
};

}
}

// The base visitor ignores grey stacks.
// src: PC_PDB_2019 0x141a5be20
void hkbInternal::hks::Visitor::pre(GarbageCollector::GreyStack& obj)
{
}
}   // namespace f4m_141a5be20

// @f4 0x141a5be30
namespace f4m_141a5be30 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ApiStack)
struct ApiStack {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ApiStack& obj);
};

}
}

// The base visitor ignores the API stack.
// src: PC_PDB_2019 0x141a5be30
void hkbInternal::hks::Visitor::pre(ApiStack& obj)
{
}
}   // namespace f4m_141a5be30

// @f4 0x141a5be40
namespace f4m_141a5be40 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::LocalInfo& obj);
};

}
}

// The base visitor ignores local info.
// src: PC_PDB_2019 0x141a5be40
void hkbInternal::hks::Visitor::pre(Method::LocalInfo& obj)
{
}
}   // namespace f4m_141a5be40

// @f4 0x141a5be50
namespace f4m_141a5be50 {
// src: PC_PDB_2019 0x141a5be50
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned char v[8];
};

namespace hks {

class Visitor {
protected:
    virtual void pre(HksObject& obj);
};

void Visitor::pre(HksObject&) {
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a5be50

// @f4 0x141a5be60
namespace f4m_141a5be60 {
namespace hkbInternal {
namespace hks {

struct ProtoList;

class Visitor {
protected:
    virtual void pre(ProtoList&);
};

// src: PC_PDB_2019 0x141a5be60
void Visitor::pre(ProtoList&) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5be60

// @f4 0x141a5be70
namespace f4m_141a5be70 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    // src: PC_PDB_2019 (hkbInternal::hks::HksClosure::MethodCache)
    struct MethodCache {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HksClosure::MethodCache& obj);
};

}
}

// The base visitor ignores closure method caches.
// src: PC_PDB_2019 0x141a5be70
void hkbInternal::hks::Visitor::pre(HksClosure::MethodCache& obj)
{
}
}   // namespace f4m_141a5be70

// @f4 0x141a5be80
namespace f4m_141a5be80 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Closure), a struct
struct ResumeData_Closure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_Closure& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5be80
void hkbInternal::hks::Visitor::pre(ResumeData_Closure& obj)
{
}
}   // namespace f4m_141a5be80

// @f4 0x141a5be90
namespace f4m_141a5be90 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_CClosure), a struct
struct ResumeData_CClosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_CClosure& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5be90
void hkbInternal::hks::Visitor::pre(ResumeData_CClosure& obj)
{
}
}   // namespace f4m_141a5be90

// @f4 0x141a5bea0
namespace f4m_141a5bea0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Table), a struct
struct ResumeData_Table {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_Table& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5bea0
void hkbInternal::hks::Visitor::pre(ResumeData_Table& obj)
{
}
}   // namespace f4m_141a5bea0

// @f4 0x141a5beb0
namespace f4m_141a5beb0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_State), a struct
struct ResumeData_State {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_State& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5beb0
void hkbInternal::hks::Visitor::pre(ResumeData_State& obj)
{
}
}   // namespace f4m_141a5beb0

// @f4 0x141a5bec0
namespace f4m_141a5bec0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector::ResumeStack)
    struct ResumeStack {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(GarbageCollector::ResumeStack& obj);
};

}
}

// The base visitor ignores resume stacks.
// src: PC_PDB_2019 0x141a5bec0
void hkbInternal::hks::Visitor::pre(GarbageCollector::ResumeStack& obj)
{
}
}   // namespace f4m_141a5bec0

// @f4 0x141a5bed0
namespace f4m_141a5bed0 {
namespace hkbInternal {
namespace hks {

struct ResumeData_Header { uint64_t reserved; };
struct UserData;

struct ResumeData_Userdata {
    ResumeData_Header h;
    UserData* m_data;
};

struct Node;

class Visitor {
protected:
    virtual void pre(ResumeData_Userdata& data);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5bed0
void hkbInternal::hks::Visitor::pre(hkbInternal::hks::ResumeData_Userdata& data)
{
    (void)data;
}
}   // namespace f4m_141a5bed0

// @f4 0x141a5bee0
namespace f4m_141a5bee0 {
// src: PC_PDB_2019 0x141a5bee0
// hkbInternal::hks::Visitor::pre(hkbInternal::hks::CallStack&) — slot 93; no work to do.
namespace hkbInternal {
namespace hks {

class CallStack;

class Visitor {
public:
    virtual void pre(CallStack&);
};

void Visitor::pre(CallStack&) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5bee0

// @f4 0x141a5bef0
namespace f4m_141a5bef0 {
// A visitor base whose pre hook has nothing to do: it just returns.
class hkBaseObject {
public:
    virtual void FUN_141a5bef0();
};

// src: PC_PDB_2019 0x141a5bef0
void hkBaseObject::FUN_141a5bef0() {}
}   // namespace f4m_141a5bef0

// @f4 0x141a5bf00
namespace f4m_141a5bf00 {
namespace hkbInternal { namespace hks {

class MemoryManager;

class Visitor {
protected:
    virtual void pre(MemoryManager&);
};

} }

// src: PC_PDB_2019 0x141a5bf00
void hkbInternal::hks::Visitor::pre(hkbInternal::hks::MemoryManager&) {}
}   // namespace f4m_141a5bf00

// @f4 0x141a5bf10
namespace f4m_141a5bf10 {
// src: PC_PDB_2019 0x141a5bf10
class hkBaseObject {
public:
    virtual void FUN_141a5bf10();
};

void hkBaseObject::FUN_141a5bf10() {}
}   // namespace f4m_141a5bf10

// @f4 0x141a5bf20
namespace f4m_141a5bf20 {
struct Obj_141a5bf20
{
    void FUN_141a5bf20();
};

void Obj_141a5bf20::FUN_141a5bf20()
{
}
}   // namespace f4m_141a5bf20

// @f4 0x141a5bf30
namespace f4m_141a5bf30 {
struct Obj_141a5bf30
{
    void FUN_141a5bf30();
};

void Obj_141a5bf30::FUN_141a5bf30()
{
}
}   // namespace f4m_141a5bf30

// @f4 0x141a5bf40
namespace f4m_141a5bf40 {
struct Obj_141a5bf40
{
    void FUN_141a5bf40();
};

void Obj_141a5bf40::FUN_141a5bf40()
{
}
}   // namespace f4m_141a5bf40

// @f4 0x141a5bf50
namespace f4m_141a5bf50 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HashTable), a struct
struct HashTable {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HashTable* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf50
void hkbInternal::hks::Visitor::pre(HashTable* obj)
{
}
}   // namespace f4m_141a5bf50

// @f4 0x141a5bf60
namespace f4m_141a5bf60 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf60
void hkbInternal::hks::Visitor::pre(Method* obj)
{
}
}   // namespace f4m_141a5bf60

// @f4 0x141a5bf70
namespace f4m_141a5bf70 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksGlobal), a struct
struct HksGlobal {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HksGlobal* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf70
void hkbInternal::hks::Visitor::pre(HksGlobal* obj)
{
}
}   // namespace f4m_141a5bf70

// @f4 0x141a5bf80
namespace f4m_141a5bf80 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::WeakStack_Entry), a struct
struct WeakStack_Entry {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(WeakStack_Entry* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf80
void hkbInternal::hks::Visitor::pre(WeakStack_Entry* obj)
{
}
}   // namespace f4m_141a5bf80

// @f4 0x141a5bf90
namespace f4m_141a5bf90 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::UserData), a struct
struct UserData {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(UserData* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf90
void hkbInternal::hks::Visitor::pre(UserData* obj)
{
}
}   // namespace f4m_141a5bf90

// @f4 0x141a5bfa0
namespace f4m_141a5bfa0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(lua_State* obj);
};

}
}

// The base visitor ignores the Lua state.
// src: PC_PDB_2019 0x141a5bfa0
void hkbInternal::hks::Visitor::pre(hkbInternal::lua_State* obj)
{
}
}   // namespace f4m_141a5bfa0

// @f4 0x141a5bfb0
namespace f4m_141a5bfb0 {
namespace hkbInternal {
namespace hks {

struct cclosure;

class Visitor {
protected:
    // src: PC_PDB_2019 0x141a5bfb0
    virtual void pre(cclosure* closure);
};

void Visitor::pre(cclosure* closure) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a5bfb0

// @f4 0x141a5bfc0
namespace f4m_141a5bfc0 {
struct Obj_141a5bfc0
{
    void FUN_141a5bfc0();
};

void Obj_141a5bfc0::FUN_141a5bfc0()
{
}
}   // namespace f4m_141a5bfc0

// @f4 0x141a5bfd0
namespace f4m_141a5bfd0 {
struct Obj_141a5bfd0
{
    void FUN_141a5bfd0();
};

void Obj_141a5bfd0::FUN_141a5bfd0()
{
}
}   // namespace f4m_141a5bfd0

// @f4 0x141a5bfe0
namespace f4m_141a5bfe0 {
struct Obj_141a5bfe0
{
    void FUN_141a5bfe0();
};

void Obj_141a5bfe0::FUN_141a5bfe0()
{
}
}   // namespace f4m_141a5bfe0

// @f4 0x141a5bff0
namespace f4m_141a5bff0 {
struct Obj_141a5bff0
{
    void FUN_141a5bff0();
};

void Obj_141a5bff0::FUN_141a5bff0()
{
}
}   // namespace f4m_141a5bff0
