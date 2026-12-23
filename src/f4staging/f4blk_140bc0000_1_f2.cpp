// src/f4staging/f4blk_140bc0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bc1170
namespace f4m_140bc1170 {
struct MovieObjectInterface;

struct MovieValue {
    MovieObjectInterface* objectInterface;
    enum ValueType {
        Undefined = 0,
        Boolean = 2,
        UInt = 4,
        Number = 5,
        String = 6,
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
        const char* text;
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

    void Read(const MovieValue* args, uint32_t index)
    {
        FUN_1420a5b50(args->objectInterface, args->data.object, index, &option);
    }

    void Set(const char* name, const char* text)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::String;
        property.data.text = text;
        SetProperty(name);
    }

    void Get(const MovieValue* args, uint32_t index, uint32_t id)
    {
        Read(args, index);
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

extern bool DAT_143795de0, DAT_14379a678, DAT_14379a660, DAT_143846340;
extern bool DAT_1437825c8, DAT_1437825e0, DAT_1437825f8, DAT_143782610, DAT_14378e510;
extern float DAT_14379a6c0, DAT_14379a6a8, DAT_1437827a8, DAT_1437827c0;
extern float DAT_14379a6f0, DAT_14379a6d8, DAT_143782778, DAT_143782790;
extern float DAT_143789d08;
extern void* DAT_145a5f668;
bool FUN_141b2bf70(void*);
unsigned FUN_140bbd1e0(void*);

// Populates the gameplay settings shown in the options menu.
// src: difficulty guide text and autosave interval choices
void FUN_140bc1170(void* menu, const MovieValue* options)
{
    OptionList list;
    list.option.objectInterface = nullptr;
    list.option.type = MovieValue::Undefined;
    uint32_t difficulty = FUN_140bbd1e0(menu);
    list.Get(options, 0, 0);
    list.Set("value", difficulty);
    list.Set("defaultVal", 2.0);
    list.Set("guideText", DAT_143795de0 ? "$SettingDifficultyGuideText_HC" : "$SettingDifficultyGuideText");
    list.Set("difficultyUpdate", true);
    list.Get(options, 1, 1);
    list.Set("value", DAT_14379a678 ? 1.0 : 0.0);
    list.Set("defaultVal", 0.0);
    list.Get(options, 2, 2);
    if (FUN_141b2bf70(DAT_145a5f668)) {
        list.Set("value", double(Normalize(DAT_14379a6c0, DAT_1437827a8, DAT_1437827c0)));
        list.Set("defaultVal", double(Normalize(DAT_14379a6a8, DAT_1437827a8, DAT_1437827c0)));
    } else {
        list.Set("value", double(Normalize(DAT_14379a6f0, DAT_143782778, DAT_143782790)));
        list.Set("defaultVal", double(Normalize(DAT_14379a6d8, DAT_143782778, DAT_143782790)));
    }
    list.Get(options, 3, 3);
    list.Set("value", DAT_14379a660 ? 1.0 : 0.0);
    list.Set("defaultVal", 1.0);
    list.Get(options, 4, 4);
    list.Set("value", DAT_143846340 ? 1.0 : 0.0);
    list.Set("defaultVal", 1.0);

    bool allowSaving = difficulty != 6;
    list.Read(options, 5);
    if (allowSaving) {
        list.Set("ID", 5u);
        list.Set("value", DAT_1437825c8 ? 1.0 : 0.0);
        list.Set("defaultVal", 1.0);
    }
    list.Read(options, 6);
    if (allowSaving) {
        list.Set("ID", 6u);
        list.Set("value", DAT_1437825e0 ? 1.0 : 0.0);
        list.Set("defaultVal", 1.0);
    }
    list.Read(options, 7);
    if (allowSaving) {
        list.Set("ID", 7u);
        list.Set("value", DAT_1437825f8 ? 1.0 : 0.0);
        list.Set("defaultVal", 1.0);
    }
    list.Read(options, 8);
    if (allowSaving) {
        list.Set("ID", 8u);
        if (!DAT_143782610) list.Set("value", 6.0);
        else if (DAT_143789d08 == 5.0f) list.Set("value", 0.0);
        else if (DAT_143789d08 == 10.0f) list.Set("value", 1.0);
        else if (DAT_143789d08 == 15.0f) list.Set("value", 2.0);
        else if (DAT_143789d08 == 30.0f) list.Set("value", 3.0);
        else if (DAT_143789d08 == 45.0f) list.Set("value", 4.0);
        else if (DAT_143789d08 == 60.0f) list.Set("value", 5.0);
        list.Set("defaultVal", 1.0);
    }
    list.Get(options, 9, 9);
    list.Set("value", DAT_14378e510 ? 1.0 : 0.0);
    list.Set("defaultVal", 0.0);
    list.option.Release();
}
}   // namespace f4m_140bc1170
