// src/f4staging/f4blk_1411d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1411df200
namespace f4m_1411df200 {
// src: PC_PDB_2019 0x1411df200
class BSReadWriteLock {};

extern "C" {
    void FUN_141b109b0(BSReadWriteLock* lock);
    void FUN_141b10c00(BSReadWriteLock* lock);
    void FUN_141b10830(unsigned int* out, uint64_t val, unsigned int seed);
    bool FUN_1411e0670(void* table, void* entries, unsigned int hash, const void* key, const void* value, void* functor);
    void FUN_1411e1f30(void* table);
}

template<class T>
struct WritePolicy {
    static void Lock(T& lock) { FUN_141b109b0(&lock); }
    static void Unlock(T& lock) { FUN_141b10c00(&lock); }
};

class CombatPath;

class CombatPathManager {
public:
    struct QueuedPathData;

    struct Table {
        struct NoOpPreviousValueFunctor {};
        char pad00[0x20];
        void* entries;
    };

    char pad00[0x10];
    Table paths;
    BSReadWriteLock lock;

    void SetPathData(const CombatPath* apPath, const QueuedPathData& arPathData);
};

void CombatPathManager::SetPathData(const CombatPath* apPath, const QueuedPathData& arPathData) {
    uint64_t key = (uint64_t)apPath;
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(lock);

    Table* table = &paths;
    unsigned int hash;
    FUN_141b10830(&hash, key, 0);

    unsigned int savedHash = hash;
    Table::NoOpPreviousValueFunctor previous;

    while (!FUN_1411e0670(table, table->entries, savedHash, &apPath, &arPathData, &previous)) {
        FUN_1411e1f30(table);
    }
}
}   // namespace f4m_1411df200

// @f4 0x1411df2c0
namespace f4m_1411df2c0 {
// Reader/writer lock: owning writer thread id, then the reader count.
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockValue;

    void FUN_141b10930();
    void FUN_141b10bf0();
};

// Holds a read lock until Unlock is called.
struct ReadLockScope {
    ReadWriteLock* lock;

    ReadLockScope(ReadWriteLock* target) : lock(target) { lock->FUN_141b10930(); }
    void Unlock() {
        if (lock)
            lock->FUN_141b10bf0();
    }
};

struct Value;

struct LookupMap {
    bool FUN_1411e1a60(const uint64_t& key, Value& out);
};

struct LockedMapOwner {
    uint64_t unk00;
    uint64_t unk08;
    LookupMap map;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ReadWriteLock lock;

    bool FUN_1411df2c0(uint64_t key, Value& out);
};

bool LockedMapOwner::FUN_1411df2c0(uint64_t key, Value& out) {
    ReadLockScope scope(&lock);
    bool found = map.FUN_1411e1a60(key, out);
    scope.Unlock();
    return found;
}
}   // namespace f4m_1411df2c0

// @f4 0x1411df330
namespace f4m_1411df330 {
extern "C" void FUN_1411d8e50(void* self, void* a2, void* a3);
extern "C" void* DAT_142d79ae8;

struct CombatAnimatedPath_1411df330 {
    void* vtable;
    uint64_t unk08[7];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
};

extern "C" CombatAnimatedPath_1411df330* FUN_1411df330(CombatAnimatedPath_1411df330* self, void* a2, uint32_t* a3, void* a4)
{
    FUN_1411d8e50(self, a2, a4);
    self->vtable = &DAT_142d79ae8;
    self->unk40 = a3[0];
    self->unk44 = a3[1];
    self->unk48 = a3[2];
    return self;
}
}   // namespace f4m_1411df330

// @f4 0x1411df380
namespace f4m_1411df380 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8(__int64);
};
struct vc1 {
    virtual void s0();
    virtual __int64 s1();
};
struct vc2 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char DAT_142c4b1f0[];
__int64 FUN_140023740(__int64, __int64);
__int64 FUN_140d89f00(__int64);
__int64 FUN_1411dc490(__int64, float);
void FUN_1411e0460(__int64, __int64);

__int64 FUN_1411df380(__int64 a0)
{
    struct { __int64 q[12]; } lframe;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    int v_lh0;
    unsigned __int64 v1016;
    unsigned int v1025;
    float v1026;
    __int64 v1027;
    unsigned int v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1043;
    int v_lh1;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    unsigned int v1059;
    unsigned int v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    unsigned int v1094;
    __int64 v1095;
    __int64 v1096;
    int v_lh2;
    unsigned int v1109;
    unsigned int v1110;
    unsigned int v1111;
    __int64 v1125;
    unsigned int v1126;
    __int64 v1128;
    __int64 v1141;
    unsigned int v1143;
    __int64 v1144;
    unsigned char t11;
    unsigned char t25;
    __int64 t29;
    unsigned int t31;
    __int64 t35;
    unsigned int t37;
    v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 16));
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)((__int64)&lframe);
    v1011 = (__int64)((__int64)&v_lh0);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    v_lh0 = (int)(v1008);
    v1016 = (__int64)FUN_140023740((__int64)(v1011), (__int64)(v1010));
    v1025 = (unsigned int)((int)(-1));
    if ((int)*(int*)((char*)(v1009) + 20) == (int)0) {
        v1026 = (float)((float)(*(float*)DAT_142c4b1f0));
        v1027 = (__int64)(v1009);
        v1016 = (__int64)FUN_1411dc490((__int64)(v1027), (float)(v1026));
        v1040 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        if (v1040 == (unsigned int)2) goto L1411df515;
        v1041 = (unsigned int)(*(int*)((char*)(v1009) + 16));
        v1042 = (__int64)((__int64)&lframe + (__int64)16);
        v1043 = (__int64)((__int64)&v_lh1);
        *(int*)((char*)(v1009) + 20) = (int)((int)2);
        *(int*)((char*)(v1009) + 32) = (int)((int)(-8388609));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)0);
        v_lh1 = (int)(v1041);
        v1016 = (__int64)FUN_140023740((__int64)(v1043), (__int64)(v1042));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        if (v1056 == (__int64)0) goto L1411df515;
        v1057 = (__int64)(*(__int64*)((char*)(v1056) + 808));
        if (v1057 == (__int64)0) goto L1411df4fa;
        v1058 = (unsigned int)(*(int*)((char*)(v1009) + 56));
        v1059 = (unsigned int)(v1058 >> (unsigned char)4);
        t11 = (unsigned char)((unsigned char)(v1059) & (unsigned char)1);
        if (t11 != (unsigned char)0) goto L1411df4fa;
        v1060 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1056);
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1009);
        *(int*)((char*)((__int64)&lframe) + 64) = (int)(v1040);
        v1061 = (__int64)((__int64)&lframe + (__int64)48);
        *(int*)((char*)((__int64)&lframe) + 68) = (int)(v1060);
    } else {
        v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        if (v1062 == (__int64)0) goto L1411df53a;
        v1063 = (__int64)(v1062);
        v1016 = (__int64)FUN_140d89f00((__int64)(v1063));
        if ((unsigned char)(v1016) != (unsigned char)0) goto L1411df519;
        v1076 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        if (v1076 == (unsigned int)5) goto L1411df519;
        v1077 = (__int64)(*(__int64*)((char*)(v1009) + 48));
        *(int*)((char*)(v1009) + 20) = (int)((int)5);
        if (v1077 != (__int64)0) {
            do {
                v1078 = (__int64)(*(__int64*)((char*)(v1077)));
                v1079 = (__int64)(*(__int64*)((char*)(v1077) + 16));
                v1080 = (__int64)(v1009);
                ((vc0*)(v1077))->s8((__int64)(v1080));
                v1077 = (__int64)(v1079);
            } while (v1079 != (__int64)0);
        }
        v1094 = (unsigned int)(*(int*)((char*)(v1009) + 16));
        v1095 = (__int64)((__int64)&lframe + (__int64)32);
        v1096 = (__int64)((__int64)&v_lh2);
        v_lh2 = (int)(v1094);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)((__int64)0);
        v1016 = (__int64)FUN_140023740((__int64)(v1096), (__int64)(v1095));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 32));
        if (v1056 == (__int64)0) goto L1411df519;
        v1057 = (__int64)(*(__int64*)((char*)(v1056) + 808));
        if (v1057 == (__int64)0) goto L1411df4fa;
        v1109 = (unsigned int)(*(int*)((char*)(v1009) + 56));
        v1110 = (unsigned int)(v1109 >> (unsigned char)4);
        t25 = (unsigned char)((unsigned char)(v1110) & (unsigned char)1);
        if (t25 != (unsigned char)0) goto L1411df4fa;
        v1111 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1056);
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1009);
        *(int*)((char*)((__int64)&lframe) + 88) = (int)(v1076);
        v1061 = (__int64)((__int64)&lframe + (__int64)72);
        *(int*)((char*)((__int64)&lframe) + 92) = (int)(v1111);
    }
    FUN_1411e0460((__int64)(v1057), (__int64)(v1061));
    L1411df4fa:;
    v1125 = (__int64)(v1056 + (__int64)32);
    v1126 = (unsigned int)(v1025);
    t29 = (__int64)((__int64)&*(int*)((char*)(v1125) + 8));
    v1016 = (unsigned int)_InterlockedDecrement((long*)(t29));
    t31 = (unsigned int)((unsigned int)(v1016) & (unsigned int)1023);
    if (t31 == (unsigned int)0) {
        v1128 = (__int64)(*(__int64*)((char*)(v1125)));
        v1016 = (__int64)((vc1*)(v1125))->s1();
    }
    L1411df515:;
    v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    L1411df519:;
    if (v1062 != (__int64)0) {
        v1141 = (__int64)(v1062 + (__int64)32);
        t35 = (__int64)((__int64)&*(int*)((char*)(v1141) + 8));
        v1143 = (int)_InterlockedDecrement((long*)(t35));
        t37 = (unsigned int)(v1143 & (unsigned int)1023);
        if (t37 == (unsigned int)0) {
            v1144 = (__int64)(*(__int64*)((char*)(v1141)));
            v1016 = (__int64)((vc2*)(v1141))->s1();
        }
    }
    L1411df53a:;
    return (__int64)(v1016);
}
}   // namespace f4m_1411df380

// @f4 0x1411df680
namespace f4m_1411df680 {
struct CombatAnimatedPath;

struct PathSaveBuffer
{
    void* vtable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t length;

    void WritePosition(float x, float y, float z);
};

void FUN_140d0a110(PathSaveBuffer* buffer, uint32_t requiredCapacity);
void FUN_1411dad90(CombatAnimatedPath* path, PathSaveBuffer* buffer);

inline void PathSaveBuffer::WritePosition(float x, float y, float z)
{
    const uint32_t end = length + 3 * sizeof(float);
    if (end > capacity)
        FUN_140d0a110(this, end);

    float* position = reinterpret_cast<float*>(bytes + length);
    position[0] = x;
    position[1] = y;
    position[2] = z;
    length = end;
}

struct CombatAnimatedPath
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t pathFlags;
    void* path;
    void* pathingRequest;
    void* movementController;
    void* animation;
    void* animationState;
    void* target;
    float positionX;
    float positionY;
    float positionZ;

    void FUN_1411df680(PathSaveBuffer* buffer);
};

void CombatAnimatedPath::FUN_1411df680(PathSaveBuffer* buffer)
{
    FUN_1411dad90(this, buffer);
    const float x = positionX;
    const float y = positionY;
    const float z = positionZ;
    buffer->WritePosition(x, y, z);
}
}   // namespace f4m_1411df680

// @f4 0x1411df710
namespace f4m_1411df710 {
extern "C" void FUN_1411dae90(void* self);
extern "C" void FUN_140d06e20(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void FUN_1411df710(void* self, void* dst)
{
    FUN_1411dae90(self);
    FUN_140d06e20(dst, reinterpret_cast<uint8_t*>(self) + 0x40, 0xC, 4);
}
}   // namespace f4m_1411df710

// @f4 0x1411df790
namespace f4m_1411df790 {
struct Node_1411df790
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411df790* a_node, Node_1411df790* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411df790
{
    Node_1411df790* node;
};

uint32_t FUN_1411df790(NodeRef_1411df790* a_this, Node_1411df790* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411df790

// @f4 0x1411df800
namespace f4m_1411df800 {
struct Node_1411df800
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411df800* a_node, Node_1411df800* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411df800
{
    Node_1411df800* node;
};

uint32_t FUN_1411df800(NodeRef_1411df800* a_this, Node_1411df800* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411df800

// @f4 0x1411df870
namespace f4m_1411df870 {
struct Node_1411df870 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1411df870)(Node_1411df870*, Node_1411df870*);
extern PredFn_1411df870** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_1411df870(Node_1411df870** a, Node_1411df870* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1411df870* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1411df870

// @f4 0x1411df8e0
namespace f4m_1411df8e0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(void* value);
};

int FUN_1411df8e0(void* const& value, Object* object)
{
    object->unknown040(value);
    return 1;
}
}   // namespace f4m_1411df8e0

// @f4 0x1411df920
namespace f4m_1411df920 {
// The value the caller wants forwarded.  src: reasoned name
struct Source
{
    void* m_pValue;   // 0x00
};

// The polymorphic target whose ninth virtual receives the value.
// src: reasoned name
struct Target
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void Method(void* value);   // slot 9
};

// src: reasoned name — forwards the source value to the target and reports
// success.
int32_t FUN_1411df920(Source* source, Target* target)
{
    target->Method(source->m_pValue);
    return 1;
}
}   // namespace f4m_1411df920

// @f4 0x1411df960
namespace f4m_1411df960 {
struct Caller
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030(void* value);
};

int FUN_1411df960(void* const& value, Caller* source)
{
    source->unknown030(value);
    return 1;
}
}   // namespace f4m_1411df960

// @f4 0x1411df9a0
namespace f4m_1411df9a0 {
struct Callback
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(void* value);
};

int FUN_1411df9a0(void* const& source, Callback* callback)
{
    callback->unknown038(source);
    return 1;
}
}   // namespace f4m_1411df9a0

// @f4 0x1411df9e0
namespace f4m_1411df9e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411df9e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411df9e0

// @f4 0x1411dfa60
namespace f4m_1411dfa60 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411dfa60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411dfa60

// @f4 0x1411dfaf0
namespace f4m_1411dfaf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411dfaf0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411dfaf0

// @f4 0x1411dfb10
namespace f4m_1411dfb10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1411dfb10(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411dfb10

// @f4 0x1411dfb60
namespace f4m_1411dfb60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411dfb60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411dfb60

// @f4 0x1411dfbb0
namespace f4m_1411dfbb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411dfbb0(ManagedObject* const& object)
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
}   // namespace f4m_1411dfbb0

// @f4 0x1411dfc60
namespace f4m_1411dfc60 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1411dfc60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1411dfc60Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<float, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x1411dfc60
class Unknown1411dfc60Source {
public:
    const float* begin() const
    {
        const float* first = nullptr;
        if (base.size) {
            first = static_cast<const float*>(allocator.data);
        }
        return first;
    }
    const float* end() const
    {
        const float* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const float*>(allocator.data) + base.size;
        }
        return last;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<float> on the heap allocator.  src: PC_PDB_2019 0x1411dfc60
class Unknown1411dfc60 {
public:
    // The copy constructor from a scrap array.  src: PC_PDB_2019 0x1411dfc60
    Unknown1411dfc60* FUN_1411dfc60(const Unknown1411dfc60Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1411dfc60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(float));
    }

    void Add(const float& item)
    {
        Unknown1411dfc60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(float));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<float*>(allocator.data) + index) float(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown1411dfc60* Unknown1411dfc60::FUN_1411dfc60(const Unknown1411dfc60Source& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    const float* item = aCopy.begin();
    const float* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1411dfc60

// @f4 0x1411dfd50
namespace f4m_1411dfd50 {
void FUN_141b10fd0(void* self) throw();
void FUN_141b10d00(void* self) throw();
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

struct Entry_1411dfd50 { char data[0x50]; };

struct EntryArray_1411dfd50
{
	uint64_t header;           // 0x00
	Entry_1411dfd50* entries;  // 0x08
	uint32_t capacity;         // 0x10
	uint32_t pad;
	uint32_t size;             // 0x18

	Entry_1411dfd50* begin() { return size == 0 ? 0 : entries; }
	Entry_1411dfd50* end() { return size == 0 ? 0 : entries + size; }
};

class Copy_1411dfd50
{
public:
	Copy_1411dfd50* FUN_1411dfd50(EntryArray_1411dfd50* other);
	void FUN_140794940(Entry_1411dfd50* e);

	BSTArrayHeapAllocator allocator;   // 0x00
	BSTArrayBase base;                 // 0x10
};

Copy_1411dfd50* Copy_1411dfd50::FUN_1411dfd50(EntryArray_1411dfd50* other)
{
	FUN_141b10fd0(&allocator);
	FUN_141b10d00(&base);
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	FUN_141b10d50(&base, functor, other->size, 0x50);
	Entry_1411dfd50* it = other->begin();
	Entry_1411dfd50* last = other->end();
	for (; it != last; ++it)
		FUN_140794940(it);
	return this;
}
}   // namespace f4m_1411dfd50

// @f4 0x1411dfee0
namespace f4m_1411dfee0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1411dfee0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1411dfee0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1411dfee0

// @f4 0x1411dff00
namespace f4m_1411dff00 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1411dff00(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1411dff00

// @f4 0x1411dff20
namespace f4m_1411dff20 {
extern "C" {
void __fastcall FUN_1411e1190(void*);
}

struct RmEntry {
    uint64_t key;
    uint8_t val[24];
    RmEntry* next;
    __forceinline void DestroyEntry() {
        next = 0;
        FUN_1411e1190(val);
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1411dff20
    bool FUN_1411dff20(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn);
};

bool RmScatterTable::FUN_1411dff20(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1411dff20
