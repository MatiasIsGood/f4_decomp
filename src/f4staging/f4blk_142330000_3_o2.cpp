// src/f4staging/f4blk_142330000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdint.h>

// @f4 0x142333010
namespace f4m_142333010 {
struct Obj { char m_pad[1]; };
Obj* FUN_142333010(Obj* self) { return (Obj*)((char*)self + 0x2a0); }
}   // namespace f4m_142333010

// @f4 0x142333020
namespace f4m_142333020 {
struct Object_142333020
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142333020(const Object_142333020* object)
{
    return object->value;
}
}   // namespace f4m_142333020

// @f4 0x142333030
namespace f4m_142333030 {
// Always false (a trivial override).
bool FUN_142333030()
{
    return false;
}
}   // namespace f4m_142333030

// @f4 0x142333040
namespace f4m_142333040 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNode
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
};

void* FUN_142333040(LinkedNode* node)
{
    return node->unk18;
}
}   // namespace f4m_142333040

// @f4 0x142333050
namespace f4m_142333050 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeC
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
    void* unk20;  // 0x20
};

void* FUN_142333050(LinkedNodeC* node)
{
    return node->unk20;
}
}   // namespace f4m_142333050

// @f4 0x142333060
namespace f4m_142333060 {
struct Self142333060 {
    void* f00;
    void* f08;
    char value10;
};

void* FUN_142333060(Self142333060* self) {
    return &self->value10;
}
}   // namespace f4m_142333060

// @f4 0x142333070
namespace f4m_142333070 {
struct Self142333070 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    char value30;
};

void* FUN_142333070(Self142333070* self) {
    return &self->value30;
}
}   // namespace f4m_142333070

// @f4 0x142333080
namespace f4m_142333080 {
struct Getter142333080 {
    void* f00;
    void* value08;
};

void* FUN_142333080(Getter142333080* self) {
    return self->value08;
}
}   // namespace f4m_142333080

// @f4 0x142333090
namespace f4m_142333090 {
// Node of the singly linked list this getter walks.
struct LinkedNodeF {
    uint64_t unk00;  // 0x00
    void*    next;   // 0x08
};

void* FUN_142333090(LinkedNodeF* node)
{
    return node->next;
}
}   // namespace f4m_142333090

// @f4 0x1423330a0
namespace f4m_1423330a0 {
// Node of the singly linked list this getter walks.
struct LinkedNodeG {
    uint64_t unk00;  // 0x00
    void*    next;   // 0x08
};

void* FUN_1423330a0(LinkedNodeG* node)
{
    return node->next;
}
}   // namespace f4m_1423330a0

// @f4 0x1423330b0
namespace f4m_1423330b0 {
struct Getter1423330b0 {
    void* f00;
    void* value08;
};

void* FUN_1423330b0(Getter1423330b0* self) {
    return self->value08;
}
}   // namespace f4m_1423330b0

// @f4 0x1423330c0
namespace f4m_1423330c0 {
// src: reasoned from layout — trivial getter returning the 8-byte field at offset 8
// (an object's link/owner pointer); neighbouring trivial getters share this shape.
struct Link8 {
    uint64_t reserved;
    void*    link;   // offset 8
};

void* getLink8(Link8* self) {
    return self->link;
}
}   // namespace f4m_1423330c0

// @f4 0x1423330d0
namespace f4m_1423330d0 {
struct FUN_1423330d0_Struct {
    uint64_t unk00[9];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" void FUN_1423330d0(FUN_1423330d0_Struct* self, uint32_t* out, uint8_t clear)
{
    out[0] = self->unk48;
    out[1] = self->unk4c;
    out[2] = self->unk50;
    out[3] = self->unk54;
    out[4] = self->unk58;
    out[5] = self->unk5c;
    if (clear != 0) {
        *reinterpret_cast<uint64_t*>(&self->unk58) = 0;
        *reinterpret_cast<uint64_t*>(&self->unk50) = 0;
        *reinterpret_cast<uint64_t*>(&self->unk48) = 0;
    }
}
}   // namespace f4m_1423330d0

// @f4 0x142333400
namespace f4m_142333400 {
struct Cls_142333400 {
    void** vtable;
    uint8_t unk08[0x1c8];
    uint32_t field1d0;
    uint32_t field1d4;
    uint32_t field1d8;
    uint32_t field1dc;
    uint8_t unk1e0[0xa0];
    uint8_t field280;
};

struct Arg_142333400 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

extern "C" Cls_142333400* FUN_142333400(Cls_142333400* self, Arg_142333400* arg)
{
    uint32_t r9d = arg->a;
    if (r9d != self->field1d0
        || arg->c != self->field1d8
        || arg->b != self->field1d4
        || arg->d != self->field1dc) {
        uint32_t dd = arg->d;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        uint32_t cc = arg->c;
        uint32_t bb = arg->b;
        self->field1d0 = r9d;
        self->field1d4 = bb;
        self->field1d8 = cc;
        self->field1dc = dd;
        self->field280 = 1;
    }
    void** vt = self->vtable;
    typedef void (*Fn)(Cls_142333400*);
    Fn fn = reinterpret_cast<Fn>(vt[9]);
    fn(self);
    return reinterpret_cast<Cls_142333400*>(reinterpret_cast<uint8_t*>(self) + 0x200);
}
}   // namespace f4m_142333400

// @f4 0x142333480
namespace f4m_142333480 {
class Object;

struct Member200_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	char pad08[0x1f8];
	Member200_Object k200;
};



void* FUN_142333480(Object* apThis)
{
	apThis->V9();
	return &apThis->k200;
}
}   // namespace f4m_142333480

// @f4 0x142333520
namespace f4m_142333520 {
uint64_t FUN_142334dd0(uint64_t, uint64_t);

uint64_t FUN_142333520(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (value1 * 8) - 0x8);
    FUN_142334dd0(arg1, (value1 - 1));
    return value3;
}
}   // namespace f4m_142333520

// @f4 0x142333550
namespace f4m_142333550 {
extern "C" void FUN_14210ebf0(void* p);
extern "C" void FUN_1423350f0(void* self, void* a, uint64_t b);

struct Entry_142333550 {
    void* unk00;
    void* unk08;
};

struct EntryArray_142333550 {
    Entry_142333550* data;
    uint64_t size;
};

extern "C" Entry_142333550* FUN_142333550(EntryArray_142333550* self, Entry_142333550* out)
{
    Entry_142333550* slot = reinterpret_cast<Entry_142333550*>(
        reinterpret_cast<uint8_t*>(self->data) + (self->size << 4)) - 1;

    if (slot->unk00 != nullptr) {
        FUN_14210ebf0(slot->unk00);
    }
    out->unk00 = slot->unk00;

    if (slot->unk08 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(slot->unk08);
        reinterpret_cast<void(*)(void*)>(vtbl[1])(slot->unk08);
    }
    out->unk08 = slot->unk08;

    uint64_t oldSize = self->size;
    uint64_t newSize = oldSize - 1;
    FUN_1423350f0(self, self, newSize);

    if (newSize > oldSize) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self->data) + (oldSize << 4);
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<void**>(p) = nullptr;
                    *reinterpret_cast<void**>(p + 8) = nullptr;
                }
                p += 0x10;
                --count;
            } while (count != 0);
        }
    }

    return out;
}
}   // namespace f4m_142333550

// @f4 0x142333610
namespace f4m_142333610 {
extern "C" void FUN_1423350f0(void* a, void* b, uint64_t count);

struct Cls_142333610 {
    uint64_t* data;
    uint64_t size;
};

extern "C" void FUN_142333610(Cls_142333610* self, uint64_t index)
{
    uint64_t oldSize = self->size;
    uint64_t count = oldSize - index;
    FUN_1423350f0(self, self, count);
    if (count > oldSize) {
        uint64_t* p = self->data + oldSize * 2;
        count -= oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    p[0] = 0;
                    p[1] = 0;
                }
                p += 2;
            } while (--count);
        }
    }
}
}   // namespace f4m_142333610

// @f4 0x142333af0
namespace f4m_142333af0 {
namespace Scaleform
{

template <int SID, int Granularity, int NeverShrink>
struct ArrayConstPolicy
{
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;

    void Resize(size_t newSize);
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;

    size_t GetSize() const { return Data.Size; }
    void PopBack() { Data.Resize(Data.Size - 1); }
    T& Back() { return Data.Data[Data.Size - 1]; }
};

template <class T>
class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

namespace Render
{

template <class T>
class Matrix4x4
{
public:
    T M[4][4];

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                M[i][j] = other.M[i][j];
            }
        }
        return *this;
    }
};

struct MatrixState
{
    uint8_t unk00[0x60];
    Matrix4x4<float> Proj3D;
    uint8_t unkA0[0x1e0];
    bool Proj3DChanged;

    void SetProj3D(const Matrix4x4<float>& m)
    {
        Proj3D = m;
    }
};

}
}

extern Scaleform::Render::Matrix4x4<float> DAT_1465819b0;

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    void PopProj3D();

    uint8_t unk00[0x28];
    Ptr<MatrixState> Matrices;
    uint8_t unk30[0x1d8];
    ArrayLH<Matrix4x4<float>, 2, ArrayConstPolicy<0, 8, 1> > ProjectionMatrix3DStack;
};

// src: PC_PDB_2019 0x142333af0
void HAL::PopProj3D()
{
    ProjectionMatrix3DStack.PopBack();
    Matrices->SetProj3D(ProjectionMatrix3DStack.GetSize()
        ? ProjectionMatrix3DStack.Back()
        : DAT_1465819b0);
    Matrices->Proj3DChanged = true;
}

}
}
}   // namespace f4m_142333af0

// @f4 0x142333be0
namespace f4m_142333be0 {
// The list at 0x2d8 (count at +0x08).
struct FUN_142333be0_List
{
    void FUN_142334dd0(uint64_t index); // removes an entry
    uint64_t unk00;
    uint64_t count; // 0x08
};

// Reasoned: removes the last entry of the list at 0x2d8.
struct FUN_142333be0_Owner
{
    void FUN_142333be0();

    uint8_t            unk000[0x2d8];
    FUN_142333be0_List list; // 0x2d8
};

void FUN_142333be0_Owner::FUN_142333be0()
{
    FUN_142333be0_List& l = list;
    l.FUN_142334dd0(l.count - 1);
}
}   // namespace f4m_142333be0

// @f4 0x142333c00
namespace f4m_142333c00 {
namespace Scaleform
{

template <int SID, int Size, int Shrink>
struct ArrayConstPolicy
{
    size_t Capacity;
};

template <typename T, int SID>
struct AllocatorLH
{
};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayData
{
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Resize(size_t newSize);
};

template <typename T, int SID, typename SizePolicy>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;

    size_t GetSize() const { return Data.Size; }
    void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }
    const T& Back() const { return Data.Data[Data.Size - 1]; }
};

namespace Render
{

template <typename T>
class Matrix3x4
{
public:
    T M[3][4];
};

extern const Matrix3x4<float> DAT_1458d0810;

class MatrixState
{
public:
    uint8_t unk00[0x30];
    Matrix3x4<float> View3D;
    uint8_t unk60[0x280 - 0x60];
    bool UVPOChanged;

    void SetView3D(const Matrix3x4<float>& m) { View3D = m; }
};

class HAL
{
public:
    uint8_t unk00[0x28];
    MatrixState* Matrices;
    uint8_t unk30[0x1f0 - 0x30];
    ArrayLH<Matrix3x4<float>, 2, ArrayConstPolicy<0, 8, 1> > ViewMatrix3DStack;

    void PopView3D();
};

// src: PC_PDB_2019 0x142333c00
void HAL::PopView3D()
{
    ViewMatrix3DStack.PopBack();
    const Matrix3x4<float>& mat = ViewMatrix3DStack.GetSize()
        ? ViewMatrix3DStack.Back()
        : DAT_1458d0810;
    Matrices->SetView3D(mat);
    Matrices->UVPOChanged = true;
}

}
}
}   // namespace f4m_142333c00

// @f4 0x142333cc0
namespace f4m_142333cc0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp, HAL::PrepareCacheable
// src: PC_PDB_2019 0x142333cc0

namespace Scaleform { namespace Render {

typedef size_t UPInt;

struct RenderTargetData {
    char pad[0x18];
    UPInt CacheID;
};

enum RenderTargetStatus { RTS_Available, RTS_InUse, RTS_Unresolved, RTS_Lost };
enum RenderTargetUse { RTUse_Unused, RTUse_InUse };

class RenderTarget {
public:
    virtual ~RenderTarget() {}
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual RenderTargetStatus GetStatus() const;
    virtual void SetInUse(RenderTargetUse inUse);
    char pad[0x20 - 8];
    RenderTargetData* pRenderTargetData;
    RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
};

class CacheablePrimitive {
public:
    enum CacheState { Cache_Uncached, Cache_PreTarget, Cache_Target, Cache_Count };
    static const unsigned MaximumCachedResults = 2;
    char pad[0x18];
    CacheState Caching;
    CacheState GetCacheState() const { return Caching; }
    void FUN_14232cf10(RenderTarget** presults, unsigned resultCount);
    void SetCacheResults(CacheState state, RenderTarget** presults, unsigned resultCount);
};

class RenderQueueProcessor {
public:
    enum QueuePrepareFilter { QPF_All, QPF_CacheableOnly };
    char pad[0x2c];
    QueuePrepareFilter PrepareFilter;
    void SetQueuePrepareFilter(QueuePrepareFilter f) { PrepareFilter = f; }
};

class HALBase {
public:
    virtual ~HALBase();
    virtual void hv1();
    virtual void hv2();
    virtual void hv3();
    virtual void hv4();
    virtual void hv5();
    virtual void hv6();
    virtual void hv7();
    virtual void hv8();
    virtual void hv9();
    virtual void hv10();
    virtual void hv11();
    virtual void hv12();
    virtual void hv13();
    virtual void hv14();
    virtual void hv15();
    virtual void hv16();
    virtual void hv17();
    virtual void hv18();
    virtual void hv19();
    virtual void hv20();
    virtual void hv21();
    virtual void hv22();
    virtual void hv23();
    virtual void hv24();
    virtual void hv25();
    virtual void hv26();
    virtual void hv27();
    virtual void hv28();
    virtual void hv29();
    virtual void hv30();
    virtual void hv31();
    virtual void hv32();
    virtual void hv33();
    virtual void hv34();
    virtual void hv35();
    virtual void hv36();
    virtual void hv37();
    virtual void hv38();
    virtual void hv39();
    virtual void hv40();
    virtual void hv41();
    virtual void hv42();
    virtual void hv43();
    virtual void hv44();
    virtual void hv45();
    virtual void hv46();
    virtual void hv47();
    virtual void hv48();
    virtual void hv49();
    virtual void hv50();
    virtual void hv51();
    virtual void hv52();
    virtual void hv53();
    virtual void hv54();
    virtual void hv55();
    virtual void hv56();
    virtual void hv57();
    virtual void hv58();
    virtual void hv59();
    virtual void hv60();
    virtual void hv61();
    virtual void hv62();
    virtual void hv63();
    virtual RenderQueueProcessor& GetRQProcessor();
};

class HAL : public HALBase {
public:
    enum HALStateFlags { HS_InDisplay = 0x00008 };
    enum DisplayPass { Display_All, Display_Prepass, Display_Final };
    long long RefCountBase;
    unsigned    HALState;
    DisplayPass CurrentPass;
    char pad[0x2ac - 0x18 - 0];
    int CacheablePrepIndex;

    virtual void PrepareCacheable(CacheablePrimitive* prim, bool unprepare);
};

void HAL::PrepareCacheable(CacheablePrimitive* prim, bool unprepare)
{
    if ((HALState & HS_InDisplay) != HS_InDisplay)
        return;

    if ( prim->GetCacheState() != CacheablePrimitive::Cache_Uncached || unprepare)
    {
        if ( !unprepare )
        {
            RenderTarget* results[CacheablePrimitive::MaximumCachedResults];
            prim->FUN_14232cf10(results, CacheablePrimitive::MaximumCachedResults);

            bool validCache = true;
            for ( unsigned cr = 0; cr < CacheablePrimitive::MaximumCachedResults; ++cr )
            {
                if ( !results[cr] )
                {
                    validCache = (cr != 0);
                    break;
                }

                if ( results[cr]->GetStatus() == RTS_Lost || results[cr]->GetStatus() == RTS_Unresolved ||
                    results[cr]->GetRenderTargetData()->CacheID != reinterpret_cast<UPInt>(prim) )
                {
                    validCache = false;
                    break;
                }
            }

            CacheablePrepIndex++;

            if (!validCache)
            {
                prim->SetCacheResults(CacheablePrimitive::Cache_Uncached, 0, 0);
                return;
            }

            if (CacheablePrepIndex == 0)
            {
                for ( unsigned cr = 0; cr < CacheablePrimitive::MaximumCachedResults; ++cr )
                {
                    if ( results[cr] )
                        results[cr]->SetInUse(RTUse_InUse);
                }
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_CacheableOnly);
            }
        }
        else if ( CacheablePrepIndex >= 0 )
        {
            if (CacheablePrepIndex == 0 && CurrentPass != Display_Prepass)
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_All);
            else if (CacheablePrepIndex == 0 && CurrentPass == Display_Prepass)
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_CacheableOnly);

            --CacheablePrepIndex;
        }
    }
    else if (prim->GetCacheState() == CacheablePrimitive::Cache_Uncached)
    {
        if (CurrentPass == Display_Prepass)
        {
            GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_All);
        }

        if (!unprepare && CacheablePrepIndex >= 0)
            CacheablePrepIndex++;
    }
}

}}
}   // namespace f4m_142333cc0

// @f4 0x142333ea0
namespace f4m_142333ea0 {
extern "C" void FUN_1423350f0(void* self, void* array, uint64_t count);
extern "C" void FUN_14210ebf0(void* pointer);

// A reference counted object whose AddRef is the second virtual function.
// src: reasoned name
struct Counted {
    virtual void Destroy(uint32_t flags);  // slot 0
    virtual void AddRef();                 // slot 1
};

// One element: a plain pointer and a counted pointer.
// src: reasoned name
struct Item {
    void* first;      // +0x00
    Counted* second;  // +0x08
};

// A counted array of items.
// src: reasoned name
struct Container {
    Item* data;      // +0x00
    uint64_t count;  // +0x08
};

// Grows the array by one element and fills it from the source pair.
// src: reasoned name
void AppendItem(Container* self, const Item* source)
{
    FUN_1423350f0(self, self, self->count + 1);
    Item* slot = &self->data[self->count - 1];
    if (slot != NULL) {
        if (source->first)
            FUN_14210ebf0(source->first);
        slot->first = source->first;
        if (source->second)
            source->second->AddRef();
        slot->second = source->second;
    }
}
}   // namespace f4m_142333ea0

// @f4 0x142333f30
namespace f4m_142333f30 {
void FUN_142334a50(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            FUN_142334a50(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        FUN_142334a50(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void FUN_142333f30(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142333f30

// @f4 0x142333fb0
namespace f4m_142333fb0 {
extern "C" void FUN_1423350f0(void* self, void* a, uint64_t b);
extern "C" void FUN_14210ebf0(void* ptr);

struct Cls_142333fb0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Elem_142333fb0 {
    void* ptr00;
    void* ptr08;
};

extern "C" void FUN_142333fb0(Cls_142333fb0* self, Elem_142333fb0* src)
{
    uint64_t r8 = self->unk08 + 1;
    FUN_1423350f0(self, self, r8);
    uint64_t count = self->unk08;
    uint8_t* base = static_cast<uint8_t*>(reinterpret_cast<void*>(self->unk00));
    Elem_142333fb0* dst = reinterpret_cast<Elem_142333fb0*>(base - 0x10 + (count << 4));
    if (dst != nullptr) {
        void* p0 = src->ptr00;
        if (p0 != nullptr) {
            FUN_14210ebf0(p0);
        }
        dst->ptr00 = src->ptr00;
        void* p1 = src->ptr08;
        if (p1 != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p1);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(p1);
        }
        dst->ptr08 = src->ptr08;
    }
}
}   // namespace f4m_142333fb0
