// src/f4staging/f4blk_1427c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427c62b0
namespace f4m_1427c62b0 {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* DAT_1438c4a88;
extern const char* DAT_1438c46d8;
extern const char* DAT_1438c46e0;
extern const char* DAT_1438c4980;
extern const char* DAT_1438c46e8;
extern const char* DAT_1438c4700;
extern const char* DAT_1438c4708;
extern const char* DAT_1438c4710;
extern const char* DAT_1438c4a90;
extern const char* DAT_1438c47a8;
extern const char* DAT_1438c4a98;
extern const char* DAT_1438c47b0;
extern const char* DAT_1438c47b8;
extern const char* DAT_1438c4aa0;
extern const char* DAT_1438c4890;
extern const char* DAT_1438c47c0;
extern const char* DAT_1438c4aa8;
extern const char* DAT_1438c47c8;
extern const char* DAT_1438c47d0;
extern const char* DAT_1438c4ab8;
extern const char* DAT_1438c47f8;
extern const char* DAT_1438c4800;
extern const char* DAT_1438c4808;
extern const char* DAT_1438c4810;
extern const char* DAT_1438c4818;
extern const char* DAT_1438c4820;
extern const char* DAT_1438c4828;
extern const char* DAT_1438c4830;
extern const char* DAT_1438c4838;
extern const char* DAT_1438c4840;
extern const char* DAT_1438c4848;
extern const char* DAT_1438c4a70;
extern const char* DAT_1438c4850;
extern const char* DAT_1438c4ac0;
extern const char* DAT_1438c4858;
extern const char* DAT_1438c4860;
extern const char* DAT_1438c4868;
extern const char* DAT_1438c4ab0;
extern const char* DAT_1438c4870;
extern const char* DAT_1438c4888;
extern const char* DAT_1438c48a8;
extern const char* DAT_1438c48b0;
extern const char* DAT_1438c48b8;
extern const char* DAT_1438c4ae8;
extern const char* DAT_1438c48c8;
extern const char* DAT_1438c4ad0;
extern const char* DAT_1438c48e8;
extern const char* DAT_1438c48f0;
extern const char* DAT_1438c48f8;
extern const char* DAT_1438c4900;
extern const char* DAT_1438c4908;
extern const char* DAT_1438c4910;
extern const char* DAT_1438c4918;
extern const char* DAT_1438c4ad8;
extern const char* DAT_1438c4930;
extern const char* DAT_1438c4938;
extern const char* DAT_1438c4940;
extern const char* DAT_1438c4ae0;
extern const char* DAT_1438c4948;
extern const char* DAT_1438c4950;
extern const char* DAT_1438c4958;
extern const char* DAT_1438c4960;
extern const char* DAT_1438c4968;
extern const char* DAT_1438c4970;
extern const char* DAT_1438c4b20;
extern const char* DAT_1438c4b18;
extern const char* DAT_1438c49e0;
extern const char* DAT_1438c49f0;
extern const char* DAT_1438c49d0;
extern const char* DAT_1438c49d8;
extern const char* DAT_1438c49f8;
extern const char* DAT_1438c4a00;
extern const char* const DAT_1438c4b48[];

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

void FUN_1427c62b0(JsonValue* schema)
{
    FUN_1427c4fc0(schema);
    JsonValue property;
    JsonValue copy;
    FUN_141489d80(&property, 0);

    PublishProperty(schema, property, copy, DAT_1438c46d8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "dds"),
                "Diffuse", "Path to the diffuse texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46e0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "dds"),
                "Normal", "Path to the normal texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4980,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "dds"),
                "Palette", "Path to the palette texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c46e8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "dds"),
                "Smoothness/Specular mask", "Path to the smoothness mask/specular mask texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4700,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "dds"),
                "Glow", "Path to the glow or other specialty texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4708,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "dds"),
                "InnerLayer", "Path to the inner layer texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c4710,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "dds"),
                "Wrinkles", "Path to the wrinkles texture"),
            DAT_1438c4a88));

    PublishProperty(schema, property, copy, DAT_1438c47a8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Editor Alpha Test Ref", "Whether to enable editor alpha test ref"),
            DAT_1438c4a90));

    PublishProperty(schema, property, copy, DAT_1438c47b0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Rim Lighting", "Whether or not rim lighting is enabled"),
            DAT_1438c4a98));

    PublishProperty(schema, property, copy, DAT_1438c47b8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296f1c0(&property), 0.1f, 1e+01f, 0.1f, 1),
                "Power", "Rim lighting power"),
            DAT_1438c4a98));

    PublishProperty(schema, property, copy, DAT_1438c4890,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Back lighting", "Back lighting"),
            DAT_1438c4aa0));

    PublishProperty(schema, property, copy, DAT_1438c47c0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296f1c0(&property), 0.0f, 1e+03f, 0.01f, 2),
                "Power", "Back lighting power"),
            DAT_1438c4aa0));

    PublishProperty(schema, property, copy, DAT_1438c47c8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Subsurface Lighting", "Whether or not subsurface lighting is enabled"),
            DAT_1438c4aa8));

    PublishProperty(schema, property, copy, DAT_1438c47d0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296f1c0(&property), 0.0f, 1e+01f, 0.1f, 1),
                "Rolloff", "Subsurface lighting rolloff"),
            DAT_1438c4aa8));

    PublishProperty(schema, property, copy, DAT_1438c47f8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Specular", "Whether Specular is enabled"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4800,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f300(&property),
                "Specular color", "Specular color"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4808,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 255.0f, 3), 0.0f, 1e+01f, 0.01f, 2),
                "Specular Scale", "Specular Scale"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4810,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Smoothness", "Smoothness scale"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4818,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Fresnel Power", "Base Fresnel Power"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4820,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4828,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Power Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4830,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Min Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4838,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Env Map Scale", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4840,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Fresnel Power", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4848,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Metalness", "World Wetness Control Parms"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4a70,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f350(&property, "bgsm"),
                "RootMaterialPath", "Path to the root bgsm file"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4850,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Anisotropic lighting", "Whether anisotropic lighting is enabled"),
            DAT_1438c4ab8));

    PublishProperty(schema, property, copy, DAT_1438c4858,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Emit", "Whether emittance is enabled"),
            DAT_1438c4ac0));

    PublishProperty(schema, property, copy, DAT_1438c4860,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f300(&property),
                "Color", "Emittance is color"),
            DAT_1438c4ac0));

    PublishProperty(schema, property, copy, DAT_1438c4868,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Scale", "Emittance scale"),
            DAT_1438c4ac0));

    PublishProperty(schema, property, copy, DAT_1438c4870,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Model Space Normals", "Whether model space normals are enabled"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4888,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "External emittance", "External emittance"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48a8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Hide Secret", "Hide secret... yeah, no clue"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48b0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Cast Shadows", "Whether this casts shadows"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48b8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Dissolve Fade", "Dissolve Fade"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c48c8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Apply Glowmap to Emit", "Apply glowmap to emittance"),
            DAT_1438c4ae8));

    PublishProperty(schema, property, copy, DAT_1438c48e8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fcf0(&property, DAT_1438c4b48, 4),
                "Type", "Type of parallax"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c48f0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Height Scale", "Parallax occlusion height scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c48f8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296f030(&property, 1, 320, 3), 1.0f, 3.2e+02f, 1.0f, 0),
                "Num Steps", "Parallax occlusion max pases"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4900,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer U Scale", "Parallax inner layer U scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4908,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer V Scale", "Parallax inner layer V scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4910,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Refraction Scale", "Parallax inner refraction scale"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4918,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 5.0f, 5e+02f, 3), 5.0f, 5e+02f, 0.1f, 1),
                "Layer Thickness", "Parallax layer thickness"),
            DAT_1438c4ad0));

    PublishProperty(schema, property, copy, DAT_1438c4930,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Window", "Window environment mapping"),
            DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4938,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Eye", "Eye environment mapping"),
            DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4940,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Light Fade", "Environment mapping light fade"),
            DAT_1438c4ad8));

    PublishProperty(schema, property, copy, DAT_1438c4948,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Hair", "Whether or not hair is enabled"),
            DAT_1438c4ae0));

    PublishProperty(schema, property, copy, DAT_1438c4950,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f300(&property),
                "Hair Tint", "Hair tint color"),
            DAT_1438c4ae0));

    PublishProperty(schema, property, copy, DAT_1438c4958,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Enable Tree", "Whether or not tree is enabled"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4960,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Enable Facegen", "Whether or not facegen is enabled"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4968,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Skin Tint", "Whether or not this is a skin tint material"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4970,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Tessellate", "Whether or not this object should be tessellated"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4b18,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 3.6e+02f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Scale", "Grayscale to palette scale"),
            DAT_1438c4b20));

    PublishProperty(schema, property, copy, DAT_1438c49e0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 1),
                "PN Triangles Scale", "0 ==  flat tessellation, 1 == full PN Triangles."),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49f0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.01f, 1e+06f, 3), 0.01f, 1e+06f, 1.0f, 1),
                "Distance(m) at which Tessellation starts to fade in", "## is distance in meters"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49d0,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, -1.0f, 1.0f, 3), -1.0f, 1.0f, 0.01f, 1),
                "Displacement Texture  Bias", "Value to add to the displacement before scale."),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49d8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296fa70(FUN_14296ed90(&property, 0.0f, 2e+01f, 3), 0.0f, 1.0f, 0.01f, 1),
                "Displacement Texture Scale", "Value to multiply the biased displacement by before offsetting tessellated verts"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c49f8,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Needs Dominant UV", "Whether or not this mesh needs dominant data generated for displacement"),
            DAT_1438c4ab0));

    PublishProperty(schema, property, copy, DAT_1438c4a00,
        FUN_14296f580(
            FUN_14296f0e0(FUN_14296f170(&property),
                "Needs Crackfree Normals", "Whether or not this mesh needs crackfree normals data generated"),
            DAT_1438c4ab0));

    FUN_14148a8b0(&property);
}
}   // namespace f4m_1427c62b0
