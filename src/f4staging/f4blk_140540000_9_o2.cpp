// src/f4staging/f4blk_140540000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140549120
namespace f4m_140549120 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct RefCounted_14053b360 {
    void** vtable;
    volatile long refCount;
};

struct BSFixedString_14053b360 {
    RefCounted_14053b360* data;
};

struct Target_14053b360 {
    RefCounted_14053b360* ptr;
    BSFixedString_14053b360 str;
    uint64_t unk10;
};

extern "C" Target_14053b360* FUN_140549120(Target_14053b360* self, const Target_14053b360* other)
{
    self->ptr = other->ptr;
    RefCounted_14053b360* p = other->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    FUN_141b41d70(&self->str, &other->str);
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_140549120

// @f4 0x140549170
namespace f4m_140549170 {
void* FUN_141b41d70( void* dst, const void* src );

struct RefObject // src: reasoned
{
    void* vftable;
    long refCount;
};

struct RefStringPair // src: reasoned
{
    RefObject* object;
    void* text;
    uint64_t value;

    RefStringPair* FUN_140549170( const RefStringPair& other );
};

RefStringPair* RefStringPair::FUN_140549170( const RefStringPair& other )
{
    object = other.object;
    if ( other.object != nullptr )
    {
        _InterlockedIncrement( &other.object->refCount );
    }
    FUN_141b41d70( &text, &other.text );
    value = other.value;
    return this;
}
}   // namespace f4m_140549170

// @f4 0x140549440
namespace f4m_140549440 {
void FUN_1405542e0(void* apThis);

void* FUN_140549440(void* apThis)
{
	FUN_1405542e0(apThis);
	return apThis;
}
}   // namespace f4m_140549440

// @f4 0x140549550
namespace f4m_140549550 {
extern const void* const DAT_142c9bf88[];
extern uint8_t* FUN_141bb8f90(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSStream(uint8_t* fields) {
    FUN_141bb8f90(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142c9bf88;
    *reinterpret_cast<uint64_t*>(fields + 0x700) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x6f8) = 0;
    return fields;
}
}   // namespace f4m_140549550

// @f4 0x1405495a0
namespace f4m_1405495a0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
};
extern void* DAT_142c9c148[];
void FUN_1420502b0(Object* apThis);

Object* FUN_1405495a0(Object* apThis)
{
	FUN_1420502b0(apThis);
	apThis->pVtable = DAT_142c9c148;
	apThis->u18 = 5;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1405495a0

// @f4 0x1405496b0
namespace f4m_1405496b0 {
extern "C" void FUN_14081e840(void* self, void* a, uint32_t b);
extern "C" void FUN_14081ddc0(void* self);
extern "C" void* DAT_142c9feb8;
extern "C" void* DAT_142c9ff80;

struct ForceReloadLoadingTask_1405496b0 {
    void* vtable;
    uint8_t unk08[0x58];
    void* vtable60;
    uint8_t unk68[0x2b0];
    void* unk318;
};

extern "C" ForceReloadLoadingTask_1405496b0* FUN_1405496b0(ForceReloadLoadingTask_1405496b0* self, void* a, void* b)
{
    FUN_14081e840(self, a, 3);
    self->unk318 = b;
    self->vtable = &DAT_142c9feb8;
    self->vtable60 = &DAT_142c9ff80;
    if (b != nullptr) {
        FUN_14081ddc0(reinterpret_cast<uint8_t*>(b) + 0x48);
    } else {
        FUN_14081ddc0(nullptr);
    }
    return self;
}
}   // namespace f4m_1405496b0

// @f4 0x140549720
namespace f4m_140549720 {
extern char DAT_142c9c110;

struct VtableObject {
    void* vtable;
};

void FUN_1420502b0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140549720(VtableObject* object)
{
    FUN_1420502b0(object);
    object->vtable = &DAT_142c9c110;
    return object;
}
}   // namespace f4m_140549720

// @f4 0x1405497b0
namespace f4m_1405497b0 {
struct Object;

struct Object
{
	char pad00[0x208];
	unsigned __int64 u208;
};

extern char DAT_142c9e530[];
void FUN_141b3f290(unsigned __int64, void*);

Object* FUN_1405497b0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u208 = auiArg1;
	FUN_141b3f290(auiArg1, DAT_142c9e530);
	return apThis;
}
}   // namespace f4m_1405497b0

// @f4 0x1405497e0
namespace f4m_1405497e0 {
// Constructs the NiBinaryStream base.  src: reasoned name
extern "C" void* FUN_141b3f180(void* stream);

// Constructs the member stream at 0x210.  src: reasoned name
extern "C" void FUN_141b46f50(void* stream, void* path, uint32_t mode, uint32_t flags,
                              uint8_t a, uint64_t b, uint8_t c);

// The OutputInfoStream vtable installed by the constructor.  src: RTTI (class key)
extern "C" uint8_t DAT_142c9c448[];

// The stream being built: the NiBinaryStream base, the member stream at 0x210 and a dword at 0x220.
// src: reasoned name
struct OutputInfoStream {
    void* vtable;         // 0x00
    char pad08[0x208];    // 0x08
    char member[0x10];    // 0x210
    uint32_t field220;    // 0x220
};

// Builds the output-info stream around the given path.  src: reasoned name
void* OutputInfoStream_Init(OutputInfoStream* self, void* path)
{
    FUN_141b3f180(self);
    *(void**)self = DAT_142c9c448;

    FUN_141b46f50(self->member, path, 1, 2, 0, 0, 0);

    self->field220 = 0;
    return self;
}
}   // namespace f4m_1405497e0

// @f4 0x1405498a0
namespace f4m_1405498a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
    unsigned int m30; // +0x30
    int m34; // +0x34
    unsigned char m38; // +0x38
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41ca0(void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_1405498a0(Object* apArg1)
{
    FUN_141b41ca0(apArg1);
    FUN_141b41ca0(&apArg1->m8);
    apArg1->m10 = 0;
    (*(int*)&apArg1->m10) = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0xffffffff;
    apArg1->m34 = 0;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41d70(&apArg1->m38, DAT_1458d4170);
    return apArg1;
}
}   // namespace f4m_1405498a0

// @f4 0x140549920
namespace f4m_140549920 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct RefCounted_14053b360 {
    void** vtable;
    volatile long refCount;
};

struct BSFixedString_14053b360 {
    RefCounted_14053b360* data;
};

struct Target_14053b360 {
    RefCounted_14053b360* ptr;
    BSFixedString_14053b360 str;
    uint64_t unk10;
};

extern "C" Target_14053b360* FUN_140549920(Target_14053b360* self, const Target_14053b360* other)
{
    self->ptr = other->ptr;
    RefCounted_14053b360* p = other->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    FUN_141b41d70(&self->str, &other->str);
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_140549920

// @f4 0x140549a60
namespace f4m_140549a60 {
void FUN_1426f0fb0(void*);

void* FUN_140549a60(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    FUN_1426f0fb0(apArg1);
    return apArg1;
}
}   // namespace f4m_140549a60

// @f4 0x140549ab0
namespace f4m_140549ab0 {
extern "C" __declspec(dllimport) void* __stdcall DAT_142c17668(void* self);

struct FUN_140549ab0_Struct {
    void* stream;
};

extern "C" FUN_140549ab0_Struct* FUN_140549ab0(FUN_140549ab0_Struct* self, void* stream)
{
    self->stream = stream;
    void* vtable = *reinterpret_cast<void**>(stream);
    void* base = reinterpret_cast<uint8_t*>(stream) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* buf = DAT_142c17668(base);
    if (buf != nullptr) {
        void* s = self->stream;
        void* vt = *reinterpret_cast<void**>(s);
        void* b = reinterpret_cast<uint8_t*>(s) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vt) + 4);
        void* r = DAT_142c17668(b);
        void* rvt = *reinterpret_cast<void**>(r);
        reinterpret_cast<void(*)(void*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rvt) + 8))(r);
    }
    return self;
}
}   // namespace f4m_140549ab0

// @f4 0x140549b00
namespace f4m_140549b00 {
extern "C" void* DAT_142c17668;
extern "C" void* DAT_142c17740;

struct Cls_140549b00 {
    void* stream;
    uint8_t unk08;
};

extern "C" Cls_140549b00* FUN_140549b00(Cls_140549b00* self, void* stream, uint8_t flag)
{
    self->stream = stream;
    void** vtbl = *reinterpret_cast<void***>(stream);
    void* ios = reinterpret_cast<uint8_t*>(stream) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtbl) + 4);
    typedef void* (__fastcall *RdbufFn)(void*);
    void* sb = reinterpret_cast<RdbufFn>(DAT_142c17668)(ios);
    if (sb != nullptr) {
        void* s2 = self->stream;
        void** vtbl2 = *reinterpret_cast<void***>(s2);
        void* ios2 = reinterpret_cast<uint8_t*>(s2) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtbl2) + 4);
        void* sb2 = reinterpret_cast<RdbufFn>(DAT_142c17668)(ios2);
        void** sbvtbl = *reinterpret_cast<void***>(sb2);
        reinterpret_cast<void(__fastcall*)(void*)>(sbvtbl[1])(sb2);
    }
    typedef bool (__fastcall *IpfxFn)(void*, uint8_t);
    bool result = reinterpret_cast<IpfxFn>(DAT_142c17740)(self->stream, flag);
    self->unk08 = result;
    return self;
}
}   // namespace f4m_140549b00

// @f4 0x140549b70
namespace f4m_140549b70 {
struct BSTriShape;  // BSTriShape
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTriShape*, BSScrapArrayAllocator>
struct BSTriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140549b70();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTriShapePtrArrayScrap::FUN_140549b70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140549b70

// @f4 0x140549ba0
namespace f4m_140549ba0 {
struct Anonymous_namespace_ForceReloadLoadingTask;  // `anonymous_namespace'::ForceReloadLoadingTask
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ForceReloadLoadingTask*, BSScrapArrayAllocator>
struct Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140549ba0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap::FUN_140549ba0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140549ba0

// @f4 0x140549bd0
namespace f4m_140549bd0 {
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140549bd0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::FUN_140549bd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140549bd0

// @f4 0x140549c10
namespace f4m_140549c10 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_1426f0960(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_140549c10(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_1426f0960(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140549c10

// @f4 0x140549c70
namespace f4m_140549c70 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140549c70(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140549c70(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140549c70

// @f4 0x140549d90
namespace f4m_140549d90 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140549d90();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140549d90()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140549d90

// @f4 0x140549dc0
namespace f4m_140549dc0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140549dc0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140549dc0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140549dc0

// @f4 0x140549df0
namespace f4m_140549df0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140549df0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140549df0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140549df0

// @f4 0x140549e20
namespace f4m_140549e20 {
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);

typedef void (*FUN_VTABLE_DTOR_1403583e0)(void*);

struct RefCounted_1403583e0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Element_1403583e0 {
    RefCounted_1403583e0* ptr;
};

struct Array_1403583e0 {
    uint64_t unk00;
    Element_1403583e0* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void FUN_140549e20(Array_1403583e0* self)
{
    Element_1403583e0* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1403583e0* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                RefCounted_1403583e0* obj = p->ptr;
                if (obj != nullptr) {
                    RefCounted_1403583e0* inner = reinterpret_cast<RefCounted_1403583e0*>(
                        reinterpret_cast<uint8_t*>(obj) + 0x20);
                    long prev = _InterlockedExchangeAdd(&inner->refCount, -1);
                    if ((prev - 1) & 0x3ff) {
                    } else {
                        FUN_VTABLE_DTOR_1403583e0 dtor =
                            reinterpret_cast<FUN_VTABLE_DTOR_1403583e0>(inner->vtable[1]);
                        dtor(inner);
                    }
                }
                ++p;
            }
        }
        FUN_141b114b0(self);
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
}
}   // namespace f4m_140549e20

// @f4 0x140549ea0
namespace f4m_140549ea0 {
void FUN_14054e110(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140549ea0(void* apArg1)
{
    FUN_14054e110(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140549ea0

// @f4 0x140549ed0
namespace f4m_140549ed0 {
struct ResourceValue
{
    uint32_t type;
    uintptr_t payload;
};

struct ResourceValueArray;
void FUN_1426f0960(ResourceValue* value);
void FUN_141b114b0(ResourceValueArray* array);
void FUN_141b10fc0(uint32_t* count);

struct ResourceValueArray
{
    void* scrapHeap;
    ResourceValue* entries;
    size_t capacity;
    uint32_t count;

    void FUN_140549ed0();
};

void ResourceValueArray::FUN_140549ed0()
{
    ResourceValue* cursor = entries;
    if (cursor)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_1426f0960(cursor);
                ++cursor;
            }
            while (--remaining);
        }
        FUN_141b114b0(this);
        count = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140549ed0
