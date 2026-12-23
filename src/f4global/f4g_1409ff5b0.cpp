#include <string>

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
void FUN_141b0f2e0(MemoryManager *, void *, bool);

template <class T> class EngineAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef EngineAllocator<U> other; };
    EngineAllocator() {}
    template <class U> EngineAllocator(const EngineAllocator<U> &) {}

    T *allocate(size_t count) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        T *block = static_cast<T *>(FUN_141b0efd0(&DAT_1438cc980, count * sizeof(T), 0, false));
        if (!block)
            std::_Xbad_alloc();
        return block;
    }
    void deallocate(T *block, size_t) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};


// src: REASONED from the short-string storage and the engine heap used for growth.
typedef std::basic_string<char, std::char_traits<char>, EngineAllocator<char> > EngineString;
void FUN_140261de0(EngineString *, size_t, size_t);

namespace std {
template <> inline void EngineString::_Copy(size_t capacity, size_t oldLength) {
    FUN_140261de0(this, capacity, oldLength);
}
}

EngineString &FUN_1409ff200(EngineString *, size_t, size_t, const EngineString &, size_t, size_t);

namespace std {
template <> inline EngineString &EngineString::replace(size_t pos, size_t count, const EngineString &source, size_t start, size_t length) {
    return FUN_1409ff200(this, pos, count, source, start, length);
}
}

template EngineString &EngineString::replace(size_t, size_t, const char *, size_t);
