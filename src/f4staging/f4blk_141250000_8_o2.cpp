// src/f4staging/f4blk_141250000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include <stdlib.h>

// @f4 0x141258300
namespace f4m_141258300 {
struct Object;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
};

unsigned char FUN_14210f6f0();

unsigned char FUN_141258300(Object* apThis)
{
	if (apThis->u108)
	{
	unsigned char r0 = FUN_14210f6f0();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141258300

// @f4 0x141258330
namespace f4m_141258330 {
class TESObjectREFR;

// src: RTTI; PickUpObject is virtual slot 0xEC (+0x760), the slots before it are placeholders
class PlayerCharacter {
public:
    virtual void UnmappedSlot000();
    virtual void UnmappedSlot001();
    virtual void UnmappedSlot002();
    virtual void UnmappedSlot003();
    virtual void UnmappedSlot004();
    virtual void UnmappedSlot005();
    virtual void UnmappedSlot006();
    virtual void UnmappedSlot007();
    virtual void UnmappedSlot008();
    virtual void UnmappedSlot009();
    virtual void UnmappedSlot00A();
    virtual void UnmappedSlot00B();
    virtual void UnmappedSlot00C();
    virtual void UnmappedSlot00D();
    virtual void UnmappedSlot00E();
    virtual void UnmappedSlot00F();
    virtual void UnmappedSlot010();
    virtual void UnmappedSlot011();
    virtual void UnmappedSlot012();
    virtual void UnmappedSlot013();
    virtual void UnmappedSlot014();
    virtual void UnmappedSlot015();
    virtual void UnmappedSlot016();
    virtual void UnmappedSlot017();
    virtual void UnmappedSlot018();
    virtual void UnmappedSlot019();
    virtual void UnmappedSlot01A();
    virtual void UnmappedSlot01B();
    virtual void UnmappedSlot01C();
    virtual void UnmappedSlot01D();
    virtual void UnmappedSlot01E();
    virtual void UnmappedSlot01F();
    virtual void UnmappedSlot020();
    virtual void UnmappedSlot021();
    virtual void UnmappedSlot022();
    virtual void UnmappedSlot023();
    virtual void UnmappedSlot024();
    virtual void UnmappedSlot025();
    virtual void UnmappedSlot026();
    virtual void UnmappedSlot027();
    virtual void UnmappedSlot028();
    virtual void UnmappedSlot029();
    virtual void UnmappedSlot02A();
    virtual void UnmappedSlot02B();
    virtual void UnmappedSlot02C();
    virtual void UnmappedSlot02D();
    virtual void UnmappedSlot02E();
    virtual void UnmappedSlot02F();
    virtual void UnmappedSlot030();
    virtual void UnmappedSlot031();
    virtual void UnmappedSlot032();
    virtual void UnmappedSlot033();
    virtual void UnmappedSlot034();
    virtual void UnmappedSlot035();
    virtual void UnmappedSlot036();
    virtual void UnmappedSlot037();
    virtual void UnmappedSlot038();
    virtual void UnmappedSlot039();
    virtual void UnmappedSlot03A();
    virtual void UnmappedSlot03B();
    virtual void UnmappedSlot03C();
    virtual void UnmappedSlot03D();
    virtual void UnmappedSlot03E();
    virtual void UnmappedSlot03F();
    virtual void UnmappedSlot040();
    virtual void UnmappedSlot041();
    virtual void UnmappedSlot042();
    virtual void UnmappedSlot043();
    virtual void UnmappedSlot044();
    virtual void UnmappedSlot045();
    virtual void UnmappedSlot046();
    virtual void UnmappedSlot047();
    virtual void UnmappedSlot048();
    virtual void UnmappedSlot049();
    virtual void UnmappedSlot04A();
    virtual void UnmappedSlot04B();
    virtual void UnmappedSlot04C();
    virtual void UnmappedSlot04D();
    virtual void UnmappedSlot04E();
    virtual void UnmappedSlot04F();
    virtual void UnmappedSlot050();
    virtual void UnmappedSlot051();
    virtual void UnmappedSlot052();
    virtual void UnmappedSlot053();
    virtual void UnmappedSlot054();
    virtual void UnmappedSlot055();
    virtual void UnmappedSlot056();
    virtual void UnmappedSlot057();
    virtual void UnmappedSlot058();
    virtual void UnmappedSlot059();
    virtual void UnmappedSlot05A();
    virtual void UnmappedSlot05B();
    virtual void UnmappedSlot05C();
    virtual void UnmappedSlot05D();
    virtual void UnmappedSlot05E();
    virtual void UnmappedSlot05F();
    virtual void UnmappedSlot060();
    virtual void UnmappedSlot061();
    virtual void UnmappedSlot062();
    virtual void UnmappedSlot063();
    virtual void UnmappedSlot064();
    virtual void UnmappedSlot065();
    virtual void UnmappedSlot066();
    virtual void UnmappedSlot067();
    virtual void UnmappedSlot068();
    virtual void UnmappedSlot069();
    virtual void UnmappedSlot06A();
    virtual void UnmappedSlot06B();
    virtual void UnmappedSlot06C();
    virtual void UnmappedSlot06D();
    virtual void UnmappedSlot06E();
    virtual void UnmappedSlot06F();
    virtual void UnmappedSlot070();
    virtual void UnmappedSlot071();
    virtual void UnmappedSlot072();
    virtual void UnmappedSlot073();
    virtual void UnmappedSlot074();
    virtual void UnmappedSlot075();
    virtual void UnmappedSlot076();
    virtual void UnmappedSlot077();
    virtual void UnmappedSlot078();
    virtual void UnmappedSlot079();
    virtual void UnmappedSlot07A();
    virtual void UnmappedSlot07B();
    virtual void UnmappedSlot07C();
    virtual void UnmappedSlot07D();
    virtual void UnmappedSlot07E();
    virtual void UnmappedSlot07F();
    virtual void UnmappedSlot080();
    virtual void UnmappedSlot081();
    virtual void UnmappedSlot082();
    virtual void UnmappedSlot083();
    virtual void UnmappedSlot084();
    virtual void UnmappedSlot085();
    virtual void UnmappedSlot086();
    virtual void UnmappedSlot087();
    virtual void UnmappedSlot088();
    virtual void UnmappedSlot089();
    virtual void UnmappedSlot08A();
    virtual void UnmappedSlot08B();
    virtual void UnmappedSlot08C();
    virtual void UnmappedSlot08D();
    virtual void UnmappedSlot08E();
    virtual void UnmappedSlot08F();
    virtual void UnmappedSlot090();
    virtual void UnmappedSlot091();
    virtual void UnmappedSlot092();
    virtual void UnmappedSlot093();
    virtual void UnmappedSlot094();
    virtual void UnmappedSlot095();
    virtual void UnmappedSlot096();
    virtual void UnmappedSlot097();
    virtual void UnmappedSlot098();
    virtual void UnmappedSlot099();
    virtual void UnmappedSlot09A();
    virtual void UnmappedSlot09B();
    virtual void UnmappedSlot09C();
    virtual void UnmappedSlot09D();
    virtual void UnmappedSlot09E();
    virtual void UnmappedSlot09F();
    virtual void UnmappedSlot0A0();
    virtual void UnmappedSlot0A1();
    virtual void UnmappedSlot0A2();
    virtual void UnmappedSlot0A3();
    virtual void UnmappedSlot0A4();
    virtual void UnmappedSlot0A5();
    virtual void UnmappedSlot0A6();
    virtual void UnmappedSlot0A7();
    virtual void UnmappedSlot0A8();
    virtual void UnmappedSlot0A9();
    virtual void UnmappedSlot0AA();
    virtual void UnmappedSlot0AB();
    virtual void UnmappedSlot0AC();
    virtual void UnmappedSlot0AD();
    virtual void UnmappedSlot0AE();
    virtual void UnmappedSlot0AF();
    virtual void UnmappedSlot0B0();
    virtual void UnmappedSlot0B1();
    virtual void UnmappedSlot0B2();
    virtual void UnmappedSlot0B3();
    virtual void UnmappedSlot0B4();
    virtual void UnmappedSlot0B5();
    virtual void UnmappedSlot0B6();
    virtual void UnmappedSlot0B7();
    virtual void UnmappedSlot0B8();
    virtual void UnmappedSlot0B9();
    virtual void UnmappedSlot0BA();
    virtual void UnmappedSlot0BB();
    virtual void UnmappedSlot0BC();
    virtual void UnmappedSlot0BD();
    virtual void UnmappedSlot0BE();
    virtual void UnmappedSlot0BF();
    virtual void UnmappedSlot0C0();
    virtual void UnmappedSlot0C1();
    virtual void UnmappedSlot0C2();
    virtual void UnmappedSlot0C3();
    virtual void UnmappedSlot0C4();
    virtual void UnmappedSlot0C5();
    virtual void UnmappedSlot0C6();
    virtual void UnmappedSlot0C7();
    virtual void UnmappedSlot0C8();
    virtual void UnmappedSlot0C9();
    virtual void UnmappedSlot0CA();
    virtual void UnmappedSlot0CB();
    virtual void UnmappedSlot0CC();
    virtual void UnmappedSlot0CD();
    virtual void UnmappedSlot0CE();
    virtual void UnmappedSlot0CF();
    virtual void UnmappedSlot0D0();
    virtual void UnmappedSlot0D1();
    virtual void UnmappedSlot0D2();
    virtual void UnmappedSlot0D3();
    virtual void UnmappedSlot0D4();
    virtual void UnmappedSlot0D5();
    virtual void UnmappedSlot0D6();
    virtual void UnmappedSlot0D7();
    virtual void UnmappedSlot0D8();
    virtual void UnmappedSlot0D9();
    virtual void UnmappedSlot0DA();
    virtual void UnmappedSlot0DB();
    virtual void UnmappedSlot0DC();
    virtual void UnmappedSlot0DD();
    virtual void UnmappedSlot0DE();
    virtual void UnmappedSlot0DF();
    virtual void UnmappedSlot0E0();
    virtual void UnmappedSlot0E1();
    virtual void UnmappedSlot0E2();
    virtual void UnmappedSlot0E3();
    virtual void UnmappedSlot0E4();
    virtual void UnmappedSlot0E5();
    virtual void UnmappedSlot0E6();
    virtual void UnmappedSlot0E7();
    virtual void UnmappedSlot0E8();
    virtual void UnmappedSlot0E9();
    virtual void UnmappedSlot0EA();
    virtual void UnmappedSlot0EB();
    virtual void PickUpObject(TESObjectREFR* apObject, int aiCount, bool abPlaySound);
};

// src: PDB 1.10.155
class SimpleAnimationGraphManagerHolder {
    // Virtual methods preceding the Boolean graph-variable getter.
    virtual void UnmappedSlot00();
    virtual void UnmappedSlot01();
    virtual void UnmappedSlot02();
    virtual void UnmappedSlot03();
    virtual void UnmappedSlot04();
    virtual void UnmappedSlot05();
    virtual void UnmappedSlot06();
    virtual void UnmappedSlot07();
    virtual void UnmappedSlot08();
    virtual void UnmappedSlot09();
    virtual void UnmappedSlot10();
    virtual void UnmappedSlot11();
    virtual void UnmappedSlot12();
    virtual void UnmappedSlot13();
    virtual void UnmappedSlot14();
    virtual void UnmappedSlot15();
    virtual void UnmappedSlot16();
    virtual void UnmappedSlot17();
    virtual void UnmappedSlot18();
    virtual void UnmappedSlot19();
    virtual void UnmappedSlot20();
protected:
    // src: reasoned from the graph variable query
    virtual bool GetGraphVariableImpl(const BSFixedString& name, bool& value) const;

private:
    void* spAnimationGraphManager;
    void* spAnimationLoadingTask;
};

class BSAnimationGraphEvent;

// src: RTTI
class GameMenuBase {
    // Virtual methods preceding the release handler.
    virtual void UnmappedSlot00();
    virtual void UnmappedSlot01();
    virtual void UnmappedSlot02();
    virtual void UnmappedSlot03();
    virtual void UnmappedSlot04();
    virtual void UnmappedSlot05();
    virtual void UnmappedSlot06();
    virtual void UnmappedSlot07();
    virtual void UnmappedSlot08();
    virtual void UnmappedSlot09();
    virtual void UnmappedSlot10();
    virtual void UnmappedSlot11();
    virtual void UnmappedSlot12();
    virtual void UnmappedSlot13();
    virtual void UnmappedSlot14();
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

private:
    char menuState[0xD8];
};

class NiNode;
class BSGeometry;

// src: PC_PDB_2019 0x141258330
class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

protected:
    // src: PC_PDB_2019 0x141258d00
    void AnimatePageFlip(bool nextPage);

private:
    BSTArrayHeapAllocator bookTextureAllocator;
    BSTArrayBase bookTextureArray;
    NiNode* spBookModel;
    BSGeometry* spTextSpecifierGeom;
    unsigned short uiStartAnimating;
    bool bCloseMenu;
    bool bNote;
    bool bBookInitialized;
    unsigned int uiOffsetX;
    unsigned int uiOffsetY;
};

// src: PC_PDB_2019 0x14204cb90
enum UI_MESSAGE_TYPE {
    kHide = 3
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

class BSInputDeviceManager {
public:
    // src: PC_PDB_2019 BSInputDeviceManager::IsGamepadConnected (not bound by name in the symbol map)
    bool FUN_141b2bf40();
};

namespace UserEvents {
const BSFixedString& QActivate();
}

namespace InterfaceStrings {
const BSFixedString& QBookMenu();
}

extern BSInputDeviceManager* DAT_145a5f668;
extern const BSFixedString DAT_145adb240; // src: PC_PDB_2019 strPageFlipping
extern TESObjectREFR* DAT_145adb1d8; // src: PDB 1.10.155 spBookREFR
extern PlayerCharacter* DAT_145aa4388; // src: reasoned player singleton
extern UIMessageQueue* DAT_1458d0ac8;

void FUN_141b41d40(BSFixedString* string, const char* text);
extern const char DAT_142d852b0[]; // "PrevPage"
extern const char DAT_142d852a0[]; // "NextPage"
extern const char DAT_142cde5c0[]; // "Cancel"
extern const char DAT_142cde5d0[]; // "Accept"

extern BSFixedString DAT_145adb2e0;
extern unsigned int DAT_145adb2e8;
void FUN_142bf04e0();
extern BSFixedString DAT_145adb2d0;
extern unsigned int DAT_145adb2d8;
void FUN_142bf04d0();
extern BSFixedString DAT_145a66d70;
extern unsigned int DAT_145a66d78;
void FUN_142bcb9e0();
extern BSFixedString DAT_145a67198;
extern unsigned int DAT_145a671a0;
void FUN_142bcbf90();

namespace UserEvents {

inline const BSFixedString& QPrevPage()
{
    const unsigned int initialized = DAT_145adb2e8;
    if ((initialized & 1) == 0) {
        DAT_145adb2e8 = initialized | 1;
        FUN_141b41d40(&DAT_145adb2e0, DAT_142d852b0);
        atexit(FUN_142bf04e0);
    }
    return DAT_145adb2e0;
}

inline const BSFixedString& QNextPage()
{
    const unsigned int initialized = DAT_145adb2d8;
    if ((initialized & 1) == 0) {
        DAT_145adb2d8 = initialized | 1;
        FUN_141b41d40(&DAT_145adb2d0, DAT_142d852a0);
        atexit(FUN_142bf04d0);
    }
    return DAT_145adb2d0;
}

inline const BSFixedString& QCancel()
{
    const unsigned int initialized = DAT_145a66d78;
    if ((initialized & 1) == 0) {
        DAT_145a66d78 = initialized | 1;
        FUN_141b41d40(&DAT_145a66d70, DAT_142cde5c0);
        atexit(FUN_142bcb9e0);
    }
    return DAT_145a66d70;
}

inline const BSFixedString& QAccept()
{
    const unsigned int initialized = DAT_145a671a0;
    if ((initialized & 1) == 0) {
        DAT_145a671a0 = initialized | 1;
        FUN_141b41d40(&DAT_145a67198, DAT_142cde5d0);
        atexit(FUN_142bcbf90);
    }
    return DAT_145a67198;
}

} // namespace UserEvents

// src: PC_PDB_2019 0x141258330
bool BookMenu::OnButtonEventRelease(const BSFixedString& arEventName)
{
    bool bhandled;
    bool banimating = false;
    GetGraphVariableImpl(DAT_145adb240, banimating);

    if ((arEventName.pData == UserEvents::QPrevPage().pData ||
         arEventName.pData == UserEvents::QNextPage().pData) &&
        DAT_145a5f668->FUN_141b2bf40()) {
        bhandled = true;
        AnimatePageFlip(arEventName.pData == UserEvents::QNextPage().pData);
    } else if (arEventName.pData == UserEvents::QCancel().pData && !banimating) {
        UIMessageQueue* messageQueue = DAT_1458d0ac8;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else if ((arEventName.pData == UserEvents::QAccept().pData || arEventName.pData == UserEvents::QActivate().pData) &&
               DAT_145adb1d8 && !banimating && !bCloseMenu) {
        DAT_145aa4388->PickUpObject(DAT_145adb1d8, 1, true);
        UIMessageQueue* messageQueue = DAT_1458d0ac8;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else {
        bhandled = false;
    }
    return bhandled;
}
}   // namespace f4m_141258330

// @f4 0x141258550
namespace f4m_141258550 {
void FUN_142110390(void* target, const char* name, int argument);

// Calls FUN_142110390 on target with the name "SetButtonVisibility" and 0.  src: STRING "SetButtonVisibility"
void CallSetButtonVisibility(void* target)
{
    FUN_142110390(target, "SetButtonVisibility", 0);
}
}   // namespace f4m_141258550

// @f4 0x141258570
namespace f4m_141258570 {
void FUN_1412585a0(char*, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141258570(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    if (value1 == 3) {
        char* value2 = *reinterpret_cast<char**>((arg1 + 0x20));
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x50));
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value2 + 0x30));
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value2 + 0x10));
        FUN_1412585a0(arg0, value5, value4, value3);
    }
}
}   // namespace f4m_141258570

// @f4 0x141258a20
namespace f4m_141258a20 {
extern char* DAT_145adb180;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141258a20(uint8_t arg0)
{
    char* value1 = DAT_145adb180;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x118));
        if (value2 != 0) {
            char* value3 = *reinterpret_cast<char**>(value2);
            bool value4 = arg0 == 0;
            (*reinterpret_cast<void (***)(char*, bool)>(value2))[45](value2, value4);
        }
        return;
    }
}
}   // namespace f4m_141258a20
