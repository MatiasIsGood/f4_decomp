// src/f4staging/f4blk_140b10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b1eba0
namespace f4m_140b1eba0 {
// Requires the event's object; calls this object's virtual 0x218 hook, checks the object's +0x58 member against the
// global key (when set), clears the global pair and forwards to FUN_1402e81e0 with this object's +0x250 member.

struct Member58
{
	bool FUN_14072af80(uint64_t a_first, uint64_t a_second);

	uint64_t value;  // 00
};

struct Object08
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	Member58 unk58;  // 58
};

struct Target10
{
	bool FUN_1402e81e0(void* a_member, uint64_t a_arg3, uint64_t a_arg4);
};

struct Event
{
	uint64_t unk00;    // 00
	Object08* object;  // 08
	Target10* target;  // 10
};

extern uint64_t DAT_145aa4388;
extern uint64_t DAT_145adc630;
extern uint64_t DAT_145adc638;

class Handler140b1eba0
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
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk218();  // slot 0x43

	bool FUN_140b1eba0(Event* a_event);
};

bool Handler140b1eba0::FUN_140b1eba0(Event* a_event)
{
	if (a_event->object) {
		Unk218();
		Member58* member = &a_event->object->unk58;
		if (!member->value || member->FUN_14072af80(DAT_145aa4388, DAT_145aa4388)) {
			DAT_145adc630 = 0;
			DAT_145adc638 = 0;
			return a_event->target->FUN_1402e81e0(reinterpret_cast<char*>(this) + 0x250, 0, 0);
		}
	}
	return false;
}
}   // namespace f4m_140b1eba0
