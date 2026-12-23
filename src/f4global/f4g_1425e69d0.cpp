#include "f4_common.h"
#include "MemoryManager.h"
#include <memory>
#include <functional>

extern char DAT_1438cc980[];                                  // MemoryManager::cbuffer (PC_PDB_2019 data name)
extern unsigned int DAT_1438cce00;                            // MemoryManager::uiinitFence
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence); // MemoryManager::UpdateInitState

inline MemoryManager& QMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

inline void __cdecl operator delete(void* apMemory) throw() { QMemoryManager().Deallocate(apMemory, false); }
inline void __cdecl operator delete[](void* apMemory) throw() { QMemoryManager().Deallocate(apMemory, false); }

class BSStorage
{
public:
    virtual ~BSStorage();
};

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK
    };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
        uint64_t uiUnk20;
        uint64_t uiUnk28;
        uint64_t uiUnk30;
        uint64_t uiUnk38;
    };

    template <class T_Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequest();

        T_Callback fCallback;  // 0x40
    };

    class BSUploadRequest : public BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >
    {
    public:
        void* FUN_1425e69d0(unsigned int auiFlags);

        std::unique_ptr<BSStorage> upSource;               // 0x60
        unsigned __int64 uiUploadDataSize;                 // 0x68
        std::unique_ptr<unsigned char[]> upChunkBuffer;    // 0x70
        unsigned __int64 uiCurrentChunkSize;               // 0x78
        unsigned __int64 uiTotalChunks;                    // 0x80
        unsigned __int64 uiTotalBytesUploaded;             // 0x88
        unsigned __int64 uiTotalChunksUploaded;            // 0x90
    };
}

// src: PC_PDB_2019 0x1425e69d0
// Q14: BSPlatform::BSUploadRequest::`scalar deleting destructor' (compiler-generated), written by hand
void* BSPlatform::BSUploadRequest::FUN_1425e69d0(unsigned int auiFlags)
{
    this->BSUploadRequest::~BSUploadRequest();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
