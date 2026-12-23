// src/f4staging/f4blk_142330000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142332730
namespace f4m_142332730 {
class Object;

class Object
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
	virtual void V8(Object*, unsigned __int64);
};



void FUN_142332730(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V8(apThis, auiArg1);
}
}   // namespace f4m_142332730

// @f4 0x142332740
namespace f4m_142332740 {
class Object;

class Object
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
	virtual void V8(unsigned __int64, Object*);
};



void FUN_142332740(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V8(auiArg1, apThis);
}
}   // namespace f4m_142332740

// @f4 0x142332750
namespace f4m_142332750 {
class DispatchInterface142332750_1b {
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
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};
uint64_t FUN_142330e00(uint64_t, uint64_t);

extern unsigned char DAT_142eeb0a0[];

uint64_t FUN_142332750(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142332750_1b*>(value1)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40), 0);
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint32_t*>(callResult1 + 0x8) = 1;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142eeb0a0);
        FUN_142330e00(callResult1 + 0x10, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x38) = 0;
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_142332750

// @f4 0x1423327d0
namespace f4m_1423327d0 {
struct Object;
class Type1_8;

struct Object
{
	unsigned __int64 u0;
	Type1_8* p8;
};

class Type1_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

void FUN_14210ec90(unsigned __int64);

void FUN_1423327d0(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	v0->V2();
	}
	unsigned __int64 v1 = apThis->u0;
	if (v1)
	{
	FUN_14210ec90(v1);
	return;
	}
}
}   // namespace f4m_1423327d0

// @f4 0x142332840
namespace f4m_142332840 {
class DispatchInterface142332840_16 {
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
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_142332840(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142332840_16*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_142332840

// @f4 0x142332870
namespace f4m_142332870 {
extern char DAT_143872cb8;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 Scaleform::Render::RenderQueueItem
class RenderQueueItem
{
public:
    void* pImpl;
    void* Data;
};

// src: PC_PDB_2019 Scaleform::Render::RenderQueue
class RenderQueue
{
public:
    // src: PC_PDB_2019 0x14232fb80
    RenderQueueItem* ReserveHead();

    void AdvanceHead()
    {
        HeadReserved = false;
        ++QueueHead;
        if (QueueHead == QueueSize)
            QueueHead = 0;
    }

    unsigned int QueueSize;
    RenderQueueItem* pQueue;
    unsigned int QueueHead;
    unsigned int QueueTail;
    bool HeadReserved;
};

// src: PC_PDB_2019 Scaleform::Render::RenderQueueProcessor
class RenderQueueProcessor
{
public:
    enum QueueProcessMode
    {
        Mode0,
        Mode1
    };

    // src: PC_PDB_2019 0x14232fa60
    void ProcessQueue(QueueProcessMode mode);
};

// src: PC_PDB_2019 Scaleform::Render::HAL
class HAL
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual RenderQueueProcessor& v64();
    virtual void Draw(RenderQueueItem const& item);

    char pad08[8];
    unsigned int HALState;
    char pad14[0x6C];
    RenderQueue Queue;
};

// src: PC_PDB_2019 0x142332870
void HAL::Draw(RenderQueueItem const& item)
{
    if (item.pImpl == &DAT_143872cb8 || (HALState & 8))
    {
        RenderQueueProcessor& processor = v64();
        RenderQueueItem* queueItem = Queue.ReserveHead();
        if (!queueItem)
        {
            processor.ProcessQueue(RenderQueueProcessor::Mode1);
            queueItem = Queue.ReserveHead();
        }
        *queueItem = item;
        Queue.AdvanceHead();
        processor.ProcessQueue(RenderQueueProcessor::Mode0);
    }
}

}
}
}   // namespace f4m_142332870

// @f4 0x142332910
namespace f4m_142332910 {
// src: PC_PDB_2019 0x142332910
// Scaleform::Render::HAL::DrawBundleEntries: draws a run of bundle entries; when the HAL needs a prepass and the
// current pass is "all", the run is drawn once for the prepass and once for the final pass.

namespace Scaleform
{
namespace Render
{

enum DisplayPass
{
    Display_Prepass = 1,
    Display_Final = 2,
    Display_All = Display_Prepass | Display_Final
};

class Renderer2DImpl;
struct BundleEntry;

class Bundle
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Draw(void* drawKey, BundleEntry* entry, Renderer2DImpl* r2d);
};

struct BundleEntry
{
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned int ChainHeight;
    Bundle* pBundle;
    void* pDrawKey;
};

class BundleIterator
{
public:
    BundleIterator(const BundleIterator& other) : pFirst(other.pFirst), pLast(other.pLast) {}
    operator bool() const { return pFirst != 0; }
    BundleEntry* operator->() const { return pFirst; }
    void operator++()
    {
        if (pFirst == pLast)
            pFirst = pLast = 0;
        else
            pFirst = pFirst->pNextPattern;
    }

    BundleEntry* pFirst;
    BundleEntry* pLast;
};

struct RenderQueueProcessor
{
    void* processorFields[5];
    unsigned int QueueState;         // +0x28
    unsigned int QueueEmitFilter;    // +0x2c
    unsigned int QueuePrepareFilter; // +0x30
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class HAL : public RefCountImplCore
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual bool IsPrepassRequired();
    virtual void SetDisplayPass(DisplayPass pass);
    virtual void Slot31();
    virtual void DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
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
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual RenderQueueProcessor* GetRQProcessor();

    unsigned int HALState;
    DisplayPass CurrentPass;
};

void HAL::DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d)
{
    if (CurrentPass == Display_All && IsPrepassRequired())
    {
        SetDisplayPass(Display_Prepass);
        DrawBundleEntries(ibundles, r2d);
        SetDisplayPass(Display_Final);
        DrawBundleEntries(ibundles, r2d);
        SetDisplayPass(Display_All);
        return;
    }

    switch (CurrentPass)
    {
    case Display_Prepass:
        GetRQProcessor()->QueuePrepareFilter = 1;
        GetRQProcessor()->QueueEmitFilter = 1;
        break;
    case Display_Final:
    case Display_All:
        GetRQProcessor()->QueuePrepareFilter = 0;
        GetRQProcessor()->QueueEmitFilter = 0;
        break;
    }

    while (ibundles)
    {
        ibundles->pBundle->Draw(ibundles->pDrawKey, ibundles.pFirst, r2d);
        ++ibundles;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142332910

// @f4 0x142332ad0
namespace f4m_142332ad0 {
// Scaleform::Render::HAL::DrawableCommandGetFlags  // src: PDB 1.10.155

struct DICommand;  // src: PDB 1.10.155

struct DICommandVTable  // src: PDB 1.10.155
{
    void* firstSlot;
    int (*GetType)(DICommand* command);
};

struct DICommand  // src: PDB 1.10.155
{
    DICommandVTable* vtable;
};

int FUN_142332ad0(void*, DICommand* command)
{
    if (command == nullptr)
        return 0;

    switch (command->vtable->GetType(command))
    {
    case 0:  return 10;
    case 1:  return 10;
    case 2:  return 10;
    case 3:  return 6;
    case 4:  return 6;
    case 5:  return 6;
    case 6:  return 6;
    case 7:  return 6;
    case 8:  return 6;
    case 9:  return 6;
    case 10: return 6;
    case 11: return 0;
    case 12: return 0;
    case 13: return 0;
    case 14: return 0;
    case 15: return 0;
    case 16: return 0;
    case 17: return 6;
    case 18: return 0;
    case 19: return 6;
    case 20: return 0;
    case 21: return 0;
    case 22: return 0;
    case 23: return 0;
    case 24: return 6;
    case 25: return 2;
    default: return 0;
    }
}
}   // namespace f4m_142332ad0

// @f4 0x142332b90
namespace f4m_142332b90 {
// Does nothing (an empty override or callback).
void FUN_142332b90()
{
}
}   // namespace f4m_142332b90

// @f4 0x142332ba0
namespace f4m_142332ba0 {
// Does nothing (an empty override or callback).
void FUN_142332ba0()
{
}
}   // namespace f4m_142332ba0

// @f4 0x142332bb0
namespace f4m_142332bb0 {
// Does nothing (an empty override or callback).
void FUN_142332bb0()
{
}
}   // namespace f4m_142332bb0

// @f4 0x142332bc0
namespace f4m_142332bc0 {
// Does nothing (an empty override or callback).
void FUN_142332bc0()
{
}
}   // namespace f4m_142332bc0

// @f4 0x142332bd0
namespace f4m_142332bd0 {
// Does nothing (an empty override or callback).
void FUN_142332bd0()
{
}
}   // namespace f4m_142332bd0

// @f4 0x142332be0
namespace f4m_142332be0 {
// Does nothing (an empty override or callback).
void FUN_142332be0()
{
}
}   // namespace f4m_142332be0

// @f4 0x142332bf0
namespace f4m_142332bf0 {
// Does nothing (an empty override or callback).
void FUN_142332bf0()
{
}
}   // namespace f4m_142332bf0

// @f4 0x142332c00
namespace f4m_142332c00 {
struct Arg2;
struct Arg1;
class Type2_0;

struct Arg2
{
	Type2_0* p0;
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class Type2_0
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



void FUN_142332c00(void*, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->p0->V11(apArg1->u8);
}
}   // namespace f4m_142332c00

// @f4 0x142332c10
namespace f4m_142332c10 {
struct Arg2;
class Type1_0;

struct Arg2
{
	Type1_0* p0;
};

class Type1_0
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
	virtual void V11();
	virtual void V12();
};



void FUN_142332c10(void*, void*, Arg2* apArg2)
{
	apArg2->p0->V12();
}
}   // namespace f4m_142332c10

// @f4 0x142332c20
namespace f4m_142332c20 {
// Does nothing (an empty override or callback).
void FUN_142332c20()
{
}
}   // namespace f4m_142332c20

// @f4 0x142332c30
namespace f4m_142332c30 {
extern "C" void* DAT_143872cc0;

struct Cls_142332c30 {
    void** vtable;
    uint8_t unk08[8];
    uint32_t flags;
};

extern "C" void FUN_142332c30(Cls_142332c30* self)
{
    if ((self->flags & 0x400) == 0) {
        struct {
            void* a;
            void* b;
        } arg;
        arg.a = &DAT_143872cc0;
        arg.b = nullptr;
        void** vt = self->vtable;
        typedef void (*Fn)(Cls_142332c30*, void*);
        Fn fn = reinterpret_cast<Fn>(vt[0x108 / 8]);
        fn(self, &arg);
        return;
    }
    void** vt = self->vtable;
    typedef void (*Fn0)(Cls_142332c30*);
    Fn0 fn0 = reinterpret_cast<Fn0>(vt[0x40 / 8]);
    fn0(self);
    void** vt2 = self->vtable;
    typedef void (*Fn1)(Cls_142332c30*);
    Fn1 fn1 = reinterpret_cast<Fn1>(vt2[0x60 / 8]);
    fn1(self);
}
}   // namespace f4m_142332c30

// @f4 0x142332f10
namespace f4m_142332f10 {
// Does nothing (an empty override or callback).
void FUN_142332f10()
{
}
}   // namespace f4m_142332f10

// @f4 0x142332f20
namespace f4m_142332f20 {
class Object;

class Object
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual unsigned __int64 V64();
};

void FUN_14232f950(unsigned __int64);

void FUN_142332f20(Object* apThis)
{
	unsigned __int64 r0 = apThis->V64();
	FUN_14232f950(r0);
}
}   // namespace f4m_142332f20

// @f4 0x142332fb0
namespace f4m_142332fb0 {
struct FUN_142332fb0_Struct
{
    uint8_t unk00[0x278];
    uint64_t unk278;
    uint64_t unk280;
};

extern "C" void* FUN_142332fb0(FUN_142332fb0_Struct* self)
{
    if (self->unk280 == 0)
    {
        return nullptr;
    }

    void** ptr = (void**)self->unk278;
    return *ptr;
}
}   // namespace f4m_142332fb0

// @f4 0x142332fd0
namespace f4m_142332fd0 {
struct ResourcePolicy
{
    const void* dispatch;
};

extern ResourcePolicy DAT_146591b38;
extern uint32_t DAT_146591b40;
extern const void* const DAT_142eeb158[];
void DAT_142c01920();
int FUN_142936bcc(void (*cleanup)());

ResourcePolicy* FUN_142332fd0()
{
    const uint32_t initialized = 1;
    if (!(DAT_146591b40 & initialized))
    {
        DAT_146591b40 |= initialized;
        DAT_146591b38.dispatch = DAT_142eeb158;
        FUN_142936bcc(DAT_142c01920);
    }
    return &DAT_146591b38;
}
}   // namespace f4m_142332fd0
