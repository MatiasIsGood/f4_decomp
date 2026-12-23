#include <map>

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
void FUN_141b0f2e0(MemoryManager *, void *, bool);

template <class T> class ProfileAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef ProfileAllocator<U> other; };
    ProfileAllocator() {}
    template <class U> ProfileAllocator(const ProfileAllocator<U> &) {}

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

// src: profiling scope names map to accumulated double-precision times.
typedef const char *ProfileName;
typedef std::pair<const ProfileName, double> ProfileTime;
typedef std::map<ProfileName, double, std::less<ProfileName>, ProfileAllocator<ProfileTime> >::_Mybase ProfileTree;
template ProfileTree::iterator ProfileTree::_Insert_at<ProfileTime &, ProfileTree::_Nodeptr>(
    bool, ProfileTree::_Nodeptr, ProfileTime &, ProfileTree::_Nodeptr);
