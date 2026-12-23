// src/f4staging/f4blk_142060000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14206f070
namespace f4m_14206f070 {
// One pooled allocation slot: flags, a refcounted object and three links.
// src: reasoned name
struct PoolSlot {
    uint32_t flags;    // +0x00
    uint32_t pad04;
    void* reference;   // +0x08
    void* field10;     // +0x10
    PoolSlot* next;    // +0x18
};

// One page of pooled slots.  src: reasoned name
struct PoolPage {
    char pad00[8];
    void* field08;     // +0x08
    char* cursor;      // +0x10
    char pad18[8];
    PoolPage* next;    // +0x20
};

// The pool owner.  src: reasoned name
struct Pool {
    char* cursor;      // +0x00
    void* field08;     // +0x08
    PoolPage* page;    // +0x10
    PoolSlot* slots;   // +0x18
};

// The allocator singleton whose virtual slot 0x60 frees a block.
// src: reasoned name
extern "C" void* DAT_146577eb0;

// Releases one slot in place.  src: reasoned name
extern "C" void FUN_1420c6890(PoolSlot* slot);

// Releases every pending slot and every page of the pool.  src: reasoned name
void FUN_14206f070(Pool* self)
{
    while (self->slots != NULL)
    {
        PoolSlot* slot = self->slots;
        self->slots = slot->next;

        void** allocator = static_cast<void**>(DAT_146577eb0);
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeBlock)(void*, void*);
        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
        release(allocator, slot);
    }

    while (self->page != NULL)
    {
        while (self->cursor >= reinterpret_cast<char*>(self->page) + 0x28)
        {
            PoolSlot* slot = reinterpret_cast<PoolSlot*>(self->cursor);
            uint32_t flags = slot->flags;
            int kind = flags & 0x1F;
            if (kind > 9)
            {
                uint8_t shared = static_cast<uint8_t>(flags >> 9);
                if ((shared & 1) != 0)
                {
                    long* reference = static_cast<long*>(slot->reference);
                    if (--*reference == 0)
                    {
                        void** allocator = static_cast<void**>(DAT_146577eb0);
                        void** vtable = *reinterpret_cast<void***>(allocator);
                        typedef void (*FreeBlock)(void*, void*);
                        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
                        release(allocator, reference);
                    }

                    slot->flags &= 0xFFFFFDE0;
                    slot->reference = NULL;
                    slot->field10 = NULL;
                    slot->next = NULL;
                }
                else
                {
                    FUN_1420c6890(slot);
                }
            }

            self->cursor -= 0x20;
        }

        PoolPage* page = self->page;
        self->page = page->next;
        if (self->page != NULL)
        {
            self->cursor = self->page->cursor;
            self->field08 = self->page->field08;
        }

        void** allocator = static_cast<void**>(DAT_146577eb0);
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeBlock)(void*, void*);
        FreeBlock release = reinterpret_cast<FreeBlock>(vtable[0x60 / 8]);
        release(allocator, page);
    }
}
}   // namespace f4m_14206f070

// @f4 0x14206f180
namespace f4m_14206f180 {
// The object's virtual table.  src: reasoned name
extern "C" char DAT_142eb0e00[];

// Releases the reference-counted object.  src: reasoned name
extern "C" void FUN_1421aca00(void* aObject);

// Destroys the base object.  src: reasoned name
extern "C" void FUN_14210ead0(void* aSelf);

// The reference-counted object.  src: reasoned name
struct RefObject
{
    char pad000[0x18];
    int m_iRefCount;  // 0x18
};

// The object being destroyed.  src: reasoned name
struct Self
{
    void* m_pVtbl;       // 0x00
    char pad008[0x08];
    RefObject* m_p10;    // 0x10
};

// Destroys the object and releases its reference.
// src: reasoned name
void FUN_14206f180(Self* self)
{
    self->m_pVtbl = DAT_142eb0e00;
    RefObject* ref = self->m_p10;
    if (--ref->m_iRefCount == 0)
        FUN_1421aca00(ref);
    FUN_14210ead0(self);
}
}   // namespace f4m_14206f180

// @f4 0x14206f1c0
namespace f4m_14206f1c0 {
uint64_t FUN_14206bfe0(uint64_t);
uint64_t FUN_1420c6790(uint64_t);

extern unsigned char DAT_142eb4190[];
extern unsigned char DAT_142eafa90[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[48];
    uint64_t field38;
    uint64_t field40;
};

uint64_t FUN_14206f1c0(ObservedLayout1* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(DAT_142eb4190);
    const uint64_t value191 = typed1->field40;
    if (!(value191 == 0)) {
        if (!((static_cast<uint8_t>(value191) & 1) == 0)) {
            typed1->field40 = value191 - 0x1;
        } else {
            const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value191 + 0x20);
            if (!((value431 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value191 + 0x20) = (value431 - 1);
                FUN_1420c6790(value191);
            }
        }
    }
    const uint64_t value631 = typed1->field38;
    if (!(value631 == 0)) {
        if (!((static_cast<uint8_t>(value631) & 1) == 0)) {
            typed1->field38 = value631 - 0x1;
        } else {
            const uint32_t value871 = *reinterpret_cast<const uint32_t*>(value631 + 0x20);
            if (!((value871 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value631 + 0x20) = (value871 - 1);
                FUN_1420c6790(value631);
            }
        }
    }
    typed1->field0 = reinterpret_cast<uintptr_t>(DAT_142eafa90);
    return FUN_14206bfe0(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace f4m_14206f1c0

// @f4 0x14206f250
namespace f4m_14206f250 {
struct UnknownClass
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, int* value);
};

extern UnknownClass* DAT_146577eb0;

void FUN_14206f250(uint64_t object, uint64_t source)
{
    int value = 2;
    DAT_146577eb0->unknown070(source, object, &value);
}
}   // namespace f4m_14206f250

// @f4 0x14206f2e0
namespace f4m_14206f2e0 {
struct UnknownClass
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, int* value);
};

extern UnknownClass* DAT_146577eb0;

void FUN_14206f2e0(uint64_t object, uint64_t source)
{
    int value = 2;
    DAT_146577eb0->unknown070(source, object, &value);
}
}   // namespace f4m_14206f2e0

// @f4 0x14206f510
namespace f4m_14206f510 {
struct Registry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void* second, void* first, const uint32_t* type);
};

extern Registry* DAT_146577eb0;

// FUN_14206f510: registers its two arguments with the registry under type 0x4a.  src: reasoned name (placeholder kept)
void* FUN_14206f510(void* first, void* second)
{
    uint32_t type = 0x4a;
    return DAT_146577eb0->unk70(second, first, &type);
}
}   // namespace f4m_14206f510

// @f4 0x14206f570
namespace f4m_14206f570 {
struct Registry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void* second, void* first, const uint32_t* type);
};

extern Registry* DAT_146577eb0;

// FUN_14206f570: registers its two arguments with the registry under type 0x142.  src: reasoned name (placeholder kept)
void* FUN_14206f570(void* first, void* second)
{
    uint32_t type = 0x142;
    return DAT_146577eb0->unk70(second, first, &type);
}
}   // namespace f4m_14206f570

// @f4 0x14206f910
namespace f4m_14206f910 {
extern "C" void* DAT_146577eb0;

typedef void (*FUN_VTABLE_FUNC_14206f910)(void*, void*);

struct FUN_14206f910_Struct
{
    void* unk00;
    uint8_t unk08;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" FUN_14206f910_Struct* FUN_14206f910(FUN_14206f910_Struct* self, void* param_rdx)
{
    void* rsi = self->unk00;
    void* rdi = param_rdx;
    if (rsi != rdi) {
        if (rsi != nullptr && self->unk08 != 0) {
            self->unk08 = 0;
            void* obj = DAT_146577eb0;
            void* vtable = *reinterpret_cast<void**>(obj);
            FUN_VTABLE_FUNC_14206f910 func = reinterpret_cast<FUN_VTABLE_FUNC_14206f910>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x60));
            func(obj, *reinterpret_cast<void**>(rsi));
            void* obj2 = DAT_146577eb0;
            void* vtable2 = *reinterpret_cast<void**>(obj2);
            FUN_VTABLE_FUNC_14206f910 func2 = reinterpret_cast<FUN_VTABLE_FUNC_14206f910>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x60));
            func2(obj2, rsi);
        }
        self->unk00 = rdi;
    }
    self->unk08 = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace f4m_14206f910

// @f4 0x14206f980
namespace f4m_14206f980 {
extern "C" void* DAT_146577eb0;

typedef void (*FUN_VTABLE_FUNC_14206f910)(void*, void*);

struct FUN_14206f910_Struct
{
    void* unk00;
    uint8_t unk08;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" FUN_14206f910_Struct* FUN_14206f980(FUN_14206f910_Struct* self, void* param_rdx)
{
    void* rsi = self->unk00;
    void* rdi = param_rdx;
    if (rsi != rdi) {
        if (rsi != nullptr && self->unk08 != 0) {
            self->unk08 = 0;
            void* obj = DAT_146577eb0;
            void* vtable = *reinterpret_cast<void**>(obj);
            FUN_VTABLE_FUNC_14206f910 func = reinterpret_cast<FUN_VTABLE_FUNC_14206f910>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x60));
            func(obj, *reinterpret_cast<void**>(rsi));
            void* obj2 = DAT_146577eb0;
            void* vtable2 = *reinterpret_cast<void**>(obj2);
            FUN_VTABLE_FUNC_14206f910 func2 = reinterpret_cast<FUN_VTABLE_FUNC_14206f910>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x60));
            func2(obj2, rsi);
        }
        self->unk00 = rdi;
    }
    self->unk08 = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace f4m_14206f980

// @f4 0x14206f9f0
namespace f4m_14206f9f0 {
extern "C" void* DAT_146577eb0;

typedef void (*FUN_VTABLE_FUNC_14206f910)(void*, void*);

struct FUN_14206f910_Struct
{
    void* unk00;
    uint8_t unk08;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" FUN_14206f910_Struct* FUN_14206f9f0(FUN_14206f910_Struct* self, void* param_rdx)
{
    void* rsi = self->unk00;
    void* rdi = param_rdx;
    if (rsi != rdi) {
        if (rsi != nullptr && self->unk08 != 0) {
            self->unk08 = 0;
            void* obj = DAT_146577eb0;
            void* vtable = *reinterpret_cast<void**>(obj);
            FUN_VTABLE_FUNC_14206f910 func = reinterpret_cast<FUN_VTABLE_FUNC_14206f910>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x60));
            func(obj, *reinterpret_cast<void**>(rsi));
            void* obj2 = DAT_146577eb0;
            void* vtable2 = *reinterpret_cast<void**>(obj2);
            FUN_VTABLE_FUNC_14206f910 func2 = reinterpret_cast<FUN_VTABLE_FUNC_14206f910>(
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x60));
            func2(obj2, rsi);
        }
        self->unk00 = rdi;
    }
    self->unk08 = (rdi != nullptr) ? 1 : 0;
    return self;
}
}   // namespace f4m_14206f9f0

// @f4 0x14206fa60
namespace f4m_14206fa60 {
extern "C" void FUN_142067a20(void* ptr);
extern "C" void* DAT_146577eb0;

struct Cls_14206fa60 {
    void* ptr;
    uint8_t flag;
};

extern "C" Cls_14206fa60* FUN_14206fa60(Cls_14206fa60* self, Cls_14206fa60* other)
{
    if (self != other) {
        uint8_t bpl = other->flag;
        void* rsi = other->ptr;
        other->flag = 0;
        void* rdi = self->ptr;
        if (rdi != rsi) {
            if (rdi != nullptr && self->flag != 0) {
                self->flag = 0;
                FUN_142067a20(rdi);
                void* rcx = DAT_146577eb0;
                void** vtbl = *static_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdi);
            }
            self->ptr = rsi;
        }
        self->flag = bpl;
    }
    return self;
}
}   // namespace f4m_14206fa60

// @f4 0x14206fae0
namespace f4m_14206fae0 {
class DispatchInterface14206fae0_4e {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206fae0_3e {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_14206fae0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value151 == arg2)) {
        if (!(value151 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
            if (!(value341 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                if (!(value441 == 0)) {
                    const uint64_t value521 = DAT_146577eb0;
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value521);
                    reinterpret_cast<DispatchInterface14206fae0_3e*>(value521)->Invoke(value441);
                }
                const uint64_t value651 = DAT_146577eb0;
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value651);
                reinterpret_cast<DispatchInterface14206fae0_4e*>(value651)->Invoke(value151);
            }
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2 != 0);
    return arg1;
}
}   // namespace f4m_14206fae0

// @f4 0x14206fb50
namespace f4m_14206fb50 {
// AutoPtr<Scaleform::GFx::AS3::ASVM>::operator=  // src: PDB 1.10.155
// Assigns a raw pointer, releasing the previous object when this AutoPtr owns it.

class ASVM {
public:
    virtual ~ASVM();
};

struct AutoPtrASVM {
    ASVM* pObject;
    bool Owner;

    AutoPtrASVM& operator=(ASVM* p);
};

AutoPtrASVM& AutoPtrASVM::operator=(ASVM* p)
{
    ASVM* pOld = pObject;
    if (pOld != p)
    {
        if (pOld != nullptr && Owner)
        {
            Owner = false;
            delete pOld;
        }
        pObject = p;
    }
    Owner = p != nullptr;
    return *this;
}
}   // namespace f4m_14206fb50

// @f4 0x14206fba0
namespace f4m_14206fba0 {
uint64_t FUN_14208f620(uint64_t, uint64_t);
class DispatchInterface14206fba0_47 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14206fba0_57 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_14206fba0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value151 == arg2)) {
        if (!(value151 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
            if (!(value341 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151 + 0x10);
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value151 + 0x8);
                FUN_14208f620(value481, value441);
                const uint64_t value571 = DAT_146577eb0;
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value151 + 0x8);
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value571);
                reinterpret_cast<DispatchInterface14206fba0_47*>(value571)->Invoke(value641);
                const uint64_t value741 = DAT_146577eb0;
                const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value741);
                reinterpret_cast<DispatchInterface14206fba0_57*>(value741)->Invoke(value151);
            }
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2 != 0);
    return arg1;
}
}   // namespace f4m_14206fba0

// @f4 0x14206fc20
namespace f4m_14206fc20 {
void FUN_142071eb0(void* apThis);

void* FUN_14206fc20(void* apThis)
{
	FUN_142071eb0(apThis);
	return apThis;
}
}   // namespace f4m_14206fc20

// @f4 0x14206fc60
namespace f4m_14206fc60 {
void FUN_14206fa60(void* apThis, void* apOther);

char* FUN_14206fc60(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	FUN_14206fa60(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace f4m_14206fc60

// @f4 0x14206fcb0
namespace f4m_14206fcb0 {
extern "C" void FUN_1420c6790(void* self);

struct Ref_14206fcb0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Obj_14206fcb0 {
    uint32_t unk00;
    Ref_14206fcb0* ref;
};

extern "C" Obj_14206fcb0* FUN_14206fcb0(Obj_14206fcb0* self, Obj_14206fcb0* other)
{
    self->unk00 = other->unk00;
    Ref_14206fcb0** src = &other->ref;
    Ref_14206fcb0** dst = &self->ref;
    if (src != dst) {
        Ref_14206fcb0* s = *src;
        if (s != nullptr) {
            s->flags = (s->flags + 1) & 0x8fbfffff;
        }
        Ref_14206fcb0* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref_14206fcb0*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags;
                if ((f & 0x3fffff) != 0) {
                    d->flags = f - 1;
                    FUN_1420c6790(d);
                }
            }
        }
        *dst = *src;
    }
    return self;
}
}   // namespace f4m_14206fcb0

// @f4 0x14206fd30
namespace f4m_14206fd30 {
void FUN_1420c6790();

void FUN_14206fd30(uint32_t *argument1,uint64_t *argument2)



{

  uint64_t *destination1;

  uint64_t *value2;

  uint64_t value3;

  

  destination1 = (uint64_t *)(argument1 + 2);

  *argument1 = *(uint32_t *)*argument2;

  value2 = (uint64_t *)argument2[1];

  if (value2 != destination1) {

    value3 = *value2;

    if (value3 != 0) {

      *(uint32_t *)(value3 + 0x20) = *(int *)(value3 + 0x20) + 1U & 0x8fbfffff;

    }

    value3 = *destination1;

    if (value3 != 0) {

      if ((value3 & 1) != 0) {

        *destination1 = value3 - 1;

        *destination1 = *value2;

        return;

      }

      if ((*(uint32_t *)(value3 + 0x20) & 0x3fffff) != 0) {

        *(uint32_t *)(value3 + 0x20) = *(uint32_t *)(value3 + 0x20) - 1;

        FUN_1420c6790();

      }

    }

    *destination1 = *value2;

  }

  return;

}
}   // namespace f4m_14206fd30

// @f4 0x14206fdf0
namespace f4m_14206fdf0 {
extern "C" void FUN_1421281b0(void* p);
extern "C" void FUN_142128e20(void* p);

struct Cls_14206fdf0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Cls_14206fdf0* FUN_14206fdf0(Cls_14206fdf0* self, Cls_14206fdf0* src)
{
    self->unk00 = src->unk00;
    if (src->unk08 != nullptr) {
        FUN_1421281b0(src->unk08);
    }
    if (self->unk08 != nullptr) {
        FUN_142128e20(self->unk08);
    }
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_14206fdf0

// @f4 0x14206fe40
namespace f4m_14206fe40 {
extern "C" void FUN_1421281b0(void* p);
extern "C" void FUN_142128e20(void* p);

struct Cls_14206fe40 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

extern "C" void FUN_14206fe40(Cls_14206fe40* self, void* src)
{
    void** p = *reinterpret_cast<void***>(src);
    self->unk00 = *p;
    void** q = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(src) + 8);
    void* r = *q;
    if (r != nullptr) {
        FUN_1421281b0(r);
    }
    void* s = self->unk08;
    if (s != nullptr) {
        FUN_142128e20(s);
    }
    self->unk08 = *q;
    self->unk10 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 8);
}
}   // namespace f4m_14206fe40

// @f4 0x14206fe90
namespace f4m_14206fe90 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_142080fd0(void* dst, void* src);

struct Cls_14206fe90 {
    uint32_t unk00;
    uint32_t pad04;
    void* ptr08;
    uint8_t unk10[0x10];
};

extern "C" Cls_14206fe90* FUN_14206fe90(Cls_14206fe90* self, Cls_14206fe90* src)
{
    self->unk00 = src->unk00;
    void* p = src->ptr08;
    *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18) += 1;
    void* q = self->ptr08;
    if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        FUN_1421aca00(q);
    }
    self->ptr08 = p;
    FUN_142080fd0(&self->unk10, &src->unk10);
    return self;
}
}   // namespace f4m_14206fe90

// @f4 0x14206fef0
namespace f4m_14206fef0 {
struct CountedObject {
    uint32_t field00;
    uint32_t field04;
    uint64_t field08;
    uint64_t field10;
    uint32_t refCount;
};

struct HeldReference {
    uint32_t value;
    CountedObject* object;
};

struct VariantValue {
    uint64_t word0;
    uint64_t word8;
    uint64_t word10;
    uint64_t word18;
};

struct ReferenceSource {
    HeldReference* reference;
    VariantValue* variant;
};

struct ReferenceTarget {
    uint32_t value;
    CountedObject* object;
    VariantValue variant;
};

void FUN_1421aca00(CountedObject* object);
void FUN_142080fd0(VariantValue* target, const VariantValue* source);

void FUN_14206fef0(ReferenceTarget* self, const ReferenceSource* source)
{
    HeldReference* reference = source->reference;
    self->value = reference->value;

    CountedObject* next = reference->object;
    ++next->refCount;

    CountedObject* previous = self->object;
    if (--previous->refCount == 0) {
        FUN_1421aca00(previous);
    }
    self->object = next;

    FUN_142080fd0(&self->variant, source->variant);
}
}   // namespace f4m_14206fef0

// @f4 0x14206ff50
namespace f4m_14206ff50 {
// A reference-counted target: its count shares a word with flag bits at +0x20.
// src: reasoned name (same smart pointer as the solved 0x1420718f0)
struct Target {
    uint8_t  pad000[0x20];
    uint32_t refAndFlags;   // +0x20
};

extern "C" void FUN_1420c6790(void* object);

// An owning pointer with a tagged low bit.  src: reasoned name
struct SmartPtr {
    void* ptr;   // +0x00

    SmartPtr& operator=(const SmartPtr& rhs)
    {
        if (&rhs != this)
        {
            Target* incoming = (Target*)rhs.ptr;
            if (incoming != NULL)
                incoming->refAndFlags = (incoming->refAndFlags + 1) & 0x8fbfffff;

            void* old = ptr;
            if (old != NULL)
            {
                if (((uintptr_t)old & 1) != 0)
                {
                    ptr = (void*)((uintptr_t)old - 1);
                }
                else
                {
                    Target* target = (Target*)old;
                    if ((target->refAndFlags & 0x3fffff) != 0)
                    {
                        --target->refAndFlags;
                        FUN_1420c6790(target);
                    }
                }
            }

            ptr = rhs.ptr;
        }
        return *this;
    }
};

// The assigned object: two raw fields and the smart pointer at +0x10.
// src: reasoned name
struct Object {
    void*    field00;   // +0x00
    void*    field08;   // +0x08
    SmartPtr field10;   // +0x10
};

// Copies the two fields and assigns the smart pointer.  src: reasoned name
Object* FUN_14206ff50(Object* self, const Object* rhs)
{
    self->field00 = rhs->field00;
    self->field08 = rhs->field08;
    self->field10 = rhs->field10;
    return self;
}
}   // namespace f4m_14206ff50

// @f4 0x14206ffe0
namespace f4m_14206ffe0 {
// Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<
// Scaleform::GFx::AS3::Instances::fl::Namespace>,340>::Key, Scaleform::GFx::AS3::SPtr<
// Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::FixedSizeHash<...>>::operator=
// src: PDB 1.10.155

// Scaleform::GFx::AS3::GASRefCountBase (RefCount at 0x20). // src: PDB 1.10.155
struct GASRefCountBase
{
    void* __vftable;
    void* pRCC;
    const GASRefCountBase* pNext;
    const GASRefCountBase* pPrev;
    unsigned int RefCount;
};

struct Namespace : GASRefCountBase
{
};

// Scaleform::GFx::AS3::SPtr<T>: single tagged object pointer. // src: PDB 1.10.155
struct NamespaceSPtr
{
    Namespace* pObject;
};

// AbcMultinameHash<SPtr<Namespace>,340>::Key. // src: PDB 1.10.155
struct MultinameKey
{
    unsigned __int64 NsInd;
    __int64 NextMnInd;
};

// Scaleform::HashNode<Key, SPtr<Namespace>, Hash> with its NodeRef view. // src: PDB 1.10.155
struct MultinameHashNode
{
    MultinameKey First;
    NamespaceSPtr Second;

    struct NodeRef
    {
        const MultinameKey* pFirst;
        const NamespaceSPtr* pSecond;
    };
};

// Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal. // src: PDB 1.10.155
void FUN_1420c6790(GASRefCountBase* self);

// src: PDB 1.10.155
void FUN_14206ffe0(MultinameHashNode* this_, const MultinameHashNode::NodeRef* src)
{
    this_->First = *src->pFirst;
    NamespaceSPtr* second = &this_->Second;
    const NamespaceSPtr* srcSecond = src->pSecond;
    if (srcSecond != second)
    {
        Namespace* pNew = srcSecond->pObject;
        if (pNew != nullptr)
        {
            pNew->RefCount = (pNew->RefCount + 1) & 0x8FBFFFFF;
        }
        Namespace* pOld = second->pObject;
        if (pOld != nullptr)
        {
            if (((__int64)pOld & 1) != 0)
            {
                second->pObject = (Namespace*)((char*)pOld - 1);
            }
            else
            {
                unsigned int refCount = pOld->RefCount;
                if ((refCount & 0x3FFFFF) != 0)
                {
                    pOld->RefCount = refCount - 1;
                    FUN_1420c6790(pOld);
                }
            }
        }
        second->pObject = srcSecond->pObject;
    }
}
}   // namespace f4m_14206ffe0
