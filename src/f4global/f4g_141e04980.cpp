#include "f4_common.h"

// Deleting destructor (slot 0) of hclUpdateSomeVertexFramesOperator: runs the destructor, then returns the object to
// the thread's Havok heap, using its stored allocation size unless that is 0xFFFF (then sizeof, 0xC0).  The derived
// class is a stand-in so that the deleting destructor is emitted here.  src: RTTI (owner class)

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

class __declspec(novtable) hclUpdateSomeVertexFramesOperator  // src: RTTI
{
public:
	// The class destructor, by placeholder.
	virtual ~hclUpdateSomeVertexFramesOperator() { FUN_141e046c0(); }

	void FUN_141e046c0() throw();

	uint16_t unk08;           // 08
	uint16_t memSizeAndFlags; // 0A
	uint32_t unk0C;           // 0C
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
};

template <int SIZE>
class hclOperatorInstance : public hclUpdateSomeVertexFramesOperator
{
public:
	hclOperatorInstance() {}

	static void operator delete(void* a_memory, size_t a_size)
	{
		uint16_t stored = static_cast<hclUpdateSomeVertexFramesOperator*>(a_memory)->memSizeAndFlags;
		int32_t size = stored == 0xFFFF ? (int32_t)a_size : stored;
		static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap->blockFree(a_memory, size);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template hclOperatorInstance<0xC0>::hclOperatorInstance();
