// src/f4staging/f4blk_140bd0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140bd4250
namespace f4m_140bd4250 {
struct MenuMovieController;
struct VATSMenu {
    char base[0xE8];
    MenuMovieController* movieController;
};

void FUN_14210eed0(VATSMenu* menu, float elapsed, unsigned int time);
void FUN_140bd6ce0(MenuMovieController* controller, float elapsed);

void FUN_140bd4250(VATSMenu* menu, float elapsed, unsigned int time) {
    FUN_14210eed0(menu, elapsed, time);
    FUN_140bd6ce0(menu->movieController, elapsed);
}
}   // namespace f4m_140bd4250

// @f4 0x140bd4290
namespace f4m_140bd4290 {
// FUN_140bd4290: passes the call on to the object held at +0xE8.
// src: reasoned (name unknown)
struct Inner_140bd4290 {
    uint64_t unk00;  // 00

    void FUN_140bd6ed0();
};

struct Object_140bd4290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    Inner_140bd4290* inner;  // E8

    void FUN_140bd4290();
};

void Object_140bd4290::FUN_140bd4290()
{
    inner->FUN_140bd6ed0();
}
}   // namespace f4m_140bd4290

// @f4 0x140bd42b0
namespace f4m_140bd42b0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ArrObj_bd42b0 {
    uint8_t unk00[0x40];
    uint32_t* items;
    uint64_t unk48;
    uint32_t count;
};

struct LockObj_bd42b0 {
    uint8_t unk00[8];
    uint8_t list1[0x18];
    uint8_t list2[0x30];
    BSSpinLock lock;
};

extern uint32_t DAT_145a68fb8;
extern ArrObj_bd42b0* DAT_1458cee98;
extern LockObj_bd42b0* DAT_1458d32f0;

extern "C" uint8_t __fastcall FUN_140bd4740(uint32_t* pId, uint8_t flag);
extern "C" void __fastcall FUN_140be1ac0(void* list, uint8_t*** pppFound);
extern "C" void __fastcall FUN_140bd49e0(uint8_t flag);
extern "C" void __fastcall FUN_1412be320(const char* msg);

void __fastcall target_140bd42b0() {
    if (DAT_145a68fb8 != 0) {
        return;
    }
    uint8_t found = 0;
    ArrObj_bd42b0* arr = DAT_1458cee98;
    bool keepGoing = true;
    for (uint32_t i = 0; i < arr->count; ++i) {
        if (!keepGoing) {
            break;
        }
        uint32_t id = arr->items[i];
        found = FUN_140bd4740(&id, 1);
        keepGoing = (found == 0);
    }
    if (!found) {
        LockObj_bd42b0* obj = DAT_1458d32f0;
        uint8_t* pFound = &found;
        {
            LockGuard guard(&obj->lock);
            uint8_t** ppFound = &pFound;
            FUN_140be1ac0(obj->list1, &ppFound);
            FUN_140be1ac0(obj->list2, &ppFound);
        }
    }
    if (found) {
        FUN_140bd49e0(1);
    } else {
        FUN_1412be320("UIVATSNoTarget");
    }
}
}   // namespace f4m_140bd42b0

// @f4 0x140bd43e0
namespace f4m_140bd43e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140bd43e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140bd43e0

// @f4 0x140bd4410
namespace f4m_140bd4410 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140bd4410(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140bd4410

// @f4 0x140bd4530
namespace f4m_140bd4530 {
struct Object_140bd4530;

struct Object_140bd4530
{
    uint8_t pad0[0xd48];
    float md48; // +0xd48
    int md4c; // +0xd4c
};

extern "C" {
extern int DAT_145a68fb8;
extern unsigned char DAT_143782bc8;
extern unsigned char DAT_145a68fa8[];
extern void* DAT_1458d0898;
extern void* DAT_1458d0ac8;
extern Object_140bd4530* DAT_145aa4388;
extern float DAT_14372fae8;
extern const char DAT_142d27a78[];
unsigned char FUN_140bd52a0();
unsigned char FUN_140bd5630();
void* FUN_140be18e0(void*, void*);
void* FUN_140be5fe0(void*, uint8_t);
void* FUN_1412be320(const char*);
unsigned char FUN_142042160(void*, void*);
void* FUN_14204c870();
void* FUN_14204cb90(void*, void*, int);
}

void* FUN_140bd4530()
{
    unsigned char tmp;
    void* tmp2;
    void* value;
    void* result;
    unsigned char result2;
    void* value14;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    void* value7;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    if (DAT_145a68fb8 != 0)
    {
        value = DAT_1458d0898;
        result = FUN_14204c870();
        result2 = FUN_142042160(value, result);
        value14 = value;
        if (result2 == 0)
        {
            result3 = FUN_140bd5630();
            void* value13;
            if (result3 != 0)
            {
                result4 = FUN_140bd52a0();
                if (result4 != 0)
                {
                    goto L_a8;
                }
                tmp = result4;
                tmp2 = &tmp;
                result5 = FUN_140be18e0(DAT_145a68fa8, &tmp2);
                if (tmp == 0)
                {
                    goto L_8c;
                }
                value7 = DAT_1458d0ac8;
                result6 = FUN_14204c870();
                result7 = FUN_14204cb90(value7, result6, 1);
                value13 = value7;
            }
            else
            {
                L_8c: ;
                result8 = FUN_140be5fe0(DAT_145a68fa8, 1);
                result9 = FUN_1412be320(DAT_142d27a78);
                value13 = value;
            }
            value14 = value13;
        }
        L_a8: ;
    }
    if (DAT_145aa4388 != 0)
    {
        if (DAT_14372fae8 > DAT_145aa4388->md48)
        {
            DAT_143782bc8 = (DAT_145aa4388->md4c == 0 ? 1 : DAT_143782bc8);
        }
    }
    return DAT_145aa4388;
}
}   // namespace f4m_140bd4530

// @f4 0x140bd48b0
namespace f4m_140bd48b0 {
// addr: 0x140bd48b0
// src: Fallout4 PC_PDB_2019 0x140bd48b0 (class layouts and signatures from the game symbols)
template <int A, int B>
class BSUntypedPointerHandle_140bd48b0 {
public:
    uint32_t handle;
};

template <class T, class H>
class BSPointerHandle_140bd48b0 : public H {
public:
    ~BSPointerHandle_140bd48b0() {}
};

class TESObjectREFR_140bd48b0;
class Actor_140bd48b0;

struct SmartPtr_140bd48b0 {
    TESObjectREFR_140bd48b0* ptr;
};

bool FUN_14000ac90(const uint32_t* handle, SmartPtr_140bd48b0& out);

class Actor_140bd48b0 {
public:
    BSPointerHandle_140bd48b0<Actor_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> > FUN_140d89690();
};

// The handle reference counter embedded in every form at +0x20.
class HandleRefObject_140bd48b0 {
public:
    void* vfptr;
    volatile long refs;

    void Release(long delta) {
        long count = _InterlockedExchangeAdd(&refs, delta) - 1;
        if ((count & 0x3ff) == 0)
            ((void (__cdecl *)(HandleRefObject_140bd48b0*))(((void**)vfptr)[1]))(this);
    }
};

// A normal intrusive reference-counted object.
class RefCountedObject_140bd48b0 {
public:
    void* vfptr;
    volatile long refs;

    void AddRef() { _InterlockedIncrement(&refs); }

    void Release(long delta) {
        long count = _InterlockedExchangeAdd(&refs, delta) - 1;
        if (count == 0)
            ((void (__cdecl *)(RefCountedObject_140bd48b0*))(((void**)vfptr)[1]))(this);
    }

    bool HasFlag42() const {
        return ((*(const uint64_t*)((const char*)this + 0x108) >> 42) & 1) != 0;
    }
};

namespace VATSMenuPrivate {

bool FUN_140bd4740(const BSPointerHandle_140bd48b0<Actor_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> >& ahREFR, bool abCheckAccumulated);
bool FUN_140bd48b0(const BSPointerHandle_140bd48b0<TESObjectREFR_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> >& ahREFR, bool abCheckAccumulated);

} // namespace VATSMenuPrivate

// src: PC_PDB_2019 0x140bd48b0 (VATSMenuPrivate::IsValidVATSTarget)

bool VATSMenuPrivate::FUN_140bd48b0(const BSPointerHandle_140bd48b0<TESObjectREFR_140bd48b0, BSUntypedPointerHandle_140bd48b0<21, 5> >& ahREFR,
                       bool abCheckAccumulated)
{
    Actor_140bd48b0* pActor = 0;
    bool result = false;
    long refDelta = -1;
    SmartPtr_140bd48b0 sptarget;
    sptarget.ptr = 0;
    FUN_14000ac90((const uint32_t*)&ahREFR, sptarget);
    TESObjectREFR_140bd48b0* pRefr = sptarget.ptr;
    if (pRefr) {
        void* pB8 = *(void**)((char*)pRefr + 0xb8);
        if (pB8 && *(uint8_t*)((char*)pB8 + 0x44) == 8) {
            pActor = (*(uint8_t*)((char*)pRefr + 0x1a) == 0x41) ? (Actor_140bd48b0*)pRefr : 0;
            if (pActor) {
                result = VATSMenuPrivate::FUN_140bd4740(pActor->FUN_140d89690(), abCheckAccumulated);
            } else {
                typedef RefCountedObject_140bd48b0* (__cdecl *VirtualFn)(TESObjectREFR_140bd48b0*);
                RefCountedObject_140bd48b0* child = ((VirtualFn*)(*(void**)pRefr))[0x460 / 8](pRefr);
                if (child)
                    child->AddRef();
                if (child && (!abCheckAccumulated || child->HasFlag42())) {
                    pRefr = sptarget.ptr;
                    result = true;
                } else {
                    if (child)
                        pRefr = sptarget.ptr;
                    result = false;
                }
                if (child) {
                    child->Release(refDelta);
                    pRefr = sptarget.ptr;
                }
            }
        }
        ((HandleRefObject_140bd48b0*)((char*)pRefr + 0x20))->Release(refDelta);
    }
    return result;
}
}   // namespace f4m_140bd48b0
