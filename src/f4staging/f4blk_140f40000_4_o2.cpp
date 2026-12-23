// src/f4staging/f4blk_140f40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <float.h>

// @f4 0x140f44040
namespace f4m_140f44040 {
extern int FormatTextBuffer(char*, size_t, const char*, ...);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
extern char DAT_145ad43c0[512];
extern const char* DAT_14379a530[3];
struct Setting {
    virtual ~Setting();
    union { int i; float f; const char* text; } value;
    const char* name;
};
struct SettingNode {
    Setting* item;
    SettingNode* next;
    Setting* find(const char* key) {
        Setting* setting = 0;
        for (SettingNode* node = this; node && (node->next || node->item); node = node->next) {
            setting = node->item;
            if (_stricmp(setting->name, key) == 0)
                break;
            setting = 0;
        }
        return setting;
    }
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool);
extern char DAT_142c4a768;
struct INISettingCollection {
    const void* methods;
    char path[260];
    void* handle;
    SettingNode settings;
    INISettingCollection() : handle(0) {
        path[0] = 0;
        settings.item = 0;
        settings.next = 0;
        methods = &DAT_142c4a768;
    }
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    static INISettingCollection* GetSingleton();
};
extern INISettingCollection* DAT_145edb528;
extern void FUN_140024120();
inline INISettingCollection* INISettingCollection::GetSingleton() {
    if (!DAT_145edb528) DAT_145edb528 = new INISettingCollection;
    return DAT_145edb528;
}
struct ControlGraph {
    float coordinates[20];
    float& x(unsigned i) { return coordinates[static_cast<size_t>(i) * 2]; }
    float& y(unsigned i) { return coordinates[static_cast<size_t>(i) * 2 + 1]; }
};
struct PlayerControls {
    char inputReceiverAndEventSinks[0x44];
    char controlsData[0x4c];
    struct HandlerList {
        void** entries;
        unsigned capacity, allocatorState, size;
    } handlers, heldStateHandlers;
    unsigned topGraphPoint[3];
    ControlGraph graphPoints[3];
    void ResetControlGraph(int graph) {
        if (static_cast<unsigned>(graph) > 2) graph = 0;
        ControlGraph& values = graphPoints[graph];
        topGraphPoint[graph] = 1;
        for (unsigned i = 0; i < 20; ++i)
            values.coordinates[i] = FLT_MAX;
        values.x(0) = values.y(0) = 0.0f;
        values.x(topGraphPoint[graph]) = 1.0f;
        values.y(topGraphPoint[graph]) = 1.0f;
    }
    void LoadControlGraph(int which);
};

// src: reasoned from PlayerControls graph layout and control setting names
void PlayerControls::LoadControlGraph(int which) {
    if (static_cast<unsigned>(which) > 2) which = 0;
    ResetControlGraph(which);
    ControlGraph& points = graphPoints[which];
    FormatTextBuffer(DAT_145ad43c0, 512, "iNum%sGraphSettings:Controls", DAT_14379a530[which]);
    FUN_140024120();
    Setting* count = DAT_145edb528->settings.find(DAT_145ad43c0);
    if (count) topGraphPoint[which] = count->value.i + 1;
    points.x(0) = points.y(0) = 0.0f;
    points.x(topGraphPoint[which]) = 1.0f;
    points.y(topGraphPoint[which]) = 1.0f;
    for (unsigned i = 1; i < topGraphPoint[which]; ++i) {
        FormatTextBuffer(DAT_145ad43c0, 512, "f%sGraphX%u:Controls", DAT_14379a530[which], i);
        Setting* x = INISettingCollection::GetSingleton()->settings.find(DAT_145ad43c0);
        if (x) points.x(i) = x->value.f;
        FormatTextBuffer(DAT_145ad43c0, 512, "f%sGraphY%u:Controls", DAT_14379a530[which], i);
        Setting* y = INISettingCollection::GetSingleton()->settings.find(DAT_145ad43c0);
        if (y) points.y(i) = y->value.f;
    }
}
}   // namespace f4m_140f44040

// @f4 0x140f445b0
namespace f4m_140f445b0 {
struct UIMessageQueue {
    uint8_t unk00[0x1e0];
    uint32_t pending;
};
extern UIMessageQueue* DAT_1458d0898;
struct MenuName;
MenuName* FUN_14204c1b0();
bool FUN_142042160(UIMessageQueue* queue, MenuName* name);

struct PlayerCharacter {
    uint8_t unk00[0x130];
    uint32_t flags130;
    uint32_t flags134;

    bool IsInWorkshop() const { return (flags134 >> 21) & 1; }
};
extern PlayerCharacter* DAT_145aa4388;
bool FUN_140eb32b0(PlayerCharacter* player);
bool FUN_140eb3220(PlayerCharacter* player);

struct ControlMap;
extern ControlMap* DAT_1458ceb28;
bool FUN_14124e7f0(ControlMap* map, uint32_t context);
bool FUN_140d78770();
bool FUN_1409e6e10();

struct TaskQueue {
    bool IsBusy() const { return count != 0; }

    uint8_t unk00[0x30];
    uint32_t count;
};
struct TaskManager {
    uint8_t unk00[0x18];
    TaskQueue* queue;
};
extern TaskManager* DAT_146593be8;

struct GameState {
    uint8_t unk00[0x1a8];
    uint32_t loading;
    uint8_t unk1ac[0x1a];
    bool fading;
    bool saving;
};
extern GameState* DAT_1459d9dd0;

struct PauseMenuCheck {
    bool FUN_140f445b0();

    uint8_t unk00[0x251];
    bool checkMenu;
};

// True when the menu may open now.
bool PauseMenuCheck::FUN_140f445b0() {
    UIMessageQueue* queue = DAT_1458d0898;
    if (queue->pending > 0) {
        return false;
    }
    if (checkMenu && !FUN_142042160(queue, FUN_14204c1b0())) {
        return false;
    }
    if (FUN_140eb32b0(DAT_145aa4388)) {
        return false;
    }
    if (FUN_140eb3220(DAT_145aa4388)) {
        return false;
    }
    if (DAT_145aa4388->IsInWorkshop() && !FUN_14124e7f0(DAT_1458ceb28, 3)) {
        return false;
    }
    if (DAT_145aa4388->flags130 & 0x1e0000) {
        return false;
    }
    if (FUN_140d78770()) {
        return false;
    }
    TaskQueue* tasks = DAT_146593be8->queue;
    bool busy = tasks ? tasks->IsBusy() : false;
    if (busy) {
        return false;
    }
    if (FUN_1409e6e10()) {
        return false;
    }
    GameState* state = DAT_1459d9dd0;
    if (state->fading || state->saving || state->loading) {
        return false;
    }
    return true;
}
}   // namespace f4m_140f445b0
