// src/f4staging/f4blk_141290000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1412985d0
namespace f4m_1412985d0 {
// A load screen: a form with the text it shows.
class TESLoadScreen : public TESForm
{
public:
    const char* GetLoadingText() const;            // 0x1404dffa0
};

// The dynamic array on a heap block: the block (with the buffer and its capacity) first, then the number of items
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t auiIndex, uint32_t auiCount);     // 0x14129bdd0

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

// Source of random numbers.
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);     // 0x141b12c80
}

// A value passed to a Flash movie: a type and, for objects, the interface that owns it.
namespace Scaleform { namespace GFx {
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Int = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10
    };

    // The part of the movie that owns the objects handed out to the game.
    struct ObjectInterface
    {
        bool Invoke(void* apObject, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs, bool abIsDisplayObject);
        void ObjectRelease(Value* apValue, void* apObject);
    };

    Value() : pObjectInterface(nullptr), type(VT_Undefined) {}
    ~Value() { ChangeType(VT_Undefined); }

    // Bit 6 of the type says that the movie still holds the object and must release it.
    void ChangeType(ValueType auiType)
    {
        if ((bool)((type >> 6) & 1))
        {
            pObjectInterface->ObjectRelease(this, value.pObj);
            pObjectInterface = nullptr;
        }
        type = auiType;
    }

    void SetInt(int aiValue)
    {
        ChangeType(VT_Int);
        value.i = aiValue;
    }

    void SetNumber(double afValue)
    {
        ChangeType(VT_Number);
        value.f = afValue;
    }

    void SetString(const char* apchValue)
    {
        ChangeType(VT_String);
        value.pch = apchValue;
    }

    bool IsDisplayObject() const { return (type & 0x8F) == VT_DisplayObject; }

    ObjectInterface* pObjectInterface;   // 0x00
    unsigned int type;                   // 0x08
    unsigned int unk0C;                  // 0x0C
    union
    {
        double f;
        int i;
        const char* pch;
        void* pObj;
    } value;                             // 0x10
    void* unk18;                         // 0x18
};
}}

// The empty string a string without a buffer stands for.
extern const char DAT_142c4bb83;

// A string on a memory-manager block; its buffer is released by the code that holds the buffer's address.
class DynamicMemoryManagementPol {};

template <class CharType, int aiBufferSize, class Allocator>
class BSStringT
{
public:
    BSStringT(const CharType* apchValue) : data(nullptr), length(0), capacity(0) { Set(apchValue); }
    ~BSStringT() {}

    bool Set(const CharType* apchValue, unsigned __int64 auiLength = 0);     // 0x140044040

    __forceinline unsigned int size() const { return length == 0xFFFF ? (unsigned int)strlen(data) : length; }

    __forceinline const CharType& operator[](unsigned __int64 auiIndex) const { return (data ? data : &DAT_142c4bb83)[auiIndex]; }

    __forceinline const CharType* c_str() const { return data ? data : &DAT_142c4bb83; }

    CharType* data;            // 0x00
    unsigned short length;     // 0x08
    unsigned short capacity;   // 0x0A
};

// The base of every menu: the movie it is drawn in and its input receiver.
class GameMenuBase
{
public:
    virtual ~GameMenuBase();

    void* unk08;                          // 0x08
    void* unk10;                          // 0x10
    void* unk18;                          // 0x18
    Scaleform::GFx::Value movie;          // 0x20
    void* unk40;                          // 0x40
    void* unk48;                          // 0x48
    void* unk50;                          // 0x50
    void* unk58;                          // 0x58
    void* unk60;                          // 0x60
    void* unk68;                          // 0x68
    void* unk70;                          // 0x70
    void* unk78;                          // 0x78
    void* unk80;                          // 0x80
    void* unk88;                          // 0x88
    void* unk90;                          // 0x90
    void* unk98;                          // 0x98
    void* unkA0;                          // 0xA0
    void* unkA8;                          // 0xA8
    void* unkB0;                          // 0xB0
    void* unkB8;                          // 0xB8
    void* unkC0;                          // 0xC0
    void* unkC8;                          // 0xC8
    void* unkD0;                          // 0xD0
    void* unkD8;                          // 0xD8
};

class BGSLocation;

class LoadingMenu : public GameMenuBase
{
public:
protected:
    void SendLoadingText();

    BGSLocation* pLoadLocation;           // 0xE0
    TESLoadScreen* pArtScreen;            // 0xE8
    void* Upgrader;                       // 0xF0
    void* unkF8;                          // 0xF8
    BSTArray<TESLoadScreen*, BSTArrayHeapAllocator> ValidScreensA;   // 0x100
    void* hForegroundModel;               // 0x118
    void* pZoomTarget;                    // 0x120
    void* unk128;                         // 0x128
    void* unk130;                         // 0x130
    void* unk138;                         // 0x138
    void* unk140;                         // 0x140
    void* unk148;                         // 0x148
    void* unk150;                         // 0x150
    void* unk158;                         // 0x158
    void* unk160;                         // 0x160
    void* unk168;                         // 0x168
    void* unk170;                         // 0x170
    void* unk178;                         // 0x178
    void* unk180;                         // 0x180
    void* unk188;                         // 0x188
    void* unk190;                         // 0x190
    unsigned int uiNumNonDefaultScreens;  // 0x198
    float fModelAggregateRotation;        // 0x19C
    float fModelMinAggregateRotation;     // 0x1A0
    float fModelMaxAggregateRotation;     // 0x1A4
    float fFrameTimeDelta;                // 0x1A8
    float CurrentZoom;                    // 0x1AC
    float MinZoom;                        // 0x1B0
    float MaxZoom;                        // 0x1B4
    float HorizontalBound;                // 0x1B8
    float VerticalBound;                  // 0x1BC
    float VerticalBoundOffset;            // 0x1C0
    float unk1C4;                         // 0x1C4
    float unk1C8;                         // 0x1C8
    float unk1CC;                         // 0x1CC
    float InitialRotation00;              // 0x1D0
    float InitialRotation01;              // 0x1D4
    float InitialRotation02;              // 0x1D8
    float InitialRotation10;              // 0x1DC
    float InitialRotation11;              // 0x1E0
    float InitialRotation12;              // 0x1E4
    float InitialRotation20;              // 0x1E8
    float InitialRotation21;              // 0x1EC
    float InitialRotation22;              // 0x1F0
    float unk1F4;                         // 0x1F4
    float unk1F8;                         // 0x1F8
    float unk1FC;                         // 0x1FC
    float CalcedPanMaximaX;               // 0x200
    float CalcedPanMaximaY;               // 0x204
    float CalcedPanMinimaX;               // 0x208
    float CalcedPanMinimaY;               // 0x20C
    unsigned __int64 LastAdvanceMovieTime;   // 0x210
    unsigned __int64 LastUserInteractTime;   // 0x218
    unsigned __int64 LastPanTime;            // 0x220
    unsigned __int64 LastRotationTime;       // 0x228
    unsigned __int64 LastZoomTime;           // 0x230
    void* hRotationSoundLoop;             // 0x238
    void* hZoomSoundLoop;                 // 0x240
    void* pModelMaterialSwap;             // 0x248
    float ModelInitialRotationX;          // 0x250
    float ModelInitialRotationY;          // 0x254
    float ModelInitialRotationZ;          // 0x258
    float ModelTranslationOffsetX;        // 0x25C
    float ModelTranslationOffsetY;        // 0x260
    float ModelTranslationOffsetZ;        // 0x264
    float ModelScale;                     // 0x268
    unsigned int NumFrames;               // 0x26C
    bool bLoadingIntoInterior;            // 0x270
};

extern bool DAT_143808240;
extern void* DAT_145aa4388;                 // the player
extern unsigned int DAT_145adbe00;
extern float DAT_145adbe04;
extern float DAT_145adbe08;
extern const float DAT_142c48d60;           // 1.0f

// src: PC_PDB_2019 0x1412985d0
void LoadingMenu::SendLoadingText()
{
    TESLoadScreen* pScreen = nullptr;
    Scaleform::GFx::Value params[3];
    Scaleform::GFx::Value LvlParams[2];
    if (pArtScreen)
    {
        if (!bLoadingIntoInterior)
            pScreen = pArtScreen;
        uiNumNonDefaultScreens = 0;
    }
    else if (ValidScreensA.size)
    {
        const unsigned int uiIndex = BSRandom::UnsignedInt(uiNumNonDefaultScreens ? uiNumNonDefaultScreens : ValidScreensA.size);
        if (!bLoadingIntoInterior)
            pScreen = ValidScreensA[uiIndex];
        ValidScreensA.Remove(uiIndex, 1);
        if (uiNumNonDefaultScreens)
        {
            if (DAT_143808240)
                --uiNumNonDefaultScreens;
            else
                uiNumNonDefaultScreens = 0;
        }
    }

    if (pScreen)
    {
        const unsigned int uiFormID = pScreen->iFormID;
        params[0].SetInt(uiFormID % 10000u);
        params[1].SetString(pScreen->GetFormEditorID());
        BSStringT<char, -1, DynamicMemoryManagementPol> loadText(pScreen->GetLoadingText());
        for (unsigned int i = 0; i < loadText.size(); ++i)
        {
            if (loadText[i] == '\r')
            {
                char* __restrict pBuf = loadText.data;
                const unsigned __int64 uiPos = i;
                if (pBuf && uiPos < loadText.size())
                    pBuf[uiPos] = ' ';
            }
        }
        // The buffer's address is kept until the movie has read it.
        char* __restrict pData = loadText.data;

        params[2].SetString(loadText.c_str());
        movie.pObjectInterface->Invoke(movie.value.pObj, nullptr, "SetLoadingText", params, 3, movie.IsDisplayObject());
        if (pData)
            MemoryManager::Instance().Deallocate(pData, false);
    }

    if (DAT_145aa4388)
    {
        LvlParams[0].SetInt(DAT_145adbe00);
        float fRatio = DAT_145adbe04 / DAT_145adbe08;
        if (fRatio > 1.0f)
            fRatio = 1.0f;
        else if (fRatio < 0.0f)
            fRatio = 0.0f;
        const double dRatio = fRatio;
        LvlParams[1].SetNumber(dRatio);
        movie.pObjectInterface->Invoke(movie.value.pObj, nullptr, "SetLevel", LvlParams, 2, movie.IsDisplayObject());
    }
}
}   // namespace f4m_1412985d0
