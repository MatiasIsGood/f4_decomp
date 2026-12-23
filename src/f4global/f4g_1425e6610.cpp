#include "f4_common.h"
#include <functional>
#include <memory>

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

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

// The game's array delete goes to the memory manager.
inline void operator delete[](void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// src: PC_PDB_2019 (DynamicMemoryManagementPol)
struct DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>, reduced)
template <class CharT, int MaxLen, class MemoryPolicy>
class BSStringT
{
public:
    ~BSStringT()
    {
        CharT* pOld = pString;
        if (pOld)
        {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }

    CharT* pString;         // 00
    unsigned short sLen;    // 08
    unsigned short sMaxLen; // 0a
};

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
};

namespace BSPlatform
{
enum BNetResult
{
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequestBase, reduced: its destructor is not inlined here)
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    void* kObserver[5];         // 08 bnet::_impl::Observer<Observable<AsyncOperation, BNetError>>
    const char* sName;          // 30 BSFixedString
    uint64_t uiRequestID;       // 38
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequest<Callback>)
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    Callback kCallback;         // 40
};

// src: PC_PDB_2019 (BSPlatform::BSDownloadRequest)
class __declspec(novtable) BSDownloadRequest : public BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char*)> >
{
public:
    virtual ~BSDownloadRequest();

    std::unique_ptr<unsigned char[]> upBuffer;                       // 60
    unsigned __int64 uiBufferSize;                                   // 68
    unsigned __int64 uiDownloadSize;                                 // 70
    std::unique_ptr<BSStorage> upStorageOut;                         // 78
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;       // 80
};

// src: PC_PDB_2019 0x1425e6610
BSDownloadRequest::~BSDownloadRequest()
{
}
}   // namespace BSPlatform
