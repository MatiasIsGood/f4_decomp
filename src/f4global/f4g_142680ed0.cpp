#include <algorithm>

extern int FUN_14259b790(const char* left, const char* right, size_t count);

struct HttpTextView {
    const char* text;
    size_t length;

    HttpTextView& operator=(const HttpTextView& other)
    {
        text = other.text;
        length = other.length;
        return *this;
    }

    size_t size() const { return length; }

    int compare(const HttpTextView& other) const
    {
        int order = FUN_14259b790(text, other.text, (std::min)(size(), other.size()));
        if (order != 0 || size() == other.size())
            return order;
        return size() > other.size() ? 1 : -1;
    }
};

struct HttpHeaderView {
    HttpTextView name;
    HttpTextView value;

    bool operator<(const HttpHeaderView& other) const
    {
        return name.compare(other.name) < 0;
    }
};

extern void FUN_1426808a0(HttpHeaderView* first, HttpHeaderView* middle, HttpHeaderView* last);

namespace std {
    template <>
    inline void _Median(HttpHeaderView* first, HttpHeaderView* middle, HttpHeaderView* last)
    {
        FUN_1426808a0(first, middle, last);
    }
}

// src: Standard library partition of parsed HTTP headers in lexical name order.
template std::pair<HttpHeaderView*, HttpHeaderView*>
std::_Unguarded_partition(HttpHeaderView*, HttpHeaderView*);
