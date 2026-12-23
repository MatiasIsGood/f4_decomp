// src/f4staging/f4blk_140320000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140324160
namespace f4m_140324160 {
// Object whose vtable is installed here (src: RTTI TBO_InstanceData).
struct TBO_InstanceData {
    const void* const* vtable;
};

// vtable of TBO_InstanceData (src: RTTI .?AVTBO_InstanceData@@)
extern const void* const DAT_142c79e88[];

// src: RTTI (constructor of TBO_InstanceData with nothing to do but install its vtable)
void ConstructTBO_InstanceData(TBO_InstanceData* object)
{
    object->vtable = DAT_142c79e88;
}
}   // namespace f4m_140324160

// @f4 0x140324180
namespace f4m_140324180 {
class TBO_InstanceData;

int FUN_140324180(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_140324180

// @f4 0x140324190
namespace f4m_140324190 {
// Does nothing (an empty override or callback).
void FUN_140324190()
{
}
}   // namespace f4m_140324190

// @f4 0x1403241a0
namespace f4m_1403241a0 {
// Does nothing (an empty override or callback).
void FUN_1403241a0()
{
}
}   // namespace f4m_1403241a0

// @f4 0x1403241b0
namespace f4m_1403241b0 {
class TBO_InstanceData;

int FUN_1403241b0(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_1403241b0

// @f4 0x1403241c0
namespace f4m_1403241c0 {
// Does nothing (an empty override or callback).
void FUN_1403241c0()
{
}
}   // namespace f4m_1403241c0

// @f4 0x1403241d0
namespace f4m_1403241d0 {
// Does nothing (an empty override or callback).
void FUN_1403241d0()
{
}
}   // namespace f4m_1403241d0

// @f4 0x1403241e0
namespace f4m_1403241e0 {
class TBO_InstanceData;

int FUN_1403241e0(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_1403241e0

// @f4 0x1403241f0
namespace f4m_1403241f0 {
// Does nothing (an empty override or callback).
void FUN_1403241f0()
{
}
}   // namespace f4m_1403241f0

// @f4 0x140324200
namespace f4m_140324200 {
// Does nothing (an empty override or callback).
void FUN_140324200()
{
}
}   // namespace f4m_140324200

// @f4 0x140324210
namespace f4m_140324210 {
class TBO_InstanceData;

int FUN_140324210(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_140324210

// @f4 0x140324220
namespace f4m_140324220 {
// Does nothing (an empty override or callback).
void FUN_140324220()
{
}
}   // namespace f4m_140324220

// @f4 0x140324230
namespace f4m_140324230 {
// Does nothing (an empty override or callback).
void FUN_140324230()
{
}
}   // namespace f4m_140324230

// @f4 0x140324240
namespace f4m_140324240 {
float FUN_140324240()
{
    return -1.0f;
}
}   // namespace f4m_140324240

// @f4 0x140324250
namespace f4m_140324250 {
// Returns -1 (all bits set).
int FUN_140324250() { return -1; }
}   // namespace f4m_140324250

// @f4 0x140324260
namespace f4m_140324260 {
class TBO_InstanceData;

int FUN_140324260(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_140324260

// @f4 0x140324270
namespace f4m_140324270 {
float FUN_140324270()
{
    return 3.402823466e+38f;
}
}   // namespace f4m_140324270

// @f4 0x140324280
namespace f4m_140324280 {
class NiAVObject;
class TESObjectREFR;
class BGSKeyword;

// src: PC_PDB_2019
namespace BGSKeywordFunc {
void InterpretKeyword(NiAVObject* ap3D, const BGSKeyword* apKeyword);
}

// The keyword list component of a form.  src: PC_PDB_2019
class BGSKeywordForm {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BGSKeyword* GetDefaultKeyword() const;

    void* pUnk08;
    BGSKeyword** pKeywords;
    uint32_t uiNumKeywords;
};

// Instance data of a templated object.  src: PC_PDB_2019
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void PostAttach3D(NiAVObject* ap3D, TESObjectREFR* apRef) const;

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x140324280
void TBO_InstanceData::PostAttach3D(NiAVObject* ap3D, TESObjectREFR* apRef) const
{
    BGSKeywordForm* pKeywordForm = GetKeywordData();
    if (pKeywordForm) {
        for (uint32_t i = 0; i < pKeywordForm->uiNumKeywords; ++i)
            BGSKeywordFunc::InterpretKeyword(ap3D, pKeywordForm->pKeywords[i]);
        BGSKeyword* pDefault = pKeywordForm->GetDefaultKeyword();
        if (pDefault)
            BGSKeywordFunc::InterpretKeyword(ap3D, pDefault);
    }
}
}   // namespace f4m_140324280

// @f4 0x140324300
namespace f4m_140324300 {
// Does nothing (an empty override or callback).
void FUN_140324300()
{
}
}   // namespace f4m_140324300

// @f4 0x140324400
namespace f4m_140324400 {
struct Member30
{
	char data[0x20];
};

struct Member60
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	void** pVtable50;
	char pad58[0x8];
	Member60 k60;
};
extern void* DAT_142c79f28[];
void FUN_140055020(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140051060(void* apThis);
extern void* DAT_142c79bc8[];
void FUN_140152030(Object* apThis);

void FUN_140324400(Object* apThis)
{
	apThis->pVtable = DAT_142c79f28;
	FUN_140055020(&apThis->k60);
	apThis->pVtable50 = DAT_142c4bf38;
	FUN_140051060(&apThis->k30);
	apThis->pVtable = DAT_142c79bc8;
	FUN_140152030(apThis);
}
}   // namespace f4m_140324400

// @f4 0x140324940
namespace f4m_140324940 {
struct Value
{
    uint16_t elements[6];
};

struct Destination
{
    char prefix[32];
    Value value;
};

struct Source
{
    char prefix[32];
    Value value;
};

void FUN_140324940(Destination* destination, const Source* source)
{
    destination->value = source->value;
}
}   // namespace f4m_140324940

// @f4 0x140324960
namespace f4m_140324960 {
struct SceneObject;
struct RotationMatrix;

struct Point3
{
    float x;
    float y;
    float z;
};

struct BoundsProvider;

typedef void (*ReservedOperation)();

struct BoundsProviderOperations
{
    ReservedOperation reservedSlot0;
    ReservedOperation reservedSlot1;
    ReservedOperation reservedSlot2;
    ReservedOperation reservedSlot3;
    ReservedOperation reservedSlot4;
    ReservedOperation reservedSlot5;
    ReservedOperation reservedSlot6;
    ReservedOperation reservedSlot7;
    ReservedOperation reservedSlot8;
    ReservedOperation reservedSlot9;
    ReservedOperation reservedSlot10;
    ReservedOperation reservedSlot11;
    ReservedOperation reservedSlot12;
    ReservedOperation reservedSlot13;
    ReservedOperation reservedSlot14;
    ReservedOperation reservedSlot15;
    ReservedOperation reservedSlot16;
    ReservedOperation reservedSlot17;
    ReservedOperation reservedSlot18;
    ReservedOperation reservedSlot19;
    ReservedOperation reservedSlot20;
    ReservedOperation reservedSlot21;
    ReservedOperation reservedSlot22;
    ReservedOperation reservedSlot23;
    ReservedOperation reservedSlot24;
    ReservedOperation reservedSlot25;
    ReservedOperation reservedSlot26;
    ReservedOperation reservedSlot27;
    ReservedOperation reservedSlot28;
    ReservedOperation reservedSlot29;
    ReservedOperation reservedSlot30;
    ReservedOperation reservedSlot31;
    ReservedOperation reservedSlot32;
    ReservedOperation reservedSlot33;
    ReservedOperation reservedSlot34;
    ReservedOperation reservedSlot35;
    ReservedOperation reservedSlot36;
    ReservedOperation reservedSlot37;
    ReservedOperation reservedSlot38;
    ReservedOperation reservedSlot39;
    ReservedOperation reservedSlot40;
    ReservedOperation reservedSlot41;
    ReservedOperation reservedSlot42;
    ReservedOperation reservedSlot43;
    ReservedOperation reservedSlot44;
    ReservedOperation reservedSlot45;
    ReservedOperation reservedSlot46;
    ReservedOperation reservedSlot47;
    ReservedOperation reservedSlot48;
    ReservedOperation reservedSlot49;
    ReservedOperation reservedSlot50;
    ReservedOperation reservedSlot51;
    ReservedOperation reservedSlot52;
    ReservedOperation reservedSlot53;
    ReservedOperation reservedSlot54;
    ReservedOperation reservedSlot55;
    ReservedOperation reservedSlot56;
    ReservedOperation reservedSlot57;
    ReservedOperation reservedSlot58;
    ReservedOperation reservedSlot59;
    ReservedOperation reservedSlot60;
    ReservedOperation reservedSlot61;
    ReservedOperation reservedSlot62;
    ReservedOperation reservedSlot63;
    ReservedOperation reservedSlot64;
    ReservedOperation reservedSlot65;
    ReservedOperation reservedSlot66;
    ReservedOperation reservedSlot67;
    ReservedOperation reservedSlot68;
    ReservedOperation reservedSlot69;
    ReservedOperation reservedSlot70;
    ReservedOperation reservedSlot71;
    ReservedOperation reservedSlot72;
    ReservedOperation reservedSlot73;
    ReservedOperation reservedSlot74;
    ReservedOperation reservedSlot75;
    ReservedOperation reservedSlot76;
    ReservedOperation reservedSlot77;
    ReservedOperation reservedSlot78;
    ReservedOperation reservedSlot79;
    bool (*IncludeNamedGeometry)(BoundsProvider* provider);
    ReservedOperation reservedSlot81;
    ReservedOperation reservedSlot82;
    ReservedOperation reservedSlot83;
    ReservedOperation reservedSlot84;
    ReservedOperation reservedSlot85;
    ReservedOperation reservedSlot86;
    ReservedOperation reservedSlot87;
    bool (*CanToggleGeometry)(BoundsProvider* provider);
    void (*SetGeometryEnabled)(BoundsProvider* provider, SceneObject* root, bool enabled);
};

struct BoundsProvider
{
    BoundsProviderOperations* operations;
};

void FUN_140324b10(SceneObject* root, Point3& minimum, Point3& maximum, bool& foundGeometry,
                 bool& skippedGeometry, const Point3& translation, const RotationMatrix& rotation,
                 float scale, bool includeNamedGeometry);

bool FUN_140324960(BoundsProvider* provider, SceneObject* root, Point3& minimum, Point3& maximum,
                  const Point3& translation, const RotationMatrix& rotation, const float& scale)
{
    const bool toggleGeometry = provider->operations->CanToggleGeometry(provider);
    if (toggleGeometry)
        provider->operations->SetGeometryEnabled(provider, root, false);

    bool foundGeometry = false;
    bool skippedGeometry = false;
    const bool includeNamedGeometry = provider->operations->IncludeNamedGeometry(provider);
    FUN_140324b10(root, minimum, maximum, foundGeometry, skippedGeometry, translation, rotation, scale,
                 includeNamedGeometry);
    if (!foundGeometry && skippedGeometry)
    {
        if (!includeNamedGeometry)
            FUN_140324b10(root, minimum, maximum, foundGeometry, skippedGeometry, translation, rotation, scale, true);
        if (!foundGeometry && skippedGeometry)
        {
            minimum.x = -32768.0f;
            minimum.y = -32768.0f;
            minimum.z = -32768.0f;
            maximum.x = 32767.0f;
            maximum.y = 32767.0f;
            maximum.z = 32767.0f;
        }
    }

    if (toggleGeometry)
        provider->operations->SetGeometryEnabled(provider, root, true);

    return foundGeometry || skippedGeometry;
}
}   // namespace f4m_140324960
