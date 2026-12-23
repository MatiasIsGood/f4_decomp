// src/f4staging/f4blk_142680000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x142682890
namespace f4m_142682890 {
extern "C" void (*DAT_1465a34c0)(void*);

namespace bnet {

struct BasicSubString {
    const char* data;
    uint64_t length;

    const char* GetData() const { return data; }
    uint64_t GetLength() const { return length; }
};

namespace _impl {

template<class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template<class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}
    pointer allocate(size_type count);
    void deallocate(pointer p, size_type) {
        if (p) {
            DAT_1465a34c0(p);
        }
    }
    void construct(pointer p, const T& val) { *p = val; }
    void destroy(pointer) {}
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

namespace _detail {

template<class CharT, size_t BufSize, int A, int B, class Alloc>
class FixedString {
public:
    FixedString() {
        Clear();
    }

    FixedString(const BasicSubString& sub) {
        Clear();
        Append(sub.GetData(), sub.GetLength());
    }

    void Clear() {
        length = 0;
        buffer[0] = 0;
        vec.clear();
    }

    void FUN_1425e5c80(uint64_t len);
    void FUN_142683cf0(uint64_t len);
    FixedString& FUN_142631d00(const FixedString& value);
    FixedString& FUN_14262fac0(const FixedString& value);

    std::vector<CharT, Alloc> vec;
    uint64_t length;
    CharT buffer[BufSize];

private:
    void Append(const CharT* str, uint64_t len);
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr32;
typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr64;

struct FixedString_142682310 {
    uint64_t reserved;
    uint64_t length;
    char buffer[8];

    FixedString_142682310() {
        Clear();
    }

    FixedString_142682310(const bnet::BasicSubString& sub) {
        Clear();
        Append(sub.GetData(), sub.GetLength());
    }

    void Clear() {
        length = 0;
        buffer[0] = 0;
    }

    FixedString_142682310& operator=(const FixedString_142682310& rhs) {
        Clear();
        Append(rhs.buffer, rhs.length);
        return *this;
    }

    void FUN_142683c60(uint64_t len);
    void Append(const char* ptr, uint64_t len);
};

namespace bnet {

struct GeoLocation {
    GeoLocation() {}

    FixedString_142682310 country;
    FixedStr32 currency;
    FixedString_142682310 numeric;
    FixedString_142682310 alpha2;
    FixedString_142682310 alpha3;
    FixedStr64 city;
    FixedString_142682310 state;
};

struct HttpResponse {
    const BasicSubString* FUN_142682c10(const char* name) const;
    GeoLocation GetGeoLocation() const;
};

// src: reasoned (parses X-Geo-* HTTP response headers into a GeoLocation struct)
GeoLocation HttpResponse::GetGeoLocation() const
{
    const BasicSubString* header;
    GeoLocation out;

    if ((header = FUN_142682c10("X-Geo-Country")) != 0) {
        out.country.FUN_142683c60(header->GetLength());
        out.country = FixedString_142682310(*header);
    }
    if ((header = FUN_142682c10("X-Geo-Country-Currency")) != 0) {
        out.currency.FUN_1425e5c80(header->GetLength());
        out.currency.FUN_142631d00(FixedStr32(*header));
    }
    if ((header = FUN_142682c10("X-Geo-Country-Numeric")) != 0) {
        out.numeric.FUN_142683c60(header->GetLength());
        out.numeric = FixedString_142682310(*header);
    }
    if ((header = FUN_142682c10("X-Geo-Country-Alpha-2")) != 0) {
        out.alpha2.FUN_142683c60(header->GetLength());
        out.alpha2 = FixedString_142682310(*header);
    }
    if ((header = FUN_142682c10("X-Geo-Country-Alpha-3")) != 0) {
        out.alpha3.FUN_142683c60(header->GetLength());
        out.alpha3 = FixedString_142682310(*header);
    }
    if ((header = FUN_142682c10("X-Geo-City")) != 0) {
        out.city.FUN_142683cf0(header->GetLength());
        out.city.FUN_14262fac0(FixedStr64(*header));
    }
    if ((header = FUN_142682c10("X-Geo-State")) != 0) {
        out.state.FUN_142683c60(header->GetLength());
        out.state = FixedString_142682310(*header);
    }

    return out;
}

} // namespace bnet
}   // namespace f4m_142682890
