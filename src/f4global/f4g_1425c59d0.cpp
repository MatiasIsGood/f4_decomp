#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>

extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<int>(size), 0, 0);
}

class DynamicMemoryManagementPol;
template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item);
};

namespace BSPlatform
{
    class BSCreation;

    enum BNetResult
    {
        RequestRejected = 2,
        RequestIncomplete = 4,
        LoginRequired = 7
    };

    class BSBethesdaPlatform
    {
    public:
        uint8_t pad0[0xa];
        bool initialized;
    };

    class BSBNetAccountManager;

    typedef BSTArray<BSCreation> CreationArray;
    typedef std::_Func_base<void, BNetResult, uint64_t, const CreationArray&> ErasedCreationsHandler;

    extern const void* DAT_143048b78[];

    struct FeaturedCreationsCapture
    {
        FeaturedCreationsCapture(BNetResult& result, CreationArray& creationsOut)
            : result(result), creationsOut(creationsOut)
        {
        }

        BNetResult& result;
        CreationArray& creationsOut;
    };

    struct FeaturedCreationsHandler
    {
        explicit FeaturedCreationsHandler(FeaturedCreationsCapture captured)
            : vtable(DAT_143048b78), captured(captured)
        {
        }

        const void* vtable;
        FeaturedCreationsCapture captured;
        std::allocator<ErasedCreationsHandler> allocator;
    };

    typedef std::function<void(BNetResult, uint64_t, const CreationArray&)> CreationsCallback;

    class BSCreationClubManager
    {
    public:
        BNetResult FUN_1425c59d0(CreationArray& arCreationsOut);

    private:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > CachedCategories;
    };
}

bool FUN_1425b28d0(const void*, bool);
uint64_t FUN_1425c5b10(void*, BSPlatform::CreationsCallback);
int FUN_142577120(void*, uint64_t);
void FUN_140b5b210(void*);

namespace std
{
    template <>
    template <>
    inline void _Func_class<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::CreationArray&>::_Reset(
        BSPlatform::FeaturedCreationsCapture&& capture)
    {
        typedef BSPlatform::FeaturedCreationsHandler Handler;
        std::allocator<Handler> allocator;
        Handler* handler = allocator.allocate(1);
        allocator.construct(handler, std::move(capture));
        _Set(reinterpret_cast<BSPlatform::ErasedCreationsHandler*>(handler));
    }
}

BSPlatform::BNetResult BSPlatform::BSCreationClubManager::FUN_1425c59d0(CreationArray& arCreationsOut)
{
    static const size_t creationSize = 0x108;
    BNetResult eresult = RequestIncomplete;

    auto* creation = static_cast<unsigned char*>(arCreationsOut.data);
    if (creation)
    {
        const uint32_t size = arCreationsOut.size;
        if (size != 0)
        {
            size_t count = size;
            do
            {
                FUN_140b5b210(creation);
                creation += creationSize;
            } while (--count != 0);
        }

        arCreationsOut.Deallocate();
        arCreationsOut.size = 0;
    }

    if (pParent && pParent->initialized && pAccountManager && FUN_1425b28d0(pAccountManager, true))
    {
        const uint64_t request = FUN_1425c5b10(this, FeaturedCreationsCapture(eresult, arCreationsOut));
        if (request != uint64_t(-1))
        {
            FUN_142577120(pParent, request);
            return eresult;
        }
        return RequestRejected;
    }

    return LoginRequired;
}
