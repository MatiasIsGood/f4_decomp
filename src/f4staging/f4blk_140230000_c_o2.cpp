// src/f4staging/f4blk_140230000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14023c300
namespace f4m_14023c300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_14023c300(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    return 1;
}
}   // namespace f4m_14023c300

// @f4 0x14023c350
namespace f4m_14023c350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14023a900(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_14023c350(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14023a900(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_14023c350

// @f4 0x14023c3a0
namespace f4m_14023c3a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14023abc0(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_14023c3a0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14023abc0(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_14023c3a0

// @f4 0x14023c520
namespace f4m_14023c520 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Node_14023c520
{
    char pad00[8];
    char value[1];              // 0x08
};

void FUN_140239b10(void* value);

int FUN_14023c520(void* owner, void* unused, Node_14023c520* node)
{
    if (node)
    {
        FUN_140239b10(node->value);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
    return 1;
}
}   // namespace f4m_14023c520

// @f4 0x14023c570
namespace f4m_14023c570 {
uint64_t FUN_1401f7440(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t FUN_14023c570(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    FUN_1401f7440(value4, value3, value1, 0, 1);
    return 1;
}
}   // namespace f4m_14023c570

// @f4 0x14023c5a0
namespace f4m_14023c5a0 {
class DispatchInterface14023c5a0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_14023c5a0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    if (!(value3 != 0)) {
        std::_Xbad_function_call();
    }
    return reinterpret_cast<DispatchInterface14023c5a0_21*>(value3)->Invoke();
}
}   // namespace f4m_14023c5a0

// @f4 0x14023c5d0
namespace f4m_14023c5d0 {
namespace BSContainer {
enum ForEachResult : int;
}

class TESObjectREFR;

struct ScrapSetLambda_14023c5d0 {
    TESObjectREFR* value;
};

struct ScrapSetShim_14023c5d0 {
    ScrapSetLambda_14023c5d0* lambda;
};

struct ScrapSetNodeVtable_14023c5d0 {
    char pad00[0x460];
    TESObjectREFR* (*Visit)(void* self, TESObjectREFR* value);
};

struct ScrapSetNode_14023c5d0 {
    ScrapSetNodeVtable_14023c5d0* vtable;
};

void FUN_14022b440(TESObjectREFR* result, TESObjectREFR* const* value);

class BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3 {
public:
    // src: PC_PDB_2019 0x14023c5d0
    BSContainer::ForEachResult operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const;
};

BSContainer::ForEachResult BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3::operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const
{
    const ScrapSetShim_14023c5d0* shim = (const ScrapSetShim_14023c5d0*)this;
    ScrapSetNode_14023c5d0* node = (ScrapSetNode_14023c5d0*)akKey;
    if (node != nullptr) {
        TESObjectREFR* value = shim->lambda->value;
        TESObjectREFR* result = node->vtable->Visit(node, value);
        FUN_14022b440(result, &value);
    }
    return (BSContainer::ForEachResult)1;
}
}   // namespace f4m_14023c5d0

// @f4 0x14023c660
namespace f4m_14023c660 {
uint64_t FUN_140152c90(uint32_t);

bool FUN_14023c660(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = FUN_140152c90(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(value4) = callResult1;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    return value7 == static_cast<uint64_t>(0);
}
}   // namespace f4m_14023c660

// @f4 0x14023c6a0
namespace f4m_14023c6a0 {
struct Object;
struct Arg1;
struct Type2_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type2_0
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_140203c80(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_14023c6a0(Object* apThis, Arg1* apArg1)
{
	FUN_140203c80(apThis->p0->u0, apArg1->u0, apThis->p0->u8);
	return 1;
}
}   // namespace f4m_14023c6a0

// @f4 0x14023c6d0
namespace f4m_14023c6d0 {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_8;
struct Type4_0;
struct Type5_10;
struct Type6_30;
struct Type7_18;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	Type4_0* p0;
	Type3_8* p8;
	Type5_10* p10;
	Type7_18* p18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Type6_30* p30;
};

struct Arg1
{
	unsigned int u0;
};

struct Type3_8
{
	unsigned __int64 u0;
};

struct Type4_0
{
	unsigned __int64 u0;
};

struct Type5_10
{
	unsigned __int64 u0;
};

struct Type6_30
{
	unsigned char u0;
};

struct Type7_18
{
	unsigned char u0;
};

unsigned __int64 FUN_140152c90(unsigned int);
unsigned char FUN_140241670(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

unsigned int FUN_14023c6d0(Object* apThis, Arg1* apArg1)
{
	Type1_0* v0 = apThis->p0;
	unsigned __int64 r0 = FUN_140152c90(apArg1->u0);
	unsigned __int64 v1 = v0->p8->u0;
	unsigned __int64 v2;
	v2 = r0;
	if (v0->p0->u0 != v1 || r0 != v0->p10->u0)
	{
	unsigned char r1 = FUN_140241670(v0->u20, r0, v0->u28, v1, v0->p10->u0, (unsigned char)v0->p30->u0);
	v0->p18->u0 = (unsigned char)r1;
	v2 = r1;
	}
	return !v0->p18->u0;
}
}   // namespace f4m_14023c6d0

// @f4 0x14023c740
namespace f4m_14023c740 {
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct CollectFunctor {
    uint32_t FUN_14023c740(void* const* item);

    ScrapPointerArray** array;
};

// Appends the item to the scrap array and keeps visiting.
uint32_t CollectFunctor::FUN_14023c740(void* const* item) {
    ScrapPointerArray* target = *array;
    uint32_t index = target->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&target->allocator), target->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = &static_cast<void**>(target->allocator.data)[index];
        new (slot) void*(*item);
    }
    return 1;
}
}   // namespace f4m_14023c740

// @f4 0x14023c800
namespace f4m_14023c800 {
// FUN_14023c800: form visitor: records the form id of every form the owner accepts. Always
// continues.

struct VisitedForm
{
    unsigned char pad00[0x14];
    unsigned int formID;
};

struct FormIDList
{
    void FUN_14021ed80(unsigned int* a_formID);
};

struct FormOwner
{
    bool FUN_140241910(VisitedForm* a_form);

    unsigned char pad00[0x50];
    FormIDList ids;
};

struct FormIDCollector
{
    unsigned int FUN_14023c800(VisitedForm** a_form);

    FormOwner** owner;
};

unsigned int FormIDCollector::FUN_14023c800(VisitedForm** a_form)
{
    VisitedForm* form = *a_form;
    FormOwner** ownerRef = owner;
    if (form && (*ownerRef)->FUN_140241910(form)) {
        unsigned int formID = form->formID;
        (*ownerRef)->ids.FUN_14021ed80(&formID);
    }
    return 1;
}
}   // namespace f4m_14023c800

// @f4 0x14023c880
namespace f4m_14023c880 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_14023c880(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14023c880

// @f4 0x14023c8a0
namespace f4m_14023c8a0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_14023c8a0(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14023c8a0

// @f4 0x14023c9f0
namespace f4m_14023c9f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj38
{
    int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
    unsigned char m6; // +0x6
};


extern int DAT_1438cce04;
extern int DAT_1458df5fc;
void* FUN_14000ab60(Object*, void*);
unsigned char FUN_1402003e0(void*, void*, int, void*, void*);
void* FUN_1402077d0(void*, Object*, void*);
void* FUN_14022a2a0(int);
void* FUN_140246cc0(void*, void*);

void FUN_14023c9f0(void* apThis, Object* ahRef, void* arContactPoint)
{
    int tmp;
    void* tmp2;
    unsigned char tmp3;
    int tmp4;
    StackObj38 tmp5;
    tmp = ahRef->m0;
    FUN_1402077d0(&tmp, ahRef, arContactPoint);
    tmp2 = 0;
    FUN_14000ab60(ahRef, &tmp2);
    tmp4 = 0;
    tmp3 = 0;
    Object2* value3 = (Object2*)tmp2;
    unsigned char result3 = FUN_1402003e0(tmp2, arContactPoint, 0, &tmp4, &tmp3);
    if (result3 != 0)
    {
        int value5 = DAT_1458df5fc;
        DAT_1458df5fc = tmp4;
        if (tmp4 != value5)
        {
            tmp5.m4 = 0x0; tmp5.m4_hi = 0x0;
            tmp5.m6 = 1;
            tmp5.m0 = DAT_1438cce04;
            void* result4 = FUN_14022a2a0(value5);
            FUN_140246cc0(result4, &tmp5);
        }
    }
    if (value3 != 0)
    {
        Object3* sub = (Object3*)&value3->m20;
        long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_14023c9f0

// @f4 0x14023cac0
namespace f4m_14023cac0 {
// addr: 0x14023cac0
// src: reasoned from disassembly; PC_PDB_2019 0x14023cac0 (SplineUtils::GatherDirectlyConnectedSplines call operator)

class BSScrapArrayAllocator;

struct BSHandleRefObject_14023cac0 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14023cac0 {
    char pad00[0x20];
    BSHandleRefObject_14023cac0 handleRef;
};

struct NiPointer_14023cac0 {
    TESObjectREFR_14023cac0* m_pObject;
};

struct GatherDirectlyConnectedSplines_14023cac0 {
    void* allocator;
    uint32_t* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ab60(const uint32_t& handle, TESObjectREFR_14023cac0*& out);

int FUN_14023cac0(GatherDirectlyConnectedSplines_14023cac0* self, const uint32_t& ahSplineRef, uint32_t)
{
    TESObjectREFR_14023cac0* raw = 0;
    FUN_14000ab60(ahSplineRef, raw);
    NiPointer_14023cac0 spwireSpline;
    spwireSpline.m_pObject = raw;
    if (spwireSpline.m_pObject) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
            reinterpret_cast<BSScrapArrayAllocator*>(self));
        uint32_t index = self->base.AddUninitialized(functor, self->capacity, 4);
        if (index != 0xffffffff) {
            uint32_t* slot = &self->data[index];
            if (slot != NULL) {
                *slot = ahSplineRef;
            }
        }
        BSHandleRefObject_14023cac0* ref = &spwireSpline.m_pObject->handleRef;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
            ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace f4m_14023cac0

// @f4 0x14023cc30
namespace f4m_14023cc30 {
// addr: 0x14023cc30
// src: public symbol name, PC_PDB_2019 0x14023cc30 (Workshop::RecalculateResourcesLinkedRefChildVisitor call operator)

struct BSHandleRefObject_14023cc30 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14023cc30 {
    char pad00[0x10];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    BSHandleRefObject_14023cc30 handleRef;
    char pad30[0x16c - 0x30];
    uint32_t flags16c;
    uint32_t field170;
};

template <class T> struct NiPointer_14023cc30 {
    T* m_pObject;

    ~NiPointer_14023cc30() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_14023cc30* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
};

struct RefArray_14023cc30 {
    TESObjectREFR_14023cc30** data;
    char pad08[8];
    uint32_t count;

    TESObjectREFR_14023cc30** begin() const { TESObjectREFR_14023cc30** p = 0; if (count) p = data; return p; }
    TESObjectREFR_14023cc30** end() const { TESObjectREFR_14023cc30** p = 0; if (count) p = data + count; return p; }
};

struct TESDataHandler_14023cc30 {
    char pad00[0x998];
    RefArray_14023cc30 refs;
};

struct Lambda_14023cc30 {
    NiPointer_14023cc30<TESObjectREFR_14023cc30>* item;
    void* visitor;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
extern "C" bool FUN_14000ab60(uint32_t& handle, TESObjectREFR_14023cc30*& out) throw();
// Workshop::IsResourceObject
extern "C" bool FUN_1401f3000(TESObjectREFR_14023cc30* ref) throw();
// visitor helper
extern "C" int FUN_140210840(const Lambda_14023cc30& functor, TESObjectREFR_14023cc30* child) throw();
extern "C" TESDataHandler_14023cc30* DAT_1458cf080;

struct Visitor_14023cc30 {
    static int FUN_14023cc30(void* self, uint32_t& handle);
};

int Visitor_14023cc30::FUN_14023cc30(void* self, uint32_t& handle)
{
    NiPointer_14023cc30<TESObjectREFR_14023cc30> spitem;
    spitem.m_pObject = 0;
    FUN_14000ab60(handle, spitem.m_pObject);
    if (!spitem.m_pObject)
        return 1;

    uint32_t flags = spitem.m_pObject->formFlags;
    if (((uint8_t)(flags >> 11) & 1) || ((uint8_t)(flags >> 5) & 1))
        return 1;
    if (!FUN_1401f3000(spitem.m_pObject))
        return 1;

    Lambda_14023cc30 lambda;
    lambda.visitor = self;
    lambda.item = &spitem;

    TESDataHandler_14023cc30* dataHandler = DAT_1458cf080;
    uint32_t count = dataHandler->refs.count;
    TESObjectREFR_14023cc30** it = 0;
    TESObjectREFR_14023cc30** end = 0;
    TESObjectREFR_14023cc30**& cur = it;
    cur = dataHandler->refs.begin();
    end = dataHandler->refs.end();
    for (; cur != end; ++cur)
    {
        TESObjectREFR_14023cc30* child = *it;
        if (!child)
            continue;
        if (child->field170 != 9)
            continue;
        if ((uint8_t)(child->flags16c >> 1) & 1)
            continue;
        if (!FUN_140210840(lambda, child))
            return 1;
    }
    return 1;
}
}   // namespace f4m_14023cc30
