// src/f4staging/f4blk_140e30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x140e39010
namespace f4m_140e39010 {
// The part's setting at +0x594.  src: reasoned name
struct Part {
    char unknown000[0x594];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e39010();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_140e39010()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e39010

// @f4 0x140e39030
namespace f4m_140e39030 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e39030(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x599] = v; }
}   // namespace f4m_140e39030

// @f4 0x140e39050
namespace f4m_140e39050 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset599(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1433]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e39050

// @f4 0x140e39070
namespace f4m_140e39070 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset595(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1429]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e39070

// @f4 0x140e39090
namespace f4m_140e39090 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e39090(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x595] = v; }
}   // namespace f4m_140e39090

// @f4 0x140e390b0
namespace f4m_140e390b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x596.  src: reasoned name
struct Part {
    char unknown000[0x596];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e390b0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e390b0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e390b0

// @f4 0x140e390d0
namespace f4m_140e390d0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e390d0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x596] = v; }
}   // namespace f4m_140e390d0

// @f4 0x140e390f0
namespace f4m_140e390f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59a.  src: reasoned name
struct Part {
    char unknown000[0x59a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e390f0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e390f0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e390f0

// @f4 0x140e39110
namespace f4m_140e39110 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e39110(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59a] = v; }
}   // namespace f4m_140e39110

// @f4 0x140e39130
namespace f4m_140e39130 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59e.  src: reasoned name
struct Part {
    char unknown000[0x59e];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e39130() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e39130() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e39130

// @f4 0x140e39150
namespace f4m_140e39150 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e39150(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59e] = v; }
}   // namespace f4m_140e39150

// @f4 0x140e39170
namespace f4m_140e39170 {
class NiPoint3_140e39170;
class TESObjectCELL_140e39170;
class SubgraphHandleArray_140e39170;

enum IO_TASK_PRIORITY_140e39170 { kPriorityDefault_140e39170 = 0 };

enum Role_140e39170 { kRoleFurniture_140e39170 = 2 };

class IKeywordFormBase_140e39170 {
public:
    void* vtbl;
};

class TESFormData_140e39170 {
public:
    char pad00[0x50];
};

class TESObjectREFR_140e39170 : public TESFormData_140e39170, public IKeywordFormBase_140e39170 {
public:
    char pad58[0x60];
    TESObjectCELL_140e39170* pParentCell; // 0xb8
};

class Actor_140e39170 : public TESObjectREFR_140e39170 {
public:
    TESObjectCELL_140e39170* GetParentCell() const { return pParentCell; }
};

class TES_140e39170 {
public:
    IO_TASK_PRIORITY_140e39170 FUN_1400f8b00(const TESObjectCELL_140e39170* apCell, NiPoint3_140e39170* apPos); // GetCellPriority
};

extern TES_140e39170* DAT_145aa4288;

// ReleaseSubGraph
void FUN_140f91ee0(const Actor_140e39170& arActor, SubgraphHandleArray_140e39170& arHandles, bool abFlag);
// RequestAnimationSubGraph
bool FUN_140f916b0(const Actor_140e39170& arActor, const Role_140e39170& arRole,
                   const IKeywordFormBase_140e39170& arKeyword, const IO_TASK_PRIORITY_140e39170& arPriority,
                   SubgraphHandleArray_140e39170& arHandles);

struct HighProcessData_140e39170 {
    char pad000[0xc0];
    char furnitureSubGraphs[0x20]; // 0xc0
};

struct MiddleHighProcessData_140e39170 {
    char pad000[0x2b8];
    HighProcessData_140e39170* pHighData; // 0x2b8
    char pad2c0[0x1f7];
    bool bFurnitureAnimPlayed; // 0x4b7
};

class AIProcess_140e39170 {
public:
    void FUN_140e39170(const Actor_140e39170& arActor, TESObjectREFR_140e39170* arFurniture, bool abResetFurnitureAnimPlayed);
    void* pad00;
    MiddleHighProcessData_140e39170* pMiddleHigh; // 0x08
};

// addr: 0x140e39170
// src: reasoned from PC_PDB_2019 0x140e39170 (AIProcess::LoadFurnitureSubGraph)
void AIProcess_140e39170::FUN_140e39170(const Actor_140e39170& arActor, TESObjectREFR_140e39170* arFurniture, bool abResetFurnitureAnimPlayed)
{
    if (pMiddleHigh) {
        FUN_140f91ee0(arActor, *(SubgraphHandleArray_140e39170*)pMiddleHigh->pHighData->furnitureSubGraphs, true);
        pMiddleHigh->bFurnitureAnimPlayed = !abResetFurnitureAnimPlayed && pMiddleHigh->bFurnitureAnimPlayed;
        IO_TASK_PRIORITY_140e39170 epriority = DAT_145aa4288->FUN_1400f8b00(arActor.GetParentCell(), 0);
        FUN_140f916b0(arActor, kRoleFurniture_140e39170, *(IKeywordFormBase_140e39170*)arFurniture, epriority, *(SubgraphHandleArray_140e39170*)pMiddleHigh->pHighData->furnitureSubGraphs);
    }
}
}   // namespace f4m_140e39170

// @f4 0x140e39250
namespace f4m_140e39250 {
uint64_t FUN_140f91f80(uint64_t, uint64_t);

void FUN_140e39250(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    FUN_140f91f80((value2 + 0xa0), value2 + 0xc0);
    return;
}
}   // namespace f4m_140e39250

// @f4 0x140e39280
namespace f4m_140e39280 {
// The part of the owner this function uses.  src: reasoned name
struct AttachTarget
{
    char pad0[0x2B8];
    void* m_pField2B8;  // +0x2B8
};

// The owner of the attachment target.  src: reasoned name
struct AttachOwner
{
    char pad0[8];
    AttachTarget* m_pTarget;  // +0x08
};

// Applies one attachment point to the object.  src: reasoned name
extern "C" void FUN_140f91ee0(void* aObject, void* aPoint, bool aFlag);

// Applies the two requested attachment points.
// src: reasoned name
void FUN_140e39280(AttachOwner* self, void* aObject, bool aFirst, bool aSecond)
{
    AttachTarget* target = self->m_pTarget;
    if (!target)
        return;

    if (aFirst)
        FUN_140f91ee0(aObject, (char*)target->m_pField2B8 + 0xC0, true);

    if (aSecond)
    {
        AttachTarget* again = self->m_pTarget;
        FUN_140f91ee0(aObject, (char*)again->m_pField2B8 + 0xA0, true);
    }
}
}   // namespace f4m_140e39280

// @f4 0x140e39300
namespace f4m_140e39300 {
extern "C" {
    extern void FUN_140e6bb10(void* rcx);
}

extern "C" void FUN_140e39300(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x4d8;
        FUN_140e6bb10(adjusted_ptr);
    }
}
}   // namespace f4m_140e39300

// @f4 0x140e39320
namespace f4m_140e39320 {
// The record kept at +0x4f0 inside the object that Holder points to at +0x10 (its layout is not known).
struct Record4F0;
void FUN_140e65c40(void* a_out, Record4F0* a_record);

struct Holder
{
	void* m_unk00;
	void* m_unk08;
	char* m_object;

	void FUN_140e39320(void* a_out);
};

// Fills a_out from the record at +0x4f0 of the object at +0x10, when there is an object.
void Holder::FUN_140e39320(void* a_out)
{
	if (m_object)
		FUN_140e65c40(a_out, reinterpret_cast<Record4F0*>(m_object + 0x4f0));
}
}   // namespace f4m_140e39320

// @f4 0x140e39350
namespace f4m_140e39350 {
extern "C" {
    extern void FUN_140e664d0(void* rcx);
}

extern "C" void FUN_140e39350(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x508;
        FUN_140e664d0(adjusted_ptr);
    }
}
}   // namespace f4m_140e39350

// @f4 0x140e39370
namespace f4m_140e39370 {
class BGSAction;
class TESObjectREFR;
extern void FUN_141b41ca0(BSFixedString*) throw();
extern void FUN_141b41e60(BSFixedString*) throw();
extern unsigned FUN_141b42170(const BSFixedString*) throw();
struct ActionString : BSFixedString {
    ActionString() { FUN_141b41ca0(this); }
    ~ActionString() { FUN_141b41e60(this); }
};
class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    ActionString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class TESObjectREFR {
public:
    char formAndReference[0x48];
};
struct IAnimationGraphManagerHolder {
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString&);
};
class Actor : public TESObjectREFR { public: IAnimationGraphManagerHolder graph; };
struct Adjustment {
    BSFixedString name;
    union { int i; float f; } value;
    bool isFloat, isVariable;
};
struct Adjustments : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Adjustment* begin() const { return empty() ? 0 : static_cast<Adjustment*>(data); }
    Adjustment* end() const { return empty() ? 0 : static_cast<Adjustment*>(data)+size; }
    void clear() {
        Adjustment* p = static_cast<Adjustment*>(data);
        if (p) {
            unsigned n = size;
            if (n) {
                size_t count = n;
                do {
                    FUN_141b41e60(&p->name);
                    ++p;
                } while (--count);
            }
            size = 0;
        }
    }
};
struct ActionQueue {
    unsigned capacity;
    union { int* external; int local[2]; };
    unsigned size;
    int* buffer() { return capacity & 0x80000000 ? local : external; }
};
struct HighProcessData {
    char state[0x4d8];
    ActionQueue queuedActions;
    Adjustments queuedAdjustments, previousAdjustments;
};
class AIProcess {
public:
    char lowerProcess[16];
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor&) throw();
    void ClearDesiredPathingData() throw();
    void RunQueuedAnimationActionAndAdjustments(Actor& arActor);
};
struct BGSDefaultObjectManager { char formState[32]; BGSAction* objects[394]; };
extern BGSDefaultObjectManager& FUN_14006b2a0() throw();
extern bool FUN_140e681e0(const Adjustments&,const Adjustment&) throw();
extern bool FUN_14081d410(IAnimationGraphManagerHolder*,const BSFixedString&,float) throw();
extern bool FUN_14081d3f0(IAnimationGraphManagerHolder*,const BSFixedString&,int) throw();
extern bool DAT_143794d50;
template<class T> inline void Swap(T& a,T& b) { T tmp=a; a=b; b=tmp; }

// src: PC_PDB_2019 0x140e39370
void AIProcess::RunQueuedAnimationActionAndAdjustments(Actor& arActor) {
    if (!pHigh) return;
    if (pHigh->queuedActions.size || pHigh->queuedAdjustments.size) {
        SetDesiredPathingDataFromMovementController(arActor);
        for (const Adjustment& item : pHigh->queuedAdjustments) {
            if (!FUN_140e681e0(pHigh->previousAdjustments,item) && FUN_141b42170(&item.name)) {
                if (item.isVariable) {
                    if (item.isFloat) FUN_14081d410(&arActor.graph,item.name,item.value.f);
                    else FUN_14081d3f0(&arActor.graph,item.name,item.value.i);
                } else if (DAT_143794d50) arActor.graph.NotifyAnimationGraph(item.name);
            }
        }
        for (unsigned i=0;i<pHigh->queuedActions.size;++i) {
            int key=pHigh->queuedActions.buffer()[i];
            BGSAction* action = FUN_14006b2a0().objects[key];
            if (action) {
                TESActionData actionData(ActionInput::Normal,&arActor,action,0,ActionInput::Data(0));
                actionData.DoIt();
            }
        }
    }
    if (pHigh->queuedActions.buffer()) pHigh->queuedActions.size=0;
    HighProcessData* high=pHigh;
    Swap(high->previousAdjustments.size,high->queuedAdjustments.size);
    Swap(high->previousAdjustments.capacity,high->queuedAdjustments.capacity);
    Swap(high->previousAdjustments.data,high->queuedAdjustments.data);
    pHigh->queuedAdjustments.clear();
    ClearDesiredPathingData();
}
}   // namespace f4m_140e39370

// @f4 0x140e398c0
namespace f4m_140e398c0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[254];
    }
    return 0.0f;
}
}   // namespace f4m_140e398c0

// @f4 0x140e398e0
namespace f4m_140e398e0 {
void FUN_140e398e0(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x3f8);
        *reinterpret_cast<float*>(value1 + 0x3f8) = (arg2 + value2);
    }
}
}   // namespace f4m_140e398e0

// @f4 0x140e39910
namespace f4m_140e39910 {
// FUN_140e39910: sets the float at +0x3F8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e39910 {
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
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    float    value;  // 3F8
};

struct Object_140e39910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e39910* inner;  // 10

    void FUN_140e39910(float a_value);
};

void Object_140e39910::FUN_140e39910(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e39910

// @f4 0x140e39930
namespace f4m_140e39930 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3FC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[255];
    }
    return 0.0f;
}
}   // namespace f4m_140e39930

// @f4 0x140e39950
namespace f4m_140e39950 {
struct FUN_140e39950_Target
{
    uint8_t unk00[0x10];
    float* float_ptr;
};

extern "C" void FUN_140e39950(FUN_140e39950_Target* self, float value)
{
    float* target = self->float_ptr;
    if (target != nullptr)
    {
        float* offset_ptr = reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x3fc);
        *offset_ptr += value;
    }
}
}   // namespace f4m_140e39950

// @f4 0x140e39980
namespace f4m_140e39980 {
// FUN_140e39980: sets the float at +0x3FC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e39980 {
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
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint32_t unk3F8;  // 3F8
    float    value;  // 3FC
};

struct Object_140e39980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e39980* inner;  // 10

    void FUN_140e39980(float a_value);
};

void Object_140e39980::FUN_140e39980(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e39980

// @f4 0x140e399a0
namespace f4m_140e399a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x128];
    unsigned char m128;
    uint8_t pad129[0x313];
    unsigned int m43c;
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300;
    uint8_t pad308[0x134];
    unsigned int m43c;
};

struct Object4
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual int vf36();
};

struct Object5
{
    uint8_t pad0[0x30];
    unsigned char m30;
};

struct Object6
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
};

extern void* DAT_145aa4388;
extern void* DAT_1458cee98;
extern float DAT_1437193a8;
float FUN_14040f6f0(void*, void*, int, int, unsigned char);
unsigned char FUN_140d72c90(void*, int);
unsigned char FUN_140d888c0(void*, void*);
int FUN_140daa580(void*, void*, int);
unsigned char FUN_140dff2b0(void*);
unsigned char FUN_140e39b30(void*, void*, void*);
unsigned char FUN_140eb2e80(void*);

bool FUN_140e399a0(Object* apArg1, Object2* apArg2, Object3* apArg3, unsigned char apArg4)
{
    bool result = 0;
    if (apArg1->m10 != 0 && apArg3 != (Object3*)apArg2 && apArg3 != (Object3*)DAT_145aa4388)
    {
        if (((uint8_t)(apArg2->m43c >> 0xd) & 1) != 0)
        {
            if (((uint8_t)(apArg3->m43c >> 0xd) & 1) != 0)
            {
                if (FUN_140dff2b0(apArg2) == 0)
                {
                    if (FUN_140dff2b0(apArg3) == 0)
                    {
                        if (FUN_140d72c90(apArg2, 1) == 0)
                        {
                            if (FUN_140eb2e80(DAT_145aa4388) == 0)
                            {
                                Object4* sub = (Object4*)&apArg2->m128;
                                if (sub->vf36() != 7)
                                {
                                    Object6* obj = (Object6*)apArg3;
                                    if (obj->vf140() != 0)
                                    {
                                        if (FUN_140d888c0(apArg3, apArg2) != 0)
                                        {
                                            float range = DAT_1437193a8;
                                            float dist = FUN_14040f6f0(DAT_145aa4388, apArg3, 0, 0, 1);
                                            if (dist > range * range)
                                            {
                                                result = result;
                                            }
                                            else if (apArg3->m300 != 0)
                                            {
                                                if (FUN_140e39b30(apArg3->m300, apArg3, apArg2) != 0)
                                                {
                                                    if (apArg4 == 0 || ((Object5*)DAT_1458cee98)->m30 == 0)
                                                    {
                                                        result = 1;
                                                    }
                                                    else
                                                    {
                                                        result = FUN_140daa580(apArg2, apArg3, 3) > 0;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e399a0

// @f4 0x140e39b30
namespace f4m_140e39b30 {
extern "C" void* FUN_140e77d60(void* self, void* out);
extern "C" bool FUN_140d72c90(void* self, int flag);
extern "C" bool FUN_14071c7d0(void* self);

struct Cls_140e39b30 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
};

struct Cls_140e39b30_570 {
    uint8_t unk00[0x570];
    uint8_t unk570;
};

extern "C" bool FUN_140e39b30(Cls_140e39b30* self, void* arg)
{
    if (self->unk10 != nullptr) {
        void* out;
        void* rax = FUN_140e77d60(self, &out);
        if (*reinterpret_cast<int*>(rax) == 0) {
            void* p = self->unk10;
            if (p != nullptr) {
                if (reinterpret_cast<Cls_140e39b30_570*>(p)->unk570 != 0) {
                    return false;
                }
            }
            if (FUN_140d72c90(arg, 1)) {
                return false;
            }
            void* q = self->unk20;
            if (q != nullptr) {
                if (FUN_14071c7d0(q)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e39b30

// @f4 0x140e39bb0
namespace f4m_140e39bb0 {
uint32_t* FUN_140411410(void* obj, void* out);
void FUN_140025610(void* arr, uint32_t index, uint32_t count);

struct IdArray {
    uint32_t* data;
    uint64_t cap;
    uint32_t size;
};

struct Inner {
    uint8_t pad[0x78];
    IdArray ids;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;

    void Remove(void* obj);
};

void Owner::Remove(void* obj)
{
    if (inner && obj) {
        uint64_t scratch;
        uint32_t* key = FUN_140411410(obj, &scratch);
        IdArray* arr = &inner->ids;
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < arr->size; ++i) {
            if (found == 0xffffffff) {
                if (arr->data[i] == *key) {
                    found = i;
                }
            } else {
                break;
            }
        }
        if (found != 0xffffffff) {
            FUN_140025610(arr, found, 1);
        }
    }
}
}   // namespace f4m_140e39bb0

// @f4 0x140e39c40
namespace f4m_140e39c40 {
class Actor;

template <unsigned int FREE_LIST_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
    uint32_t iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Base(o) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class ActorHandleArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10 relative

    void push_back(const ActorHandle& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, 4);
        if (index != 0xFFFFFFFF)
        {
            ActorHandle* slot = (ActorHandle*)data + index;
            new (slot) ActorHandle(item);
        }
    }
};

class HighProcessData
{
public:
    char pad00[0x78];
    ActorHandleArray SpokenToActors;    // 0x78
};

class AIProcess
{
public:
    void AddSpokenToActor(ActorHandle ahActor);

    void* pMiddleLow;               // 0x00
    void* pMiddleHigh;              // 0x08
    HighProcessData* pHigh;         // 0x10
};

// src: PC_PDB_2019 0x140e39c40
void AIProcess::AddSpokenToActor(ActorHandle ahActor)
{
    if (pHigh)
        pHigh->SpokenToActors.push_back(ahActor);
}
}   // namespace f4m_140e39c40

// @f4 0x140e39cd0
namespace f4m_140e39cd0 {
// src: PDB 1.10.155
struct LastSpokenArray {
    BSTArrayHeapAllocator allocator;  // data pointer + capacity
    uint32_t iSize;
};

// src: PDB 1.10.155
struct HighProcessData {
    char pad[0x78];
    LastSpokenArray LastSpokenToArray;
};

// src: PDB 1.10.155
struct AIProcess {
    char pad[0x10];
    HighProcessData* pHigh;
};

// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b111f0(LastSpokenArray* array);

// AIProcess::ClearSpokenList  // src: PDB 1.10.155
void FUN_140e39cd0(AIProcess* process)
{
    HighProcessData* pHigh = process->pHigh;
    if (pHigh == nullptr)
        return;
    LastSpokenArray& array = pHigh->LastSpokenToArray;
    if (array.allocator.data == nullptr)
        return;
    FUN_141b111f0(&array);
    array.iSize = 0;
}
}   // namespace f4m_140e39cd0

// @f4 0x140e39d10
namespace f4m_140e39d10 {
struct Object;
struct Local8;
struct Type2_10;

struct Object
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Local8
{
	char pad00[0x8];
};

struct Member78_Type2_10
{
	char data[0x8];
};

struct Type2_10
{
	char pad00[0x78];
	Member78_Type2_10 k78;
};

unsigned __int64 FUN_140411410(unsigned __int64, void*);
unsigned char FUN_1406d10c0(void*, unsigned __int64);

unsigned char FUN_140e39d10(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	if (apThis->p10)
	{
	if (auiArg1)
	{
	unsigned __int64 r0 = FUN_140411410(auiArg1, &kLocal8);
	unsigned char r1 = FUN_1406d10c0(&apThis->p10->k78, r0);
	if ((unsigned char)r1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140e39d10

// @f4 0x140e39da0
namespace f4m_140e39da0 {
// addr: 0x140e39da0
// src: public symbol name, PC_PDB_2019 0x140e39da0
// AIProcess::IsActorInsideAmbushArea(apActor, apTarget): asks the current package
// whether the target is inside its ambush area as seen from the actor.

struct Actor_140e39da0;

struct AmbushArea_140e39da0 {
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void v0c();
	virtual void v0d();
	virtual void v0e();
	virtual void v0f();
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
	virtual void v1a();
	virtual void v1b();
	virtual void v1c();
	virtual void v1d();
	virtual void v1e();
	virtual void v1f();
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
	virtual void v2a();
	virtual void v2b();
	virtual void v2c();
	virtual void v2d();
	virtual void v2e();
	virtual void v2f();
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
	virtual void v3a();
	virtual void v3b();
	virtual void v3c();
	virtual void v3d();
	virtual void v3e();
	virtual void v3f();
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
	virtual void v4a();
	virtual bool IsInside(Actor_140e39da0* apTarget, Actor_140e39da0* apActor, void* apUnk, float afDistance, bool abFlag);
};

struct AIProcess_140e39da0 {
	__int64 pad0;
	__int64 pad8;
	void* pMiddleHigh;
};

AmbushArea_140e39da0* __fastcall FUN_140e2a710(AIProcess_140e39da0* thisPtr);

bool __fastcall FUN_140e39da0(AIProcess_140e39da0* thisPtr, Actor_140e39da0* apActor, Actor_140e39da0* apTarget)
{
	if (thisPtr->pMiddleHigh) {
		AmbushArea_140e39da0* area = FUN_140e2a710(thisPtr);
		if (!area)
			return false;
		if (area->IsInside(apTarget, apActor, 0, -1.0f, false))
			return true;
	}
	return false;
}
}   // namespace f4m_140e39da0

// @f4 0x140e39e10
namespace f4m_140e39e10 {
struct Actor_140e39e10
{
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
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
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
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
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
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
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
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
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
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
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
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void* GetCurrentTarget();         // 0x2e0
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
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
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual void Unk0c0();
    virtual void Unk0c1();
    virtual void Unk0c2();
    virtual void Unk0c3();
    virtual void Unk0c4();
    virtual void Unk0c5();
    virtual void Unk0c6();
    virtual void Unk0c7();
    virtual void Unk0c8();
    virtual void Unk0c9();
    virtual void Unk0ca();
    virtual void Unk0cb();
    virtual void Unk0cc();
    virtual void Unk0cd();
    virtual void Unk0ce();
    virtual void Unk0cf();
    virtual void Unk0d0();
    virtual void Unk0d1();
    virtual void Unk0d2();
    virtual void Unk0d3();
    virtual void Unk0d4();
    virtual void Unk0d5();
    virtual void Unk0d6();
    virtual void Unk0d7();
    virtual void Unk0d8();
    virtual void Unk0d9();
    virtual void Unk0da();
    virtual void Unk0db();
    virtual void Unk0dc();
    virtual void Unk0dd();
    virtual void Unk0de();
    virtual void Unk0df();
    virtual void Unk0e0();
    virtual void Unk0e1();
    virtual void Unk0e2();
    virtual void Unk0e3();
    virtual void Unk0e4();
    virtual void Unk0e5();
    virtual void Unk0e6();
    virtual void Unk0e7();
    virtual void Unk0e8();
    virtual void Unk0e9();
    virtual void Unk0ea();
    virtual void Unk0eb();
    virtual void Unk0ec();
    virtual void Unk0ed();
    virtual void Unk0ee();
    virtual void Unk0ef();
    virtual void Unk0f0();
    virtual void Unk0f1();
    virtual void Unk0f2();
    virtual void Unk0f3();
    virtual void Unk0f4();
    virtual void Unk0f5();
    virtual void Unk0f6();
    virtual void Unk0f7();
    virtual void Unk0f8();
    virtual void Unk0f9();
    virtual void Unk0fa();
    virtual void Unk0fb();
    virtual void Unk0fc();
    virtual void Unk0fd();
    virtual bool IsBusy();                    // 0x7f0
};

struct Data_140e39e10
{
    uint8_t pad000[0x384];
    float timer;            // 0x384
    int32_t target;         // 0x388
};

struct Object_140e39e10;

struct Manager_140e39e10
{
    bool FUN_140f069c0(uint32_t* handle);
    void FUN_140f068b0(uint32_t* handle);
};

extern Manager_140e39e10* DAT_1458cee98;
extern float DAT_14371a958;
extern float DAT_14371a970;

bool FUN_14071c7d0(Object_140e39e10* object);
bool FUN_140d72c90(Actor_140e39e10* actor, uint32_t flag);
uint32_t* FUN_140d89690(Actor_140e39e10* actor, uint32_t* handle);
float FUN_1406606a0(float low, float high);

struct Handler_140e39e10
{
    void* vtable;
    uint64_t unk08;
    Data_140e39e10* data;   // 0x10

    Object_140e39e10* FUN_140e2a710();
    bool FUN_140e39e10(Actor_140e39e10* actor);
};

bool Handler_140e39e10::FUN_140e39e10(Actor_140e39e10* actor)
{
    if (data)
    {
        Object_140e39e10* object = FUN_140e2a710();
        if (object && !FUN_14071c7d0(object) && !FUN_140d72c90(actor, 1) && !actor->IsBusy())
        {
            Manager_140e39e10* manager = DAT_1458cee98;
            uint32_t handle;
            if (!manager->FUN_140f069c0(FUN_140d89690(actor, &handle)) &&
                data->timer <= 0.0f && data->target == -1 && !actor->GetCurrentTarget())
            {
                manager = DAT_1458cee98;
                manager->FUN_140f068b0(FUN_140d89690(actor, &handle));
                data->timer = FUN_1406606a0(DAT_14371a970, DAT_14371a958);
            }
        }
    }
    return false;
}
}   // namespace f4m_140e39e10

// @f4 0x140e39f20
namespace f4m_140e39f20 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;
template<unsigned IndexBits,unsigned AgeBits>class BSUntypedPointerHandle {public:unsigned iBits;BSUntypedPointerHandle(const BSUntypedPointerHandle&o):iBits(o.iBits){}};
template<class T,class H=BSUntypedPointerHandle<21,5> >class BSPointerHandle:public H {public:BSPointerHandle(const BSPointerHandle&o):H(o){}};
typedef BSPointerHandle<Actor> ActorHandle;
namespace {struct RandomDialogueFunctor {Actor*pStartActor;};}
extern BSContainer::ForEachResult FUN_140e61b60(RandomDialogueFunctor*,ActorHandle);
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:const T*begin()const{if(size==0)return 0;return static_cast<const T*>(this->data);}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
class ProcessLists {public:const BSTArray<ActorHandle>& HighActors()const{return *reinterpret_cast<const BSTArray<ActorHandle>*>(reinterpret_cast<const char*>(this)+64);}};
extern ProcessLists* DAT_1458cee98;
class AIProcess {public:void SendRandomDialogue(Actor*);};
// src: PC_PDB_2019 0x140e39f20
// ProcessLists::HighActorHandleArray at64; RandomDialogueFunctor captures the requesting actor.
void AIProcess::SendRandomDialogue(Actor*apActor){
 RandomDialogueFunctor func={apActor};
 const BSTArray<ActorHandle>&actors=DAT_1458cee98->HighActors();
 const ActorHandle*current=actors.begin();const ActorHandle*finish=actors.end();
 for(;current!=finish;++current){if(FUN_140e61b60(&func,*current)!=BSContainer::Continue)break;}
}
}   // namespace f4m_140e39f20

// @f4 0x140e39fa0
namespace f4m_140e39fa0 {
struct FUN_140e39fa0_State
{
    uint8_t unk000[0x438];
    void*   target; // 0x438
};

// Reasoned: clears the state's target (0x10 -> 0x438) and refreshes, when there is a state.
struct FUN_140e39fa0_Owner
{
    void FUN_140e3a170();
    void FUN_140e39fa0();

    uint8_t              unk00[0x10];
    FUN_140e39fa0_State* state; // 0x10
};

void FUN_140e39fa0_Owner::FUN_140e39fa0()
{
    if (state)
    {
        state->target = NULL;
        FUN_140e3a170();
    }
}
}   // namespace f4m_140e39fa0

// @f4 0x140e39fd0
namespace f4m_140e39fd0 {
uint64_t FUN_140e2a1f0(uint64_t, uint32_t);
uint64_t FUN_140e2b850(uint64_t, uint32_t);
uint64_t FUN_140e2d170(uint64_t, uint32_t);
uint64_t FUN_140e2baa0(uint64_t, uint32_t);
uint64_t FUN_140e2a2f0(uint64_t, uint64_t);
uint64_t FUN_140e2a300(uint64_t, uint32_t);
uint64_t FUN_140e2a310(uint64_t);
uint64_t FUN_140e2ae10(uint64_t);
uint64_t FUN_140e611a0(uint64_t, uint64_t);

extern uint32_t DAT_1438cce04;

void FUN_140e39fd0(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = static_cast<uint64_t>(0);
    if (!(value101 == 0)) {
        *reinterpret_cast<uint16_t*>(value101 + 0x494) = static_cast<uint16_t>(2);
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value471 == 0)) {
            *reinterpret_cast<uint8_t*>(value471 + 0x577) = static_cast<uint8_t>(0);
        }
        FUN_140e2a1f0(arg1, 0);
        FUN_140e2b850(arg1, 0);
        FUN_140e2d170(arg1, 0);
        FUN_140e2baa0(arg1, 0);
        const uint32_t value1031 = DAT_1438cce04;
        outputValue1 = value1031;
        FUN_140e2a2f0(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
        FUN_140e2a300(arg1, 0);
        FUN_140e2a310(arg1);
        FUN_140e2ae10(arg1);
        const uint64_t value1521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        FUN_140e611a0(arg1, value1521);
        const uint64_t value1641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value1641 + 0x3b0) = static_cast<uint64_t>(0);
    }
    const uint64_t value1751 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1751 == 0)) {
        *reinterpret_cast<uint8_t*>(value1751 + 0x578) = static_cast<uint8_t>(0);
        const uint64_t value1911 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value1911 + 0x450) = 0;
        const uint64_t value2011 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value2011 + 0x37c) = 0;
        const uint64_t value2111 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2111 + 0x579) = static_cast<uint8_t>(0);
        const uint64_t value2221 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value2221 + 0x3a4) = 0;
        const uint64_t value2321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2321 + 0x573) = static_cast<uint8_t>(0);
        const uint64_t value2431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2431 + 0x58b) = static_cast<uint8_t>(0);
        const uint64_t value2541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2541 + 0x588) = static_cast<uint8_t>(0);
    }
}
}   // namespace f4m_140e39fd0
