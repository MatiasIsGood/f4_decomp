// src/f4staging/f4blk_140ca0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x140ca2190
namespace f4m_140ca2190 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140ca2190: notify the optional object, then report success.
int FUN_140ca2190(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ca2190

// @f4 0x140ca21c0
namespace f4m_140ca21c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140ca21c0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ca21c0

// @f4 0x140ca2200
namespace f4m_140ca2200 {
struct Manager140ca2200 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140ca2200* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void FUN_140006840(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140ca2200 {
    uint32_t id;

    bool FUN_140ca2200(void* const* object);
};

bool Visitor140ca2200::FUN_140ca2200(void* const* object)
{
    if (*object != NULL)
    {
        FUN_140006840(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140ca2200

// @f4 0x140ca2280
namespace f4m_140ca2280 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca2280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca2280

// @f4 0x140ca2310
namespace f4m_140ca2310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ca2310(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca2310

// @f4 0x140ca2330
namespace f4m_140ca2330 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ca2330(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca2330

// @f4 0x140ca2380
namespace f4m_140ca2380 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ca2380 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ca2380 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ca2380* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140ca2380* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ca2380(void* context, Entry140ca2380** item)
{
    EntryManager140ca2380* manager = DAT_1438ccfd0;
    Entry140ca2380* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ca2380

// @f4 0x140ca23d0
namespace f4m_140ca23d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca23d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ca23d0

// @f4 0x140ca24c0
namespace f4m_140ca24c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca24c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca24c0

// @f4 0x140ca2510
namespace f4m_140ca2510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca2510(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ca2510

// @f4 0x140ca2560
namespace f4m_140ca2560 {
// MenuTopicManager constructor.
// src: PC_PDB_2019 0x140ca2560

class MenuOpenCloseEvent;
struct PositionPlayerEvent;
struct TESObjectREFR;
struct BSInputEnableLayer;

extern uint32_t DAT_1438cce04;
extern uint32_t g_1438cce04;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void* DAT_1458ceb30;
extern void* DAT_1458d0898;
extern int32_t _tls_index;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM {
    BSTSingletonSDM() { DAT_1458ceb30 = static_cast<T*>(this); }
    uint32_t pad;
};

template <class T>
struct BSTEventSink {
    virtual void HandleEvent(T*) {}
};

struct NiPoint3 {
    NiPoint3(const float& aX, const float& aY, const float& aZ) : x(aX), y(aY), z(aZ) {}
    float x, y, z;
};

struct SpeakerHandles {
    SpeakerHandles(const uint32_t& s, const uint32_t& l) : speaker(s), lastSpeaker(l) {}
    uint32_t speaker;
    uint32_t lastSpeaker;
};

inline uint32_t getHandle(const uint32_t& value) { return value; }

inline uint32_t storeLast(uint32_t& dest, const uint32_t& value) {
    dest = value;
    return value;
}

void FUN_1405d12a0(void* self, void* sink);

// src: PC_PDB_2019 0x140ca2560
class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<PositionPlayerEvent>
{
public:
    MenuTopicManager();

    SpeakerHandles handles;    // 0x14
    void* pInputLayer;         // 0x20
    float fReLookTimer;        // 0x28
    float fNotInMenuTimer;     // 0x2c
    float fRestartMenuOnFocus; // 0x30
    float fMenuStart;          // 0x34
    float fButtonShowTimer;    // 0x38
    NiPoint3 CenterPoint;      // 0x3c
    uint32_t uiNumRefsInScene; // 0x48
    bool bMenuOpen;            // 0x4c
    bool bShutMenu;            // 0x4d
    bool bCanSkip;             // 0x4e
    bool bShuttingDown;        // 0x4f
    bool bMenuSlow;            // 0x50
    bool bDoneFOV;             // 0x51
    bool bLeaveMenuOpen;       // 0x52
    bool bShowhelpbutton;      // 0x53
    bool bNeedEnterDialogueAction; // 0x54
    bool bAllowInput;          // 0x55
    bool b3rdPersonCameraReady; // 0x56
    bool bSpeechChallengeAlwaysSucceed; // 0x57
    bool bSpeechChallengeAlwaysFail;    // 0x58
    bool overSceneActor;       // 0x59
    bool bForceCameraRotationonStart; // 0x5a
};

MenuTopicManager::MenuTopicManager()
    : handles(DAT_1438cce04, g_1438cce04),
      pInputLayer(nullptr),
      fReLookTimer(-1.0f),
      fNotInMenuTimer(0.0f),
      fButtonShowTimer(0.0f),
      CenterPoint(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8),
      uiNumRefsInScene(0),
      bMenuOpen(false),
      bShutMenu(false),
      bCanSkip(true),
      bShuttingDown(false),
      bMenuSlow(false),
      bDoneFOV(true),
      bLeaveMenuOpen(false),
      bShowhelpbutton(false),
      bNeedEnterDialogueAction(false),
      bAllowInput(false),
      b3rdPersonCameraReady(false),
      overSceneActor(true),
      bForceCameraRotationonStart(false)
{
    const uint32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x72;
    FUN_1405d12a0(static_cast<char*>(DAT_1458d0898) + 0x18,
                  static_cast<BSTEventSink<MenuOpenCloseEvent>*>(this));
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_140ca2560

// @f4 0x140ca2670
namespace f4m_140ca2670 {
struct Object;
struct Type_1458d0898;

struct Object
{
	void** pVtable;
	void** pVtable8;
	char pad10[0x10];
	unsigned __int64 u20;
};

struct Member18_Type_1458d0898
{
	char data[0x8];
};

struct Type_1458d0898
{
	char pad00[0x18];
	Member18_Type_1458d0898 k18;
};

extern Type_1458d0898* DAT_1458d0898;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458ceb30;
extern void* DAT_142d347a8[];
extern void* DAT_142d347c0[];
extern void* DAT_142c55790[];
extern void* DAT_142cb9d28[];
void FUN_140ca2880();
void FUN_1405d3ad0(void*, Object*);
unsigned int FUN_141b22460(unsigned __int64);
void FUN_141b0f450(void*, void*);

void FUN_140ca2670(Object* apThis)
{
	apThis->pVtable = DAT_142d347a8;
	apThis->pVtable8 = DAT_142d347c0;
	FUN_140ca2880();
	FUN_1405d3ad0(&DAT_1458d0898->k18, apThis);
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	unsigned int r2 = FUN_141b22460(v0);
	if (!(unsigned int)r2)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	}
	apThis->pVtable8 = DAT_142c55790;
	apThis->pVtable = DAT_142cb9d28;
	DAT_1458ceb30 = 0;
}
}   // namespace f4m_140ca2670

// @f4 0x140ca2720
namespace f4m_140ca2720 {
// MenuTopicManager, virtual function slot 1 (src: RTTI).
// The manager keeps a handle to the current topic object; this function looks
// that object up, drops the temporary reference and then dispatches one of the
// topic's virtual slots depending on the class and state of the argument.

// Reference-counted shared block embedded at +0x20 of the topic object.
struct MenuTopicRefCounted
{
    void** vtable;   // 0x00
    long refCount;   // 0x08
};

struct MenuTopicTarget
{
    void* vtable;           // 0x00
    bool unk08;             // 0x08
    uint8_t unk09;          // 0x09
    uint16_t unk0a;         // 0x0a
    uint32_t unk0c;         // 0x0c
    uint32_t unk10;         // 0x10
    uint32_t unk14;         // 0x14
    uint16_t unk18;         // 0x18
    uint8_t unk1a;          // 0x1a
    uint8_t unk1b;          // 0x1b
    uint32_t unk1c;         // 0x1c
    MenuTopicRefCounted ref; // 0x20
    uint64_t unk30;         // 0x30
    uint64_t unk38;         // 0x38
    uint64_t unk40;         // 0x40
    uint64_t unk48;         // 0x48
    uint64_t unk50;         // 0x50
    uint64_t unk58;         // 0x58
    uint64_t unk60;         // 0x60
    uint64_t unk68;         // 0x68
    uint64_t unk70;         // 0x70
    uint64_t unk78;         // 0x78
    uint64_t unk80;         // 0x80
    uint64_t unk88;         // 0x88
    uint64_t unk90;         // 0x90
    uint64_t unk98;         // 0x98
    uint64_t unkA0;         // 0xa0
    uint64_t unkA8;         // 0xa8
    uint64_t unkB0;         // 0xb0
    uint64_t unkB8;         // 0xb8
    uint64_t unkC0;         // 0xc0
    uint64_t unkC8;         // 0xc8
    uint64_t unkD0;         // 0xd0
    uint64_t unkD8;         // 0xd8
    uint64_t unkE0;         // 0xe0
    uint64_t unkE8;         // 0xe8
    uint64_t unkF0;         // 0xf0
    uint64_t unkF8;         // 0xf8
    uint64_t unk100;        // 0x100
    uint64_t unk108;        // 0x108
    uint64_t unk110;        // 0x110
    uint64_t unk118;        // 0x118
    uint64_t unk120;        // 0x120
    uint64_t unk128;        // 0x128
    uint64_t unk130;        // 0x130
    uint64_t unk138;        // 0x138
    uint64_t unk140;        // 0x140
    uint64_t unk148;        // 0x148
    uint64_t unk150;        // 0x150
    uint64_t unk158;        // 0x158
    uint64_t unk160;        // 0x160
    uint64_t unk168;        // 0x168
    uint64_t unk170;        // 0x170
    uint64_t unk178;        // 0x178
    uint64_t unk180;        // 0x180
    uint64_t unk188;        // 0x188
    uint64_t unk190;        // 0x190
    uint64_t unk198;        // 0x198
    uint64_t unk1A0;        // 0x1a0
    uint64_t unk1A8;        // 0x1a8
    uint64_t unk1B0;        // 0x1b0
    uint64_t unk1B8;        // 0x1b8
    uint64_t unk1C0;        // 0x1c0
    uint64_t unk1C8;        // 0x1c8
    uint64_t unk1D0;        // 0x1d0
    uint64_t unk1D8;        // 0x1d8
    uint64_t unk1E0;        // 0x1e0
    uint64_t unk1E8;        // 0x1e8
    uint64_t unk1F0;        // 0x1f0
    uint64_t unk1F8;        // 0x1f8
    uint64_t unk200;        // 0x200
    uint64_t unk208;        // 0x208
    uint64_t unk210;        // 0x210
    uint64_t unk218;        // 0x218
    uint64_t unk220;        // 0x220
    uint64_t unk228;        // 0x228
    uint64_t unk230;        // 0x230
    uint64_t unk238;        // 0x238
    uint64_t unk240;        // 0x240
    uint64_t unk248;        // 0x248
    uint64_t unk250;        // 0x250
    uint64_t unk258;        // 0x258
    uint64_t unk260;        // 0x260
    uint64_t unk268;        // 0x268
    uint64_t unk270;        // 0x270
    uint64_t unk278;        // 0x278
    uint64_t unk280;        // 0x280
    uint64_t unk288;        // 0x288
    uint64_t unk290;        // 0x290
    uint64_t unk298;        // 0x298
    uint64_t unk2A0;        // 0x2a0
    uint64_t unk2A8;        // 0x2a8
    uint64_t unk2B0;        // 0x2b0
    uint64_t unk2B8;        // 0x2b8
    uint64_t unk2C0;        // 0x2c0
    uint64_t unk2C8;        // 0x2c8
    uint32_t stateFlags;    // 0x2d0
};

// The owning singleton; the handle used below sits at +0x14.
struct MenuTopicManager
{
    uint32_t unk00;  // 0x00
    uint32_t unk04;  // 0x04
    uint32_t unk08;  // 0x08
    uint32_t unk0c;  // 0x0c
    uint32_t unk10;  // 0x10
    uint32_t unk14;  // 0x14
};

// Menu singletons: their first word is the class vtable the comparisons test.
struct MenuSingleton
{
    void* vtable;  // 0x00
};

bool FUN_14000ab60(uint32_t* handle, MenuTopicTarget** result);
MenuSingleton* FUN_14204a830();
MenuSingleton* FUN_14204bc10();
MenuSingleton* FUN_14204bd30();

int FUN_140ca2720(MenuTopicManager* manager, MenuTopicTarget* target)
{
    MenuTopicTarget* found = nullptr;
    MenuTopicTarget* temp = nullptr;
    bool isTarget;

    FUN_14000ab60(&manager->unk14, &temp);
    if (temp != nullptr && temp->unk1a == 0x41)
        found = temp;
    isTarget = found != nullptr;
    if (temp != nullptr)
    {
        MenuTopicRefCounted* ref = &temp->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
            ((void (*)(MenuTopicRefCounted*))ref->vtable[1])(ref);
    }

    if (!isTarget)
        return 0;

    if (!target->unk08 && target->vtable == FUN_14204a830()->vtable)
        ((void (*)(MenuTopicTarget*, int))((void**)found->vtable)[97])(found, 0);

    if (target->vtable != FUN_14204bc10()->vtable)
    {
        if (target->vtable != FUN_14204a830()->vtable)
        {
            if (target->vtable != FUN_14204bd30()->vtable)
                return 0;
        }
    }
    {
        if (target->unk08)
        {
            ((void (*)(MenuTopicTarget*))((void**)found->vtable)[99])(found);
            return 0;
        }
        bool busy = (found->stateFlags >> 20) & 1;
        if (busy)
            return 0;
        ((void (*)(MenuTopicTarget*))((void**)found->vtable)[100])(found);
    }
    return 0;
}
}   // namespace f4m_140ca2720

// @f4 0x140ca2830
namespace f4m_140ca2830 {
extern "C" void* DAT_145aa4388;
extern "C" void FUN_140ca3f50(void* self, int edx, void* r8, bool r9);

struct Cls_140ca2830 {
    uint8_t unk00[0x45];
    uint8_t b45;
};

extern "C" int FUN_140ca2830(Cls_140ca2830* self, int* arg)
{
    if (self->b45 == 0 && *arg == 0) {
        void* p = DAT_145aa4388;
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtbl[0x2e0 / 8])(p);
        FUN_140ca3f50(reinterpret_cast<uint8_t*>(self) - 8, 0, result, true);
    }
    return 0;
}
}   // namespace f4m_140ca2830

// @f4 0x140ca2880
namespace f4m_140ca2880 {
extern unsigned char DAT_1438cc980[];              // MemoryManager::Instance cbuffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                     // MemoryManager::Instance uiinitFence  // src: PDB 1.10.155
extern unsigned char DAT_145a6bb80;                // bSkipVoiceAdvance  // src: PDB 1.10.155
extern "C" __declspec(thread) int DAT_146a8c9c0;   // thread-local load marker

struct BSPointerHandle  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
{
    unsigned int uiHandle;
};

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad0[0x20];
    BSHandleRefObject refObject;  // src: PDB 1.10.155
};

struct BSPointerHandleSmartPointer  // BSPointerHandleSmartPointer<...>  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct BSInputEnableLayer;

struct MenuTopicManager  // src: PDB 1.10.155
{
    void* pMenusSink;                        // BSTEventSink<MenuOpenCloseEvent>  // src: PDB 1.10.155
    void* pPlayerSink;                       // BSTEventSink<PositionPlayerEvent>  // src: PDB 1.10.155
    unsigned int uiSingletonBuffer;          // BSTSingletonSDMOpStaticBuffer  // src: PDB 1.10.155
    BSPointerHandle hSpeaker;                // src: PDB 1.10.155
    BSPointerHandle hLastSpeaker;            // src: PDB 1.10.155
    BSInputEnableLayer* pInputLayer;         // src: PDB 1.10.155
    float fReLookTimer;                      // src: PDB 1.10.155
    float fNotInMenuTimer;                   // src: PDB 1.10.155
    float fRestartMenuOnFocus;               // src: PDB 1.10.155
    float fMenuStart;                        // src: PDB 1.10.155
    float fButtonShowTimer;                  // src: PDB 1.10.155
    NiPoint3 CenterPoint;                    // src: PDB 1.10.155
    unsigned int uiNumRefsInScene;           // src: PDB 1.10.155
    bool bMenuOpen;                          // src: PDB 1.10.155
    bool bShutMenu;                          // src: PDB 1.10.155
    bool bCanSkip;                           // src: PDB 1.10.155
    bool bShuttingDown;                      // src: PDB 1.10.155
    bool bMenuSlow;                          // src: PDB 1.10.155
    bool bDoneFOV;                           // src: PDB 1.10.155
    bool bLeaveMenuOpen;                     // src: PDB 1.10.155
    bool bShowhelpbutton;                    // src: PDB 1.10.155
    bool bNeedEnterDialogueAction;           // src: PDB 1.10.155
    bool bAllowInput;                        // src: PDB 1.10.155
    bool b3rdPersonCameraReady;              // src: PDB 1.10.155
    bool bSpeechChallengeAlwaysSucceed;      // src: PDB 1.10.155
    bool bSpeechChallengeAlwaysFail;         // src: PDB 1.10.155
    bool overSceneActor;                     // src: PDB 1.10.155
    bool bForceCameraRotationonStart;        // src: PDB 1.10.155

private:
    void ClearData();
};

void FUN_14000ab60(BSPointerHandle* apHandle, BSPointerHandleSmartPointer* apOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
int FUN_141b22460(BSInputEnableLayer* apLayer);                                     // BSInputEnableLayer::DecRef  // src: PDB 1.10.155
void FUN_141b0f450(void* apBuffer, unsigned int* apFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f2e0(void* apBuffer, void* apMemory, bool abArg);                     // MemoryManager::Deallocate  // src: PDB 1.10.155

// Saves and restores the thread-local load marker.
struct AllocationTagScope
{
    int iSaved;
    AllocationTagScope(int aiTag) : iSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = aiTag; }
};

// src: PC_PDB_2019 0x140ca2880
void MenuTopicManager::ClearData()
{
    AllocationTagScope scope(0x72);

    BSPointerHandleSmartPointer spspeaker;
    spspeaker.m_pObject = nullptr;
    FUN_14000ab60(&hSpeaker, &spspeaker);

    BSInputEnableLayer* pLayer = pInputLayer;
    if (pLayer != nullptr)
    {
        pInputLayer = nullptr;
        if (FUN_141b22460(pLayer) == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pLayer, false);
        }
    }

    TESObjectREFR* pSpeaker = spspeaker.m_pObject;
    bMenuOpen = false;
    bShutMenu = false;
    DAT_145a6bb80 = false;
    bMenuSlow = false;
    bDoneFOV = true;
    fReLookTimer = -1.0f;
    fNotInMenuTimer = 0.0f;
    fRestartMenuOnFocus = 3.402823466e+38F;
    bNeedEnterDialogueAction = false;
    overSceneActor = true;
    fButtonShowTimer = 0.0f;

    if (pSpeaker != nullptr)
        pSpeaker->refObject.DecRefHandle();

    DAT_146a8c9c0 = scope.iSaved;
}
}   // namespace f4m_140ca2880

// @f4 0x140ca29a0
namespace f4m_140ca29a0 {
extern const unsigned DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class BGSScene {
public:
  char sceneData[0xb8];
  unsigned flags;
};
class TESTopicInfo;
class TESIdleForm;
class Actor;
enum DEFAULT_OBJECT { kDialogueIdle = 0x59 };
enum GUN_STATE { kLowered = 1 };
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE { kNoResponse = 4 };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
  struct Methods {
    void *referenceMethods[92];
    BGSScene *(*GetCurrentScene)(const TESObjectREFR *);
  };
  BGSScene *CurrentScene() const {
    return (*reinterpret_cast<const Methods *const *>(this))
        ->GetCurrentScene(this);
  }
};
class AIProcess {
public:
  void SetPickNewIdle(bool);
  bool SetupSpecialIdle(Actor &, DEFAULT_OBJECT, TESIdleForm *, bool,
                        TESObjectREFR *);
  void ClearQueueofGreetings();
};
class Actor : public TESObjectREFR {
public:
  char referenceAndActorData[0x134 - 0x30];
  unsigned : 1;
  unsigned nWeaponState : 3;
  char movementAndAIData[0x2d0 - 0x138];
  unsigned m_uFlags;
  char actorState[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  int GetWeaponState() const { return nWeaponState; }
  void SetCommandState(bool, bool);
  bool ChangeGunState(GUN_STATE);
};
inline Actor *TESObjectREFR::AsActor() {
  return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class PlayerCharacter : public Actor {
public:
  Actor *GetActorDoingPlayerCommand();
  void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE);
  void StartDialogueRotation(TESObjectREFR *, bool);
};
namespace DialogueMenuUtils {
void OpenMenu();
void HideButtons();
} // namespace DialogueMenuUtils
extern PlayerCharacter *DAT_145aa4388;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr && !(apPtr->m_uiRefCount & 0x3ff))
      return HandleType();
    return CreateHandle(apPtr);
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;

class MenuTopicManager;
extern MenuTopicManager *DAT_1458ceb30;
class MenuTopicManager {
  void ClearData();

public:
  char sceneState[0x14];
  ObjectHandle hSpeaker, hLastSpeaker;
  void *pInputLayer;
  float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart,
      fButtonShowTimer;
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV,
      bLeaveMenuOpen, bShowhelpbutton;
  bool bNeedEnterDialogueAction, bAllowInput, b3rdPersonCameraReady,
      bSpeechChallengeAlwaysSucceed, bSpeechChallengeAlwaysFail, overSceneActor,
      bForceCameraRotationonStart;
  bool IsCraftingMenuOpen();
  void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
  void ComputeCenterPoint();
  bool Initialize(TESObjectREFR *apSpeaker, bool abForceGreet,
                  TESTopicInfo *apGreetingInfo,
                  bool abSkipSpeakGreeting) throw();
  void DisableInput() {
    BGSScene *scene = DAT_145aa4388->CurrentScene();
    if (scene)
      scene->flags &= ~0x400u;
    bCanSkip = false;
    DAT_1458ceb30->bShowhelpbutton = false;
    if (bAllowInput)
      DialogueMenuUtils::HideButtons();
    bAllowInput = false;
  }
};
// src: PC_PDB_2019 0x140ca29a0
bool MenuTopicManager::Initialize(TESObjectREFR *apSpeaker, bool abForceGreet,
                                  TESTopicInfo *apGreetingInfo,
                                  bool abSkipSpeakGreeting) throw() {
  NiPointer<TESObjectREFR> spcurrentspeaker;
  ReferenceHandles::GetSmartPointer(hSpeaker, spcurrentspeaker);
  Actor *actor = apSpeaker ? apSpeaker->AsActor() : 0;
  if (!IsCraftingMenuOpen()) {
    if (DAT_145aa4388->GetActorDoingPlayerCommand() &&
        apSpeaker != DAT_145aa4388->GetActorDoingPlayerCommand())
      DAT_145aa4388->GetActorDoingPlayerCommand()->SetCommandState(false,
                                                                   false);
    if (abForceGreet || (actor && actor->TestFlag(12)))
      b3rdPersonCameraReady = true;
    if (actor) {
      if (abForceGreet)
        actor->m_uFlags |= 0x1000;
      else
        actor->m_uFlags &= ~0x1000u;
      actor->pCurrentProcess->SetPickNewIdle(true);
      actor->pCurrentProcess->SetupSpecialIdle(*actor, kDialogueIdle, 0, true,
                                               0);
    }
    if (spcurrentspeaker && spcurrentspeaker.m_pObject != apSpeaker)
      SpeakerShutMenu(spcurrentspeaker.m_pObject,
                      spcurrentspeaker.m_pObject->CurrentScene(), false);
    ClearData();
    hSpeaker = ReferenceHandles::GetHandle(apSpeaker);
    if (apSpeaker && apSpeaker->AsActor())
      bNeedEnterDialogueAction = true;
    fNotInMenuTimer = 0;
    fRestartMenuOnFocus = FLT_MAX;
    if (DAT_145aa4388->GetWeaponState() == 3)
      DAT_145aa4388->ChangeGunState(kLowered);
    DialogueMenuUtils::OpenMenu();
    bMenuOpen = true;
    DAT_145aa4388->pCurrentProcess->ClearQueueofGreetings();
    DAT_145aa4388->SetLastDialogueInput(kNoResponse);
    fNotInMenuTimer = 0;
    fRestartMenuOnFocus = FLT_MAX;
    fMenuStart = 0;
    ComputeCenterPoint();
    DAT_1458ceb30->DisableInput();
    if (bForceCameraRotationonStart)
      DAT_145aa4388->StartDialogueRotation(apSpeaker, true);
    bForceCameraRotationonStart = false;
    return true;
  }
  return false;
}
}   // namespace f4m_140ca29a0

// @f4 0x140ca2c40
namespace f4m_140ca2c40 {
extern unsigned __int64 DAT_1458d0898;
unsigned __int64 FUN_14204ca50();
unsigned char FUN_142042160(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_14204abf0();
unsigned __int64 FUN_14204ac50();
unsigned __int64 FUN_14204b130();
unsigned __int64 FUN_14204beb0();
unsigned __int64 FUN_14204c9f0();

unsigned char FUN_140ca2c40()
{
	unsigned __int64 v0 = DAT_1458d0898;
	unsigned __int64 r0 = FUN_14204ca50();
	unsigned char r1 = FUN_142042160(v0, r0);
	if (!(unsigned char)r1)
	{
	unsigned __int64 v1 = DAT_1458d0898;
	unsigned __int64 r2 = FUN_14204abf0();
	unsigned char r3 = FUN_142042160(v1, r2);
	if (!(unsigned char)r3)
	{
	unsigned __int64 v2 = DAT_1458d0898;
	unsigned __int64 r4 = FUN_14204ac50();
	unsigned char r5 = FUN_142042160(v2, r4);
	if (!(unsigned char)r5)
	{
	unsigned __int64 v3 = DAT_1458d0898;
	unsigned __int64 r6 = FUN_14204b130();
	unsigned char r7 = FUN_142042160(v3, r6);
	if (!(unsigned char)r7)
	{
	unsigned __int64 v4 = DAT_1458d0898;
	unsigned __int64 r8 = FUN_14204beb0();
	unsigned char r9 = FUN_142042160(v4, r8);
	if (!(unsigned char)r9)
	{
	unsigned __int64 v5 = DAT_1458d0898;
	unsigned __int64 r10 = FUN_14204c9f0();
	unsigned char r11 = FUN_142042160(v5, r10);
	if (!(unsigned char)r11)
	{
	return (unsigned char)r11;
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_140ca2c40
