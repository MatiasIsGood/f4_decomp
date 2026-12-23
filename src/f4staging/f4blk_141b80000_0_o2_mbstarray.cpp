// src/f4staging/f4blk_141b80000_0_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141b80c00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141b80c00 {
#define BSTARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    void* pData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw()
    {
        if (Allocator::data)
        {
            Clear();
            Allocator::Deallocate();
            size = 0;
        }
    }

    void Clear() throw()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(Allocator::data);
        for (uint32_t i = 0; i < uiCount; ++i, ++pItem)
            pItem->~T();
    }
};

extern void* DAT_145c07ec0;   // the GlobalPaths singleton

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>: the singleton base; forgets the instance)
template <class T>
struct BSTSingletonSDM
{
    ~BSTSingletonSDM() throw() { DAT_145c07ec0 = 0; }

    bool bInitialized;   // 0x10 in GlobalPaths (name assumed)
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::Location: unmounted when destroyed while mounted)
    class Location
    {
    public:
        virtual ~Location() throw() { Unmount(); }
        virtual void DoMount();
        virtual void DoUnmount();

        // Unmounts the location when it is mounted.
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }

        bool bMounted;   // 0x08
    };

    namespace
    {
        // src: PC_PDB_2019 (BSResource::`anonymous namespace'::GlobalPaths in BSResource.cpp; the search paths at 0x18, names assumed)
        class GlobalPaths : public Location, public BSTSingletonSDM<GlobalPaths>
        {
        public:
            virtual ~GlobalPaths() throw();
            virtual void DoUnmount();

            BSTArray<BSFixedString> Paths;   // 0x18
        };

        // Nothing of its own: the paths are destroyed, the singleton forgotten and the location unmounted by the members and bases.
        // src: PC_PDB_2019 0x141b80c00
        GlobalPaths::~GlobalPaths() throw()
        {
        }
    }
}
}   // namespace f4m_141b80c00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
