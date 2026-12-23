// src/f4staging/f4blk_1407a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1407ad1e0
namespace f4m_1407ad1e0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407ad1e0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407ad1e0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407ad1e0* pLeft;
    StreamRequest_1407ad1e0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407ad1e0** ppSlot;
    Entry_1407ad1e0* pEntry;

    inline StreamRequest_1407ad1e0* GetRight() { return pRight; }
    inline StreamRequest_1407ad1e0* GetParent() { return (StreamRequest_1407ad1e0*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_1407ad1e0* GetLeft() { return pLeft; }
};

struct LightLock_1407ad1e0 {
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

struct AutoLightLock_1407ad1e0 {
    LightLock_1407ad1e0* pLock;
    explicit AutoLightLock_1407ad1e0(LightLock_1407ad1e0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407ad1e0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_1407ad1e0 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool FUN_1407ac220(void* streamer, BSResource::StreamRequest_1407ad1e0** appDeadHead) throw();
extern BSResource::StreamRequest_1407ad1e0* FUN_1407ad750(void* streamer, BSResource::StreamRequest_1407ad1e0** appDeadHead) throw();
extern BSResource::Entry_1407ad1e0* FUN_1407ab9b0(void* streamer, BSResource::StreamRequest_1407ad1e0* pReq, BSResource::CArgs_1407ad1e0* apArgs);
extern void FUN_1407ae0d0(BSResource::StreamRequest_1407ad1e0* pReq);
extern void FUN_1407adfc0(void* streamer, BSResource::StreamRequest_1407ad1e0*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_1407ad1e0 {
    uint8_t pad00[0x14400];
    LightLock_1407ad1e0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407ad1e0* pBestNode;
    StreamRequest_1407ad1e0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407ad1e0* PopBestRequest(CArgs_1407ad1e0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407ad1e0
Entry_1407ad1e0* Streamer_1407ad1e0::PopBestRequest(CArgs_1407ad1e0* apArgs) {
    Entry_1407ad1e0* pResult = 0;
    StreamRequest_1407ad1e0* pDeadHead = 0;

    FUN_1407ac220(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407ad1e0 guard(kLock);
            StreamRequest_1407ad1e0* pReq = FUN_1407ad750(this, &pDeadHead);
            if (pReq) {
                pResult = FUN_1407ab9b0(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_1407ad1e0* cur = pReq;
                    StreamRequest_1407ad1e0* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407ad1e0* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1407ae0d0(pReq);
                StreamRequest_1407ad1e0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407ad1e0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407ac220(this, &pDeadHead));

    FUN_1407adfc0(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407ad1e0

// @f4 0x1407ad370
namespace f4m_1407ad370 {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

class BGSTerrainNode;
class BGSDistantObjectBlock;
class NiTexture;

template <class T>
class NiPointer;

namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs : public DBTraitsType::ArgsType
        {
            BSFixedString name;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        Streamer<typename Traits::Handle_t, 512> EStreamer;  // 0x100
    };
}

namespace BSTextureDB
{
    struct DBTraits
    {
        typedef NiPointer<NiTexture> Value_t;

        class ArgsType;
    };
}

namespace BGSBtoDB
{
    typedef BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::Handle_t
        TextureHandle;

    struct DBTraits
    {
        typedef BGSDistantObjectBlock* Value_t;

        class ArgsType
        {
        public:
            ArgsType() : pNode(0), iCellX(0), iCellY(0) {}
            // src: PC_PDB_2019 0x1407ab0e0
            ~ArgsType();

            BGSTerrainNode* pNode;
            int iCellX;
            int iCellY;
            TextureHandle Diffuse;
            TextureHandle Normal;
            TextureHandle Specular;
        };

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
    };
}

// src: PC_PDB_2019 0x1407ad370
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace f4m_1407ad370

// @f4 0x1407ad590
namespace f4m_1407ad590 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407ad590 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407ad590 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407ad590* pLeft;
    StreamRequest_1407ad590* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407ad590** ppSlot;
    Entry_1407ad590* pEntry;

    inline StreamRequest_1407ad590* GetRight() { return pRight; }
    inline StreamRequest_1407ad590* GetParent() { return (StreamRequest_1407ad590*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_1407ad590* GetLeft() { return pLeft; }
};

struct LightLock_1407ad590 {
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

struct AutoLightLock_1407ad590 {
    LightLock_1407ad590* pLock;
    explicit AutoLightLock_1407ad590(LightLock_1407ad590& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407ad590() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_1407ad590 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool FUN_1407ac220(void* streamer, BSResource::StreamRequest_1407ad590** appDeadHead) throw();
extern BSResource::StreamRequest_1407ad590* FUN_1407ad750(void* streamer, BSResource::StreamRequest_1407ad590** appDeadHead) throw();
extern BSResource::Entry_1407ad590* FUN_1407ab9b0(void* streamer, BSResource::StreamRequest_1407ad590* pReq, BSResource::CArgs_1407ad590* apArgs);
extern void FUN_1407ae0d0(BSResource::StreamRequest_1407ad590* pReq);
extern void FUN_1407adfc0(void* streamer, BSResource::StreamRequest_1407ad590*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_1407ad590 {
    uint8_t pad00[0x14400];
    LightLock_1407ad590 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407ad590* pBestNode;
    StreamRequest_1407ad590* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407ad590* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407ad590* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407ad590
Entry_1407ad590* Streamer_1407ad590::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407ad590* apArgs) {
    Entry_1407ad590* pResult = 0;
    StreamRequest_1407ad590* pDeadHead = 0;

    FUN_1407ac220(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407ad590 guard(kLock);
            StreamRequest_1407ad590* pReq = FUN_1407ad750(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = FUN_1407ab9b0(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_1407ad590* cur = pReq;
                    StreamRequest_1407ad590* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407ad590* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1407ae0d0(pReq);
                StreamRequest_1407ad590** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407ad590* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407ac220(this, &pDeadHead));

    FUN_1407adfc0(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407ad590

// @f4 0x1407ad8c0
namespace f4m_1407ad8c0 {
class NiObject : public NiRefObject
{
};

class NiTexture : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer()
        : m_pObject(0)
    {
    }

    NiPointer(T* pObject)
    {
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407ad8c0
NiTexture* BGSBtoDB::DBTraits::ArgsType::QDiffuse() const
{
    return Diffuse.QReady() ? Diffuse.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace f4m_1407ad8c0

// @f4 0x1407ada20
namespace f4m_1407ada20 {
class NiObject : public NiRefObject
{
};

class NiTexture : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer()
        : m_pObject(0)
    {
    }

    NiPointer(T* pObject)
    {
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;
            NiTexture* QNormal() const;
            NiTexture* QSpecular() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407ada20
NiTexture* BGSBtoDB::DBTraits::ArgsType::QNormal() const
{
    return Normal.QReady() ? Normal.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace f4m_1407ada20

// @f4 0x1407adbb0
namespace f4m_1407adbb0 {
class NiObject : public NiRefObject
{
};

class NiTexture : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer()
        : m_pObject(0)
    {
    }

    NiPointer(T* pObject)
    {
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;
            NiTexture* QNormal() const;
            NiTexture* QSpecular() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407adbb0
NiTexture* BGSBtoDB::DBTraits::ArgsType::QSpecular() const
{
    return Specular.QReady() ? Specular.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace f4m_1407adbb0

// @f4 0x1407adf00
namespace f4m_1407adf00 {
class BGSDistantObjectBlock;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBtoDB { struct DBTraits { struct ArgsType { uint8_t unk00[0x28]; ~ArgsType(); }; }; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBtoDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBtoDB::DBTraits> {
public:
    uint8_t unk00[0x14700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* DAT_145a077c8;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_145a077c8;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSBtoDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1407adf00
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_1407adf00

// @f4 0x1407adfc0
namespace f4m_1407adfc0 {
class BGSDistantObjectBlock;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBtoDB { struct DBTraits { struct ArgsType { uint8_t unk00[0x28]; ~ArgsType(); }; }; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBtoDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBtoDB::DBTraits> {
public:
    uint8_t unk00[0x14700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* DAT_145a077c8;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_145a077c8;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSBtoDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407adfc0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1407adfc0
