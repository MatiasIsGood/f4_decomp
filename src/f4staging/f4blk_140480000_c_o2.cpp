// src/f4staging/f4blk_140480000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14048c060
namespace f4m_14048c060 {
uint64_t FUN_14048c060(uint64_t arg1, uint64_t arg2, float arg3)
{
    uint64_t result;
    if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) >= static_cast<int32_t>(2))) {
        const float value181 = *reinterpret_cast<const float*>(arg1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + 0xdb + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + 0xdb) * 8));
        if (!(!(arg3 >= value181))) {
            const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))))) * 8) + 0xda8);
            result = value271;
        } else {
            result = static_cast<uint64_t>(0);
        }
    } else {
        result = static_cast<uint64_t>(0);
    }
    return result;
}
}   // namespace f4m_14048c060

// @f4 0x14048c090
namespace f4m_14048c090 {
extern void* const DAT_142c8a428[];
extern void* const DAT_142c8a3c8[];

struct WeatherTexture
{
    void* const* vtable;
    const char* path;
};

struct WeatherArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct WeatherArrayCount
{
    uint32_t count;
};

struct AmbientColorSet
{
    uint32_t directionalColors[6];
    uint32_t ambientColor;
    float ambientScale;
};

struct WeatherModel
{
    void* const* vtable;
    const char* path;
};

struct WeatherForm
{
    void* const* vtable;
    void* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    void* formData;
    WeatherTexture cloudTextures[32];
    uint8_t cloudSpeeds[2][32];
    uint32_t cloudColors[32][8];
    float cloudAlphas[32][8];
    uint32_t disabledCloudLayers;
    float fogSettings[23];
    uint32_t weatherColors[16][8];
    uint32_t imageSpaceColors[3][8];
    float cloudScales[32];
    WeatherArrayStorage firstArray;
    WeatherArrayStorage secondArray;
    void* imageSpace;
    void* precipitation;
    WeatherArrayStorage effects;
    WeatherArrayCount effectCount;
    uint32_t effectFlags;
    uint32_t dayPhaseCount;
    void* colorModifiers[16];
    AmbientColorSet ambientColors[8];
    WeatherModel model;

    WeatherForm* FUN_14048c090();
};

void FUN_140151e30(WeatherForm* form);
void FUN_140169080(WeatherTexture* texture);
void FUN_141b10fd0(WeatherArrayStorage* storage);
void FUN_141b10d00(WeatherArrayCount* size);
void FUN_14018b4c0(AmbientColorSet* colors);
void FUN_14015fd20(WeatherModel* model);
void FUN_14048d700(WeatherForm* weather);

WeatherForm* WeatherForm::FUN_14048c090()
{
    FUN_140151e30(this);
    this->vtable = DAT_142c8a428;
    char* component = reinterpret_cast<char*>(cloudTextures);
    int remaining = 31;
    do
    {
        WeatherTexture* texture = reinterpret_cast<WeatherTexture*>(component);
        FUN_140169080(texture);
        texture->vtable = DAT_142c8a3c8;
        component += sizeof(WeatherTexture);
    } while (--remaining >= 0);
    this->firstArray.entries = 0;
    this->firstArray.capacity = 0;
    this->secondArray.entries = 0;
    this->secondArray.capacity = 0;
    this->imageSpace = 0;
    this->precipitation = 0;
    FUN_141b10fd0(&this->effects);
    FUN_141b10d00(&this->effectCount);
    component = reinterpret_cast<char*>(ambientColors);
    remaining = 7;
    do
    {
        FUN_14018b4c0(reinterpret_cast<AmbientColorSet*>(component));
        component += sizeof(AmbientColorSet);
    } while (--remaining >= 0);
    FUN_14015fd20(&this->model);
    this->formType = 0x39;
    FUN_14048d700(this);
    return this;
}
}   // namespace f4m_14048c090

// @f4 0x14048c170
namespace f4m_14048c170 {
// External helpers used to initialise and tear down this form's subobjects.
void FUN_14048d960(void* obj);
void FUN_14015fd60(void* obj);
void FUN_14048e9a0(void* obj);
void FUN_1401690c0(void* obj);
void FUN_140152030(void* obj);
void FUN_141b10fc0(void* obj);
void FUN_141b11250(void* obj);

// One element of the fixed sky-static table held by a weather form.
struct SkyStaticEntry {
    char storage[0x10];
};

// The small array bookkeeping block that follows the heap allocator.
struct WeatherArrayBase {
    uint32_t size;
};

class TESWeather {
public:
    virtual ~TESWeather();

    virtual void unimplementedVirtual();  // src: RTTI (TESWeather vtable)

    char beforeSkyStatics[0x20];                    // 0x008
    SkyStaticEntry skyStatics[32];                  // 0x028
    char beforeSubobjects[0xdc8 - 0x228];           // 0x228
    char subobjectdc8[0x10];                        // 0xdc8
    BSTArrayHeapAllocator allocator;                // 0xdd8
    WeatherArrayBase arrayBase;                     // 0xde8
    char beforeFieldF78[0xf78 - 0xdec];             // 0xdec
    char fieldF78[0x10];                            // 0xf78
};

TESWeather::~TESWeather() {
    FUN_14048d960(this);
    FUN_14015fd60(&this->fieldF78);

    if (this->allocator.data != 0) {
        this->allocator.Deallocate();
        this->arrayBase.size = 0;
    }

    FUN_141b10fc0(&this->arrayBase);
    FUN_141b11250(&this->allocator);
    FUN_14048e9a0(&this->subobjectdc8);

    char* entry = &this->skyStatics[0].storage[0] + 0x200;
    for (int i = 31; i >= 0; --i) {
        entry -= 0x10;
        FUN_1401690c0(entry);
    }

    FUN_140152030(this);
}
}   // namespace f4m_14048c170

// @f4 0x14048c220
namespace f4m_14048c220 {
class FUN_14048c220_Class
{
public:
    uint32_t FUN_14048c220(uint32_t index, int32_t kind) const;

    uint8_t unknown000[0x268];
    uint32_t values[0x2E2];
    uint32_t count;
};

uint32_t FUN_14048c220_Class::FUN_14048c220(uint32_t index, int32_t kind) const
{
    uint32_t result;
    if (kind == 1)
        result = 0x9b9b9b;
    else if (kind == 3)
        result = 0x1c140f;
    else
        result = kind == 0 ? 0x5b4b46 : 0x6c5953;

    uint32_t total = count;
    if (total != 0)
    {
        if (index >= total)
            index = 0;
        result = values[(int64_t)kind + (uint64_t)index * 8];
    }
    return result;
}
}   // namespace f4m_14048c220

// @f4 0x14048c280
namespace f4m_14048c280 {
// Reasoned: a table of 32-bit values with 8 columns at 0x268 (row count at 0xdf0); sets one in range.
struct FUN_14048c280_Table
{
    void FUN_14048c280(uint32_t row, int32_t column, uint32_t value);

    uint8_t  unk000[0x268];
    uint32_t values[1][8]; // 0x268
    uint8_t  pad[0xdf0 - 0x268 - 0x20];
    uint32_t rows;         // 0xdf0
};

void FUN_14048c280_Table::FUN_14048c280(uint32_t row, int32_t column, uint32_t value)
{
    if (row < rows)
        values[row][column] = value;
}
}   // namespace f4m_14048c280

// @f4 0x14048c2b0
namespace f4m_14048c2b0 {
struct Object
{
    uint8_t unknown000[0x668];
    float values[1];
    uint8_t unknown66c[0x784];
    uint32_t count;
};

extern float DAT_142c48d60;

float FUN_14048c2b0(Object* object, uint32_t index, int32_t offset)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        if (index >= count)
            index = 0;
        uint64_t position = (uint64_t)offset + (uint64_t)index * 8;
        return object->values[position];
    }
    return DAT_142c48d60;
}
}   // namespace f4m_14048c2b0
