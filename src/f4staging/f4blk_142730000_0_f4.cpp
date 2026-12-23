// src/f4staging/f4blk_142730000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>

// @f4 0x142730220
namespace f4m_142730220 {
// BSFixedString: a pooled engine string, one pointer wide. The members the unit's other functions use, then the
// destructor (bound by name) and the move construction and move assignment, called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* FUN_141b41e40(BSFixedString* a_other);
	BSFixedString* FUN_141b41fc0(BSFixedString* a_other);

	const char* m_data;
};

// A record of three strings, then 4-byte values and two pointers.
struct StringRecord
{
	BSFixedString m_name00;   // 00
	BSFixedString m_name08;   // 08
	BSFixedString m_name10;   // 10
	uint32_t      m_value18;  // 18
	uint32_t      unk1C;      // 1C
	void*         m_ptr20;    // 20
	void*         m_ptr28;    // 28
	uint32_t      m_value30;  // 30
	uint32_t      unk34;      // 34
	uint32_t      m_value38;  // 38

	void FUN_142730220(StringRecord* a_other);
};

// Swaps two records member by member; the strings are swapped by moves through a temporary.
void StringRecord::FUN_142730220(StringRecord* a_other)
{
	{
		BSFixedString temp;
		temp.FUN_141b41e40(&a_other->m_name00);
		a_other->m_name00.FUN_141b41fc0(&m_name00);
		m_name00.FUN_141b41fc0(&temp);
	}
	{
		BSFixedString temp;
		temp.FUN_141b41e40(&a_other->m_name08);
		a_other->m_name08.FUN_141b41fc0(&m_name08);
		m_name08.FUN_141b41fc0(&temp);
	}
	{
		BSFixedString temp;
		temp.FUN_141b41e40(&a_other->m_name10);
		a_other->m_name10.FUN_141b41fc0(&m_name10);
		m_name10.FUN_141b41fc0(&temp);
	}
	std::swap(a_other->m_value18, m_value18);
	std::swap(a_other->m_value38, m_value38);
	std::swap(a_other->m_ptr20, m_ptr20);
	std::swap(a_other->m_ptr28, m_ptr28);
	std::swap(a_other->m_value30, m_value30);
}
}   // namespace f4m_142730220
