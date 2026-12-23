// src/f4staging/f4blk_1421f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1421ff070
namespace f4m_1421ff070 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForFrame
// src: PC_PDB_2019 0x1421ff070
namespace Scaleform {

void FUN_14203f5b0(void* pmutex);
void FUN_142040300(void* pmutex);
void FUN_142040470(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { FUN_14203f5b0(pMutex); }
        ~Locker() { FUN_142040300(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    Mutex& GetMutex() { return mMutex; }
    void WaitForNotify() { FUN_142040470(&WC, &mMutex, (unsigned)-1); }

private:
    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForFrame(unsigned frame);
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        unsigned                LoadingFrame;
        char                    pad1[8];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForFrame(unsigned frame)
{
    if (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
    {
        Mutex::Locker lock(&pFrameUpdate->GetMutex());
        while (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
            pFrameUpdate->WaitForNotify();
    }
}

}
}
}   // namespace f4m_1421ff070

// @f4 0x1421ff130
namespace f4m_1421ff130 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForLoadFinish
// src: PC_PDB_2019 0x1421ff130
namespace Scaleform {

void FUN_14203f5b0(void* pmutex);
void FUN_142040300(void* pmutex);
void FUN_142040470(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { FUN_14203f5b0(pMutex); }
        ~Locker() { FUN_142040300(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    void WaitForLoadFinished()
    {
        Mutex::Locker lock(&mMutex);
        while (!IsLoadFinished())
            WaitForNotify();
    }
private:
    bool IsLoadFinished() const { return LoadFinished; }
    void WaitForNotify() { FUN_142040470(&WC, &mMutex, (unsigned)-1); }

    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForLoadFinish();
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        char                    pad1[16];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForLoadFinish()
{
    if (LoadState <= LS_LoadingFrames)
    {
        pFrameUpdate->WaitForLoadFinished();
    }
}

}
}
}   // namespace f4m_1421ff130

// @f4 0x1421ff1d0
namespace f4m_1421ff1d0 {
// src: PC_PDB_2019 0x1421ff1d0
namespace Scaleform {

class Mutex
{
public:
    char pad[0x28];
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

class WaitCondition
{
public:
    void* pad;
    bool Wait(Mutex* pmutex, unsigned int delay = 0xFFFFFFFF);
};

namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        char pad[0xe4];
        int LoadState;
        int pad2;
        bool LoadingCanceled;
        void WaitForLoadFinish();
    };
    char pad[0x40];
    LoadTaskData* pData;
};

struct BindWait_1421ff1d0
{
    char pad[0x10];
    Mutex BindingFrameLock;
    WaitCondition BindingFrameCond;
    bool BindingFinished;
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        char pad[0x18];
        MovieDataDef* pDataDef;
        char pad2[0xc8];
        BindWait_1421ff1d0* pWait;
    };
    void* vtbl;
    char pad[0x30];
    BindTaskData* pBindData;

    void WaitForLoadFinish(bool cancel) const;
};

void MovieDefImpl::WaitForLoadFinish(bool cancel) const
{
    MovieDataDef* pdataDef = pBindData->pDataDef;
    if (cancel)
    {
        MovieDataDef::LoadTaskData* pld = pdataDef->pData;
        if (pld->LoadState <= 1)
            pld->LoadingCanceled = true;
    }
    pdataDef->pData->WaitForLoadFinish();
    BindWait_1421ff1d0* pw = pBindData->pWait;
    Mutex::Locker lock(&pw->BindingFrameLock);
    while (!pw->BindingFinished)
        pw->BindingFrameCond.Wait(&pw->BindingFrameLock);
}

}
}
}   // namespace f4m_1421ff1d0

// @f4 0x1421ff260
namespace f4m_1421ff260 {
namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    bool Wait(Mutex* pMutex, unsigned int timeout);

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void WaitForLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421ff260
void Scaleform::GFx::LoadUpdateSync::WaitForLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    while (!LoadFinished)
        WC.Wait(&mMutex, 0xFFFFFFFFu);
}
}   // namespace f4m_1421ff260

// @f4 0x1421ffa50
namespace f4m_1421ffa50 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ffa50
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421ffa50
