// src/f4staging/f4blk_1412a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>

// @f4 0x1412a2280
namespace f4m_1412a2280 {
struct Object;

struct Object
{
	char pad00[0x230];
	unsigned int u230;
};

extern unsigned __int64 DAT_1459da208;
void FUN_140d0cdc0();
void FUN_140d3c220();
void FUN_1412bcaf0(unsigned __int64, unsigned int);

void FUN_1412a2280(Object* apThis, unsigned int auiArg1)
{
	FUN_140d0cdc0();
	apThis->u230 = 3;
	FUN_140d3c220();
	FUN_1412bcaf0(DAT_1459da208, (unsigned int)auiArg1);
}
}   // namespace f4m_1412a2280

// @f4 0x1412a22d0
namespace f4m_1412a22d0 {
extern uint8_t DAT_145adbf97;

uint32_t FUN_1412a22d0()
{
    return DAT_145adbf97;
}
}   // namespace f4m_1412a22d0

// @f4 0x1412a22e0
namespace f4m_1412a22e0 {
void FUN_1420b1d20(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* DAT_145a68af0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a22e0()
{
    char* value1 = DAT_145a68af0;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x28));
    char* value3 = *reinterpret_cast<char**>((value1 + 0x30));
    char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
    uint32_t value5 = value2 & 0x8f;
    bool value6 = value5 == 0xA;
    FUN_1420b1d20(value4, value3, 0, "ConfirmContinue", 0, 0, value6);
}
}   // namespace f4m_1412a22e0

// @f4 0x1412a2330
namespace f4m_1412a2330 {
struct Object;

struct Object
{
	char pad00[0x230];
	unsigned int u230;
	char pad234[0x40];
	unsigned char u274;
};

extern unsigned __int64 DAT_1459da208;
extern unsigned char DAT_145aa425c;
unsigned char FUN_1412bcb90(unsigned __int64);
void FUN_140d0cdc0();
unsigned __int64 FUN_140d3c220();
unsigned __int64 FUN_14204c150();
unsigned __int64 FUN_14204b970();
void FUN_14204f7c0(unsigned __int64, unsigned int, unsigned __int64, unsigned char);
void FUN_1412bc190(unsigned __int64);

void FUN_1412a2330(Object* apThis)
{
	apThis->u274 = 1;
	unsigned char r0 = FUN_1412bcb90(DAT_1459da208);
	if ((unsigned char)r0)
	{
	apThis->u230 = 2;
	FUN_140d0cdc0();
	unsigned __int64 r2 = FUN_140d3c220();
	unsigned __int64 v0 = r2;
	DAT_145aa425c = 1;
	return;
	}
	unsigned __int64 r3 = FUN_14204c150();
	unsigned __int64 v1 = r3;
	unsigned __int64 r4 = FUN_14204b970();
	FUN_14204f7c0(r4, 0, v1, 1);
	FUN_1412bc190(DAT_1459da208);
}
}   // namespace f4m_1412a2330

// @f4 0x1412a23e0
namespace f4m_1412a23e0 {
struct Form_1412a23e0 {
    uint8_t unk00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Player_1412a23e0 {
    uint8_t unk000[0xe02];
    uint8_t unkE02Bits0 : 6;
    bool flagged : 1;               // bit 6 of 0xE02
    uint8_t unkE02Bit7 : 1;
};

struct Screen_1412a23e0 {
    uint8_t unk000[0x230];
    uint32_t state;                 // 0x230
};

extern const char* DAT_143808a00;
extern const char DAT_142d8b408[];
extern uint8_t DAT_145aa425c;
extern uint8_t DAT_145a5d210;
extern uint8_t DAT_145adbfa4;
extern void* DAT_1458cf080;
extern Player_1412a23e0* DAT_145aa4388;
extern void* DAT_145a735c8;

void FUN_140d3c220(Screen_1412a23e0* screen);
Form_1412a23e0* FUN_140152c90(uint32_t formId);
bool FUN_1405d70c0(Form_1412a23e0* form, uint8_t* flag, bool option);
bool FUN_140117d00(void* manager, void* unused);
void FUN_140cf1b10(void* object);
void FUN_140ae1f10();

void FUN_1412a23e0(Screen_1412a23e0* screen)
{
    FUN_140d3c220(screen);
    DAT_145aa425c = 1;
    uint32_t formId = 0;
    sscanf_s(DAT_143808a00, DAT_142d8b408, &formId);
    Form_1412a23e0* form = FUN_140152c90(formId);
    if (form && form->type == 0x50) {
        uint8_t flag = 0;
        if (FUN_1405d70c0(form, &flag, true)) {
            Player_1412a23e0* player = DAT_145aa4388;
            player->flagged = FUN_140117d00(DAT_1458cf080, 0);
            FUN_140cf1b10(DAT_145a735c8);
            FUN_140ae1f10();
            screen->state = 1;
        }
    }
    DAT_145adbfa4 = 1;
    DAT_145a5d210 = 1;
}
}   // namespace f4m_1412a23e0

// @f4 0x1412a24d0
namespace f4m_1412a24d0 {
void FUN_1420b9c30(void* pInterface, void* pValue, void* pData);
void FUN_1420b9c80(void* pInterface, void* pValue, void* pData);

// Scaleform::GFx::Value (engine layout): object interface, value type, string/number
// storage and auxiliary data.
class GFxValue
{
public:
    enum ValueType
    {
        kUndefined,
        kNull,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kString,
        kStringW,
        kObject,
        kArray,
        kDisplayObject,
        kClosure,
        kOrphanedBit = 1 << 5,
        kManagedBit = 1 << 6,
        kConvertBit = 1 << 7,
        kTypeMask = kConvertBit | 0x0F
    };

    union ValueUnion
    {
        const char* pString;
        void* pStringManaged;
        void* data;
    };

    GFxValue() : pObjectInterface(nullptr), Type(kUndefined) { mValue.data = nullptr; }

    void* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

struct BSScaleformExternalTexture
{
    unsigned char reserved[0x18];
};

class MainMenu
{
public:
    unsigned char reserved00[0x20];
    GFxValue MenuObj;
    unsigned char reserved40[0x240];
    BSScaleformExternalTexture GamerIconTexture;
    unsigned char reserved298[0x150];

protected:
    void ShowGamerTagAndIcon(bool abShow);  // src: PC_PDB_2019 0x1412a24d0
};

struct BSSystemUtility;

struct AutoScrapBuffer
{
    void* pPtr;
};

class BSFixedString
{
public:
    const char* pString;
};

struct NiTexture
{
    unsigned char reserved[0x38];
    void* pRendererTexture;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142d8b248[];
extern const char* DAT_143808ad8;
extern unsigned char DAT_1461e0900[];

BSSystemUtility* FUN_1414813f0();
void FUN_141b0ec90(AutoScrapBuffer* buffer);
void FUN_141b0ed40(AutoScrapBuffer* buffer);
BSFixedString* FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_141b41e60(BSFixedString* name);
NiTexture* FUN_141ba5220(BSFixedString* name, bool a2, bool a3);
void* FUN_141d0ee30(void* renderer, int width, int height, const void* pixels, bool a5, bool a6,
                    int usage, int format, bool a9);
void FUN_1420b1d20(void* pInterface, void* pData, void* pResult, const char* pName,
                   const GFxValue* pArgs, unsigned __int64 numArgs, bool isDisplayObject);
void FUN_142114450(BSScaleformExternalTexture* texture, NiTexture* source);
void FUN_14292c6e0(BSSystemUtility* utility, char* name, unsigned int capacity);
bool FUN_14292c6f0(BSSystemUtility* utility, AutoScrapBuffer* pixels, int* width, int* height);

void MainMenu::ShowGamerTagAndIcon(bool abShow)
{
    GFxValue GamerTagParams;

    GamerTagParams.mValue.pString = DAT_142c4bb83;
    GamerTagParams.pObjectInterface = nullptr;
    GamerTagParams.Type = GFxValue::kString;
    if (abShow) {
        char cGamerTag[0x100];

        FUN_14292c6e0(FUN_1414813f0(), cGamerTag, 0x100);

        GFxValue val;
        val.Type = GFxValue::kString;
        val.pObjectInterface = nullptr;
        val.mValue.pString = cGamerTag;

        if (((unsigned char)(GamerTagParams.Type >> 6) & 1) != 0) {
            FUN_1420b9c80(GamerTagParams.pObjectInterface, &GamerTagParams,
                          GamerTagParams.mValue.data);
            GamerTagParams.pObjectInterface = nullptr;
        }
        GamerTagParams.Type = val.Type;
        GamerTagParams.mValue = val.mValue;
        GamerTagParams.DataAux = val.DataAux;
        if (((unsigned char)(val.Type >> 6) & 1) != 0) {
            GamerTagParams.pObjectInterface = val.pObjectInterface;
            FUN_1420b9c30(GamerTagParams.pObjectInterface, &GamerTagParams,
                          GamerTagParams.mValue.data);
        }
        if (((unsigned char)(val.Type >> 6) & 1) != 0)
            FUN_1420b9c80(val.pObjectInterface, &val, val.mValue.data);

        int width = 0;
        int height = 0;
        AutoScrapBuffer image;
        FUN_141b0ec90(&image);
        if (FUN_14292c6f0(FUN_1414813f0(), &image, &width, &height)) {
            BSFixedString textureName;
            BSFixedString* name = FUN_141b41d40(&textureName, DAT_143808ad8);
            NiTexture* texture = FUN_141ba5220(name, false, false);
            FUN_141b41e60(&textureName);
            texture->pRendererTexture = FUN_141d0ee30(
                DAT_1461e0900, width, height, image.pPtr, false, false, 0, 0x1C, false);
            FUN_142114450(&this->GamerIconTexture, texture);
        }
        FUN_141b0ed40(&image);
    }

    FUN_1420b1d20(this->MenuObj.pObjectInterface, this->MenuObj.mValue.pStringManaged, nullptr,
                  DAT_142d8b248, &GamerTagParams, 1,
                  (this->MenuObj.Type & GFxValue::kTypeMask) == GFxValue::kDisplayObject);

    if (((unsigned char)(GamerTagParams.Type >> 6) & 1) != 0)
        FUN_1420b9c80(GamerTagParams.pObjectInterface, &GamerTagParams,
                      GamerTagParams.mValue.data);
}
}   // namespace f4m_1412a24d0

// @f4 0x1412a26f0
namespace f4m_1412a26f0 {
char* FUN_14204b970();
void FUN_14204f7c0(char*, uint32_t, char*, uint8_t);
extern char DAT_145adbfe0[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a26f0(uint8_t arg0)
{
    char* result1 = FUN_14204b970();
    FUN_14204f7c0(result1, 6, DAT_145adbfe0, arg0);
}
}   // namespace f4m_1412a26f0

// @f4 0x1412a2730
namespace f4m_1412a2730 {
char* FUN_14204b970();
void FUN_14204f7c0(char*, uint32_t, char*, uint8_t);
extern char DAT_145adbfe8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a2730(uint8_t arg0)
{
    char* result1 = FUN_14204b970();
    FUN_14204f7c0(result1, 6, DAT_145adbfe8, arg0);
}
}   // namespace f4m_1412a2730

// @f4 0x1412a2770
namespace f4m_1412a2770 {
void FUN_140eb06e0(char*, uint32_t, uint32_t, uint32_t);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412a2770(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1FC));
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x1F8));
        char* value3 = DAT_145aa4388;
        FUN_140eb06e0(value3, value2, 0, 0);
        uint8_t value5 = *reinterpret_cast<uint8_t*>((arg0 + 0x1FC));
        if (value5 != 0) {
            *reinterpret_cast<uint8_t*>((arg0 + 0x1FC)) = 0;
        }
    }
}
}   // namespace f4m_1412a2770

// @f4 0x1412a27c0
namespace f4m_1412a27c0 {
struct BSSoundHandle140000000
{
    uint8_t data[0x10];
};

struct BSString140000000
{
    uint8_t data[0x10];
};

struct MainMenuMusicPlatform140000000
{
    uint8_t data[0x10];
};

struct MainMenu140000000
{
    uint8_t data[0x1000];
};

extern BSSoundHandle140000000 DAT_143808b48;
extern uint16_t DAT_143808a48;
extern uint8_t DAT_145adbf96;
extern BSString140000000 DAT_145adbff0;
extern uint16_t DAT_145adbf98;
extern uint16_t DAT_143808a78;
extern const char* DAT_143808a30;
extern uint16_t DAT_143808a60;
extern MainMenuMusicPlatform140000000* DAT_145a679f0;
extern uint8_t DAT_140000000[];

extern "C" bool FUN_141ac8a60(void* handle, uint16_t sound);
extern "C" uint32_t FUN_141b12d20(uint32_t minValue, uint32_t maxValue);
extern "C" bool FUN_14003b0a0(void* target, const char* value, size_t length);
extern "C" void* FUN_1400395c0(void* target, const char* value);
extern "C" void FUN_142576c90(void* platform, uint32_t eventType);

class MainMenu
{
public:
    void EnableModManagerMusic(bool abEnable);
};

// src: PC_PDB_2019 0x1412a27c0
void MainMenu::EnableModManagerMusic(bool abEnable)
{
    bool enabled = abEnable;
    FUN_141ac8a60(&DAT_143808b48, DAT_143808a48);
    DAT_145adbf96 = 0;
    if (enabled)
    {
        uint32_t index = FUN_141b12d20(0, 13);
        FUN_14003b0a0(&DAT_145adbff0, "\\Data\\Music\\", 0);
        switch (index)
        {
        case 0:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Coast_Day_01.xwm");
            break;
        case 1:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Coast_Day_02.xwm");
            break;
        case 2:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Coast_Day_03.xwm");
            break;
        case 3:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Day_01.xwm");
            break;
        case 4:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Day_02.xwm");
            break;
        case 5:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Day_03.xwm");
            break;
        case 6:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Day_04.xwm");
            break;
        case 7:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Foothills_Day_01.xwm");
            break;
        case 8:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Foothills_Day_02.xwm");
            break;
        case 9:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Night_01.xwm");
            break;
        case 10:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Night_02.xwm");
            break;
        case 11:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Urban_Day_01.xwm");
            break;
        case 12:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Urban_Day_02.xwm");
            break;
        case 13:
            FUN_1400395c0(&DAT_145adbff0, "MUS_Explore_Urban_Day_03.xwm");
            break;
        }
    }
    else
    {
        FUN_14003b0a0(&DAT_145adbff0, DAT_143808a30, 0);
        uint16_t disabledValue = DAT_143808a60;
        MainMenuMusicPlatform140000000* platform = DAT_145a679f0;
        DAT_145adbf98 = disabledValue;
        FUN_142576c90(platform, 0);
        return;
    }
    DAT_145adbf98 = DAT_143808a78;
}
}   // namespace f4m_1412a27c0

// @f4 0x1412a2940
namespace f4m_1412a2940 {
// src: PC_PDB_2019 0x1412a2940 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458d0ae8;
extern uint64_t DAT_1459da208;
extern uint64_t DAT_145a735c8;
extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142d8b108[];
extern uint8_t DAT_142d8b378[];
extern uint8_t DAT_142d8b390[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
int32_t FUN_1412bc280(uint8_t*);
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_140cee660(uint8_t*);
void FUN_1412ada10(uint8_t*, uint8_t*, uint8_t*, uint8_t*, int32_t, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);

bool FUN_1412a2940()
{
    uint8_t* v0;
    int32_t r0;
    uint8_t* r1;
    r0 = FUN_1412bc280((uint8_t*)DAT_1459da208);
    if (((uint32_t)r0 == 1)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        r1 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)(0 + 0x10), 0, false);
        if (((uint64_t)r1 != (uint64_t)0)) {
            *(uint32_t*)(r1 + 0x8) = 0;
            *(uint64_t*)(r1) = (uint64_t)DAT_142d8b108;
            v0 = r1;
        } else {
            v0 = 0;
        }
        FUN_1412ada10((uint8_t*)DAT_1458d0ae8, DAT_142c4bb83, DAT_142d8b378, v0, 6, false);
        return false;
    } else {
        if (((uint32_t)r0 == 2)) {
            FUN_1412ada10((uint8_t*)DAT_1458d0ae8, DAT_142c4bb83, DAT_142d8b390, 0, 6, false);
        }
        FUN_140cee660((uint8_t*)DAT_145a735c8);
        return true;
    }
}
}   // namespace f4m_1412a2940

// @f4 0x1412a2a20
namespace f4m_1412a2a20 {
extern void* DAT_145a5f668;

void FUN_1412a4f00();
void* FUN_1414813f0();
void* FUN_141b2bfd0(void*);
void FUN_14292c720(void*, void (*)());
uint8_t FUN_14292c7b0(void*, void*);

void FUN_1412a2a20()
{
    if (FUN_14292c7b0(FUN_1414813f0(), FUN_141b2bfd0(DAT_145a5f668)) == 0) {
        FUN_14292c720(FUN_1414813f0(), FUN_1412a4f00);
    }
}
}   // namespace f4m_1412a2a20

// @f4 0x1412a2a70
namespace f4m_1412a2a70 {
// src: PC_PDB_2019 0x1412a2a70
extern __declspec(thread) unsigned int DAT_146a8c9c0; // the calling thread's current memory context
extern bool DAT_145adbf97;

struct MemoryContextScope_1412a2a70
{
    MemoryContextScope_1412a2a70(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope_1412a2a70() { DAT_146a8c9c0 = previous; }
    unsigned int previous;
};

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueType { VT_DisplayObject = 10, VT_TypeMask = 0x8F };
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
    };
    union ValueUnion { void* pData; };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    void* DataAux;

    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, 0, 0, IsDisplayObject());
    }
};

}}

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance() throw();
    char pad[0xe4];
    bool bShowingEngagementPrompt; // +0xe4
};

class MainMenu
{
public:
    char pad00[0x20];
    Scaleform::GFx::Value MenuObj;   // +0x20
    char pad40[0x27a - 0x40];
    bool bAllowSkip;                 // +0x27a
    char pad27b[2];
    bool bShowingEngagementPrompt;   // +0x27d
private:
    void InvokeSetAllowSkip(bool abAllowSkip, bool abForce) throw();
    void ShowEngagementPrompt();
};

void MainMenu::ShowEngagementPrompt()
{
    MemoryContextScope_1412a2a70 scope(0x44);
    bShowingEngagementPrompt = true;
    BSSystemUtility::QInstance().bShowingEngagementPrompt = false;
    DAT_145adbf97 = false;
    MenuObj.Invoke("SetToSplashScreen");
    InvokeSetAllowSkip(bAllowSkip, true);
}
}   // namespace f4m_1412a2a70

// @f4 0x1412a2d30
namespace f4m_1412a2d30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1412a2d30(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412a2d30

// @f4 0x1412a2d60
namespace f4m_1412a2d60 {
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
int FUN_1412a2d60(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412a2d60

// @f4 0x1412a2d90
namespace f4m_1412a2d90 {
extern "C" void* FUN_14082fc20();
extern "C" void FUN_141ac8310(void* a, void* b, uint32_t c);
extern "C" char DAT_143808b48;
extern "C" uint8_t DAT_145adbf96;

extern "C" void FUN_1412a2d90()
{
    void* p = FUN_14082fc20();
    void* rdx = (p != nullptr) ? reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(p) + 0x30) : nullptr;
    FUN_141ac8310(&DAT_143808b48, rdx, 0x3E8);
    DAT_145adbf96 = 1;
}
}   // namespace f4m_1412a2d90

// @f4 0x1412a2dd0
namespace f4m_1412a2dd0 {
namespace Scaleform
{
	namespace GFx
	{
		class Value  // src: RTTI
		{
		public:
			class ObjectInterface  // src: RTTI
			{
			public:
				bool Invoke(void* a_data, Value* a_result, const char* a_name, const Value* a_args, uint64_t a_numArgs, bool a_isDisplayObject);
			};

			bool IsDisplayObject() const { return (type & 0x8F) == 10; }

			bool Invoke(const char* a_name)
			{
				return objectInterface->Invoke(data, 0, a_name, 0, 0, IsDisplayObject());
			}

			ObjectInterface* objectInterface;  // 00
			uint32_t         type;             // 08
			uint32_t         pad0C;            // 0C
			void*            data;             // 10
		};
	}
}

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBethesdaPlatform  // src: RTTI
	{
	public:
		bool IsLoggedIn(bool a_check) const;
		BNetResult Logout();
	};
}

class BSSystemUtility  // src: RTTI
{
public:
	static BSSystemUtility& QInstance();
	void AuthenticateUser();

	uint8_t unk00[0xA8];
	void    (*authCallback)(int32_t a_result);  // A8
};

namespace LoginFunctions
{
	void ShowSpinnerText(const char* a_text);
	void SteamAuthLoginCallback(int32_t a_result);
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern Scaleform::GFx::Value DAT_145adc108;  // login menu movie root
extern bool DAT_145adbf91;
extern bool DAT_145adbf92;
extern bool DAT_145adbf95;

void FUN_1412a2dd0()
{
	DAT_145adbf91 = false;
	DAT_145adbf92 = true;
	DAT_145adbf95 = true;
	if (DAT_145a679f0->IsLoggedIn(true)) {
		DAT_145adc108.Invoke("OnLoginSuccess");
	} else {
		DAT_145adc108.Invoke("EnterLoginState");
		DAT_145a679f0->Logout();
		LoginFunctions::ShowSpinnerText("$Logging you in...");
		BSSystemUtility::QInstance().authCallback = LoginFunctions::SteamAuthLoginCallback;
		BSSystemUtility::QInstance().AuthenticateUser();
	}
}
}   // namespace f4m_1412a2dd0

// @f4 0x1412a2eb0
namespace f4m_1412a2eb0 {
void FUN_1412a2ed0(void*, void*, void*);
void FUN_1412a3680();

void FUN_1412a2eb0(int apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 == 0)
    {
        FUN_1412a2ed0(apArg3, apArg2, apArg3);
    }
    FUN_1412a3680();
}
}   // namespace f4m_1412a2eb0

// @f4 0x1412a2ed0
namespace f4m_1412a2ed0 {
// src: PC_PDB_2019 0x1412a2ed0
// LoginFunctions::PopulateEmail(char const* apEmail)

struct NameParts_1412a2ed0 {
    uint16_t length;
    uint16_t flags;
};

struct ParsedName_1412a2ed0 {
    char* text;
    union {
        uint32_t packed;
        NameParts_1412a2ed0 parts;
    };
};

struct ParseResult_1412a2ed0 {
    void* first;
    uint32_t flags;
    void* third;
};

union ShiftedFlags_1412a2ed0 {
    uint32_t value;
    uint8_t bytes[4];
};

struct ParserContext_1412a2ed0 {
    uint64_t unk00;
    void* handler;
};

extern char DAT_142c4bb83;
extern char* DAT_145adc188;
extern uint16_t DAT_145adc190;
extern uint16_t DAT_145adc192;
extern ParserContext_1412a2ed0* DAT_145adc128;
extern uint32_t DAT_145adc130;
extern void* DAT_145adc138;
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140044040(ParsedName_1412a2ed0* output, void const* input, bool flag);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);
void FUN_1412c1230(void* handler, ParseResult_1412a2ed0* result, const char* name);
void FUN_1420d05e0(ParserContext_1412a2ed0* context, void* data, const char* defaultName, ParseResult_1412a2ed0* result, bool isDefault);
void FUN_1420b9c80(void* first, ParseResult_1412a2ed0* result, void* third);

namespace LoginFunctions {
void PopulateEmail(char const* apEmail)
{
    ParsedName_1412a2ed0 parsed;
    parsed.text = nullptr;
    parsed.packed = 0;

    FUN_140044040(&parsed, apEmail, false);

    uint16_t first = parsed.parts.length;
    char* previous = DAT_145adc188;
    char* text = parsed.text;
    DAT_145adc188 = text;
    DAT_145adc190 = first;
    uint16_t second = parsed.parts.flags;
    DAT_145adc192 = second;

    if (previous != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, previous, false);
    }

    ParseResult_1412a2ed0 result;
    result.first = nullptr;
    result.flags = 0;

    FUN_1412c1230(DAT_145adc128->handler, &result,
                  DAT_145adc188 != nullptr ? DAT_145adc188 : &DAT_142c4bb83);

    FUN_1420d05e0(DAT_145adc128, DAT_145adc138, "DefaultEmail", &result, (DAT_145adc130 & 0x8f) == 0xa);

    ShiftedFlags_1412a2ed0 shifted;
    shifted.value = result.flags >> 6;
    if ((shifted.bytes[0] & 1) != 0)
        FUN_1420b9c80(result.first, &result, result.third);
}
}
}   // namespace f4m_1412a2ed0

// @f4 0x1412a2ff0
namespace f4m_1412a2ff0 {
extern void* DAT_145adc108;
extern uint32_t DAT_145adc110;
extern void* DAT_145adc118;

void FUN_1420b1d20(void*, void*, int, const char*, int64_t, int64_t, bool);

void FUN_1412a2ff0()
{
    FUN_1420b1d20(DAT_145adc108, DAT_145adc118, 0, "OnLoginSuccess", 0, 0, (DAT_145adc110 & 143) == 10);
}
}   // namespace f4m_1412a2ff0
