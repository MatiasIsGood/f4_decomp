// src/f4staging/f4blk_140dd0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x140dd5060
namespace f4m_140dd5060 {
// FUN_140dd5060: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd4f80, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd5060 {
public:
    virtual ~Result_140dd5060();

    volatile long refCount;  // 08
};

void FUN_140dd4f80(Result_140dd5060* a_result, void* a_arg);

class Object_140dd5060 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd5060** a_result);  // 20

    void FUN_140dd5060(void* a_arg);
};

void Object_140dd5060::FUN_140dd5060(void* a_arg)
{
    Result_140dd5060* result = 0;
    if (Unk04(&result)) {
        FUN_140dd4f80(result, a_arg);
    }
    Result_140dd5060* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd5060

// @f4 0x140dd5190
namespace f4m_140dd5190 {
// FUN_140dd5190: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd50b0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd5190 {
public:
    virtual ~Result_140dd5190();

    volatile long refCount;  // 08
};

void FUN_140dd50b0(Result_140dd5190* a_result, void* a_arg);

class Object_140dd5190 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd5190** a_result);  // 20

    void FUN_140dd5190(void* a_arg);
};

void Object_140dd5190::FUN_140dd5190(void* a_arg)
{
    Result_140dd5190* result = 0;
    if (Unk04(&result)) {
        FUN_140dd50b0(result, a_arg);
    }
    Result_140dd5190* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd5190

// @f4 0x140dd52c0
namespace f4m_140dd52c0 {
// FUN_140dd52c0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd51e0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd52c0 {
public:
    virtual ~Result_140dd52c0();

    volatile long refCount;  // 08
};

void FUN_140dd51e0(Result_140dd52c0* a_result, void* a_arg);

class Object_140dd52c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd52c0** a_result);  // 20

    void FUN_140dd52c0(void* a_arg);
};

void Object_140dd52c0::FUN_140dd52c0(void* a_arg)
{
    Result_140dd52c0* result = 0;
    if (Unk04(&result)) {
        FUN_140dd51e0(result, a_arg);
    }
    Result_140dd52c0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd52c0

// @f4 0x140dd53f0
namespace f4m_140dd53f0 {
// FUN_140dd53f0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd5310, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd53f0 {
public:
    virtual ~Result_140dd53f0();

    volatile long refCount;  // 08
};

void FUN_140dd5310(Result_140dd53f0* a_result, void* a_arg);

class Object_140dd53f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd53f0** a_result);  // 20

    void FUN_140dd53f0(void* a_arg);
};

void Object_140dd53f0::FUN_140dd53f0(void* a_arg)
{
    Result_140dd53f0* result = 0;
    if (Unk04(&result)) {
        FUN_140dd5310(result, a_arg);
    }
    Result_140dd53f0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd53f0

// @f4 0x140dd5520
namespace f4m_140dd5520 {
// A reference-counted object: virtual destructor, count at +8.
struct RefCountedObject
{
	virtual ~RefCountedObject();

	volatile long refCount;
};

struct Provider
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual bool GetObject(RefCountedObject** a_out);

	void FUN_140dd5520(void* a_target);
};

void FUN_140dd5440(RefCountedObject* a_object, void* a_target);

// Fetches the provider's object (virtual slot 4, which hands back a reference) and, when it succeeds, applies it to
// the target; then drops the reference.
void Provider::FUN_140dd5520(void* a_target)
{
	RefCountedObject* object = 0;
	if (GetObject(&object))
		FUN_140dd5440(object, a_target);
	RefCountedObject* release = object;
	if (release && _InterlockedDecrement(&release->refCount) == 0)
		delete release;
}
}   // namespace f4m_140dd5520

// @f4 0x140dd5650
namespace f4m_140dd5650 {
// Reference-counted object; the count sits right after the vtable pointer.
struct Counted {
    virtual void Delete(int32_t flags);
    long refCount;
};

// Source of a counted object; GetObject fills the output pointer and reports success.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool GetObject(Counted** out);
};

void FUN_140dd5570(Counted* object, void* context);

// Fetches an object from the source, hands it to FUN_140dd5570 when available, then releases it.
void FUN_140dd5650(Source* source, void* context)
{
    Counted* object = nullptr;
    if (source->GetObject(&object)) {
        FUN_140dd5570(object, context);
    }
    Counted* held = object;
    if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0) {
        held->Delete(1);
    }
}
}   // namespace f4m_140dd5650

// @f4 0x140dd5780
namespace f4m_140dd5780 {
// FUN_140dd5780: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd56a0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd5780 {
public:
    virtual ~Result_140dd5780();

    volatile long refCount;  // 08
};

void FUN_140dd56a0(Result_140dd5780* a_result, void* a_arg);

class Object_140dd5780 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd5780** a_result);  // 20

    void FUN_140dd5780(void* a_arg);
};

void Object_140dd5780::FUN_140dd5780(void* a_arg)
{
    Result_140dd5780* result = 0;
    if (Unk04(&result)) {
        FUN_140dd56a0(result, a_arg);
    }
    Result_140dd5780* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd5780

// @f4 0x140dd58b0
namespace f4m_140dd58b0 {
// FUN_140dd58b0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd57d0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd58b0 {
public:
    virtual ~Result_140dd58b0();

    volatile long refCount;  // 08
};

void FUN_140dd57d0(Result_140dd58b0* a_result, void* a_arg);

class Object_140dd58b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd58b0** a_result);  // 20

    void FUN_140dd58b0(void* a_arg);
};

void Object_140dd58b0::FUN_140dd58b0(void* a_arg)
{
    Result_140dd58b0* result = 0;
    if (Unk04(&result)) {
        FUN_140dd57d0(result, a_arg);
    }
    Result_140dd58b0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd58b0

// @f4 0x140dd5900
namespace f4m_140dd5900 {
class RefCountedObject140dd5900 {
public:
    virtual ~RefCountedObject140dd5900();
    volatile long refCount;
};

class ObjectSource140dd5900 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool GetObject(RefCountedObject140dd5900** out);
};

extern void FUN_140dd4b90(RefCountedObject140dd5900* object, void* target);

// src: reasoned name (fetches the source's object and applies it to the target)
void FUN_140dd5900(ObjectSource140dd5900* source, void* target)
{
    RefCountedObject140dd5900* object = 0;
    if (source->GetObject(&object)) {
        FUN_140dd4b90(object, target);
    }
    RefCountedObject140dd5900* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        delete released;
    }
}
}   // namespace f4m_140dd5900

// @f4 0x140dd5950
namespace f4m_140dd5950 {
// FUN_140dd5950: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd4c70, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd5950 {
public:
    virtual ~Result_140dd5950();

    volatile long refCount;  // 08
};

void FUN_140dd4c70(Result_140dd5950* a_result, void* a_arg);

class Object_140dd5950 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd5950** a_result);  // 20

    void FUN_140dd5950(void* a_arg);
};

void Object_140dd5950::FUN_140dd5950(void* a_arg)
{
    Result_140dd5950* result = 0;
    if (Unk04(&result)) {
        FUN_140dd4c70(result, a_arg);
    }
    Result_140dd5950* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd5950

// @f4 0x140dd59a0
namespace f4m_140dd59a0 {
// FUN_140dd59a0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140dd4d70, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dd59a0 {
public:
    virtual ~Result_140dd59a0();

    volatile long refCount;  // 08
};

void FUN_140dd4d70(Result_140dd59a0* a_result, void* a_arg);

class Object_140dd59a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dd59a0** a_result);  // 20

    void FUN_140dd59a0(void* a_arg);
};

void Object_140dd59a0::FUN_140dd59a0(void* a_arg)
{
    Result_140dd59a0* result = 0;
    if (Unk04(&result)) {
        FUN_140dd4d70(result, a_arg);
    }
    Result_140dd59a0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dd59a0

// @f4 0x140dd59f0
namespace f4m_140dd59f0 {
// src: PC_PDB_2019 0x140dd59f0 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_1458e2998;
uint64_t FUN_140dd7a10(uint64_t, uint8_t, uint8_t*);
void FUN_1402f7b50(uint8_t*, uint8_t*, uint8_t*);

uint32_t FUN_140dd59f0(uint8_t* a0, uint64_t a1)
{
    uint64_t l28[2];
    uint64_t l18[2];
    uint8_t h8;
    uint64_t h10;
    uint64_t t0;
    uint32_t result;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint64_t t5;
    t0 = *(uint64_t*)(a0 + 0x300);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)(uint8_t*)&h8;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = a1;
    h10 = (uint64_t)((uint8_t*)l28);
    h8 = (uint8_t)0x0;
    result = (uint32_t)FUN_140dd7a10(t0, (uint8_t)0x2b, (uint8_t*)&h10);
    if (result == 1 && h8 == 0 && (*(uint32_t*)(a0 + 0x130) & 0xe000000) != 0) {
        FUN_1402f7b50(((uint8_t*)l18), 0, 0);
        uint32_t state = (*(uint32_t*)(a0 + 0x130) >> 25) & 7;
        if (state >= 9 && state <= 11) {
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a1);
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x510))(t2);
            ((void (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x768))(*(uint64_t*)((uint8_t*)(uint8_t*)a1), r4, DAT_1458e2998);
        }
        t5 = *(uint64_t*)((uint8_t*)l18 + 0x8);
        if ((t5 != (uint64_t)0)) {
            if ((_InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8)) == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
            }
        }
        return 1;
    }
    return result;
}
}   // namespace f4m_140dd59f0

// @f4 0x140dd5ac0
namespace f4m_140dd5ac0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140dd5ac0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140dd5ac0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140dd5ac0

// @f4 0x140dd5b90
namespace f4m_140dd5b90 {
extern "C" void FUN_140402d50(void* a, void* b, void* c, void* d);
extern "C" void FUN_1401c3240(void* a, uint32_t b, void* c);

struct Cls_140dd5b90 {
    uint8_t unk00[0x40];
    uint8_t unk40[0x2c * 0x58];
};

struct Cls_140dd5b90_arg {
    uint8_t unk00[8];
    void** unk08;
    void* unk10;
};

extern "C" void FUN_140dd5b90(Cls_140dd5b90* self, Cls_140dd5b90_arg* arg)
{
    void* rsi = arg;
    uint32_t edi = 0;
    uint8_t* rbx = self->unk40;
    for (;;) {
        void* r8 = *reinterpret_cast<void**>(rbx - 0x20);
        if (r8 != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 8);
            void* rdx = *reinterpret_cast<void**>(rbx);
            rcx = *reinterpret_cast<void**>(rcx);
            FUN_140402d50(rcx, rdx, r8, nullptr);
        }
        void* r8b = *reinterpret_cast<void**>(rbx);
        void* rcx2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x10);
        FUN_1401c3240(rcx2, edi, r8b);
        ++edi;
        rbx += 0x58;
        if (edi >= 0x2c) break;
    }
}
}   // namespace f4m_140dd5b90

// @f4 0x140dd5c00
namespace f4m_140dd5c00 {
// The object's vtable: slot 1 takes the index and reports whether to stop.
// src: reasoned name
struct ObjectVtbl {
    void* m_pad00;
    bool (*slot1)(void* self, int iIndex);   // +0x08
};

// The object iterated by the loop.  src: reasoned name
struct Object {
    ObjectVtbl* m_pVTable;   // +0x00
};

// Calls slot 1 for indices 0..3 until it reports false.  src: reasoned name
//
// Keeping the previous result in a bool loop variable reproduces the game's
// `mov al,1; test al,al; ... jl` loop with the condition at the top.
void FUN_140dd5c00(void* pUnused, Object* pObject)
{
    (void)pUnused;

    bool bContinue = true;
    for (int i = 0; i < 4 && bContinue; i++)
        bContinue = pObject->m_pVTable->slot1(pObject, i);
}
}   // namespace f4m_140dd5c00

// @f4 0x140dd5c40
namespace f4m_140dd5c40 {
struct Obj
{
    virtual void V0();
    virtual bool V1(int i);
};

void FUN_140dd5c40(void* self, Obj* obj)
{
    bool ok = true;
    for (int i = 0; i < 4; ++i)
    {
        if (!ok)
            break;
        ok = obj->V1(i);
    }
}
}   // namespace f4m_140dd5c40

// @f4 0x140dd5c80
namespace f4m_140dd5c80 {
struct Obj
{
    virtual void V0();
    virtual bool V1(int i);
};

void FUN_140dd5c80(void* self, Obj* obj)
{
    bool ok = true;
    for (int i = 0; i < 4; ++i)
    {
        if (!ok)
            break;
        ok = obj->V1(i);
    }
}
}   // namespace f4m_140dd5c80

// @f4 0x140dd5cc0
namespace f4m_140dd5cc0 {
extern const char* FUN_141b41fe0(const BSFixedString* apString);    // BSFixedString::QString
extern unsigned int FUN_141b42170(const BSFixedString* apString);   // BSFixedString::QLength
extern BSFixedString DAT_145ac67a8;   // "FXPickEndNode" prefix

struct AxisValue
{
    __m128 data;
    AxisValue(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
    AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> AxisValue splat() const
    {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};

class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];

    __m128 vector() const { return _mm_load_ps(m_pt); }
    operator __m128() const { return vector(); }
    NiPoint4& operator=(__m128 v)
    {
        _mm_store_ps(m_pt, v);
        return *this;
    }
    NiPoint4& operator=(const NiPoint4& rhs)
    {
        m_pt[0] = rhs.m_pt[0];
        m_pt[1] = rhs.m_pt[1];
        m_pt[2] = rhs.m_pt[2];
        m_pt[3] = rhs.m_pt[3];
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3() {}
    NiMatrix3(__m128 x, __m128 y, __m128 z)
    {
        m_pEntry[2] = z;
        m_pEntry[1] = y;
        m_pEntry[0] = x;
    }

    bool Inverse(NiMatrix3& arInverse) const;

    static NiMatrix3 Zero()
    {
        NiMatrix3 kResult;
        kResult.m_pEntry[0] = _mm_setzero_ps();
        kResult.m_pEntry[1] = _mm_setzero_ps();
        kResult.m_pEntry[2] = _mm_setzero_ps();
        return kResult;
    }

    NiMatrix3 Inverse() const
    {
        NiMatrix3 kInverse;
        if (!Inverse(kInverse)) {
            return Zero();
        }
        return NiMatrix3(kInverse.m_pEntry[0].vector(), kInverse.m_pEntry[1].vector(),
                         kInverse.m_pEntry[2].vector());
    }

    NiMatrix3 operator*(const NiMatrix3& arRight) const
    {
        NiMatrix3 kProduct;
        AxisValue xAxis = AxisValue(m_pEntry[0].vector());
        AxisValue yAxis = AxisValue(m_pEntry[1].vector());
        AxisValue zAxis = AxisValue(m_pEntry[2].vector());
        AxisValue first(arRight.m_pEntry[0].vector());
        AxisValue second(arRight.m_pEntry[1].vector());
        AxisValue firstX = first.splat<0>() * xAxis;
        kProduct.m_pEntry[0] = (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
        kProduct.m_pEntry[1] = (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis;
        AxisValue third(arRight.m_pEntry[2].vector());
        kProduct.m_pEntry[2] = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis;
        return kProduct;
    }
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiRTTI;
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    unsigned int m_uiRefCount;   // 0x08
    BSFixedString m_kName;       // 0x10
    void* m_spControllers;       // 0x18
    void* m_pExtra;              // 0x20
    NiNode* m_pkParent;          // 0x28
    NiTransform m_kLocal;        // 0x30
    NiTransform m_kWorld;        // 0x70
    char padB0[0x70];            // 0xB0
};

class NiTObjectArray
{
public:
    void* vtable;
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiNode : public NiAVObject
{
public:
    NiTObjectArray m_kChildren;   // 0x120
};

struct ChildIterator
{
    NiNode* pNode;
    unsigned int uiIndex;

    explicit ChildIterator(NiNode* apNode) : pNode(apNode), uiIndex(0) {}
    void Advance() { ++uiIndex; }
    bool Read(NiAVObject*& arpChild) const
    {
        if (uiIndex >= pNode->m_kChildren.m_usSize) {
            return false;
        }
        arpChild = pNode->m_kChildren.m_pBase[uiIndex];
        return true;
    }
};

struct PickEndClosure
{
    const NiPoint3* pTranslate;
    const NiMatrix3* pRotate;
};

// NiNode::ForEachChild<lambda> with the lambda inlined, written as a plain function over its closure.
// src: PC_PDB_2019 0x140dd5cc0
BSContainer::ForEachResult FUN_140dd5cc0(NiNode* apNode, const PickEndClosure* apFunctor)
{
    ChildIterator it(apNode);
    NiAVObject* pChild;
    for (; it.Read(pChild); it.Advance()) {
        if (!pChild || !pChild->IsNode() || !FUN_141b41fe0(&pChild->m_kName)) {
            continue;
        }

        const char* pPrefix = FUN_141b41fe0(&DAT_145ac67a8);
        const char* pName = FUN_141b41fe0(&pChild->m_kName);
        if (_strnicmp(pName, pPrefix, FUN_141b42170(&DAT_145ac67a8)) == 0) {
            pChild->m_kLocal.m_Translate = *apFunctor->pTranslate;
            pChild->m_kLocal.m_Rotate = pChild->m_pkParent->m_kWorld.m_Rotate.Inverse() * *apFunctor->pRotate;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140dd5cc0
