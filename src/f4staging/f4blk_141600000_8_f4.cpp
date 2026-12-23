// src/f4staging/f4blk_141600000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141608880
namespace f4m_141608880 {
class BSFixedString;
extern void FUN_141b41e60(BSFixedString* self) throw();

class BSFixedString {
public:
    ~BSFixedString() { FUN_141b41e60(this); }
private:
    const char* data;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();

    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

extern void FUN_141b10d00(BSTArrayBase* self) throw();
extern void FUN_141b10fc0(BSTArrayBase* self) throw();
extern bool FUN_141b10d50(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    BSScrapArray(unsigned int auiReserve) {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (allocator.data) {
            T* items = static_cast<T*>(allocator.data);
            const uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    T* GetData() { return (flags & 0x80000000) ? reinterpret_cast<T*>(&data) : static_cast<T*>(data); }
    T& operator[](unsigned int i) { return GetData()[i]; }

    uint32_t flags;
    void* data;
    BSTArrayBase base;
};

struct BSAnimationGraphEvent;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() throw();
};

template <class Event> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* pSink) throw();
    void UnregisterSink(BSTEventSink<Event>* pSink) throw();
};

class BSAnimationGraphManager;
class BShkbAnimationGraph {
    friend class BSAnimationGraphManager;
    bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue) throw();
    bool ActivateImpl() throw();
    void BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw();
public:
    char pad0[0x68];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspGraphToCacheFor) throw();
    char pad[0x40];
};

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool SetActiveGraph(unsigned int auiGraphID);

    char spBoundChannelA[0x18];
    char spBumpedChannelA[0x18];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> spGraphA;
    char spSubManagersA[0x18];
    char EventQueueA[0x18];
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x141608880
bool BSAnimationGraphManager::SetActiveGraph(unsigned int auiGraphID)
{
    BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > eventQueueA(32);
    const uint32_t uiOldGraph = uiActiveGraph;
    bool bResult = false;
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        if (auiGraphID < spGraphA.base.size) {
            bResult = true;
            spGraphA[uiActiveGraph]->DeactivateImpl(&eventQueueA);
            spGraphA[uiActiveGraph]->eventSource.UnregisterSink(this);
            spGraphA[auiGraphID]->eventSource.RegisterSink(this);
            spGraphA[auiGraphID]->ActivateImpl();
            VariableCache.SetAnimationGraph(spGraphA[auiGraphID]);
            uiActiveGraph = auiGraphID;
        }
    }
    spGraphA[uiOldGraph]->BroadcastQueuedEventsImpl(eventQueueA);
    return bResult;
}
}   // namespace f4m_141608880

// @f4 0x141608e00
namespace f4m_141608e00 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Stream_1608e00 {
    virtual void v0();
    virtual void v8();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60(uint32_t* pSize);
    virtual void v68();
    virtual void v70(uint64_t* pVal);
};

struct Obj_1608e00 {
    uint8_t unk00[0x40];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" void* __fastcall FUN_1416269a0(void* item);
extern "C" uint64_t __fastcall FUN_141b41fe0(void* p);
extern "C" uint8_t __fastcall FUN_141622430(void* item, Stream_1608e00* s, uint8_t flag);

uint8_t __fastcall target_141608e00(Obj_1608e00* self, Stream_1608e00* s, uint8_t flag) {
    uint8_t ok = 1;
    LockGuard guard(&self->lock);
    uint32_t sz = self->size;
    s->v60(&sz);
    for (uint32_t i = 0; i < self->size; ++i) {
        uint64_t val = FUN_141b41fe0(FUN_1416269a0(self->at(i)));
        s->v70(&val);
        if (FUN_141622430(self->at(i), s, flag) && ok) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
}   // namespace f4m_141608e00

// @f4 0x141608f50
namespace f4m_141608f50 {
// src: PC_PDB_2019 0x141608f50

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    const char* pData;
};

class IAnimationStreamRead
{
public:
    virtual ~IAnimationStreamRead();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual void Vf38();
    virtual void Vf40();
    virtual void Vf48();
    virtual void Vf50();
    virtual void Vf58();
    virtual void Vf60();
    virtual void ReadUInt(unsigned int& aruiValue);  // +0x68
    virtual void Vf70();
    virtual void ReadString(BSFixedString& arValue); // +0x78
};

class BSAnimationGraphLoadScrapper
{
public:
    virtual ~BSAnimationGraphLoadScrapper();
    virtual bool Load(IAnimationStreamRead& arReadFrom) const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key kKey;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0xe0 - 0x20];
    Entry* pEntries;                  // +E0
};

typedef BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, BSTSingletonImplicit> GraphLoadScrapperFactory;

class BShkbAnimationGraph
{
public:
    const BSFixedString& FUN_1416269a0() const;
private:
    friend class BSAnimationGraphManager;
    bool LoadImpl(IAnimationStreamRead& arReadFrom);
};

class BSAnimationGraphChannel
{
public:
    virtual ~BSAnimationGraphChannel();
    virtual void Vf08();
    virtual void Vf10();
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* pItem;
};

template <class T>
struct PointerArray
{
    typedef BSTArrayIterator<T*> iterator;
    iterator begin() { return iterator(!uiSize ? 0 : pData); }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    T** pData;                 // +0x00
    unsigned int uiCapacity;   // +0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

template <class T>
struct SmallPointerArray
{
    T* operator[](unsigned int auiIndex) const
    {
        T* const* ppData = (uiFlags & 0x80000000) ? reinterpret_cast<T* const*>(&pHeap) : pHeap;
        return ppData[auiIndex];
    }

    unsigned int uiFlags;      // +0x00
    unsigned int uiPad04;
    T** pHeap;                 // +0x08 (or the local element)
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

class BSAnimationGraphManager
{
public:
    bool Load(IAnimationStreamRead& arReadFrom);

    void* pVtbl;                                          // +0x00
    unsigned int uiRefCount;                              // +0x08
    unsigned int uiPad0c;
    PointerArray<BSAnimationGraphChannel> spBoundChannelA;   // +0x10
    char pad28[0x40 - 0x28];
    SmallPointerArray<BShkbAnimationGraph> spGraphA;        // +0x40
    char pad58[0xc8 - 0x58];
    BSSpinLock slUpdateLock;                              // +0xc8
};

bool BSAnimationGraphManager::Load(IAnimationStreamRead& arReadFrom)
{
    bool bResult = true;
    unsigned int uinumGraphToLoad = 0;
    arReadFrom.ReadUInt(uinumGraphToLoad);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (unsigned int i = 0; i < uinumGraphToLoad; ++i) {
        const bool bSameGraphs = uinumGraphToLoad == spGraphA.uiSize;
        BSFixedString graphType;
        arReadFrom.ReadString(graphType);
        if (bSameGraphs && graphType == spGraphA[i]->FUN_1416269a0()) {
            if (spGraphA[i]->LoadImpl(arReadFrom) && bResult)
                bResult = true;
            else
                bResult = false;
        }
        else {
            const GraphLoadScrapperFactory::Entry* pEntry = BSTSingletonImplicit<GraphLoadScrapperFactory>::QInstance().Find(graphType);
            if (pEntry) {
                const BSAnimationGraphLoadScrapper* pScrapper = pEntry->pValue;
                if (pScrapper)
                    pScrapper->Load(arReadFrom);
            }
            bResult = false;
        }
    }
    for (PointerArray<BSAnimationGraphChannel>::iterator it = spBoundChannelA.begin(), itEnd = spBoundChannelA.end(); it != itEnd; ++it)
        (*it)->Vf10();
    return bResult;
}
}   // namespace f4m_141608f50
