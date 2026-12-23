// src/f4staging/f4blk_141270000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14127b480
namespace f4m_14127b480 {
class Widget_14127b480
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetVisible(bool visible);
};

struct Holder_14127b480;
struct Object_14127b480;

void* FUN_14039b610();
void FUN_140396c50(void* p);
Object_14127b480* FUN_14127d8e0();
Object_14127b480* FUN_14127d940();
void* FUN_140ae5ca0(Object_14127b480* o);
void* FUN_140ae59b0(Object_14127b480* o, uint32_t id, float f, uint32_t flags);
void FUN_140ae5c10(void* p);

struct Menu_14127b480
{
    char pad00[0xe8];
    void* member_e8;                    // 0xe8
    char pad_f0[0x110 - 0xf0];
    Widget_14127b480* widget110;        // 0x110
    Widget_14127b480* widget118;        // 0x118
    char pad120[0x168 - 0x120];
    Widget_14127b480* widget168;        // 0x168
    char pad170[3];
    uint8_t flag173;                    // 0x173
    uint8_t flag174;                    // 0x174

    void FUN_14127b480();
};

void Menu_14127b480::FUN_14127b480()
{
    if (!flag173 && member_e8)
    {
        flag174 = 0;
        if (widget110)
            widget110->SetVisible(true);
        if (widget118)
            widget118->SetVisible(true);
        if (widget168)
            widget168->SetVisible(true);
        FUN_140396c50(FUN_14039b610());
        Object_14127b480* a = FUN_14127d8e0();
        void* r = FUN_140ae5ca0(a);
        if (!r)
            r = FUN_140ae59b0(a, 6, 0.0f, 0);
        FUN_140ae5c10(r);
        Object_14127b480* b = FUN_14127d940();
        r = FUN_140ae5ca0(b);
        if (!r)
            r = FUN_140ae59b0(b, 6, 0.0f, 0);
        FUN_140ae5c10(r);
    }
}
}   // namespace f4m_14127b480

// @f4 0x14127b570
namespace f4m_14127b570 {
// FUN_14081dbb0: external helper; called with (object, child, updateChildren).
void FUN_14081dbb0(void* object, void* child, bool updateChildren);

// PowerArmorGeometry, virtual function slot 26.  src: RTTI
// Only the fields this function reads are modelled; the pointer at +0xe8 is
// the geometry's child object that gets propagated to the helper.
class PowerArmorGeometry {
public:
    void FUN_14127b570();

private:
    char reserved[0xe8];
    void* child;
};

void PowerArmorGeometry::FUN_14127b570() {
    void* childObject = child;
    if (childObject)
        FUN_14081dbb0(this, childObject, true);
}
}   // namespace f4m_14127b570

// @f4 0x14127b590
namespace f4m_14127b590 {
class NiCamera;
class NiUpdateData
{
public:
    NiUpdateData(float t) : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    NiCamera* camera;
    unsigned int flags;
    unsigned int renderObjects;
    unsigned int fadeNodeDepth;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& data);
};

class IAnimationGraphManagerHolder
{
public:
    bool UpdateAnimationGraphManager(float afDelta);
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    char pad[0x30 - sizeof(IAnimationGraphManagerHolder)];
};

extern unsigned __int64 DAT_145b5b6d8;
extern const float DAT_142c4b194;

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder
{
public:
    void Update(float aDeltaTime);

private:
    void UpdateHUDRain();

public:
    char pad30[0xe8 - 0x30];
    NiAVObject* spPADashDials;
};

// src: PC_PDB_2019 0x14127b590
void PowerArmorGeometry::Update(float aDeltaTime)
{
    if (spPADashDials)
    {
        UpdateAnimationGraphManager(aDeltaTime);
        NiUpdateData updateData((float)DAT_145b5b6d8 * DAT_142c4b194);
        spPADashDials->Update(updateData);
        UpdateHUDRain();
    }
}
}   // namespace f4m_14127b590

// @f4 0x14127bf80
namespace f4m_14127bf80 {
extern "C" {
extern void* DAT_145adbc50;
extern void* DAT_1458cec18;
extern char DAT_145adbcd0[];
void* FUN_1412826c0(void* object, void* allocator);
void FUN_141286140(void* array, const bool* value);
}

struct FlagOwner {
    char earlierFields[0x172];
    bool flag;
};

void FUN_14127bf80(FlagOwner* self, bool value)
{
    if (self->flag == value)
        return;
    self->flag = value;
    void* registry = DAT_145adbc50;
    bool item = value;
    if (!registry) {
        registry = FUN_1412826c0(DAT_145adbcd0, (char*)DAT_1458cec18 + 0x10);
        DAT_145adbc50 = registry;
    }
    FUN_141286140((char*)registry + 0x10, &item);
}
}   // namespace f4m_14127bf80

// @f4 0x14127bfe0
namespace f4m_14127bfe0 {
unsigned __int64 FUN_140ae5ca0(unsigned __int64);
void FUN_140ae59b0(unsigned __int64, unsigned int, float, unsigned int);

void FUN_14127bfe0(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_140ae5ca0(auiArg1);
	if (!r0)
	{
	FUN_140ae59b0(auiArg1, (unsigned int)r0 + 6, 0.0f, 0);
	return;
	}
}
}   // namespace f4m_14127bfe0
