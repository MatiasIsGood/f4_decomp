// src/f4staging/f4blk_141600000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x141609270
namespace f4m_141609270 {
struct BSAnimationGraphManager;

void FUN_141609290(BSAnimationGraphManager* self, void* data);

int FUN_141609270(BSAnimationGraphManager* self, char* data)
{
    FUN_141609290(self, data + 8);
    return false;
}
}   // namespace f4m_141609270

// @f4 0x141609290
namespace f4m_141609290 {
struct vc0 {
    virtual ~vc0() throw();
};

void FUN_1400244d0(__int64, int) throw();
unsigned int FUN_1416086a0(__int64, __int64) throw();
void FUN_14160d3c0(__int64, __int64) throw();

extern __declspec(thread) int DAT_146a8c9c0; struct Smc_DAT_146a8c9c0 { int saved; Smc_DAT_146a8c9c0(int c) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = c; } ~Smc_DAT_146a8c9c0() throw() { DAT_146a8c9c0 = saved; } }; inline void* operator new(unsigned __int64, void* p) throw() { return p; } struct Rf104Sp { void* p; Rf104Sp(void* q) throw() : p(q) { if (q) _InterlockedIncrement((long*)((char*)q + 8)); } ~Rf104Sp() throw() { void* q = p; if (q) { if (_InterlockedDecrement((long*)((char*)q + 8)) == 0) delete (vc0*)(q); } } }; struct Rf104El { unsigned __int64 s; Rf104El(const Rf104El& r) throw() { new (&s) Rf104Sp((void*)(r.s & ~(unsigned __int64)1)); s = r.s; } ~Rf104El() throw() { s &= ~(unsigned __int64)1; reinterpret_cast<Rf104Sp*>(&s)->~Rf104Sp(); } }; struct Rf104It { Rf104El* p; Rf104It(Rf104El* q) throw() : p(q) {} Rf104El& operator*() const throw() { return *p; } Rf104It& operator++() throw() { Rf104El** pp = &p; ++*pp; return *this; } bool operator!=(const Rf104It& o) const throw() { return p != o.p; } }; struct Rf104Arr { Rf104El* data; unsigned cap; unsigned pad; unsigned size; Rf104It begin() throw() { Rf104El* p = 0; if (size) p = data; return Rf104It(p); } Rf104It end() throw() { return Rf104It(size == 0 ? 0 : data + size); } }; struct U_v1061_141609290 { __int64 v; U_v1061_141609290() {} }; bool FUN_141609290(__int64 a0, __int64 a1)
{ bool r_ret1;
    struct { __int64 rz_v; } v1009;

    __int64 v1011;
    __int64 v1012;
    unsigned __int64 v1013;
    __int64 v_l72;
    ;
    __int64 v1028;
    bool v1029;





    unsigned int v1034;
    unsigned int v1035;

    __int64 v1037;



    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1049;
    __int64 v1060;
    __int64 v1062;
    __int64 v1063;

    U_v1061_141609290 v1061;
    struct { __int64 rz_v; } v1065;
    unsigned int v1066;
    ;
    __int64 v1068;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned int v1100;
    unsigned int v1101;





    unsigned int v1126;
    unsigned int v1127;
    unsigned int v1128;
    unsigned int v1131;
    



    int t18;
    __int64 t24;
    int v_w_rax;
    __int64 t28;
    int t30;


    __int64 t41;
    __int64 t45;
    int t47;
    v1009.rz_v = (__int64)((__int64)(a0) + (__int64)208);

    v1013 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a0));
    v1012 = (__int64)(v1009.rz_v);
    v_l72 = (__int64)(v1009.rz_v);
    FUN_1400244d0((__int64)(v1012), (int)((int)(v1013)));
    
    v1028 = (unsigned int)((unsigned int)0);
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
        v1034 = (unsigned int)((int)2496);
        v1035 = (unsigned int)((unsigned int)0);
        v1029 = false; for (Rf104El rf_e104 : *(Rf104Arr*)((char*)(v1011) + 88)) {
    
            v1037 = (__int64)(rf_e104.s);
    
    
    
    
    
    
    
            v1040 = (__int64)(rf_e104.s);
            v1041 = (__int64)(v1040);
    
            v1042 = (__int64)(v1041 & (__int64)(-2));
            if (v1042 != (__int64)0) {
                v1043 = (__int64)(((__int64)((__int64)(a1))));
                v1044 = (__int64)(v1042);
                v1049 = (int)FUN_1416086a0((__int64)(v1044), (__int64)(v1043));
                if (v1049 != (unsigned int)0) {
                    v1060 = (__int64)(rf_e104.s);
                    v1062 = (unsigned int)(v1034);
                    v1063 = (__int64)(v1060 & (__int64)(-2));
                    Smc_DAT_146a8c9c0 smc_v1064(115);
                    v1065.rz_v = (__int64)(v1063 + (__int64)200);
                    v1066 = (unsigned int)((unsigned int)0);
                    
                    v1068 = (__int64)(v1065.rz_v);
                    
                    v1029 = true;
                    FUN_1400244d0((__int64)(v1068), (int)((int)(v1066)));
                    v1082 = (unsigned int)(*(int*)((char*)(v1063) + 216));
                    if ((unsigned int)(v1082) < (unsigned int)*(int*)((char*)(v1063) + 80)) {
                        t18 = (int)((int)*(int*)((char*)(v1063) + 64) & (int)((-2147483647 - 1)));
                        v1083 = (t18 != (int)0) ? (__int64)(v1063 + (__int64)72) : (__int64)(*(__int64*)((char*)(v1063) + 72));
                        
                        
                        
                        v1084 = (__int64)(*(__int64*)((char*)(v1083) + (v1082)*8));
                        struct { } v_lh0; v1085 = (__int64)((__int64)&v_lh0);
                        v1086 = (__int64)(v1084 + (__int64)16);
                        FUN_14160d3c0((__int64)(v1086), (__int64)(v1085));
                    }
                    if (v1065.rz_v != (__int64)0) {
                        v1100 = (unsigned int)(*(int*)((char*)(v1065.rz_v) + 4));
                        v1101 = (unsigned int)(v1100 + (unsigned int)(-1));
                        if (v1101 == (unsigned int)0) {
                            *(int*)((char*)(v1065.rz_v)) = (int)(v1035);
                            _mm_mfence();
                            t24 = (__int64)((__int64)&*(int*)((char*)(v1065.rz_v) + 4));
                            v_w_rax = (int)_InterlockedCompareExchange((long*)(t24), (long)((int)(v1035)), (long)((int)(v1100)));
                            goto L1416093f0;
                        }
                        t28 = (__int64)((__int64)&*(int*)((char*)(v1065.rz_v) + 4));
                        t30 = (int)_InterlockedDecrement((long*)(t28));
                    }
                    L1416093f0:;
                    
                    std::atomic_signal_fence(std::memory_order_seq_cst); v1034 = (unsigned int)((int)2496);
                }
                v1040 = (__int64)(rf_e104.s);
            }
    
    
    
    
    
    
    
    
    
    
    

    
    
        }
        v1009.rz_v = (__int64)(v_l72);
        v1028 = (unsigned int)((unsigned int)0);
    
    if (v1009.rz_v != (__int64)0) {
        v1126 = (unsigned int)(*(int*)((char*)(v1009.rz_v) + 4));
        v1127 = (unsigned int)(v1126 + (unsigned int)(-1));
        if (v1127 == (unsigned int)0) {
            *(int*)((char*)(v1009.rz_v)) = (int)((unsigned int)(v1028));
            _mm_mfence();
            t41 = (__int64)((__int64)&*(int*)((char*)(v1009.rz_v) + 4));
            v_w_rax = (int)_InterlockedCompareExchange((long*)(t41), (long)((int)(v1028)), (long)((int)(v1126)));
            v1128 = (unsigned int)(v1029);
            { r_ret1 = v1029; goto L_ret1; }
        }
        t45 = (__int64)((__int64)&*(int*)((char*)(v1009.rz_v) + 4));
        t47 = (int)_InterlockedDecrement((long*)(t45));
    }
    v1131 = (unsigned int)(v1029);
    r_ret1 = v1029; L_ret1:; return r_ret1;
}
}   // namespace f4m_141609290

// @f4 0x1416094a0
namespace f4m_1416094a0 {
// Private stand-ins for types the shared headers do not define yet.
struct BSTObjectArenaScrapAlloc {
};
namespace AnimationGraphData {
struct WeightedClipData;
}
template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

struct BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BShkbAnimationGraph {
    friend class BSAnimationGraphManager;
    bool QueryAnimationsImpl(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA) const;
};

struct BSGraphSmallArray {
    uint32_t capacity;
    uint32_t pad;
    union {
        BShkbAnimationGraph* local[1];
        BShkbAnimationGraph** heap;
    } data;
    uint32_t size;

};

class BSAnimationGraphManager {
public:
    bool QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA, int aiGraphIndexToCheck) const;

    char sinkBase[16];
    char arrays0[48];
    BSGraphSmallArray spGraphA;
    char rest[112];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x1416094a0
bool BSAnimationGraphManager::QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA, int aiGraphIndexToCheck) const
{
    BSSpinLock* lock = const_cast<BSSpinLock*>(&slUpdateLock);
    lock->Lock();
    uint32_t index = aiGraphIndexToCheck;
    if (aiGraphIndexToCheck < 0)
        index = uiActiveGraph;
    bool result = false;
    if (index < spGraphA.size) {
        BShkbAnimationGraph* const* graphs;
        if (spGraphA.capacity & 0x80000000)
            graphs = spGraphA.data.local;
        else
            graphs = spGraphA.data.heap;
        BShkbAnimationGraph* graph = graphs[index];
        result = graph->QueryAnimationsImpl(afDeltaTime, arAnimationsA);
    }
    if (lock)
        lock->Unlock();
    return result;
}
}   // namespace f4m_1416094a0

// @f4 0x141609550
namespace f4m_141609550 {
 // src: PDB 1.10.155

struct BSIntrusiveRefCounted {
    long uiRefCount;
}; // src: PDB 1.10.155

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    template <class T> static void Release(T* ptr)
    {
        if (ptr && !_InterlockedDecrement(&ptr->uiRefCount))
            delete ptr;
    }
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        Policy::Acquire(rhs.pPtr);
    }
    ~BSTSmartPointer()
    {
        Policy::Release(pPtr);
    }
}; // src: PDB 1.10.155

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(const bool update);

    const BSFixedString ChannelName;
    unsigned int iValue;
}; // src: PDB 1.10.155

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> AnimationChannelPointer;

// src: PC_PDB_2019 0x141609690, ChannelFindFunctor
extern "C" bool FUN_141609690(AnimationChannelPointer channel, const BSFixedString& name);

template <class T>
struct BSTArrayConstIterator {
    const T* pCurrent;
    BSTArrayConstIterator(const T* ptr) : pCurrent(ptr) {}
}; // src: PDB 1.10.155

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T> {
    BSTArrayIterator(T* ptr) : BSTArrayConstIterator<T>(ptr) {}
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }
    bool operator!=(const BSTArrayIterator& rhs) const { return pCurrent != rhs.pCurrent; }
}; // src: PDB 1.10.155

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    BSTArrayIterator<T> begin() { return size == 0 ? nullptr : static_cast<T*>(data); }
    BSTArrayIterator<T> end() { return size == 0 ? nullptr : static_cast<T*>(data) + size; }

    template <class Key, class Predicate>
    int Find(const Key& key, Predicate predicate) const
    {
        int found = -1;
        for (unsigned int i = 0, n = size; i < n && found == -1; ++i) {
            if (predicate(static_cast<const T*>(data)[i], key))
                found = i;
        }
        return found;
    }
}; // src: PDB 1.10.155

struct BSAnimationGraphEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const T* event, void* source);
}; // src: PDB 1.10.155

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
    BSTArray<AnimationChannelPointer, BSTArrayHeapAllocator> spBoundChannelA;
    BSTArray<AnimationChannelPointer, BSTArrayHeapAllocator> spBumpedChannelA;

    void UpdateChannels();
}; // src: PDB 1.10.155

// src: PC_PDB_2019 0x141609550
void BSAnimationGraphManager::UpdateChannels()
{
    auto it = spBoundChannelA.begin();
    const auto end = spBoundChannelA.end();
    // Q14: Capture the iterator by reference so the update uses its current entry.
    for (; it != end; ++it) {
        [&]() {
            const BSAnimationGraphChannel* channel = (*it).pPtr;
            int found = spBumpedChannelA.Find(channel->ChannelName, FUN_141609690);
            (*it).pPtr->PollChannelUpdateImpl(found == -1);
        }();
    }
}
}   // namespace f4m_141609550

// @f4 0x141609670
namespace f4m_141609670 {
// src: RTTI
class IPostAnimationChannelUpdateFunctor
{
public:
    IPostAnimationChannelUpdateFunctor() {}
    virtual ~IPostAnimationChannelUpdateFunctor();

    void FUN_141609670();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IPostAnimationChannelUpdateFunctor::FUN_141609670()
{
    this->IPostAnimationChannelUpdateFunctor::IPostAnimationChannelUpdateFunctor();
}
}   // namespace f4m_141609670

// @f4 0x141609690
namespace f4m_141609690 {
// A reference-counted object whose first eight bytes after the count are an
// identity value.  src: reasoned name
struct RefObject
{
    virtual void DeleteThis(uint32_t uiFlags);  // slot 0
    volatile long m_iRefCount;                  // +0x08
    uint32_t m_uiPad0c;
    uint64_t m_uiIdentity;                      // +0x10
};

// Compares the held object's identity with the given value and drops the
// temporary reference.  src: reasoned name
bool FUN_141609690(RefObject** ppObject, const uint64_t* puiIdentity)
{
    RefObject* pObject = *ppObject;
    bool bMatch = pObject != 0 && pObject->m_uiIdentity == *puiIdentity;

    if (pObject != 0)
    {
        if (_InterlockedDecrement(&pObject->m_iRefCount) == 0)
            pObject->DeleteThis(1);
    }

    return bMatch;
}
}   // namespace f4m_141609690

// @f4 0x1416096e0
namespace f4m_1416096e0 {
extern "C" void* FUN_14160d760();
extern "C" void* FUN_14160d170(void* self, void* key);

extern "C" void FUN_1416096e0(void* self, void* arg)
{
    void* obj = FUN_14160d760();
    void* found = FUN_14160d170(obj, self);
    if (found != nullptr) {
        void** vtable = *reinterpret_cast<void***>(found);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(found, arg);
    }
}
}   // namespace f4m_1416096e0

// @f4 0x141609730
namespace f4m_141609730 {
// src: reasoned layout: the visited object keeps the target list at +0x10
struct Holder_141609730 {
    void* unk00;   // 00
    void* unk08;   // 08
    char list[8];  // 10
};

void FUN_14160d3c0(void* list, void** result);

// src: reasoned; runs FUN_14160d3c0 on the list of the object the second argument points to; always returns 1. Name unknown.
int FUN_141609730(void* unused, Holder_141609730** item)
{
    void* result;
    FUN_14160d3c0((*item)->list, &result);
    return 1;
}
}   // namespace f4m_141609730

// @f4 0x141609760
namespace f4m_141609760 {
// src: reasoned layout: the visited object keeps the target list at +0x10
struct Holder_141609760 {
    void* unk00;   // 00
    void* unk08;   // 08
    char list[8];  // 10
};

void FUN_14160d3c0(void* list, void** result);

// src: reasoned; runs FUN_14160d3c0 on the list of the object the first argument points to; always returns 1. Name unknown.
int FUN_141609760(Holder_141609760** item)
{
    void* result;
    FUN_14160d3c0((*item)->list, &result);
    return 1;
}
}   // namespace f4m_141609760

// @f4 0x1416097b0
namespace f4m_1416097b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1416097b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416097b0

// @f4 0x141609840
namespace f4m_141609840 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141609840 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141609840 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141609840* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141609840* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141609840(void* context, Entry141609840** item)
{
    EntryManager141609840* manager = DAT_1438ccfd0;
    Entry141609840* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141609840

// @f4 0x141609890
namespace f4m_141609890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141609890(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141609890

// @f4 0x141609c50
namespace f4m_141609c50 {
struct BSTTupleBSFixedStringBSFixedString;  // BSTTuple<BSFixedString,BSFixedString>
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSScrapArrayAllocator>
struct BSTTupleBSFixedStringBSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSTTupleBSFixedStringBSFixedStringArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
    }
}
}   // namespace f4m_141609c50

// @f4 0x141609c90
namespace f4m_141609c90 {
// The same machine code as AllocateSufficient<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>(BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>&,uint) (0x1410146f0); the declarations below are named after that copy's types.

struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void FUN_141609c90(BSTTupleBhkCollisionQueryResultHandleFloatArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
    }
}
}   // namespace f4m_141609c90

// @f4 0x141609de0
namespace f4m_141609de0 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
private:
    const char* data;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141609de0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<const BSTTuple<BSFixedString, BSFixedString>&>(
    unsigned, unsigned, const BSTTuple<BSFixedString, BSFixedString>&);
}   // namespace f4m_141609de0

// @f4 0x141609e40
namespace f4m_141609e40 {
struct BSFixedString;

void FUN_141b41d70(BSFixedString* string, const BSFixedString* other) throw();

// Interned engine string.
struct BSFixedString
{
    const char* data;

    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, &other); }
};

// Two interned strings.
struct NamePair
{
    BSFixedString first;   // 0x00
    BSFixedString second;  // 0x08
};

// Storage of a name-pair array.
struct NamePairArray
{
    NamePair* data;

    void FUN_141609e40(uint32_t index, uint32_t count, const NamePair& value);
};

// Copy-constructs count elements from value, starting at index.
void NamePairArray::FUN_141609e40(uint32_t index, uint32_t count, const NamePair& value)
{
    NamePair* item = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (item) NamePair(value);
        ++item;
    }
}
}   // namespace f4m_141609e40

// @f4 0x141609fd0
namespace f4m_141609fd0 {
// src: PDB 1.10.155 (class, IncRef and DecRef, uiRefCount at +0)
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// src: PDB 1.10.155 (class, the virtual destructor slot; the reference count sits at +8, behind the vptr)
class BShkbAnimationGraph : public BSIntrusiveRefCounted
{
public:
    virtual ~BShkbAnimationGraph();
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template: the constructors, the destructor, the assignment, the
// dereference, GetPtr and pPtr)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    const T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

class ScrapHeap;

// src: PDB 1.10.155 (base, the size, 0x8, and pScrapHeap)
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
};

// src: PDB 1.10.155 (members, Initialize, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union over the core, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template: QSize, operator[], Add, SetSize, InitialReserve and QAllocSize
// over the shared array base; Add and SetSize are the game's out-of-line copies)
template <class T, class TArrayAlloc>
class BSTArray : protected TArrayAlloc, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int Add(const T& arItem);
    bool SetSize(unsigned int auiSize);

    bool InitialReserve(unsigned int auiCount)
    {
        const unsigned int uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TArrayAlloc>(this), uiCapacity, auiCount, sizeof(T));
    }
};

// The page-list storage and iteration of an object arena: pages of N items chained at
// pNext. Written as a base subobject (the allocator base sits at +0 of the arena, these
// fields at +8); the recorded arena layout has the same fields at the same offsets.
template <class T, unsigned int PageItemCount>
class BSTObjectArenaBase
{
public:
    struct Page
    {
        T aItems[PageItemCount];
        Page* pNext;
    };

    class Iterator
    {
    public:
        Iterator(const T* apCurrPos, const Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->aItems + PageItemCount)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrPos; }
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        const T* pCurrPos;
        const Page* pCurrPage;
    };

    Iterator end() const
    {
        const T* pCurrPos = pCurrAddPos;
        if (pCurr && pCurrPos >= pCurr->aItems + PageItemCount && pCurr->pNext)
            pCurrPos = pCurr->pNext->aItems;
        return Iterator(pCurrPos, 0);
    }
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;        // +08
    Page** ppTail;      // +10
    Page* pCurr;        // +18
    Page* pAvail;       // +20
    T* pCurrAddPos;     // +28
    T* pCurrHeadPos;    // +30
    unsigned int Size;  // +38
};

template <class T, class TArenaAlloc, unsigned int PageItemCount>
class BSTObjectArena : protected TArenaAlloc, public BSTObjectArenaBase<T, PageItemCount>
{
public:
    template <class TDestAlloc>
    bool CopyTo(BSTArray<T, TDestAlloc>& arDestArray) const;
};

// src: PDB 1.10.155 0x141609fd0 (function and parameter names). Written as the explicit
// specialization; the primary member template above stays declared only.
template <>
template <>
bool BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph>, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<BSTSmartPointer<BShkbAnimationGraph>, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false; // Q14: holds the result across both paths, kept for the bytes (665 B with it, 665 B without it using early returns, but then the allocator-functor construction at the grow call differs; the PDB lists no such local)
    if (arDestArray.QSize() >= Size)
    {
        unsigned int uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.InitialReserve(Size))
    {
        unsigned int uiIndex = 0;
        const unsigned int uiDestSize = arDestArray.QSize();
        for (auto& rItem : *this)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = rItem;
            else
                arDestArray.Add(rItem);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141609fd0
