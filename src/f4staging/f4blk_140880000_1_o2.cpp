// src/f4staging/f4blk_140880000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140881f10
namespace f4m_140881f10 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3fb0(void* apThis);

bool FUN_140881f10(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3fb0(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_140881f10

// @f4 0x140881f60
namespace f4m_140881f60 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3b60(void* apThis);

bool FUN_140881f60(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3b60(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_140881f60

// @f4 0x140881fa0
namespace f4m_140881fa0 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3fb0(void* apThis);

bool FUN_140881fa0(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3fb0(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_140881fa0

// @f4 0x140881ff0
namespace f4m_140881ff0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140881ff0(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140881ff0(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140881ff0
