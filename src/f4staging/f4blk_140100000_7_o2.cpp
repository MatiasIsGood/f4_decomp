// src/f4staging/f4blk_140100000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140107000
namespace f4m_140107000 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float DAT_142c86928;
extern void FUN_1403b10f0(B140107120*, float*, float*);
extern int FUN_140103da0(B140107120*, void*);

int FUN_140107000(A140107120* a, B140107120* b)
{
    float x, y;
    FUN_1403b10f0(b, &x, &y);
    float c = DAT_142c86928;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return FUN_140103da0(b, *a->out);
}
}   // namespace f4m_140107000

// @f4 0x140107090
namespace f4m_140107090 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float DAT_142c86928;
extern void FUN_1403b10f0(B140107120*, float*, float*);
extern int FUN_140103e40(B140107120*, void*);

int FUN_140107090(A140107120* a, B140107120* b)
{
    float x, y;
    FUN_1403b10f0(b, &x, &y);
    float c = DAT_142c86928;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return FUN_140103e40(b, *a->out);
}
}   // namespace f4m_140107090

// @f4 0x140107120
namespace f4m_140107120 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float DAT_142c86928;
extern void FUN_1403b10f0(B140107120*, float*, float*);
extern int FUN_140103ee0(B140107120*, void*);

int FUN_140107120(A140107120* a, B140107120* b)
{
    float x, y;
    FUN_1403b10f0(b, &x, &y);
    float c = DAT_142c86928;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return FUN_140103ee0(b, *a->out);
}
}   // namespace f4m_140107120

// @f4 0x1401071b0
namespace f4m_1401071b0 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float DAT_142c86928;
extern void FUN_1403b10f0(B140107120*, float*, float*);
extern int FUN_140103f80(B140107120*, void*);

int FUN_1401071b0(A140107120* a, B140107120* b)
{
    float x, y;
    FUN_1403b10f0(b, &x, &y);
    float c = DAT_142c86928;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return FUN_140103f80(b, *a->out);
}
}   // namespace f4m_1401071b0

// @f4 0x140107240
namespace f4m_140107240 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float DAT_142c86928;
extern void FUN_1403b10f0(B140107120*, float*, float*);
extern int FUN_140104020(B140107120*, void*);

int FUN_140107240(A140107120* a, B140107120* b)
{
    float x, y;
    FUN_1403b10f0(b, &x, &y);
    float c = DAT_142c86928;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return FUN_140104020(b, *a->out);
}
}   // namespace f4m_140107240

// @f4 0x1401072d0
namespace f4m_1401072d0 {
// addr: 0x140107120
// src: reasoned name

struct A140107120 { float* min; float* max; void** out; };
struct B140107120 { char pad[0x50]; };
struct Pair140107120 { float a, b; };
extern float DAT_142c86928;
extern void FUN_1403b10f0(B140107120*, float*, float*);
extern int FUN_1401040c0(B140107120*, void*);

int FUN_1401072d0(A140107120* a, B140107120* b)
{
    float x, y;
    FUN_1403b10f0(b, &x, &y);
    float c = DAT_142c86928;
    Pair140107120 p = { x, y };
    Pair140107120 q = { c + x, c + y };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return 1;
    return FUN_1401040c0(b, *a->out);
}
}   // namespace f4m_1401072d0

// @f4 0x140107360
namespace f4m_140107360 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140107360Functor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
};

class BGSKeyword;
class TBO_InstanceData;

class BGSKeywordForm {
public:
    virtual void Unknown00();
    virtual bool HasKeyword(const BGSKeyword* akKeyword, const TBO_InstanceData* akData) const;
};

class TESObjectREFR {
public:
    char pad00[0x28];
    volatile long refCount;
    char pad2c[0x24];
    BGSKeywordForm keywordForm;
};

template <class T>
class NiPointer {
public:
    __forceinline NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        ptr = object;
    }

    T* ptr;
};

namespace {

struct CollectReferences {
    BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>& references;

    __forceinline void operator()(NiPointer<TESObjectREFR>& aspRef) const
    {
        uint32_t capacity = references.capacity;
        BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>& array = references;
        Unknown140107360Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &array;
        uint32_t index = array.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&array.Data()[index]) NiPointer<TESObjectREFR>(aspRef);
        }
    }
};

template <class Collector>
struct FilterReferencesForAllKeywordsOfSet {
    const BSTArray<BGSKeyword*, BSScrapArrayAllocator>& keywords;
    Collector& collector;

    int operator()(NiPointer<TESObjectREFR>& aspRef) const;
};

// src: PC_PDB_2019 0x140107360
template <class Collector>
int FilterReferencesForAllKeywordsOfSet<Collector>::operator()(NiPointer<TESObjectREFR>& aspRef) const
{
    if (aspRef.ptr) {
        bool hasAll = true;
        for (uint32_t i = 0; i < keywords.size && hasAll; ++i) {
            BGSKeywordForm& form = aspRef.ptr->keywordForm;
            hasAll = form.HasKeyword(keywords.Data()[i], 0);
        }
        if (hasAll) {
            collector(aspRef);
        }
    }
    return 1;
}

template int FilterReferencesForAllKeywordsOfSet<CollectReferences>::operator()(NiPointer<TESObjectREFR>&) const;

} // namespace
}   // namespace f4m_140107360

// @f4 0x140107570
namespace f4m_140107570 {
extern "C" int FUN_1401091f0(__int64, __int64);

static __forceinline void Help_1(unsigned int& v1008, __int64& v1005, __int64& v1009, __int64& v1003)
{
    v1008 = (unsigned int)(*(int*)((char*)(v1005) + 24));
    v1009 = (__int64)(*(__int64*)((char*)(v1003) + 224));
}

static __forceinline void Help_2(__int64& v1011, __int64 v1005, unsigned int& v1006, __int64 v1010, __int64 v1009, unsigned int v1007)
{
    v1011 = (__int64)(*(__int64*)((char*)(v1005) + 8));
    v1006 = (unsigned int)(((__int64)*(__int64*)((char*)(v1010) + v1011) == v1009) ? v1007 : v1006);
}
static inline void Help_3(__int64& v1004, __int64 a0, __int64& v1003, __int64 a1)
{
    v1004 = (__int64)((__int64)(a0));
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
}

int FUN_140107570(__int64 a0, __int64 a1, int a2)
{
    
    __int64 v1004;
    __int64 v1005;
    
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    
    
    __int64 v1012;
    __int64 v1013;
    unsigned int v1027;
    unsigned int v1030;
    __int64 v1003;
    v1004 = (__int64)((__int64)(a0));
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    __int64 v1011;
    if (v1003 != (__int64)0) {
        __int64 v1010;
        unsigned int v1006;
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
        v1006 = (unsigned int)((int)(-1));
        v1007 = (unsigned int)((unsigned int)0);
        {
            unsigned int& v1008_in1 = v1008;
            __int64& v1005_in1 = v1005;
            __int64& v1009_in1 = v1009;
            __int64& v1003_in1 = v1003;
            v1008_in1 = (unsigned int)(*(int*)((char*)(v1005_in1) + 24));
            v1009_in1 = (__int64)(*(__int64*)((char*)(v1003_in1) + 224));
        }
        if (v1008 != (unsigned int)0) {
            v1010 = (unsigned int)(v1007);
            L1401075a3:;
            if (v1006 == (unsigned int)(-1)) {
                Help_2(v1011, v1005, v1006, v1010, v1009, v1007);
                v1007 = (unsigned int)(v1007 + (unsigned int)1);
                v1010 = (__int64)(v1010 + (__int64)8);
                if (v1007 < v1008) goto L1401075a3;
                if (v1006 == (unsigned int)(-1)) {
                  ;
          {
            v1027 = (unsigned int)((int)1);
          return (int)((int)(v1027));
          }
                }
            }
            v1012 = (__int64)(*(__int64*)((char*)(v1004) + 8));
            v1013 = (__int64)(*(__int64*)((char*)(v1012)));
            FUN_1401091f0((__int64)(v1013), (__int64)((__int64)(a1)));
        }
        ;
        v1027 = (unsigned int)((int)1);
        return (int)((int)(v1027));
    }
    else {
    v1030 = (unsigned int)((int)1);
    return (int)((int)(v1030));
}
}
}   // namespace f4m_140107570

// @f4 0x1401075f0
namespace f4m_1401075f0 {
class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) const { return static_cast<T*>(this->data)[i]; }
    uint32_t GetItemIndex(const T& aItem) const {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i) {
            if ((*this)[i] == aItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

template <class T>
class NiPointer_1401075f0 {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
enum ForEachResult_1401075f0 {
    Stop = 0,
    Continue = 1,
};
}

// Only the base object pointer at +0xE0 (OBJ_REFR::objectReference) is read here.
class TESObjectREFR_1401075f0 {
public:
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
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
    TESBoundObject* pObjectReference;
};

// The set of base objects the filter accepts; its object array starts at +0x8.
struct BaseObjectSet_1401075f0 {
    void* pUnknown00;
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> Objects;
};

// `anonymous namespace'::FindClosestReference (placeholder name).
struct FindClosestReference_1401075f0;

// `anonymous namespace'::FindClosestReference::operator()
BSContainer::ForEachResult_1401075f0 FUN_140108300(FindClosestReference_1401075f0* apThis, NiPointer_1401075f0<TESObjectREFR_1401075f0>& aspRef);

// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference>
struct FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_1401075f0 {
    BSContainer::ForEachResult_1401075f0 FUN_1401075f0(NiPointer_1401075f0<TESObjectREFR_1401075f0>& aspRef) const;

    const BaseObjectSet_1401075f0* pSet;
    FindClosestReference_1401075f0* pFunctor;
};

// addr: 0x1401075f0
// src: public PC_PDB_2019 0x1401075f0
// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>::operator()
BSContainer::ForEachResult_1401075f0 FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_1401075f0::FUN_1401075f0(
    NiPointer_1401075f0<TESObjectREFR_1401075f0>& aspRef) const {
    BSContainer::ForEachResult_1401075f0 eResult = BSContainer::Continue;
    if (aspRef) {
        if (pSet->Objects.GetItemIndex(aspRef->GetObjectReference()) != (uint32_t)-1) {
            eResult = FUN_140108300(pFunctor, aspRef);
        }
    }
    return eResult;
}
}   // namespace f4m_1401075f0

// @f4 0x140107750
namespace f4m_140107750 {
extern "C" uint32_t FUN_140108300(void* visitor, void** reference);

// src: reasoned name from the owner check and reference-counted visit.
uint32_t VisitReferenceIfOwnerMatches(const uintptr_t* context, void* reference)
{
    uint32_t result = 1;
    void* heldReference = reference;

    if (reference) {
        unsigned char* object = static_cast<unsigned char*>(reference);
        _InterlockedIncrement(reinterpret_cast<long*>(object + 0x28));

        if (*reinterpret_cast<const uintptr_t*>(object + 0xE0) == context[0]) {
            result = FUN_140108300(reinterpret_cast<void*>(context[1]), &heldReference);
        }

        unsigned char* handle = object + 0x20;
        uint32_t remaining = static_cast<uint32_t>(
            _InterlockedExchangeAdd(reinterpret_cast<long*>(handle + 8), -1)) - 1;
        if ((remaining & 0x3FF) == 0) {
            typedef void (*HandleMethod)(void*);
            (*reinterpret_cast<HandleMethod**>(handle))[1](handle);
        }
    }

    return result;
}
}   // namespace f4m_140107750
