// src/f4staging/f4blk_142320000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142325030
namespace f4m_142325030 {
struct FUN_142325030_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142325030_Deque
{
    float FUN_142325030() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    FUN_142325030_Entry**   map;   // 0x28
};

float FUN_142325030_Deque::FUN_142325030() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142325030

// @f4 0x142325060
namespace f4m_142325060 {
struct FUN_142325060_Entry
{
    float    first;
    float    value;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142325060_Deque
{
    float FUN_142325060() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    FUN_142325060_Entry**   map;   // 0x28
};

float FUN_142325060_Deque::FUN_142325060() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142325060

// @f4 0x142325090
namespace f4m_142325090 {
struct Member_142325090
{
    uint8_t unk00;
};

struct Owner_142325090
{
    uint8_t unk00[0xA0];
    Member_142325090 member; // 0xA0
};

// The owner of the member (the member lives at 0xA0).
Owner_142325090* FUN_142325090(Member_142325090* member)
{
    return reinterpret_cast<Owner_142325090*>(reinterpret_cast<uint8_t*>(member) - 0xA0);
}
}   // namespace f4m_142325090

// @f4 0x1423250a0
namespace f4m_1423250a0 {
// Does nothing (an empty override or callback).
void FUN_1423250a0()
{
}
}   // namespace f4m_1423250a0

// @f4 0x1423250b0
namespace f4m_1423250b0 {
struct FUN_1423250b0_Data
{
    uint64_t unk00;
    uint8_t  part[8]; // 0x08
};

class FUN_1423250b0_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();    virtual FUN_1423250b0_Data* GetData(); // 0x1f0
};

// Reasoned: the part (0x08) of the source's (0x50) data, or none.
struct FUN_1423250b0_Object
{
    void* FUN_1423250b0() const;

    uint8_t               unk00[0x50];
    FUN_1423250b0_Source* source; // 0x50
};

void* FUN_1423250b0_Object::FUN_1423250b0() const
{
    FUN_1423250b0_Data* data = source->GetData();
    return data ? data->part : NULL;
}
}   // namespace f4m_1423250b0

// @f4 0x1423250e0
namespace f4m_1423250e0 {
// Returns zero.
int FUN_1423250e0() { return 0; }
}   // namespace f4m_1423250e0

// @f4 0x1423250f0
namespace f4m_1423250f0 {
// Returns zero.
int FUN_1423250f0() { return 0; }
}   // namespace f4m_1423250f0

// @f4 0x142325100
namespace f4m_142325100 {
// Returns zero.
int FUN_142325100() { return 0; }
}   // namespace f4m_142325100

// @f4 0x142325110
namespace f4m_142325110 {
// Returns its argument unchanged.
void* FUN_142325110(void* object)
{
    return object;
}
}   // namespace f4m_142325110

// @f4 0x142325120
namespace f4m_142325120 {
// Stand-in for the class that owns FUN_142325120; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk142325120 {
public:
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
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* FUN_142325120();
};

// Returns the pointer stored at offset 0x78.
void* Unk142325120::FUN_142325120()
{
    return unk78;
}
}   // namespace f4m_142325120

// @f4 0x142325130
namespace f4m_142325130 {
// Does nothing (an empty override or callback).
void FUN_142325130()
{
}
}   // namespace f4m_142325130

// @f4 0x142325140
namespace f4m_142325140 {
// Returns zero.
int FUN_142325140() { return 0; }
}   // namespace f4m_142325140

// @f4 0x142325150
namespace f4m_142325150 {
// Returns zero.
int FUN_142325150() { return 0; }
}   // namespace f4m_142325150

// @f4 0x142325160
namespace f4m_142325160 {
struct TargetStruct
{
    uint8_t unk00[0xa0];
    uint32_t unk0a0;
    uint32_t unk0a4;
};

extern "C" bool FUN_142325160(TargetStruct* self)
{
    if (self->unk0a0 != 0 && self->unk0a4 != 0)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_142325160

// @f4 0x142325180
namespace f4m_142325180 {
uint8_t FUN_142325180(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>(value2) < static_cast<int32_t>(value1))) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg3 + 0xc);
        if (!(static_cast<int32_t>(value4) < static_cast<int32_t>(value3))) {
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1);
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
            if (!(static_cast<int32_t>(value6) < static_cast<int32_t>(value5))) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg3);
                const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
                if (!(static_cast<int32_t>(value8) < static_cast<int32_t>(value7))) {
                    *reinterpret_cast<uint32_t*>(arg2) = (static_cast<int32_t>(value5) > static_cast<int32_t>(value7)) ? value5 : value7;
                    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
                    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
                    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
                    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (static_cast<int32_t>(value10) > static_cast<int32_t>(value11)) ? value12 : value10;
                    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
                    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
                    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
                    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = (static_cast<int32_t>(value15) > static_cast<int32_t>(value14)) ? value16 : value14;
                    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg3 + 0xc);
                    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
                    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (static_cast<int32_t>(value19) > static_cast<int32_t>(value18)) ? value18 : value19;
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142325180

// @f4 0x1423251f0
namespace f4m_1423251f0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};



unsigned char FUN_1423251f0(Object* apThis, Arg1* apArg1)
{
	if ((int)apThis->uc >= (int)apArg1->u4)
	{
	if ((int)apArg1->uc >= (int)apThis->u4)
	{
	if ((int)apArg1->u8 >= (int)apThis->u0)
	{
	unsigned int v0 = apArg1->u0;
	if ((int)apThis->u8 >= (int)v0)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1423251f0

// @f4 0x142325220
namespace f4m_142325220 {
bool FUN_142325220(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}
}   // namespace f4m_142325220

// @f4 0x142325230
namespace f4m_142325230 {
bool FUN_142325230(const uint64_t* self)
{
    return *self == 0xfffffffffffffffeULL;
}
}   // namespace f4m_142325230

// @f4 0x142325240
namespace f4m_142325240 {
// An object with packed flags at +0x4a.  src: reasoned name
struct Flags {
    char unknown000[0x4a];
    uint16_t bits;

    uint32_t FUN_142325240() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::FUN_142325240() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_142325240

// @f4 0x142325250
namespace f4m_142325250 {
// Whether the two pointers are equal.
bool FUN_142325250(const void* a, const void* b)
{
    return b == a;
}
}   // namespace f4m_142325250

// @f4 0x142325260
namespace f4m_142325260 {
// Reasoned: whether both words are nonzero.
struct FUN_142325260_Pair
{
    bool FUN_142325260() const;

    uint32_t first;  // 0x00
    uint32_t second; // 0x04
};

bool FUN_142325260_Pair::FUN_142325260() const
{
    if (first && second)
        return true;
    return false;
}
}   // namespace f4m_142325260

// @f4 0x142325280
namespace f4m_142325280 {
struct Widget_142325280 {
    char pad0[0x18];
    void* field18;
    char pad1[0xce8 - 0x20];
    char block[0xb0];
    void* ref_d98;
    void* ref_da0;
};

extern void FUN_1424352d0(void*, void*, void*);
extern void FUN_142434940(void*);
extern void FUN_142140a80(void*);
extern void FUN_14236e0a0(void*);

void FUN_142325280(Widget_142325280* self, int mode) {
    switch (mode) {
    case 0:
    case 3:
        FUN_1424352d0(self->ref_da0, self->field18, self->block);
        break;
    case 1:
        FUN_142140a80((char*)self - 0x38);
        FUN_14236e0a0(self->ref_d98);
        FUN_142434940(self->ref_da0);
        break;
    case 2:
        FUN_142434940(self->ref_da0);
        break;
    }
}
}   // namespace f4m_142325280

// @f4 0x142325400
namespace f4m_142325400 {
class DispatchInterface142325400_8d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1424352d0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_142325400(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0xde0) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xde4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xde8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdec) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdf0) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdf4) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdf8) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdfc) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe00) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe04) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe08) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe0c) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe10) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0xe14) = value27;
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142325400_8d*>(value29)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value32 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint64_t value33 = *reinterpret_cast<const uint64_t*>(arg1 + 0xdd8);
    return FUN_1424352d0(value33, value32, arg1 + 0xd20);
}
}   // namespace f4m_142325400

// @f4 0x142325520
namespace f4m_142325520 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* FUN_142325520(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142325520

// @f4 0x142325540
namespace f4m_142325540 {
// Does nothing (an empty override or callback).
void FUN_142325540()
{
}
}   // namespace f4m_142325540

// @f4 0x142325550
namespace f4m_142325550 {
// Win32 critical section (40 bytes on x64).
struct _RTL_CRITICAL_SECTION
{
    void*    DebugInfo;
    int32_t  LockCount;
    int32_t  RecursionCount;
    void*    OwningThread;
    void*    LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section) throw();

// Intrusive doubly linked list node (Scaleform style: prev, next).
struct ListNode
{
    ListNode* pPrev;  // 00
    ListNode* pNext;  // 08
};

// Scaleform-style lock: a critical section with a scoped locker.
class Lock
{
public:
    class Locker
    {
    public:
        Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&pLock->cs); }
        ~Locker() { LeaveCriticalSection(&pLock->cs); }

        Lock* pLock;
    };

    CRITICAL_SECTION cs;  // 00
};

struct SharedLock
{
    void*    pVtable;  // 00
    uint64_t uiOwner;  // 08
    Lock     lock;     // 10
};

struct ListedItem;
void FUN_14232f4d0(ListedItem* item) throw();

struct ListedItem
{
    char     header[0xa0];
    ListNode node;  // A0
};

struct ItemOwner
{
    char        header[0xdd0];
    SharedLock* pLock;   // DD0
    char        gap[0x40];
    ListNode    items;   // E18
};

void FUN_142325550(ItemOwner* owner)
{
    Lock::Locker guard(&owner->pLock->lock);
    for (ListNode* node = owner->items.pNext; node != &owner->items; node = node->pNext) {
        FUN_14232f4d0((ListedItem*)((char*)node - 0xa0));
    }
}
}   // namespace f4m_142325550

// @f4 0x1423256c0
namespace f4m_1423256c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.cpp, Matrix4F::EncloseTransformHomogeneous (SSE)
// src: PC_PDB_2019 0x1423256c0

extern const __m128 DAT_146591a60;

namespace Scaleform { namespace Render {

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
};
typedef Rect<float> RectF;

namespace SIMD {
typedef __m128 Vector4f;
struct IS
{
    static Vector4f LoadAligned(const float* p) { return _mm_load_ps(p); }
    static void StoreAligned(float* p, Vector4f r) { _mm_store_ps(p, r); }
    template<int word> static Vector4f Splat(Vector4f r0) { return Shuffle<word,word,word,word>(r0,r0); }
    template<int f0, int f1, int f2, int f3> static Vector4f Shuffle(Vector4f r0, Vector4f r1)
    { return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(f3, f2, f1, f0)); }
    static Vector4f UnpackLo(Vector4f r0, Vector4f r1) { return _mm_unpacklo_ps(r0, r1); }
    static Vector4f Multiply(Vector4f r0, Vector4f r1) { return _mm_mul_ps(r0, r1); }
    static Vector4f Divide(Vector4f r0, Vector4f r1) { return _mm_div_ps(r0, r1); }
    static Vector4f Add(Vector4f r0, Vector4f r1) { return _mm_add_ps(r0, r1); }
    static Vector4f Min(Vector4f r0, Vector4f r1) { return _mm_min_ps(r0, r1); }
    static Vector4f Max(Vector4f r0, Vector4f r1) { return _mm_max_ps(r0, r1); }
    static Vector4f Dot3(Vector4f r0, Vector4f r1)
    {
        Vector4f r = Multiply(r0, r1);
        return Add(Add(Splat<0>(r), Splat<1>(r)), Splat<2>(r));
    }
};
}

template<class T>
class Matrix4x4
{
public:
    __declspec(align(16)) T M[4][4];
    void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix4x4<float> Matrix4F;

template<> void Matrix4F::EncloseTransformHomogeneous(RectF *pr, const RectF& r) const
{
    using namespace SIMD;

    Vector4f c0000 = DAT_146591a60;

    Vector4f r0 = IS::LoadAligned(&r.x1);
    Vector4f m0 = IS::LoadAligned(M[0]);
    Vector4f m1 = IS::LoadAligned(M[1]);
    Vector4f m2 = IS::LoadAligned(M[2]);
    Vector4f m3 = IS::LoadAligned(M[3]);

    Vector4f t0  = IS::Shuffle<3,3,3,3>( m0, m1);
    Vector4f t1  = IS::Shuffle<3,3,3,3>( m2, m3);
    Vector4f mc3 = IS::Shuffle<0,2,0,2>( t0, t1 );

    Vector4f tl = IS::Shuffle<0, 1, 0, 0>(r0, c0000);
    Vector4f tr = IS::Shuffle<2, 1, 0, 0>(r0, c0000);
    Vector4f br = IS::Shuffle<2, 3, 0, 0>(r0, c0000);
    Vector4f bl = IS::Shuffle<0, 3, 0, 0>(r0, c0000);

    Vector4f x,y,z,w;
    Vector4f p0,p1,p2,p3;

    x = IS::Dot3( tl, m0 );
    y = IS::Dot3( tl, m1 );
    z = IS::Dot3( tl, m2 );
    w = IS::Dot3( tl, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p0 = IS::UnpackLo( x, y );
    p0 = IS::Shuffle<0,1,0,0>( p0, z);
    p0 = IS::Add(p0, mc3);
    p0 = IS::Divide( p0, w );

    x = IS::Dot3( tr, m0 );
    y = IS::Dot3( tr, m1 );
    z = IS::Dot3( tr, m2 );
    w = IS::Dot3( tr, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p1 = IS::UnpackLo( x, y );
    p1 = IS::Shuffle<0,1,0,0>( p1, z);
    p1 = IS::Add(p1, mc3);
    p1 = IS::Divide( p1, w );

    x = IS::Dot3( br, m0 );
    y = IS::Dot3( br, m1 );
    z = IS::Dot3( br, m2 );
    w = IS::Dot3( br, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p2 = IS::UnpackLo( x, y );
    p2 = IS::Shuffle<0,1,0,0>( p2, z);
    p2 = IS::Add(p2, mc3);
    p2 = IS::Divide( p2, w );

    x = IS::Dot3( bl, m0 );
    y = IS::Dot3( bl, m1 );
    z = IS::Dot3( bl, m2 );
    w = IS::Dot3( bl, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p3 = IS::UnpackLo( x, y );
    p3 = IS::Shuffle<0,1,0,0>( p3, z);
    p3 = IS::Add(p3, mc3);
    p3 = IS::Divide( p3, w );

    Vector4f min, max;
    min = IS::Min(p0, p1);
    min = IS::Min(min, p2);
    min = IS::Min(min, p3);
    max = IS::Max(p0, p1);
    max = IS::Max(max, p2);
    max = IS::Max(max, p3);

    Vector4f result;
    result = IS::Shuffle<0,1,0,1>(min,max);
    IS::StoreAligned( (float*)pr, result );
}

} }
}   // namespace f4m_1423256c0

// @f4 0x1423259f0
namespace f4m_1423259f0 {
// src: PC_PDB_2019 0x1423259f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layout, base class, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class Matrix4x4Data;

        // src: PDB 1.10.155 (member); the library declares the float rows 16-byte aligned
        template <>
        class Matrix4x4Data<float>
        {
        public:
            __declspec(align(16)) float M[4][4];
        };

        // src: PDB 1.10.155 (base, MultiplyMatrix)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2);
        };

        template <>
        void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2)
        {
            __m128 left0 = _mm_load_ps(m1.M[0]);
            __m128 left1 = _mm_load_ps(m1.M[1]);
            __m128 left2 = _mm_load_ps(m1.M[2]);
            __m128 left3 = _mm_load_ps(m1.M[3]);

            __m128 right0 = _mm_load_ps(m2.M[0]);
            __m128 right1 = _mm_load_ps(m2.M[1]);
            __m128 right2 = _mm_load_ps(m2.M[2]);
            __m128 right3 = _mm_load_ps(m2.M[3]);

            // each lane of a left row is spread over a register and scales one right row; the four rows of the product are built up together
            __m128 row0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, 0x00), right0);
            __m128 row1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, 0x00), right0);
            __m128 row2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, 0x00), right0);
            __m128 row3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, 0x00), right0);

            row0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left0, left0, 0x55), right1), row0);
            row1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left1, left1, 0x55), right1), row1);
            row2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left2, left2, 0x55), right1), row2);
            row3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left3, left3, 0x55), right1), row3);

            row0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left0, left0, 0xaa), right2), row0);
            row1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left1, left1, 0xaa), right2), row1);
            row2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left2, left2, 0xaa), right2), row2);
            row3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left3, left3, 0xaa), right2), row3);

            row0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left0, left0, 0xff), right3), row0);
            row1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left1, left1, 0xff), right3), row1);
            row2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left2, left2, 0xff), right3), row2);
            row3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left3, left3, 0xff), right3), row3);

            _mm_store_ps(M[0], row0);
            _mm_store_ps(M[1], row1);
            _mm_store_ps(M[2], row2);
            _mm_store_ps(M[3], row3);
        }
    }
}
}   // namespace f4m_1423259f0

// @f4 0x142325b30
namespace f4m_142325b30 {
// src: PC_PDB_2019 0x142325b30 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts, template arguments)
namespace Scaleform
{
    // The mask that keeps the last two of four floats: the function-local static of the library's SIMD constant
    // helper (src: PDB 1.10.155), through its DAT_ placeholder.
    extern __m128i DAT_143871870;

    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix2x4Data
        {
        public:
            Element M[2][4];
        };

        // src: PDB 1.10.155 (base)
        template <class Element>
        class Matrix2x4 : public Matrix2x4Data<Element>
        {
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, MultiplyMatrix and its parameters)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix2x4<Element>& m2);
        };

        // this = m1 * m2, the 2 x 4 matrix m2 taken as a 4 x 4 one whose last two rows are those of the identity: each
        // row of the result is the row's first entry times m2's first row, plus its second entry times m2's second
        // row, plus the row's own last two entries. Written with SSE, one row per register.
        template <>
        void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4<float>& m1, const Matrix2x4<float>& m2)
        {
            __m128 lastTwo = *(const __m128*)&DAT_143871870;

            __m128 row0 = _mm_load_ps(m1.M[0]);
            __m128 row1 = _mm_load_ps(m1.M[1]);
            __m128 row2 = _mm_load_ps(m1.M[2]);
            __m128 row3 = _mm_load_ps(m1.M[3]);

            __m128 first = _mm_load_ps(m2.M[0]);
            __m128 second = _mm_load_ps(m2.M[1]);

            __m128 result0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, _MM_SHUFFLE(0, 0, 0, 0)), first);
            __m128 result1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, _MM_SHUFFLE(0, 0, 0, 0)), first);
            __m128 result2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, _MM_SHUFFLE(0, 0, 0, 0)), first);
            __m128 result3 = _mm_mul_ps(_mm_shuffle_ps(row3, row3, _MM_SHUFFLE(0, 0, 0, 0)), first);

            result0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row0, row0, _MM_SHUFFLE(1, 1, 1, 1)), second), result0);
            result1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row1, row1, _MM_SHUFFLE(1, 1, 1, 1)), second), result1);
            result2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row2, row2, _MM_SHUFFLE(1, 1, 1, 1)), second), result2);
            result3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row3, row3, _MM_SHUFFLE(1, 1, 1, 1)), second), result3);

            result0 = _mm_add_ps(result0, _mm_and_ps(row0, lastTwo));
            result1 = _mm_add_ps(result1, _mm_and_ps(row1, lastTwo));
            result2 = _mm_add_ps(result2, _mm_and_ps(row2, lastTwo));
            result3 = _mm_add_ps(result3, _mm_and_ps(row3, lastTwo));

            _mm_store_ps(this->M[0], result0);
            _mm_store_ps(this->M[1], result1);
            _mm_store_ps(this->M[2], result2);
            _mm_store_ps(this->M[3], result3);
        }
    }
}
}   // namespace f4m_142325b30

// @f4 0x142325c00
namespace f4m_142325c00 {
extern const __m128i DAT_14386c760; // src: Selects the fourth component of a row.

namespace Scaleform {
namespace Render {

template <class T>
class Matrix3x4Data;

template <>
class Matrix3x4Data<float> {
public:
    __declspec(align(16)) float rows[3][4];
};

template <class T>
class Matrix4x4Data;

template <>
class Matrix4x4Data<float> {
public:
    __declspec(align(16)) float rows[4][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T> {};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
};

// src: PC_PDB_2019 0x142325c00
template <>
void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<float>& m2)
{
    const __m128 translationMask = _mm_castsi128_ps(DAT_14386c760);
    const __m128 left0 = _mm_load_ps(m1.rows[0]);
    const __m128 left1 = _mm_load_ps(m1.rows[1]);
    const __m128 left2 = _mm_load_ps(m1.rows[2]);
    const __m128 left3 = _mm_load_ps(m1.rows[3]);
    const __m128 right0 = _mm_load_ps(m2.rows[0]);
    const __m128 right1 = _mm_load_ps(m2.rows[1]);
    const __m128 right2 = _mm_load_ps(m2.rows[2]);

    const __m128 x0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[0], _mm_add_ps(_mm_add_ps(_mm_add_ps(y0, x0), z0), _mm_and_ps(left0, translationMask)));

    const __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[1], _mm_add_ps(_mm_add_ps(_mm_add_ps(y1, x1), z1), _mm_and_ps(left1, translationMask)));

    const __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[2], _mm_add_ps(_mm_add_ps(_mm_add_ps(y2, x2), z2), _mm_and_ps(left2, translationMask)));

    const __m128 x3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[3], _mm_add_ps(_mm_add_ps(_mm_add_ps(y3, x3), z3), _mm_and_ps(left3, translationMask)));
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142325c00

// @f4 0x142325d30
namespace f4m_142325d30 {
void FUN_142325d30(float* out, const float* translation, const float* matrix)
{
    __m128 t0 = _mm_load_ps(translation);
    __m128 t1 = _mm_load_ps(translation + 4);
    __m128 m0 = _mm_load_ps(matrix);
    __m128 m1 = _mm_load_ps(matrix + 4);
    __m128 m2 = _mm_load_ps(matrix + 8);
    __m128 m3 = _mm_load_ps(matrix + 12);

    __m128 t0x = _mm_shuffle_ps(t0, t0, 0x00);
    __m128 t0y = _mm_shuffle_ps(t0, t0, 0x55);
    __m128 t0z = _mm_shuffle_ps(t0, t0, 0xaa);
    __m128 t0w = _mm_shuffle_ps(t0, t0, 0xff);

    __m128 row0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(t0x, m0), _mm_mul_ps(t0y, m1)), _mm_mul_ps(t0z, m2));
    row0 = _mm_add_ps(row0, _mm_mul_ps(t0w, m3));
    _mm_store_ps(out, row0);

    __m128 t1x = _mm_shuffle_ps(t1, t1, 0x00);
    __m128 t1y = _mm_shuffle_ps(t1, t1, 0x55);
    __m128 t1z = _mm_shuffle_ps(t1, t1, 0xaa);
    __m128 t1w = _mm_shuffle_ps(t1, t1, 0xff);

    __m128 row1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(t1x, m0), _mm_mul_ps(t1y, m1)), _mm_mul_ps(t1z, m2));
    row1 = _mm_add_ps(row1, _mm_mul_ps(t1w, m3));
    _mm_store_ps(out + 4, row1);

    _mm_store_ps(out + 8, m2);
    _mm_store_ps(out + 12, m3);
}
}   // namespace f4m_142325d30

// @f4 0x142325df0
namespace f4m_142325df0 {
struct TransformMatrix
{
    __m128 row[4];
};

struct AffineMatrix
{
    __m128 row[3];
};

inline __m128 TransformRow(__m128 row, const TransformMatrix& right)
{
    const __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(0, 0, 0, 0)), right.row[0]);
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(1, 1, 1, 1)), right.row[1]);
    const __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(2, 2, 2, 2)), right.row[2]);
    const __m128 w = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(3, 3, 3, 3)), right.row[3]);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
}

void FUN_142325df0(TransformMatrix* destination, const AffineMatrix& leftMatrix, const TransformMatrix& rightMatrix)
{
    const AffineMatrix left = leftMatrix;
    const TransformMatrix right = rightMatrix;
    _mm_store_ps(reinterpret_cast<float*>(&destination->row[0]), TransformRow(left.row[0], right));
    _mm_store_ps(reinterpret_cast<float*>(&destination->row[1]), TransformRow(left.row[1], right));
    destination->row[2] = TransformRow(left.row[2], right);
    _mm_store_ps(reinterpret_cast<float*>(&destination->row[3]), right.row[3]);
}
}   // namespace f4m_142325df0
