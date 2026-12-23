// src/f4staging/f4blk_140a60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140a6f7e0
namespace f4m_140a6f7e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140a6f7e0
{
    explicit BSAutoLock_140a6f7e0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140a6f7e0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


class ExperienceMeterDisplayEvent;

namespace BSTGlobalEvent
{
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* manager);

		char pad[0x10];
		char sinks[0x20];
	};
}

extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* DAT_145a61110;
extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> DAT_145a61120;
extern char* DAT_1458cec18;

struct Event_140a6f7e0
{
	uint32_t a;
	uint32_t b;
	uint32_t c;
	bool d;
};

void FUN_140a715f0(void* sinks, Event_140a6f7e0* ev);

struct Meter_140a6f7e0
{
	char pad00[8];
	uint32_t a;				// 0x08
	uint32_t b;				// 0x0c
	uint32_t c;				// 0x10
	bool active;			// 0x14
	char pad15[3];
	BSSpinLock lock;		// 0x18

	void FUN_140a6f7e0();
};

static BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* GetSource_140a6f7e0()
{
	BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>* src = DAT_145a61110;
	if (!src) {
		src = new (&DAT_145a61120) BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>(DAT_1458cec18 + 0x10);
		DAT_145a61110 = src;
	}
	return src;
}

void Meter_140a6f7e0::FUN_140a6f7e0()
{
	BSAutoLock_140a6f7e0 guard(&lock);
	if (active) {
		Event_140a6f7e0 ev;
		ev.a = a;
		ev.b = b;
		ev.c = c;
		ev.d = true;
		FUN_140a715f0(GetSource_140a6f7e0()->sinks, &ev);
	} else {
		Event_140a6f7e0 ev;
		ev.d = false;
		FUN_140a715f0(GetSource_140a6f7e0()->sinks, &ev);
	}
}
}   // namespace f4m_140a6f7e0
