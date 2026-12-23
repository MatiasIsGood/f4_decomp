// src/f4staging/f4blk_1427c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427c5990
namespace f4m_1427c5990 {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* DAT_1438c4af0;
extern const char* DAT_1438c4998;
extern const char* DAT_1438c4a88;
extern const char* DAT_1438c4978;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c46f8;
extern const char* DAT_1438c46e0;
extern const char* DAT_1438c4b00;
extern const char* DAT_1438c49a0;
extern const char* DAT_1438c4a58;
extern const char* DAT_1438c4b08;
extern const char* DAT_1438c49a8;
extern const char* DAT_1438c49b0;
extern const char* DAT_1438c4a38;
extern const char* DAT_1438c4a40;
extern const char* DAT_1438c4a48;
extern const char* DAT_1438c4a50;
extern const char* DAT_1438c4b20;
extern const char* DAT_1438c4a08;
extern const char* DAT_1438c4b10;
extern const char* DAT_1438c4a18;
extern const char* DAT_1438c4a68;
extern const char* DAT_1438c4af8;
extern const char* DAT_1438c4a20;
extern const char* DAT_1438c4a30;
extern const char* DAT_1438c4ad8;
extern const char* DAT_1438c4a60;

void FUN_1427c4fc0(JsonValue* schema);
JsonValue* FUN_141489d80(JsonValue* value, int32_t type);
JsonValue* FUN_141489a10(JsonValue* destination, const JsonValue* value);
JsonValue* FUN_14148b6d0(JsonValue* value, const char* key);
JsonValue* FUN_14148aae0(JsonValue* destination, JsonValue* value);
void FUN_141491770(JsonValue* value);
void FUN_14148a8b0(JsonValue* value);

JsonValue* FUN_14296f350(JsonValue* property, const char* extension);
JsonValue* FUN_14296f170(JsonValue* property);
JsonValue* FUN_14296f1c0(JsonValue* property);
JsonValue* FUN_14296f300(JsonValue* property);
JsonValue* FUN_14296f030(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* FUN_14296ed90(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* FUN_14296fa70(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* FUN_14296fcf0(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* FUN_14296f0e0(JsonValue* property, const char* label, const char* description);
JsonValue* FUN_14296f580(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = FUN_141489a10(&copy, configuredProperty);
    FUN_14148aae0(FUN_14148b6d0(schema, key), value);
    FUN_141491770(&property);
}

void FUN_1427c5990(JsonValue* schema)
{
    FUN_1427c4fc0(schema);
    JsonValue property;
    JsonValue copy;
    FUN_141489d80(&property, 0);

    PublishProperty(schema, property, copy, DAT_1438c4998,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Enable", "Whether blood is enabled"), DAT_1438c4af0));

    PublishProperty(schema, property, copy, DAT_1438c4978,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f350(&property, "dds"),
            "Base Texture", "Path to the base texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4980,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f350(&property, "dds"),
            "Palette", "Path to the palette texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46f8,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f350(&property, "dds"),
            "Envmap Mask", "Path to the environment map mask texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46e0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f350(&property, "dds"),
            "Normal", "Path to the normal texture"), DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c49a0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Enable", "Whether effect lighting is enabled"), DAT_1438c4b00));

    PublishProperty(schema, property, copy, DAT_1438c4a58,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Influence", "Material lighting influence"), DAT_1438c4b00));

    PublishProperty(schema, property, copy, DAT_1438c49a8,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Alpha", "Whether falloff settings drive alpha"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c49b0,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Color", "Whether falloff settings drive color"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a38,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Start Angle", "Falloff start angle"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a40,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Start Opacity", "Falloff start opacity"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a48,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Stop Angle", "Falloff stop angle"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a50,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Stop Opacity", "Falloff stop opacity"), DAT_1438c4b08));

    PublishProperty(schema, property, copy, DAT_1438c4a08,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Alpha", "Grayscale to palette alpha"), DAT_1438c4b20));

    PublishProperty(schema, property, copy, DAT_1438c4a18,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f170(&property),
            "Soft", "Whether softness is enabled"), DAT_1438c4b10));

    PublishProperty(schema, property, copy, DAT_1438c4a68,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 9999.0f, 3), 0.0f, 9999.0f, 1.0f, 1),
            "Depth", "Material softness depth"), DAT_1438c4b10));

    PublishProperty(schema, property, copy, DAT_1438c4a20,
        FUN_14296f580(FUN_14296f0e0(FUN_14296f300(&property),
            "Base Color", "Base color for material"), DAT_1438c4af8));

    PublishProperty(schema, property, copy, DAT_1438c4a30,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 360.0f, 3), 0.0f, 360.0f, 0.01f, 2),
            "Color Scale", "Base color scale for material"), DAT_1438c4af8));

    PublishProperty(schema, property, copy, DAT_1438c4a60,
        FUN_14296f580(FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 16.0f, 3), 0.0f, 16.0f, 1.0f, 1),
            "Min LOD", "Min LOD"), DAT_1438c4ad8));

    FUN_14148a8b0(&property);
}
}   // namespace f4m_1427c5990
