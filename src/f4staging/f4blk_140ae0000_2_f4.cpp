// src/f4staging/f4blk_140ae0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ae2c10
namespace f4m_140ae2c10 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// BSFixedString's default constructor (the empty string), not bound by name in the symbol map.
void* FUN_141b41ca0(BSFixedString* a_string);

// The event sent below: a name and two flags after a pointer.
struct Event_140ae2c10
{
	BSFixedString name;  // 00
	void* unk08;         // 08
	bool flag10;         // 10
	bool flag11;         // 11
	bool flag12;         // 12
};

// The event source the event goes to, created on first use.
struct EventSource_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* sinks;  // 10
};

struct SourceOwner_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

extern EventSource_140ae2c10* DAT_145a65370;
extern char DAT_145a653a0;
extern SourceOwner_140ae2c10* DAT_1458cec18;
EventSource_140ae2c10* FUN_140a7cbe0(void* a_storage, void* a_owner);
void FUN_140ae45b0(void* a_sinks, Event_140ae2c10* a_event);

// Sends an event with an empty name and the first flag set to the event source (created on first use).
void FUN_140ae2c10()
{
	Event_140ae2c10 event;
	FUN_141b41ca0(&event.name);
	event.unk08 = 0;
	event.flag11 = false;
	event.flag12 = false;
	event.flag10 = true;
	EventSource_140ae2c10* source = DAT_145a65370;
	if (!source) {
		source = FUN_140a7cbe0(&DAT_145a653a0, &DAT_1458cec18->unk10);
		DAT_145a65370 = source;
	}
	FUN_140ae45b0(&source->sinks, &event);
}
}   // namespace f4m_140ae2c10

// @f4 0x140ae2c80
namespace f4m_140ae2c80 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// BSFixedString's default constructor (the empty string), not bound by name in the symbol map.
void* FUN_141b41ca0(BSFixedString* a_string);

// The event sent below: a name and two flags after a pointer.
struct Event_140ae2c10
{
	BSFixedString name;  // 00
	void* unk08;         // 08
	bool flag10;         // 10
	bool flag11;         // 11
	bool flag12;         // 12
};

// The event source the event goes to, created on first use.
struct EventSource_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* sinks;  // 10
};

struct SourceOwner_140ae2c10
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

extern EventSource_140ae2c10* DAT_145a65370;
extern char DAT_145a653a0;
extern SourceOwner_140ae2c10* DAT_1458cec18;
EventSource_140ae2c10* FUN_140a7cbe0(void* a_storage, void* a_owner);
void FUN_140ae45b0(void* a_sinks, Event_140ae2c10* a_event);

// Sends an event with an empty name and the second flag set to the event source (created on first use).
void FUN_140ae2c80()
{
	Event_140ae2c10 event;
	FUN_141b41ca0(&event.name);
	event.unk08 = 0;
	event.flag10 = false;
	event.flag11 = true;
	event.flag12 = false;
	EventSource_140ae2c10* source = DAT_145a65370;
	if (!source) {
		source = FUN_140a7cbe0(&DAT_145a653a0, &DAT_1458cec18->unk10);
		DAT_145a65370 = source;
	}
	FUN_140ae45b0(&source->sinks, &event);
}
}   // namespace f4m_140ae2c80
