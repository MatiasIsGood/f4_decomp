// src/f4staging/f4blk_1414a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <cstring>
#include <string.h>
#include <intrin.h>

// @f4 0x1414a9140
namespace f4m_1414a9140 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1414a9140(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1414a9140

// @f4 0x1414a9240
namespace f4m_1414a9240 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1414a9240(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1414a9240

// @f4 0x1414a9270
namespace f4m_1414a9270 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_1414a9270
{
	BSFixedString kName;
	void* pB;
	void* pA;
	FUN_1414a9270(void* apA, const BSFixedString& aName, void* const& apB);
};

FUN_1414a9270::FUN_1414a9270(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_1414a9270

// @f4 0x1414a93b0
namespace f4m_1414a93b0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_1414a93b0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_1414a93b0

// @f4 0x1414a93e0
namespace f4m_1414a93e0 {
void FUN_141b10d00(void*);

void* FUN_1414a93e0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1414a93e0

// @f4 0x1414a9440
namespace f4m_1414a9440 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_1414a9440(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1414a9440

// @f4 0x1414a94a0
namespace f4m_1414a94a0 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_1414a9510(void* p);
extern "C" uint8_t DAT_142db9868[];

struct _1414a94a0_Derived;
extern "C" _1414a94a0_Derived* DAT_1438ccfd0;

struct _1414a94a0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1414a94a0_Base0() { FUN_141b6d0f0(this); }
};

struct _1414a94a0_Base1 {
    uint8_t pad[0x22980];
    _1414a94a0_Base1() { FUN_1414a9510(this); }
};

struct _1414a94a0_Base2 {
    uint64_t val;
};

struct _1414a94a0_Derived : public _1414a94a0_Base0, public _1414a94a0_Base1, public _1414a94a0_Base2 {
    // src: reasoned name
    _1414a94a0_Derived();
};

_1414a94a0_Derived::_1414a94a0_Derived() {
    _1414a94a0_Base2* b = (_1414a94a0_Base2*)((char*)this + 0x22a80);
    DAT_1438ccfd0 = b ? (_1414a94a0_Derived*)((char*)b - 0x22a80) : 0;
    vtbl = DAT_142db9868;
}
}   // namespace f4m_1414a94a0

// @f4 0x1414a9510
namespace f4m_1414a9510 {
class BSAnimationDBData;
class BShkbHkxDB {public:struct DBTraits {class ArgsType {public:bool* pLoadedToken;BSFixedString DBDataType;};};};
template<class T>struct BSTAtomicValue {T Value;BSTAtomicValue(T value):Value(value){}operator T()const{return Value;}};
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSTLocklessQueue {
template<class T,unsigned int N,unsigned int Flag>class __declspec(align(128)) PtrMultiProdCons {
 T* QueueA[N];
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueStart;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueFetched;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueEnd;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};
template<class Queue,class T,unsigned int N,unsigned int Flag>class ObjQueueBase {T ObjectA[N];Queue Queued,Free;};
template<class T,unsigned int N,unsigned int Flag>class ObjMultiProdCons:public ObjQueueBase<PtrMultiProdCons<T,N*2,Flag>,T,N,Flag> {};
}
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits {struct CArgs {typename T::ArgsType UserArgs;BSFixedString NameText;};};
template<class T,class Args>class Entry;
template<class E,class DB>class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count>struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits>class __declspec(align(128)) REntryCache {
public:
 // bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type.
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0){ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N>struct StreamerTraits;
template<class T,class Args,class DB,unsigned int N>struct StreamerTraits<RHandleType<Entry<T,Args>,DB>,N> {
 struct StreamRequest {unsigned __int64 KeyHigh,KeyLow;StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;unsigned __int64 ParentAndBlack;StreamRequest** ppTableSlot;Entry<T,Args>* pEntry;};
};
template<class Handle,unsigned int N>class Streamer;
template<class T,class Args,class DB,unsigned int N>class __declspec(align(128)) Streamer<RHandleType<Entry<T,Args>,DB>,N> {
 typedef typename StreamerTraits<RHandleType<Entry<T,Args>,DB>,N>::StreamRequest Request;
 Request* pTableA[N*2];
 BSTLocklessQueue::ObjMultiProdCons<Request,N,0> Queue;
 Args CArgsA[N];
 BSNonReentrantSpinLock SchedProtect;
 __declspec(align(64)) Request RescheduleSearchRequest;
 __declspec(align(128)) BSTAtomicValue<unsigned int> IDGen;
 Request* pRoot;Request* pLowest;Request* pTombstone;unsigned int TableActive;
public:Streamer();
};
template<class E>struct EntryQueue {BSNonReentrantSpinLock Lock;E* pHead;E** ppTail;EntryQueue():pHead(0),ppTail(&pHead){}};
template<class E,unsigned int N>struct EntryBucketQueue {EntryQueue<E> Buckets[N];volatile unsigned int uiStep;EntryBucketQueue(){uiStep=0;}~EntryBucketQueue();};
template<class Traits>struct EntryDBBase;
template<class T,class DB>struct __declspec(align(128)) EntryDBBase<EntryDBTraits<T,DB>>:EntryDBBaseUtil,T {
 typedef typename EntryDBTraits<T,DB>::CArgs Args;
 REntryCache<EntryCacheTraits<BSAnimationDBData*,Args,DAP,64>> ECache;
 Streamer<RHandleType<Entry<BSAnimationDBData*,Args>,DB>,1024> EStreamer;
 EntryBucketQueue<Entry<BSAnimationDBData*,Args>,32> ReleaseQueue;
protected:EntryDBBase();
};
// src: PC_PDB_2019 0x1414a9510
template<>EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>>::EntryDBBase() {}
static_assert(sizeof(Streamer<RHandleType<Entry<BSAnimationDBData*,EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,EntryDB<BShkbHkxDB::DBTraits>>,1024>)==140544,"Streamer layout");
static_assert(sizeof(EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>>)==141696,"Entry database layout");
}
}   // namespace f4m_1414a9510

// @f4 0x1414a9600
namespace f4m_1414a9600 {
void FUN_1414a9620(void* apThis);

void* FUN_1414a9600(void* apThis)
{
	FUN_1414a9620(apThis);
	return apThis;
}
}   // namespace f4m_1414a9600

// @f4 0x1414a9620
namespace f4m_1414a9620 {
struct _1414a9620_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1414a9620_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1414a9620_Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1414a9620_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_140003960(_1414a9620_Ring* r, _1414a9620_Entry* e);

struct LockFreeEntryMap_1414a9620 {
    _1414a9620_Entry entries[1024];
    _1414a9620_Ring ring1;
    _1414a9620_Ring ring2;

    LockFreeEntryMap_1414a9620();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap_1414a9620::LockFreeEntryMap_1414a9620() {
    for (int i = 0; i < 1024; ++i) {
        FUN_140003960(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1414a9620

// @f4 0x1414a9800
namespace f4m_1414a9800 {
// A 16 KB byte ring with its counters kept on separate 128-byte lines.
struct PaddedByteRing {
    PaddedByteRing();

    uint8_t buffer[0x4000];
    uint32_t writeHead;
    uint8_t pad4004[0x7c];
    uint32_t readHead;
    uint8_t pad4084[0x7c];
    uint32_t writeTail;
    uint8_t pad4104[0x7c];
    uint32_t readTail;
    uint8_t pad4184[0x7c];
};

// src: reasoned name (clears the ring buffer and its four cache-line padded counters)
PaddedByteRing::PaddedByteRing()
{
    memset(buffer, 0, sizeof(buffer));
    writeHead = 0;
    writeTail = 0;
    readHead = 0;
    readTail = 0;
}
}   // namespace f4m_1414a9800

// @f4 0x1414a9840
namespace f4m_1414a9840 {
struct Bucket;

struct TableLock
{
    volatile uint32_t state;

    TableLock() : state(0) {}

    TableLock& operator=(const TableLock& other)
    {
        state = other.state;

        return *this;
    }
};

struct BucketTable
{
    TableLock lock;
    Bucket** buckets;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t generation;
};

void* FUN_141b7db90(size_t size);

BucketTable* FUN_1414a9840(BucketTable* table)
{
    table->lock = TableLock();
    const uint32_t initialCapacity = 64;
    Bucket** buckets = static_cast<Bucket**>(FUN_141b7db90(initialCapacity * sizeof(Bucket*)));
    table->capacity = initialCapacity;
    table->count = 0;
    table->freeCount = 0;
    table->buckets = buckets;
    table->growth = 16;
    table->generation = 0;
    memset(buckets, 0, initialCapacity * sizeof(Bucket*));
    return table;
}
}   // namespace f4m_1414a9840

// @f4 0x1414a98e0
namespace f4m_1414a98e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4000];
    unsigned char m4000;
    uint8_t pad4001[0x1840f];
    unsigned char m1c410;
    uint8_t pad1c411[0x5fef];
    int m22400;
    uint8_t pad22404[0x3c];
    __int64 m22440;
    __int64 m22448;
    void* m22450;
    void* m22458;
    void* m22460;
    void* m22468;
    void* m22470;
    void* m22478;
    int m22480;
    uint8_t pad22484[0x4];
    void* m22488;
    void* m22490;
    void* m22498;
    int m224a0;
};

struct Object2
{
    void* m0;
};

extern "C" {
    extern unsigned char DAT_145adfad8[];
    extern unsigned char DAT_143827bcc[];
    void* memset(void*, int, uint64_t);
}

void FUN_1414a9620(void*);
void FUN_141b41ca0(void*);
void FUN_141b41d70(void*, void*);

void* FUN_1414a98e0(Object* apArg1)
{
    FUN_1414a9620((uint8_t*)apArg1 + 0x4000);
    int count = 0x3ff;
    Object2* cur = (Object2*)((uint8_t*)apArg1 + 0x1c410);
    uint64_t zero = 0;
    do
    {
        ((Object2*)((uint8_t*)cur - 0x10))->m0 = (void*)zero;
        FUN_141b41d70((uint8_t*)cur - 8, DAT_145adfad8);
        FUN_141b41ca0(cur);
        cur = (Object2*)((uint8_t*)cur + 0x18);
        --count;
    } while (count >= 0);

    apArg1->m22400 = (int)zero;
    (&apArg1->m22440)[0] = -1;
    (&apArg1->m22448)[0] = -1;
    apArg1->m22450 = (void*)zero;
    apArg1->m22458 = (void*)zero;
    apArg1->m22460 = (void*)zero;
    apArg1->m22468 = (void*)zero;
    apArg1->m22470 = (void*)zero;
    (&apArg1->m22478)[0] = (void*)zero;
    (&apArg1->m22480)[0] = (int)zero;
    apArg1->m22488 = (void*)zero;
    apArg1->m22498 = DAT_143827bcc;
    apArg1->m22490 = (void*)zero;
    apArg1->m224a0 = (int)zero;
    (*(void**)&apArg1->m22440) = (void*)zero;
    (*(void**)&apArg1->m22448) = (void*)zero;
    memset(apArg1, 0, 0x4000);
    return apArg1;
}
}   // namespace f4m_1414a98e0

// @f4 0x1414a9a50
namespace f4m_1414a9a50 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_141b41d70(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_1414a9a50(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_141b41d70(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_1414a9a50

// @f4 0x1414a9a90
namespace f4m_1414a9a90 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_1414a9a90(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    FUN_141b41d70((arg1 + 8), arg3 + 0x8);
    FUN_141b41d70(arg1 + 0x10, arg2);
    return arg1;
}
}   // namespace f4m_1414a9a90

// @f4 0x1414a9ad0
namespace f4m_1414a9ad0 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn FUN_141b41d70;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* FUN_1414a9ad0(RefPair* self, const RefPair* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_141b41d70((RefPtr*)&self->unk08, (const RefPtr*)&rhs->unk08);
    FUN_141b41d70((RefPtr*)&self->unk10, (const RefPtr*)&rhs->unk10);
    return self;
}
}   // namespace f4m_1414a9ad0

// @f4 0x1414a9b10
namespace f4m_1414a9b10 {
struct MoveNode {
    void* data;
    void* handle;
    uint32_t size;
};

void FUN_141b41e40(void* dst, void* src);

MoveNode* FUN_1414a9b10(MoveNode* dst, MoveNode* src) {
    dst->data = src->data;
    src->data = nullptr;
    FUN_141b41e40(&dst->handle, &src->handle);
    dst->size = src->size;
    src->size = 0xFFFFFFFFu;
    return dst;
}
}   // namespace f4m_1414a9b10

// @f4 0x1414a9b60
namespace f4m_1414a9b60 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_1414a9b60(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_1414a9b60

// @f4 0x1414a9bf0
namespace f4m_1414a9bf0 {
extern void* DAT_142db9c28;

struct RefCountedStream_1414a9bf0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    uint32_t unk08Data;                          
    uint32_t refCount;                           
    uint64_t unk10;                              
    uint64_t unk18;                              
    uint64_t unk20;                              
    uint64_t unk28;                              
};

struct StreamAdaptor_1414a9bf0
{
    void* vtable;                                
    uint32_t state;                              
    uint32_t unk0c;                              
    RefCountedStream_1414a9bf0* stream;          
    uint64_t unk18;                              
};

StreamAdaptor_1414a9bf0* FUN_1414a9bf0(StreamAdaptor_1414a9bf0* object, RefCountedStream_1414a9bf0** source)
{
    object->state = 0xffff0001;
    (&object->vtable)[0] = &DAT_142db9c28;

    object->stream = *source;
    RefCountedStream_1414a9bf0* stream = *source;

    if (stream != 0)
    {
        uint32_t observed = stream->refCount;
        uint32_t previous;
        uint32_t desired;
        do
        {
            previous = observed;
            desired = previous + 0x1000;
            observed = _InterlockedCompareExchange((long*)&stream->refCount, desired, previous);
        } while (observed != previous);
    }

    object->unk18 = 0;

    RefCountedStream_1414a9bf0* target = object->stream;
    for (;;)
    {
        uint32_t observed = target->refCount;
        uint32_t desired = observed | 0xe;
        if (_InterlockedCompareExchange((long*)&target->refCount, desired, observed) == observed)
            break;
    }

    target->unk08();

    return object;
}
}   // namespace f4m_1414a9bf0

// @f4 0x1414a9ce0
namespace f4m_1414a9ce0 {
// The QueuedFile base (vtable ??_7QueuedFile@@6B@ installed by its teardown FUN_141ca7c70): a reference-counted
// object at +0x48 and an owned allocation at +0x50 are the fields that teardown names.
class QueuedFile
{
public:
	virtual ~QueuedFile();

	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_object;   // 48
	void* m_buffer;   // 50
	void* m_unk58;
};

void FUN_141ca7c70(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by FUN_141b6d090.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by FUN_14054dfb0.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown FUN_141b10fc0 does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void FUN_14054dfb0(QueuedFileMember88* a_member, bool a_release);
void FUN_141b10fc0(QueuedFileMemberC0* a_member);
void FUN_141b6d090(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		FUN_14054dfb0(&m_member88, true);
		FUN_141b10fc0(&m_memberC0);
		FUN_141b6d090(&m_member60);
	}
};

class QueuedFile_1414a9ce0 : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void FUN_1414a9ce0();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void QueuedFile_1414a9ce0::FUN_1414a9ce0()
{
	m_parts.Teardown();
	FUN_141ca7c70(this);
}
}   // namespace f4m_1414a9ce0

// @f4 0x1414a9d30
namespace f4m_1414a9d30 {
void FUN_14054dfb0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1414a9d30(void* apArg1)
{
    FUN_14054dfb0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_1414a9d30

// @f4 0x1414a9d50
namespace f4m_1414a9d50 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void FUN_1414ab860(Object* object, bool flag);
void FUN_141b10fc0(uint8_t* field);

void FUN_1414a9d50(Object* object)
{
    FUN_1414ab860(object, true);
    FUN_141b10fc0(&object->unknown010);
}
}   // namespace f4m_1414a9d50

// @f4 0x1414a9d70
namespace f4m_1414a9d70 {
void FUN_1414ab920(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1414a9d70(void* apArg1)
{
    FUN_1414ab920(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1414a9d70

// @f4 0x1414a9e50
namespace f4m_1414a9e50 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_1414a9e50(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_1414a9e50

// @f4 0x1414a9fa0
namespace f4m_1414a9fa0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1414ac940(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1414a9fa0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1414ac940(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1414a9fa0
