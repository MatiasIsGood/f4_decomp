// src/f4staging/f4blk_140b90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b935c0
namespace f4m_140b935c0 {
// Pipboy menu message handler: opens on the first page, reacts to button
// and input-mode messages, and maps cursor events onto the Pipboy screen
// (world model or first-person) before passing them on.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextScope() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const char* data;
};

struct Key
{
    const char* data;
};

struct MouseEvent
{
    uint32_t type;               // 00
    uint32_t buttons;
    float    x;                  // 08
    float    y;                  // 0C
};

struct MessageData
{
    void*       vtable;
    void*       sender;
    uint64_t    parameter;
    MouseEvent* event;           // 18
    Key         name;            // 20
    bool        enabled;         // 28
};

struct Message
{
    virtual ~Message();
    virtual void         Reset();
    virtual MessageData* Data();

    Key     name;                // 08
    int32_t type;                // 10
};

struct GFxValue;
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        uint32_t uValue;
        double   nValue;
        void*    pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
};

struct Viewport
{
    int32_t  bufferWidth;        // 00
    int32_t  bufferHeight;       // 04
    int32_t  left;               // 08
    int32_t  top;                // 0C
    int32_t  width;              // 10
    int32_t  height;             // 14
    int32_t  scissorLeft;        // 18
    int32_t  scissorTop;         // 1C
    int32_t  scissorWidth;       // 20
    int32_t  scissorHeight;      // 24
    uint32_t flags;              // 28
    float    scale;              // 2C
    float    aspectRatio;        // 30

    Viewport()
    {
        bufferWidth = 0;
        bufferHeight = 0;
        left = top = 0;
        width = height = 1;
        scissorLeft = scissorTop = scissorWidth = scissorHeight = 0;
        flags = 0;
        scale = aspectRatio = 1.0f;
    }
};

struct Movie
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void GetViewport(Viewport* out);
};

struct InputMode
{
    virtual ~InputMode();
    virtual void Enter();
    virtual void Leave();
    virtual bool Active();
};

struct Player
{
    void* Root(bool firstPerson)
    {
        typedef void* (*RootFn)(Player*, bool);
        return ((RootFn)vtable[0x8b])(this, firstPerson);
    }

    void** vtable;
};

struct Camera
{
    uint8_t pad000[0x140];
    void*   node;                // 140
};

struct ScreenModel
{
    uint8_t pad000[0x1b0];
    void*   node;                // 1B0
};

struct MenuManager
{
    uint8_t pad00[0x40];
    Key     topics;              // 40
    uint8_t pad48[0x17c];
    bool    locked;              // 1C4
};

struct Menu
{
    uint8_t  pad00[0x40];
    Movie*   movie;              // 40
    Key      name;               // 48
    uint64_t unk50;
    uint32_t flags;              // 58
    uint8_t  pad5C[0x94];
    GFxValue root;               // F0
    uint8_t  pad110[0x50];
    uint8_t  tabs;               // 160
};

extern uint32_t DAT_145a68260;
extern uint32_t DAT_145a68268[];
extern MenuManager* DAT_1459d9dd0;
extern void* DAT_145a5f668;
extern void* DAT_1459da210;
extern Player* DAT_145aa4388;
extern Camera* DAT_145aa4358;
extern void* DAT_145a601b0;
extern float DAT_1438c9570;
extern float DAT_1438c9588;
extern float DAT_1438ca110;
extern float DAT_1438ca128;

void     FUN_1412c0b80();
uint32_t FUN_140b8e9b0(void* tabs, uint32_t mask);
void     FUN_140b95ca0(Menu* menu, uint32_t page);
void     FUN_140b95a30(Menu* menu);
void*    FUN_14204b670();
void     FUN_14204fb60(void* target, uint32_t kind, bool enable);
Key*     FUN_14204aa70();
void     FUN_140c1fa60(MenuManager* manager, bool enable);
Key*     FUN_14204bbb0();
Key*     FUN_14204c5d0();
void     FUN_140b95e70(Menu* menu);
Key*     FUN_140158810();
Key*     FUN_141b41ed0(Key* target, Key* source);
void     FUN_14128b720(Key* list, Key* name);
void     FUN_14128b670(Key* list, Key* name);
Key*     FUN_140c20120(MenuManager* manager);
void     FUN_140b96070(Menu* menu);
void     FUN_140b8eed0(void* tabs);
bool     FUN_140b959f0(Menu* menu);
bool     FUN_141b2bf40(void* modes);
bool     FUN_1409cc980(Player* player);
void**   FUN_14127ac70(void* world);
ScreenModel* FUN_140ae5ca0(Key* name);
void*    FUN_141c93980(void* root, const BSFixedString& name, bool recurse, bool exact);
void     FUN_1412c1820(void* screen);
bool     FUN_1412c1830(void* node, bool firstPerson, float horizontal, float vertical);
void     FUN_1412c1780(float* x, float* y);
void     FUN_1412c17d0(float* left, float* top);
uint32_t FUN_14210ee50(Menu* menu, Message* message);
InputMode* FUN_141b2bfd0(void* modes);
void     FUN_141b285a0(void* audio, uint32_t id);
void     FUN_141b28690(void* audio, uint32_t id);
void     FUN_140b958d0(Menu* menu);

uint32_t FUN_140b935c0(Menu* menu, Message* message)
{
    ContextScope context(66);
    uint32_t result = 2;
    switch (message->type) {
    case 1:
        FUN_1412c0b80();
        if (message->Data() && message->Data()->enabled) {
            DAT_145a68260 = 1;
            DAT_145a68268[DAT_145a68260] = FUN_140b8e9b0(&menu->tabs, 512);
            menu->root.SetMember("CurrentPage", GFxValue(DAT_145a68260));
            menu->root.SetMember("CurrentTab", GFxValue(DAT_145a68268[DAT_145a68260]));
            FUN_140b95ca0(menu, DAT_145a68260);
            FUN_140b95a30(menu);
        }
        break;
    case 3:
        if (message->Data() && message->Data()->enabled) {
            FUN_14204fb60(FUN_14204b670(), 3, true);
        } else if (message->Data() && message->Data()->name.data == FUN_14204aa70()->data) {
            FUN_14204fb60(FUN_14204b670(), 3, true);
            FUN_140c1fa60(DAT_1459d9dd0, true);
        } else {
            FUN_140c1fa60(DAT_1459d9dd0, false);
            result = 1;
        }
        break;
    case 0:
        if (message->Data()) {
            MessageData* data = message->Data();
            if (data) {
                if (data->name.data == FUN_14204bbb0()->data) {
                    FUN_140b95e70(menu);
                } else if (data->name.data == FUN_14204c5d0()->data) {
                    if (data->enabled) {
                        FUN_141b41ed0(&menu->name, FUN_140158810());
                        MenuManager* manager = DAT_1459d9dd0;
                        FUN_14128b720(&manager->topics, FUN_14204c5d0());
                    } else {
                        FUN_141b41ed0(&menu->name, FUN_140c20120(DAT_1459d9dd0));
                        MenuManager* manager = DAT_1459d9dd0;
                        FUN_14128b670(&manager->topics, FUN_14204c5d0());
                    }
                }
            }
        } else {
            FUN_140b96070(menu);
        }
        break;
    case 7:
        if (message->Data())
            FUN_140b8eed0(&menu->tabs);
        break;
    case 5: {
        if (!FUN_140b959f0(menu) || DAT_1459d9dd0->locked) {
            result = 0;
            break;
        }
        if (FUN_141b2bf40(DAT_145a5f668))
            goto forwardMessage;
        MouseEvent* event = message->Data()->event;
        if (event->type - 1 > 3)
            goto forwardMessage;
        void* root;
        void* node = 0;
        float horizontal;
        float vertical;
        bool firstPerson = false;
        if (!FUN_1409cc980(DAT_145aa4388)) {
            root = DAT_145aa4388->Root(true);
            node = DAT_145aa4358->node;
            horizontal = DAT_1438c9570;
            vertical = DAT_1438c9588;
            firstPerson = true;
        } else {
            root = *FUN_14127ac70(DAT_145a601b0);
            ScreenModel* model = FUN_140ae5ca0(&menu->name);
            if (model)
                node = model->node;
            horizontal = DAT_1438ca110;
            vertical = DAT_1438ca128;
        }
        void* screen = FUN_141c93980(root, BSFixedString("Screen:0"), true, true);
        if (screen && node) {
            FUN_1412c1820(screen);
            if (FUN_1412c1830(node, firstPerson, horizontal, vertical)) {
                float x;
                float y;
                float left;
                float top;
                FUN_1412c1780(&x, &y);
                FUN_1412c17d0(&left, &top);
                Viewport view;
                menu->movie->GetViewport(&view);
                event->x = (left + x) * view.bufferWidth;
                event->y = (top + y) * view.bufferHeight;
                FUN_14210ee50(menu, message);
            } else if (event->type == 3) {
                event->x = 1.17549435e-38f;
                event->y = 1.17549435e-38f;
                FUN_14210ee50(menu, message);
            }
        }
        result = 0;
        break;
    }
    case 11:
        if (FUN_141b2bf40(DAT_145a5f668) && FUN_141b2bfd0(DAT_145a5f668)->Active()) {
            menu->flags |= 0x10000;
            if (DAT_145a68260 == 3)
                FUN_141b285a0(DAT_1459da210, 5);
        } else {
            FUN_141b28690(DAT_1459da210, 5);
            menu->flags &= ~0x10000u;
        }
        FUN_140b958d0(menu);
    default:
    forwardMessage:
        result = FUN_14210ee50(menu, message);
    }
    return result;
}
}   // namespace f4m_140b935c0
