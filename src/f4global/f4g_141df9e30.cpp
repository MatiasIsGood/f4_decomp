#include "f4_common.h"

// Deleting destructor of a 32-byte Havok object: destroys its member at +8 and, when asked to, returns the block
// to the thread's Havok heap.  The class name is a stand-in (the real one is unknown).

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* a_memory, int32_t a_numBytes);
};

struct hkMemoryRouter
{
	uint64_t unk00;              // 00
	uint64_t unk08;              // 08
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	uint64_t unk20;              // 20
	uint64_t unk28;              // 28
	uint64_t unk30;              // 30
	uint64_t unk38;              // 38
	uint64_t unk40;              // 40
	uint64_t unk48;              // 48
	uint64_t unk50;              // 50
	hkMemoryAllocator* heap;     // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;  // TLS slot of the memory router

struct HavokMember
{
	~HavokMember() { FUN_141db22b0(); }

	void FUN_141db22b0() throw();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
};

class __declspec(novtable) HavokObjectBase
{
public:
	virtual ~HavokObjectBase() {}

	HavokMember member;  // 08
};

// A template only so that instantiating its constructor emits the vtable and the deleting destructor here.
template <int SIZE>
class HavokObject : public HavokObjectBase
{
public:
	HavokObject() {}

	static void operator delete(void* a_memory, size_t a_size)
	{
		if (a_memory)
			static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap->blockFree(a_memory, (int32_t)a_size);
	}
};

template HavokObject<0x20>::HavokObject();
