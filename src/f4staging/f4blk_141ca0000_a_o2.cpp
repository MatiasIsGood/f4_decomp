// src/f4staging/f4blk_141ca0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141caa490
namespace f4m_141caa490 {
// src: PC_PDB_2019 0x141caa490
// Out-of-line copy of the DirectXMath (Windows 8 SDK) portable permute path.

namespace DirectX {

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

XMVECTOR XMVectorPermute(FXMVECTOR V1, FXMVECTOR V2, uint32_t PermuteX, uint32_t PermuteY, uint32_t PermuteZ, uint32_t PermuteW)
{
    const uint32_t* aPtr[2];
    aPtr[0] = (const uint32_t*)(&V1);
    aPtr[1] = (const uint32_t*)(&V2);

    XMVECTOR Result;
    uint32_t* pWork = (uint32_t*)(&Result);

    const uint32_t i0 = PermuteX & 3;
    const uint32_t vi0 = PermuteX >> 2;
    pWork[0] = aPtr[vi0][i0];

    const uint32_t i1 = PermuteY & 3;
    const uint32_t vi1 = PermuteY >> 2;
    pWork[1] = aPtr[vi1][i1];

    const uint32_t i2 = PermuteZ & 3;
    const uint32_t vi2 = PermuteZ >> 2;
    pWork[2] = aPtr[vi2][i2];

    const uint32_t i3 = PermuteW & 3;
    const uint32_t vi3 = PermuteW >> 2;
    pWork[3] = aPtr[vi3][i3];

    return Result;
}

} // namespace DirectX
}   // namespace f4m_141caa490

// @f4 0x141caa600
namespace f4m_141caa600 {
uint64_t FUN_141b949a0();
class DispatchInterface141caa600_27 {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141caa600_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141caa600(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b949a0();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult391 = reinterpret_cast<DispatchInterface141caa600_27*>(value291)->Invoke(arg3);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (!(value451 == callResult391)) {
        if (!(callResult391 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult391)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x18) = callResult391;
        if (!(value451 == 0)) {
            const uint32_t atomicValue721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
            if (!(atomicValue721 != 0)) {
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value451);
                const uint64_t callResult811 = reinterpret_cast<DispatchInterface141caa600_51*>(value451)->Invoke();
                return callResult811;
            } else {
                return callResult391;
            }
        } else {
            return callResult391;
        }
    } else {
        return callResult391;
    }
}
}   // namespace f4m_141caa600

// @f4 0x141caa670
namespace f4m_141caa670 {
void FUN_141b94a40(void*, void*);
void FUN_141bb9fe0(void*);

void FUN_141caa670(void* apArg1, void* apArg2)
{
    FUN_141b94a40(apArg1, apArg2);
    FUN_141bb9fe0(apArg2);
}
}   // namespace f4m_141caa670

// @f4 0x141caa6a0
namespace f4m_141caa6a0 {
// src: RTTI (NiRefObject); layout src: modding community.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        if (object != other)
        {
            T* previous = object;
            if (other)
                other->IncRefCount();
            object = other;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* object;
};

class NiStream;
class BSMultiBoundShape;

// src: RTTI
class BSMultiBound : public NiRefObject
{
public:
    void LinkObject(NiStream& stream);

    uint32_t                     unk10;
    NiPointer<BSMultiBoundShape> shape; // 0x18
};

// src: RTTI
class BSMultiBoundShape : public NiRefObject
{
};

void               FUN_141b94a50(BSMultiBound* object, NiStream& stream); // the base class LinkObject
BSMultiBoundShape* FUN_141bba1a0(NiStream& stream);                       // next linked object from the stream

// Resolves the shape reference after loading.
// src: RTTI (BSMultiBound, virtual slot 28) + modding community (slot 28 of NiObject is LinkObject)
void BSMultiBound::LinkObject(NiStream& stream)
{
    FUN_141b94a50(this, stream);
    shape = FUN_141bba1a0(stream);
}
}   // namespace f4m_141caa6a0

// @f4 0x141caa700
namespace f4m_141caa700 {
extern "C" bool FUN_141b94a60(void* self, void* arg);

extern "C" bool FUN_141caa700(void* self, void* arg)
{
    if (!FUN_141b94a60(self, arg)) {
        return false;
    }
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*VFunc)(void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[0xE8 / 8]);
    func(obj, arg);
    return true;
}
}   // namespace f4m_141caa700

// @f4 0x141caa750
namespace f4m_141caa750 {
class Arg1;
struct Object;

class Arg1
{

public:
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
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_141b94a80();

void FUN_141caa750(Object* apThis, Arg1* apArg1)
{
	FUN_141b94a80();
	apArg1->V11(apThis->u18);
}
}   // namespace f4m_141caa750

// @f4 0x141caa790
namespace f4m_141caa790 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

void FUN_141b94a90();

unsigned char FUN_141caa790(Object* apThis, Arg1* apArg1)
{
	FUN_141b94a90();
	if (apThis->u18 == apArg1->u18)
	{
	unsigned int v0 = apArg1->u10;
	if (apThis->u10 == v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141caa790

// @f4 0x141caa870
namespace f4m_141caa870 {
extern void* DAT_142e2e758[]; // ??_7BSMultiBound@@6B@

void FUN_141b94ee0(void* object); // base constructor

// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted_141caa870
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: Bethesda's NiPointer
struct Pointer_141caa870
{
    void Reset()
    {
        RefCounted_141caa870* old = ptr;
        if (old)
        {
            ptr = NULL;
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }

    RefCounted_141caa870* volatile ptr;
};

// src: RTTI
struct BSMultiBound_141caa870
{
    BSMultiBound_141caa870* FUN_141caa870(); // constructor

    void**            vtable; // 0x00
    uint8_t           unk08[8];
    uint32_t          unk10;  // 0x10
    uint8_t           unk14[4];
    Pointer_141caa870 data;   // 0x18
};

BSMultiBound_141caa870* BSMultiBound_141caa870::FUN_141caa870()
{
    FUN_141b94ee0(this);
    vtable = DAT_142e2e758;
    data.ptr = NULL;
    unk10 = 0;
    data.Reset();
    return this;
}
}   // namespace f4m_141caa870

// @f4 0x141caa8c0
namespace f4m_141caa8c0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141caa8c0_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141caa8c0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142e2e758[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_141caa8c0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e2e758);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface141caa8c0_31*>(value231)->Invoke();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface141caa8c0_46*>(value521)->Invoke();
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_141caa8c0

// @f4 0x141caa930
namespace f4m_141caa930 {
class Target_141caa930 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual bool Slot47();
};

struct Object_141caa930 {
    char unk00[0x18];
    Target_141caa930* target;  // 18
};

// src: reasoned; slot 47 of the target, or false without one. Name unknown.
bool FUN_141caa930(const Object_141caa930* object)
{
    Target_141caa930* target = object->target;
    if (target) {
        return target->Slot47();
    }
    return false;
}
}   // namespace f4m_141caa930

// @f4 0x141caa950
namespace f4m_141caa950 {
void FUN_141caa7e0();

void FUN_141caa950(void)
{
    FUN_141caa7e0();
    return;
}
}   // namespace f4m_141caa950

// @f4 0x141caa960
namespace f4m_141caa960 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_141caa960(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141caa960

// @f4 0x141caa970
namespace f4m_141caa970 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141caa970(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141caa970

// @f4 0x141caa990
namespace f4m_141caa990 {
class NiObject {
public:
    bool FUN_141caa990(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141caa990(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_141caa990

// @f4 0x141caa9a0
namespace f4m_141caa9a0 {
struct MemoryManager;
struct Object;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141caa8c0(Object* object);

Object* FUN_141caa9a0(Object* object, uint32_t flags)
{
    FUN_141caa8c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141caa9a0

// @f4 0x141caaa00
namespace f4m_141caaa00 {
struct NiRTTI;
extern const NiRTTI DAT_145fff0a8;

class BSMultiBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBound::GetRTTI() const
{
    return &DAT_145fff0a8;
}
}   // namespace f4m_141caaa00

// @f4 0x141caaa10
namespace f4m_141caaa10 {
struct Object_141caaa10
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t FUN_141caaa10(const Object_141caaa10* object)
{
    return object->value;
}
}   // namespace f4m_141caaa10

// @f4 0x141caaa20
namespace f4m_141caaa20 {
class BSMultiBoundRoom;

int FUN_141caaa20(const BSMultiBoundRoom*)
{
    return 0;
}
}   // namespace f4m_141caaa20

// @f4 0x141caaa30
namespace f4m_141caaa30 {
class BSMultiBoundRoom;

void FUN_141caaa30(BSMultiBoundRoom*)
{
}
}   // namespace f4m_141caaa30

// @f4 0x141caaa40
namespace f4m_141caaa40 {
class BSMultiBoundRoom;

void FUN_141caaa40(BSMultiBoundRoom*)
{
}
}   // namespace f4m_141caaa40

// @f4 0x141caaa50
namespace f4m_141caaa50 {
class BSMultiBoundRoom;

bool FUN_141caaa50(const BSMultiBoundRoom*)
{
    return true;
}
}   // namespace f4m_141caaa50

// @f4 0x141caaa60
namespace f4m_141caaa60 {
class BSMultiBoundRoom;

void FUN_141caaa60(BSMultiBoundRoom*)
{
}
}   // namespace f4m_141caaa60

// @f4 0x141caaa70
namespace f4m_141caaa70 {
void FUN_141b94a90();

void FUN_141caaa70(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141caaa70

// @f4 0x141caaa80
namespace f4m_141caaa80 {
struct MultiBound;
struct ArrayHeap;
struct ArrayCount;
void FUN_141cd8790(MultiBound* bound) throw();
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// src: RTTI BSMultiBoundRoom
extern void* DAT_142e2e8b8[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A pointer pair with a count.  src: reasoned name
struct Span {
    void* data;
    void* end;
    uint32_t count;
    Span() { count = 0; data = 0; end = 0; }
};

// src: reasoned name
struct MultiBound {
    void** vtable;
    char unknown008[0x100];
    uint64_t flags;
    char unknown110[0x40];
    MultiBound() { FUN_141cd8790(this); }
};

// src: RTTI BSMultiBoundRoom
struct RoomHead : MultiBound {
    RoomHead() { vtable = DAT_142e2e8b8; }
};

// src: RTTI BSMultiBoundRoom
struct MultiBoundRoom : RoomHead {
    Span joints;
    Span portals;
    Span shapes;
    Array rooms;

    MultiBoundRoom();
};

MultiBoundRoom::MultiBoundRoom()
{
    flags |= 0x800;
}
}   // namespace f4m_141caaa80

// @f4 0x141caab20
namespace f4m_141caab20 {
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();

template<class T, class A = BSTArrayHeapAllocator> struct BSTArray : A, BSTArrayBase {
    void clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~BSTArray() throw() {
        clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class BSPointerAllocator {
public:
    void Deallocate(void* p) throw();
    unsigned int m_uiCount;
};

template<class T> class NiTPointerAllocator {};

template<class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class Allocator, class T> class NiTPointerListBase {
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
    ~NiTPointerListBase() throw() { RemoveAll(); }
    void RemoveAll() throw() {
        NiTListItem<T>* pkCurr = m_pkHead;
        while (pkCurr) {
            NiTListItem<T>* pkDel = pkCurr;
            pkCurr = pkCurr->m_pkNext;
            pkDel->m_element = 0;
            m_kAllocator.Deallocate(pkDel);
        }
        m_kAllocator.m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
};

template<class T> class NiPointer { public: T* m_pObject; };

class BSMultiBound;
class BSPortal;
class BSOcclusionShape;
class BSLight;

template<> void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound> >::RemoveAll() throw();

template<class T> class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {};

class BSMultiBoundNode {
public:
    virtual ~BSMultiBoundNode() throw();
    char pad08[0x148];
};

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
    virtual ~BSMultiBoundRoom() throw();

    NiTPointerList<BSPortal*> kPortalList;
    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<NiPointer<BSMultiBound> > kJoinedMultiBoundList;
    BSTArray<BSLight*> kLights;
};

// src: PC_PDB_2019 0x141caab20
BSMultiBoundRoom::~BSMultiBoundRoom()
{
    kPortalList.RemoveAll();
    lOccluderList.RemoveAll();
    kJoinedMultiBoundList.RemoveAll();
    kLights.clear();
}
}   // namespace f4m_141caab20

// @f4 0x141caacd0
namespace f4m_141caacd0 {
struct Object;
struct Arg1;
struct Type2_128;

struct Object
{
	char pad00[0x128];
	Type2_128* p128;
	char pad130[0x2];
	unsigned short u132;
	unsigned short u134;
	char pad136[0x12];
	unsigned int u148;
	char pad14c[0x14];
	unsigned int u160;
};

struct Arg1
{
	char pad00[0x150];
	unsigned __int64 u150;
	unsigned int u158;
	char pad15c[0x2c];
	unsigned __int64 u188;
};

struct Type2_128
{
	unsigned __int64 a0[1];
};

unsigned __int64 FUN_141cbc2b0(unsigned __int64, Object*);
void FUN_141cf28f0(unsigned __int64);
void FUN_141ba4740(unsigned __int64, Arg1*);

void FUN_141caacd0(Object* apThis, Arg1* apArg1)
{
	if (apThis->u134 || apThis->u160)
	{
	unsigned __int64 v0 = apArg1->u150;
	unsigned __int64 v1 = apArg1->u188;
	unsigned __int64 v2;
	v2 = 0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_141cbc2b0(v0, apThis);
	v2 = r0;
	}
	unsigned int v3 = apArg1->u158;
	if (v2 || !((v3 - 1) & 0xfffffffd))
	{
	unsigned int v4 = apThis->u148;
	if (((v4 - 1) & 0xfffffffd))
	{
	if (v2)
	{
	FUN_141cf28f0(v2);
	}
	apArg1->u188 = v2;
	}
	if (v3 != 3)
	{
	apArg1->u158 = v4;
	}
	if (0 < apThis->u132)
	{
	unsigned int v5;
	v5 = 0;
	do
	{
	unsigned __int64 v6 = apThis->p128->a0[(unsigned __int64)v5];
	if (v6)
	{
	FUN_141ba4740(v6, apArg1);
	}
	v5 = v5 + 1;
	} while ((v5) < apThis->u132);
	}
	apArg1->u158 = v3;
	if (((v3 - 1) & 0xfffffffd))
	{
	apArg1->u188 = v1;
	}
	}
	}
}
}   // namespace f4m_141caacd0

// @f4 0x141caae00
namespace f4m_141caae00 {
class BSMultiBoundRoom;

BSMultiBoundRoom* FUN_141caae00(BSMultiBoundRoom* self)
{
    return self;
}
}   // namespace f4m_141caae00

// @f4 0x141caae10
namespace f4m_141caae10 {
uint64_t FUN_141bb7450(uint64_t);

void FUN_141caae10(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult331 = FUN_141bb7450((arg1 + 0x178));
        *reinterpret_cast<uint64_t*>(callResult331 + 0x10) = arg2;
        *reinterpret_cast<uint64_t*>(callResult331) = 0;
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
        *reinterpret_cast<uint64_t*>(callResult331 + 0x8) = value491;
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
        if (!(value601 == 0)) {
            *reinterpret_cast<uint64_t*>(value601) = callResult331;
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x168) = callResult331;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x178) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x178) + 1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult331;
    }
}
}   // namespace f4m_141caae10

// @f4 0x141caae90
namespace f4m_141caae90 {
struct KeyedListNode168 {
    KeyedListNode168* next;  // +0x00
    uint64_t unk08;          // +0x08
    uint64_t key;            // +0x10
};

struct KeyedList168 {
    KeyedListNode168* head;  // +0x00
};

void FUN_141cab840(KeyedList168* list, KeyedListNode168** node);

class KeyedListOwner168 {
public:
    void FUN_141caae90(uint64_t key);

    uint8_t unk000[0x168];
    KeyedList168 list;  // +0x168
};

static inline KeyedListNode168* FindNode(KeyedList168* list, uint64_t key) {
    KeyedListNode168* node = list->head;
    while (node) {
        const uint64_t* nodeKey = &node->key;
        KeyedListNode168* current = node;
        node = node->next;
        if (key == *nodeKey) {
            return current;
        }
    }
    return nullptr;
}

void KeyedListOwner168::FUN_141caae90(uint64_t key) {
    if (key) {
        KeyedList168* l = &list;
        KeyedListNode168* node = FindNode(l, key);
        if (node) {
            FUN_141cab840(l, &node);
        }
    }
}
}   // namespace f4m_141caae90

// @f4 0x141caaef0
namespace f4m_141caaef0 {
class NiPoint3;
class BSMultiBound {
public:
    bool GetPointWithin(const NiPoint3& point) const;
};

template <class T>
class NiPointer {
public:
    T* object;
    T* operator->() const { return object; }
};

class BSMultiBoundRoom {
public:
    virtual bool QPointWithin(const NiPoint3& point);
};

// src: PC_PDB_2019 0x141caaef0
bool BSMultiBoundRoom::QPointWithin(const NiPoint3& point)
{
    struct JoinedBound {
        JoinedBound* next;
        JoinedBound* previous;
        NiPointer<BSMultiBound> bound;
    };
    struct JoinedBounds {
        JoinedBound* head;
        JoinedBound* tail;
        unsigned int count;
    };

    const char* room = reinterpret_cast<const char*>(this);
    BSMultiBound* primary = *reinterpret_cast<BSMultiBound* const*>(room + 0x140);
    bool inside = primary->GetPointWithin(point);
    const JoinedBounds& joined = *reinterpret_cast<const JoinedBounds*>(room + 0x180);
    if (!inside && joined.count) {
        JoinedBound* node = joined.head;
        while (!inside && node) {
            const NiPointer<BSMultiBound>& bound = node->bound;
            node = node->next;
            inside = bound->GetPointWithin(point);
        }
    }
    return inside;
}
}   // namespace f4m_141caaef0

// @f4 0x141caaf50
namespace f4m_141caaf50 {
// src: reasoned. A multi-bound's shape; vtable slots 42 and 43 test it against the argument (1 means fully inside).
class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual uint32_t TestSlot42(void* argument);
    virtual uint32_t TestSlot43(void* argument);
};

// src: RTTI (.?AVBSMultiBound@@); its shape at +0x18
struct BSMultiBound {
    void* vtable;
    void* unk08;
    void* unk10;
    BSMultiBoundShape* shape;  // 18
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct MultiBoundListNode {
    MultiBoundListNode* next;      // 00
    MultiBoundListNode* previous;  // 08
    BSMultiBound* element;         // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline BSMultiBound* const& GetNextBound(MultiBoundListNode*& position)
{
    BSMultiBound* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVBSMultiBoundRoom@@); fields from these functions
class BSMultiBoundRoom {
public:
    virtual ~BSMultiBoundRoom();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    BSMultiBound* multiBound;        // 140
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    MultiBoundListNode* portals;     // 180
    void* unk188;
    uint32_t portalCount;            // 190
};

// src: RTTI (slot 70 of BSMultiBoundRoom's vtable) and a reasoned name. Tests the room's own bound, then each portal's
// bound, keeping the last non-zero answer and stopping once it is 1.
uint32_t TestRoomSlot43(BSMultiBoundRoom* room, void* argument)
{
    uint32_t result = room->multiBound->shape->TestSlot43(argument);
    if (result != 1 && room->portalCount != 0) {
        MultiBoundListNode* node = room->portals;
        do {
            if (!node) {
                break;
            }
            BSMultiBound* portal = GetNextBound(node);
            uint32_t portalResult = portal->shape->TestSlot43(argument);
            if (portalResult != 0) {
                result = portalResult;
            }
        } while (result != 1);
    }
    return result;
}
}   // namespace f4m_141caaf50

// @f4 0x141caafe0
namespace f4m_141caafe0 {
// src: reasoned. A multi-bound's shape; vtable slots 42 and 43 test it against the argument (1 means fully inside).
class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual uint32_t TestSlot42(void* argument);
    virtual uint32_t TestSlot43(void* argument);
};

// src: RTTI (.?AVBSMultiBound@@); its shape at +0x18
struct BSMultiBound {
    void* vtable;
    void* unk08;
    void* unk10;
    BSMultiBoundShape* shape;  // 18
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct MultiBoundListNode {
    MultiBoundListNode* next;      // 00
    MultiBoundListNode* previous;  // 08
    BSMultiBound* element;         // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline BSMultiBound* const& GetNextBound(MultiBoundListNode*& position)
{
    BSMultiBound* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVBSMultiBoundRoom@@); fields from these functions
class BSMultiBoundRoom {
public:
    virtual ~BSMultiBoundRoom();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    BSMultiBound* multiBound;        // 140
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    MultiBoundListNode* portals;     // 180
    void* unk188;
    uint32_t portalCount;            // 190
};

// src: RTTI (slot 69 of BSMultiBoundRoom's vtable) and a reasoned name. Tests the room's own bound, then each portal's
// bound, keeping the last non-zero answer and stopping once it is 1.
uint32_t TestRoomSlot42(BSMultiBoundRoom* room, void* argument)
{
    uint32_t result = room->multiBound->shape->TestSlot42(argument);
    if (result != 1 && room->portalCount != 0) {
        MultiBoundListNode* node = room->portals;
        do {
            if (!node) {
                break;
            }
            BSMultiBound* portal = GetNextBound(node);
            uint32_t portalResult = portal->shape->TestSlot42(argument);
            if (portalResult != 0) {
                result = portalResult;
            }
        } while (result != 1);
    }
    return result;
}
}   // namespace f4m_141caafe0
