// src/f4staging/f4blk_1421a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1421ad0a0
namespace f4m_1421ad0a0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421ad0a0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ad0a0

// @f4 0x1421ad0e0
namespace f4m_1421ad0e0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421ad0e0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ad0e0

// @f4 0x1421ad130
namespace f4m_1421ad130 {
// src: PC_PDB_2019 0x1421ad130

struct Entry
{
    unsigned int ui0;       // +0
    unsigned short us4;     // +4
    char cPad0[2];
    unsigned int ui8;       // +8
    unsigned char ucC;      // +0xC
    unsigned char ucD;      // +0xD
    char cPad1[2];
};

class Reader
{
public:
    Entry m_aEntries[0x64];    // 0x0
    char cPad0[4];             // 0x640
    unsigned int uiIndex;      // 0x644
    unsigned int uiCount;      // 0x648

    bool ReadEntry(unsigned short* pusVal4, unsigned char* pucValC, unsigned int* puiVal0,
                   unsigned int* puiVal8, unsigned char* pucValD);
};

bool Reader::ReadEntry(unsigned short* pusVal4, unsigned char* pucValC, unsigned int* puiVal0,
                       unsigned int* puiVal8, unsigned char* pucValD)
{
    if (this->uiCount > 0)
    {
    *pusVal4 = this->m_aEntries[this->uiIndex].us4;
    *pucValC = this->m_aEntries[this->uiIndex].ucC;
    *puiVal0 = this->m_aEntries[this->uiIndex].ui0;
    *puiVal8 = this->m_aEntries[this->uiIndex].ui8;

    if (pucValD)
        *pucValD = this->m_aEntries[this->uiIndex].ucD;

    this->uiIndex++;
    this->uiIndex = (this->uiIndex >= 0x64) ? 0 : this->uiIndex;
    this->uiCount--;

    return true;
    }

    return false;
}
}   // namespace f4m_1421ad130

// @f4 0x1421ad1d0
namespace f4m_1421ad1d0 {
namespace Scaleform {

class KeyModifiers_1421ad1d0
{
public:
    enum
    {
        Key_ShiftPressed = 0x01,
        Key_CtrlPressed = 0x02,
        Key_AltPressed = 0x04,
        Key_CapsToggled = 0x08,
        Key_NumToggled = 0x10,
        Key_ScrollToggled = 0x20
    };

    unsigned char States;

    KeyModifiers_1421ad1d0() : States(0) {}

    void SetShiftPressed(bool v = true) { if (v) States |= Key_ShiftPressed; else States &= ~Key_ShiftPressed; }
    void SetCtrlPressed(bool v = true) { if (v) States |= Key_CtrlPressed; else States &= ~Key_CtrlPressed; }
    void SetAltPressed(bool v = true) { if (v) States |= Key_AltPressed; else States &= ~Key_AltPressed; }
    void SetCapsToggled(bool v = true) { if (v) States |= Key_CapsToggled; else States &= ~Key_CapsToggled; }
    void SetNumToggled(bool v = true) { if (v) States |= Key_NumToggled; else States &= ~Key_NumToggled; }
    void SetScrollToggled(bool v = true) { if (v) States |= Key_ScrollToggled; else States &= ~Key_ScrollToggled; }
};

namespace GFx {

class KeyboardState_1421ad1d0
{
public:
    unsigned char Pad_1421ad1d0[0x664];
    unsigned char KeyboardIndex;
    unsigned char Keymap[29];
    bool Toggled[3];

    bool IsKeyDown(unsigned code) const
    {
        return (Keymap[code >> 3] & (1 << (code & 7))) != 0;
    }

    KeyModifiers_1421ad1d0 GetKeyModifiers() const;
};

// src: PC_PDB_2019 0x1421ad1d0
KeyModifiers_1421ad1d0 KeyboardState_1421ad1d0::GetKeyModifiers() const
{
    KeyModifiers_1421ad1d0 mods;
    mods.SetAltPressed(IsKeyDown(18));
    mods.SetCtrlPressed(IsKeyDown(17));
    mods.SetShiftPressed(IsKeyDown(16));
    mods.SetNumToggled(Toggled[0]);
    mods.SetCapsToggled(Toggled[1]);
    mods.SetScrollToggled(Toggled[2]);
    return mods;
}

}
}
}   // namespace f4m_1421ad1d0

// @f4 0x1421ad240
namespace f4m_1421ad240 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1421ad130(void*);

void FUN_1421ad240(Object* apArg1)
{
    FUN_1421ad130(&apArg1->m18);
}
}   // namespace f4m_1421ad240

// @f4 0x1421ad250
namespace f4m_1421ad250 {
namespace Scaleform { namespace GFx {
class KeyboardState {
public:
    enum { KeysCount = 229 };
    bool IsKeyDown(int code) const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint32_t unk660;
    uint8_t unk664;
    uint8_t Keymap[(KeysCount + 7) / 8];   // 665
};
}}

// src: PC_PDB_2019 0x1421ad250
bool Scaleform::GFx::KeyboardState::IsKeyDown(int code) const {
    if (code < 0 || code >= KeysCount)
        return false;
    int byteIndex = code >> 3;
    int bitIndex = code - (byteIndex << 3);
    uint8_t mask = static_cast<uint8_t>(1 << bitIndex);
    return (Keymap[byteIndex] & mask) ? true : false;
}
}   // namespace f4m_1421ad250

// @f4 0x1421ad290
namespace f4m_1421ad290 {
struct SettingsObject_1421ad290
{
    uint8_t unk000[0x682];
    uint8_t field682;   
    uint8_t field683;   
    uint8_t field684;   
};

uint8_t FUN_1421ad290(SettingsObject_1421ad290* object, int id)
{
    switch (id)
    {
    case 0x14:
        return object->field683;
    case 0x90:
        return object->field682;
    case 0x91:
        return object->field684;
    default:
        return 0;
    }
}
}   // namespace f4m_1421ad290

// @f4 0x1421ad2c0
namespace f4m_1421ad2c0 {
namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace GFx
    {
        class InteractiveObject;

        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80
            };

            uint32_t Id;
            uint32_t WcharCode;
            uint32_t KeyCode;
            uint32_t TouchID;
            uint8_t  RollOverCnt;
            char     KeyboardIndex;
            uint8_t  KeysState;
            char     MouseWheelDelta;
        };

        class KeyboardState : public RefCountImplCore
        {
        public:
            class IListener
            {
            public:
                virtual ~IListener() {}
                virtual void OnKeyDown(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
                virtual void OnKeyUp(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
            };

            void NotifyListeners(InteractiveObject* pmovie, const EventId& evt, int keyMask) const;

            IListener* pListener;
        };

        // src: PC_PDB_2019 0x1421ad2c0
        void KeyboardState::NotifyListeners(InteractiveObject* pmovie, const EventId& evt, int keyMask) const
        {
            if (pListener)
            {
                if (evt.Id == EventId::Event_KeyDown)
                    pListener->OnKeyDown(pmovie, evt, keyMask);
                else if (evt.Id == EventId::Event_KeyUp)
                    pListener->OnKeyUp(pmovie, evt, keyMask);
            }
        }
    }
}
}   // namespace f4m_1421ad2c0

// @f4 0x1421ad2f0
namespace f4m_1421ad2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x640];
    unsigned int m640; // +0x640
    uint8_t pad644[0x4];
    unsigned int m648; // +0x648
};


void FUN_1421ad2f0(Object* apArg1, unsigned short apArg2, unsigned char apArg3, int apArg4, int apArg5, unsigned char apArg6)
{
    if (apArg1->m648 < 0x64)
    {
        (*(unsigned short*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0x4)) = apArg2;
        (*(unsigned char*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0xc)) = apArg3;
        (*(int*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8)) = apArg4;
        (*(int*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0x8)) = apArg5;
        (*(unsigned char*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0xd)) = apArg6;
        ++apArg1->m640;
        int value2 = (apArg1->m640 >= 0x64 ? 0 : apArg1->m640);
        ++apArg1->m648;
        apArg1->m640 = value2;
    }
}
}   // namespace f4m_1421ad2f0

// @f4 0x1421ad380
namespace f4m_1421ad380 {
struct Object;

struct Object
{
    uint8_t pad0[0x640];
    void* m640; // +0x640
    int m648; // +0x648
};

void FUN_142936d38(Object*, int, int);

void FUN_1421ad380(Object* apArg1)
{
    apArg1->m640 = 0;
    apArg1->m648 = 0;
    FUN_142936d38(apArg1, 0, 0x640);
}
}   // namespace f4m_1421ad380

// @f4 0x1421ad3a0
namespace f4m_1421ad3a0 {
namespace Scaleform
{

// Intrusive reference-counted base: vfptr at 0x00, the count at 0x08.
class RefCountBase
{
public:
    virtual ~RefCountBase();

    unsigned int RefCount;      // 08
};

struct KeyModifiers
{
    unsigned char States;
};

namespace GFx
{

class EventId;
class InteractiveObject;

class KeyboardState : public RefCountBase
{
public:
    class IListener
    {
    public:
        virtual ~IListener();

        virtual void OnKeyDown(InteractiveObject* movie, const EventId& eventId, int keyMask) = 0;
        virtual void OnKeyUp(InteractiveObject* movie, const EventId& eventId, int keyMask) = 0;
        virtual void Update(const EventId& eventId) = 0;
    };

    // Ring buffer of the key strokes that the movie has not consumed yet.
    struct KeyQueue
    {
        enum { KeyQueueSize = 100 };

        struct KeyRecord
        {
            unsigned int wcharCode;     // 00
            short code;                 // 04
            int event;                  // 08  Event::EventType
            unsigned char ascii;        // 0c
            KeyModifiers keyMods;       // 0d
        };

        void ResetState()
        {
            PutIdx = 0;
            GetIdx = 0;
            Count = 0;
            memset(Buffer, 0, sizeof(Buffer));
        }

        KeyRecord Buffer[KeyQueueSize];     // 000
        unsigned int PutIdx;                // 640
        unsigned int GetIdx;                // 644
        unsigned int Count;                 // 648
    };

    void ResetState();

    IListener* pListener;           // 10
    KeyQueue KeyQueue;              // 18
    unsigned char KeyboardIndex;    // 664
    unsigned char Keymap[29];       // 665, one bit per key code
    bool Toggled[3];                // 682
};

// src: PC_PDB_2019 0x1421ad3a0
void KeyboardState::ResetState()
{
    KeyQueue.ResetState();
    memset(Keymap, 0, sizeof(Keymap));
    memset(Toggled, 0, sizeof(Toggled));
}

}
}
}   // namespace f4m_1421ad3a0

// @f4 0x1421ad4b0
namespace f4m_1421ad4b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
class KeyModifiers
{
public:
    uint8_t unknown000;
};
}

namespace Scaleform { namespace GFx { namespace Event {
enum EventType
{
    EventType_KeyDown = 5
};
}}}

namespace Scaleform { namespace GFx {

class KeyboardState
{
public:
    class KeyQueue
    {
    public:
        void Put(short, unsigned char, unsigned long, Scaleform::GFx::Event::EventType, Scaleform::KeyModifiers);

    private:
        uint8_t unknown000[0x10];
    };

    void FUN_1421ad4b0(int, unsigned char, Scaleform::KeyModifiers, bool);

private:
    uint8_t unknown000[0x18];
    KeyQueue queue;
    uint8_t unknown028[0x63d];
    uint8_t keyDown[0xe5];
};

}}

void Scaleform::GFx::KeyboardState::FUN_1421ad4b0(int key, unsigned char character, Scaleform::KeyModifiers modifiers, bool down)
{
    if ((unsigned int)key > 0xe4)
        return;
    int byteIndex = key >> 3;
    keyDown[byteIndex] |= (uint8_t)(1 << (key - (byteIndex << 3)));
    if (down)
        queue.Put((short)key, character, 0, Scaleform::GFx::Event::EventType_KeyDown, modifiers);
}
}   // namespace f4m_1421ad4b0

// @f4 0x1421ad510
namespace f4m_1421ad510 {
struct Object_1421ad510
{
    uint8_t unk000[0x682];   
    uint8_t field682;        
    uint8_t field683;        
    uint8_t field684;        
};

void FUN_1421ad510(Object_1421ad510* object, int type, uint8_t value)
{
    switch (type)
    {
    case 0x14:
        object->field683 = value;
        break;
    case 0x90:
        object->field682 = value;
        break;
    case 0x91:
        object->field684 = value;
        break;
    }
}
}   // namespace f4m_1421ad510

// @f4 0x1421ad540
namespace f4m_1421ad540 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    class KeyModifiers
    {
    public:
        uint8_t unknown000;
    };

    namespace GFx
    {
        namespace Event
        {
            enum EventType
            {
                EventType_KeyUp = 6
            };
        }

        class KeyboardState
        {
        public:
            class KeyQueue
            {
            public:
                void Put(short key, unsigned char charCode, unsigned long nativeKeyCode, Event::EventType type, KeyModifiers modifiers);
            };

            void FUN_1421ad540(int key, unsigned char charCode, KeyModifiers modifiers, bool queueEvent);

            uint8_t unknown000[0x18];
            KeyQueue keyStateDown;
            uint8_t unknown019[0x64C];
            uint8_t keyDown[0x20];
        };
    }
}

void Scaleform::GFx::KeyboardState::FUN_1421ad540(int key, unsigned char charCode, Scaleform::KeyModifiers modifiers, bool queueEvent)
{
    if ((unsigned int)key <= 0xe4)
    {
        int byteIndex = key >> 3;
        unsigned char bitMask = (unsigned char)~(1 << (key - byteIndex * 8));
        keyDown[byteIndex] &= bitMask;
        if (queueEvent)
            keyStateDown.Put((short)key, charCode, 0, Event::EventType_KeyUp, modifiers);
    }
}
}   // namespace f4m_1421ad540

// @f4 0x1421ad5a0
namespace f4m_1421ad5a0 {
struct Obj_1421ad5a0
{
    char pad[16];
    __int64 f;
    void FUN_1421ad5a0(__int64 v);
};

void Obj_1421ad5a0::FUN_1421ad5a0(__int64 v)
{
    f = v;
}
}   // namespace f4m_1421ad5a0

// @f4 0x1421ad5b0
namespace f4m_1421ad5b0 {
struct FlagsByte_1421ad5b0
{
    uint8_t flags; 
};

void FUN_1421ad5b0(FlagsByte_1421ad5b0* obj, uint8_t set)
{
    if (set)
        obj->flags |= 0x10;
    else
        obj->flags &= 0xef;
}
}   // namespace f4m_1421ad5b0

// @f4 0x1421ad5c0
namespace f4m_1421ad5c0 {
// src: PC_PDB_2019 0x1421ad5c0

namespace Scaleform
{
    // The keyboard modifier state: one byte of toggled and held keys.
    class KeyModifiers
    {
    public:
        void SetScrollToggled(bool v);

        unsigned char States;
    };

    // src: PC_PDB_2019 0x1421ad5c0
    void KeyModifiers::SetScrollToggled(bool v)
    {
        if (v)
            States |= 0x20;
        else
            States &= (unsigned char)~0x20;
    }
}
}   // namespace f4m_1421ad5c0

// @f4 0x1421ad5d0
namespace f4m_1421ad5d0 {
struct FlagByte_1421ad5d0
{
    uint8_t flags; 
};

void FUN_1421ad5d0(FlagByte_1421ad5d0* object, bool set)
{
    if (set)
        object->flags |= 1;
    else
        object->flags &= 0xfe;
}
}   // namespace f4m_1421ad5d0

// @f4 0x1421ad5e0
namespace f4m_1421ad5e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

class EventId
{
};

class ListenerNode
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
};

class KeyboardState
{
public:
    void FUN_1421ad5e0(const EventId& event);
    uint8_t unknown000[0x10];
    ListenerNode* listener;
};

void KeyboardState::FUN_1421ad5e0(const EventId& event)
{
    ListenerNode* node = listener;
    if (node != NULL)
        node->unknown018();
}

} }
}   // namespace f4m_1421ad5e0

// @f4 0x1421ad600
namespace f4m_1421ad600 {
extern __declspec(align(16)) __m128 DAT_14386c760;

__m128 FUN_1421ad600()
{
	return DAT_14386c760;
}
}   // namespace f4m_1421ad600

// @f4 0x1421ad610
namespace f4m_1421ad610 {
extern __declspec(align(16)) __m128 DAT_14386c770;

__m128 FUN_1421ad610()
{
	return DAT_14386c770;
}
}   // namespace f4m_1421ad610

// @f4 0x1421ad620
namespace f4m_1421ad620 {
// Takes lane 1 of a twice and lane 1 of b twice: { a.y, a.y, b.y, b.y }.
__m128 FUN_1421ad620(__m128 a, __m128 b)
{
    return _mm_shuffle_ps(a, b, _MM_SHUFFLE(1, 1, 1, 1));
}
}   // namespace f4m_1421ad620

// @f4 0x1421ad630
namespace f4m_1421ad630 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 FUN_1421ad630(__m128 r0, __m128 r1);
};

// src: PC_PDB_2019 0x1421ad630 (template instance InstructionSet::Shuffle<1,0,3,2>)
// Swaps neighbouring lanes: { r0[1], r0[0], r1[3], r1[2] }.
__m128 InstructionSet::FUN_1421ad630(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(2, 3, 0, 1));
}

} } }
}   // namespace f4m_1421ad630

// @f4 0x1421ad640
namespace f4m_1421ad640 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 FUN_1421ad640(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<3,3,3,3> (its neighbours are Shuffle instances).
// Takes the last lane of each: { r0[3], r0[3], r1[3], r1[3] }.
__m128 InstructionSet::FUN_1421ad640(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(3, 3, 3, 3));
}

} } }
}   // namespace f4m_1421ad640

// @f4 0x1421ad650
namespace f4m_1421ad650 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 FUN_1421ad650(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<0,2,0,2> (its neighbours are Shuffle instances).
// Takes the even lanes of each: { r0[0], r0[2], r1[0], r1[2] }.
__m128 InstructionSet::FUN_1421ad650(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(2, 0, 2, 0));
}

} } }
}   // namespace f4m_1421ad650

// @f4 0x1421ad660
namespace f4m_1421ad660 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 FUN_1421ad660(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<0,0,0,0> (its neighbours are Shuffle instances).
// Takes the first lane of each: { r0[0], r0[0], r1[0], r1[0] }.
__m128 InstructionSet::FUN_1421ad660(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(0, 0, 0, 0));
}

} } }
}   // namespace f4m_1421ad660

// @f4 0x1421ad670
namespace f4m_1421ad670 {
// src: PC_PDB_2019 0x1421ad670
__m128 FUN_1421ad670(const __m128 *r0, const __m128 *r1)
{
    return _mm_add_ps(*r0, *r1);
}
}   // namespace f4m_1421ad670

// @f4 0x1421ad680
namespace f4m_1421ad680 {
// SSE instruction-set helpers: the renderer picks this set at start-up.
namespace Scaleform
{
namespace SIMD
{
namespace SSE
{
class InstructionSet
{
public:
    static __m128 And(const __m128& r0, const __m128& r1);
};
}
}
}

// src: PC_PDB_2019 0x1421ad680
__m128 Scaleform::SIMD::SSE::InstructionSet::And(const __m128& r0, const __m128& r1)
{
    return _mm_and_ps(r0, r1);
}
}   // namespace f4m_1421ad680

// @f4 0x1421ad690
namespace f4m_1421ad690 {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 DAT_14386c760;
extern const __m128 DAT_14386c770;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4& Append(const Matrix2x4& m);

    __declspec(align(16)) T M[2][4];
};

// Applies m after this matrix (this = m * this), on SSE rows.
// src: PC_PDB_2019 0x1421ad690
template<>
Matrix2x4<float>& Matrix2x4<float>::Append(const Matrix2x4<float>& m)
{
    const __m128 transMask = DAT_14386c760;
    const __m128 rowMask = DAT_14386c770;
    __m128 m0 = _mm_load_ps(m.M[0]);
    __m128 m1 = _mm_load_ps(m.M[1]);
    __m128 r0 = _mm_load_ps(M[0]);
    __m128 r1 = _mm_load_ps(M[1]);

    __m128 x0 = _mm_shuffle_ps(m0, m0, 0x00);
    __m128 y0 = _mm_shuffle_ps(m0, m0, 0x55);
    __m128 t0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x0, r0), _mm_mul_ps(y0, r1)), _mm_and_ps(m0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(t0, rowMask));

    __m128 x1 = _mm_shuffle_ps(m1, m1, 0x00);
    __m128 y1 = _mm_shuffle_ps(m1, m1, 0x55);
    __m128 t1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x1, r0), _mm_mul_ps(y1, r1)), _mm_and_ps(m1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(t1, rowMask));
    return *this;
}

}
}
}   // namespace f4m_1421ad690

// @f4 0x1421ad710
namespace f4m_1421ad710 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class RectData
    {
    public:
        T x1, y1, x2, y2;
    };

    template<typename T>
    class Rect : public RectData<T>
    {
    };

    template<typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template<typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    };

    // Transforms the four corners of r and stores their bounding box in pr.
    // src: PC_PDB_2019 0x1421ad710
    template<>
    void Matrix2x4<float>::EncloseTransform(Rect<float>* pr, const Rect<float>& r) const
    {
        __m128 rect = _mm_load_ps(&r.x1);
        __m128 m0 = _mm_load_ps(M[0]);
        __m128 m1 = _mm_load_ps(M[1]);
        __m128 trans = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(3, 3, 3, 3));
        __m128 scale = _mm_unpacklo_ps(m0, m1);
        __m128 p1 = _mm_mul_ps(_mm_unpacklo_ps(rect, rect), scale);
        __m128 p2 = _mm_mul_ps(_mm_unpackhi_ps(rect, rect), scale);
        trans = _mm_shuffle_ps(trans, trans, _MM_SHUFFLE(2, 0, 2, 0));
        __m128 lo = _mm_unpacklo_ps(p1, p2);
        __m128 hi = _mm_unpackhi_ps(p1, p2);
        __m128 corners02 = _mm_add_ps(hi, lo);
        __m128 corners13 = _mm_add_ps(_mm_shuffle_ps(lo, lo, _MM_SHUFFLE(2, 3, 0, 1)), hi);

        __m128 mn = _mm_min_ps(corners02, corners13);
        __m128 mx = _mm_max_ps(corners02, corners13);
        mn = _mm_min_ps(mn, _mm_shuffle_ps(mn, mn, _MM_SHUFFLE(2, 3, 0, 1)));
        mx = _mm_max_ps(mx, _mm_shuffle_ps(mx, mx, _MM_SHUFFLE(2, 3, 0, 1)));

        _mm_store_ps(&pr->x1, _mm_add_ps(_mm_shuffle_ps(mn, mx, _MM_SHUFFLE(2, 0, 2, 0)), trans));
    }
} }
}   // namespace f4m_1421ad710

// @f4 0x1421ad780
namespace f4m_1421ad780 {
namespace Scaleform {
namespace SIMD {
namespace SSE {

class InstructionSet {
public:
    // src: PC_PDB_2019 0x1421ad780
    static __m128 LoadAligned(float const* p);
};

__m128 InstructionSet::LoadAligned(float const* p)
{
    return _mm_load_ps(p);
}

} // namespace SSE
} // namespace SIMD
} // namespace Scaleform
}   // namespace f4m_1421ad780

// @f4 0x1421ad790
namespace f4m_1421ad790 {
// src: PC_PDB_2019 0x1421ad790
__m128 FUN_1421ad790(const __m128* a, const __m128* b)
{
    return _mm_max_ps(_mm_load_ps(reinterpret_cast<const float*>(a)),
                      _mm_load_ps(reinterpret_cast<const float*>(b)));
}
}   // namespace f4m_1421ad790

// @f4 0x1421ad7a0
namespace f4m_1421ad7a0 {
namespace Scaleform { namespace SIMD { namespace SSE {

struct InstructionSet
{
    static __m128 Min(__m128 r0, __m128 r1);
};

} } }

// src: PC_PDB_2019 0x1421ad7a0
__m128 Scaleform::SIMD::SSE::InstructionSet::Min(__m128 r0, __m128 r1)
{
    return _mm_min_ps(r0, r1);
}
}   // namespace f4m_1421ad7a0

// @f4 0x1421ad7b0
namespace f4m_1421ad7b0 {
// Multiplies two four-component vectors held in memory.
__m128 FUN_1421ad7b0(const __m128* a, const __m128* b)
{
    return _mm_mul_ps(*a, *b);
}
}   // namespace f4m_1421ad7b0

// @f4 0x1421ad7c0
namespace f4m_1421ad7c0 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 MultiplyAdd(__m128 r0, __m128 r1, __m128 r2);
};

} } }

// src: PC_PDB_2019 0x1421ad7c0
__m128 Scaleform::SIMD::SSE::InstructionSet::MultiplyAdd(__m128 r0, __m128 r1, __m128 r2)
{
    return _mm_add_ps(_mm_mul_ps(r0, r1), r2);
}
}   // namespace f4m_1421ad7c0

// @f4 0x1421ad7d0
namespace f4m_1421ad7d0 {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 DAT_14386c760;
extern const __m128 DAT_14386c770;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1, const Matrix2x4& m2);

    __declspec(align(16)) T M[2][4];
};

// Sets this matrix to m0 followed by m1 and then m2 (this = m2 * m1 * m0), on SSE rows.
// src: PC_PDB_2019 0x1421ad7d0
template<>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float>& m0, const Matrix2x4<float>& m1, const Matrix2x4<float>& m2)
{
    const __m128 transMask = DAT_14386c760;
    const __m128 rowMask = DAT_14386c770;
    __m128 a0 = _mm_load_ps(m0.M[0]);
    __m128 a1 = _mm_load_ps(m0.M[1]);
    __m128 b0 = _mm_load_ps(m1.M[0]);
    __m128 b1 = _mm_load_ps(m1.M[1]);
    __m128 c0 = _mm_load_ps(m2.M[0]);
    __m128 c1 = _mm_load_ps(m2.M[1]);

    // m2 * m1
    __m128 t0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c0, c0, 0x00), b0), _mm_mul_ps(_mm_shuffle_ps(c0, c0, 0x55), b1)), _mm_and_ps(c0, transMask));
    __m128 t1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c1, c1, 0x00), b0), _mm_mul_ps(_mm_shuffle_ps(c1, c1, 0x55), b1)), _mm_and_ps(c1, transMask));

    // ... * m0
    __m128 r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(t0, t0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(t0, t0, 0x55), a1)), _mm_and_ps(t0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(r0, rowMask));
    __m128 r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(t1, t1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(t1, t1, 0x55), a1)), _mm_and_ps(t1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(r1, rowMask));
}

}
}
}   // namespace f4m_1421ad7d0

// @f4 0x1421ad8c0
namespace f4m_1421ad8c0 {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 DAT_14386c760;
extern const __m128 DAT_14386c770;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1);

    __declspec(align(16)) T M[2][4];
};

// Sets this matrix to m0 followed by m1 (this = m1 * m0), on SSE rows.
// src: PC_PDB_2019 0x1421ad8c0
template<>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float>& m0, const Matrix2x4<float>& m1)
{
    const __m128 transMask = DAT_14386c760;
    const __m128 rowMask = DAT_14386c770;
    __m128 b0 = _mm_load_ps(m1.M[0]);
    __m128 b1 = _mm_load_ps(m1.M[1]);
    __m128 a0 = _mm_load_ps(m0.M[0]);
    __m128 a1 = _mm_load_ps(m0.M[1]);

    __m128 r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)), _mm_and_ps(b0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(r0, rowMask));
    __m128 r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)), _mm_and_ps(b1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(r1, rowMask));
}

}
}
}   // namespace f4m_1421ad8c0

// @f4 0x1421ad990
namespace f4m_1421ad990 {
// src: PC_PDB_2019 0x1421ad990 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct float_16B_32B
{
    float_16B_32B() : unk00((uint32_t)0x3f800000), unk04((uint32_t)0x3f800000), unk08((uint32_t)0x3f800000), unk0C((uint32_t)0x3f800000), unk10(0), unk14(0), unk18(0), unk1C(0) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    uint32_t unk18;   // 18
    uint32_t unk1C;   // 1C
};

namespace Scaleform {
namespace Render {
class Cxform
{
public:
    Cxform();

    float_16B_32B M;   // 00 float[16B][32B]
};
}
}


Scaleform::Render::Cxform::Cxform()
    : M()
{
}
}   // namespace f4m_1421ad990

// @f4 0x1421ad9c0
namespace f4m_1421ad9c0 {
uint8_t FUN_1421ad9c0(float *argument1,float *argument2)
{
  if (((((*argument1 == *argument2) && (argument1[1] == argument2[1])) && (argument1[2] == argument2[2])) &&
      ((argument1[3] == argument2[3] && (argument1[4] == argument2[4])))) &&
     ((argument1[5] == argument2[5] && ((argument1[6] == argument2[6] && (argument1[7] == argument2[7])))))) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1421ad9c0

// @f4 0x1421ada30
namespace f4m_1421ada30 {
namespace Scaleform
{
namespace Render
{

// Color transform: row 0 multiplies (r, g, b, a), row 1 is added afterwards.
class Cxform
{
public:
    bool operator==(const Cxform& c) const
    {
        return c.M[0][0] == M[0][0] && c.M[0][1] == M[0][1] && c.M[0][2] == M[0][2] && c.M[0][3] == M[0][3] &&
               c.M[1][0] == M[1][0] && c.M[1][1] == M[1][1] && c.M[1][2] == M[1][2] && c.M[1][3] == M[1][3];
    }

    bool operator!=(const Cxform& c) const;

    float M[2][4];
};

// True when any element differs.
// src: PC_PDB_2019 0x1421ada30
bool Cxform::operator!=(const Cxform& c) const
{
    return !(*this == c);
}

}
}
}   // namespace f4m_1421ada30

// @f4 0x1421adab0
namespace f4m_1421adab0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
class Cxform
{
public:
    float M[2][4];
};
}
}

void FUN_1421adab0(Scaleform::Render::Cxform* const object, const Scaleform::Render::Cxform& source)
{
    __m128 row0 = _mm_load_ps(object->M[0]);
    __m128 row1 = _mm_load_ps(object->M[1]);
    __m128 cScale = _mm_load_ps(source.M[0]);
    __m128 cAdd = _mm_load_ps(source.M[1]);

    row1 = _mm_mul_ps(row1, cScale);
    row0 = _mm_mul_ps(row0, cScale);
    _mm_store_ps(object->M[0], row0);
    cAdd = _mm_add_ps(cAdd, row1);
    _mm_store_ps(object->M[1], cAdd);
}
}   // namespace f4m_1421adab0

// @f4 0x1421adad0
namespace f4m_1421adad0 {
namespace Scaleform
{
namespace Render
{

class Cxform
{
public:
    void Append_NonOpt(const Cxform& c);

    float M[2][4];
};

// src: PC_PDB_2019 0x1421adad0
void Cxform::Append_NonOpt(const Cxform& c)
{
    M[1][0] = c.M[0][0] * M[1][0] + c.M[1][0];

    float t1 = M[1][1];
    M[1][1] = t1 * c.M[0][1] + c.M[1][1];
    float t2 = M[1][2];
    M[1][2] = t2 * c.M[0][2] + c.M[1][2];
    float t3 = M[1][3];
    M[1][3] = t3 * c.M[0][3] + c.M[1][3];

    M[0][0] = c.M[0][0] * M[0][0];
    float t4 = M[0][2];
    M[0][1] = c.M[0][1] * M[0][1];
    float t5 = M[0][3];
    M[0][2] = t4 * c.M[0][2];
    M[0][3] = t5 * c.M[0][3];
}

}
}
}   // namespace f4m_1421adad0

// @f4 0x1421adb60
namespace f4m_1421adb60 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int32_t m8; // +0x8
    unsigned int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


int FUN_1421adb60(Object* __restrict apArg1, Object2* __restrict apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m4 = apArg1->m4;
    apArg2->m8 = apArg1->m8;
    apArg2->mc = apArg1->mc;
    apArg2->m10 = apArg1->m10;
    apArg2->m14 = apArg1->m14;
    apArg2->m18 = apArg1->m18;
    apArg2->m1c = apArg1->m1c;
    return (apArg1->m1c);
}
}   // namespace f4m_1421adb60

// @f4 0x1421adb90
namespace f4m_1421adb90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
    void FUN_1421adb90(float (*rows)[4]) const;
};

}
}

void Scaleform::Render::Cxform::FUN_1421adb90(float (*rows)[4]) const
{
    __m128 row0 = _mm_load_ps(M[0]);
    __m128 row1 = _mm_load_ps(M[1]);
    _mm_store_ps(rows[0], row0);
    _mm_store_ps(rows[1], row1);
}
}   // namespace f4m_1421adb90

// @f4 0x1421adba0
namespace f4m_1421adba0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int32_t m8; // +0x8
    unsigned int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


int FUN_1421adba0(Object* __restrict apArg1, Object2* __restrict apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m4 = apArg1->m4;
    apArg2->m8 = apArg1->m8;
    apArg2->mc = apArg1->mc;
    apArg2->m10 = apArg1->m10;
    apArg2->m14 = apArg1->m14;
    apArg2->m18 = apArg1->m18;
    apArg2->m1c = apArg1->m1c;
    return (apArg1->m1c);
}
}   // namespace f4m_1421adba0

// @f4 0x1421adbd0
namespace f4m_1421adbd0 {
extern float DAT_142c48d60;

uint8_t FUN_1421adbd0(float *argument1)
{
  if (((((*argument1 == DAT_142c48d60) && (argument1[1] == DAT_142c48d60)) &&
       (argument1[2] == DAT_142c48d60)) && ((argument1[3] == DAT_142c48d60 && (argument1[4] == 0.0)))) &&
     ((argument1[5] == 0.0 && ((argument1[6] == 0.0 && (argument1[7] == 0.0)))))) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1421adbd0

// @f4 0x1421adc40
namespace f4m_1421adc40 {
extern __m128 DAT_142ec3dd0;

void FUN_1421adc40(uint8_t* object)
{
    __m128* field = (__m128*)(object + 0x10);
    *field = _mm_mul_ps(*field, DAT_142ec3dd0);
}
}   // namespace f4m_1421adc40

// @f4 0x1421adc50
namespace f4m_1421adc50 {
extern float DAT_142c5b73c;

struct Vector4_1421adc50
{
    float unk00;    
    float unk04;    
    float unk08;    
    float unk0c;    
    float x;        
    float y;        
    float z;        
    float w;        
};

void FUN_1421adc50(Vector4_1421adc50* vector)
{
    __m128 scale = _mm_load_ss(&DAT_142c5b73c);
    __m128 x = _mm_load_ss(&vector->x);
    __m128 z = _mm_load_ss(&vector->z);
    x = _mm_mul_ss(x, scale);
    z = _mm_mul_ss(z, scale);
    _mm_store_ss(&vector->x, x);
    __m128 y = _mm_load_ss(&vector->y);
    _mm_store_ss(&vector->z, z);
    y = _mm_mul_ss(y, scale);
    _mm_store_ss(&vector->y, y);
    __m128 w = _mm_load_ss(&vector->w);
    w = _mm_mul_ss(w, scale);
    _mm_store_ss(&vector->w, w);
}
}   // namespace f4m_1421adc50

// @f4 0x1421adca0
namespace f4m_1421adca0 {
namespace SIMD
{
typedef __m128 Vector4f;

static inline Vector4f LoadAligned(const float* p)
{
    return _mm_load_ps(p);
}

static inline void StoreAligned(float* p, Vector4f v)
{
    _mm_store_ps(p, v);
}

static inline Vector4f Multiply(Vector4f r0, Vector4f r1)
{
    return _mm_mul_ps(r0, r1);
}

static inline Vector4f Add(Vector4f r0, Vector4f r1)
{
    return _mm_add_ps(r0, r1);
}

static inline Vector4f MultiplyAdd(Vector4f r0, Vector4f r1, Vector4f r2)
{
    return Add(Multiply(r0, r1), r2);
}
}

struct Cxform
{
    __declspec(align(16)) float M[2][4];
};

void FUN_1421adca0(Cxform* thisForm, const Cxform* other)
{
    using namespace SIMD;
    Vector4f c0 = LoadAligned(other->M[0]);
    Vector4f m0 = LoadAligned(thisForm->M[0]);
    Vector4f c1 = LoadAligned(other->M[1]);
    Vector4f m1 = LoadAligned(thisForm->M[1]);

    Vector4f m0result = Multiply(m0, c0);
    Vector4f m1result = MultiplyAdd(m0, c1, m1);

    StoreAligned(thisForm->M[0], m0result);
    StoreAligned(thisForm->M[1], m1result);
}
}   // namespace f4m_1421adca0

// @f4 0x1421adcc0
namespace f4m_1421adcc0 {
namespace Scaleform { namespace Render {

class Cxform
{
public:
    void Prepend_NonOpt(const Cxform& c);

    float M[2][4];
};

// src: PC_PDB_2019 0x1421adcc0
void Cxform::Prepend_NonOpt(const Cxform& c)
{
    M[1][0] += M[0][0] * c.M[1][0];
    M[1][1] += M[0][1] * c.M[1][1];
    M[1][2] += M[0][2] * c.M[1][2];
    M[1][3] += M[0][3] * c.M[1][3];

    M[0][0] *= c.M[0][0];
    M[0][1] *= c.M[0][1];
    M[0][2] *= c.M[0][2];
    M[0][3] *= c.M[0][3];
}

}}
}   // namespace f4m_1421adcc0

// @f4 0x1421add50
namespace f4m_1421add50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
class Cxform
{
public:
    float M[2][4];
};
}
}

void FUN_1421add50(Scaleform::Render::Cxform* const object)
{
    object->M[0][0] = 1;
    object->M[0][1] = 1;
    object->M[0][2] = 1;
    object->M[0][3] = 1;
    object->M[1][0] = 0;
    object->M[1][1] = 0;
    object->M[1][2] = 0;
    object->M[1][3] = 0;
}
}   // namespace f4m_1421add50

// @f4 0x1421add80
namespace f4m_1421add80 {
struct Matrix4_1421add80
{
    __m128 row0;   
    __m128 row1;   
};

void FUN_1421add80(Matrix4_1421add80* result, const Matrix4_1421add80* a, const Matrix4_1421add80* b)
{
    __m128 xmm2 = a->row1;
    __m128 xmm0 = a->row0;
    __m128 xmm3 = b->row1;
    xmm2 = _mm_mul_ps(xmm2, b->row0);
    xmm0 = _mm_mul_ps(xmm0, b->row0);
    result->row0 = xmm0;
    xmm3 = _mm_add_ps(xmm3, xmm2);
    result->row1 = xmm3;
}
}   // namespace f4m_1421add80

// @f4 0x1421adda0
namespace f4m_1421adda0 {
void FUN_1421adda0(float *argument1,float *argument2,float *argument3)
{
  argument1[4] = argument2[4] * *argument3 + argument3[4];
  argument1[5] = argument2[5] * argument3[1] + argument3[5];
  argument1[6] = argument2[6] * argument3[2] + argument3[6];
  argument1[7] = argument2[7] * argument3[3] + argument3[7];
  *argument1 = *argument2 * *argument3;
  argument1[1] = argument2[1] * argument3[1];
  argument1[2] = argument2[2] * argument3[2];
  argument1[3] = argument2[3] * argument3[3];
  return;
}
}   // namespace f4m_1421adda0

// @f4 0x1421ade40
namespace f4m_1421ade40 {
namespace Scaleform
{

typedef unsigned char UByte;
typedef unsigned int  UInt32;

namespace Alg
{
    template<typename T>
    inline T Min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template<typename T>
    inline T Max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template<typename T>
    inline T Clamp(T v, T minVal, T maxVal)
    {
        return Max(minVal, Min(v, maxVal));
    }
}

namespace Render
{

// 32-bit color, stored as blue, green, red, alpha bytes.
class Color
{
public:
    Color(const Color& c) { Raw = c.Raw; }

    Color(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    UByte GetRed() const { return Channels.Red; }
    UByte GetGreen() const { return Channels.Green; }
    UByte GetBlue() const { return Channels.Blue; }
    UByte GetAlpha() const { return Channels.Alpha; }

    struct ChannelBytes
    {
        UByte Blue;
        UByte Green;
        UByte Red;
        UByte Alpha;
    };

    union
    {
        UInt32       Raw;
        ChannelBytes Channels;
    };
};

// Color transform: row 0 multiplies (r, g, b, a), row 1 is added afterwards (in 0..1 units).
class Cxform
{
public:
    Color Transform(const Color in) const;

    float M[2][4];
};

// Applies this transform to a color, clamping each channel to 0..255.
// src: PC_PDB_2019 0x1421ade40
Color Cxform::Transform(const Color in) const
{
    return Color((UByte)Alg::Clamp(in.GetRed() * M[0][0] + M[1][0] * 255.0f, 0.0f, 255.0f),
                 (UByte)Alg::Clamp(in.GetGreen() * M[0][1] + M[1][1] * 255.0f, 0.0f, 255.0f),
                 (UByte)Alg::Clamp(in.GetBlue() * M[0][2] + M[1][2] * 255.0f, 0.0f, 255.0f),
                 (UByte)Alg::Clamp(in.GetAlpha() * M[0][3] + M[1][3] * 255.0f, 0.0f, 255.0f));
}

}
}
}   // namespace f4m_1421ade40
