// src/f4staging/f4blk_141230000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141233000
namespace f4m_141233000 {
struct FUN_141233000_Path {
    uint8_t base[0xd0];
    uint8_t request[1];
};

void FUN_141232c60(void* request, FUN_141233000_Path* path);

// Forwards the embedded request member together with the owning path.
void FUN_141233000(FUN_141233000_Path* path)
{
    FUN_141232c60(path->request, path);
}
}   // namespace f4m_141233000

// @f4 0x141233010
namespace f4m_141233010 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233010(char* rcx)
{
    return FUN_141232c60(rcx + 264, rcx);
}
}   // namespace f4m_141233010

// @f4 0x141233020
namespace f4m_141233020 {
// src: reasoned name

void* FUN_141232d00(void*, void*);

void* FUN_141233020(char* rcx)
{
    return FUN_141232d00(rcx + 208, rcx);
}
}   // namespace f4m_141233020

// @f4 0x141233030
namespace f4m_141233030 {
// src: reasoned name

void* FUN_141232da0(void*, void*);

void* FUN_141233030(char* rcx)
{
    return FUN_141232da0(rcx + 208, rcx);
}
}   // namespace f4m_141233030

// @f4 0x141233040
namespace f4m_141233040 {
// src: reasoned name

void* FUN_141232e40(void*, void*);

void* FUN_141233040(char* rcx)
{
    return FUN_141232e40(rcx + 208, rcx);
}
}   // namespace f4m_141233040

// @f4 0x141233050
namespace f4m_141233050 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233050(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233050

// @f4 0x1412330b0
namespace f4m_1412330b0 {
// A polymorphic object with an atomic reference count; when the last reference is dropped its
// destruction is dispatched through the first virtual slot.
struct RefCountedObject {
    virtual void Release(uint32_t flags) = 0;
    uint32_t refCount;
};

struct CombatPathState {
    char pad[0x120];
    RefCountedObject* target;
};

extern void* DAT_145a5c770;
bool FUN_1411de900(void* queue, void* owner, RefCountedObject** target);

// Submits a path request while keeping the destination object alive across the call.
bool FUN_1412330b0(CombatPathState* self) {
    RefCountedObject* target = self->target;
    if (target)
        _InterlockedIncrement((long*)&target->refCount);
    bool ok = FUN_1411de900(DAT_145a5c770, self, &target);
    RefCountedObject* p = target;
    if (p) {
        if (_InterlockedDecrement((long*)&p->refCount) == 0)
            p->Release(1);
    }
    return ok;
}
}   // namespace f4m_1412330b0

// @f4 0x141233110
namespace f4m_141233110 {
// src: reasoned name

void* FUN_141232ee0(void*, void*);

void* FUN_141233110(char* rcx)
{
    return FUN_141232ee0(rcx + 208, rcx);
}
}   // namespace f4m_141233110

// @f4 0x141233120
namespace f4m_141233120 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_141233120(char* rcx)
{
    return FUN_1411dc9d0(rcx + 208, rcx);
}
}   // namespace f4m_141233120

// @f4 0x141233130
namespace f4m_141233130 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233130(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 272);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233130

// @f4 0x141233190
namespace f4m_141233190 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233190(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233190

// @f4 0x1412331f0
namespace f4m_1412331f0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412331f0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 264);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412331f0

// @f4 0x141233250
namespace f4m_141233250 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_141233250(char* rcx)
{
    return FUN_1411dc9d0(rcx + 208, rcx);
}
}   // namespace f4m_141233250

// @f4 0x141233260
namespace f4m_141233260 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233260(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233260

// @f4 0x1412332c0
namespace f4m_1412332c0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412332c0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 288);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412332c0

// @f4 0x141233320
namespace f4m_141233320 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233320(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 224);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233320

// @f4 0x141233380
namespace f4m_141233380 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233380(char* rcx)
{
    return FUN_141232c60(rcx + 216, rcx);
}
}   // namespace f4m_141233380

// @f4 0x141233390
namespace f4m_141233390 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233390(char* rcx)
{
    return FUN_141232c60(rcx + 152, rcx);
}
}   // namespace f4m_141233390

// @f4 0x1412333a0
namespace f4m_1412333a0 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_1412333a0(char* rcx)
{
    return FUN_141232c60(rcx + 208, rcx);
}
}   // namespace f4m_1412333a0

// @f4 0x1412333b0
namespace f4m_1412333b0 {
// src: reasoned name

void* FUN_141232d00(void*, void*);

void* FUN_1412333b0(char* rcx)
{
    return FUN_141232d00(rcx + 152, rcx);
}
}   // namespace f4m_1412333b0

// @f4 0x1412333c0
namespace f4m_1412333c0 {
// src: reasoned name

void* FUN_141232da0(void*, void*);

void* FUN_1412333c0(char* rcx)
{
    return FUN_141232da0(rcx + 152, rcx);
}
}   // namespace f4m_1412333c0

// @f4 0x1412333d0
namespace f4m_1412333d0 {
// src: reasoned name

void* FUN_141232e40(void*, void*);

void* FUN_1412333d0(char* rcx)
{
    return FUN_141232e40(rcx + 152, rcx);
}
}   // namespace f4m_1412333d0

// @f4 0x1412333e0
namespace f4m_1412333e0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412333e0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412333e0

// @f4 0x141233440
namespace f4m_141233440 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233440(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 232);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233440

// @f4 0x1412334a0
namespace f4m_1412334a0 {
// src: reasoned name

void* FUN_141232ee0(void*, void*);

void* FUN_1412334a0(char* rcx)
{
    return FUN_141232ee0(rcx + 152, rcx);
}
}   // namespace f4m_1412334a0

// @f4 0x1412334b0
namespace f4m_1412334b0 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_1412334b0(char* rcx)
{
    return FUN_1411dc9d0(rcx + 152, rcx);
}
}   // namespace f4m_1412334b0

// @f4 0x1412334c0
namespace f4m_1412334c0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412334c0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 216);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412334c0

// @f4 0x141233520
namespace f4m_141233520 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233520(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233520

// @f4 0x141233580
namespace f4m_141233580 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233580(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233580

// @f4 0x1412335e0
namespace f4m_1412335e0 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_1412335e0(char* rcx)
{
    return FUN_1411dc9d0(rcx + 152, rcx);
}
}   // namespace f4m_1412335e0

// @f4 0x1412335f0
namespace f4m_1412335f0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412335f0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412335f0

// @f4 0x141233650
namespace f4m_141233650 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233650(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 232);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233650

// @f4 0x1412336b0
namespace f4m_1412336b0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412336b0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 192);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412336b0

// @f4 0x141233710
namespace f4m_141233710 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233710(char* rcx)
{
    return FUN_141232c60(rcx + 184, rcx);
}
}   // namespace f4m_141233710

// @f4 0x141233720
namespace f4m_141233720 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233720(char* rcx)
{
    return FUN_141232c60(rcx + 120, rcx);
}
}   // namespace f4m_141233720

// @f4 0x141233730
namespace f4m_141233730 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233730(char* rcx)
{
    return FUN_141232c60(rcx + 176, rcx);
}
}   // namespace f4m_141233730

// @f4 0x141233740
namespace f4m_141233740 {
// src: reasoned name

void* FUN_141232d00(void*, void*);

void* FUN_141233740(char* rcx)
{
    return FUN_141232d00(rcx + 120, rcx);
}
}   // namespace f4m_141233740

// @f4 0x141233750
namespace f4m_141233750 {
// src: reasoned name

void* FUN_141232da0(void*, void*);

void* FUN_141233750(char* rcx)
{
    return FUN_141232da0(rcx + 120, rcx);
}
}   // namespace f4m_141233750

// @f4 0x141233760
namespace f4m_141233760 {
// src: reasoned name

void* FUN_141232e40(void*, void*);

void* FUN_141233760(char* rcx)
{
    return FUN_141232e40(rcx + 120, rcx);
}
}   // namespace f4m_141233760

// @f4 0x141233770
namespace f4m_141233770 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233770(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233770

// @f4 0x1412337d0
namespace f4m_1412337d0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412337d0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 200);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412337d0

// @f4 0x141233830
namespace f4m_141233830 {
// src: reasoned name

void* FUN_141232ee0(void*, void*);

void* FUN_141233830(char* rcx)
{
    return FUN_141232ee0(rcx + 120, rcx);
}
}   // namespace f4m_141233830

// @f4 0x141233840
namespace f4m_141233840 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_141233840(char* rcx)
{
    return FUN_1411dc9d0(rcx + 120, rcx);
}
}   // namespace f4m_141233840

// @f4 0x141233850
namespace f4m_141233850 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233850(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 184);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233850

// @f4 0x1412338b0
namespace f4m_1412338b0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412338b0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412338b0

// @f4 0x141233910
namespace f4m_141233910 {
struct PathRegistry;

struct PathDestination {
    virtual void Destroy(uint32_t destructionFlags);
    long referenceCount;
};

struct DestinationReference {
    PathDestination* destination;

    DestinationReference(const DestinationReference& source)
        : destination(source.destination)
    {
        if (destination)
            _InterlockedIncrement(&destination->referenceCount);
    }

    void Release()
    {
        PathDestination* value = destination;
        if (value && _InterlockedDecrement(&value->referenceCount) == 0)
            value->Destroy(1);
    }
};

struct CombatCoveredPath {
    unsigned char pathState[0xb0];
    DestinationReference target;

    bool FUN_141233910();
};

extern PathRegistry* DAT_145a5c770;

bool FUN_1411de900(PathRegistry* registry, CombatCoveredPath* path, DestinationReference* destination);

bool CombatCoveredPath::FUN_141233910()
{
    DestinationReference destination(target);
    const bool result = FUN_1411de900(DAT_145a5c770, this, &destination);
    destination.Release();
    return result;
}
}   // namespace f4m_141233910

// @f4 0x141233970
namespace f4m_141233970 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_141233970(char* rcx)
{
    return FUN_1411dc9d0(rcx + 120, rcx);
}
}   // namespace f4m_141233970

// @f4 0x141233980
namespace f4m_141233980 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233980(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233980

// @f4 0x1412339e0
namespace f4m_1412339e0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1412339e0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 200);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1412339e0

// @f4 0x141233a40
namespace f4m_141233a40 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233a40(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 136);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233a40

// @f4 0x141233aa0
namespace f4m_141233aa0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void FUN_141233aa0();
};

void FUN_141232c60(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::FUN_141233aa0()
{
    FUN_141232c60(&member, this);
}
}   // namespace f4m_141233aa0

// @f4 0x141233ab0
namespace f4m_141233ab0 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233ab0(char* rcx)
{
    return FUN_141232c60(rcx + 64, rcx);
}
}   // namespace f4m_141233ab0

// @f4 0x141233ac0
namespace f4m_141233ac0 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141233ac0(char* rcx)
{
    return FUN_141232c60(rcx + 120, rcx);
}
}   // namespace f4m_141233ac0

// @f4 0x141233ad0
namespace f4m_141233ad0 {
// src: reasoned name

void* FUN_141232d00(void*, void*);

void* FUN_141233ad0(char* rcx)
{
    return FUN_141232d00(rcx + 64, rcx);
}
}   // namespace f4m_141233ad0

// @f4 0x141233ae0
namespace f4m_141233ae0 {
// src: reasoned name

void* FUN_141232da0(void*, void*);

void* FUN_141233ae0(char* rcx)
{
    return FUN_141232da0(rcx + 64, rcx);
}
}   // namespace f4m_141233ae0

// @f4 0x141233af0
namespace f4m_141233af0 {
// src: reasoned name

void* FUN_141232e40(void*, void*);

void* FUN_141233af0(char* rcx)
{
    return FUN_141232e40(rcx + 64, rcx);
}
}   // namespace f4m_141233af0

// @f4 0x141233b00
namespace f4m_141233b00 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233b00(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233b00

// @f4 0x141233b60
namespace f4m_141233b60 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233b60(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 144);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233b60

// @f4 0x141233bc0
namespace f4m_141233bc0 {
// src: reasoned name

void* FUN_141232ee0(void*, void*);

void* FUN_141233bc0(char* rcx)
{
    return FUN_141232ee0(rcx + 64, rcx);
}
}   // namespace f4m_141233bc0

// @f4 0x141233bd0
namespace f4m_141233bd0 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_141233bd0(char* rcx)
{
    return FUN_1411dc9d0(rcx + 64, rcx);
}
}   // namespace f4m_141233bd0

// @f4 0x141233be0
namespace f4m_141233be0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233be0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 128);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233be0

// @f4 0x141233c40
namespace f4m_141233c40 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233c40(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233c40

// @f4 0x141233ca0
namespace f4m_141233ca0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233ca0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233ca0

// @f4 0x141233d00
namespace f4m_141233d00 {
// src: reasoned name

void* FUN_1411dc9d0(void*, void*);

void* FUN_141233d00(char* rcx)
{
    return FUN_1411dc9d0(rcx + 64, rcx);
}
}   // namespace f4m_141233d00

// @f4 0x141233d10
namespace f4m_141233d10 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141233d10(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141233d10

// @f4 0x141233d70
namespace f4m_141233d70 {
// Base of the reference-counted combat objects (src: PDB 1.10.155). Its first vtable slot is the
// deleting destructor, reached with the delete flag when the last reference goes away.
struct NiRefObject
{
    virtual void DeleteThis(int aFlag);  // src: reasoned
    unsigned int m_uiRefCount;           // +0x08
};

// Intrusive smart pointer used for the pathing requests (src: PDB 1.10.155).
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSPathingRequest : NiRefObject
{
};

// Pathing request object handed to the combat path manager (src: PDB 1.10.155).
struct CombatPathT
{
    void* pVtbl;                 // +0x00
    unsigned int m_uiRefCount;   // +0x08
    unsigned int m_unk0C;        // +0x0C
    void* pUnk10;                // +0x10
    void* pUnk18;                // +0x18
    void* pUnk20;                // +0x20
    void* pUnk28;                // +0x28
    void* pUnk30;                // +0x30
    void* pUnk38;                // +0x38
    void* pUnk40;                // +0x40
    void* pUnk48;                // +0x48
    void* pUnk50;                // +0x50
    void* pUnk58;                // +0x58
    void* pUnk60;                // +0x60
    void* pUnk68;                // +0x68
    void* pUnk70;                // +0x70
    void* pUnk78;                // +0x78
    void* pUnk80;                // +0x80
    void* pUnk88;                // +0x88
    BSTSmartPointer<BSPathingRequest> spRequest;  // +0x90
};

struct CombatPathManager
{
};

// CombatPathManager::QueuePath (src: PDB 1.10.155)
bool FUN_1411de900(CombatPathManager* apManager, CombatPathT* apPath,
                   const BSTSmartPointer<BSPathingRequest>* aspRequest);

extern CombatPathManager* DAT_145a5c770;  // the path manager singleton instance

// src: PDB 1.10.155
// CombatPathT<CombatPath,CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>::QueueRequest:
// hands a copy of the pathing request to the manager and reports whether it was queued.
bool FUN_141233d70(CombatPathT* apPath)
{
    BSPathingRequest* pRequest = apPath->spRequest.pPtr;
    if (pRequest != nullptr) {
        _InterlockedIncrement((long*)&pRequest->m_uiRefCount);
    }
    bool bQueued = FUN_1411de900(DAT_145a5c770, apPath,
                                 (const BSTSmartPointer<BSPathingRequest>*)&pRequest);
    if (pRequest != nullptr) {
        BSPathingRequest* pQueued = pRequest;
        if (_InterlockedDecrement((long*)&pQueued->m_uiRefCount) == 0) {
            pQueued->DeleteThis(1);
        }
    }
    return bQueued;
}
}   // namespace f4m_141233d70

// @f4 0x141233df0
namespace f4m_141233df0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_141233df0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_141233df0

// @f4 0x141233e50
namespace f4m_141233e50 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_141233e50(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_141233e50

// @f4 0x141233eb0
namespace f4m_141233eb0 {
struct Stream_141233eb0;

class Shared_141233eb0
{
public:
    virtual void* Delete(uint32_t flags);
    long count;
};

struct SharedRef_141233eb0
{
    Shared_141233eb0* ptr;
};

class WriterBase_141233eb0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Write(SharedRef_141233eb0* ref);

    char pad08[8];
};

class Writer_FUN_140f3fe10 : public WriterBase_141233eb0
{
public:
    Writer_FUN_140f3fe10(Stream_141233eb0* stream) throw();
};

struct Part08_141233eb0 { char data[8]; void FUN_1411fbc00(Stream_141233eb0* stream) throw(); };
struct Part70_141233eb0 { char data[8]; void FUN_1411ece80(Stream_141233eb0* stream) throw(); };

void FUN_140f3fe30(WriterBase_141233eb0* writer) throw();

struct Object_141233eb0
{
    void FUN_141233eb0(Stream_141233eb0* stream);

    Shared_141233eb0* shared;   // 0x00
    Part08_141233eb0 part08;    // 0x08
    char pad10[0x70 - 0x10];
    Part70_141233eb0 part70;    // 0x70
};

void Object_141233eb0::FUN_141233eb0(Stream_141233eb0* stream)
{
    {
        Writer_FUN_140f3fe10 writer(stream);
        SharedRef_141233eb0 ref;
        ref.ptr = shared;
        if (ref.ptr) {
            _InterlockedIncrement(&ref.ptr->count);
        }
        WriterBase_141233eb0& base = writer;
        base.Write(&ref);
        Shared_141233eb0* p = ref.ptr;
        if (p) {
            if (_InterlockedDecrement(&p->count) == 0) {
                p->Delete(1);
            }
        }
        FUN_140f3fe30(&writer);
    }
    part08.FUN_1411fbc00(stream);
    part70.FUN_1411ece80(stream);
}
}   // namespace f4m_141233eb0

// @f4 0x141233f40
namespace f4m_141233f40 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_141233eb0(void* p, void* arg);
void FUN_1411de660(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141233f40(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_141233eb0(self + 280, arg);
    FUN_1411de660(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141233f40
