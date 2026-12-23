// src/f4staging/f4blk_142680000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x14268d1f0
namespace f4m_14268d1f0 {
// src: reasoned from the strings: builds the bnet VCCS catalog request URL
// "/catalog/v4/catalog-item/list" with include_fulfillments, catalog_external_id,
// start_row and stop_row query parameters.

extern void (*DAT_1465a34c0)(void* ptr);        // bnet heap free hook
extern "C" const char DAT_143067674[];          // "%llu"-style row format

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};

	template <unsigned N>
	class DynFixedString
	{
	public:
		DynFixedString() : m_length(0) { m_buffer[0] = 0; m_heap.clear(); }

		DynFixedString& FUN_1425e5c50(const char* format, ...);   // Format

		const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }

	private:
		std::vector<char, StdAllocator<char> > m_heap;   // 00
		size_t m_length;                                  // 18
		char m_buffer[N];                                 // 20
	};

	template <class T>
	class Optional
	{
	public:
		Optional(const Optional& rhs);
		~Optional() { if (m_present) m_present = false; }

		bool IsSet() const { return m_present; }
		const T& Get() const { return m_value; }

	private:
		T m_value;
		bool m_present;
	};

	class Url
	{
	public:
		explicit Url(const char* path) { FUN_142684270(path); }
		Url(const Url& rhs);
		~Url() { reinterpret_cast<DynFixedString<4000>*>(m_storage)->~DynFixedString(); }

		void FUN_142684270(const char* path);                          // constructor body
		void FUN_1426848d0(const char* key, const char* value);        // AddQueryParameter

	private:
		char m_storage[0x1000];
	};

	namespace VCCS
	{
		namespace Catalog
		{
			struct PageInfo
			{
				unsigned __int64 GetLast() const
				{
					return count ? start + (count - 1) : start;
				}

				unsigned __int64 start;
				unsigned __int64 count;
			};
		}
	}
}

bnet::Url FUN_14268d1f0(const char* const& catalogExternalId, const bnet::VCCS::Catalog::PageInfo& page,
	bnet::Optional<bool> includeFulfillments)
{
	bnet::Url url("/catalog/v4/catalog-item/list");
	if (includeFulfillments.IsSet())
		url.FUN_1426848d0("include_fulfillments", includeFulfillments.Get() ? "true" : "false");
	url.FUN_1426848d0("catalog_external_id", catalogExternalId);
	if (page.count > 0)
	{
		url.FUN_1426848d0("start_row", bnet::DynFixedString<32>().FUN_1425e5c50(DAT_143067674, page.start).c_str());
		url.FUN_1426848d0("stop_row", bnet::DynFixedString<32>().FUN_1425e5c50(DAT_143067674, page.GetLast()).c_str());
	}
	return url;
}
}   // namespace f4m_14268d1f0

// @f4 0x14268d380
namespace f4m_14268d380 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_143067674[];

// A row number formatted as text for a query value.
struct RowNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    RowNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~RowNumber() {
        if (first) {
            DAT_1465a34c0(first);
        }
    }
    const char* Data() const { return limit == first ? local : first; }
    RowNumber& FUN_1425e5c50(const char*, ...);
};
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum CatalogId;

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool {
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool() {
        if (present) {
            present = false;
        }
    }
};
struct PageInfo {
    size_t start;
    size_t count;
    size_t FirstRow() const { return start; }
    size_t RowCount() const { return count; }

    size_t LastRow() const {
        return RowCount() ? FirstRow() + RowCount() - 1 : FirstRow();
    }
};

template <class Id>
Url BuildUrl(Id catalogId, const PageInfo& page, OptionalBool includeFulfillments);
}
}
}

void FUN_142691290(Url* url, bnet::VCCS::Catalog::CatalogId catalogId);

// Local to its source file in the original.
// src: PDB 1.10.155 0x14268d380
template <>
Url bnet::VCCS::Catalog::BuildUrl<bnet::VCCS::Catalog::CatalogId&>(CatalogId& catalogId, const PageInfo& page, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item/list");
    if (includeFulfillments.present) {
        FUN_1426848d0(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    }
    FUN_142691290(&url, catalogId);
    if (page.RowCount() > 0) {
        FUN_1426848d0(&url, "start_row", RowNumber().FUN_1425e5c50(DAT_143067674, page.FirstRow()).Data());
        FUN_1426848d0(&url, "stop_row", RowNumber().FUN_1425e5c50(DAT_143067674, page.LastRow()).Data());
    }
    return url;
}
}   // namespace f4m_14268d380
