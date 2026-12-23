// src/f4staging/f4blk_141130000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14113a020
namespace f4m_14113a020 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_14113a020(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_14113a020

// @f4 0x14113a070
namespace f4m_14113a070 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_14113a070(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_14113a070

// @f4 0x14113a0d0
namespace f4m_14113a0d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14113a0d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141118870(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14113a0d0 {
    void FUN_14113a0d0(BehaviorThread14113a0d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14113a0d0::FUN_14113a0d0(BehaviorThread14113a0d0* thread)
{
    FUN_141118870(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14113a0d0

// @f4 0x14113a0e0
namespace f4m_14113a0e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14113a0e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141119d30(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14113a0e0 {
    void FUN_14113a0e0(BehaviorThread14113a0e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14113a0e0::FUN_14113a0e0(BehaviorThread14113a0e0* thread)
{
    FUN_141119d30(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14113a0e0

// @f4 0x14113a0f0
namespace f4m_14113a0f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14113a0f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141117ea0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14113a0f0 {
    void FUN_14113a0f0(BehaviorThread14113a0f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14113a0f0::FUN_14113a0f0(BehaviorThread14113a0f0* thread)
{
    FUN_141117ea0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14113a0f0

// @f4 0x14113a100
namespace f4m_14113a100 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14113a100 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141119690(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14113a100 {
    void FUN_14113a100(BehaviorThread14113a100* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14113a100::FUN_14113a100(BehaviorThread14113a100* thread)
{
    FUN_141119690(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14113a100

// @f4 0x14113a110
namespace f4m_14113a110 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14113a110 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141118dc0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14113a110 {
    void FUN_14113a110(BehaviorThread14113a110* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14113a110::FUN_14113a110(BehaviorThread14113a110* thread)
{
    FUN_141118dc0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14113a110

// @f4 0x14113a120
namespace f4m_14113a120 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14113a120 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c5090(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14113a120 {
    void FUN_14113a120(BehaviorThread14113a120* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14113a120::FUN_14113a120(BehaviorThread14113a120* thread)
{
    FUN_1410c5090(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14113a120

// @f4 0x14113a130
namespace f4m_14113a130 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_FlankingMovement_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_14113a130

// @f4 0x14113a160
namespace f4m_14113a160 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void FUN_14113a160(Object* object)
{
    int status = FUN_1411dda00(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14113a160

// @f4 0x14113a1b0
namespace f4m_14113a1b0 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void FUN_14113a1b0(Object* object)
{
    int status = FUN_1411dda00(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14113a1b0

// @f4 0x14113a200
namespace f4m_14113a200 {
struct Stand {
    int GetMode() const { return (unk14 == 2 && (unk38 & 1)) ? 2 : 0; }

    void FUN_14113a200();
    void FUN_1411d9940();
    void FUN_1411dc520(int value);

    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint8_t unk38;
};

// Dispatches on the current mode.
void Stand::FUN_14113a200()
{
    switch (GetMode()) {
    case 1:
        FUN_1411dc520(6);
        break;
    case 2:
        FUN_1411d9940();
        break;
    }
}
}   // namespace f4m_14113a200

// @f4 0x14113a230
namespace f4m_14113a230 {
// FUN_14113a230: asks the part at +0x98 about the object (FUN_1411dda00); on answer 1 runs FUN_1411dc520 with 6, on
// answer 2 runs FUN_1411d9940.
// src: reasoned (name unknown)

struct Object_14113a230;

struct Part_14113a230 {
    uint64_t unk00;  // 00

    int32_t FUN_1411dda00(Object_14113a230* a_owner);
};

struct Object_14113a230 {
    void FUN_1411dc520(uint32_t a_value);
    void FUN_1411d9940();
    void FUN_14113a230();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part_14113a230 part;   // 98
};

void Object_14113a230::FUN_14113a230()
{
    switch (part.FUN_1411dda00(this)) {
    case 1:
        FUN_1411dc520(6);
        break;
    case 2:
        FUN_1411d9940();
        break;
    }
}
}   // namespace f4m_14113a230

// @f4 0x14113a280
namespace f4m_14113a280 {
struct FlankCombatPath;

enum FlankUpdateResult
{
    kFlankBlocked = 1,
    kFlankComplete = 2
};

struct FlankRequest
{
};

FlankUpdateResult FUN_1411dda00(FlankRequest* request, FlankCombatPath* path);
void FUN_1411d9940(FlankCombatPath* path);
void FUN_1411dc520(FlankCombatPath* path, int state);

struct FlankCombatPath
{
    void* vtable;
    uint64_t pathData08;
    uint32_t actorHandle;
    int state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    uint64_t pathData78;
    uint64_t pathData80;
    uint64_t pathData88;
    uint64_t pathData90;
    FlankRequest request;

    void FUN_14113a280();
};

void FlankCombatPath::FUN_14113a280()
{
    switch (FUN_1411dda00(&request, this))
    {
    case kFlankBlocked:
        return FUN_1411dc520(this, 6);
    case kFlankComplete:
        return FUN_1411d9940(this);
    }
}
}   // namespace f4m_14113a280

// @f4 0x14113a2d0
namespace f4m_14113a2d0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14113a2d0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14113a2d0

// @f4 0x14113a300
namespace f4m_14113a300 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void FUN_14113a300(Object* object)
{
    int status = FUN_1411dda00(&object->unknown078, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14113a300

// @f4 0x14113a350
namespace f4m_14113a350 {
struct FlankCombatPath;

enum FlankUpdateResult
{
    kFlankBlocked = 1,
    kFlankComplete = 2
};

struct FlankRequest
{
};

FlankUpdateResult FUN_1411dda00(FlankRequest* request, FlankCombatPath* path);
void FUN_1411d9940(FlankCombatPath* path);
void FUN_1411dc520(FlankCombatPath* path, int state);

struct FlankCombatPath
{
    void* vtable;
    uint64_t pathData08;
    uint32_t actorHandle;
    int state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    FlankRequest request;

    void FUN_14113a350();
};

void FlankCombatPath::FUN_14113a350()
{
    switch (FUN_1411dda00(&request, this))
    {
    case kFlankBlocked:
        return FUN_1411dc520(this, 6);
    case kFlankComplete:
        return FUN_1411d9940(this);
    }
}
}   // namespace f4m_14113a350

// @f4 0x14113a3a0
namespace f4m_14113a3a0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14113a3a0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14113a3a0

// @f4 0x14113a3d0
namespace f4m_14113a3d0 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14113a3d0(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14113a3d0

// @f4 0x14113a420
namespace f4m_14113a420 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14113a420(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14113a420

// @f4 0x14113a470
namespace f4m_14113a470 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14113a470(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14113a470

// @f4 0x14113a4a0
namespace f4m_14113a4a0 {
// FUN_14113a4a0: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_14113a4a0(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_14113a4a0

// @f4 0x14113a4b0
namespace f4m_14113a4b0 {
// FUN_14113a4b0: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_14113a4b0(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_14113a4b0

// @f4 0x14113a4c0
namespace f4m_14113a4c0 {
class CombatBehaviorChase;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14113a4c0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14113a4c0

// @f4 0x14113a4d0
namespace f4m_14113a4d0 {
class CombatBehaviorDistract;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14113a4d0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14113a4d0

// @f4 0x14113a4e0
namespace f4m_14113a4e0 {
class CombatBehaviorFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14113a4e0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14113a4e0

// @f4 0x14113a4f0
namespace f4m_14113a4f0 {
class CombatBehaviorFlankDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14113a4f0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14113a4f0

// @f4 0x14113a500
namespace f4m_14113a500 {
class CombatBehaviorStalk;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14113a500(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14113a500

// @f4 0x14113a510
namespace f4m_14113a510 {
class CombatBehaviorWatchTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14113a510(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14113a510

// @f4 0x14113a520
namespace f4m_14113a520 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14113a520(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14113a520

// @f4 0x14113a540
namespace f4m_14113a540 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14113a540(void **item);
};

bool HolderStub::FUN_14113a540(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14113a540

// @f4 0x14113a580
namespace f4m_14113a580 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14113a580(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14113a580

// @f4 0x14113a590
namespace f4m_14113a590 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_14113a590(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14113a590

// @f4 0x14113a5e0
namespace f4m_14113a5e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14113a5e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14113a5e0

// @f4 0x14113a630
namespace f4m_14113a630 {
extern __declspec(thread) uint32_t DAT_146a8c8f0;
extern void FUN_1408a0b90(uint64_t);
extern void FUN_14103f8d0(uint64_t);

void FUN_14113a630(void)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)
               &DAT_146a8c8f0 + 0x158) + 0x68);
  *(uint8_t *)(*(int64_t *)(value1 + 0x48) + 0x6d) = 1;
  FUN_1408a0b90((uint64_t)(value1));
  FUN_14103f8d0((uint64_t)(*(uint64_t *)(value1 + 0x50)));
  return;
}
}   // namespace f4m_14113a630

// @f4 0x14113ab30
namespace f4m_14113ab30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* DAT_146a8c8f0;

void FUN_1410c7fd0(CombatContext* context, bool flag);
void FUN_1410c7be0(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner {
    CombatTask* task;

    void FUN_14113ab30();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
// CombatBehaviorFleeBase::Update in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void CombatTaskOwner::FUN_14113ab30()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = DAT_146a8c8f0;
        FUN_1410c7fd0(context, true);
        FUN_1410c7be0(context);
    } else if (!task->IsRunning()) {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_14113ab30

// @f4 0x14113abc0
namespace f4m_14113abc0 {
extern "C" void FUN_14108bbf0(void* self, void* value);

extern "C" void FUN_14113abc0(void* self, void* out)
{
    void* first = *reinterpret_cast<void**>(self);
    FUN_14108bbf0(out, first);
    void* second = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    FUN_14108bbf0(out, second);
}
}   // namespace f4m_14113abc0

// @f4 0x14113ac00
namespace f4m_14113ac00 {
// Points both slots of the holder at the object the callee resolves from the source, keeping each
// slot's reference count in step with the pointer it holds.

struct RefCountedObject {
    virtual void slot0();
    virtual void Destroy();
    unsigned int refCount;                 // 0x8
};

struct RefHolder {
    RefCountedObject* first;               // 0x0
    RefCountedObject* second;              // 0x8
};

RefCountedObject* FUN_14108b190(void* source);

void FUN_14113ac00(RefHolder* holder, void* source)
{
    RefCountedObject* object = FUN_14108b190(source);
    RefCountedObject* previous = holder->first;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        holder->first = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
            if (newRefCount == 0) {
                previous->Destroy();
            }
        }
    }
    object = FUN_14108b190(source);
    previous = holder->second;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        holder->second = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
            if (newRefCount == 0) {
                previous->Destroy();
            }
        }
    }
}
}   // namespace f4m_14113ac00
