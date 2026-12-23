// src/f4staging/f4blk_140660000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"

// @f4 0x1406650e0
namespace f4m_1406650e0 {
extern "C" void* DAT_1436d27e0;
extern "C" void* DAT_1436d2858;
extern "C" float DAT_142c48d60;
extern "C" float DAT_14372d170;

extern "C" float FUN_1406650e0(float xmm0)
{
    void* rcx = DAT_1436d27e0;
    float xmm2 = DAT_142c48d60;
    float xmm1 = xmm0;
    float xmm3 = 0.0f;
    float xmm4;
    float xmm0out;
    if (rcx != nullptr && DAT_1436d2858 != nullptr) {
        xmm4 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rcx) + 8);
        xmm0out = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(DAT_1436d2858) + 8) - xmm4;
        if (xmm0out == xmm3) {
            xmm0out = xmm2;
        }
    } else {
        xmm4 = xmm2;
        xmm0out = xmm2;
    }
    xmm1 = (xmm1 - xmm4) / xmm0out;
    xmm1 = xmm1 * (DAT_14372d170 - xmm2) + xmm2;
    if (xmm1 > xmm3) {
        return xmm1;
    }
    return xmm3;
}
}   // namespace f4m_1406650e0

// @f4 0x140665150
namespace f4m_140665150 {
struct TESGlobal
{
	uint64_t unk00;  // 00
	float    value;  // 08
};

extern TESGlobal* DAT_1436d27e0;  // minimum
extern TESGlobal* DAT_1436d2858;  // maximum
extern const float DAT_142c48d60;  // 1.0
extern const float DAT_14372d188;  // scale
extern const float DAT_142c49180;  // keyword multiplier

class BGSKeywordForm
{
public:
	virtual void Unk00();
	virtual bool HasKeyword(void* a_keyword, void* a_data);  // 08
};

struct Actor
{
	uint8_t        unk000[0x210];
	BGSKeywordForm keywords;  // 210
};

class BGSDefaultObjectManager  // src: RTTI
{
public:
	uint8_t unk000[0xB28];
	void*   keyword;  // B28
};

template <class T>
class BSTSingletonImplicit  // src: symbol registry
{
public:
	static T& QInstance();
};

float FUN_140665150(float a_value, Actor* a_actor, void* a_data)
{
	float minimum;
	float range;
	if (DAT_1436d27e0 && DAT_1436d2858) {
		minimum = DAT_1436d27e0->value;
		range = DAT_1436d2858->value - minimum;
		if (range == 0.0f)
			range = DAT_142c48d60;
	} else {
		minimum = DAT_142c48d60;
		range = DAT_142c48d60;
	}
	float result = (a_value - minimum) / range * (DAT_14372d188 - DAT_142c48d60) + DAT_142c48d60;
	void* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().keyword;
	if (keyword && a_actor && a_actor->keywords.HasKeyword(keyword, a_data))
		result *= DAT_142c49180;
	return result > 0.0f ? result : 0.0f;
}
}   // namespace f4m_140665150

// @f4 0x140665370
namespace f4m_140665370 {
class Actor;
class PlayerCharacter;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    enum { kComponent = 8 };

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSComponent : public TESForm {
public:
    float GetModScrapItemScalar() const;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModScrapReward = 0x31 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

extern PlayerCharacter* DAT_145aa4388;

namespace GamePlayFormulas {
// src: PC_PDB_2019 0x140665370
unsigned int GetAdjustedScrapCount(const TESForm& rewardItem, unsigned int originalCount, bool buildable, bool miscItem) {
    float multiplier = buildable ? 0.5f : 1.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModScrapReward, reinterpret_cast<Actor*>(DAT_145aa4388), &multiplier);
    originalCount = static_cast<unsigned int>(originalCount * multiplier);
    if (!miscItem) {
        const TESForm* form = &rewardItem;
        if (form && form->cFormType == TESForm::kComponent) {
            const BGSComponent* component = static_cast<const BGSComponent*>(form);
            originalCount = static_cast<unsigned int>(floorf(originalCount * component->GetModScrapItemScalar()));
        }
    }
    return originalCount;
}
}  // namespace GamePlayFormulas
}   // namespace f4m_140665370

// @f4 0x140665f20
namespace f4m_140665f20 {
extern SettingT<GameSettingCollection> fWortcraftStrCostDenom;

class MagicFormulas {
public:
    static int CalcWortcraftMagnitude(float magnitude, int skill);
};

// src: PC_PDB_2019 0x140665f20
int MagicFormulas::CalcWortcraftMagnitude(float magnitude, int skill)
{
    const float strengthCost = fWortcraftStrCostDenom.uValue.f;
    const float scale = strengthCost > 0.0f ? strengthCost : 1.0f;
    const float divisor = static_cast<float>(skill) / scale;
    return static_cast<int>(magnitude / (divisor != 0.0f ? divisor : 1.0f));
}
}   // namespace f4m_140665f20

// @f4 0x140665f80
namespace f4m_140665f80 {
extern float DAT_14372dad8;
extern float DAT_142c4b1a0;
extern float DAT_142c48d60;

float FUN_140665f80(float a, float b)
{
    float v = a * b;
    v = v + DAT_14372dad8;
    v = v + DAT_142c4b1a0;
    int truncated = (int)v;
    float result = (float)truncated;
    float frac = v - result;
    if (frac < 0.0f)
        result = result - DAT_142c48d60;
    return result;
}
}   // namespace f4m_140665f80
