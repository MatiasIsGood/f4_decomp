// src/f4staging/f4blk_140890000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140898020
namespace f4m_140898020 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* FUN_140898020()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(DAT_146a8c8f0);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140898020

// @f4 0x140898070
namespace f4m_140898070 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* FUN_140898070()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(DAT_146a8c8f0);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140898070

// @f4 0x1408980c0
namespace f4m_1408980c0 {
// src: reasoned name. A 16-byte item.
struct Item16 {
    char bytes[0x10];
};

// src: reasoned name. An array of 16-byte items (block at +0, count at +0x10).
struct Item16Array {
    Item16* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item16* FUN_1408980c0(Item16Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace f4m_1408980c0

// @f4 0x1408980d0
namespace f4m_1408980d0 {
// FUN_1408980d0: returns the 32-bit handle at +0x58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1408980d0 {
    Handle_1408980d0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1408980d0 {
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
    uint32_t handle;  // 58

    Handle_1408980d0 FUN_1408980d0();
};

Handle_1408980d0 Object_1408980d0::FUN_1408980d0()
{
    return Handle_1408980d0(handle);
}
}   // namespace f4m_1408980d0

// @f4 0x1408980e0
namespace f4m_1408980e0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_140898ec0();

int FUN_1408980e0()
{
    Object* obj = FUN_140898ec0();
    return obj->field;
}
}   // namespace f4m_1408980e0

// @f4 0x140898100
namespace f4m_140898100 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* FUN_140898ec0(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t FUN_140898100(SizedSource* source)
{
    return (FUN_140898ec0(source)->size + 3) & ~3u;
}
}   // namespace f4m_140898100

// @f4 0x140898120
namespace f4m_140898120 {
class Actor;
class TESObjectREFR;

extern unsigned int DAT_1438cce04;

template <unsigned int IDBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    operator bool() const { return uiHandle != 0; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy()
    {
        pCached = 0;
        hHandle.uiHandle = 0;
    }

    CombatHandlePtrProxy(BSPointerHandle<T> aHandle)
        : hHandle(aHandle)
    {
        pCached = 0;
    }

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? *reinterpret_cast<const BSPointerHandle<T>*>(&DAT_1438cce04) : arHandle)
    {
    }

    T* pCached;
    BSPointerHandle<T> hHandle;
};

class CombatTargetPtrProxy
    : public CombatHandlePtrProxy<Actor>
    , public CombatHandlePtrProxy<TESObjectREFR>
{
public:
    CombatTargetPtrProxy()
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }

    CombatTargetPtrProxy(BSPointerHandle<TESObjectREFR> aHandle)
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>(aHandle)
    {
    }

    CombatTargetPtrProxy(Actor* apActor, const BSPointerHandle<Actor>& arHandle)
        : CombatHandlePtrProxy<Actor>(apActor, arHandle)
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }
};

class CombatController
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    void* pReserved28;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    void* pReserved60;
    unsigned int uiReserved68;
    BSPointerHandle<Actor> hTarget;
    void* pReserved70;
    void* pReserved78;
    void* pReserved80;
    void* pReserved88;
    void* pReserved90;
    void* pReserved98;
    void* pReservedA0;
    void* pReservedA8;
    void* pReservedB0;
    void* pReservedB8;
    void* pReservedC0;
    void* pReservedC8;
    void* pReservedD0;
    void* pReservedD8;
    void* pReservedE0;
    void* pReservedE8;
    void* pReservedF0;
    void* pReservedF8;
    void* pReserved100;
    void* pReserved108;
    void* pReserved110;
    void* pReserved118;
    void* pReserved120;
    void* pReserved128;
    void* pReserved130;
    void* pReserved138;
    void* pReserved140;
    void* pReserved148;
    void* pReserved150;
    void* pReserved158;
    void* pReserved160;
    void* pReserved168;
    void* pReserved170;
    void* pReserved178;
    Actor* pCachedTarget;

    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatTargetPtrProxy GetTarget() const
    {
        return CombatTargetPtrProxy(pCachedTarget, GetTargetHandle());
    }
};

class CombatAimControllerBase
{
public:
    void* pVtbl;
    unsigned __int64 uiRefCount;
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatController* pCombatController;
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    unsigned __int64 UpdateTimer;

    CombatTargetPtrProxy GetTarget() const;
};

// src: PC_PDB_2019 0x140898120
CombatTargetPtrProxy CombatAimController::GetTarget() const
{
    return hTarget
        ? CombatTargetPtrProxy(hTarget)
        : (pCombatController ? pCombatController->GetTarget() : CombatTargetPtrProxy());
}
}   // namespace f4m_140898120

// @f4 0x1408981e0
namespace f4m_1408981e0 {
extern int DAT_145a5cbb0;
extern unsigned char DAT_145a5cba8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54c0();

void* FUN_1408981e0()
{
    if ((DAT_145a5cbb0 & 1) == 0)
    {
        DAT_145a5cbb0 = DAT_145a5cbb0 | 1;
        FUN_141b41d40(DAT_145a5cba8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc54c0);
    }
    return DAT_145a5cba8;
}
}   // namespace f4m_1408981e0

// @f4 0x140898240
namespace f4m_140898240 {
extern int DAT_145a5cbc0;
extern unsigned char DAT_145a5cbb8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54d0();

void* FUN_140898240()
{
    if ((DAT_145a5cbc0 & 1) == 0)
    {
        DAT_145a5cbc0 = DAT_145a5cbc0 | 1;
        FUN_141b41d40(DAT_145a5cbb8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc54d0);
    }
    return DAT_145a5cbb8;
}
}   // namespace f4m_140898240

// @f4 0x1408982a0
namespace f4m_1408982a0 {
extern int DAT_145a5cb10;
extern unsigned char DAT_145a5cb08[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54e0();

void* FUN_1408982a0()
{
    if ((DAT_145a5cb10 & 1) == 0)
    {
        DAT_145a5cb10 = DAT_145a5cb10 | 1;
        FUN_141b41d40(DAT_145a5cb08, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc54e0);
    }
    return DAT_145a5cb08;
}
}   // namespace f4m_1408982a0

// @f4 0x140898300
namespace f4m_140898300 {
extern int DAT_145a5cb20;
extern unsigned char DAT_145a5cb18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54f0();

void* FUN_140898300()
{
    if ((DAT_145a5cb20 & 1) == 0)
    {
        DAT_145a5cb20 = DAT_145a5cb20 | 1;
        FUN_141b41d40(DAT_145a5cb18, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc54f0);
    }
    return DAT_145a5cb18;
}
}   // namespace f4m_140898300

// @f4 0x140898360
namespace f4m_140898360 {
extern int DAT_145a5cb50;
extern unsigned char DAT_145a5cb48[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5500();

void* FUN_140898360()
{
    if ((DAT_145a5cb50 & 1) == 0)
    {
        DAT_145a5cb50 = DAT_145a5cb50 | 1;
        FUN_141b41d40(DAT_145a5cb48, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5500);
    }
    return DAT_145a5cb48;
}
}   // namespace f4m_140898360

// @f4 0x1408983c0
namespace f4m_1408983c0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5cb28;
extern uint32_t DAT_145a5cb30; // initialisation flags of the function-local name object

void FUN_141b41d40(NodeName* name, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc5510();

NodeName* FUN_1408983c0()
{
    if (!(DAT_145a5cb30 & 1))
    {
        DAT_145a5cb30 |= 1;
        FUN_141b41d40(&DAT_145a5cb28, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc5510);
    }
    return &DAT_145a5cb28;
}
}   // namespace f4m_1408983c0

// @f4 0x140898420
namespace f4m_140898420 {
extern int DAT_145a5cb70;
extern unsigned char DAT_145a5cb68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5520();

void* FUN_140898420()
{
    if ((DAT_145a5cb70 & 1) == 0)
    {
        DAT_145a5cb70 = DAT_145a5cb70 | 1;
        FUN_141b41d40(DAT_145a5cb68, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5520);
    }
    return DAT_145a5cb68;
}
}   // namespace f4m_140898420

// @f4 0x140898480
namespace f4m_140898480 {
extern int DAT_145a5cba0;
extern unsigned char DAT_145a5cb98[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5530();

void* FUN_140898480()
{
    if ((DAT_145a5cba0 & 1) == 0)
    {
        DAT_145a5cba0 = DAT_145a5cba0 | 1;
        FUN_141b41d40(DAT_145a5cb98, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5530);
    }
    return DAT_145a5cb98;
}
}   // namespace f4m_140898480

// @f4 0x1408984e0
namespace f4m_1408984e0 {
extern int DAT_145a5cb90;
extern unsigned char DAT_145a5cb88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5540();

void* FUN_1408984e0()
{
    if ((DAT_145a5cb90 & 1) == 0)
    {
        DAT_145a5cb90 = DAT_145a5cb90 | 1;
        FUN_141b41d40(DAT_145a5cb88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5540);
    }
    return DAT_145a5cb88;
}
}   // namespace f4m_1408984e0

// @f4 0x140898540
namespace f4m_140898540 {
extern uint32_t DAT_145a5cb60;
extern void* DAT_145a5cb58;
extern void DAT_142bc5550();
void FUN_141b41d40(void** str, const char* text);
int FUN_142936bcc(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject": returns the lazily constructed cached string.
void** GetCombatBehaviorTreeNodeObjectString()
{
    if (!(DAT_145a5cb60 & 1)) {
        DAT_145a5cb60 |= 1;
        FUN_141b41d40(&DAT_145a5cb58, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc5550);
    }
    return &DAT_145a5cb58;
}
}   // namespace f4m_140898540

// @f4 0x1408985a0
namespace f4m_1408985a0 {
extern int DAT_145a5cb40;
extern unsigned char DAT_145a5cb38[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5560();

void* FUN_1408985a0()
{
    if ((DAT_145a5cb40 & 1) == 0)
    {
        DAT_145a5cb40 = DAT_145a5cb40 | 1;
        FUN_141b41d40(DAT_145a5cb38, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5560);
    }
    return DAT_145a5cb38;
}
}   // namespace f4m_1408985a0

// @f4 0x140898600
namespace f4m_140898600 {
extern int DAT_145a5cb80;
extern unsigned char DAT_145a5cb78[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5570();

void* FUN_140898600()
{
    if ((DAT_145a5cb80 & 1) == 0)
    {
        DAT_145a5cb80 = DAT_145a5cb80 | 1;
        FUN_141b41d40(DAT_145a5cb78, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5570);
    }
    return DAT_145a5cb78;
}
}   // namespace f4m_140898600

// @f4 0x140898660
namespace f4m_140898660 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
struct CombatBehaviorContextGun { public: enum ATTACK_TYPE { kTYPE }; };
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x140898660
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextGun>()->*Value.Expression.Function)();
}
}   // namespace f4m_140898660

// @f4 0x1408986b0
namespace f4m_1408986b0 {
// src: reasoned name. The fields this function touches.
struct Record_1408986b0 {
    char unk0[0x10];
    void* target;  // 10
    char unk18[0xc];
    uint32_t id;  // 24
};

// src: reasoned name. The target compared by id (+0x6c).
struct IdTarget {
    char unk00[0x6c];
    uint32_t id;  // 6C
};

// src: reasoned name. True unless the record names an id that its target does not have.
bool FUN_1408986b0(const Record_1408986b0* record)
{
    uint32_t id = record->id;
    if (id) {
        const IdTarget* target = static_cast<const IdTarget*>(record->target);
        if (!target || target->id != id) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1408986b0

// @f4 0x1408986d0
namespace f4m_1408986d0 {
// FUN_1408986d0: reads a packed bitfield and tests two sub-fields.
struct FUN_1408986d0_obj
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t field0c;
};

bool FUN_1408986d0(FUN_1408986d0_obj *p)
{
    uint32_t v = p->field0c;
    uint32_t a = (v >> 11) & 7u;
    uint32_t b = ((v >> 14) & 0xfu) - 6u;
    return (a - 2u <= 3u) && ((b & ~2u) != 0u);
}
}   // namespace f4m_1408986d0

// @f4 0x140898700
namespace f4m_140898700 {
// Does nothing (an empty override or callback).
void FUN_140898700()
{
}
}   // namespace f4m_140898700

// @f4 0x140898710
namespace f4m_140898710 {
void FUN_140898ce0();

void FUN_140898710(void)
{
    FUN_140898ce0();
    return;
}
}   // namespace f4m_140898710

// @f4 0x140898830
namespace f4m_140898830 {
void FUN_14086c050(void*, int);

void FUN_140898830(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_140898830

// @f4 0x140898860
namespace f4m_140898860 {
void FUN_14086c050(void* object, int value);
void FUN_140d06e20(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_140898860(void* context, Object* object, void* destination)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    FUN_140d06e20(destination, object->base + object->unknown120 + 4, 4, 4);
}
}   // namespace f4m_140898860

// @f4 0x1408988d0
namespace f4m_1408988d0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_140e8f110(void* dst, void* src);

struct Cls_1408988d0 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_1408988d0(Cls_1408988d0* self, Cls_1408988d0* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    FUN_14086c050(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    FUN_140e8f110(q, src);
    FUN_140e8f110(q + 8, src);
    FUN_140e8f110(q + 0x10, src);
}
}   // namespace f4m_1408988d0

// @f4 0x140898970
namespace f4m_140898970 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_140e8f110(void* dst, void* src);

struct Buffer_140898970 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_140898970(void* self, Buffer_140898970* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    FUN_14086c050(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    FUN_140e8f110(dst, src);
}
}   // namespace f4m_140898970

// @f4 0x1408989d0
namespace f4m_1408989d0 {
void FUN_14086c050(void* object, int value);
void FUN_140e8f110(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1408989d0(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    FUN_140e8f110(destination, source);
    FUN_140e8f110(destination + 8, source);
}
}   // namespace f4m_1408989d0

// @f4 0x140898a50
namespace f4m_140898a50 {
// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name. The part at +1 of the pushed entry.
struct EntryPart3 {
    char unk[3];
};

void FUN_140895100(EntryPart3* part) throw();  // builds the part

// src: reasoned name. The 4-byte entry pushed here: its part is built in place.
struct PushedPartEntry {
    PushedPartEntry() { FUN_140895100(&part); }

    char unk00;       // 00
    EntryPart3 part;  // 01
};

void FUN_14086c050(ByteStack* stack, uint32_t size);  // makes room for the given byte size

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a 4-byte entry
// whose part is built in place.
void FUN_140898a50(void* owner, ByteStack* stack)
{
    uint32_t used = stack->used + 4;
    FUN_14086c050(stack, used);
    uint32_t offset = stack->used;
    stack->used = used;
    new (stack->block + offset) PushedPartEntry;
}
}   // namespace f4m_140898a50

// @f4 0x140898b60
namespace f4m_140898b60 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_140e8f110(void* dst, void* src);

struct Cls_1408988d0 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_140898b60(Cls_1408988d0* self, Cls_1408988d0* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    FUN_14086c050(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    FUN_140e8f110(q, src);
    FUN_140e8f110(q + 8, src);
    FUN_140e8f110(q + 0x10, src);
}
}   // namespace f4m_140898b60

// @f4 0x140898c00
namespace f4m_140898c00 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_140e8f110(void* dst, void* src);

struct Buffer_140898970 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_140898c00(void* self, Buffer_140898970* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    FUN_14086c050(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    FUN_140e8f110(dst, src);
}
}   // namespace f4m_140898c00

// @f4 0x140898c60
namespace f4m_140898c60 {
// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

void FUN_14086c050(CombatBehaviorStack* stack, unsigned int newSize);
void FUN_140e8f110(AITimer* timer, void* buffer);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::LoadGame  // src: PDB 1.10.155
void FUN_140898c60(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 16;
    FUN_14086c050(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        AITimer* timers = (AITimer*)v7;
        timers[0].fStartTime = -FLT_MAX;
        timers[0].fTargetTime = -FLT_MAX;
        timers[1].fStartTime = -FLT_MAX;
        timers[1].fTargetTime = -FLT_MAX;
    }
    AITimer* v8 = (AITimer*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    FUN_140e8f110(v8, apLoadGameBuffer);
    FUN_140e8f110(v8 + 1, apLoadGameBuffer);
}
}   // namespace f4m_140898c60

// @f4 0x140898ce0
namespace f4m_140898ce0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_140898ec0(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_140898ce0(void* arg2);
};

void Context140886780::FUN_140898ce0(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_140898ec0(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_140898ce0

// @f4 0x140898ec0
namespace f4m_140898ec0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bc5460();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_140898ec0 {
    SingletonArray_140898ec0() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145a5cadc;
extern uint32_t DAT_145a5cb00;
extern SingletonArray_140898ec0 DAT_145a5cae0;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_140898ec0* GetSingletonArray_140898ec0()
{
    long state = DAT_145a5cadc;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145a5cadc, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145a5cadc;
            } while (state == 1);
        }
    }
    if (!(DAT_145a5cb00 & 1)) {
        DAT_145a5cb00 |= 1;
        DAT_145a5cae0.SingletonArray_140898ec0::SingletonArray_140898ec0();
        FUN_142936bcc(FUN_142bc5460);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145a5cadc = 2;
    }
    return &DAT_145a5cae0;
}
}   // namespace f4m_140898ec0
