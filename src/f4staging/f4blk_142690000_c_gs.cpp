// src/f4staging/f4blk_142690000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdlib>

// @f4 0x14269cb60
namespace f4m_14269cb60 {
struct IntegerArray
{
	int* begin;
	int* end;
	int* capacity;
	unsigned __int64 size;
	int static_values[32];
};

struct ElementRecord
{
	int type;
	char reserved[20];
	char value[48];
};

struct ElementCollection
{
	char reserved[0x30];
	unsigned __int64 count;
	ElementRecord* elements;
};

extern "C" void (*DAT_1465a34c0)(void*);

struct StringResult
{
	char* data;
	char reserved_08[8];
	char* end;
	char reserved_18[8];
	char inline_data[128];

	~StringResult()
	{
		if (data)
			DAT_1465a34c0(data);
	}

	const char& front() const
	{
		return end - data != 0 ? *data : inline_data[0];
	}
};

namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

extern "C"
{
	void FUN_1425c2090(IntegerArray*, unsigned __int64);
	void FUN_1425c2130(IntegerArray*, int);
	void FUN_1425c2ae0(IntegerArray*, int*);
	StringResult* FUN_142697170(char*, StringResult*);
	void FUN_14269dbe0(IntegerArray*, unsigned __int64);
	int FUN_14269fb20(void*, char*, ElementCollection**, int);
}

// bnet::ElementNode::GetIntegerArray<bnet::_impl::FixedVector<int,32,1,bnet::_impl::StdAllocator<int>>>(char*,bnet::_impl::FixedVector<int,32,1,bnet::_impl::StdAllocator<int>>&) // src: PDB 1.10.155
extern "C" int FUN_14269cb60(void* element_node, char* name, IntegerArray& values)
{
	if (values.begin != values.end)
		values.end = values.begin;
	values.size = 0;

	ElementCollection* collection;
	int result = FUN_14269fb20(element_node, name, &collection, 2);
	if (result == 0)
	{
		ElementRecord* element = collection->elements;
		unsigned __int64 element_count = collection->count;
		unsigned __int64 available = values.begin != values.end ? values.capacity - values.begin : 32;
		if (element_count > available && static_cast<unsigned __int64>(values.capacity - values.begin) < element_count)
		{
			if (element_count > 0x3FFFFFFFFFFFFFFFULL)
				std::_Xlength_error("vector<T> too long");
			FUN_1425c2090(&values, element_count);
		}

		if (element != collection->elements + collection->count)
		{
			do
			{
				if (element->type != 4)
					return 24;

				int parsed_value;
				int vector_value;
				{
					StringResult string_result;
					parsed_value = atoi(&FUN_142697170(element->value, &string_result)->front());
					vector_value = parsed_value;
				}

				if (values.begin != values.end)
				{
					if (&vector_value >= values.end || values.begin > &vector_value)
					{
						if (values.end == values.capacity)
							FUN_1425c2130(&values, 1);
						if (values.end != nullptr)
							*values.end = parsed_value;
					}
					else
					{
						__int64 source_index = &vector_value - values.begin;
						if (values.end == values.capacity)
							FUN_1425c2130(&values, 1);
						if (values.end != nullptr)
							*values.end = values.begin[source_index];
					}
					++values.end;
					values.size = values.end - values.begin;
				}
				else
				{
					unsigned __int64 new_size = values.size + 1;
					if (new_size > 32)
					{
						FUN_14269dbe0(&values, new_size);
						FUN_1425c2ae0(&values, &vector_value);
						values.size = values.end - values.begin;
					}
					else
					{
						int* destination = &values.static_values[new_size - 1];
						if (destination != nullptr)
							*destination = parsed_value;
						++values.size;
					}
				}

				element++;
			} while (element != collection->elements + collection->count);
		}
	}
	return result;
}
}   // namespace f4m_14269cb60
