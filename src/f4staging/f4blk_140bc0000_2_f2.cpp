// src/f4staging/f4blk_140bc0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bc2040
namespace f4m_140bc2040 {
struct MovieObjectInterface;
struct PipboySettings;

struct MovieValue {
    MovieObjectInterface* objectInterface;
    enum ValueType {
        Undefined = 0,
        Boolean = 2,
        UInt = 4,
        Number = 5,
        DisplayObject = 10,
        ManagedBit = 0x40,
        TypeMask = 0x8f
    };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        void* object;
    } data;
    void* movie;

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsManaged() const { return (type & ManagedBit) != 0; }
    void Release();
};

void FUN_1420b9c80(MovieObjectInterface*, MovieValue* reference, void* object);
bool FUN_1420d05e0(MovieObjectInterface*, void* object, const char* name, MovieValue*, bool isDisplayObject);
bool FUN_1420a5b50(MovieObjectInterface*, void* array, uint32_t index, MovieValue*);

inline void MovieValue::Release()
{
    if (IsManaged())
        FUN_1420b9c80(objectInterface, this, data.object);
}

struct OptionList {
    MovieValue option;
    MovieValue property;

    void Get(const MovieValue* args, uint32_t index, uint32_t id)
    {
        FUN_1420a5b50(args->objectInterface, args->data.object, index, &option);
        Set("ID", id);
    }

    void Set(const char* name, uint32_t number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::UInt;
        property.data.integer = number;
        SetProperty(name);
    }

    void Set(const char* name, double number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Number;
        property.data.number = number;
        SetProperty(name);
    }

    void Set(const char* name, bool enabled)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Boolean;
        property.data.boolean = enabled;
        SetProperty(name);
    }

    void SetProperty(const char* name)
    {
        FUN_1420d05e0(option.objectInterface, option.data.object, name, &property, option.IsDisplayObject());
        property.Release();
    }

};

extern float DAT_1436d4d50, DAT_1437826d0, DAT_1437826e8;
extern float DAT_1436d4d68, DAT_1437826a0, DAT_1437826b8;
extern float DAT_1436d4d80, DAT_143782640, DAT_143782658;
extern float DAT_1436d8b68, DAT_1436d8b08, DAT_1436d8b20;
extern bool DAT_143782760, DAT_143796150, DAT_1437825b0;
extern float DAT_143782628;
extern int32_t DAT_143806738, DAT_143806750, DAT_143806768;
extern float DAT_1438ca440, DAT_1438ca458, DAT_1438ca470;
extern PipboySettings* DAT_1458d0ae0;

bool FUN_1412b3470(PipboySettings*);
bool FUN_1412b3460(PipboySettings*);
uint32_t FUN_140a09d20();
uint32_t FUN_140a09d10();

inline float Normalize(float current, float min, float max)
{
    float result = (current - min) / (max - min);
    const float upperBound = 1.0f;
    if (result > 0.0f) {
        if (!(result < upperBound))
            return upperBound;
    } else {
        result = 0.0f;
    }
    return result;
}

void FUN_140bc2040(void*, const MovieValue* options)
{
    OptionList list;
    list.option.objectInterface = nullptr;
    list.option.type = MovieValue::Undefined;

    list.Get(options, 0, 10);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d4d50, DAT_1437826d0, DAT_1437826e8)));
    list.Set("defaultVal", 0.3077);
    list.Get(options, 1, 11);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d4d68, DAT_1437826a0, DAT_1437826b8)));
    list.Set("defaultVal", 0.2857);
    list.Get(options, 2, 12);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d4d80, DAT_143782640, DAT_143782658)));
    list.Set("defaultVal", 0.3571);
    list.Get(options, 3, 13);
    list.Set("value", static_cast<double>(Normalize(DAT_1436d8b68, DAT_1436d8b08, DAT_1436d8b20)));
    list.Set("defaultVal", 0.53);

    list.Get(options, 4, 14);
    list.Set("value", static_cast<double>(DAT_143782760 ? 1.0 : 0.0));
    list.Set("defaultVal", 1.0);
    list.Get(options, 5, 15);
    list.Set("value", static_cast<double>(DAT_143796150 ? 1.0 : 0.0));
    list.Set("defaultVal", 1.0);
    list.Get(options, 6, 16);
    list.Set("value", static_cast<double>(FUN_1412b3470(DAT_1458d0ae0) ? 1.0 : 0.0));
    list.Set("defaultVal", 0.0);
    list.Get(options, 7, 17);
    list.Set("value", static_cast<double>(FUN_1412b3460(DAT_1458d0ae0) ? 1.0 : 0.0));
    list.Set("defaultVal", 0.0);
    list.Get(options, 8, 18);
    list.Set("value", static_cast<double>(DAT_1437825b0 ? 1.0 : 0.0));
    list.Set("defaultVal", 1.0);
    list.Get(options, 9, 19);
    list.Set("value", FUN_140a09d20());
    list.Set("defaultVal", FUN_140a09d10());
    list.Get(options, 10, 20);
    list.Set("value", static_cast<double>(DAT_143782628));
    list.Set("defaultVal", 1.0);

    const float channelScale = 1.0f / 255.0f;
    list.Get(options, 11, 21);
    list.Set("value", static_cast<double>(DAT_143806738 * channelScale));
    list.Set("defaultVal", static_cast<double>(18.0 / 255.0));
    list.Set("hudColorUpdate", true);
    list.Get(options, 12, 22);
    list.Set("value", static_cast<double>(DAT_143806750 * channelScale));
    list.Set("defaultVal", 1.0);
    list.Set("hudColorUpdate", true);
    list.Get(options, 13, 23);
    list.Set("value", static_cast<double>(DAT_143806768 * channelScale));
    list.Set("defaultVal", static_cast<double>(21.0 / 255.0));
    list.Set("hudColorUpdate", true);

    list.Get(options, 14, 24);
    list.Set("value", static_cast<double>(DAT_1438ca440));
    list.Set("defaultVal", static_cast<double>(0.08f));
    list.Set("pipboyColorUpdate", true);
    list.Get(options, 15, 25);
    list.Set("value", static_cast<double>(DAT_1438ca458));
    list.Set("defaultVal", 1.0);
    list.Set("pipboyColorUpdate", true);
    list.Get(options, 16, 26);
    list.Set("value", static_cast<double>(DAT_1438ca470));
    list.Set("defaultVal", static_cast<double>(0.09f));
    list.Set("pipboyColorUpdate", true);

    list.option.Release();
}
}   // namespace f4m_140bc2040
