// src/f4staging/f4blk_1401d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401d1480
namespace f4m_1401d1480 {
// src: PC_PDB_2019 0x1401d1480 (std::deque<Json::Reader::ErrorInfo>::~deque, Shared/Misc/GlobalFunc.cpp)
// The game's STL calls msvcp110's _Container_base12 members through the DLL import, so the reduced std::deque
// below stands in for <deque>.

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

namespace Json
{
    class Reader
    {
    public:
        class ErrorInfo;
    };
}

namespace std
{
    struct _Container_proxy;

    // src: STL <xutility> (VS2012), the msvcp110 export
    struct _Container_base12
    {
        __declspec(dllimport) ~_Container_base12();
        __declspec(dllimport) void _Orphan_all();

        _Container_proxy* _Myproxy;
    };

    // src: STL <xmemory0> (VS2012), reduced; the game's global operator delete goes to the MemoryManager
    template <class T>
    class allocator
    {
    public:
        template <class U>
        struct rebind
        {
            typedef allocator<U> other;
        };

        allocator() {}
        template <class U>
        allocator(const allocator<U>&) {}

        void deallocate(T* p, size_t) { MemoryManager::GetSingleton().Deallocate(p, false); }
        void destroy(T*) {}
    };

    // src: STL <deque> (VS2012), reduced
    template <class T, class Alloc>
    class _Deque_alloc : public _Container_base12
    {
    public:
        ~_Deque_alloc() { _Free_proxy(); }

        void _Free_proxy()
        {
            typename Alloc::template rebind<_Container_proxy>::other _Alproxy;
            this->_Orphan_all();
            _Alproxy.destroy(this->_Myproxy);
            _Alproxy.deallocate(this->_Myproxy, 1);
            this->_Myproxy = 0;
        }

        T** _Map;
        size_t _Mapsize;
        size_t _Myoff;
        size_t _Mysize;
    };

    template <class T, class Alloc>
    class deque : public _Deque_alloc<T, Alloc>
    {
    public:
        ~deque() { _Tidy(); }

    protected:
        void _Tidy();
    };

    template deque<Json::Reader::ErrorInfo, allocator<Json::Reader::ErrorInfo> >::~deque();
}
}   // namespace f4m_1401d1480
