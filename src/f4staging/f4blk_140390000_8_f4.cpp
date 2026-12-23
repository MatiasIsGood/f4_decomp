// src/f4staging/f4blk_140390000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140398880
namespace f4m_140398880 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A texture file name.  src: PC_PDB_2019 (class name)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};
// A form's model.  src: PC_PDB_2019 (class name)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    uint8_t pad08[0x28];
};
// The weathers a climate picks from.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeatherList : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeatherList();
    virtual ~TESWeatherList();
    uint8_t pad08[0x8];
};

// A world's sky: its weathers, sun, moons and their timings.  src: PC_PDB_2019 (class name, field names)
class TESClimate : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESClimate();
    virtual ~TESClimate();
    TESModel mNightSky;
    TESWeatherList weatherList;
    TESTexture txSkyObjects[2];
    // Sunrise and sunset times, volatility, and the moons byte (bits 0-5: phase length).  src: PC_PDB_2019 (field
    // name); meaning src: modding community (CLIMATE_DATA)
    unsigned char ucData[6];
};

TESClimate::TESClimate()
{
    formType = 0x3a;
    memset(ucData, 0, sizeof(ucData));
    ucData[5] = (ucData[5] & 0xc3) | 3;
}
}   // namespace f4m_140398880

// @f4 0x140398c40
namespace f4m_140398c40 {
class MemoryManager {
  public:
    void *Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void *memory, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);

static inline MemoryManager &GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString {
    const char *data;

  public:
    BSFixedString &operator=(const char *);
};

class TESForm;
class BaseFormComponent {
  public:
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
};
class TESForm : public BaseFormComponent {
  public:
    virtual ~TESForm();
    static TESForm *FUN_140152c90(unsigned id);
    void *SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESWeather : public TESForm {};
struct TextureContext {
    unsigned previous;
    TextureContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 98; }
    ~TextureContext() { DAT_146a8c9c0 = previous; }
};
struct TESTexture : BaseFormComponent {
    BSFixedString TextureName;
    void SetTextureName(const char *name) {
        TextureContext context;
        TextureName = name;
    }
};
namespace BSResource {
struct ID;
}
struct TESModel : BaseFormComponent {
    virtual const char *GetModel() const;
    virtual void SetModel(const char *);
    BSFixedString cModel;
    BSResource::ID *pTexturesA, *pMaterialsA;
    unsigned *pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class TESGlobal;
struct WeatherEntry {
    TESWeather *weather;
    unsigned chance;
    TESGlobal *chanceVar;
    void *operator new(size_t size) throw() { return GetMemoryManager().Allocate(size, 0, false); }
    void operator delete(void *ptr) { GetMemoryManager().Deallocate(ptr, false); }
    WeatherEntry() : weather(0), chance(0), chanceVar(0) {}
};
typedef BSSimpleList<WeatherEntry *> WeatherList;
extern void FUN_1403994b0(WeatherList *, void *, void *);
struct WeatherNode : WeatherList {
    ~WeatherNode() { FUN_1403994b0(this, 0, 0); }
    void operator delete(void *p) { GetMemoryManager().Deallocate(p, false); }
    void *operator new(size_t size) throw() { return GetMemoryManager().Allocate(size, 0, false); }
    explicit WeatherNode(WeatherEntry *entry) {
        m_item = entry;
        m_pkNext = 0;
    }
};

class TESClimate : public TESForm {
  public:
    TESModel mNightSky;
    WeatherList weatherList;
    TESTexture txSkyObjects[2];
    unsigned char ucData[6];
    void MakeDefault();
};

// src: PC_PDB_2019 0x140398c40
void TESClimate::MakeDefault() {
    txSkyObjects[0].SetTextureName("Sky\\Sun.dds");
    txSkyObjects[1].SetTextureName("Sky\\SunGlare.dds");
    mNightSky.SetModel("Sky\\Stars.nif");
    ucData[0] = 36;
    ucData[1] = 42;
    ucData[2] = 108;
    ucData[3] = 114;
    ucData[4] = 0;
    ucData[5] = 0x80 | 0x40 | 3;

    while (weatherList.m_pkNext) {
        WeatherList *next = weatherList.m_pkNext->m_pkNext;
        weatherList.m_pkNext->m_pkNext = 0;
        delete static_cast<WeatherNode *>(weatherList.m_pkNext);
        weatherList.m_pkNext = next;
    }
    weatherList.m_item = 0;
    WeatherEntry *entry = new WeatherEntry;
    entry->weather = dynamic_cast<TESWeather *>(TESForm::FUN_140152c90(0x15e));
    entry->chance = 100;
    if (entry->weather) {
        if (weatherList.m_item) {
            WeatherList *node = new WeatherNode(weatherList.m_item);
            node->m_pkNext = weatherList.m_pkNext;
            weatherList.m_pkNext = node;
        }
        weatherList.m_item = entry;
    } else {
        delete entry;
    }
}
}   // namespace f4m_140398c40
