// src/f4staging/f4blk_140860000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x140862000
namespace f4m_140862000 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a594e8;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140862000(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a594e8, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140862000

// @f4 0x140862060
namespace f4m_140862060 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x10 bytes).
struct EventObjectFront10 {
    char unk[0x10];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject10 : public EventObjectFront10, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a594e4;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140862060(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject10* object = static_cast<EventObject10*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a594e4, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140862060

// @f4 0x1408620c0
namespace f4m_1408620c0 {
struct WorkQueue;

struct WorkGroup {
    uint8_t groupState[0x68];
    WorkQueue* queue;
};

struct WorkContext {
    uint32_t firstIndex;
    uint8_t schedulerState[0x154];
    WorkGroup* group;
};

struct WorkRange {
    WorkContext* context;
    uint32_t index;
};

extern __declspec(thread) WorkContext* DAT_146a8c8f0;
extern uint32_t DAT_145a594ec;
extern WorkRange* FUN_1409b3c00(WorkRange* range, WorkContext* context, uintptr_t index);
extern void FUN_14087ecd0(WorkQueue* queue, uint32_t category, const WorkRange* range);

void FUN_1408620c0(uintptr_t handle) {
    WorkContext* context = DAT_146a8c8f0;
    const uintptr_t index = handle ? handle - 0x11 : 0;
    WorkQueue* queue = context->group->queue;
    WorkRange range;
    const WorkRange* packed = FUN_1409b3c00(&range, context, index);
    FUN_14087ecd0(queue, DAT_145a594ec, packed);
}
}   // namespace f4m_1408620c0

// @f4 0x140862120
namespace f4m_140862120 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a594e8;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140862120(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a594e8, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140862120

// @f4 0x140862180
namespace f4m_140862180 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a594e8;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140862180(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a594e8, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140862180

// @f4 0x1408621e0
namespace f4m_1408621e0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a594e8;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_1408621e0(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a594e8, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_1408621e0

// @f4 0x140862240
namespace f4m_140862240 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a594e8;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140862240(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a594e8, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140862240

// @f4 0x140862680
namespace f4m_140862680 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1408638f0, which hands back a pointer.
struct CountedOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void* FUN_1408638f0();
};

// Tears down the member at +0x238 through FUN_140861d80, releases the pointers at +0x228, +0x220, +0x200, +0x1f8, then tears the base part down and returns what that teardown returns.
struct QuadReleaseOwnerA : CountedOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	NiPointer<NiRefObject> m_object200;  // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	void*                  m_unk218;     // 218
	NiPointer<NiRefObject> m_object220;  // 220
	NiPointer<NiRefObject> m_object228;  // 228
	void*                  m_unk230;     // 230
	MemberAt30             m_member;       // 238

	void* FUN_140862680();
};

void* QuadReleaseOwnerA::FUN_140862680()
{
	FUN_140861d80(&m_member);
	m_object228.Release();
	m_object220.Release();
	m_object200.Release();
	m_object1F8.Release();
	return CountedOwnerBase::FUN_1408638f0();
}
}   // namespace f4m_140862680

// @f4 0x140862710
namespace f4m_140862710 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1408638f0, which hands back a pointer.
struct CountedOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void* FUN_1408638f0();
};

// Tears down the member at +0x238 through FUN_140861d80, releases the pointers at +0x228, +0x220, +0x200, +0x1f8, then tears the base part down and returns what that teardown returns.
struct QuadReleaseOwnerB : CountedOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	NiPointer<NiRefObject> m_object200;  // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	void*                  m_unk218;     // 218
	NiPointer<NiRefObject> m_object220;  // 220
	NiPointer<NiRefObject> m_object228;  // 228
	void*                  m_unk230;     // 230
	MemberAt30             m_member;       // 238

	void* FUN_140862710();
};

void* QuadReleaseOwnerB::FUN_140862710()
{
	FUN_140861d80(&m_member);
	m_object228.Release();
	m_object220.Release();
	m_object200.Release();
	m_object1F8.Release();
	return CountedOwnerBase::FUN_1408638f0();
}
}   // namespace f4m_140862710

// @f4 0x1408627f0
namespace f4m_1408627f0 {
// src: reasoned name. A part embedded at +0x80 that is cleared first.
class EmbeddedPart {
public:
    void FUN_140863bd0();
};

// src: reasoned name. An object that clears its embedded part and then its base state.
class PartedObject {
public:
    void FUN_1411e36f0();  // clears the base state
    void FUN_1408627f0();

    char unk00[0x80];
    EmbeddedPart part;  // 80
};

// Clears the part at +0x80, then the base state.
void PartedObject::FUN_1408627f0()
{
    part.FUN_140863bd0();
    FUN_1411e36f0();
}
}   // namespace f4m_1408627f0

// @f4 0x140862810
namespace f4m_140862810 {
struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
    uint8_t unknown081[0x3f];
    uint8_t unknown0c0[0x110];
};

void FUN_140863bd0(uint8_t* element);
void FUN_1424891c0(uint8_t* field);
void FUN_1411e36f0(Object* object);

void FUN_140862810(Object* object)
{
    uint8_t* element = &object->unknown0c0[0x110];
    for (int i = 1; i >= 0; --i)
    {
        element -= 0x88;
        FUN_140863bd0(element);
    }
    FUN_1424891c0(&object->unknown080);
    FUN_1411e36f0(object);
}
}   // namespace f4m_140862810

// @f4 0x1408628b0
namespace f4m_1408628b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x70 through FUN_140861d80, then releases the pointers at +0x60, +0x58, +0x38, +0x30
// and +0 (the last one to an object deleted through its virtual destructor).
struct FivePointersWithMember
{
	NiPointer<DeletedRefObject> m_first;   // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_second;  // 30
	NiPointer<NiRefObject> m_third;   // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	void*                  unk50;     // 50
	NiPointer<NiRefObject> m_fourth;  // 58
	NiPointer<NiRefObject> m_fifth;   // 60
	void*                  unk68;     // 68
	MemberAt30             m_member;  // 70

	void FUN_1408628b0();
};

void FivePointersWithMember::FUN_1408628b0()
{
	FUN_140861d80(&m_member);
	m_fifth.Release();
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1408628b0

// @f4 0x140862960
namespace f4m_140862960 {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d0a558[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const DAT_142d0a650[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void FUN_1408628b0(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path)
{
    path->vtable = DAT_142d0a558;
    path->destinationVtable = DAT_142d0a650;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1408628b0(path->request);
    FUN_140862cd0(path);
}
}   // namespace f4m_140862960

// @f4 0x1408629b0
namespace f4m_1408629b0 {
// CombatPathT destructor for the covered withdraw path (src: RTTI vtable name).

void FUN_1411d9840(void* path) throw();
void FUN_140862cd0(void* path) throw();

// Intrusively counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject() throw();

    volatile long refCount;
};

class CombatCoveredPath {
public:
    uint32_t refCount;
    uint32_t flags;
    uint32_t requestId;
    int32_t state;
    BSTArrayHeapAllocator pointData;
    BSTArrayBase pointCount;
    BSTArrayHeapAllocator coverData;
    BSTArrayBase coverCount;
    BSTArrayHeapAllocator edgeData;
    BSTArrayBase edgeCount;
    BSTArrayHeapAllocator portalData;
    BSTArrayBase portalCount;
    BSTArrayHeapAllocator nodeData;
    BSTArrayBase nodeCount;
    BSTArrayHeapAllocator smoothData;
    BSTArrayBase smoothCount;
    BSTArrayHeapAllocator segmentData;
    BSTArrayBase segmentCount;
    void* owner;
    void* navmeshInfo;
};

template <class Path>
class CombatSharedPathT : public Path {
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric {
};

class CombatPathingGoalPolicyWithdraw {
};

class CombatPathingSearchPolicyWithdraw {
};

class CombatPathDestinationLocation {
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path {
public:
    virtual ~CombatPathT() throw();

    CombatPathRefObject* request;
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT() throw()
{
    if ((unsigned int)(this->state - 1) <= 3) {
        FUN_1411d9840(this);
    }
    CombatPathRefObject* obj = request;
    if (obj && _InterlockedDecrement(&obj->refCount) == 0) {
        delete obj;
    }
    // base destructor (CombatSharedPathT<CombatCoveredPath>), called by placeholder
    FUN_140862cd0(this);
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                           CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>,
                           CombatPathDestinationLocation>;
}   // namespace f4m_1408629b0

// @f4 0x140862a00
namespace f4m_140862a00 {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d0a348[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d0a440[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void FUN_1408628b0(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_Destructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path)
{
    path->vtable = DAT_142d0a348;
    path->destinationVtable = DAT_142d0a440;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1408628b0(path->request);
    FUN_140862e70(path);
}
}   // namespace f4m_140862a00

// @f4 0x140862a50
namespace f4m_140862a50 {
uint64_t FUN_140862e70(uint64_t);
class DispatchInterface140862a50_3c {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1411d9840();

extern unsigned char DAT_142d0a908[];

uint64_t FUN_140862a50(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0a908);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!((value191 - 1) > 3)) {
        FUN_1411d9840();
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    if (!(value341 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value341 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface140862a50_3c*>(value341)->Invoke(1);
        }
    }
    return FUN_140862e70(arg1);
}
}   // namespace f4m_140862a50

// @f4 0x140862aa0
namespace f4m_140862aa0 {
struct ActorDestination;

struct ActorChargePath
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t pathFlags;
    uint32_t requestId;
    uint32_t state;
    uint8_t coveredPathState[0x60];
    const void* requestDispatch;
    uint8_t requestState[0x38];
    ActorDestination* destination;

    void FUN_140862aa0();
};

extern const void* DAT_142d0a138[];
extern const void* DAT_142d0a230[];

void FUN_1411d9840(ActorChargePath* path);
void FUN_1408628b0(ActorDestination** destination);
void FUN_1408ab4f0(ActorChargePath* path);

void ActorChargePath::FUN_140862aa0()
{
    dispatch = DAT_142d0a138;
    requestDispatch = DAT_142d0a230;
    if (state - 1u <= 3u)
        FUN_1411d9840(this);

    FUN_1408628b0(&destination);
    FUN_1408ab4f0(this);
}
}   // namespace f4m_140862aa0

// @f4 0x140862af0
namespace f4m_140862af0 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d0a808[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_140862af0();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_140862af0()
{
    vftable = DAT_142d0a808;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_140862af0

// @f4 0x140862b40
namespace f4m_140862b40 {
// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d0a028[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const DAT_142d0a120[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void FUN_1408628b0(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_Destructor(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path)
{
    path->vtable = DAT_142d0a028;
    path->destinationVtable = DAT_142d0a120;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1408628b0(path->request);
    FUN_1411d8ee0(path);
}
}   // namespace f4m_140862b40

// @f4 0x140862b90
namespace f4m_140862b90 {
extern char DAT_142d0a708;

void FUN_1411d9840(void* object);
void* FUN_1411d8ee0(void* object);

struct ReferenceCounted {
    virtual ~ReferenceCounted();
    long refCount;
};

struct ObjectWithShared {
    void* vtable;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ReferenceCounted* shared;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* FUN_140862b90(ObjectWithShared* object)
{
    object->vtable = &DAT_142d0a708;

    if (object->state >= 1 && object->state <= 4)
    {
        FUN_1411d9840(object);
    }

    ReferenceCounted* shared = object->shared;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->refCount) == 0)
        {
            delete shared;
        }
    }

    return FUN_1411d8ee0(object);
}
}   // namespace f4m_140862b90

// @f4 0x140862be0
namespace f4m_140862be0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1411ed740, which hands back a pointer.
struct HolderBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188

	void* FUN_1411ed740();
};

// Tears down the member at +0x1d0 through FUN_140861d80, releases the pointers at +0x1c0, +0x1b8, +0x198, +0x190, then tears the base part down and returns what that teardown returns.
struct QuadReleaseHolderC : HolderBase
{
	NiPointer<NiRefObject> m_object190;  // 190
	NiPointer<NiRefObject> m_object198;  // 198
	void*                  m_unk1A0;     // 1A0
	void*                  m_unk1A8;     // 1A8
	void*                  m_unk1B0;     // 1B0
	NiPointer<NiRefObject> m_object1B8;  // 1B8
	NiPointer<NiRefObject> m_object1C0;  // 1C0
	void*                  m_unk1C8;     // 1C8
	MemberAt30             m_member;       // 1D0

	void* FUN_140862be0();
};

void* QuadReleaseHolderC::FUN_140862be0()
{
	FUN_140861d80(&m_member);
	m_object1C0.Release();
	m_object1B8.Release();
	m_object198.Release();
	m_object190.Release();
	return HolderBase::FUN_1411ed740();
}
}   // namespace f4m_140862be0

// @f4 0x140862c80
namespace f4m_140862c80 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// Tears down the member at +0x30 through FUN_140861d80, then releases the pointers at +0x20 and +0x18.
struct MemberAndPointers
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void FUN_140862c80();
};

void MemberAndPointers::FUN_140862c80()
{
	FUN_140861d80(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140862c80

// @f4 0x140862e70
namespace f4m_140862e70 {
// src: PC_PDB_2019 0x140862e70
// CombatSharedPathT<CombatPath>::~CombatSharedPathT<CombatPath>

template<class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {}
};

struct Handle { unsigned int bits; };

struct Vtbl {
    virtual void s0();
    virtual void s1();
};

extern "C" unsigned char DAT_142d0a248[];
extern "C" int DAT_145a5c828;
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];

extern "C" bool FUN_140023740(const Handle*, void*);
void FUN_141b111f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
extern "C" void FUN_14249c4f0(void*);
extern "C" void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
extern "C" void FUN_1411d8ee0(void*);

void CombatSharedPathT_CombatPath_dtor(void* a0)
{
    void* v1022;
    {
        *(void**)a0 = (void*)DAT_142d0a248;
        Handle h;
        h.bits = *(int*)((char*)a0 + 0x10);
        NiPointer<void> spactor;
        spactor.m_pObject = 0;
        FUN_140023740(&h, &spactor);
        v1022 = spactor.m_pObject;
        if (v1022 != 0) {
            void* v1023 = *(void**)((char*)v1022 + 0x328);
            if (v1023 != 0) {
                int v1024 = DAT_145a5c828;
                void* v1025 = *(void**)((char*)v1023 + 0x58);
                *(int*)((char*)v1025 + 0x48) &= ~v1024;
            }
        }
    }
    void* v1027 = *(void**)((char*)a0 + 0x60);
    if (v1027 != 0) {
        int v1028 = *(int*)((char*)v1027 + 0x10);
        int v1030 = (*(int*)((char*)a0 + 0x14) == 6);
        *(int*)((char*)v1027 + 0x10) = (v1028 & 0x1fffffff) | ((v1030 + 2) << 29);
    }
    if (v1022 != 0) {
        void* v1036 = (char*)v1022 + 0x20;
        long v1039 = _InterlockedDecrement((long*)((char*)v1036 + 8));
        if ((v1039 & 0x3ff) == 0) {
            ((Vtbl*)v1036)->s1();
        }
    }
    if (*(void**)((char*)a0 + 0x68) != 0) {
        FUN_141b111f0((char*)a0 + 0x68);
        *(int*)((char*)a0 + 0x78) = 0;
    }
    FUN_141b10fc0((char*)a0 + 0x78);
    FUN_141b11250((char*)a0 + 0x68);
    NiRefObject* v1096 = *(NiRefObject**)((char*)a0 + 0x60);
    if (v1096 != 0)
        v1096->DecRefCount();
    NiRefObject* v1111 = *(NiRefObject**)((char*)a0 + 0x58);
    if (v1111 != 0)
        v1111->DecRefCount();
    NiRefObject* v1126 = *(NiRefObject**)((char*)a0 + 0x50);
    if (v1126 != 0)
        v1126->DecRefCount();
    NiRefObject* v1141 = *(NiRefObject**)((char*)a0 + 0x48);
    if (v1141 != 0)
        v1141->DecRefCount();
    void* v1156 = *(void**)((char*)a0 + 0x40);
    if (v1156 != 0) {
        if (_InterlockedDecrement((long*)v1156) == 0) {
            FUN_14249c4f0(v1156);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, v1156, 0);
        }
    }
    FUN_1411d8ee0(a0);
}
}   // namespace f4m_140862e70
