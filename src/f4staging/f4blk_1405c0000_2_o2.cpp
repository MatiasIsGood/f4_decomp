// src/f4staging/f4blk_1405c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1405c21b0
namespace f4m_1405c21b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf3();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object2* vf10();
};

struct Object2
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object3
{
    Object4* volatile m0; // +0x0
    char pad8[8];
    Object5* m10; // +0x10
    int FUN_1405c21b0(Object* apArg2);
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
    Object5& operator=(const Object5& rhs_) { m0 = rhs_.m0; return *this; }
};

struct Object6
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object7
{
    uint8_t pad0[0x164];
    unsigned short m164; // +0x164
};

struct StackObj20
{
    void* volatile m0; // +0x0
    void* m8; // +0x8
};

extern bool DAT_145a00ef0[];
void* FUN_1405b2380(void*, void*, int, int);
extern "C" void* FUN_1405c65b0(void*, void*);
void* FUN_1406845c0(void*, void*);
void* FUN_141b0ecc0(void*, int32_t, uint32_t) throw();
void* FUN_141b0ed40(void*);
void* FUN_141b97a10(void*, void*);
void* FUN_141d2b4b0(void*);
uint8_t FUN_141d2b550(void*, void*);
void* FUN_141d2b8b0(void*, void*, void*);
unsigned char FUN_141d2bd80(void*, void*, void*) throw();
int Object3::FUN_1405c21b0(Object* apArg2)
{
    Object7* tmp;
    
    StackObj20 tmp3;
    unsigned char tmp4;
    Object2* result;
    
    void* value3;
    void* result2;
    void* result3;
    unsigned char result4;
    void* result5;
    void* result6;
    void* result7;
    void* value10;
    unsigned char result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    result = (Object2*)apArg2->vf10();
    tmp = (Object7*)result;
    Object4* __restrict value2;
    if (result && result->m140 != 0)
    {
        Object6* tmp2;
        value2 = this->m0;
        tmp2 = 0;
        tmp3.m0 = &tmp;
        value3 = value2->m0;
        tmp3.m8 = &tmp2;
        result2 = FUN_1405c65b0(value3, &tmp3);
        if (tmp2 != 0)
        {
            result3 = FUN_141d2b4b0(tmp2);
            void* value15;
            if (result3 != 0)
            {
                tmp4 = 0;
                result4 = FUN_141d2b550(tmp2, &tmp4);
                if (result4 == 0)
                {
                    goto L_116;
                }
                if (tmp4 != 0)
                {
                    auto t1 = tmp2->m140;
                    result5 = FUN_1405b2380(t1, this->m10->m0, 0, 0);
                }
                result6 = FUN_141d2b8b0(tmp, tmp2, result3);
                value15 = result3;
            }
            else
            {
                result7 = FUN_141b0ecc0(&tmp4, (tmp->m164 + tmp->m164 * 2) << 2, 8);
                value10 = (*(void**)&tmp4);
                result8 = FUN_141d2bd80(tmp, tmp2, (*(void**)&tmp4));
                if (result8 != 0)
                {
                    result9 = FUN_141d2b8b0(tmp, tmp2, value10);
                }
                result10 = FUN_141b0ed40(&tmp4);
                value15 = value10;
            }
            L_116: ;
        }
        if (tmp)
        {
            result11 = FUN_141b97a10(tmp, DAT_145a00ef0);
            if (result11 != 0)
            {
                result12 = FUN_1406845c0(result11, tmp);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405c21b0

// @f4 0x1405c2330
namespace f4m_1405c2330 {
class DispatchInterface1405c2330_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

bool FUN_1405c2330(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value121 + 0x10);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value191 != value151)) {
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult311 = reinterpret_cast<DispatchInterface1405c2330_1f*>(arg2)->Invoke(arg2, value121);
        if (!(callResult311 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value391);
            const uint16_t value451 = *reinterpret_cast<const uint16_t*>(value421 + 0x164);
            const uint16_t value521 = *reinterpret_cast<const uint16_t*>(callResult311 + 0x164);
            if (!(value521 != static_cast<uint16_t>(static_cast<uint32_t>(value451)))) {
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                *reinterpret_cast<uint64_t*>(value611) = callResult311;
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value681);
    return value741 == static_cast<uint64_t>(0);
}
}   // namespace f4m_1405c2330

// @f4 0x1405c23f0
namespace f4m_1405c23f0 {
// src: PC_PDB_2019 0x1405c23f0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_140604da0(uint8_t*, uint32_t);
uint8_t* FUN_140606590(uint8_t*, uint32_t);

bool FUN_1405c23f0(uint8_t* a0, uint32_t a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    t0 = *(uint64_t*)(a0);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1b8);
    r2 = FUN_140606590((uint8_t*)t1, a1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x1b8);
        r5 = FUN_140604da0((uint8_t*)t4, a1);
        if (((uint64_t)r5 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x8)))) {
            t6 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)((uint8_t*)(uint8_t*)t6) = (uint8_t)0x0;
            v0 = (uint8_t*)t6;
        } else {
            v0 = r5;
        }
        v1 = v0;
    } else {
        v1 = 0;
    }
    return (*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) != (uint8_t)0x0);
}
}   // namespace f4m_1405c23f0

// @f4 0x1405c2460
namespace f4m_1405c2460 {
void FUN_1405b5560(void* object, void* context, bool flag);

int FUN_1405c2460(void** object, void* context)
{
    FUN_1405b5560(*object, context, true);
    return 1;
}
}   // namespace f4m_1405c2460

// @f4 0x1405c2490
namespace f4m_1405c2490 {
uint64_t FUN_1405b52e0(uint64_t, uint64_t, uint8_t, uint32_t, uint8_t);

uint32_t FUN_1405c2490(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1405b52e0(value1, arg2, 1, 0, 1);
    return 1;
}
}   // namespace f4m_1405c2490

// @f4 0x1405c2980
namespace f4m_1405c2980 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct TESNPC {
    SEX GetSex();  // src: PC_PDB_2019 TESActorBase::GetSex
};

// Template record holding one record per sex.
struct TemplateForm {
    char unknown0[0x218];
    void* bySex[2];
};

struct TemplateEntry {
    void* key;
    TemplateForm* form;
};

struct TemplateArray {
    TemplateEntry* entries;
    unsigned int capacity;
    unsigned int padding;
    unsigned int count;

    unsigned int GetSize() const { return count; }
    TemplateEntry& operator[](unsigned int idx) { return entries[idx]; }
};

struct ActorForm {
    char unknown0[0x1a];
    unsigned char formType;
    char unknown1[0x2a8 - 0x1b];
    TemplateArray templates;
};

struct TemplateLambda {
    void** result;
    TESNPC* npc;
    TemplateForm** found;

    int operator()(ActorForm*& arItem) const;
};

// src: PC_PDB_2019 0x1405c2980
int TemplateLambda::operator()(ActorForm*& arItem) const
{
        int keepGoing = 1;
        if (arItem && arItem->formType == 0x1d) {
            TemplateArray* list = &arItem->templates;
            unsigned int n = list ? list->GetSize() : 0;
            if (n != 0) {
                for (unsigned int i = 0; keepGoing == 1 && i < n; ++i) {
                    TemplateForm* form = list->entries[i].form;
                    *result = form->bySex[npc->GetSex()];
                    if (*result) {
                        *found = form;
                        keepGoing = 0;
                    }
                }
            }
        }
        return keepGoing;
}
}   // namespace f4m_1405c2980

// @f4 0x1405c2a80
namespace f4m_1405c2a80 {
class Payload {
public:
    virtual ~Payload();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Target {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Source {
    uint8_t pad[0x18];
    Target* target;
    uint8_t pad2[0x30 - 0x20];
    Payload* payload;
};

struct Holder {
    Target* current;
};

struct Context {
    Holder* holder;
    Payload** slot;
    void* table;
};

Payload** FUN_1405d2650(void* table);

bool FUN_1405c2a80(Context* context, void* unused, Source* source)
{
    Target* target = source->target;
    if (!target)
        return true;
    Target* current = context->holder->current;
    if (current && target == current) {
        Payload** slot = context->slot;
        if (!*slot)
            *slot = source->payload;
        return true;
    }
    if ((bool)((target->flags >> 6) & 1))
        return true;
    Payload* payload = source->payload;
    if (payload)
        _InterlockedIncrement((long*)&payload->refCount);
    Payload** found = FUN_1405d2650(context->table);
    if (found)
        *found = payload;
    if (payload) {
        if (_InterlockedDecrement((long*)&payload->refCount) == 0)
            payload->DeleteThis();
    }
    return true;
}
}   // namespace f4m_1405c2a80

// @f4 0x1405c2b50
namespace f4m_1405c2b50 {
class NiPoint3;
class BSFixedString;
struct BSTDefaultScatterTable;
template <class K, class V, class T> class BSTHashMap;
namespace BSSkin { class Instance; }

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apTargetSkin, const BoneScaleMap* apBoneScaleMap,
                               const BoneScaleMap* apScaleModifiers, const NiPoint3* apNeckFatAdjustment);
};

class NiAVObject
{
public:
    char pad0[0x28];
    NiAVObject* m_pkParent;   // 0x28
};

class BSGeometry : public NiAVObject
{
public:
    char pad30[0x140 - 0x30];
    BSSkin::Instance* spSkinInstance;   // 0x140
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
};

template <class T, class A, int N>
class BSTObjectArena : public A
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pPos != arOther.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->cBuffer + sizeof(T) * N) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + sizeof(T) * N && pCurr->pNext) {
            pPos = pCurr->pNext->cBuffer;
        }
        return iterator(pPos, 0);
    }

    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

typedef BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6> ObjectArena;

__forceinline unsigned int FindIndex(const ObjectArena& arArena, const NiAVObject* apObject)
{
    unsigned int uiIndex = 0;
    for (ObjectArena::iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++uiIndex, ++it) {
        if (*it == apObject) {
            return uiIndex;
        }
    }
    return 0xffffffff;
}

__forceinline bool Contains(const ObjectArena& arArena, const NiAVObject* apObject)
{
    return FindIndex(arArena, apObject) < 0xffffffff;
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

struct ScaleSkinClosure
{
    NiAVObject*& rpFaceNode;                 // 0x00
    ObjectArena& rModifiedObjects;           // 0x08
    void* pUnreferenced;                     // 0x10
    const BoneScaleMap*& rpBoneScaleMap;     // 0x18
    const BoneScaleMap*& rpScaleModifiers;   // 0x20
    bool& rbAdjustNeck;                      // 0x28
    NiPoint3& rNeckFatAdjustment;            // 0x30
};

// Visitor lambda of TESNPC.cpp, written as a plain function over its closure.
// src: PC_PDB_2019 0x1405c2b50
BSVisit::BSVisitControl FUN_1405c2b50(ScaleSkinClosure* apClosure, BSGeometry* apGeom)
{
    BSSkin::Instance* pSkin = apGeom->spSkinInstance;
    if (pSkin) {
        bool bFace = apClosure->rpFaceNode == apGeom || apClosure->rpFaceNode == apGeom->m_pkParent;
        bool bModified = Contains(apClosure->rModifiedObjects, apGeom) ||
                         Contains(apClosure->rModifiedObjects, apGeom->m_pkParent);
        TESNPC::ScaleSkinBones(pSkin, apClosure->rpBoneScaleMap,
                               bModified ? apClosure->rpScaleModifiers : 0,
                               apClosure->rbAdjustNeck && (bModified || bFace) ? &apClosure->rNeckFatAdjustment : 0);
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1405c2b50

// @f4 0x1405c2d60
namespace f4m_1405c2d60 {
struct FixedString
{
    const char* entry;
};

struct SceneObject
{
    void** dispatch;
    uint32_t references;
    FixedString name;
};

const char* FUN_141b41fe0(const FixedString* name);
const char* FUN_140053f30(const char* text, const char* pattern);

bool FUN_1405c2d60(const SceneObject* object)
{
    if (object)
    {
        const char* name = FUN_141b41fe0(&object->name);
        if (name && FUN_140053f30(name, "skin_bone") == name)
            return true;
    }
    return false;
}
}   // namespace f4m_1405c2d60

// @f4 0x1405c2db0
namespace f4m_1405c2db0 {
// The owner the value is looked up from.  src: reasoned name
struct Owner {
    char pad00[0x10];
};

extern "C" void FUN_1405ca600(Owner* self, uint32_t* value);

// Looks up a value into a local scratch slot.  src: reasoned name
void FUN_1405c2db0(Owner* self)
{
    uint32_t value;
    FUN_1405ca600(self, &value);
}
}   // namespace f4m_1405c2db0

// @f4 0x1405c2dd0
namespace f4m_1405c2dd0 {
struct StringHandle
{
    void* entry;
};

struct SceneObject
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    StringHandle name;
};

struct SceneVisitor;
extern StringHandle DAT_1458d4c18;
const char* FUN_141b41fe0(const StringHandle* name);
const char* FUN_140053f30(const char* string, const char* substring);
void FUN_141b97a60(SceneObject* object, const StringHandle* tag);

uint32_t FUN_1405c2dd0(SceneVisitor*, SceneObject* object)
{
    if (object)
    {
        const char* name = FUN_141b41fe0(&object->name);
        if (name && FUN_140053f30(name, "skin_bone") == name)
            FUN_141b97a60(object, &DAT_1458d4c18);
    }
    return 0;
}
}   // namespace f4m_1405c2dd0

// @f4 0x1405c2e40
namespace f4m_1405c2e40 {
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_140053f30(uint64_t, uint64_t);
uint64_t FUN_141b97a60(uint64_t, uint64_t);

extern unsigned char DAT_142cbb030[];
extern unsigned char DAT_1458d4c18[];

uint32_t FUN_1405c2e40(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t callResult231 = FUN_141b41fe0((arg1 + 16));
        if (!(callResult231 == 0)) {
            const uint64_t callResult461 = FUN_140053f30(callResult231, reinterpret_cast<uintptr_t>(DAT_142cbb030));
            if (!(callResult461 != callResult231)) {
                FUN_141b97a60(arg1, reinterpret_cast<uintptr_t>(DAT_1458d4c18));
            }
        }
    }
    return 0;
}
}   // namespace f4m_1405c2e40

// @f4 0x1405c2ee0
namespace f4m_1405c2ee0 {
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_140053f30(uint64_t, uint64_t);
uint64_t FUN_1405c09b0(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142cbb030[];

uint32_t FUN_1405c2ee0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult301 = FUN_141b41fe0(arg2 + 0x10);
        if (!(callResult301 == 0)) {
            const uint64_t callResult531 = FUN_140053f30(callResult301, reinterpret_cast<uintptr_t>(DAT_142cbb030));
            if (!(callResult531 != callResult301)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint8_t value731 = *reinterpret_cast<const uint8_t*>(value631);
                FUN_1405c09b0(value671, arg2, static_cast<uint32_t>(value731));
            }
        }
    }
    return 0;
}
}   // namespace f4m_1405c2ee0

// @f4 0x1405c2f90
namespace f4m_1405c2f90 {
bool FUN_140604cd0(void* source, void* delta, void* key, int32_t eventType, void* eventData, float scale);
void FUN_1402a2ce0(void* accumulator, void* delta);

// Holds the source, the transform delta and the running totals for one
// transform event being dispatched.
struct TransformEventSink {
    void** sourceList;      // 0x00
    void* delta;            // 0x08
    void* key;              // 0x10
    float* scale;           // 0x18
    int32_t* appliedCount;  // 0x20
    void* accumulator;      // 0x28
};

// src: reasoned name
int32_t FUN_1405c2f90(TransformEventSink* sink, int32_t eventType, void* eventData)
{
    if (FUN_140604cd0(*sink->sourceList, sink->delta, sink->key, eventType, eventData, *sink->scale)) {
        ++*sink->appliedCount;
        FUN_1402a2ce0(sink->accumulator, sink->delta);
    }
    return 1;
}
}   // namespace f4m_1405c2f90
