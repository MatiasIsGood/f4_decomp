#include "f4_common.h"
#include <atomic>

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call(void);
}

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ade50[];

enum BNetError : __int64  // src: PDB 1.10.155
{
    BNET_ERROR_CLIENT = 0,
};

void FUN_1425c34b0(__int64, BNetError, const void*);
void* FUN_142577070(void*, __int64);
void FUN_142576b30(void*, __int64);
int FUN_14259c010(BNetError);
void* FUN_142936c62(void*, int, const void*, const void*, int);

// A callable whose target is dispatched through the third vftable slot.  src: PDB 1.10.155
struct VerifyFunction
{
    void* impl;

    operator bool() const { return impl != nullptr; }

    void operator()(int* result, __int64* ids) const
    {
        if (impl == nullptr)
            std::_Xbad_function_call();
        void** vtable = *(void***)impl;
        ((void(__fastcall*)(void*, int*, __int64*))vtable[2])(impl, result, ids);
    }
};

// src: PDB 1.10.155
struct VerifyRequest
{
    char pad[0x58];
    VerifyFunction callback;
};

// BSPlatform::BSBNetAccountManager  // src: PDB 1.10.155
struct AccountManager
{
    void* parent;

    // BSPlatform::BSBNetAccountManager::OnVerifyFingerprint  // src: PDB 1.10.155
    void FUN_1425b6df0(__int64 operationId, bool result, BNetError errorCode, const void* httpResponse);
};

void AccountManager::FUN_1425b6df0(__int64 operationId, bool result, BNetError errorCode, const void* httpResponse)
{
    FUN_1425c34b0(operationId, errorCode, httpResponse);

    void* request = FUN_142577070(this->parent, operationId);
    if (request != nullptr)
    {
        int bnetResult = 0;  // BNET_SUCCESS
        VerifyRequest* verifyRequest = (VerifyRequest*)FUN_142936c62(request, 0, DAT_1438adda0, DAT_1438ade50, bnetResult);
        if (verifyRequest != nullptr)
        {
            if (!result || errorCode != 0)
                bnetResult = FUN_14259c010(errorCode);

            if (verifyRequest->callback)
            {
                __int64 ids[1];
                std::atomic_signal_fence(std::memory_order_seq_cst);
                __int64 t2 = operationId;
                ids[0] = t2;
                int resultSlot = bnetResult;
                verifyRequest->callback(&resultSlot, ids);
            }
        }
        FUN_142576b30(this->parent, operationId);
    }
}
