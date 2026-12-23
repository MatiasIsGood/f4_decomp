// src/f4staging/f4blk_140660000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14066f120
namespace f4m_14066f120 {
void FUN_14066f160(void* apThis);

void* FUN_14066f120(void* apThis)
{
	FUN_14066f160(apThis);
	return apThis;
}
}   // namespace f4m_14066f120

// @f4 0x14066f140
namespace f4m_14066f140 {
void FUN_14066f340(void* apThis);

void* FUN_14066f140(void* apThis)
{
	FUN_14066f340(apThis);
	return apThis;
}
}   // namespace f4m_14066f140

// @f4 0x14066f160
namespace f4m_14066f160 {
struct _14066f160_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _14066f160_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _14066f160_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _14066f160_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_140672060(_14066f160_Ring* r, _14066f160_Entry* e);

struct LockFreeEntryMap_14066f160 {
    _14066f160_Entry entries[512];
    _14066f160_Ring ring1;
    _14066f160_Ring ring2;

    LockFreeEntryMap_14066f160();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_14066f160::LockFreeEntryMap_14066f160() {
    for (int i = 0; i < 512; ++i) {
        FUN_140672060(&ring2, &entries[i]);
    }
}
}   // namespace f4m_14066f160

// @f4 0x14066f340
namespace f4m_14066f340 {
struct _14066f340_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _14066f340_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _14066f340_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _14066f340_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_1400ed160(_14066f340_Ring* r, _14066f340_Entry* e);

struct LockFreeEntryMap_14066f340 {
    _14066f340_Entry entries[512];
    _14066f340_Ring ring1;
    _14066f340_Ring ring2;

    LockFreeEntryMap_14066f340();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_14066f340::LockFreeEntryMap_14066f340() {
    for (int i = 0; i < 512; ++i) {
        FUN_1400ed160(&ring2, &entries[i]);
    }
}
}   // namespace f4m_14066f340

// @f4 0x14066f520
namespace f4m_14066f520 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* FUN_14066f520();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_14066f520()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace f4m_14066f520

// @f4 0x14066f560
namespace f4m_14066f560 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* FUN_14066f560();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_14066f560()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace f4m_14066f560

// @f4 0x14066f5a0
namespace f4m_14066f5a0 {
// addr: 0x14066f5a0
// src: public symbol (BSResource::REntryCache constructor, DAP allocator, 64 buckets)

void* FUN_141b7db90(uint32_t size);

// src: reasoned name
struct AtomicValue_14066f5a0
{
    AtomicValue_14066f5a0(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_14066f5a0& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// src: reasoned name
struct EntryCache_14066f5a0
{
    EntryCache_14066f5a0* FUN_14066f5a0();

    AtomicValue_14066f5a0 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

EntryCache_14066f5a0* EntryCache_14066f5a0::FUN_14066f5a0()
{
    lock = AtomicValue_14066f5a0(0);
    void* mem = FUN_141b7db90(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    reserved = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace f4m_14066f5a0

// @f4 0x14066f600
namespace f4m_14066f600 {
void* FUN_141b7db90(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable14066f600 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable14066f600();
};

SlotTable14066f600::SlotTable14066f600()
    : counter(CounterInit(0))
{
    slots = (void**)FUN_141b7db90(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_14066f600

// @f4 0x14066f6b0
namespace f4m_14066f6b0 {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObj; };
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits { struct ArgsType { uint8_t unk00; __forceinline ArgsType() : unk00(0) {} }; }; } }
class LockFreeEntryMap_14066f160 { public: uint8_t unk00[0xc400]; LockFreeEntryMap_14066f160(); };

extern "C" uint8_t DAT_1437335a0[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::FG::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};



template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];

    LockFreeEntryMap_14066f160 Queue;
    TargetArgs CArgsA[N];

    BSNonReentrantSpinLock SchedProtect;
    uint8_t unkLockPad[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unkIDPad;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x14066f6b0
template <>
BSResource::Streamer<BSResource::TargetHandle, 512>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(DAT_1437335a0))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace f4m_14066f6b0

// @f4 0x14066f7a0
namespace f4m_14066f7a0 {
// addr: 0x14066f7a0
// src: PC_PDB_2019 0x14066f7a0
// src: public symbol name, PC_PDB_2019 0x14066f7a0

extern "C" void FUN_141b41ca0(void* p);
extern "C" void FUN_14066f340(void* p);

// BSFixedString
struct FixedString_14066f7a0
{
    FixedString_14066f7a0() { FUN_141b41ca0(this); }

    void* data;
};

// BSTLocklessQueue::ObjMultiProdCons
struct RequestQueue_14066f7a0
{
    RequestQueue_14066f7a0() { FUN_14066f340(this); }

    uint8_t storage[0xc400];
};

extern uint32_t DAT_14373359c;

// BSResource::ID plus location
struct StreamerEntry_14066f7a0
{
    StreamerEntry_14066f7a0() : uiFile(0), usExt(0), ucFlags(0) {}

    FixedString_14066f7a0 strDir;    // 0x00
    uint32_t uiFile;         // 0x08
    uint16_t usExt;          // 0x0c
    uint8_t ucFlags;         // 0x0e
    FixedString_14066f7a0 strName;   // 0x10
};

struct SpinLock_14066f7a0
{
    SpinLock_14066f7a0() : uiLock(0) {}

    uint32_t uiLock;
    uint8_t pad[0x3c];
};

struct StreamerNode_14066f7a0
{
    StreamerNode_14066f7a0() : p00(0), p08(0), p10(0), p18(0), p20(0), p28(0), ui30(0) {}

    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    uint32_t ui30;
};

// BSResource::Streamer
struct Streamer_14066f7a0
{
    Streamer_14066f7a0();

    uint8_t aBuffer[0x2000];                 // 0x00000
    RequestQueue_14066f7a0 queue;            // 0x02000
    StreamerEntry_14066f7a0 aEntries[512];   // 0x0e400
    SpinLock_14066f7a0 schedLock;            // 0x11400
    int64_t iHead;                           // 0x11440
    int64_t iTail;                           // 0x11448
    StreamerNode_14066f7a0 node;             // 0x11450
    void* volatile pFirst;                   // 0x11488
    void* pLast;                             // 0x11490
    uint32_t* pName;                         // 0x11498
    uint32_t uiCount;                        // 0x114a0
};

Streamer_14066f7a0::Streamer_14066f7a0() : iHead(-1), iTail(-1), pFirst(0), pLast(0), pName(&DAT_14373359c), uiCount(0)
{
    iHead = 0;
    iTail = 0;
    memset(aBuffer, 0, sizeof(aBuffer));
}
}   // namespace f4m_14066f7a0

// @f4 0x14066fa20
namespace f4m_14066fa20 {
extern "C" void FUN_141b41d70(void* self, void* other);

struct Cls_14066fa20 {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
};

extern "C" Cls_14066fa20* FUN_14066fa20(Cls_14066fa20* self, Cls_14066fa20* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    self->unk0e = other->unk0e;
    return self;
}
}   // namespace f4m_14066fa20

// @f4 0x14066fa60
namespace f4m_14066fa60 {
uint64_t FUN_141b41d70(uint64_t);

uint64_t FUN_14066fa60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3);
    *reinterpret_cast<uint8_t*>((arg1 + 8) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    FUN_141b41d70((arg1 + 8));
    return arg1;
}
}   // namespace f4m_14066fa60

// @f4 0x14066fa90
namespace f4m_14066fa90 {
struct RefPtr {
    void* pointee;
};

void FUN_141b41d70(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* FUN_14066fa90(FlaggedHolder* self, const FlaggedHolder* rhs)
{
    self->flag = rhs->flag;
    FUN_141b41d70(&self->ref, &rhs->ref);
    return self;
}
}   // namespace f4m_14066fa90

// @f4 0x14066fac0
namespace f4m_14066fac0 {
extern "C" {
    void FUN_141b41ca0(void* param);
}

void* FUN_14066fac0(void* self) {
    ((uint8_t*)self)[0] = 0;
    FUN_141b41ca0((uint8_t*)self + 8);
    return self;
}
}   // namespace f4m_14066fac0

// @f4 0x14066fae0
namespace f4m_14066fae0 {
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_14066fae0 {
    uint8_t unk00[8];
    uint32_t f08;
    uint8_t f0c;
    uint8_t f0d;
    uint8_t f0e;
    uint8_t unk0f;
    uint8_t unk10[8];
};

extern "C" Cls_14066fae0* FUN_14066fae0(Cls_14066fae0* self, void* src, Cls_14066fae0* other)
{
    FUN_141b41d70(self, other);
    self->f08 = other->f08;
    self->f0c = other->f0c;
    self->f0d = other->f0d;
    self->f0e = other->f0e;
    FUN_141b41d70(&self->unk10, src);
    return self;
}
}   // namespace f4m_14066fae0

// @f4 0x14066fb40
namespace f4m_14066fb40 {
extern "C" void FUN_141b41d70(void* self, void* other);

struct Cls_14066fb40 {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint64_t unk10;
};

extern "C" Cls_14066fb40* FUN_14066fb40(Cls_14066fb40* self, Cls_14066fb40* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    self->unk0e = other->unk0e;
    FUN_141b41d70(&self->unk10, &other->unk10);
    return self;
}
}   // namespace f4m_14066fb40

// @f4 0x14066fb90
namespace f4m_14066fb90 {
// addr: 0x14066fb90
// src: public symbols, FanFgFileDataS::FanFgFileDataS

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct FanFgVecF_14066fb90 : public std::_Container_base0 {
    float* _Myfirst;
    float* _Mylast;
    float* _Myend;
    FanFgVecF_14066fb90() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear()
    {
        _Orphan_all();
        _Mylast = _Myfirst;
    }
};

struct FR2MatrixVTCFloat_14066fb90 {
    FanFgVecF_14066fb90 data;
    unsigned int rows;
    unsigned int cols;
    FR2MatrixVTCFloat_14066fb90() : rows(0), cols(0) { data.clear(); }
};

struct FanFgVecR_14066fb90 : public std::_Container_base0 {
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    FanFgVecR_14066fb90() : _Myfirst(0), _Mylast(0), _Myend(0) {}
};

struct FanFgVecB_14066fb90 : public std::_Container_base0 {
    unsigned char* _Myfirst;
    unsigned char* _Mylast;
    unsigned char* _Myend;
    FanFgVecB_14066fb90() : _Myfirst(0), _Mylast(0), _Myend(0) {}
};

struct FanFgFileDataS_14066fb90 {
    unsigned int egmKey;
    unsigned int egtKey;
    FR2MatrixVTCFloat_14066fb90 coord[4];
    FanFgVecR_14066fb90 residualCtrls;
    FanFgVecB_14066fb90 detailTexJpeg;

    FanFgFileDataS_14066fb90();
};

FanFgFileDataS_14066fb90::FanFgFileDataS_14066fb90()
{
}
}   // namespace f4m_14066fb90

// @f4 0x14066fc40
namespace f4m_14066fc40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The data of a face TRI file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class FffTriFileDataS {
public:
    FffTriFileDataS();

    BSTArray vertices;
    BSTArray triangles;
    BSTArray morphs;
};

// src: modding community (Buffout 4 PDB)
FffTriFileDataS::FffTriFileDataS()
{
}
}   // namespace f4m_14066fc40

// @f4 0x14066fc90
namespace f4m_14066fc90 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_14066fc90(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_14066fc90

// @f4 0x14066fce0
namespace f4m_14066fce0 {
void* FUN_141b41e40(void** dst, void** src);

struct Holder {
    void*  p0;
    void*  p1;
    int    f10;
};

Holder* FUN_14066fce0(Holder* self, void** a, void** b) {
    self->p0 = *a;
    *a = 0;
    FUN_141b41e40(&self->p1, b);
    self->f10 = -1;
    return self;
}
}   // namespace f4m_14066fce0

// @f4 0x14066fd80
namespace f4m_14066fd80 {
struct MeshPath
{
    char buffer[260];
    const char* relativePath;
};

const char* FUN_141b7cd40(char* destination, uint32_t capacity, const char* path, const char* prefix);

MeshPath* FUN_14066fd80(MeshPath* mesh, const char* path)
{
    mesh->relativePath = FUN_141b7cd40(mesh->buffer, sizeof(mesh->buffer), path, "meshes\\");
    return mesh;
}
}   // namespace f4m_14066fd80

// @f4 0x14066fe20
namespace f4m_14066fe20 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<short, BSTArrayHeapAllocator>
struct ShortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14066fe20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ShortArray::FUN_14066fe20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14066fe20

// @f4 0x14066fe60
namespace f4m_14066fe60 {
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);
extern void FUN_141b41e60(uint64_t);

void FUN_14066fe60(int64_t *argument1)
{
  int64_t *value1;
  uint64_t value2;
  int64_t value3;

  value3 = *argument1;
  if (value3 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      value1 = (int64_t *)(value3 + 0x10);
      do {
        if (*value1 != 0) {
          FUN_141b111f0((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        FUN_141b10fc0((uint64_t)(value1 + 2));
        FUN_141b11250((uint64_t)(value1));
        FUN_141b41e60((uint64_t)(value3));
        value3 = value3 + 0x38;
        value1 = value1 + 7;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14066fe60

// @f4 0x14066ff10
namespace f4m_14066ff10 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct Entry_FUN_14066ff10 {
    BSFixedString name;
    uint8_t unk08[0x10];
    BSTArrayHeapAllocator allocator;    // +0x18
    BSTArrayBase count;                 // +0x28
    uint8_t unk2C[4];
};

struct EntryArray_FUN_14066ff10 {
    BSTArrayHeapAllocator allocator;    // +0x00
    BSTArrayBase count;                 // +0x10
};

void FUN_14066ff10(EntryArray_FUN_14066ff10* array)
{
    Entry_FUN_14066ff10* e = static_cast<Entry_FUN_14066ff10*>(array->allocator.data);
    if (e) {
        uint32_t size = array->count.size;
        if (size) {
            size_t n = size;
            do {
                if (e->allocator.data) {
                    e->allocator.Deallocate();
                    e->count.size = 0;
                }
                FUN_141b10fc0(&e->count);
                FUN_141b11250(&e->allocator);
                e->name.~BSFixedString();
                ++e;
                --n;
            } while (n);
        }
        array->allocator.Deallocate();
        array->count.size = 0;
    }
    FUN_141b10fc0(&array->count);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_14066ff10

// @f4 0x14066ffc0
namespace f4m_14066ffc0 {
struct FR2Vect3TCFloat;  // FR2Vect3TC<float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>
struct FR2Vect3TCFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14066ffc0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FR2Vect3TCFloatArray::FUN_14066ffc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14066ffc0
