// src/f4staging/f4blk_141c90000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c9b050
namespace f4m_141c9b050 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

template <class T> class NiPointer { public: T* m_pObject; };
class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        bool unk08;
        uint8_t unk09[7];
        BSFixedString name;
        __forceinline CArgs() : unk00(0), unk08(true) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<NiPointer<NiTexture>, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSTextureDB::DBTraits>>, 1024> streamer;
    uint8_t unk101[140800 - 0x101];
    EntryBucketQueue<EntryT, 64> loadQueue;

    void EmptyLoadQueue_141c9b050();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>>::EmptyLoadQueue_141c9b050() {
    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_141c9b050

// @f4 0x141c9b4f0
namespace f4m_141c9b4f0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141c9b4f0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141c9b4f0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141c9b4f0* pLeft;
    StreamRequest_141c9b4f0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141c9b4f0** ppSlot;
    Entry_141c9b4f0* pEntry;
};

struct LightLock_141c9b4f0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_141c9b4f0 {
    LightLock_141c9b4f0* pLock;
    explicit AutoLightLock_141c9b4f0(LightLock_141c9b4f0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141c9b4f0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141c9b4f0 {
    const char* pData;
    BSFixedString_141c9b4f0& operator=(const BSFixedString_141c9b4f0& rhs);
};

struct CArgs_141c9b4f0 {
    uint32_t f0;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    BSFixedString_141c9b4f0 str;
};

} // namespace BSResource

extern bool FUN_1400edff0(void* streamer, BSResource::StreamRequest_141c9b4f0** appDeadHead);
extern BSResource::StreamRequest_141c9b4f0* FUN_141c9b9e0(void* streamer, BSResource::StreamRequest_141c9b4f0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_1400f2640(BSResource::StreamRequest_141c9b4f0* pReq);
extern void FUN_1400f2120(void* streamer, BSResource::StreamRequest_141c9b4f0*& arpDeadHead);

inline BSResource::BSFixedString_141c9b4f0& BSResource::BSFixedString_141c9b4f0::operator=(const BSResource::BSFixedString_141c9b4f0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141c9b4f0 {
    uint8_t pad00[0x4000];
    StreamRequest_141c9b4f0 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_141c9b4f0 aArgs[1024];
    LightLock_141c9b4f0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141c9b4f0* pBestNode;
    StreamRequest_141c9b4f0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141c9b4f0* PopBestRequest(CArgs_141c9b4f0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c9b4f0
Entry_141c9b4f0* Streamer_141c9b4f0::PopBestRequest(CArgs_141c9b4f0* apArgs) {
    Entry_141c9b4f0* pResult = 0;
    StreamRequest_141c9b4f0* pDeadHead = 0;

    FUN_1400edff0(this, &pDeadHead);
    do {
        {
            AutoLightLock_141c9b4f0 guard(kLock);
            StreamRequest_141c9b4f0* pReq = FUN_141c9b9e0(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141c9b4f0* right = pReq->pRight;
                    StreamRequest_141c9b4f0* cur = pReq;
                    StreamRequest_141c9b4f0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141c9b4f0* parent = (StreamRequest_141c9b4f0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141c9b4f0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1400f2640(pReq);
                StreamRequest_141c9b4f0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141c9b4f0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1400edff0(this, &pDeadHead));

    FUN_1400f2120(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141c9b4f0

// @f4 0x141c9b6d0
namespace f4m_141c9b6d0 {
// Finds the entries registered under id in the list at +0x100 and offers each to FUN_1400ef830 until one is taken.
// Returns whether any entry was found.

// src: symbol map (destructor bound at 0x141b41e60)
class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

void FUN_141b41ca0(BSFixedString* string);   // empty-string constructor (placeholder until shared)

struct SearchState
{
    SearchState() : current(NULL), first(true) { FUN_141b41ca0(&name); }

    void* current;         // 00
    bool first;            // 08
    BSFixedString name;    // 10
};

void* FUN_141c9b7c0(void* list, uint32_t id, SearchState* state);

class Owner141c9b6d0
{
public:
    bool FUN_1400ef830(void* entry, SearchState* state, bool flag);
    bool FUN_141c9b6d0(uint32_t id, bool flag);

    char pad[0x100];
    char list[8];          // 100
};

bool Owner141c9b6d0::FUN_141c9b6d0(uint32_t id, bool flag)
{
    SearchState state;
    void* entry = FUN_141c9b7c0(list, id, &state);
    bool found = entry != NULL;
    if (found && !FUN_1400ef830(entry, &state, flag))
    {
        while ((entry = FUN_141c9b7c0(list, id, &state)) != NULL)
        {
            if (FUN_1400ef830(entry, &state, flag))
                break;
        }
    }
    return found;
}
}   // namespace f4m_141c9b6d0
