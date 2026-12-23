#include "f4_common.h"

extern const float DAT_142c48d60;

class FadeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void SetAlpha(float alpha);
};

struct FadeGeometry {
    uint8_t unk00[0x138];
    FadeTarget* target;
};

class FadeNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual FadeGeometry* GetGeometry();
};

struct FadeOwner {
    uint8_t unk00[0x28];
    struct FadeList* list;
};
struct FadeList;
void FUN_14018a960(FadeList* list, class FadeController* controller);

class FadeController {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual FadeNode* GetNode();

    bool FUN_140731e90();
    bool FUN_14072e620();
    void FUN_140732200();

    uint64_t unk08;
    float duration;
    uint32_t unk14;
    uint64_t unk18;
    float elapsed;
    uint8_t unk24[0x3c];
    FadeOwner* owner;
    uint8_t unk68[0x62];
    bool fading;
};

// Advances the fade; true when it just started.
bool FadeController::FUN_140731e90() {
    bool started = FUN_14072e620();
    if (!owner) {
        return false;
    }
    if (fading) {
        if (GetNode()) {
            FadeGeometry* geometry = GetNode()->GetGeometry();
            if (geometry && geometry->target) {
                float alpha = DAT_142c48d60 - elapsed / duration;
                float clamped = 0.0f;
                if (alpha >= 0.0f) {
                    clamped = alpha;
                }
                geometry->target->SetAlpha(clamped);
            }
        }
    } else if (!(duration >= elapsed)) {
        elapsed = 0.0f;
        duration = 1.0f;
        fading = true;
        started = true;
    }
    if (fading && !started) {
        if (FadeList* list = owner->list) {
            FUN_14018a960(list, this);
        }
        FUN_140732200();
    }
    return started;
}
