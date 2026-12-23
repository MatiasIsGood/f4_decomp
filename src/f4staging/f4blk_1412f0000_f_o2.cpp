// src/f4staging/f4blk_1412f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1412ff010
namespace f4m_1412ff010 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* state);
void FUN_1412f9d00(void* p, void (*fn)(), bool flag); void FUN_1413033c0();
struct SharedBlock_1412ff010 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_1412ff010 { void* owner; SharedBlock_1412ff010* block; void Release(); };
void SharedHolder_1412ff010::Release() { SharedBlock_1412ff010* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { FUN_1412f9d00(b->data, &FUN_1413033c0, true); if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_1412ff010

// @f4 0x1412ff070
namespace f4m_1412ff070 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* state);
void FUN_1412f9a60(void* p, void (*fn)(), bool flag); void FUN_1413033a0();
struct SharedBlock_1412ff070 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_1412ff070 { void* owner; SharedBlock_1412ff070* block; void Release(); };
void SharedHolder_1412ff070::Release() { SharedBlock_1412ff070* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { FUN_1412f9a60(b->data, &FUN_1413033a0, true); if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_1412ff070

// @f4 0x1412ff0d0
namespace f4m_1412ff0d0 {
uint32_t FUN_1426ed210(char*);
void FUN_1426ebfa0(char*);
void FUN_141b0f450(char*, uint32_t*);
void FUN_141b0f2e0(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412ff0d0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    if (value1 != 0) {
        uint32_t result2 = FUN_1426ed210(value1);
        if (result2 == 0) {
            FUN_1426ebfa0(value1);
            uint32_t value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value1, 0);
        }
        return;
    }
}
}   // namespace f4m_1412ff0d0

// @f4 0x1412ff160
namespace f4m_1412ff160 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct SharedMap;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void FUN_1413033b0(void* entry, void* value);
void FUN_1412f9b80(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap {
    uint64_t unk00;
};

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
    uint64_t cursor;
};

void FUN_1412ff160(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        FUN_1412f9b80(&block->map, FUN_1413033b0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412ff160

// @f4 0x1412ff1d0
namespace f4m_1412ff1d0 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct SharedMap_1412ff1d0;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void FUN_1413033c0(void* entry, void* value);
void FUN_1412f9d00(SharedMap_1412ff1d0* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_1412ff1d0 {
    uint64_t unk00;
};

struct SharedMapBlock_1412ff1d0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_1412ff1d0 map;
};

struct SharedMapHandle_1412ff1d0 {
    uint64_t unk00;
    SharedMapBlock_1412ff1d0* block;
    uint64_t cursor;
};

void FUN_1412ff1d0(SharedMapHandle_1412ff1d0* handle)
{
    SharedMapBlock_1412ff1d0* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        FUN_1412f9d00(&block->map, FUN_1413033c0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412ff1d0

// @f4 0x1412ff240
namespace f4m_1412ff240 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct SharedMap_1412ff240;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void FUN_1413033a0(void* entry, void* value);
void FUN_1412f9a60(SharedMap_1412ff240* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_1412ff240 {
    uint64_t unk00;
};

struct SharedMapBlock_1412ff240 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_1412ff240 map;
};

struct SharedMapHandle_1412ff240 {
    uint64_t unk00;
    SharedMapBlock_1412ff240* block;
    uint64_t cursor;
};

void FUN_1412ff240(SharedMapHandle_1412ff240* handle)
{
    SharedMapBlock_1412ff240* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        FUN_1412f9a60(&block->map, FUN_1413033a0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412ff240

// @f4 0x1412ff3b0
namespace f4m_1412ff3b0 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412d0420_Struct
{
    void* unk00;
};

extern "C" void FUN_1412ff3b0(FUN_1412d0420_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (FUN_1426ed210(ptr) != 0) {
        return;
    }
    FUN_1426ebfa0(ptr);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412ff3b0

// @f4 0x1412ff460
namespace f4m_1412ff460 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1413033b0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412f9b80(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_1412ff460(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412f9b80(&object->unknown010, DAT_1413033b0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412ff460

// @f4 0x1412ff4e0
namespace f4m_1412ff4e0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1413033c0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412f9d00(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_1412ff4e0(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412f9d00(&object->unknown010, DAT_1413033c0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412ff4e0

// @f4 0x1412ff540
namespace f4m_1412ff540 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1413033a0[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412f9a60(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_1412ff540(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_1412f9a60(&object->unknown010, DAT_1413033a0, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412ff540

// @f4 0x1412ff5a0
namespace f4m_1412ff5a0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1412ff5a0();
};

void ObjectStub::FUN_1412ff5a0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1412ff5a0

// @f4 0x1412ff5f0
namespace f4m_1412ff5f0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1412ff5f0();
};

void ObjectStub::FUN_1412ff5f0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1412ff5f0

// @f4 0x1412ff640
namespace f4m_1412ff640 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1412ff640();
};

void ObjectStub::FUN_1412ff640()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1412ff640

// @f4 0x1412ff6f0
namespace f4m_1412ff6f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412ff6f0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412ff6f0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412ff6f0

// @f4 0x1412ff710
namespace f4m_1412ff710 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412ff710();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412ff710()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412ff710

// @f4 0x1412ff730
namespace f4m_1412ff730 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412ff730();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412ff730()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412ff730

// @f4 0x1412ff750
namespace f4m_1412ff750 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412ff750();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412ff750()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412ff750

// @f4 0x1412ff770
namespace f4m_1412ff770 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412ff770();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412ff770()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412ff770

// @f4 0x1412ff790
namespace f4m_1412ff790 {
extern "C" void* DAT_142d8ea50;
extern "C" void* DAT_142c51f78;

typedef void (*FUN_VTABLE_FUNC_1412ff790)(void*, uint8_t);

struct Node_1412ff790 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node_1412ff790* next;
};

struct Obj_1412ff790 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node_1412ff790 node;
};

extern "C" void FUN_1412ff790(Obj_1412ff790* self)
{
    Node_1412ff790* node = &self->node;
    self->vtable = &DAT_142d8ea50;

    Node_1412ff790* p = node->next;
    if (p != nullptr) {
        FUN_VTABLE_FUNC_1412ff790 fn = reinterpret_cast<FUN_VTABLE_FUNC_1412ff790>(
            reinterpret_cast<void**>(p->vtable)[4]);
        fn(p, p != node ? 1 : 0);
        node->next = nullptr;
    }

    p = node->next;
    if (p != nullptr) {
        FUN_VTABLE_FUNC_1412ff790 fn = reinterpret_cast<FUN_VTABLE_FUNC_1412ff790>(
            reinterpret_cast<void**>(p->vtable)[4]);
        fn(p, p != node ? 1 : 0);
        node->next = nullptr;
    }

    self->vtable = &DAT_142c51f78;
}
}   // namespace f4m_1412ff790

// @f4 0x1412ff800
namespace f4m_1412ff800 {
extern "C" void* DAT_142d8ea68;
extern "C" void* DAT_142c51f78;

struct Cls_1412ff800 {
    void* vtable;
    uint8_t unk08[0x10];
    void* vtable18;
    uint8_t unk20[0x10];
    void* ptr30;
};

extern "C" void FUN_1412ff800(Cls_1412ff800* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x18;
    self->vtable = &DAT_142d8ea68;
    void* p = *reinterpret_cast<void**>(base + 0x18);
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    p = *reinterpret_cast<void**>(base + 0x18);
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    self->vtable = &DAT_142c51f78;
}
}   // namespace f4m_1412ff800

// @f4 0x1412ff910
namespace f4m_1412ff910 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1412ff910(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1412ff910

// @f4 0x1412ff940
namespace f4m_1412ff940 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1412ff940(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1412ff940

// @f4 0x1412ff970
namespace f4m_1412ff970 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1412ff970(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1412ff970

// @f4 0x1412ffa00
namespace f4m_1412ffa00 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1412ffa00();
};

void ObjectStub::FUN_1412ffa00()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1412ffa00

// @f4 0x1412ffa50
namespace f4m_1412ffa50 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1412ffa50();
};

void ObjectStub::FUN_1412ffa50()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1412ffa50

// @f4 0x1412ffaa0
namespace f4m_1412ffaa0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1412ffaa0();
};

void ObjectStub::FUN_1412ffaa0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1412ffaa0

// @f4 0x1412ffb50
namespace f4m_1412ffb50 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_1412ffb50(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_1412ffb50

// @f4 0x1412ffc00
namespace f4m_1412ffc00 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_1412ffc00(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_1412ffc00

// @f4 0x1412ffca0
namespace f4m_1412ffca0 {
extern "C" void FUN_1412d07d0(void* self);
extern "C" void FUN_1413013b0(void* self, int32_t flag);

struct RefCounted_1412d0550 {
    volatile long refCount;
};

struct Obj_1412d0550 {
    uint64_t unk00;
    RefCounted_1412d0550* ptr08;
    uint64_t unk10;
};

extern "C" Obj_1412d0550* FUN_1412ffca0(Obj_1412d0550* self, Obj_1412d0550* other)
{
    FUN_1412d07d0(self);

    RefCounted_1412d0550* src = other->ptr08;
    RefCounted_1412d0550* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_1413013b0(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_1412ffca0

// @f4 0x1412ffd00
namespace f4m_1412ffd00 {
extern "C" void FUN_1412d07d0(void* self);
extern "C" void FUN_1413014b0(void* self, int32_t flag);

struct RefCounted_1412d0550 {
    volatile long refCount;
};

struct Obj_1412d0550 {
    uint64_t unk00;
    RefCounted_1412d0550* ptr08;
    uint64_t unk10;
};

extern "C" Obj_1412d0550* FUN_1412ffd00(Obj_1412d0550* self, Obj_1412d0550* other)
{
    FUN_1412d07d0(self);

    RefCounted_1412d0550* src = other->ptr08;
    RefCounted_1412d0550* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_1413014b0(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_1412ffd00

// @f4 0x1412ffd60
namespace f4m_1412ffd60 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_1412ffea0(uint64_t* destination, uint64_t* source);

Object* FUN_1412ffd60(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    FUN_1412ffea0(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ffd60

// @f4 0x1412ffda0
namespace f4m_1412ffda0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_141300020(uint64_t* destination, uint64_t* source);

Object* FUN_1412ffda0(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    FUN_141300020(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ffda0

// @f4 0x1412ffde0
namespace f4m_1412ffde0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_141300120(uint64_t* destination, uint64_t* source);

Object* FUN_1412ffde0(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    FUN_141300120(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ffde0

// @f4 0x1412ffe20
namespace f4m_1412ffe20 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void FUN_1413013b0(RefObject* object, int decrement);

RefPointer* FUN_1412ffe20(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                FUN_1413013b0(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_1412ffe20

// @f4 0x1412ffe60
namespace f4m_1412ffe60 {
void FUN_1413013b0(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* FUN_1412ffe60(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                FUN_1413013b0(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412ffe60

// @f4 0x1412ffea0
namespace f4m_1412ffea0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_1413033b0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412f9b80(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_1412ffea0(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412f9b80(previous->payload, &FUN_1413033b0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412ffea0

// @f4 0x1412fff20
namespace f4m_1412fff20 {
// FUN_1412fff20: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to FUN_1413033b0 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void FUN_1413033b0(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void FUN_1412f9b80(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.FUN_1412f9b80(FUN_1413033b0, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& FUN_1412fff20(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_1412fff20(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1412fff20

// @f4 0x1412fffa0
namespace f4m_1412fffa0 {
// FUN_1412fffa0: counted-pointer assignment: takes a reference on the new object, then drops
// the old one (destroying it with the last reference).

struct CountedBlock
{
    void FUN_1413014b0(unsigned int a_flags);

    long refCount;
};

struct CountedBlockPtr
{
    CountedBlockPtr* FUN_1412fffa0(const CountedBlockPtr& a_other);

    CountedBlock* ptr;
};

CountedBlockPtr* CountedBlockPtr::FUN_1412fffa0(const CountedBlockPtr& a_other)
{
    CountedBlock* incoming = a_other.ptr;
    CountedBlock* old = ptr;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        ptr = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->FUN_1413014b0(1);
        }
    }
    return this;
}
}   // namespace f4m_1412fffa0

// @f4 0x1412fffe0
namespace f4m_1412fffe0 {
extern "C" void FUN_1413014b0(void* self, uint32_t flag);

struct RefCounted_1412fffe0 {
    long refCount;
};

extern "C" RefCounted_1412fffe0** FUN_1412fffe0(RefCounted_1412fffe0** self, RefCounted_1412fffe0* ptr)
{
    RefCounted_1412fffe0* old = *self;
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_1413014b0(old, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412fffe0
