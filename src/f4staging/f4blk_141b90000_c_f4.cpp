// src/f4staging/f4blk_141b90000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141b9c3e0
namespace f4m_141b9c3e0 {
// FUN_141b9c3e0: creates a BSGeometrySegmentData on the default heap under memory
// context 0x3b, then initialises it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSlot
{
	explicit ContextSlot(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);

class SegmentDataBase_FUN_141b94ee0
{
public:
	SegmentDataBase_FUN_141b94ee0();
	virtual ~SegmentDataBase_FUN_141b94ee0();

	uint32_t refCount;
};

class BSGeometrySegmentData : public SegmentDataBase_FUN_141b94ee0
{
public:
	BSGeometrySegmentData() : segments(0) {}
	void Reset() { subSegments = 0; extra = 0; count = 0; FUN_141b9e210(0, 0); }
	virtual ~BSGeometrySegmentData();

	void FUN_141b9e210(uint32_t a, uint32_t b);

	void* segments;
	void* subSegments;
	void* extra;
	uint8_t pad28[0x10];
	uint32_t count;
};

BSGeometrySegmentData* FUN_141b9c3e0()
{
	ContextSlot context(0x3b);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(BSGeometrySegmentData), 0, false);
	if (memory) {
		BSGeometrySegmentData* data = new (memory) BSGeometrySegmentData;
		data->Reset();
		context.Restore();
		return data;
	}
	context.Restore();
	return 0;
}
}   // namespace f4m_141b9c3e0
