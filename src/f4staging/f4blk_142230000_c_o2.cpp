// src/f4staging/f4blk_142230000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14223c350
namespace f4m_14223c350 {
extern "C" int32_t DAT_14657fb48;
extern "C" void (*DAT_14657fb40)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14223c350(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657fb40(DAT_14657fb48 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223c350

// @f4 0x14223c370
namespace f4m_14223c370 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223c370)

struct Heap_14223c370 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14223c370 {
    uint64_t f0[6];
    Heap_14223c370* MHeap;
};

struct Traits_14223c370 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14223c370 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14223c370 {
    uint8_t data[80];
};

struct Pickable_14223c370 {
    Traits_14223c370* p;
    Pickable_14223c370(Traits_14223c370* q) : p(q) {}
    Pickable_14223c370(const Pickable_14223c370& o) : p(o.p) {}
};

extern "C" void* DAT_142ed9eb8;
extern "C" void* DAT_142edcee0;
extern "C" void FUN_142166e80(Traits_14223c370* t, VM_14223c370* vm, void* ci);
extern "C" InstTraits_14223c370* FUN_142166960(InstTraits_14223c370* t, VM_14223c370* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14223c370* t, InstTraits_14223c370* it);
extern "C" void FUN_14205f840(Ctor_14223c370* c, Traits_14223c370* t);

Pickable_14223c370 FUN_14223c370(VM_14223c370& vm) {
    Heap_14223c370* heap = vm.MHeap;
    Traits_14223c370* mem = static_cast<Traits_14223c370*>(heap->Alloc(0xd0, 0));
    Pickable_14223c370 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ed9eb8), mem->vftable = &DAT_142edcee0, mem) : nullptr);
    InstTraits_14223c370* mem2 = static_cast<InstTraits_14223c370*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166960(mem2, &vm, &DAT_142ed9eb8) : nullptr);
    Ctor_14223c370* mem3 = static_cast<Ctor_14223c370*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14223c370

// @f4 0x14223c450
namespace f4m_14223c450 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580618;
extern void (*DAT_146580610)(uint64_t, void*, Object*, void*);

void FUN_14223c450(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580610(DAT_146580618 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223c450

// @f4 0x14223c590
namespace f4m_14223c590 {
// src: PC_PDB_2019 0x14223c590
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::MakeClassTraits

// Memory allocator exposing its allocation routine in virtual slot 0x50.  src: reasoned name (vtable slot).
struct AllocatorVTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* (__fastcall* allocate)(void* self, uint32_t byteCount, uint32_t flags);
};

struct Allocator {
    AllocatorVTable* vtable;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Allocator* allocator;
};

struct Result {
    void* first;
};

extern "C" {
extern char DAT_142ed9f68[];
extern char DAT_142edbba0[];
extern char DAT_142edbc00[];
void FUN_142166e80(void* object, Context* context, const void* tag);
void* FUN_142166ee0(void* object, Context* context, const void* tag);
void FUN_1420cfe40(void* first, void* second);
void FUN_14205f840(void* object, void* first);
}

Result* FUN_14223c590(Result* result, Context* context)
{
    void* first;
    void* second = nullptr;
    Allocator* allocator = context->allocator;
    if (void* p = allocator->vtable->allocate(allocator, 0xd0, 0))
    {
        FUN_142166e80(p, context, &DAT_142ed9f68);
        *(void**)p = &DAT_142edbba0;
        first = p;
    }
    else
    {
        first = nullptr;
    }

    AllocatorVTable* vtable = allocator->vtable;
    result->first = first;
    if (void* q = vtable->allocate(allocator, 0xf0, 0))
    {
        second = FUN_142166ee0(q, context, &DAT_142ed9f68);
    }
    else
    {
        second = nullptr;
    }
    FUN_1420cfe40(result->first, second);

    if (void* r = allocator->vtable->allocate(allocator, 0x60, 0))
    {
        FUN_14205f840(r, result->first);
        *(void**)r = &DAT_142edbc00;
        *(uint32_t*)((char*)r + 0x50) = 8;
        *(uint32_t*)((char*)r + 0x54) = 4;
        *(uint32_t*)((char*)r + 0x58) = 2;
        *(uint32_t*)((char*)r + 0x5c) = 1;
    }
    return result;
}
}   // namespace f4m_14223c590

// @f4 0x14223c690
namespace f4m_14223c690 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580628;
extern void (*DAT_146580620)(uint64_t, void*, Object*, void*);

void FUN_14223c690(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580620(DAT_146580628 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223c690

// @f4 0x14223c760
namespace f4m_14223c760 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void FUN_1421aca00(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t DAT_146580ae8;
extern "C" DispatchFn DAT_146580ae0;

extern "C" __declspec(noalias) void FUN_142244610(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        FUN_1421aca00(resultNode);
}

void FUN_14223c760(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);

    {
      Args args;
      FUN_142244610(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_146580ae8;
          auto t1 = args.arg1;
          DAT_146580ae0(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);
}
}   // namespace f4m_14223c760

// @f4 0x14223caa0
namespace f4m_14223caa0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14223caa0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14223caa0

// @f4 0x14223cad0
namespace f4m_14223cad0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14223cad0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14223cad0

// @f4 0x14223cb00
namespace f4m_14223cb00 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14223cb00(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14223cb00

// @f4 0x14223cb30
namespace f4m_14223cb30 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_14223cb30(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14223cb30

// @f4 0x14223cb60
namespace f4m_14223cb60 {
void FUN_1420be0d0(void*);

void* FUN_14223cb60(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cb60

// @f4 0x14223cb80
namespace f4m_14223cb80 {
void FUN_1420be0d0(void*);

void* FUN_14223cb80(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cb80

// @f4 0x14223cba0
namespace f4m_14223cba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_14223cba0(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14223cba0

// @f4 0x14223cbc0
namespace f4m_14223cbc0 {
void FUN_1420be0d0(void*);

void* FUN_14223cbc0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cbc0

// @f4 0x14223cbe0
namespace f4m_14223cbe0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_14223cbe0(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14223cbe0

// @f4 0x14223cc20
namespace f4m_14223cc20 {
void FUN_1420be0d0(void*);

void* FUN_14223cc20(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc20

// @f4 0x14223cc40
namespace f4m_14223cc40 {
void FUN_1420be0d0(void*);

void* FUN_14223cc40(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc40

// @f4 0x14223cc60
namespace f4m_14223cc60 {
void FUN_1420be0d0(void*);

void* FUN_14223cc60(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc60

// @f4 0x14223cc80
namespace f4m_14223cc80 {
void FUN_1420be0d0(void*);

void* FUN_14223cc80(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc80

// @f4 0x14223cca0
namespace f4m_14223cca0 {
void FUN_1420be0d0(void*);

void* FUN_14223cca0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cca0

// @f4 0x14223ccc0
namespace f4m_14223ccc0 {
void FUN_1420be0d0(void*);

void* FUN_14223ccc0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223ccc0

// @f4 0x14223cce0
namespace f4m_14223cce0 {
void FUN_1420be0d0(void*);

void* FUN_14223cce0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cce0

// @f4 0x14223cd00
namespace f4m_14223cd00 {
void FUN_1420be0d0(void*);

void* FUN_14223cd00(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd00

// @f4 0x14223cd20
namespace f4m_14223cd20 {
void FUN_1420be0d0(void*);

void* FUN_14223cd20(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd20

// @f4 0x14223cd40
namespace f4m_14223cd40 {
void FUN_1420be0d0(void*);

void* FUN_14223cd40(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd40

// @f4 0x14223cd60
namespace f4m_14223cd60 {
void FUN_1420be0d0(void*);

void* FUN_14223cd60(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd60

// @f4 0x14223cd80
namespace f4m_14223cd80 {
void FUN_1420be0d0(void*);

void* FUN_14223cd80(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd80

// @f4 0x14223cda0
namespace f4m_14223cda0 {
void FUN_1420be0d0(void*);

void* FUN_14223cda0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cda0

// @f4 0x14223cdc0
namespace f4m_14223cdc0 {
void FUN_1420be0d0(void*);

void* FUN_14223cdc0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cdc0

// @f4 0x14223cde0
namespace f4m_14223cde0 {
void FUN_1420be0d0(void*);

void* FUN_14223cde0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cde0

// @f4 0x14223ce00
namespace f4m_14223ce00 {
namespace Scaleform {

class String {
public:
    const char* pData;
};

struct StringData {
    unsigned __int64 sizeFlags;
    unsigned int hash;
    char chars[1];
};

class StringDH : public String {
public:
    void* pHeap;
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    long refCount;
    unsigned int hashFlags;
    size_t size;
    void ReleaseNode();
};

struct ASStringManager {
    char pad[8];
    ASStringNode* CreateStringNode(const char* chars, size_t length);
};

struct ASConstString {
    ASStringNode* pNode;
};

struct ASString : ASConstString {
    void operator=(const StringDH& str);
};

inline ASStringNode* CallCreate(ASString* self, const char* chars, size_t len) {
    return self->pNode->pManager->CreateStringNode(chars, len);
}

// src: PC_PDB_2019 0x14223ce00
void ASString::operator=(const StringDH& str)
{
    const StringData* data = reinterpret_cast<const StringData*>((uintptr_t)str.pData & ~(uintptr_t)3);
    const char* chars = data->chars;
    size_t len = data->sizeFlags & 0x7fffffffffffffffULL;
    ASStringManager* pMgr = pNode->pManager;
    ASStringNode* pNew = pMgr->CreateStringNode(chars, len);
    ++pNew->refCount;
    ASStringNode* pOld = pNode;
    if (--pOld->refCount == 0)
        pOld->ReleaseNode();
    pNode = pNew;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223ce00
