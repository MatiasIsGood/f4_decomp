// src/f4staging/f4blk_140060000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>

// @f4 0x14006df40
namespace f4m_14006df40 {
class DynamicMemoryManagementPol;
template<class Char, int Limit, class Policy> class BSStringT {
public:
    Char *pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char *text, size_t length);
};
class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};
extern int FormatBSString(BSString *, const char *, ...);
extern TESForm *FUN_140152eb0(const char *);
class TESGlobal : public TESForm {
public:
    BSString cFormEditorID;
    float fValue;
};
class ActorValueInfo : public TESForm {
public:
    char valueDefinition[0x14c];
    unsigned uFlags;
    bool IsPercentage() const { return (uFlags >> 23) & 1; }
};
struct EffectSettingData {
    unsigned iFlags;
    char properties[0x64];
    ActorValueInfo *pPrimaryAV;
    bool HasFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class EffectSetting : public TESForm {
public:
    char components[0x50];
    EffectSettingData data;
};
struct EffectItemData { float fMagnitude; int iArea, iDuration; };
struct EffectItem {
    EffectItemData data;
    EffectSetting *pEffectSetting;
    float GetMagnitude() const { return pEffectSetting->data.HasFlag(10) ? 0 : data.fMagnitude; }
    unsigned GetDuration() const { return pEffectSetting->data.HasFlag(9) ? 0 : data.iDuration; }
    int GetArea() const { return pEffectSetting->data.HasFlag(11) ? 0 : data.iArea; }
};
namespace {
class EffectItemReplaceTagsFunc {
public:
    BSString result;
    EffectItem *item;
    const char *prefix, *suffix;
    float magnitude, duration;
    const char *operator()(const char *, const char *, const char *);
};
// src: PC_PDB_2019 0x14006df40
const char *EffectItemReplaceTagsFunc::operator()(const char *apTag, const char *, const char *apLabel) {
    result.Set("", 0);
    if (item) {
        if (!_stricmp(apTag, "MAG")) {
            if (!item->pEffectSetting->data.HasFlag(10)) {
                ActorValueInfo *av = item->pEffectSetting->data.pPrimaryAV;
                float value = magnitude == FLT_MAX ? item->GetMagnitude() : magnitude;
                if (av && av->IsPercentage()) value *= 100.0f;
                FormatBSString(&result, "%s%u%s", prefix, static_cast<unsigned>(value), suffix);
            }
        } else if (!_stricmp(apTag, "DUR")) {
            if (!item->pEffectSetting->data.HasFlag(9)) {
                FormatBSString(&result, "%s%u%s", prefix,
                    duration == FLT_MAX ? item->GetDuration() : static_cast<unsigned>(duration), suffix);
            }
        } else if (!_stricmp(apTag, "AREA")) {
            if (!item->pEffectSetting->data.HasFlag(11))
                FormatBSString(&result, "%s%d%s", prefix, item->GetArea(), suffix);
        } else if (!_stricmp(apTag, "GLOBAL")) {
            TESForm *form = FUN_140152eb0(apLabel);
            if (form && form->cFormType == 11)
                FormatBSString(&result, "%s%u%s", prefix, static_cast<unsigned>(static_cast<TESGlobal *>(form)->fValue), suffix);
        } else {
            FormatBSString(&result, "%s%s%s", prefix, apTag, suffix);
        }
    }
    return result.pString ? result.pString : "";
}
}
}   // namespace f4m_14006df40
