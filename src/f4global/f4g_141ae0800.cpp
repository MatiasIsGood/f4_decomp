#include "f4_common.h"

// Deleting destructor: clears the held pointer and frees the object to the game heap when asked to.  The class name is
// a stand-in (the real one is unknown); it is a template only so that instantiating its constructor emits the vtable
// and the deleting destructor here.

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class __declspec(novtable) HeldPointerBase
{
public:
	virtual ~HeldPointerBase() { held = 0; }

	uint64_t unk08;  // 08
	void* held;      // 10
};

template <int SIZE>
class HeldPointerObject : public HeldPointerBase
{
public:
	HeldPointerObject() {}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(a_memory, false);
	}
};

template HeldPointerObject<0x18>::HeldPointerObject();
