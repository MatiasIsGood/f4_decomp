// src/f4staging/f4blk_142100000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1421011f0
namespace f4m_1421011f0 {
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

void FUN_1421e5d50();

Arg1* FUN_1421011f0(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	apArg1->u14 = 0x3f800000;
	FUN_1421e5d50();
	return apArg1;
}
}   // namespace f4m_1421011f0

// @f4 0x142101230
namespace f4m_142101230 {
extern "C" void FUN_142124670(void* argument);
extern "C" void FUN_142123970(void* argument, void* value);
extern "C" bool FUN_142041230(void* argument);

// The producer object whose twelfth virtual supplies the value.
// src: reasoned name
struct Producer {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void* GetValue();  // vtable slot 12 (+0x60)
};

// The owner: a producer at +0x48 and a guard pointer at +0x50.
// src: reasoned name
struct Submitter {
    char pad0[0x48];
    Producer* producer;  // +0x48
    void* guard;         // +0x50
};

// Submits the producer's value, reporting failure when the guard is missing.
// src: reasoned name
bool Submit(Submitter* self, void* argument)
{
    if (self->guard == NULL) {
        FUN_142124670(argument);
        return false;
    }
    Producer* producer = self->producer;
    void* value = producer->GetValue();
    FUN_142123970(argument, value);
    if (!FUN_142041230(argument)) {
        FUN_142124670(argument);
        return false;
    }
    return true;
}
}   // namespace f4m_142101230

// @f4 0x1421012e0
namespace f4m_1421012e0 {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x30];
    void* unknown030;
};

struct Entry
{
    uint8_t unknown000[0x8];
    int unknown008;
};

void FUN_14210ecb0(Entry*);  // Scaleform::RefCountNTSImpl::Release (src: PDB 1.10.155)
Entry* FUN_1421e7e40(void*, void*);  // Scaleform::GFx::CharacterHandle::ResolveCharacter (src: PDB 1.10.155)

Entry* FUN_1421012e0(Object* object, void* entry)
{
    Entry* entry2;

    if (object->unknown030 != NULL)
    {
        entry2 = FUN_1421e7e40(object->unknown030, entry);
        if (entry2 != NULL)
        {
            entry2->unknown008 = entry2->unknown008 + 1;
            FUN_14210ecb0(entry2);
            return entry2;
        }
    }
    return NULL;
}
}   // namespace f4m_1421012e0

// @f4 0x142101320
namespace f4m_142101320 {
uint64_t FUN_1421e7e40(uint64_t, uint64_t);
void FUN_14210ecb0(uint64_t);

int64_t FUN_142101320(int64_t argument1,uint64_t argument2)

{
  int64_t value1;
  
  value1 = *(int64_t *)
           ((uint64_t)*(uint8_t *)((argument2 & 0xffffffff) + 0x2f54 + argument1) * 0x60 + 0x2980 +
           argument1);
  if (value1 != 0) {
    value1 = FUN_1421e7e40((uint64_t)(value1),(uint64_t)(argument1));
    if (value1 != 0) {
      *(int *)(value1 + 8) = *(int *)(value1 + 8) + 1;
      FUN_14210ecb0((uint64_t)(value1));
      return value1;
    }
  }
  return 0;
}
}   // namespace f4m_142101320

// @f4 0x142101380
namespace f4m_142101380 {
struct Obj {
    char m_pad[0x2220];
    int m_value;
};

int FUN_142101380(Obj* self) { return self->m_value; }
}   // namespace f4m_142101380

// @f4 0x142101390
namespace f4m_142101390 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_142101390(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_142101390

// @f4 0x1421013a0
namespace f4m_1421013a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::GetMouseState
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.h, MouseState::GetLastPosition / GetButtonsState
// src: Scaleform GFx 4.3.28, Src/Render/Render_Twips.h, TwipsToPixels(float)
// src: PC_PDB_2019 0x1421013a0

namespace Scaleform { namespace GFx {

template<class T>
class Point
{
public:
    T x;
    T y;
    inline Point() { }
    inline Point(T x2, T y2) { x = x2; y = y2; }
    inline Point(const Point<T>& pt) { x = pt.x; y = pt.y; }
};
typedef Point<float> PointF;

class MouseState
{
public:
    char pad0[0x30];
    unsigned CurButtonsState;
    char pad1[4];
    PointF LastPosition;
    char pad2[80 - 0x40];

    PointF GetLastPosition() const
    {
        return LastPosition;
    }
    unsigned GetButtonsState() const { return CurButtonsState; }
};

namespace Render {
template <class T> T TwipsToPixels(T x);
template <> inline float TwipsToPixels(float x) { return x * 0.05f; }
}

class MovieImpl
{
public:
    char p0[0xd8];
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
    char p1[0x21d0 - 0xe8];
    MouseState mMouseState[1];
    unsigned MouseCursorCount;

    void GetMouseState(unsigned mouseIndex, float* x, float* y, unsigned* buttons);
};

void MovieImpl::GetMouseState(unsigned mouseIndex, float* x, float* y, unsigned* buttons)
{
    if (mouseIndex < MouseCursorCount)
    {
        PointF p = mMouseState[mouseIndex].GetLastPosition();
        p.x = (Render::TwipsToPixels(p.x) - ViewOffsetX) / ViewScaleX;
        p.y = (Render::TwipsToPixels(p.y) - ViewOffsetY) / ViewScaleY;

        if (x)
            *x = p.x;
        if (y)
            *y = p.y;
        if (buttons)
            *buttons = mMouseState[mouseIndex].GetButtonsState();
    }
}

} } // Scaleform::GFx
}   // namespace f4m_1421013a0

// @f4 0x142101420
namespace f4m_142101420 {
// mov rax, qword ptr [rcx + 0x48]. // src: reasoned name

void* FUN_142101420(void* self, void* a2)
{
    return *(void**)((char*)self + 0x48);
}
}   // namespace f4m_142101420

// @f4 0x142101430
namespace f4m_142101430 {
struct Obj {
    char m_pad[0x3110];
    int m_value;
};

int FUN_142101430(Obj* self) { return self->m_value; }
}   // namespace f4m_142101430

// @f4 0x142101440
namespace f4m_142101440 {
class DispatchInterface142101440_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_142101440(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142101440_11*>(arg1)->Invoke(7);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142101440

// @f4 0x142101460
namespace f4m_142101460 {
class FUN_142101460_Object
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
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();    virtual int32_t GetCount(); // 0x398
};

// Reasoned: the count of the object at 0x50, or 1 without one.
struct FUN_142101460_Owner
{
    int32_t FUN_142101460();

    uint8_t                unk00[0x50];
    FUN_142101460_Object* object; // 0x50
};

int32_t FUN_142101460_Owner::FUN_142101460()
{
    if (!object)
        return 1;
    return object->GetCount();
}
}   // namespace f4m_142101460

// @f4 0x142101480
namespace f4m_142101480 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_142101480

// @f4 0x142101490
namespace f4m_142101490 {
// The first object's vtable; slot 16 is at +0x80.  src: reasoned name
struct ObjectVtbl {
    void* m_pad000[16];
    void* (*GetResult)(void* self, uint32_t uArg);   // +0x80
};

// The object holding the vtable.  src: reasoned name
struct Object {
    ObjectVtbl* m_pVTable;   // +0x00
};

// The result's vtable; slot 6 is at +0x30.  src: reasoned name
struct ResultVtbl {
    void* m_pad000[6];
    void (*Dispatch)(void* self, void* pArg, uint32_t uArg);   // +0x30
};

// The result object.  src: reasoned name
struct Result {
    ResultVtbl* m_pVTable;   // +0x00
};

// The forwarding object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x18];
    Object* m_pField18;   // +0x18
};

// Forwards the result to the dispatch slot.  src: reasoned name
void FUN_142101490(Self* self, void* pArg)
{
    Object* pObject = self->m_pField18;
    Result* pResult = (Result*)pObject->m_pVTable->GetResult(pObject, 0);

    if (pResult)
        pResult->m_pVTable->Dispatch(pResult, pArg, 0);
}
}   // namespace f4m_142101490

// @f4 0x142101580
namespace f4m_142101580 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
    uint8_t pad20[0x20]; // +0x20
    Object2* m40; // +0x40
    uint8_t pad48[0x2870]; // +0x48
    void* __restrict m28b8; // +0x28b8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(uint32_t, int32_t);
};

struct Object3
{
    virtual void vf2();
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10() throw();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf17();
    virtual void vf16();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf27();
    virtual void vf25();
    virtual void vf26() throw();
    virtual void vf28();
    virtual void vf30();
    virtual void vf29();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf35();
    virtual void vf34();
    virtual void vf37() throw();
    virtual void vf38();
    virtual void vf36();
    virtual void vf39() throw();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf44();
    virtual void vf43() throw();
    virtual void vf45();
    virtual void vf46() throw();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf54();
    virtual void vf53();
    virtual void vf55();
    virtual void vf56();
    virtual void vf58();
    virtual void vf57();
    virtual void vf59();
    virtual void* vf60();
};

extern "C" void* FUN_1420f7ee0(void*, void*);

void* FUN_142101580(Object* __restrict apArg1)
{
    if ((&apArg1->m28b8)[0] == 0)
    {
        void* result;
        result = (&apArg1->m40)[0]->vf10(0x38, 0);
        void* holder = result ? FUN_1420f7ee0(result, (&apArg1->m18)[0]->vf60()) : result;
        (&apArg1->m28b8)[0] = holder;
    }
    return (((&apArg1->m28b8)[0]));
}
}   // namespace f4m_142101580

// @f4 0x142101600
namespace f4m_142101600 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword100To0And104To4And108To8And10CToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[64];
    dest[1] = src[65];
    dest[2] = src[66];
    dest[3] = src[67];
    return dest;
}
}   // namespace f4m_142101600

// @f4 0x142101630
namespace f4m_142101630 {
struct StoredObject;

struct ObjectBinding
{
    void* owner;
    StoredObject* object;

    StoredObject* FUN_142101630() const;
};

StoredObject* ObjectBinding::FUN_142101630() const
{
    return object;
}
}   // namespace f4m_142101630

// @f4 0x142101640
namespace f4m_142101640 {
// Answers the block's secondary link.
void* FUN_142101640(void** block)
{
    return block[1];
}
}   // namespace f4m_142101640

// @f4 0x142101650
namespace f4m_142101650 {
// Answers the block's secondary link.
void* FUN_142101650(void** block)
{
    return block[1];
}
}   // namespace f4m_142101650

// @f4 0x142101660
namespace f4m_142101660 {
// Answers the block's secondary link.
void* FUN_142101660(void** block)
{
    return block[1];
}
}   // namespace f4m_142101660

// @f4 0x142101670
namespace f4m_142101670 {
// Answers the block's secondary link.
void* FUN_142101670(void** block)
{
    return block[1];
}
}   // namespace f4m_142101670

// @f4 0x142101680
namespace f4m_142101680 {
// Answers the block's secondary link.
void* FUN_142101680(void** block)
{
    return block[1];
}
}   // namespace f4m_142101680

// @f4 0x142101690
namespace f4m_142101690 {
// mov rax, qword ptr [rcx + 8]. // src: reasoned name

void* FUN_142101690(void* self, void* a2)
{
    return *(void**)((char*)self + 8);
}
}   // namespace f4m_142101690

// @f4 0x1421016a0
namespace f4m_1421016a0 {
// mov rax, qword ptr [rcx + 8]. // src: reasoned name

void* FUN_1421016a0(void* self, void* a2)
{
    return *(void**)((char*)self + 8);
}
}   // namespace f4m_1421016a0

// @f4 0x1421016b0
namespace f4m_1421016b0 {
// mov rax, qword ptr [rcx + 8]. // src: reasoned name

void* FUN_1421016b0(void* self, void* a2)
{
    return *(void**)((char*)self + 8);
}
}   // namespace f4m_1421016b0

// @f4 0x1421016c0
namespace f4m_1421016c0 {
extern "C" {
struct _RTL_CRITICAL_SECTION;
__declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
}

namespace Scaleform {

class RefCountVImpl {
public:
    void AddRef() throw();
};

struct Resource_1421016c0 : public RefCountVImpl {
    char pad00[0x10];
    int Id; // +0x10
};

struct FallbackInner_1421016c0 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual Resource_1421016c0* Get(int id) throw(); // +0x18
};

struct Fallback_1421016c0 {
    char pad00[0x10];
    FallbackInner_1421016c0 Inner; // +0x10
};

struct Entry_1421016c0 {
    __int64 NextInChain;
    unsigned __int64 HashValue;
    Resource_1421016c0* Value;
};

struct Table_1421016c0 {
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    Entry_1421016c0 Entries[1];
};

struct Set_1421016c0 {
    Table_1421016c0* pTable;

    __forceinline __int64 FindIndex(int id) const {
        if (!pTable) {
            return -1;
        }
        unsigned __int64 h = pTable->SizeMask & static_cast<unsigned __int64>(static_cast<__int64>(id));
        __int64 idx = static_cast<__int64>(h);
        Entry_1421016c0* e = &pTable->Entries[h];
        if (e->NextInChain == -2 || e->HashValue != h) {
            return -1;
        }
        for (;;) {
            if (e->HashValue == h && e->Value->Id == id) {
                return idx;
            }
            idx = e->NextInChain;
            if (idx == -1) {
                return -1;
            }
            e = &pTable->Entries[idx];
        }
    }
};

struct Locker_1421016c0 {
    _RTL_CRITICAL_SECTION* pCS;
    Locker_1421016c0(void* p) : pCS(reinterpret_cast<_RTL_CRITICAL_SECTION*>(p)) {
        EnterCriticalSection(pCS);
    }
    ~Locker_1421016c0() {
        LeaveCriticalSection(pCS);
    }
};

struct Manager_1421016c0 {
    char pad00[0x10];
    Fallback_1421016c0* pFallback; // +0x10
    Set_1421016c0 Set;             // +0x18
    char CS[0x28];                 // +0x20

    Resource_1421016c0* GetResource_1421016c0(int id);
};

Resource_1421016c0* Manager_1421016c0::GetResource_1421016c0(int id) {
    {
        Locker_1421016c0 lock(CS);
        __int64 idx = Set.FindIndex(id);
        Resource_1421016c0** pp = (idx >= 0) ? &Set.pTable->Entries[idx].Value : 0;
        if (pp) {
            (*pp)->AddRef();
            return *pp;
        }
    }
    if (pFallback) {
        return pFallback->Inner.Get(id);
    }
    return 0;
}

}
}   // namespace f4m_1421016c0

// @f4 0x1421017a0
namespace f4m_1421017a0 {
// Stand-in for the class this getter belongs to; only the accessed field is known.
class Unk1421017a0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void* FUN_1421017a0();
};

static_assert(offsetof(Unk1421017a0, unk28) == 0x28, "field offset");

// Returns the value stored at offset 0x28.
void* Unk1421017a0::FUN_1421017a0()
{
    return unk28;
}
}   // namespace f4m_1421017a0

// @f4 0x1421017b0
namespace f4m_1421017b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x10.  src: reasoned name
struct Part {
    char unknown000[0x10];
    Member member;
};

// An object with an optional part at +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x70];
    Part* part;

    Member* FUN_1421017b0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_1421017b0() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1421017b0

// @f4 0x1421017c0
namespace f4m_1421017c0 {
struct Object_1421017c0
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t FUN_1421017c0(const Object_1421017c0* object)
{
    return object->value;
}
}   // namespace f4m_1421017c0

// @f4 0x142101920
namespace f4m_142101920 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x28
};

// An object with an optional part at +0x30.  src: reasoned name
struct Owner {
    char unknown000[0x30];
    Part* part;

    void FUN_142101920(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_142101920(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_142101920

// @f4 0x142101940
namespace f4m_142101940 {
// Stand-in for the type whose 0x08 field this accessor exposes; its real name and
// the field's type are unknown.
class CStaging1421 {
public:
    void* FUN_142101940();

private:
    uint64_t unk00;
    void* unk08;
};

void* CStaging1421::FUN_142101940() { return &unk08; }
}   // namespace f4m_142101940

// @f4 0x142101950
namespace f4m_142101950 {
struct QueryResource {
    virtual ~QueryResource();
    virtual void Reset();
    virtual uint32_t GetValue() const;
};

struct ResourceProvider {
    virtual ~ResourceProvider();
    virtual void Attach();
    virtual void Detach();
    virtual QueryResource* Acquire(uint32_t kind);
};

struct ResourceOwner {
    const void* dispatch;
    uintptr_t referenceState;
    ResourceProvider provider;

    uint32_t FUN_142101950();
};

void FUN_14210ec90(QueryResource* resource);

struct AcquiredResource {
    QueryResource* object;

    explicit AcquiredResource(QueryResource* resource) : object(resource) {}

    uint32_t GetValue() const { return object->GetValue(); }
    void Release() const { FUN_14210ec90(object); }
};

uint32_t ResourceOwner::FUN_142101950()
{
    AcquiredResource resource(provider.Acquire(7));
    if (resource.object)
    {
        const uint32_t value = resource.GetValue();
        resource.Release();
        return value;
    }
    return 0;
}
}   // namespace f4m_142101950

// @f4 0x1421019a0
namespace f4m_1421019a0 {
class DispatchInterface1421019a0_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_1421019a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1421019a0_11*>(arg1)->Invoke(0x22);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_1421019a0

// @f4 0x1421019c0
namespace f4m_1421019c0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_1421019c0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1421019c0

// @f4 0x1421019d0
namespace f4m_1421019d0 {
// Returns its argument unchanged.
void* FUN_1421019d0(void* object)
{
    return object;
}
}   // namespace f4m_1421019d0

// @f4 0x142101de0
namespace f4m_142101de0 {
struct Obj {
    char m_pad_0x0[0x2228];
    void* m_value;
};

void* FUN_142101de0(Obj* self) { return self->m_value; }
}   // namespace f4m_142101de0

// @f4 0x142101df0
namespace f4m_142101df0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_142101df0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_142101df0

// @f4 0x142101e00
namespace f4m_142101e00 {
class Target_142101e00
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void Call(void* a, void* b, void* c, void* d);
};
class Holder_142101e00
{
public:
    void FUN_142101e00(void* a, void* b, void* c, void* d);
    char pad00[0x18];
    Target_142101e00* target;
};
void Holder_142101e00::FUN_142101e00(void* a, void* b, void* c, void* d)
{
    target->Call(a, b, c, d);
}
}   // namespace f4m_142101e00

// @f4 0x142101e10
namespace f4m_142101e10 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_142101e10(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_142101e10

// @f4 0x142101e20
namespace f4m_142101e20 {
struct Obj {
    char m_pad[0xec];
    int m_value;
};

int FUN_142101e20(Obj* self) { return self->m_value; }
}   // namespace f4m_142101e20

// @f4 0x142101e30
namespace f4m_142101e30 {
struct Object
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Vtable
{
    uint8_t unknown000[0x80];
    void* unknown080;
};

struct Vtable2
{
    void* unknown000;
    uint8_t unknown008[0x40];
    void* unknown048;
};

void FUN_142101e30(Object* object, void* value)
{
    void* inner = object->unknown018;
    Vtable* vt = *(Vtable**)inner;
    void* result = ((void* (*)(void*, int))vt->unknown080)(inner, 0);
    if (result != NULL)
    {
        Vtable2* vt2 = *(Vtable2**)result;
        ((void (*)(void*, void*, int))vt2->unknown048)(result, value, 0);
    }
}
}   // namespace f4m_142101e30

// @f4 0x142101e70
namespace f4m_142101e70 {
struct Object_142101e70
{
    uint32_t FUN_142101e70() const;

    uint8_t  unk00[0xE8];
    uint32_t value; // 0xE8
};

// Returns the value at 0xE8.
uint32_t Object_142101e70::FUN_142101e70() const
{
    return value;
}
}   // namespace f4m_142101e70

// @f4 0x142101e80
namespace f4m_142101e80 {
struct Transform
{
    uint32_t rotation[9];
    uint32_t translation[3];
    uint32_t scale;
};

struct TransformState
{
    uint64_t instanceState[20];
    Transform transform;
};

void FUN_142101e80(const TransformState* source, Transform* output)
{
    for (size_t element = 0; element < 9; ++element)
        output->rotation[element] = source->transform.rotation[element];
    for (size_t axis = 0; axis < 3; ++axis)
        output->translation[axis] = source->transform.translation[axis];
    output->scale = source->transform.scale;
}
}   // namespace f4m_142101e80

// @f4 0x142101f00
namespace f4m_142101f00 {
namespace Scaleform
{
namespace GFx
{

class InteractiveObject
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual bool IsVisible();
};

class MovieImpl
{
public:
    bool GetVisible() const;

private:
    char m_kUnused08[0x50];
    InteractiveObject* pMainMovie;  // +0x50
};

// src: PC_PDB_2019 0x142101f00
bool MovieImpl::GetVisible() const
{
    return pMainMovie != 0 ? (bool)pMainMovie->IsVisible() : 0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142101f00

// @f4 0x142101f30
namespace f4m_142101f30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xf0];
    float mf0; // +0xf0
    float mf4; // +0xf4
    float mf8; // +0xf8
    float mfc; // +0xfc
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};


void* FUN_142101f30(Object* apArg1, Object2* __restrict apArg2)
{
    float value = apArg1->mf8 * 0.05f;
    apArg2->m0 = apArg1->mf0 * 0.05f;
    float value2 = apArg1->mf4;
    apArg2->m4 = value2 * 0.05f;
    apArg2->m8 = value;
    apArg2->mc = apArg1->mfc * 0.05f;
    return apArg2;
}
}   // namespace f4m_142101f30

// @f4 0x142101f80
namespace f4m_142101f80 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" void FUN_1421e69f0(void* self, void* matrix);

struct Cls_142101f80 {
    float m00;
    uint8_t unk04[0x10];
    float m11;
    uint8_t unk18[0x10];
    float m22;
};

extern "C" Cls_142101f80* FUN_142101f80(void* self, Cls_142101f80* matrix)
{
    FUN_142936d38(matrix, 0, 0x30);
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    FUN_1421e69f0(self, matrix);
    return matrix;
}
}   // namespace f4m_142101f80

// @f4 0x142101ff0
namespace f4m_142101ff0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void Unknown87();
    virtual void Unknown88();
    virtual void Unknown89();
    virtual void Unknown90();
    virtual void Unknown91();
    virtual void Unknown92();
    virtual void Unknown93();
    virtual void Unknown94();
    virtual void Unknown95();
    virtual void Unknown96();
    virtual void Unknown97();
    virtual void Unknown98();
    virtual void Unknown99();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x370
};

// An object with an optional part at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Part* part;

    void FUN_142101ff0(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_142101ff0(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_142101ff0
