#include <string>
#include <stdlib.h>

extern void* (*DAT_145b67288)(size_t);
extern void (*DAT_145b67280)(void*);

static inline void* AllocateBytes(size_t bytes) {
    if (DAT_145b67288)
        return DAT_145b67288(bytes);
    return malloc(bytes);
}

template<class T>
class myallocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef myallocator<U> other; };

    T* allocate(size_t count) {
        return static_cast<T*>(AllocateBytes(count * sizeof(T)));
    }

    void deallocate(T* items, size_t) {
        if (DAT_145b67280)
            DAT_145b67280(items);
        else
            free(items);
    }
};

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > WideString;
template void WideString::_Copy(size_t, size_t);
