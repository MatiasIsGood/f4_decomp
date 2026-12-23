// src/f4staging/f4blk_140350000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140357150
namespace f4m_140357150 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block at +0x1c.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357150
{
	explicit ContextSave_FUN_140357150(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct Settings_FUN_140357150
{
	Settings_FUN_140357150() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357150
{
	char pad00[0x98];
	Settings_FUN_140357150* settings;
};

struct Handler_FUN_140357150
{
	void FUN_140357150(Target_FUN_140357150* a_target, float a_old, float a_new);
};

void Handler_FUN_140357150::FUN_140357150(Target_FUN_140357150* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357150 save(0x62);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(Settings_FUN_140357150), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357150();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk1C = a_new;
}
}   // namespace f4m_140357150

// @f4 0x140357360
namespace f4m_140357360 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk10 field.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357360
{
	explicit ContextSave_FUN_140357360(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct Settings_FUN_140357360
{
	Settings_FUN_140357360() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357360
{
	char pad00[0x98];
	Settings_FUN_140357360* settings;
};

struct Handler_FUN_140357360
{
	void FUN_140357360(Target_FUN_140357360* a_target, float a_old, float a_new);
};

void Handler_FUN_140357360::FUN_140357360(Target_FUN_140357360* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357360 save(0x62);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(Settings_FUN_140357360), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357360();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk10 = a_new;
}
}   // namespace f4m_140357360

// @f4 0x140357470
namespace f4m_140357470 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk0C field.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357470
{
	explicit ContextSave_FUN_140357470(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct Settings_FUN_140357470
{
	Settings_FUN_140357470() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357470
{
	char pad00[0x98];
	Settings_FUN_140357470* settings;
};

struct Handler_FUN_140357470
{
	void FUN_140357470(Target_FUN_140357470* a_target, float a_old, float a_new);
};

void Handler_FUN_140357470::FUN_140357470(Target_FUN_140357470* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357470 save(0x62);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(Settings_FUN_140357470), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357470();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk0C = a_new;
}
}   // namespace f4m_140357470

// @f4 0x140357680
namespace f4m_140357680 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk20 field.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357680
{
	explicit ContextSave_FUN_140357680(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct Settings_FUN_140357680
{
	Settings_FUN_140357680() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357680
{
	char pad00[0x98];
	Settings_FUN_140357680* settings;
};

struct Handler_FUN_140357680
{
	void FUN_140357680(Target_FUN_140357680* a_target, float a_old, float a_new);
};

void Handler_FUN_140357680::FUN_140357680(Target_FUN_140357680* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357680 save(0x62);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(Settings_FUN_140357680), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357680();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk20 = a_new;
}
}   // namespace f4m_140357680

// @f4 0x140357990
namespace f4m_140357990 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk18 field.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357990
{
	explicit ContextSave_FUN_140357990(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct Settings_FUN_140357990
{
	Settings_FUN_140357990() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0.0f),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	float unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357990
{
	char pad00[0x98];
	Settings_FUN_140357990* settings;
};

struct Handler_FUN_140357990
{
	void FUN_140357990(Target_FUN_140357990* a_target, float a_old, float a_new);
};

void Handler_FUN_140357990::FUN_140357990(Target_FUN_140357990* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357990 save(0x62);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(Settings_FUN_140357990), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357990();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk18 = a_new;
}
}   // namespace f4m_140357990

// @f4 0x140357aa0
namespace f4m_140357aa0 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // the thread's memory context

void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

// Saved memory context, restored by hand.
struct SavedContext
{
    uint32_t value;
};

// 0x30-byte block a target creates on demand and keeps at +0x98.
struct ExtraData
{
    void* unk00;     // 00
    uint32_t unk08;  // 08
    float unk0C;     // 0C
    float unk10;     // 10
    float unk14;     // 14
    float unk18;     // 18
    uint32_t unk1C;  // 1C
    float unk20;     // 20
    float unk24;     // 24
    uint32_t unk28;  // 28
    bool unk2C;      // 2C

    void Init()
    {
        unk00 = 0;
        unk08 = 0;
        unk0C = 0.5f;
        unk10 = 1.0f;
        unk14 = 0.33f;
        unk18 = 0.0f;
        unk1C = 0;
        unk20 = 0.25f;
        unk24 = 0.0f;
        unk28 = 0;
        unk2C = true;
    }
};

struct Target
{
    ExtraData* GetExtra() const { return *reinterpret_cast<ExtraData* const*>(reinterpret_cast<const char*>(this) + 0x98); }
    void SetExtra(ExtraData* extra) { *reinterpret_cast<ExtraData**>(reinterpret_cast<char*>(this) + 0x98) = extra; }
};

struct Owner
{
    void FUN_140357aa0(Target* target, float current, float value);
};

// Creates the target's block (in memory context 0x62) when the value changes and none exists yet, then stores the
// value in the block when there is one.
void Owner::FUN_140357aa0(Target* target, float current, float value)
{
    if (value != current && !target->GetExtra()) {
        SavedContext saved = {DAT_146a8c9c0};
        DAT_146a8c9c0 = 0x62;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        ExtraData* mem = static_cast<ExtraData*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(ExtraData), 0, false));
        target->SetExtra(mem ? (mem->Init(), mem) : 0);
        DAT_146a8c9c0 = saved.value;
    }
    ExtraData* extra = target->GetExtra();
    if (extra) {
        extra->unk14 = value;
    }
}
}   // namespace f4m_140357aa0
