#include "f4_common.h"
#include <intrin.h>

extern const void* const DAT_142d8f498;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void* FUN_141b0e470(void* pool);
extern "C" void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_311cc0 {
    ThreadScrapSTLAllocator_311cc0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct TopicInfoEventArguments {
    uint8_t pad00[0x28];
    volatile long refCount;
};

struct TopicInfoEventArgumentsFuncImpl {
    const void* vtable;
    TopicInfoEventArguments* capture0;
    uint8_t capture1;
    uint8_t pad11[7];
    void* capture2;
    ThreadScrapSTLAllocator_311cc0 allocator;
};

namespace std {

struct _Nil {};

template <class _Callable, int _Nx>
struct _Callable_obj {
    _Callable _Obj;
};

template <class _Callable, class _Alloc, class _Rx, class _Arg0, class _Arg1, class _Arg2, class _Arg3, class _Arg4, class _Arg5, class _Arg6>
class _Func_impl {
public:
    // src: PC_PDB_2019 0x141311cc0
    _Func_impl* _Move(void* _Where);
};

}

// src: PC_PDB_2019 0x141311cc0
std::_Func_impl<std::_Callable_obj<int, 0>, ThreadScrapSTLAllocator_311cc0, bool, void*, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>*
std::_Func_impl<std::_Callable_obj<int, 0>, ThreadScrapSTLAllocator_311cc0, bool, void*, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Move(void* _Where)
{
    ThreadScrapSTLAllocator_311cc0 allocator;
    TopicInfoEventArgumentsFuncImpl* copy = static_cast<TopicInfoEventArgumentsFuncImpl*>(_Where);
    if (!copy) {
        copy = static_cast<TopicInfoEventArgumentsFuncImpl*>(allocator.allocate(sizeof(TopicInfoEventArgumentsFuncImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f498;
        TopicInfoEventArguments* capture0 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture0;
        copy->capture0 = capture0;
        capture0 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture0;
        if (capture0) {
            _InterlockedIncrement(&capture0->refCount);
        }
        copy->capture0 = capture0;
        copy->capture1 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture1;
        copy->capture2 = ((TopicInfoEventArgumentsFuncImpl*)this)->capture2;
    }
    return (std::_Func_impl<std::_Callable_obj<int, 0>, ThreadScrapSTLAllocator_311cc0, bool, void*, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>*)copy;
}
