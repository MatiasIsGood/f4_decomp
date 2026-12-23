// src/f4staging/f4blk_1409e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409e7950
namespace f4m_1409e7950 {
extern uint32_t DAT_145a5f970;  // the stored value

// src: reasoned name. Stores the value in DAT_145a5f970.
void FUN_1409e7950(const uint32_t* value)
{
    DAT_145a5f970 = *value;
}
}   // namespace f4m_1409e7950

// @f4 0x1409e7960
namespace f4m_1409e7960 {
// Compares two global counters for inequality. // src: reasoned name

extern "C" {
    extern int DAT_1438cce04;
    extern int DAT_145a5f970;
}

bool FUN_1409e7960()
{
    return DAT_145a5f970 != DAT_1438cce04;
}
}   // namespace f4m_1409e7960

// @f4 0x1409e7980
namespace f4m_1409e7980 {
// src: reasoned name. The fields this function touches.
struct Record_1409e7980 {
    uint32_t value;  // 0
};

extern uint32_t DAT_145a5f970;  // the default value

// src: reasoned name. Takes the default value from DAT_145a5f970 and returns the record (a constructor, written out).
Record_1409e7980* FUN_1409e7980(Record_1409e7980* record)
{
    record->value = DAT_145a5f970;
    return record;
}
}   // namespace f4m_1409e7980

// @f4 0x1409e7eb0
namespace f4m_1409e7eb0 {
extern bool DAT_145a5f8a6;      // set while the tracked id is not the current one
extern uint32_t DAT_145a5f970;  // the tracked id

// src: reasoned name. Clears the flag when the given id is the tracked one; otherwise leaves it as it is.
void FUN_1409e7eb0(const uint32_t* id)
{
    DAT_145a5f8a6 = *id == DAT_145a5f970 ? false : DAT_145a5f8a6;
}
}   // namespace f4m_1409e7eb0

// @f4 0x1409e7ee0
namespace f4m_1409e7ee0 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	void** pVtable10;
	unsigned char u18;
	char pad19[0x7];
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142d11c98[];
extern void* DAT_142d11ca8[];

Object* FUN_1409e7ee0(Object* apThis)
{
	apThis->u8 = 0xffffffff;
	apThis->u18 = 1;
	apThis->pVtable = DAT_142d11c98;
	apThis->u20 = 0;
	apThis->pVtable10 = DAT_142d11ca8;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_1409e7ee0

// @f4 0x1409e7f20
namespace f4m_1409e7f20 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};
extern void* DAT_142d11c98[];
extern void* DAT_142c5fba8[];

void FUN_1409e7f20(Object* apThis)
{
	apThis->pVtable = DAT_142d11c98;
	apThis->pVtable10 = DAT_142c5fba8;
}
}   // namespace f4m_1409e7f20

// @f4 0x1409e7f40
namespace f4m_1409e7f40 {
class BSFixedString {
public:
	bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }
	void* pData;
};

class ControlMap {
public:
	char pad000[0x140];
	unsigned char ucTextEntryCount;   // 0x140 (name guessed)

	bool GetTextEntryActive() const { return ucTextEntryCount > 0; }
};

extern ControlMap* DAT_1459da210; // ControlMap::pinstanceS

enum INPUT_DEVICE {};
enum INPUT_EVENT_TYPE { BUTTON_EVENT = 0 };

class InputEvent {
public:
	virtual ~InputEvent();
	INPUT_DEVICE eDevice;          // 0x08
	int _DeviceID;                 // 0x0c
	INPUT_EVENT_TYPE eEventType;   // 0x10
	InputEvent* pNext;             // 0x18
	unsigned int uiTimeCode;       // 0x20
	int eHandled;                  // 0x24
};

class IDEvent : public InputEvent {
public:
	BSFixedString strUserEvent;    // 0x28
};

namespace UserEvents {
	const BSFixedString& QLShoulder();
	const BSFixedString& QLTrigger();
	const BSFixedString& QRTrigger();
	const BSFixedString& QRotateLeft();
	const BSFixedString& QRotateRight();
}

class BSInputEventSingleUser {
public:
	virtual ~BSInputEventSingleUser();
	virtual bool ShouldHandleEvent(const InputEvent* apEvent);
	char pad08[0x18];
};

namespace BuildABot {
	struct InputHandler : BSInputEventSingleUser {
		float fTimeDelta;
		bool bMouseRotation;

		virtual bool ShouldHandleEvent(const InputEvent* apEvent);
	};

	// src: PC_PDB_2019 0x1409e7f40
	bool InputHandler::ShouldHandleEvent(const InputEvent* apEvent)
	{
		if (!DAT_1459da210->GetTextEntryActive() && apEvent->eEventType == BUTTON_EVENT) {
			const BSFixedString& strUserEvent = static_cast<const IDEvent*>(apEvent)->strUserEvent;
			if (strUserEvent == UserEvents::QLShoulder()
				|| strUserEvent == UserEvents::QLTrigger()
				|| strUserEvent == UserEvents::QRTrigger()
				|| strUserEvent == UserEvents::QRotateLeft()
				|| strUserEvent == UserEvents::QRotateRight())
				return true;
		}
		return false;
	}
}
}   // namespace f4m_1409e7f40
