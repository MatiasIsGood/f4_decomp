#include "f4_common.h"
#include <functional>

class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

namespace BSScript { class Variable; }

template <class T>
class BSScrapArray;

// STL allocator drawing from the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;

    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() throw() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    pointer allocate(size_type count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return (pointer)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), count * sizeof(T), __alignof(T));
    }
    void deallocate(pointer p, size_type count);
    void destroy(pointer p) { p->~T(); }
    ~BSTThreadScrapSTLAllocator() throw() {}
};

// Stand-in for the argument's copyable state (a refcounted reference plus one more field).
class RefrHandleArgumentData_FUN_1412c5870
{
public:
    RefrHandleArgumentData_FUN_1412c5870(const RefrHandleArgumentData_FUN_1412c5870& other);

    void* refr;
    uint64_t extra;
};

namespace GameScript
{
    class SingleObjectRefrHandleArgument : public RefrHandleArgumentData_FUN_1412c5870
    {
    public:
        bool operator()(BSScrapArray<BSScript::Variable>& args);
    };
}

typedef std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument, false>,
                       BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
    SingleObjectRefrHandleArgumentFuncImpl;

// _Copy (slot 0) is its own function (0x1413109e0) with the same body; FUN_141311c30 is _Move (slot 1).
template <>
std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>* SingleObjectRefrHandleArgumentFuncImpl::_Copy(void* where);

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ScriptArgumentFunction;

// The scrap-allocated std::function built from this argument.
template ScriptArgumentFunction::function(GameScript::SingleObjectRefrHandleArgument,
                                          const BSTThreadScrapSTLAllocator<void>&);
