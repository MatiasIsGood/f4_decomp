// src/f4staging/f4blk_140690000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <new>
#include "BSSpinLock.h"
#include "NiExtraData.h"

// @f4 0x140693010
namespace f4m_140693010 {
struct BSFaceGenUtils_Anonymous_namespace_BoneData;  // BSFaceGenUtils::`anonymous_namespace'::BoneData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFaceGenUtils::`anonymous_namespace'::BoneData, BSTArrayHeapAllocator>
struct BSFaceGenUtils_Anonymous_namespace_BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140693010();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFaceGenUtils_Anonymous_namespace_BoneDataArray::FUN_140693010()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140693010

// @f4 0x140693070
namespace f4m_140693070 {
template <class T>
class FR2MatrixVTC
{
public:
    FR2MatrixVTC& operator=(const FR2MatrixVTC& other);

private:
    std::vector<T> m_data;
    unsigned int m_rows;
    unsigned int m_columns;
};

// src: PC_PDB_2019 0x140693070
template <>
FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator=(const FR2MatrixVTC<float>& other)
{
    if (this == &other) {
        return *this;
    }

    m_rows = other.m_rows;
    m_columns = other.m_columns;
    const size_t elementCount = m_rows * m_columns;
    m_data.resize(elementCount);
    memcpy(m_data.data(), other.m_data.data(), m_rows * m_columns * sizeof(float));
    return *this;
}
}   // namespace f4m_140693070

// @f4 0x1406930d0
namespace f4m_1406930d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1406930d0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1406930d0

// @f4 0x140693120
namespace f4m_140693120 {
uint64_t FUN_142936d3e(uint64_t, uint64_t, uint64_t, uint32_t);

bool FUN_140693120(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
        if (!(value4 != value3)) {
            if (!(value1 == 0)) {
                if (!(value3 == 0)) {
                    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t callResult1 = FUN_142936d3e(value6, value5, ((static_cast<uint64_t>(value3) * static_cast<uint64_t>(value1)) << 2), value1);
                    return static_cast<uint32_t>(callResult1) == 0;
                }
                return static_cast<bool>(1);
            }
            return static_cast<bool>(1);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_140693120

// @f4 0x1406932b0
namespace f4m_1406932b0 {
// addr: 0x1406932b0
// src: reasoned from the matrix scale by scalar shape, PC_PDB_2019 0x1406932b0

class FloatVector_1406932b0
{
public:
    FloatVector_1406932b0() : first(0), last(0), end(0) {}
    void FUN_140694cf0(unsigned __int64 n);

    float* first;
    float* last;
    float* end;
};

class FR2MatrixVTC_1406932b0
{
public:
    FR2MatrixVTC_1406932b0(unsigned int r, unsigned int c) : nrows(r), ncols(c)
    {
        data.FUN_140694cf0(r * c);
    }

    FR2MatrixVTC_1406932b0 FUN_1406932b0(float d) const;

    FloatVector_1406932b0 data;
    unsigned int nrows;
    unsigned int ncols;
};

FR2MatrixVTC_1406932b0 FR2MatrixVTC_1406932b0::FUN_1406932b0(float d) const
{
    FR2MatrixVTC_1406932b0 ret(nrows, ncols);
    float* dst = ret.data.first;
    for (const float* src = data.first; src != data.last; ++src, ++dst)
        *dst = *src * d;
    return ret;
}
}   // namespace f4m_1406932b0

// @f4 0x140693560
namespace f4m_140693560 {
struct Target;
void FUN_14068c670(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140693560(Target** slot)
{
    FUN_14068c670(*slot);
    return 1;
}
}   // namespace f4m_140693560

// @f4 0x140693580
namespace f4m_140693580 {
class BSGeometry;

class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual BSGeometry* IsGeometry();

    void* pUnknown08;
    BSFixedString kName;

    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAVObject : public NiObjectNET {
public:
};

class BSFaceGenModelExtraData : public NiExtraData {
public:
    void SetBoneName(unsigned int auiIndex, const BSFixedString& arName);
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* p;
        iterator(T* ap = 0) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& other) const { return p != other.p; }
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

namespace BSSkin {
struct Instance {
    void* pVtbl00;
    void* pUnknown08;
    BSTArray<NiAVObject*> kBones;
};
}

class BSGeometry : public NiAVObject {
public:
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    BSSkin::Instance* spSkinInstance;
};

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };
}

extern BSFixedString DAT_145a00ea0;

namespace {
struct CacheBoneNamesFunctor {
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const;
};
}

// src: PC_PDB_2019 0x140693580
BSVisit::BSVisitControl CacheBoneNamesFunctor::operator()(BSGeometry* apGeometry) const
{
    BSGeometry* pGeom = apGeometry->IsGeometry();
    if (pGeom) {
        BSFaceGenModelExtraData* pData = static_cast<BSFaceGenModelExtraData*>(pGeom->GetExtraData(DAT_145a00ea0));
        if (pData) {
            BSSkin::Instance* pSkin = pGeom->spSkinInstance;
            if (pSkin) {
                unsigned int i = 0;
                for (NiAVObject* pBone : pSkin->kBones) {
                    pData->SetBoneName(i, pBone->kName);
                    ++i;
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_140693580

// @f4 0x140693640
namespace f4m_140693640 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A scrap array of pointers.
struct PointerScrapArray_140693640 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t Push(void* a_item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
        if (index != 0xFFFFFFFF)
            new (&static_cast<void**>(data)[index]) void*(a_item);
        return index;
    }
};

// Something that collects pointers into a scrap array it does not own.
struct PointerCollector_140693640 {
    PointerScrapArray_140693640* m_array;

    uint32_t FUN_140693640(void* a_item);
};

// Appends a_item to the collector's array (nothing is stored when the array could not grow); always returns 1, so
// the caller goes on to the next item.
uint32_t PointerCollector_140693640::FUN_140693640(void* a_item)
{
    m_array->Push(a_item);
    return 1;
}
}   // namespace f4m_140693640

// @f4 0x1406936b0
namespace f4m_1406936b0 {
extern "C" void FUN_140678e40(void* a, void* b);
extern "C" void* DAT_1458d0880;

extern "C" int FUN_1406936b0(uint8_t* self, void* obj)
{
    if (*self != 0) {
        void** vtable = *reinterpret_cast<void***>(obj);
        void* saved = DAT_1458d0880;
        void* result = reinterpret_cast<void*(*)(void*)>(vtable[0x50 / 8])(obj);
        FUN_140678e40(saved, result);
    }
    return 0;
}
}   // namespace f4m_1406936b0

// @f4 0x1406936f0
namespace f4m_1406936f0 {
class DispatchInterface1406936f0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1406936f0_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1428201d0(uint64_t);

extern unsigned char DAT_146721908[];

uint32_t FUN_1406936f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1406936f0_27*>(value1)->Invoke();
    if (callResult1 != reinterpret_cast<uintptr_t>(DAT_146721908)) {
        return 0;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
    if (value4 == 0) {
        return 0;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1406936f0_45*>(value4)->Invoke();
    if (static_cast<uint32_t>(callResult2) != 5) {
        return 0;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value7);
    *reinterpret_cast<uint32_t*>(value4 + 0xc0) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value7 + 0x4);
    *reinterpret_cast<uint32_t*>(value4 + 0xc4) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(value7 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0xc8) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(value7 + 0xc);
    *reinterpret_cast<uint32_t*>(value4 + 0xcc) = value14;
    FUN_1428201d0(arg2);
    return 0;
}
}   // namespace f4m_1406936f0

// @f4 0x140693780
namespace f4m_140693780 {
extern uint8_t DAT_145a01260;

struct Context_140693780;

struct Type_140693780
{
    virtual void d0();
    virtual void d1();
    virtual void* GetType();   // +0x10
};

struct Node_140693780
{
    char pad00[0x10];
    void* owner;               // 0x10
    char pad18[0x10];
    Type_140693780* type;      // 0x28
};

struct Message_140693780
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual Node_140693780* GetNode();   // +0x40
};

struct Context_140693780
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void Handle(Node_140693780* node);   // +0x1e8
};

struct Owner_140693780
{
    char pad00[0x170];
    void* ownerKey;            // 0x170
};

void FUN_1405b5560(void* a, void* b, int c);

struct Handler_140693780
{
    void* target;              // 0x00
    Context_140693780* context;// 0x08
    Owner_140693780* owner;    // 0x10

    int FUN_140693780(Message_140693780* msg);
};

int Handler_140693780::FUN_140693780(Message_140693780* msg)
{
    Node_140693780* node = msg->GetNode();
    if (node && node->type && node->type->GetType() == &DAT_145a01260
        && (void*)node->type == (void*)context && node->owner == owner->ownerKey)
    {
        context->Handle(node);
        FUN_1405b5560(target, owner, 0);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140693780

// @f4 0x140693810
namespace f4m_140693810 {
extern "C" void* FUN_140da4320(void* self);
extern "C" void FUN_1406921f0(void* self, void* args);

struct Cls_140693810 {
    void* unk00;
};

struct Args_140693810 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" int FUN_140693810(Cls_140693810* self, void* arg)
{
    void* rbx = self->unk00;
    void* rdi = FUN_140da4320(rbx);
    void** vtbl = *reinterpret_cast<void***>(rbx);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x408 / 8])(rbx);
    if (rdi != nullptr && rax != nullptr) {
        Args_140693810 args;
        args.unk00 = rdi;
        args.unk08 = rax;
        args.unk10 = arg;
        FUN_1406921f0(rax, &args);
    }
    return 1;
}
}   // namespace f4m_140693810

// @f4 0x140693c30
namespace f4m_140693c30 {
struct Vec3_140693c30 {
    uint32_t x, y, z;
};

struct Inner_140693c30 {
    virtual void v0();
    virtual void v1();
    virtual void* GetType();
    virtual void v3();
    virtual void v4();
    virtual int GetKind();
    char pad8[0x58 - 8];
};

struct Mid_140693c30 {
    virtual void v0();
    virtual void v1();
    virtual void* GetType();
    char pad8[0x58 - 8];
    Inner_140693c30* child;
    char pad60[0xc0 - 0x60];
    uint32_t x, y, z;
};

struct Holder_140693c30 {
    char pad0[0x138];
    Mid_140693c30* node;
};

extern char DAT_146721908;

int FUN_140693c30(Vec3_140693c30** self, Holder_140693c30* holder)
{
    Mid_140693c30* n = holder->node;
    if (n) {
        if (n->GetType() == &DAT_146721908) {
            Inner_140693c30* c = n->child;
            if (c) {
                if (c->GetKind() == 6) {
                    Vec3_140693c30* v = *self;
                    Mid_140693c30* m = (Mid_140693c30*)c;
                    m->x = v->x;
                    m->y = v->y;
                    m->z = v->z;
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_140693c30

// @f4 0x140693d10
namespace f4m_140693d10 {
struct BSFaceGenUtils_Anonymous_namespace_BoneData;  // BSFaceGenUtils::`anonymous_namespace'::BoneData

// BSTArray<BSFaceGenUtils::`anonymous_namespace'::BoneData, BSTArrayHeapAllocator>
struct BSFaceGenUtils_Anonymous_namespace_BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFaceGenUtils_Anonymous_namespace_BoneDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140693d10

// @f4 0x140693e20
namespace f4m_140693e20 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct ScopedReadLock_140693e20
{
    ScopedReadLock_140693e20(void* lock) : held(lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedReadLock_140693e20()
    {
        if (held != 0)
            FUN_141b10bf0(held);
    }

    void* held;
};

struct LookupTable_140693e20
{
    void** entries;
};

struct OwnerWithTable_140693e20
{
    char pad00[0x18];
    void* lock;
};

void* FUN_140693e20(OwnerWithTable_140693e20* owner, uint32_t index)
{
    LookupTable_140693e20* table = (LookupTable_140693e20*)owner;
    ScopedReadLock_140693e20 guard(&owner->lock);

    return table->entries[index];
}
}   // namespace f4m_140693e20

// @f4 0x140693e90
namespace f4m_140693e90 {
// src: modding community -- BSSpinLock acquire/release helpers
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

struct Container {
    void** entries;
    uint64_t unk08;
    uint64_t unk10;
    BSSpinLock lock;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Container* container;
};

// Holds the container's spin lock for as long as the guard lives; the lock is
// released again when the guarded lookup leaves its scope.
struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* l) : lock(l) { FUN_141b10930(lock); }
    ~SpinLockGuard() { if (lock) FUN_141b10bf0(lock); }
};

// Looks up an entry in the container's pointer table by index, under its lock.
void* FUN_140693e90(Holder* self, uint16_t index) {
    Container* c = self->container;
    void* result = 0;
    if (c) {
        SpinLockGuard guard(&c->lock);
        result = c->entries[index];
    }
    return result;
}
}   // namespace f4m_140693e90

// @f4 0x140693ef0
namespace f4m_140693ef0 {
uint64_t FUN_141b10930(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

uint32_t FUN_140693ef0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t result;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value61 == 0)) {
        FUN_141b10930(value61 + 0x18, arg2, arg3, arg4);
        const uint32_t value321 = *reinterpret_cast<const uint32_t*>(value61 + 0x10);
        if (!(value61 + 0x18 == 0)) {
            FUN_141b10bf0(value61 + 0x18);
        }
        result = static_cast<uint32_t>(static_cast<uint16_t>(value321));
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140693ef0

// @f4 0x140693fc0
namespace f4m_140693fc0 {
struct BSReadWriteLock {
    uint32_t owningThread;
    uint32_t lockCount;

    void FUN_141b10930();  // lock for read
    void FUN_141b10bf0();  // unlock read
};

struct BSReadLocker {
    BSReadWriteLock* lock;

    BSReadLocker(BSReadWriteLock* l) : lock(l) { lock->FUN_141b10930(); }
    ~BSReadLocker()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }
};

struct LockedCounter {
    void* vtable;
    void* unk08;
    uint32_t count;
    uint32_t unk14;
    BSReadWriteLock lock;

    uint32_t FUN_140693fc0();
};

// Reads the count while holding the read lock.
uint32_t LockedCounter::FUN_140693fc0()
{
    BSReadLocker locker(&lock);
    return count;
}
}   // namespace f4m_140693fc0
