// src/f4staging/f4blk_141cc0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0060
namespace f4m_141cc0060 {
struct FUN_141cc0060_Object {
    void** vtable;
    uint8_t base[0x138];
    uint32_t flags;
};

void FUN_141cd4710(FUN_141cc0060_Object* object);

extern void* DAT_142e2f448[];

// Constructor: runs the base constructor, installs the vtable and sets the initial flags.
FUN_141cc0060_Object* FUN_141cc0060(FUN_141cc0060_Object* object)
{
    FUN_141cd4710(object);
    object->vtable = DAT_142e2f448;
    object->flags = 0xff000001;
    return object;
}
}   // namespace f4m_141cc0060

// @f4 0x141cc00a0
namespace f4m_141cc00a0 {
uint64_t FUN_141cd4740(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142e2f448[];

uint64_t FUN_141cc00a0(uint64_t arg1, uint64_t arg2)
{
    FUN_141cd4740(arg1, arg2, 1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x140) = 0xff000001u;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e2f448);
    return arg1;
}
}   // namespace f4m_141cc00a0

// @f4 0x141cc00e0
namespace f4m_141cc00e0 {
template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};

class NiCamera;

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject {
public:
    enum { APP_CULLED_MASK = 1 };

    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool bAppCulled);

    bool GetAppCulled() const { return m_uFlags.GetBit(APP_CULLED_MASK); }
    void Update(NiUpdateData& kUpdateData);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* m_pkParent;
    float m_kLocal[16];
    float m_kWorld[16];
    float m_kWorldBound[4];
    float m_kPreviousWorld[16];
    void* m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    void* m_kChildren[3];
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSNiNode : public NiNode {};

class BSRangeNode;

// Callback pointer in uninitialized data (zero in the file image, set at runtime).
extern void (*DAT_146098c90)(BSRangeNode*, bool);

class BSRangeNode : public BSNiNode {
public:
    bool SetCurrent(unsigned char acVal);

    bool bEnabled;
    unsigned char cCurrent;
    unsigned char cMin;
    unsigned char cMax;
};

// src: PC_PDB_2019 0x141cc00e0
bool BSRangeNode::SetCurrent(unsigned char acVal) {
    const bool bVisible = !GetAppCulled();
    const bool bInRange = acVal >= cMin && acVal <= cMax;
    if (bVisible != bInRange) {
        SetAppCulled(!bInRange);
        if (DAT_146098c90) {
            DAT_146098c90(this, bInRange);
        } else if (bInRange) {
            NiUpdateData kupdatedata;
            Update(kupdatedata);
        }
    }
    return bInRange;
}
}   // namespace f4m_141cc00e0

// @f4 0x141cc0190
namespace f4m_141cc0190 {
extern const char* (*DAT_142c17b20)(const char*, const char*);   // strstr
extern int (*DAT_142c18020)(const char*);                         // atoi
extern const char DAT_142c6d088[];

const char* FUN_141b41fe0(void* fixedString) throw();

class BSRangeNode
{
public:
    virtual void v0();
    void FUN_141cc0190();

    char pad08[0x10 - 0x8];
    char name[0x142 - 0x10];        // 0x10
    uint8_t minValue;               // 0x142
    uint8_t maxValue;               // 0x143
};

// Parses a trailing "low-high" or single number out of the name.
void BSRangeNode::FUN_141cc0190()
{
    const char* text = FUN_141b41fe0(name);
    uint32_t length = (uint32_t)strlen(text);
    uint32_t i = 1;
    for (;;)
    {
        uint8_t c = text[length - i];
        if (!((uint8_t)(c - '0') <= 9 || c == '-'))
            break;
        if (i > length)
            break;
        ++i;
    }
    text += length - i + 1;
    int low = 0;
    int high = 255;
    const char* dash = DAT_142c17b20(text, DAT_142c6d088);
    if (dash)
    {
        if (dash != text)
            low = DAT_142c18020(text);
        if (dash[1] != 0)
            high = DAT_142c18020(dash + 1);
    }
    else if (*text != 0)
    {
        low = DAT_142c18020(text);
        high = low;
    }
    minValue = (uint8_t)(low < high ? low : high);
    maxValue = (uint8_t)(low > high ? low : high);
}
}   // namespace f4m_141cc0190

// @f4 0x141cc02a0
namespace f4m_141cc02a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cd4a20(void*, int);

void* FUN_141cc02a0(void* apArg1, int apArg2)
{
    FUN_141cd4a20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc02a0

// @f4 0x141cc0300
namespace f4m_141cc0300 {
struct NiRTTI;
extern const NiRTTI DAT_146098c98;

class BSRangeNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSRangeNode::GetRTTI() const
{
    return &DAT_146098c98;
}
}   // namespace f4m_141cc0300

// @f4 0x141cc0310
namespace f4m_141cc0310 {
struct Object_141cc0310
{
    uint8_t FUN_141cc0310() const;

    uint8_t unk00[0x141];
    uint8_t value; // 0x141
};

// Returns the field at 0x141.
uint8_t Object_141cc0310::FUN_141cc0310() const
{
    return value;
}
}   // namespace f4m_141cc0310

// @f4 0x141cc0320
namespace f4m_141cc0320 {
struct Obj {
    char m_pad[0x143];
    unsigned char m_value;
};

void FUN_141cc0320(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141cc0320

// @f4 0x141cc0330
namespace f4m_141cc0330 {
struct Object141cc0330 {
    char pad000[0x142];
    bool flag;  // 142

    void FUN_141cc0330(bool value);
};

// Set the flag at +0x142.
void Object141cc0330::FUN_141cc0330(bool value)
{
    flag = value;
}
}   // namespace f4m_141cc0330

// @f4 0x141cc0340
namespace f4m_141cc0340 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void FUN_141cc0060(void* self);
extern "C" void FUN_141cbfd90(void* self, void* node, void* arg);
extern "C" void* DAT_142e2f688;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_141cc0340(void* self, void* arg)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* node = FUN_141b0efd0(&DAT_1438cc980, 0x150, 0x10, 1);
    if (node != nullptr) {
        FUN_141cc0060(node);
        *reinterpret_cast<void**>(node) = &DAT_142e2f688;
    } else {
        node = nullptr;
    }
    FUN_141cbfd90(self, node, arg);
    return node;
}
}   // namespace f4m_141cc0340

// @f4 0x141cc03e0
namespace f4m_141cc03e0 {
void FUN_141cbfde0();

void FUN_141cc03e0(void)
{
    FUN_141cbfde0();
    return;
}
}   // namespace f4m_141cc03e0

// @f4 0x141cc03f0
namespace f4m_141cc03f0 {
void FUN_141cbfe90();

void FUN_141cc03f0(void)
{
    FUN_141cbfe90();
    return;
}
}   // namespace f4m_141cc03f0

// @f4 0x141cc0400
namespace f4m_141cc0400 {
class NiStream;

// Blast scene node.  src: RTTI (owner class)
struct BSBlastNode
{
    bool FUN_141cc0400(NiStream& stream);
};

bool FUN_141cbfea0(BSBlastNode* node, NiStream& stream);

// Registers the node with the stream; it has no extra objects of its own.
bool BSBlastNode::FUN_141cc0400(NiStream& stream)
{
    if (!FUN_141cbfea0(this, stream))
        return false;
    return true;
}
}   // namespace f4m_141cc0400

// @f4 0x141cc0420
namespace f4m_141cc0420 {
void FUN_141cbfec0();

void FUN_141cc0420(void)
{
    FUN_141cbfec0();
    return;
}
}   // namespace f4m_141cc0420

// @f4 0x141cc0430
namespace f4m_141cc0430 {
void FUN_141cbff70();

void FUN_141cc0430(void)
{
    FUN_141cbff70();
    return;
}
}   // namespace f4m_141cc0430

// @f4 0x141cc0440
namespace f4m_141cc0440 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f688[];
void FUN_141b0f450(void*, void*);
void FUN_141cc0060(Result1*);

Result1* FUN_141cc0440()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	FUN_141cc0060(r1);
	r1->pVtable = DAT_142e2f688;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cc0440

// @f4 0x141cc04b0
namespace f4m_141cc04b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cc0440();

void FUN_141cc04b0(void)
{
    FUN_141cc0440();
    return;
}
}   // namespace f4m_141cc04b0

// @f4 0x141cc04c0
namespace f4m_141cc04c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2f688[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141cc04c0();
};
// Base class constructor.
void FUN_141cc0060(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141cc04c0()
{
    FUN_141cc0060(this);
    vftable = DAT_142e2f688;
    return this;
}
}   // namespace f4m_141cc04c0

// @f4 0x141cc0500
namespace f4m_141cc0500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cd4a20(void*, int);

void* FUN_141cc0500(void* apArg1, int apArg2)
{
    FUN_141cd4a20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc0500

// @f4 0x141cc0560
namespace f4m_141cc0560 {
struct NiRTTI;
extern const NiRTTI DAT_146098ca8;

class BSBlastNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlastNode::GetRTTI() const
{
    return &DAT_146098ca8;
}
}   // namespace f4m_141cc0560

// @f4 0x141cc0570
namespace f4m_141cc0570 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t align, bool flag);
extern "C" void FUN_141cc0060(void* self);
extern "C" void FUN_141cbfd90(void* self, void* node, void* arg);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142e2f8c8;

struct BSDebrisNode_141cc0570 {
    void* vtable;
};

extern "C" void* FUN_141cc0570(void* self, void* arg)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x150, 0x10, true);
    BSDebrisNode_141cc0570* node;
    if (mem != nullptr) {
        FUN_141cc0060(mem);
        *reinterpret_cast<void**>(mem) = &DAT_142e2f8c8;
        node = static_cast<BSDebrisNode_141cc0570*>(mem);
    } else {
        node = nullptr;
    }
    FUN_141cbfd90(self, node, arg);
    return node;
}
}   // namespace f4m_141cc0570

// @f4 0x141cc0610
namespace f4m_141cc0610 {
void FUN_141cbfde0();

void FUN_141cc0610(void)
{
    FUN_141cbfde0();
    return;
}
}   // namespace f4m_141cc0610

// @f4 0x141cc0620
namespace f4m_141cc0620 {
void FUN_141cbfe90();

void FUN_141cc0620(void)
{
    FUN_141cbfe90();
    return;
}
}   // namespace f4m_141cc0620

// @f4 0x141cc0630
namespace f4m_141cc0630 {
unsigned char FUN_141cbfea0();

bool FUN_141cc0630()
{
    unsigned char result = FUN_141cbfea0();
    return result != 0;
}
}   // namespace f4m_141cc0630

// @f4 0x141cc0650
namespace f4m_141cc0650 {
void FUN_141cbfec0();

void FUN_141cc0650(void)
{
    FUN_141cbfec0();
    return;
}
}   // namespace f4m_141cc0650

// @f4 0x141cc0660
namespace f4m_141cc0660 {
void FUN_141cbff70();

void FUN_141cc0660(void)
{
    FUN_141cbff70();
    return;
}
}   // namespace f4m_141cc0660

// @f4 0x141cc0670
namespace f4m_141cc0670 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f8c8[];
void FUN_141b0f450(void*, void*);
void FUN_141cc0060(Result1*);

Result1* FUN_141cc0670()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	FUN_141cc0060(r1);
	r1->pVtable = DAT_142e2f8c8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cc0670

// @f4 0x141cc06e0
namespace f4m_141cc06e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cc0670();

void FUN_141cc06e0(void)
{
    FUN_141cc0670();
    return;
}
}   // namespace f4m_141cc06e0

// @f4 0x141cc06f0
namespace f4m_141cc06f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2f8c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141cc06f0();
};
// Base class constructor.
void FUN_141cc0060(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141cc06f0()
{
    FUN_141cc0060(this);
    vftable = DAT_142e2f8c8;
    return this;
}
}   // namespace f4m_141cc06f0

// @f4 0x141cc0730
namespace f4m_141cc0730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cd4a20(void*, int);

void* FUN_141cc0730(void* apArg1, int apArg2)
{
    FUN_141cd4a20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc0730

// @f4 0x141cc0790
namespace f4m_141cc0790 {
struct NiRTTI;
extern const NiRTTI DAT_146098cb8;

class BSDebrisNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDebrisNode::GetRTTI() const
{
    return &DAT_146098cb8;
}
}   // namespace f4m_141cc0790

// @f4 0x141cc07a0
namespace f4m_141cc07a0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2fb08[];
void FUN_141b0f450(void*, void*);
void FUN_141cc0060(Result1*);
void FUN_141cbfd90(unsigned __int64, Result1*, unsigned __int64);

Result1* FUN_141cc07a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	Result1* v0;
	if (r1)
	{
	FUN_141cc0060(r1);
	r1->pVtable = DAT_142e2fb08;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	FUN_141cbfd90(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_141cc07a0

// @f4 0x141cc0840
namespace f4m_141cc0840 {
void FUN_141cbfde0();

void FUN_141cc0840(void)
{
    FUN_141cbfde0();
    return;
}
}   // namespace f4m_141cc0840

// @f4 0x141cc0850
namespace f4m_141cc0850 {
void FUN_141cbfe90();

void FUN_141cc0850(void)
{
    FUN_141cbfe90();
    return;
}
}   // namespace f4m_141cc0850

// @f4 0x141cc0860
namespace f4m_141cc0860 {
unsigned char FUN_141cbfea0();

bool FUN_141cc0860()
{
    unsigned char result = FUN_141cbfea0();
    return result != 0;
}
}   // namespace f4m_141cc0860

// @f4 0x141cc0880
namespace f4m_141cc0880 {
void FUN_141cbfec0();

void FUN_141cc0880(void)
{
    FUN_141cbfec0();
    return;
}
}   // namespace f4m_141cc0880

// @f4 0x141cc0890
namespace f4m_141cc0890 {
void FUN_141cbff70();

void FUN_141cc0890(void)
{
    FUN_141cbff70();
    return;
}
}   // namespace f4m_141cc0890

// @f4 0x141cc08a0
namespace f4m_141cc08a0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2fb08[];
void FUN_141b0f450(void*, void*);
void FUN_141cc0060(Result1*);

Result1* FUN_141cc08a0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	FUN_141cc0060(r1);
	r1->pVtable = DAT_142e2fb08;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cc08a0

// @f4 0x141cc0910
namespace f4m_141cc0910 {
void FUN_141b99210(void* object);

struct Object_141cc0910 {
    char unk000[0x108];
    unsigned char flags;  // 108
};

// src: reasoned; FUN_141b99210 unless bit 0 of the flags is set. Name unknown.
void FUN_141cc0910(Object_141cc0910* object)
{
    if (!(object->flags & 1)) {
        FUN_141b99210(object);
    }
}
}   // namespace f4m_141cc0910

// @f4 0x141cc0930
namespace f4m_141cc0930 {
struct Record_141cc0930
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8, fieldd0, fieldd8, fielde0, fielde8, fieldf0, fieldf8, field100;
    unsigned char flags;
};
extern void FUN_141b99400(Record_141cc0930* record, void* context, unsigned int mode);

// src: reasoned - forwards the update when flag bit zero is clear.
void UpdateWhenFirstFlagClear(Record_141cc0930* record, void* context, unsigned int mode)
{
    if (!(record->flags & 1))
        FUN_141b99400(record, context, mode);
}
}   // namespace f4m_141cc0930

// @f4 0x141cc0950
namespace f4m_141cc0950 {
void FUN_141b997a0(void* object);

struct Object_141cc0950 {
    char unk000[0x108];
    unsigned char flags;  // 108
};

// src: reasoned; FUN_141b997a0 unless bit 0 of the flags is set. Name unknown.
void FUN_141cc0950(Object_141cc0950* object)
{
    if (!(object->flags & 1)) {
        FUN_141b997a0(object);
    }
}
}   // namespace f4m_141cc0950

// @f4 0x141cc0970
namespace f4m_141cc0970 {
void FUN_141cc08a0();

void FUN_141cc0970(void)
{
    FUN_141cc08a0();
    return;
}
}   // namespace f4m_141cc0970

// @f4 0x141cc0980
namespace f4m_141cc0980 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2fb08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141cc0980();
};
// Base class constructor.
void FUN_141cc0060(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141cc0980()
{
    FUN_141cc0060(this);
    vftable = DAT_142e2fb08;
    return this;
}
}   // namespace f4m_141cc0980

// @f4 0x141cc09c0
namespace f4m_141cc09c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cd4a20(void*, int);

void* FUN_141cc09c0(void* apArg1, int apArg2)
{
    FUN_141cd4a20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc09c0

// @f4 0x141cc0a20
namespace f4m_141cc0a20 {
struct NiRTTI;
extern const NiRTTI DAT_146098cc8;

class BSDamageStage {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDamageStage::GetRTTI() const
{
    return &DAT_146098cc8;
}
}   // namespace f4m_141cc0a20

// @f4 0x141cc0a30
namespace f4m_141cc0a30 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cc0a30_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141cc0a30_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142d2d620[];

void FUN_141cc0a30(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d2d620);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value231 == 0)) {
        const uint32_t atomicValue321 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue321 != 0)) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface141cc0a30_29*>(value231)->Invoke();
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value441 == 0)) {
        const uint32_t atomicValue531 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value441)->value));
        if (!(atomicValue531 != 0)) {
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value441);
            reinterpret_cast<DispatchInterface141cc0a30_3e*>(value441)->Invoke();
        }
    }
}
}   // namespace f4m_141cc0a30

// @f4 0x141cc0a90
namespace f4m_141cc0a90 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cc0a90_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141cc0a90_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141cc0a90(uint64_t arg1)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value181 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value181);
            reinterpret_cast<DispatchInterface141cc0a90_2a*>(value181)->Invoke();
        }
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value451 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value451);
            reinterpret_cast<DispatchInterface141cc0a90_43*>(value451)->Invoke();
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
}
}   // namespace f4m_141cc0a90

// @f4 0x141cc0af0
namespace f4m_141cc0af0 {
// The destructor of BSAttachTechniques::BSAttachTechnique: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSAttachTechniques {
// src: RTTI
class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
};
}

BSAttachTechniques::BSAttachTechnique::~BSAttachTechnique()
{
}
}   // namespace f4m_141cc0af0

// @f4 0x141cc0b10
namespace f4m_141cc0b10 {
// Always true (a trivial override).
bool FUN_141cc0b10()
{
    return true;
}
}   // namespace f4m_141cc0b10

// @f4 0x141cc0b20
namespace f4m_141cc0b20 {
class BGSHavokGeometryAttach;

void FUN_141cc0b20(BGSHavokGeometryAttach*)
{
}
}   // namespace f4m_141cc0b20

// @f4 0x141cc0b30
namespace f4m_141cc0b30 {
namespace BSStringPool { struct Entry; }

namespace BSAttachTechniques
{
class AttachTechniqueInput;

class BSAttachTechnique
{
public:
    virtual ~BSAttachTechnique();
    virtual bool Attach(const AttachTechniqueInput* apInput);
    virtual bool Detach(const AttachTechniqueInput* apInput);
    virtual void Init();
};

BSAttachTechnique* GetTechnique(BSFixedString& arTag);
bool Register(BSFixedString& arTag, BSAttachTechnique* apTechnique);
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct NoOpPreviousValueFunctor
{
};

extern unsigned char DAT_14384e390[];
extern unsigned __int64 DAT_14384e3b0;

bool FUN_141cc0dc0(unsigned char* apTable, void* apTableEntry, unsigned int aiCRC, BSFixedString* apKey,
                   BSAttachTechniques::BSAttachTechnique* const& arpValue,
                   NoOpPreviousValueFunctor* apPreviousHandler);
void FUN_141cc12f0(unsigned char* apTable);

// src: PC_PDB_2019 0x141cc0b30
bool BSAttachTechniques::Register(BSFixedString& arTag, BSAttachTechnique* apTechnique)
{
    unsigned int aiCRC;
    NoOpPreviousValueFunctor previousValueHandler;
    BSAttachTechnique* apTarget = apTechnique;

    if (apTechnique == nullptr || GetTechnique(arTag) != nullptr)
        return false;

    apTarget->Init();

    BSCRC32::GenerateCRC(aiCRC, (unsigned __int64)arTag.pData, 0);
    unsigned int uiKey = aiCRC;

    while (!FUN_141cc0dc0(DAT_14384e390, (void*)DAT_14384e3b0, uiKey, &arTag, apTechnique, &previousValueHandler))
        FUN_141cc12f0(DAT_14384e390);

    return true;
}
}   // namespace f4m_141cc0b30

// @f4 0x141cc0c10
namespace f4m_141cc0c10 {
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

namespace BSAttachTechniques {
    class BSAttachTechnique;
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true) { KillTable(BSTScatterTableKernel<Traits>::NoOpFunctor, abFreeMemory); }

private:
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        if (pTable) {
            unsigned int uiCount = this->uiSize;
            if (uiCount) {
                typename Traits::entry_type* pNext = pTable + 1;
                do {
                    --uiCount;
                    typename Traits::entry_type& rEntry = pNext[-1];
                    if (rEntry.pNext) {
                        aFunctor(rEntry.key, rEntry.value);
                        rEntry.pNext = 0;
                        rEntry.~entry_type();
                    }
                    ++pNext;
                } while (uiCount);
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

typedef BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage> >, 8>
    TechniqueTableTraits;

void FUN_140175310(const BSFixedString& arKey, BSAttachTechniques::BSAttachTechnique* const& arValue);

template <>
inline void BSTScatterTableBase<TechniqueTableTraits>::Clear(bool abFreeMemory)
{
    KillTable(FUN_140175310, abFreeMemory);
}

extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*> DAT_14384e388;

namespace BSAttachTechniques {
    void KillAll();
}

// src: PC_PDB_2019 0x141cc0c10
void BSAttachTechniques::KillAll()
{
    DAT_14384e388.Clear(false);
}
}   // namespace f4m_141cc0c10

// @f4 0x141cc0cd0
namespace f4m_141cc0cd0 {
// src: PC_PDB_2019 0x141cc0cd0
// BSMain/BSAttachTechniques.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

inline bool operator==(const BSFixedString& a_lhs, const BSFixedString& a_rhs)
{
    return a_lhs.pData == a_rhs.pData;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct BSTDefaultScatterTable;

// the scatter table sits at +8: the second empty base takes a byte, padded to the table's alignment
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

namespace BSAttachTechniques
{
    class BSAttachTechnique;

    BSAttachTechnique* GetTechnique(BSFixedString& arTag);
}

// the registered attach techniques, by tag
extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTDefaultScatterTable> DAT_14384e388;

BSAttachTechniques::BSAttachTechnique* BSAttachTechniques::GetTechnique(BSFixedString& arTag)
{
    BSAttachTechnique* pTechnique = 0;
    DAT_14384e388.GetValue(arTag, pTechnique);
    return pTechnique;
}
}   // namespace f4m_141cc0cd0

// @f4 0x141cc0d50
namespace f4m_141cc0d50 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_141cc0d50(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_141cc0d50

// @f4 0x141cc0dc0
namespace f4m_141cc0dc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141cc0dc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141cc0dc0* m_next;     // 10

	ScatterEntry_141cc0dc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141cc0dc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141cc10c0(ScatterEntry_141cc0dc0* a_entry, ScatterEntry_141cc0dc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141cc0dc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141cc0dc0* m_eolPtr;   // 10

	ScatterEntry_141cc0dc0* FUN_141cc1220(ScatterEntry_141cc0dc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141cc0dc0* Find(ScatterEntry_141cc0dc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141cc0dc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_141cc0dc0(ScatterEntry_141cc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141cc0dc0::FUN_141cc0dc0(ScatterEntry_141cc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141cc0dc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141cc0dc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141cc0dc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141cc0dc0* freeEntry = FUN_141cc1220(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141cc0dc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141cc10c0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141cc0dc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141cc0dc0), entry, sizeof(ScatterEntry_141cc0dc0));
						prev->m_next = freeEntry;
						FUN_141cc10c0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141cc0dc0

// @f4 0x141cc0f30
namespace f4m_141cc0f30 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141cc12f0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141cc0dc0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141cc0f30(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141cc0dc0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141cc12f0(table);
    }
}
}   // namespace f4m_141cc0f30

// @f4 0x141cc0fc0
namespace f4m_141cc0fc0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141cc0fc0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141cc0fc0

// @f4 0x141cc0ff0
namespace f4m_141cc0ff0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_141cc0ff0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_141cc0ff0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141cc0ff0
