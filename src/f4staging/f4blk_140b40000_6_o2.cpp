// src/f4staging/f4blk_140b40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b46030
namespace f4m_140b46030 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b46030(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b46030

// @f4 0x140b46080
namespace f4m_140b46080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b46080(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b46080

// @f4 0x140b460d0
namespace f4m_140b460d0 {
// Builds the Creation Club menu: loads its movie, finds the panel clips it drives and
// registers each of them for the menu's shared panel updates.

extern const void* const DAT_142d1ef28[];   // CreationClubMenu vtable  src: RTTI
extern const void* const DAT_142d1efd8[];   // its input-user vtable
extern const void* const DAT_142d1f028[];   // its event-sink vtable

// The value a menu keeps for its root ActionScript object.
struct MenuRootObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// The object owning the event source the menu listens to.
struct MenuEventSourceOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* eventSource;   // 0x18
};

// The array of panel clips the menu updates together (a BSTArray of pointers).
struct MenuPanelArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Push(void* panel)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, 8);
        void** slot = (void**)allocator.data + index;
        if (slot)
            *slot = panel;
    }
};

// A base-class part of the menu: its vtable pointer and the field after it.
struct MenuVtablePart
{
    const void* const* vtable;   // 0x00
    void* unk08;
};

// The event-sink base part of the menu.
struct MenuEventSinkPart
{
    const void* const* vtable;   // 0x00
};

// The menu's layout as this constructor writes it.
struct CreationClubMenuLayout
{
    const void* const* vtable;            // 0x00
    void* unk08;
    MenuVtablePart inputUser;             // 0x10
    MenuRootObject menuObject;            // 0x20
    void* uiMovie;                        // 0x40
    void* unk48;
    void* unk50;
    uint32_t menuFlags;                   // 0x58
    uint32_t unk5c;
    uint32_t unk60;
    uint8_t depthPriority;                // 0x64
    uint32_t inputContext;                // 0x68
    MenuPanelArray panels;                // 0x70
    void* buttonHintBar;                  // 0x88
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    MenuEventSinkPart eventSink;          // 0xe0
    void* header;                         // 0xe8
    void* wallet;                         // 0xf0
    void* categoryList;                   // 0xf8
    void* details;                        // 0x100
    void* buttons;                        // 0x108
};

extern void* DAT_1459da210;
extern uint8_t DAT_145a675b8;
extern MenuEventSourceOwner* DAT_1458d0898;
extern float DAT_14377e8e0;
extern float DAT_14377e8f8;
extern void* DAT_1458de410;
extern void* DAT_1458d0ac8;
extern char DAT_143848c20;

void FUN_140b324e0(CreationClubMenuLayout* menu);
void FUN_141b285a0(void* manager, int flags);
void FUN_1405d12a0(void* source, void* sink);
bool FUN_142110ad0(void* scaleformManager, CreationClubMenuLayout* menu, void** movie, const char* fileName, const char* rootPath, int scaleMode, float backgroundAlpha);
void FUN_140b100c0(void** out, void* movie, const char* path);
void FUN_140b597b0(void** out, MenuRootObject* root, const char* name);
void FUN_140b59870(void** out, MenuRootObject* root, const char* name);
void FUN_140b59930(void** out, MenuRootObject* root, const char* name);
void FUN_140b599f0(void** out, MenuRootObject* root, const char* name);
void FUN_140b326d0(CreationClubMenuLayout* menu, void* buttonHintBar, const char* name, int count);
void FUN_1420f1de0(void* clip, const void* key, float value);
void* FUN_14204acb0();
void FUN_14204cb90(void* manager, void* message, int type);

CreationClubMenuLayout* FUN_140b460d0(CreationClubMenuLayout* menu)
{
    FUN_140b324e0(menu);
    menu->vtable = DAT_142d1ef28;
    MenuVtablePart* inputUser = &menu->inputUser;
    inputUser->vtable = DAT_142d1efd8;
    MenuEventSinkPart* eventSink = &menu->eventSink;
    eventSink->vtable = DAT_142d1f028;
    menu->header = 0;
    menu->wallet = 0;
    menu->categoryList = 0;
    menu->details = 0;
    menu->buttons = 0;
    menu->inputContext = 0x18;
    FUN_141b285a0(DAT_1459da210, 0x20);
    menu->menuFlags |= 0x8008409;
    menu->depthPriority = 14;
    DAT_145a675b8 = DAT_145a675b8 ? DAT_145a675b8 : 1;
    FUN_1405d12a0(&DAT_1458d0898->eventSource, &menu->eventSink);

    if (DAT_14377e8e0 > 60.0f)
        DAT_14377e8e0 = 60.0f;
    else if (!(DAT_14377e8e0 >= 5.0f))
        DAT_14377e8e0 = 5.0f;
    if (DAT_14377e8f8 > 300.0f)
        DAT_14377e8f8 = 300.0f;
    else if (!(DAT_14377e8f8 >= 0.0f))
        DAT_14377e8f8 = 0.0f;

    if (FUN_142110ad0(DAT_1458de410, menu, &menu->uiMovie, "Main_CreationClub", "root1.CreationClub_mc", 1, 0.0f))
    {
        FUN_140b100c0(&menu->buttonHintBar, menu->uiMovie, "root1.CreationClub_mc");
        FUN_140b597b0(&menu->header, &menu->menuObject, "Header_mc");
        menu->panels.Push(menu->header);
        FUN_140b597b0(&menu->wallet, &menu->menuObject, "Wallet_mc");
        menu->panels.Push(menu->wallet);
        FUN_140b59870(&menu->categoryList, &menu->menuObject, "CategoryList_mc");
        menu->panels.Push(menu->categoryList);
        FUN_140b59930(&menu->details, &menu->menuObject, "Details_mc");
        menu->panels.Push(menu->details);
        FUN_140b599f0(&menu->buttons, &menu->menuObject, "CCButtons_mc");
        menu->panels.Push(menu->buttons);
        FUN_140b326d0(menu, menu->buttonHintBar, "ButtonHintBar_mc", 3);
        FUN_1420f1de0(menu->header, &DAT_143848c20, 1.0f);
        FUN_1420f1de0(menu->wallet, &DAT_143848c20, 1.0f);
        FUN_1420f1de0(menu->categoryList, &DAT_143848c20, 1.0f);
        FUN_1420f1de0(menu->details, &DAT_143848c20, 1.0f);
        FUN_1420f1de0(menu->buttons, &DAT_143848c20, 1.0f);
    }
    else
    {
        void* messageQueue = DAT_1458d0ac8;
        FUN_14204cb90(messageQueue, FUN_14204acb0(), 3);
    }
    return menu;
}
}   // namespace f4m_140b460d0

// @f4 0x140b464e0
namespace f4m_140b464e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    Object7* me8; // +0xe8
    Object6* mf0; // +0xf0
    Object5* mf8; // +0xf8
    Object4* m100; // +0x100
    Object3* m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

extern Object2* DAT_1458d0898;
extern int DAT_145a67608;
extern unsigned char DAT_142cb9d28[];
extern unsigned char DAT_142d1ef28[];
extern unsigned char DAT_142d1efd8[];
extern unsigned char DAT_142d1f028[];
extern unsigned char DAT_145a675b5;
extern void* DAT_1459da210;
extern void* DAT_145a67600;
extern void* DAT_145a67610;
void* FUN_1405d3ad0(void*, void*);
void FUN_140b325a0(void*);
void* FUN_140b553f0();
void* FUN_140b55610();
void* FUN_140b55740();
void* FUN_141b28690(void*, int);
void* FUN_1420b1d20(void*, void*, int, const char*, __int64, __int64, unsigned char);

void FUN_140b464e0(Object* apArg1)
{
    apArg1->m0 = DAT_142d1ef28;
    apArg1->m10 = DAT_142d1efd8;
    apArg1->me0 = DAT_142d1f028;
    FUN_1405d3ad0(&DAT_1458d0898->m18, &apArg1->me0);
    FUN_141b28690(DAT_1459da210, 0x20);
    if (DAT_145a675b5 == 0)
    {
        FUN_1420b1d20(DAT_145a67600, DAT_145a67610, 0, "onConfirmCloseManager", 0, 0, ((DAT_145a67608 & 0x8f) == 0xa));
        FUN_140b553f0();
        FUN_140b55610();
        FUN_140b55740();
    }
    DAT_145a675b5 = 0;
    if (apArg1->m108 != 0)
    {
        apArg1->m108->vf0(1);
    }
    if (apArg1->m100 != 0)
    {
        apArg1->m100->vf0(1);
    }
    if (apArg1->mf8 != 0)
    {
        apArg1->mf8->vf0(1);
    }
    if (apArg1->mf0 != 0)
    {
        apArg1->mf0->vf0(1);
    }
    if (apArg1->me8 != 0)
    {
        apArg1->me8->vf0(1);
    }
    apArg1->me0 = DAT_142cb9d28;
    FUN_140b325a0(apArg1);
}
}   // namespace f4m_140b464e0

// @f4 0x140b46630
namespace f4m_140b46630 {
// Registers the menu's ActionScript callbacks; the index is what the callback dispatcher receives.
struct CreationClubMenu
{
    void FUN_142110390(const char* name, uint32_t index);
    void FUN_140b46630();
};

void CreationClubMenu::FUN_140b46630()
{
    FUN_142110390("InitCreationClub", 0);
    FUN_142110390("confirmCloseManager", 1);
    FUN_142110390("attemptCloseManager", 2);
    FUN_142110390("startEditText", 3);
    FUN_142110390("endEditText", 4);
    FUN_142110390("onLoginScreenOpen", 5);
    FUN_142110390("onLoginScreenClose", 6);
    FUN_142110390("attemptLogin", 7);
    FUN_142110390("PopulateEULA", 8);
    FUN_142110390("AcceptLegalDoc", 9);
    FUN_142110390("createQuickAccount", 10);
    FUN_142110390("EnterDetailsScreen", 11);
    FUN_142110390("EnterCreditsScreen", 12);
    FUN_142110390("PurchaseMod", 13);
    FUN_142110390("PlayCancelSound", 14);
    FUN_142110390("PlayOKSound", 15);
    FUN_142110390("PlayFocusSound", 16);
    FUN_142110390("PlayTabLeftSound", 17);
    FUN_142110390("PlayTabRightSound", 18);
    FUN_142110390("PlayPopupSound", 19);
    FUN_142110390("LoadThumbnail", 20);
    FUN_142110390("UnregisterImage", 21);
    FUN_142110390("onDisplayImage", 22);
    FUN_142110390("DownloadCreation", 23);
}
}   // namespace f4m_140b46630

// @f4 0x140b46d10
namespace f4m_140b46d10 {
extern "C" void FUN_140b46e20(void* self, float xmm1, float xmm2);

struct FUN_140b46d10_Struct {
    uint8_t unk00[0x24];
    uint32_t unk24;
    uint8_t unk28[0x08];
    uint32_t unk30;
    uint8_t unk34[0x04];
    float unk38;
    float unk3c;
};

extern "C" void FUN_140b46d10(void* self, FUN_140b46d10_Struct* obj)
{
    if (obj->unk30 == 0xC) {
        float f1 = obj->unk38;
        float f2 = obj->unk3c;
        FUN_140b46e20(reinterpret_cast<uint8_t*>(self) - 0x10, f1, f2);
    }
    obj->unk24 = 2;
}
}   // namespace f4m_140b46d10

// @f4 0x140b46d60
namespace f4m_140b46d60 {
struct CreationClubMenu;
extern unsigned int DAT_145a67608;

void FUN_14210eed0(CreationClubMenu* menu, float elapsed, unsigned int time);
void FUN_140b559b0();
void FUN_140b56b80();
void FUN_140b50190();

void FUN_140b46d60(CreationClubMenu* menu, float elapsed, unsigned int time) {
    FUN_14210eed0(menu, elapsed, time);
    const unsigned int kUpdateState = 10;
    const unsigned int kStateMask = 0x8F;
    const unsigned int state = DAT_145a67608 & kStateMask;
    if (state == kUpdateState) {
        FUN_140b559b0();
        FUN_140b56b80();
        FUN_140b50190();
    }
}
}   // namespace f4m_140b46d60

// @f4 0x140b46da0
namespace f4m_140b46da0 {
extern "C" uint32_t DAT_145a67608;
extern "C" void FUN_140b559b0();
extern "C" void FUN_140b56b80();
extern "C" void FUN_140b50190();

// src: reasoned name
void FUN_140b46da0()
{
    if ((DAT_145a67608 & 0x8f) == 0xa)
    {
        FUN_140b559b0();
        FUN_140b56b80();
        FUN_140b50190();
    }
}
}   // namespace f4m_140b46da0

// @f4 0x140b46de0
namespace f4m_140b46de0 {
// src: reasoned name

void FUN_140b4f630();
void* FUN_140b55800();

void* FUN_140b46de0()
{
    FUN_140b4f630();
    return FUN_140b55800();
}
}   // namespace f4m_140b46de0

// @f4 0x140b46e00
namespace f4m_140b46e00 {
// src: reasoned name

void FUN_140b4f630();
void* FUN_140b55800();

void* FUN_140b46e00()
{
    FUN_140b4f630();
    return FUN_140b55800();
}
}   // namespace f4m_140b46e00

// @f4 0x140b46f30
namespace f4m_140b46f30 {
char* FUN_14204ab30();
void FUN_140b50010(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b46f30(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 - 0xA0));
    if (value1 != 0) {
        char* result2 = FUN_14204ab30();
        char* value3 = *reinterpret_cast<char**>(result2);
        char* value4 = *reinterpret_cast<char**>(arg1);
        if (value4 == value3) {
            uint8_t value5 = *reinterpret_cast<uint8_t*>((arg1 + 0x8));
            if (value5 == 0) {
                FUN_140b50010(value3);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140b46f30

// @f4 0x140b46f70
namespace f4m_140b46f70 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

uint8_t* FUN_140b47350(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_flip

// stbi__start_mem: reads from a memory buffer.
inline void StartMem(stbi__context* s, const uint8_t* buffer, int len)
{
    s->io.read = 0;
    s->read_from_callbacks = 0;
    s->img_buffer = s->img_buffer_original = (uint8_t*)buffer;
    s->img_buffer_end = (uint8_t*)buffer + len;
}

// stbi_load_from_memory
uint8_t* FUN_140b46f70(const uint8_t* buffer, int len, int* x, int* y, int* comp, int req_comp)
{
    stbi__context s;
    StartMem(&s, buffer, len);
    return FUN_140b47350(&s, x, y, comp, req_comp);
}
}   // namespace f4m_140b46f70

// @f4 0x140b46fe0
namespace f4m_140b46fe0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// stbi_image_free: releases an image returned by the loader (STBI_FREE is the game heap).  src: stb_image (public domain library)
void FUN_140b46fe0(void* retval_from_stbi_load)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, retval_from_stbi_load, false);
}
}   // namespace f4m_140b46fe0
