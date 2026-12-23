#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x1425b31a0
// BSPlatform::BSBNetAccountManager::LoginPS4 (BSPlatform/BSBNetAccountManager.cpp): drops the current user, starts
// the PS4 login with a callback that stores its result, flushes the request and returns that result
// (6 when the platform is not ready).

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game's global operator new (src: PC_PDB_2019, MemoryManager.h)
inline void* operator new(size_t aSize)
{
    return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
}

namespace bnet
{
    class User;

    // src: PC_PDB_2019 (bnet::UniquePtr<T>): owned pointer with its free function
    template <class T>
    class UniquePtr
    {
    public:
        void reset()
        {
            if (m_deleter)
                m_deleter(m_ptr);
            m_ptr = 0;
        }

        T* m_ptr;                       // 00
        void (*m_deleter)(T*);          // 08
    };
}

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult, reduced)
    enum BNetResult
    {
        BNET_RESULT_PENDING = 4,
        BNET_RESULT_NOT_INITIALIZED = 6
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    private:
        friend class BSBNetAccountManager;
        BNetResult FlushRequest(unsigned __int64 auiRequestID);

        char cUnknown00[0xa];
    public:
        bool bInitialized;              // 0a
    };

    // src: PC_PDB_2019 (BSPlatform::BSBNetAccountManager, reduced)
    class BSBNetAccountManager
    {
    public:
        BNetResult LoginPS4();
        unsigned __int64 LoginPS4Async(std::function<void(BNetResult, unsigned __int64)> aCallback);

    private:
        // the login request's completion callback (stores the result)
        void FUN_1425b7450(BNetResult aeResult, unsigned __int64 auiRequestID, BNetResult* apResult);

        BSBethesdaPlatform* pParent;            // 00
        int iEntitlementsProductId;             // 08
        bnet::UniquePtr<bnet::User> upUser;     // 10
    };
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::LoginPS4()
{
    BNetResult eresult = BNET_RESULT_PENDING;
    upUser.reset();
    if (pParent && pParent->bInitialized)
    {
        unsigned __int64 uiRequestID = LoginPS4Async(
            std::bind(&BSBNetAccountManager::FUN_1425b7450, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uiRequestID);
        return eresult;
    }
    return BNET_RESULT_NOT_INITIALIZED;
}
