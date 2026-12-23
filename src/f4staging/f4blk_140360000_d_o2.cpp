// src/f4staging/f4blk_140360000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x14036d0e0
namespace f4m_14036d0e0 {
struct TreeNode;

// The object a node refers to; bits 28-30 of its flags give its load state.
struct NodeTarget
{
    char unk00[0xc];
    uint32_t flags;
};

// Node of the pending tree; the parent link keeps a tag in its lowest bit.
struct TreeNode
{
    char unk00[0x10];
    TreeNode* sibling;
    TreeNode* child;
    void* unk20;
    uintptr_t parentAndTag;
    TreeNode** owner;
    NodeTarget* target;

    TreeNode* Parent() { return reinterpret_cast<TreeNode*>(parentAndTag & ~static_cast<uintptr_t>(1)); }

    void FUN_1400f2300();
};

struct NodeQueue
{
    char unk00000[0x90490];
    TreeNode* current;
    TreeNode* releasedOwnerValue;
    int32_t nodeCount;

    TreeNode* FUN_14036d0e0(TreeNode** freeList);
};

// Releases nodes from the current one onward while their targets are in a finished state, pushing them on the
// free list; returns the first node that must stay.
TreeNode* NodeQueue::FUN_14036d0e0(TreeNode** freeList)
{
    TreeNode* node = current;
    while (node)
    {
        NodeTarget* target = node->target;
        if (target)
        {
            uint32_t state = target->flags & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000)
                break;
        }

        TreeNode* previous = node;
        TreeNode* next = 0;
        TreeNode* child = node->child;
        if (child)
        {
            next = child;
            for (child = child->sibling; child; child = child->sibling)
                next = child;
        }
        else
        {
            TreeNode* parent = node->Parent();
            while (parent && !next)
            {
                if (parent->sibling == previous)
                {
                    next = parent;
                }
                else
                {
                    previous = parent;
                    parent = parent->Parent();
                }
            }
        }

        if (node == current)
            current = next;
        node->FUN_1400f2300();
        *node->owner = releasedOwnerValue;
        node->owner = 0;
        --nodeCount;
        node->child = *freeList;
        *freeList = node;
        node = next;
    }
    return node;
}
}   // namespace f4m_14036d0e0

// @f4 0x14036d210
namespace f4m_14036d210 {
void FUN_140372060();

void FUN_14036d210(void)
{
    FUN_140372060();
    return;
}
}   // namespace f4m_14036d210

// @f4 0x14036d220
namespace f4m_14036d220 {
void FUN_1403720f0();

class CombinedCellModelMessageQueue
{
public:
    void FUN_14036d220();
};

void CombinedCellModelMessageQueue::FUN_14036d220()
{
    FUN_1403720f0();
}
}   // namespace f4m_14036d220

// @f4 0x14036d230
namespace f4m_14036d230 {
struct Entry;

struct EntryQueue {
    uint64_t data[3];
};

extern "C" void FUN_1400f0440(EntryQueue*, Entry*);

struct EntryBucketQueue {
    EntryQueue Buckets[128];
    volatile uint32_t uiStep;

    void FUN_14036d230(Entry* apEntry, uint32_t auiStepDelay);
};

void EntryBucketQueue::FUN_14036d230(Entry* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += uiStep;
    uiBucket &= 0x7f;
    FUN_1400f0440(&Buckets[uiBucket], apEntry);
}
}   // namespace f4m_14036d230

// @f4 0x14036d250
namespace f4m_14036d250 {
extern "C" void FUN_140005320(void*, void*);

struct Entry;

struct EntryQueue {
    uint64_t data[3];
};

struct EntryBucketQueue {
    EntryQueue Buckets[32];
    volatile uint32_t uiStep;

    void FUN_14036d250(Entry* apEntry, uint32_t auiStepDelay);
};

void EntryBucketQueue::FUN_14036d250(Entry* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += uiStep;
    uiBucket &= 0x1f;
    FUN_140005320(&Buckets[uiBucket], apEntry);
}
}   // namespace f4m_14036d250

// @f4 0x14036d270
namespace f4m_14036d270 {
// Reasoned: the word at 0xffc without its top (flag) bit.
struct FUN_14036d270_Object
{
    uint32_t FUN_14036d270() const;

    uint8_t  unk000[0xffc];
    uint32_t value; // 0xffc
};

uint32_t FUN_14036d270_Object::FUN_14036d270() const
{
    return value & 0x7FFFFFFF;
}
}   // namespace f4m_14036d270

// @f4 0x14036d280
namespace f4m_14036d280 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    long long unka08;
    long long unka10;
    long long unka18;
    long long unka20;
    long long unka28;
    long long unka30;
    long long unka38;
    long long unka40;
    long long unka48;
    long long unka50;
    long long unka58;
    long long unka60;
    long long unka68;
    long long unka70;
    long long unka78;
    long long unka80;
    long long unka88;
    long long unka90;
    long long unka98;
    long long unkaa0;
    long long unkaa8;
    long long unkab0;
    long long unkab8;
    long long unkac0;
    long long unkac8;
    long long unkad0;
    long long unkad8;
    long long unkae0;
    long long unkae8;
    long long unkaf0;
    long long unkaf8;
    long long unkb00;
    long long unkb08;
    long long unkb10;
    long long unkb18;
    long long unkb20;
    long long unkb28;
    long long unkb30;
    long long unkb38;
    long long unkb40;
    long long unkb48;
    long long unkb50;
    long long unkb58;
    long long unkb60;
    long long unkb68;
    long long unkb70;
    long long unkb78;
    long long unkb80;
    long long unkb88;
    long long unkb90;
    long long unkb98;
    long long unkba0;
    long long unkba8;
    long long unkbb0;
    long long unkbb8;
    long long unkbc0;
    long long unkbc8;
    long long unkbd0;
    long long unkbd8;
    long long unkbe0;
    long long unkbe8;
    long long unkbf0;
    long long unkbf8;
    long long unkc00;
    long long unkc08;
    long long unkc10;
    long long unkc18;
    long long unkc20;
    long long unkc28;
    long long unkc30;
    long long unkc38;
    long long unkc40;
    long long unkc48;
    long long unkc50;
    long long unkc58;
    long long unkc60;
    long long unkc68;
    long long unkc70;
    long long unkc78;
    long long unkc80;
    long long unkc88;
    long long unkc90;
    long long unkc98;
    long long unkca0;
    long long unkca8;
    long long unkcb0;
    long long unkcb8;
    long long unkcc0;
    long long unkcc8;
    long long unkcd0;
    long long unkcd8;
    long long unkce0;
    long long unkce8;
    long long unkcf0;
    long long unkcf8;
    long long unkd00;
    long long unkd08;
    long long unkd10;
    long long unkd18;
    long long unkd20;
    long long unkd28;
    long long unkd30;
    long long unkd38;
    long long unkd40;
    long long unkd48;
    long long unkd50;
    long long unkd58;
    long long unkd60;
    long long unkd68;
    long long unkd70;
    long long unkd78;
    long long unkd80;
    long long unkd88;
    long long unkd90;
    long long unkd98;
    long long unkda0;
    long long unkda8;
    long long unkdb0;
    long long unkdb8;
    long long unkdc0;
    long long unkdc8;
    long long unkdd0;
    long long unkdd8;
    long long unkde0;
    long long unkde8;
    long long unkdf0;
    long long unkdf8;
    long long unke00;
    long long unke08;
    long long unke10;
    long long unke18;
    long long unke20;
    long long unke28;
    long long unke30;
    long long unke38;
    long long unke40;
    long long unke48;
    long long unke50;
    long long unke58;
    long long unke60;
    long long unke68;
    long long unke70;
    long long unke78;
    long long unke80;
    long long unke88;
    long long unke90;
    long long unke98;
    long long unkea0;
    long long unkea8;
    long long unkeb0;
    long long unkeb8;
    long long unkec0;
    long long unkec8;
    long long unked0;
    long long unked8;
    long long unkee0;
    long long unkee8;
    long long unkef0;
    long long unkef8;
    long long unkf00;
    long long unkf08;
    long long unkf10;
    long long unkf18;
    long long unkf20;
    long long unkf28;
    long long unkf30;
    long long unkf38;
    long long unkf40;
    long long unkf48;
    long long unkf50;
    long long unkf58;
    long long unkf60;
    long long unkf68;
    long long unkf70;
    long long unkf78;
    long long unkf80;
    long long unkf88;
    long long unkf90;
    long long unkf98;
    long long unkfa0;
    long long unkfa8;
    long long unkfb0;
    long long unkfb8;
    long long unkfc0;
    long long unkfc8;
    long long unkfd0;
    long long unkfd8;
    long long unkfe0;
    long long unkfe8;
    long long unkff0;
    unsigned char padff8;
    unsigned char padff9;
    unsigned char padffa;
    unsigned char padffb;
    unsigned int unkffc;
};

unsigned int FUN_14036d280(C* self)
{
    return self->unkffc;
}
}   // namespace f4m_14036d280

// @f4 0x14036d290
namespace f4m_14036d290 {
// src: reasoned name

extern unsigned char DAT_1459747a0[];

void* FUN_14036d290()
{
    return DAT_1459747a0;
}
}   // namespace f4m_14036d290

// @f4 0x14036d2a0
namespace f4m_14036d2a0 {
// src: reasoned name

extern unsigned char DAT_1458e3fa0[];

void* FUN_14036d2a0()
{
    return DAT_1458e3fa0;
}
}   // namespace f4m_14036d2a0

// @f4 0x14036d2b0
namespace f4m_14036d2b0 {
// src: reasoned name

extern unsigned char DAT_145975e30[];

void* FUN_14036d2b0()
{
    return DAT_145975e30;
}
}   // namespace f4m_14036d2b0

// @f4 0x14036d2c0
namespace f4m_14036d2c0 {
// src: reasoned name

extern unsigned char DAT_145975e70[];

void* FUN_14036d2c0()
{
    return DAT_145975e70;
}
}   // namespace f4m_14036d2c0

// @f4 0x14036d2d0
namespace f4m_14036d2d0 {
// Reasoned: whether two 64-bit keys match apart from their low 7 bits.
struct FUN_14036d2d0_Key
{
    uint64_t value;
    bool FUN_14036d2d0(const FUN_14036d2d0_Key* other) const;
};

bool FUN_14036d2d0_Key::FUN_14036d2d0(const FUN_14036d2d0_Key* other) const
{
    return ((other->value ^ value) & ~(uint64_t)0x7F) == 0;
}
}   // namespace f4m_14036d2d0

// @f4 0x14036d2e0
namespace f4m_14036d2e0 {
// Reasoned: the first word with its low 7 bits cleared.
struct FUN_14036d2e0_Object
{
    uint64_t FUN_14036d2e0() const;

    uint32_t value; // 0x00
};

uint64_t FUN_14036d2e0_Object::FUN_14036d2e0() const
{
    return value & 0xFFFFFF80u;
}
}   // namespace f4m_14036d2e0

// @f4 0x14036d2f0
namespace f4m_14036d2f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_14036d2f0(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14036d2f0

// @f4 0x14036d300
namespace f4m_14036d300 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftRightQwordAt8By20(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[1]) >> 0x20;
}
}   // namespace f4m_14036d300

// @f4 0x14036d310
namespace f4m_14036d310 {
class NiAVObject {
public:
    bool FUN_14036d310();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_14036d310()
{
    return flags == 0;
}
}   // namespace f4m_14036d310

// @f4 0x14036d320
namespace f4m_14036d320 {
class NiAVObject {
public:
    bool FUN_14036d320();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_14036d320()
{
    return flags == 0;
}
}   // namespace f4m_14036d320

// @f4 0x14036d330
namespace f4m_14036d330 {
class NiAVObject {
public:
    bool FUN_14036d330();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_14036d330()
{
    return flags == 0;
}
}   // namespace f4m_14036d330

// @f4 0x14036d340
namespace f4m_14036d340 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* FUN_14036d340(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_14036d340

// @f4 0x14036d350
namespace f4m_14036d350 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14036d350 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_14036d350(Owner_14036d350* p) { return p->value; }
}   // namespace f4m_14036d350

// @f4 0x14036d360
namespace f4m_14036d360 {
struct Obj { char m_pad[1]; };
Obj* FUN_14036d360(Obj* self) { return (Obj*)((char*)self + 0xffc); }
}   // namespace f4m_14036d360

// @f4 0x14036d370
namespace f4m_14036d370 {
struct Obj { char m_pad[1]; };
Obj* FUN_14036d370(Obj* self) { return (Obj*)((char*)self + 0xffc); }
}   // namespace f4m_14036d370

// @f4 0x14036d380
namespace f4m_14036d380 {
// src: REASONED returns the upper 32 bits of the referenced 64-bit value.
uint64_t GetUpperDword(const uint64_t* value) {
    return *value >> 32;
}
}   // namespace f4m_14036d380

// @f4 0x14036d390
namespace f4m_14036d390 {
class NiObject {
public:
    bool FUN_14036d390(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_14036d390(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_14036d390

// @f4 0x14036d3a0
namespace f4m_14036d3a0 {
extern void* DAT_1458e3f80;

bool FUN_14036d3a0()
{
    return DAT_1458e3f80 != 0;
}
}   // namespace f4m_14036d3a0

// @f4 0x14036d3b0
namespace f4m_14036d3b0 {
extern void* DAT_1458d08a8;

bool FUN_14036d3b0()
{
    return DAT_1458d08a8 != 0;
}
}   // namespace f4m_14036d3b0

// @f4 0x14036d3c0
namespace f4m_14036d3c0 {
extern void *DAT_1458e3f88;

bool FUN_14036d3c0() { return DAT_1458e3f88 != nullptr; }
}   // namespace f4m_14036d3c0

// @f4 0x14036d3d0
namespace f4m_14036d3d0 {
extern void* DAT_1458e3f90;

bool FUN_14036d3d0()
{
    return DAT_1458e3f90 != 0;
}
}   // namespace f4m_14036d3d0

// @f4 0x14036d3e0
namespace f4m_14036d3e0 {
namespace BSResource {
class ID {
public:
    ID(const char*) throw();
private:
    uint32_t hashParts[3];
};
}

namespace BSTextureDB {
class TextureIDs {
public:
    BSResource::ID dds, ddx, btx, empty;
};
}

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern volatile long DAT_1458e3f40;
extern unsigned DAT_1458e3f78;
extern BSTextureDB::TextureIDs DAT_1458e3f48;
extern const char DAT_142c4bb83[];
extern void FUN_142b67eb0();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" int atexit(void (*)());

template <>
// src: PC_PDB_2019 0x14036d3e0
BSTextureDB::TextureIDs& BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance()
{
    long state = DAT_1458e3f40;
    if (state != 2) {
        const long initializing = 1;
        state = _InterlockedCompareExchange(&DAT_1458e3f40, initializing, 0);
        if (state == initializing) {
            unsigned spins = 0;
            do {
                unsigned long delay;
                if (spins < 10000) {
                    ++spins;
                    delay = 0;
                } else {
                    delay = initializing;
                }
                Sleep(delay);
                state = DAT_1458e3f40;
            } while (state == initializing);
        }
    }

    const unsigned flags = DAT_1458e3f78;
    BSTextureDB::TextureIDs& ids = DAT_1458e3f48;
    if ((flags & 1) == 0) {
        DAT_1458e3f78 = flags | 1;
        new (&ids.dds) BSResource::ID(".dds");
        new (&ids.ddx) BSResource::ID(".ddx");
        new (&ids.btx) BSResource::ID(".btx");
        new (&ids.empty) BSResource::ID(DAT_142c4bb83);
        atexit(FUN_142b67eb0);
    }

    if (state == 0) {
        _mm_mfence();
        DAT_1458e3f40 = 2;
    }
    return ids;
}
}   // namespace f4m_14036d3e0

// @f4 0x14036d6e0
namespace f4m_14036d6e0 {
struct Key
{
    uint64_t high;
    uint64_t low;

    bool operator==(const Key& other) const
    {
        return (high == other.high) & (low == other.low);
    }

    bool operator<(const Key& other) const
    {
        return (high < other.high) | ((high == other.high) & (low < other.low));
    }
};

struct KeyPage
{
    Key keys[255];
    uint32_t parentPage;
    uint32_t previousPage;
    uint32_t nextPage;
    uint32_t count;
};

uint32_t FUN_14036d6e0(const KeyPage* page, const Key& key)
{
    uint32_t lower = 0;
    uint32_t upper = page->count;
    if (lower < upper)
    {
        do
        {
            uint32_t middle = (upper + lower) >> 1;
            const Key& entry = page->keys[middle];
            if (key == entry)
                return middle;
            if (key < entry)
                upper = middle;
            else
                lower = middle + 1;
        }
        while (lower < upper);
        return upper;
    }
    return upper;
}
}   // namespace f4m_14036d6e0

// @f4 0x14036dbd0
namespace f4m_14036dbd0 {
enum IO_TASK_PRIORITY {};
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
  FileID() : uiFile(0), uiExt(0) {}
  FileID(unsigned, unsigned);
  FileID &operator=(const FileID &rhs) {
    const uint64_t key = rhs.Key();
    uiFile = unsigned(key);
    uiExt = unsigned(key >> 32);
    return *this;
  }
  uint64_t Key() const { return uiFile | (uint64_t(uiExt) << 32); }
};
struct ID : public FileID {
  unsigned uiDir;
  ID() : uiDir(0) {}
  ID(unsigned dir, unsigned file, unsigned ext)
      : FileID(file, ext), uiDir(dir) {}
  ID &operator=(const ID &rhs) {
    uiDir = rhs.uiDir;
    FileID::operator=(rhs);
    return *this;
  }
};

} // namespace BSResource
class QueuedFile {
public:
  virtual ~QueuedFile();
  unsigned char schedulingData[0x28];
  volatile long iRefCount;
  void QueueMe();
};
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {
public:
  unsigned char requestData[0xd0 - 0x38];
  void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  void AddRequest(const BSResource::ID &, bool, bool, unsigned, bool, bool,
                  bool);
};
} // namespace BSTextureDB
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : m_pObject(0) {}
  ~BSTSmartPointer() {
    if (m_pObject && !_InterlockedDecrement(&m_pObject->iRefCount))
      delete m_pObject;
  }
  BSTSmartPointer &operator=(T *rhs) {
    if (rhs != m_pObject) {
      T *old = m_pObject;
      if (rhs)
        _InterlockedIncrement(&rhs->iRefCount);
      m_pObject = rhs;
      if (old && !_InterlockedDecrement(&old->iRefCount))
        delete old;
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};
template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *parent, IO_TASK_PRIORITY priority)
      : pParent(parent), ePriority(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.m_pObject)
      spCollection.m_pObject->QueueMe();
  }
  const BSTSmartPointer<T> &operator->() {
    if (!spCollection.m_pObject)
      spCollection = new T(ePriority, pParent);
    return spCollection;
  }
  BSTSmartPointer<T> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};
namespace BSTextureDB {
struct TextureIDs {
  BSResource::FileID id;
};
} // namespace BSTextureDB
extern BSTextureDB::TextureIDs &FUN_14036d3e0();
extern unsigned DAT_145efe564, DAT_145efe574, DAT_145e4fcbc, DAT_145c0c3fc,
    DAT_14671ed74;
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
  uint64_t HighBits, LowBits;
  CDXInfoKey() : HighBits(0), LowBits(0) {}
  CDXInfoKey(const CDXInfoKey &cell, int type)
      : HighBits((cell.HighBits & ~uint64_t(127)) | type), LowBits(0) {}
  static unsigned TypeToExt(unsigned type) {
    unsigned ext = 0;
    switch (type) {
    case 3:
    case 4:
      ext = FUN_14036d3e0().id.uiExt;
      break;
    case 1:
      ext = DAT_145efe564;
      break;
    case 2:
      ext = DAT_145efe574;
      break;
    case 5:
      ext = DAT_145e4fcbc;
      break;
    case 0:
      ext = DAT_145c0c3fc;
      break;
    case 7:
      ext = DAT_14671ed74;
      break;
    }
    return ext;
  }
  void GetResourceID(BSResource::ID &id) {
    unsigned ext = TypeToExt(unsigned(HighBits & 127));
    const uint64_t file = LowBits;
    id = BSResource::ID(unsigned(file >> 32), unsigned(file), ext);
  }
};
} // namespace BGSCombinedCellGeometryDB
namespace BSBTreeFile {
template <class KEY, unsigned PAGE_SIZE> struct PageBasics {
  enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
  struct InteriorNode {
    KEY Keys[MAX_KEYS];
    unsigned __int64 Children[MAX_KEYS + 1];
    unsigned char pad[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
    unsigned uiCount;
  };
};

template <class T, class KEY, unsigned PAGE_SIZE>
struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
  enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };

  struct LeafNode {
    T Entries[MAX_ENTRIES];
    unsigned char pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
    unsigned uiCount;
  };
  static bool Search(const LeafNode *leaf, const KEY &key, unsigned &position) {
    unsigned count = leaf->uiCount & 0x7fffffff;
    unsigned lo = 0, hi = count;
    while (lo < hi) {
      unsigned mid = (lo + hi) >> 1;
      const KEY &entry = leaf->Entries[mid];
      if ((key.HighBits > entry.HighBits) |
          ((key.HighBits == entry.HighBits) & (key.LowBits > entry.LowBits)))
        lo = mid + 1;
      else
        hi = mid;
    }
    position = hi;
    return hi < count && ((leaf->Entries[hi].HighBits == key.HighBits) &
                          (leaf->Entries[hi].LowBits == key.LowBits));
  }
};

template <class PAGER, class IMPL, unsigned MAX_DEPTH>
class BPTree : public IMPL {
public:
  typedef typename IMPL::InteriorNode InteriorNode;
  typedef typename IMPL::LeafNode LeafNode;
  struct PagePtr {
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    PagePtr Pages[MAX_DEPTH];
    unsigned Positions[MAX_DEPTH];
    unsigned uiDepth;
  };

  static InteriorNode *AsInterior(void *apPage) {
    InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
    return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
  }
  bool CursorGoto(Cursor &cursor,
                  const BGSCombinedCellGeometryDB::CDXInfoKey &key) const {
    bool found = false;
    if (cursor.Pages[0].pPage != pRoot) {
      cursor.Pages[0].pPage = pRoot;
      cursor.Pages[0].uiIndex = uiRootPageIndex;
    }
    unsigned depth = 0;
    do {
      unsigned level = depth++;
      void *page = cursor.Pages[level].pPage;
      InteriorNode *node = AsInterior(page);
      if (node) {
        unsigned begin = 0, end = node->uiCount;
        while (begin < end) {
          unsigned mid = (end + begin) >> 1;
          const BGSCombinedCellGeometryDB::CDXInfoKey &entry = node->Keys[mid];
          bool sameHigh = key.HighBits == entry.HighBits;
          if (sameHigh & (key.LowBits == entry.LowBits)) {
            end = mid;
            break;
          }
          if ((sameHigh & (key.LowBits < entry.LowBits)) |
              (key.HighBits < entry.HighBits))
            end = mid;
          else
            begin = mid + 1;
        }
        cursor.Positions[level] = end;
        if (cursor.Pages[depth].uiIndex != node->Children[end]) {
          cursor.Pages[depth].pPage =
              reinterpret_cast<void *>(node->Children[end]);
          cursor.Pages[depth].uiIndex = node->Children[end];
        }
      } else {
        found = IMPL::Search(static_cast<LeafNode *>(page), key,
                             cursor.Positions[level]);
      }
    } while (depth < uiDepth);
    cursor.uiDepth = depth;
    return found;
  }
  bool CursorNext(Cursor &arCursor,
                  BGSCombinedCellGeometryDB::CDXInfoKey &arEntry) const;

  PAGER *pFPol;
  void *pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned uiActive;
  unsigned uiDepth;
};

} // namespace BSBTreeFile
namespace BGSCombinedCellGeometryDB {
class CDX {
public:
  class Pager;
  typedef BSBTreeFile::BPTree<
      Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>
      Tree;
  unsigned char registryState[0xc];
  unsigned RWLock[2];
  unsigned char Pg;
  Tree Tr;
  void QueueTextures(Tree::Cursor &, const CDXInfoKey &, unsigned,
                     IO_TASK_PRIORITY, QueuedFile *) throw();
};

// src: PC_PDB_2019 0x14036dbd0
void CDX::QueueTextures(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey,
                        unsigned aLoadLevel, IO_TASK_PRIORITY aePriority,
                        QueuedFile *apParent) throw() {
  CDXInfoKey workingKey;
  BSResource::ID workingID;
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> task(apParent,
                                                                  aePriority);
  {
    enum TextureType { FirstTexture = 3, LastTexture = 4 };
    for (TextureType type = FirstTexture; unsigned(type) <= LastTexture;
         type = TextureType(type + 1)) {
      const CDXInfoKey startKey(aCellKey, type);

      bool isSRGB = type == LastTexture;
      Tr.CursorGoto(aCursor, startKey);
      while (Tr.CursorNext(aCursor, workingKey) &&
             workingKey.HighBits == startKey.HighBits) {
        workingKey.GetResourceID(workingID);
        task->AddRequest(workingID, false, false, aLoadLevel, false, isSRGB,
                         true);
      }
    }
  }
}
} // namespace BGSCombinedCellGeometryDB
}   // namespace f4m_14036dbd0

// @f4 0x14036de30
namespace f4m_14036de30 {
struct RefObj {
    virtual void Destroy(int flag);
    uint8_t pad8[0x28];
    long refs;
};

struct CArgs {
    uint8_t handleInfo[0x10];
    RefObj* obj;
    void* name;
};

struct Entry {
    uint8_t pad0[0xc];
    uint32_t flags;
};

bool FUN_1400ef9a0(void* db, Entry* apEntry, CArgs* cargs, bool flag);
void FUN_14035c070(void* dst, const void* src);
bool FUN_14036c6d0(void* db, unsigned int priority, bool flag);
bool FUN_14036f3e0(void* streamer, Entry* apEntry, unsigned int priority, const CArgs* cargs);
void* FUN_141b41d40(void* dst, const char* str);
void FUN_141b41d70(void* dst, const void* src);
void FUN_141b41e60(void* str);

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t EStreamer;

    uint32_t FUN_14036de30(const char* apNameText, Entry* apEntry, unsigned int aPriority, const void* arUserArgs);
};

uint32_t EntryDBBase::FUN_14036de30(const char* apNameText, Entry* apEntry, unsigned int aPriority, const void* arUserArgs)
{
    void* tmpName;
    CArgs cargs;
    void* pName = FUN_141b41d40(&tmpName, apNameText);
    FUN_14035c070(&cargs, arUserArgs);
    FUN_141b41d70(&cargs.name, pName);
    FUN_141b41e60(&tmpName);

    unsigned int popPriority = (aPriority != 0) ? (aPriority - 1) : 0;
    uint32_t result = 6;
    while (!FUN_14036f3e0(&EStreamer, apEntry, aPriority, &cargs)) {
        if (!FUN_14036c6d0(this, popPriority, true)) {
            FUN_1400ef9a0(this, apEntry, &cargs, false);
            result = ((apEntry->flags & 0x70000000) != 0x30000000);
            break;
        }
    }

    FUN_141b41e60(&cargs.name);
    RefObj* obj = cargs.obj;
    if (obj) {
        long n = _InterlockedDecrement(&obj->refs);
        if (n == 0) {
            obj->Destroy(1);
        }
    }
    return result;
}
}   // namespace f4m_14036de30
