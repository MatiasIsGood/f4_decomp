#include "f4_common.h"
#include <vector>

namespace bnet {
namespace _impl {

template <class Char>
class StdAllocator : public std::allocator<Char>
{
public:
    template <class Other>
    struct rebind
    {
        typedef StdAllocator<Other> other;
    };

    void deallocate(Char* storage, size_t count);
};

}
}

// append helpers of the two fixed-string instances (their template names are not bound)
void FUN_142645050(void* apString, const wchar_t* apText, size_t aLength);

class FixedString
{
public:
    void Append(const char* apText, size_t aLength);
};

namespace bnet {
namespace _impl {
namespace _detail {

template <class Char, size_t Capacity, int StoragePolicy, int OverflowPolicy, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& source) : m_size(0)
    {
        m_inlineData[0] = 0;
        m_storage.clear();
        const size_t length = source.m_size;
        Append(source.Data(), length);
    }

    ~FixedString();

private:
    const Char* Data() const
    {
        return m_storage.capacity() > 0 ? m_storage.data() : m_inlineData;
    }

    void Append(const wchar_t* text, size_t length) { FUN_142645050(this, text, length); }
    void Append(const char* text, size_t length) { reinterpret_cast< ::FixedString*>(this)->Append(text, length); }

    std::vector<Char, Allocator> m_storage;
    size_t m_size;
    Char m_inlineData[Capacity];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<wchar_t, 128, 1, 1, bnet::_impl::StdAllocator<wchar_t> > WideName;
typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > NarrowName;

struct IdentityRecord_142644040
{
    WideName first;
    WideName second;
    uint16_t usKind;
    uint8_t ucFlags;
    uint32_t uiValue;
    NarrowName third;

    IdentityRecord_142644040(const IdentityRecord_142644040& source);
};

IdentityRecord_142644040::IdentityRecord_142644040(const IdentityRecord_142644040& source)
    : first(source.first), second(source.second), usKind(source.usKind), ucFlags(source.ucFlags),
      uiValue(source.uiValue), third(source.third)
{
}
