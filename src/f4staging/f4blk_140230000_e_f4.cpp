// src/f4staging/f4blk_140230000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14023e5a0
namespace f4m_14023e5a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 1 allocates a block, slot 2 frees one.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hknpCollector : public hkBaseObject {
public:
    char m_collector[0x18];
};

class hknpAnyHitCollector : public hknpCollector {
public:
    char m_hit[0x70];
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

struct BSTObjectArenaScrapAlloc {
};

template <class T, class Allocator, uint32_t N>
class BSTObjectArena {
public:
    BSTObjectArena();
    ~BSTObjectArena();

    char m_arena[0x40];
};

class hknpBSWorld;

namespace Workshop {

    // src: PC_PDB_2019 (layout from pack)
    class hknpWorkshopIntersectCollector : public hknpAnyHitCollector {
    public:
        void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }

        BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> IgnoreBodyA;
        const hknpBSWorld* pPhysicsWorld;
        bool bSinkable;
        bool IgnoreSplineIntersections;
    };

}

template <class T>
T* Create() { return new T; }

template Workshop::hknpWorkshopIntersectCollector* Create<Workshop::hknpWorkshopIntersectCollector>();
}   // namespace f4m_14023e5a0
