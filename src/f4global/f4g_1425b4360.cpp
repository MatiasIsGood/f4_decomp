#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>

extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void* pool, unsigned* initState);
void* FUN_141b0efd0(void* pool, size_t size, unsigned int alignment, bool clear);

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

inline void operator delete(void* ptr)
{
    (void)ptr;
}

namespace BSPlatform
{
enum BNetResult
{
    BNET_UNKNOWN_ERROR = 4,
    BNETRESULT_FAILURE = 7
};

class BSBethesdaPlatform
{
    friend class BSBNetAccountManager;
    BNetResult FlushRequest(uint64_t requestId);
};

class BSBNetAccountManager
{
public:
    BNetResult LinkXboxOne();
    bool IsLoggedIn(bool checkEntitlements) const;

private:
    void DAT_1425b7480(BNetResult result, uint64_t requestId, BNetResult* outResult);
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    void* upUser;
};
}

typedef std::function<void(BSPlatform::BNetResult, uint64_t)> LinkCallback;

inline void UseCallback(LinkCallback callback)
{
    (void)callback;
}

// src: PC_PDB_2019 0x1425b4360
BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::LinkXboxOne()
{
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    if (IsLoggedIn(false))
    {
        UseCallback(std::bind(&BSBNetAccountManager::DAT_1425b7480, this,
                              std::placeholders::_1, std::placeholders::_2, &eresult));

        pParent->FlushRequest(0xffffffffffffffffULL);
        return eresult;
    }
    return BNETRESULT_FAILURE;
}
