// src/f4staging/f4blk_140780000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14078a020
namespace f4m_14078a020 {
// src: RTTI
struct NavMeshSearchHide;

void FUN_14251a590(NavMeshSearchHide* self);

// src: RTTI
struct NavMeshSearchHide
{
    void* vtable;
    uint8_t unk08[0x1b0 - 0x08];
    void* unk1b0;                 
    void* unk1b8;                 
    uint8_t unk1c0[0x1e0 - 0x1c0];
    void* unk1e0;                 
    void* unk1e8;                 
};

extern char DAT_142d002c0;

NavMeshSearchHide* FUN_14078a020(NavMeshSearchHide* self, void* arg1, void* arg2, void* arg3, void* arg4)
{
    FUN_14251a590(self);
    self->vtable = &DAT_142d002c0;
    self->unk1b8 = arg1;
    self->unk1e0 = arg3;
    self->unk1e8 = arg2;
    return self;
}
}   // namespace f4m_14078a020

// @f4 0x14078a090
namespace f4m_14078a090 {
struct DispatchObject14078a090 { const void* dispatch; };
extern const char DAT_142d002c0[];
void FUN_14251a5e0(DispatchObject14078a090* self);

void FUN_14078a090(DispatchObject14078a090* self)
{
    self->dispatch = DAT_142d002c0;
    FUN_14251a5e0(self);
}
}   // namespace f4m_14078a090

// @f4 0x14078a520
namespace f4m_14078a520 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b8];
	unsigned __int64 u1c0;
};

extern void* DAT_142d002e0[];
void FUN_142519dd0();

Object* FUN_14078a520(Object* apThis, void*, void*, void*, unsigned __int64 auiArg4)
{
	FUN_142519dd0();
	apThis->pVtable = DAT_142d002e0;
	apThis->u1c0 = auiArg4;
	return apThis;
}
}   // namespace f4m_14078a520

// @f4 0x14078a560
namespace f4m_14078a560 {
extern "C" void FUN_1406d84d0(void* self);
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_140783350(void* self);
extern "C" void FUN_142519db0(void* self);

struct Cls_14078a560 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x128];
    void* unk_138;
    uint8_t unk140[0x18];
    uint32_t unk_158;
    uint32_t unk_15c;
    void* unk_160;
    uint8_t unk168[0x48];
    void* unk_1b0;
};

struct RefCounted_14078a560 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14078a560(Cls_14078a560* self)
{
    void* p = self->unk_1b0;
    if (p != nullptr) {
        FUN_1406d84d0(p);
    }

    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x158;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        FUN_141b11be0(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x48) = 0;
    }
    FUN_141b10fc0(rbx + 0x48);

    void* rc = self->unk_138;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14078a560*>(rc)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }

    FUN_140783350(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_142519db0(self);
}
}   // namespace f4m_14078a560

// @f4 0x14078a610
namespace f4m_14078a610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14078a560(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14078a610(void* apArg1, int apArg2)
{
    FUN_14078a560(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14078a610

// @f4 0x14078a670
namespace f4m_14078a670 {
// NavMeshSearchHide, virtual slot 0 (scalar deleting destructor): resets the vtable, runs the base search teardown
// and, when bit 0 of the flags is set, returns the object's memory to the pooled heap.

struct HeapPool14078a670
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern HeapPool14078a670 DAT_1438cc980;
extern int32_t DAT_1438cce00;

class NavMeshSearchHide
{
public:
	virtual NavMeshSearchHide* FUN_14078a670(uint32_t a_flags);

	~NavMeshSearchHide() { FUN_14251a5e0(); }

	void FUN_14251a5e0();

	uint64_t unk08;  // 08
};

// src: RTTI (NavMeshSearchHide, virtual slot 0)
NavMeshSearchHide* NavMeshSearchHide::FUN_14078a670(uint32_t a_flags)
{
	this->NavMeshSearchHide::~NavMeshSearchHide();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, 0);
	}
	return this;
}
}   // namespace f4m_14078a670

// @f4 0x14078a6d0
namespace f4m_14078a6d0 {
// First-stage hide-filter test on the search object.
extern bool FUN_142519fe0(void* self, void* arg1, void* arg2);

// Second-stage test performed on the nested filter state at offset 0x1c0.
extern bool FUN_14078a730(void* state, void* arg1, void* arg2);

bool FUN_14078a6d0(void* self, void* arg1, void* arg2)
{
    if (FUN_142519fe0(self, arg1, arg2))
        if (FUN_14078a730((char*)self + 0x1c0, arg1, arg2))
            return true;
    return false;
}
}   // namespace f4m_14078a6d0

// @f4 0x14078a8d0
namespace f4m_14078a8d0 {
// Base search object built by NavmeshSearchBase_FUN_140782b70 (an AStarSearch over navmesh triangles); fields named by offset.
class NavmeshSearchBase_FUN_140782b70
{
public:
    NavmeshSearchBase_FUN_140782b70();
    virtual ~NavmeshSearchBase_FUN_140782b70();

    int unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    void* unk48;
    int unk50;
    int unk54;
    void* unk58;
    void* unk60;
    float unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    int unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    bool unk160;
};

struct NullPtr { NullPtr() : ptr(0) {} void* ptr; };

struct SubC0
{
    SubC0() : unk08(0), unk10(0), unk18(0) { unk00 = -3; unk20 = 3.402823466e+38f; }
    signed char unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

// src: RTTI (??_7NavMeshSearchLOS@@6B@)
class NavMeshSearchLOS : public NavmeshSearchBase_FUN_140782b70
{
public:
    NavMeshSearchLOS();
    virtual ~NavMeshSearchLOS();

    NullPtr unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    NullPtr unk190;
    bool unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    SubC0 unk1C0;
};

NavMeshSearchLOS::NavMeshSearchLOS()
    : unk198(false)
{
}
}   // namespace f4m_14078a8d0

// @f4 0x14078a940
namespace f4m_14078a940 {
extern "C" void FUN_14251f7e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" void FUN_140783260(void* self);
extern "C" void* DAT_142d00338;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14078a940 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct Cls_14078a940 {
    void* vtable;
    uint8_t unk08[0x160];
    void* unk168;
    uint8_t unk170[0x20];
    RefCounted_14078a940* unk190;
};

struct RefCounted2_14078a940 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14078a940(Cls_14078a940* self)
{
    RefCounted_14078a940* rdi = self->unk190;
    self->vtable = &DAT_142d00338;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            FUN_14251f7e0(rdi);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        }
    }
    void* rcx = self->unk168;
    if (rcx != nullptr) {
        RefCounted2_14078a940* rc = reinterpret_cast<RefCounted2_14078a940*>(rcx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    FUN_140783260(self);
}
}   // namespace f4m_14078a940
