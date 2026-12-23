#include <map>

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
void FUN_141b0f2e0(MemoryManager *, void *, bool);

template <class T> class RequestAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef RequestAllocator<U> other; };
    RequestAllocator() {}
    template <class U> RequestAllocator(const RequestAllocator<U> &) {}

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

// src: the platform request registry inserts a request ID and a polymorphic request object.
namespace BSPlatform { class BSAsyncRequestBase; }
typedef unsigned __int64 RequestID;
typedef BSPlatform::BSAsyncRequestBase *Request;
typedef std::pair<const RequestID, Request> RequestEntry;
typedef std::map<RequestID, Request, std::less<RequestID>, RequestAllocator<RequestEntry> >::_Mybase RequestTree;
template RequestTree::iterator RequestTree::_Insert_at<RequestEntry &, RequestTree::_Nodeptr>(
    bool, RequestTree::_Nodeptr, RequestEntry &, RequestTree::_Nodeptr);
