// src/f4staging/f4blk_1401e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1401e7030
namespace f4m_1401e7030 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1401e7030(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401e7030

// @f4 0x1401e7090
namespace f4m_1401e7090 {
// FUN_1401e7090: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401e7090;

class Checker_1401e7090 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401e7090* a_item);  // 20
};

struct Callback_1401e7090 {
    bool*              result;   // 00
    Checker_1401e7090* checker;  // 08

    uint32_t FUN_1401e7090(void* a_key, Item_1401e7090* a_item);
};

uint32_t Callback_1401e7090::FUN_1401e7090(void* a_key, Item_1401e7090* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401e7090

// @f4 0x1401e70e0
namespace f4m_1401e70e0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1401e70e0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401e70e0

// @f4 0x1401e7140
namespace f4m_1401e7140 {
// FUN_1401e7140: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401e7140;

class Checker_1401e7140 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401e7140* a_item);  // 20
};

struct Callback_1401e7140 {
    bool*              result;   // 00
    Checker_1401e7140* checker;  // 08

    uint32_t FUN_1401e7140(void* a_key, Item_1401e7140* a_item);
};

uint32_t Callback_1401e7140::FUN_1401e7140(void* a_key, Item_1401e7140* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401e7140

// @f4 0x1401e7180
namespace f4m_1401e7180 {
struct BSFixedString;
extern void FUN_1401e14a0(unsigned category, const BSFixedString& statistic, const char* displayName, unsigned value, bool enabled);

extern BSFixedString DAT_1458df170;
extern BSFixedString DAT_1458df180;
extern BSFixedString DAT_1458df188;
extern BSFixedString DAT_1458df190;
extern BSFixedString DAT_1458df198;
extern BSFixedString DAT_1458df1a0;
extern BSFixedString DAT_1458df1a8;
extern BSFixedString DAT_1458df1b0;
extern BSFixedString DAT_1458df1b8;
extern BSFixedString DAT_1458df1c0;
extern BSFixedString DAT_1458df1c8;
extern BSFixedString DAT_1458df1d0;
extern BSFixedString DAT_1458df1d8;
extern BSFixedString DAT_1458df1e0;
extern BSFixedString DAT_1458df1e8;
extern BSFixedString DAT_1458df1f0;
extern BSFixedString DAT_1458df1f8;
extern BSFixedString DAT_1458df200;
extern BSFixedString DAT_1458df208;
extern BSFixedString DAT_1458df210;
extern BSFixedString DAT_1458df218;
extern BSFixedString DAT_1458df220;
extern BSFixedString DAT_1458df228;
extern BSFixedString DAT_1458df230;
extern BSFixedString DAT_1458df238;
extern BSFixedString DAT_1458df240;
extern BSFixedString DAT_1458df248;
extern BSFixedString DAT_1458df250;
extern BSFixedString DAT_1458df258;
extern BSFixedString DAT_1458df260;
extern BSFixedString DAT_1458df268;
extern BSFixedString DAT_1458df270;
extern BSFixedString DAT_1458df278;
extern BSFixedString DAT_1458df280;
extern BSFixedString DAT_1458df400;
extern BSFixedString DAT_1458df408;
extern BSFixedString DAT_1458df410;
extern BSFixedString DAT_1458df288;
extern BSFixedString DAT_1458df290;
extern BSFixedString DAT_1458df298;
extern BSFixedString DAT_1458df2a0;
extern BSFixedString DAT_1458df2a8;
extern BSFixedString DAT_1458df2b0;
extern BSFixedString DAT_1458df2b8;
extern BSFixedString DAT_1458df2c0;
extern BSFixedString DAT_1458df2c8;
extern BSFixedString DAT_1458df2d0;
extern BSFixedString DAT_1458df2d8;
extern BSFixedString DAT_1458df2e0;
extern BSFixedString DAT_1458df2f0;
extern BSFixedString DAT_1458df2f8;
extern BSFixedString DAT_1458df300;
extern BSFixedString DAT_1458df308;
extern BSFixedString DAT_1458df310;
extern BSFixedString DAT_1458df318;
extern BSFixedString DAT_1458df320;
extern BSFixedString DAT_1458df328;
extern BSFixedString DAT_1458df330;
extern BSFixedString DAT_1458df338;
extern BSFixedString DAT_1458df340;
extern BSFixedString DAT_1458df348;
extern BSFixedString DAT_1458df350;
extern BSFixedString DAT_1458df358;
extern BSFixedString DAT_1458df368;
extern BSFixedString DAT_1458df370;
extern BSFixedString DAT_1458df378;
extern BSFixedString DAT_1458df380;
extern BSFixedString DAT_1458df388;
extern BSFixedString DAT_1458df390;
extern BSFixedString DAT_1458df398;
extern BSFixedString DAT_1458df3a0;
extern BSFixedString DAT_1458df3a8;
extern BSFixedString DAT_1458df3c8;
extern BSFixedString DAT_1458df3d8;
extern BSFixedString DAT_1458df3d0;
extern BSFixedString DAT_1458df3e0;
extern BSFixedString DAT_1458df3e8;
extern BSFixedString DAT_1458df3f0;
extern BSFixedString DAT_1458df3f8;
extern BSFixedString DAT_1458df418;
extern BSFixedString DAT_1458df420;
extern BSFixedString DAT_1458df428;
extern BSFixedString DAT_1458df430;
extern BSFixedString DAT_1458df438;
extern BSFixedString DAT_1458df440;
extern BSFixedString DAT_1458df448;
extern BSFixedString DAT_1458df450;
extern BSFixedString DAT_1458df458;
extern BSFixedString DAT_1458df460;
extern BSFixedString DAT_1458df468;
extern BSFixedString DAT_1458df470;
extern BSFixedString DAT_1458df478;
extern BSFixedString DAT_1458df480;
extern BSFixedString DAT_1458df3b0;
extern BSFixedString DAT_1458df178;
extern BSFixedString DAT_1458df2e8;
extern BSFixedString DAT_1458df3b8;
extern BSFixedString DAT_1458df3c0;
extern BSFixedString DAT_1458df360;

extern const char* DAT_1436db040;
extern const char* DAT_1436db058;
extern const char* DAT_1436db070;
extern const char* DAT_1436db088;
extern const char* DAT_1436db0a0;
extern const char* DAT_1436db0b8;
extern const char* DAT_1436db0d0;
extern const char* DAT_1436db0e8;
extern const char* DAT_1436db100;
extern const char* DAT_1436db118;
extern const char* DAT_1436db130;
extern const char* DAT_1436db148;
extern const char* DAT_1436db160;
extern const char* DAT_1436db178;
extern const char* DAT_1436db190;
extern const char* DAT_1436db1a8;
extern const char* DAT_1436db1c0;
extern const char* DAT_1436db1d8;
extern const char* DAT_1436db1f0;
extern const char* DAT_1436db208;
extern const char* DAT_1436db220;
extern const char* DAT_1436db238;
extern const char* DAT_1436db250;
extern const char* DAT_1436db268;
extern const char* DAT_1436db280;
extern const char* DAT_1436db298;
extern const char* DAT_1436db2b0;
extern const char* DAT_1436db2c8;
extern const char* DAT_1436db2e0;
extern const char* DAT_1436db2f8;
extern const char* DAT_1436db310;
extern const char* DAT_1436db328;
extern const char* DAT_1436db340;
extern const char* DAT_1436db358;
extern const char* DAT_1436db760;
extern const char* DAT_1436db370;
extern const char* DAT_1436db388;
extern const char* DAT_1436db3a0;
extern const char* DAT_1436db3b8;
extern const char* DAT_1436db3d0;
extern const char* DAT_1436db3e8;
extern const char* DAT_1436db400;
extern const char* DAT_1436db418;
extern const char* DAT_1436db430;
extern const char* DAT_1436db448;
extern const char* DAT_1436db460;
extern const char* DAT_1436db478;
extern const char* DAT_1436db490;
extern const char* DAT_1436db4a8;
extern const char* DAT_1436db4c0;
extern const char* DAT_1436db4d8;
extern const char* DAT_1436db4f0;
extern const char* DAT_1436db508;
extern const char* DAT_1436db520;
extern const char* DAT_1436db538;
extern const char* DAT_1436db550;
extern const char* DAT_1436db568;
extern const char* DAT_1436db580;
extern const char* DAT_1436db598;
extern const char* DAT_1436db5b0;
extern const char* DAT_1436db5c8;
extern const char* DAT_1436db5e0;
extern const char* DAT_1436db5f8;
extern const char* DAT_1436db610;
extern const char* DAT_1436db628;
extern const char* DAT_1436db640;
extern const char* DAT_1436db658;
extern const char* DAT_1436db670;
extern const char* DAT_1436db688;
extern const char* DAT_1436db6a0;
extern const char* DAT_1436db6b8;
extern const char* DAT_1436db6e8;
extern const char* DAT_1436db6d0;
extern const char* DAT_1436db700;
extern const char* DAT_1436db718;
extern const char* DAT_1436db730;
extern const char* DAT_1436db748;
extern const char* DAT_1436db778;
extern const char* DAT_1436db790;
extern const char* DAT_1436db7a8;
extern const char* DAT_1436db7c0;
extern const char* DAT_1436db7d8;
extern const char* DAT_1436db7f0;
extern const char* DAT_1436db808;
extern const char* DAT_1436db820;
extern const char* DAT_1436db838;
extern const char* DAT_1436db850;
extern const char* DAT_1436db868;
extern const char* DAT_1436db880;
extern const char* DAT_1436db898;
extern const char* DAT_1436db8b0;

void FUN_1401e7180() {
    FUN_1401e14a0(0, DAT_1458df170, DAT_1436db040, 0, true);  // Locations Discovered
    FUN_1401e14a0(0, DAT_1458df180, DAT_1436db058, 0, true);  // Locations Cleared
    FUN_1401e14a0(0, DAT_1458df188, DAT_1436db070, 0, true);  // Days Passed
    FUN_1401e14a0(0, DAT_1458df190, DAT_1436db088, 0, true);  // Hours Slept
    FUN_1401e14a0(0, DAT_1458df198, DAT_1436db0a0, 0, true);  // Hours Waiting
    FUN_1401e14a0(0, DAT_1458df1a0, DAT_1436db0b8, 0, true);  // Caps Found
    FUN_1401e14a0(0, DAT_1458df1a8, DAT_1436db0d0, 0, true);  // Most Caps Carried
    FUN_1401e14a0(0, DAT_1458df1b0, DAT_1436db0e8, 0, true);  // Junk Collected
    FUN_1401e14a0(0, DAT_1458df1b8, DAT_1436db100, 0, true);  // Chests Looted
    FUN_1401e14a0(0, DAT_1458df1c0, DAT_1436db118, 0, true);  // Magazines Found
    FUN_1401e14a0(0, DAT_1458df1c8, DAT_1436db130, 0, true);  // Food Eaten
    FUN_1401e14a0(0, DAT_1458df1d0, DAT_1436db148, 0, true);  // Stimpaks Taken
    FUN_1401e14a0(0, DAT_1458df1d8, DAT_1436db160, 0, true);  // Rad-X Taken
    FUN_1401e14a0(0, DAT_1458df1e0, DAT_1436db178, 0, true);  // RadAway Taken
    FUN_1401e14a0(0, DAT_1458df1e8, DAT_1436db190, 0, true);  // Chems Taken
    FUN_1401e14a0(0, DAT_1458df1f0, DAT_1436db1a8, 0, true);  // Fusion Cores Used
    FUN_1401e14a0(0, DAT_1458df1f8, DAT_1436db1c0, 0, true);  // Times Addicted
    FUN_1401e14a0(0, DAT_1458df200, DAT_1436db1d8, 0, true);  // Mines Disarmed
    FUN_1401e14a0(0, DAT_1458df208, DAT_1436db1f0, 0, true);  // Pants Exploded
    FUN_1401e14a0(0, DAT_1458df210, DAT_1436db208, 0, true);  // Corpses Eaten
    FUN_1401e14a0(0, DAT_1458df218, DAT_1436db220, 0, true);  // Persuasion Successes
    FUN_1401e14a0(0, DAT_1458df220, DAT_1436db238, 0, true);  // Bobbleheads Collected
    FUN_1401e14a0(0, DAT_1458df228, DAT_1436db250, 0, true);  // Sandman Kills
    FUN_1401e14a0(0, DAT_1458df230, DAT_1436db268, 0, true);  // Paralyzing Punches
    FUN_1401e14a0(0, DAT_1458df238, DAT_1436db280, 0, true);  // Robots Hacked
    FUN_1401e14a0(0, DAT_1458df240, DAT_1436db298, 0, true);  // Mysterious Stranger Visits
    FUN_1401e14a0(0, DAT_1458df248, DAT_1436db2b0, 0, true);  // Investments Made
    FUN_1401e14a0(0, DAT_1458df250, DAT_1436db2c8, 0, true);  // Animals Friended
    FUN_1401e14a0(0, DAT_1458df258, DAT_1436db2e0, 0, true);  // Wasteland Whispers
    FUN_1401e14a0(0, DAT_1458df260, DAT_1436db2f8, 0, true);  // Intimidations
    FUN_1401e14a0(0, DAT_1458df268, DAT_1436db310, 0, true);  // Cores Ejected
    FUN_1401e14a0(0, DAT_1458df270, DAT_1436db328, 0, true);  // Bright Ideas
    FUN_1401e14a0(0, DAT_1458df278, DAT_1436db340, 0, true);  // Levels Survived
    FUN_1401e14a0(0, DAT_1458df280, DAT_1436db358, 0, true);  // Days Survived
    FUN_1401e14a0(7, DAT_1458df400, DAT_1436db760, 0, true);  // Fatman Deaths
    FUN_1401e14a0(7, DAT_1458df408, "", 0, true);
    FUN_1401e14a0(7, DAT_1458df410, "", 0, true);
    FUN_1401e14a0(1, DAT_1458df288, DAT_1436db370, 0, true);  // Quests Completed
    FUN_1401e14a0(1, DAT_1458df290, DAT_1436db388, 0, true);  // Misc Objectives Completed
    FUN_1401e14a0(1, DAT_1458df298, DAT_1436db3a0, 0, true);  // Main Quests Completed
    FUN_1401e14a0(1, DAT_1458df2a0, DAT_1436db3b8, 0, true);  // Side Quests Completed
    FUN_1401e14a0(1, DAT_1458df2a8, DAT_1436db3d0, 0, false);  // Brotherhood of Steel Quests Completed
    FUN_1401e14a0(1, DAT_1458df2b0, DAT_1436db3e8, 0, false);  // Institute Quests Completed
    FUN_1401e14a0(1, DAT_1458df2b8, DAT_1436db400, 0, false);  // Minutemen Quests Completed
    FUN_1401e14a0(1, DAT_1458df2c0, DAT_1436db418, 0, false);  // Railroad Quests Completed
    FUN_1401e14a0(1, DAT_1458df2c8, DAT_1436db430, 0, false);  // Automatron Quests Completed
    FUN_1401e14a0(2, DAT_1458df2d0, DAT_1436db448, 0, true);  // People Killed
    FUN_1401e14a0(2, DAT_1458df2d8, DAT_1436db460, 0, true);  // Animals Killed
    FUN_1401e14a0(2, DAT_1458df2e0, DAT_1436db478, 0, true);  // Creatures Killed
    FUN_1401e14a0(2, DAT_1458df2f0, DAT_1436db490, 0, true);  // Robots Killed
    FUN_1401e14a0(2, DAT_1458df2f8, DAT_1436db4a8, 0, true);  // Synths Killed
    FUN_1401e14a0(2, DAT_1458df300, DAT_1436db4c0, 0, true);  // Turrets Killed
    FUN_1401e14a0(2, DAT_1458df308, DAT_1436db4d8, 0, true);  // Legendary Enemies Killed
    FUN_1401e14a0(2, DAT_1458df310, DAT_1436db4f0, 0, true);  // Critical Strikes
    FUN_1401e14a0(2, DAT_1458df318, DAT_1436db508, 0, true);  // Sneak Attacks
    FUN_1401e14a0(2, DAT_1458df320, DAT_1436db520, 0, true);  // Backstabs
    FUN_1401e14a0(2, DAT_1458df328, DAT_1436db538, 0, true);  // Weapons Disarmed
    FUN_1401e14a0(2, DAT_1458df330, DAT_1436db550, 0, true);  // Grand Slams
    FUN_1401e14a0(2, DAT_1458df338, DAT_1436db568, 0, true);  // Fits of Rage
    FUN_1401e14a0(2, DAT_1458df340, DAT_1436db580, 0, true);  // Money Shots
    FUN_1401e14a0(2, DAT_1458df348, DAT_1436db598, 0, true);  // Grim Reaper Sprints
    FUN_1401e14a0(2, DAT_1458df350, DAT_1436db5b0, 0, true);  // Four Leaf Clovers
    FUN_1401e14a0(2, DAT_1458df358, DAT_1436db5c8, 0, true);  // Ricochets
    FUN_1401e14a0(3, DAT_1458df368, DAT_1436db5e0, 0, true);  // Weapon Mods Created
    FUN_1401e14a0(3, DAT_1458df370, DAT_1436db5f8, 0, true);  // Armor Mods Created
    FUN_1401e14a0(3, DAT_1458df378, DAT_1436db610, 0, true);  // Plants Harvested
    FUN_1401e14a0(3, DAT_1458df380, DAT_1436db628, 0, true);  // Chems Crafted
    FUN_1401e14a0(3, DAT_1458df388, DAT_1436db640, 0, true);  // Food Cooked
    FUN_1401e14a0(3, DAT_1458df390, DAT_1436db658, 0, true);  // Workshops Unlocked
    FUN_1401e14a0(3, DAT_1458df398, DAT_1436db670, 0, true);  // Items Scrapped
    FUN_1401e14a0(3, DAT_1458df3a0, DAT_1436db688, 0, true);  // Objects Built
    FUN_1401e14a0(3, DAT_1458df3a8, DAT_1436db6a0, 0, true);  // Supply Lines Created
    FUN_1401e14a0(4, DAT_1458df3c8, DAT_1436db6b8, 0, true);  // Locks Picked
    FUN_1401e14a0(4, DAT_1458df3d8, DAT_1436db6e8, 0, true);  // Computers Hacked
    FUN_1401e14a0(4, DAT_1458df3d0, DAT_1436db6d0, 0, true);  // Pockets Picked
    FUN_1401e14a0(4, DAT_1458df3e0, DAT_1436db700, 0, true);  // Items Stolen
    FUN_1401e14a0(4, DAT_1458df3e8, DAT_1436db718, 0, true);  // Assaults
    FUN_1401e14a0(4, DAT_1458df3f0, DAT_1436db730, 0, true);  // Murders
    FUN_1401e14a0(4, DAT_1458df3f8, DAT_1436db748, 0, true);  // Trespasses
    FUN_1401e14a0(5, DAT_1458df418, DAT_1436db778, 0, true);  // People
    FUN_1401e14a0(5, DAT_1458df420, DAT_1436db790, 0, true);  // Buildings
    FUN_1401e14a0(5, DAT_1458df428, DAT_1436db7a8, 0, true);  // Power
    FUN_1401e14a0(5, DAT_1458df430, DAT_1436db7c0, 0, true);  // Food
    FUN_1401e14a0(5, DAT_1458df438, DAT_1436db7d8, 0, true);  // Water
    FUN_1401e14a0(5, DAT_1458df440, DAT_1436db7f0, 0, true);  // Happiness
    FUN_1401e14a0(7, DAT_1458df448, DAT_1436db808, 0, true);  // HSRedMenace
    FUN_1401e14a0(7, DAT_1458df450, DAT_1436db820, 0, true);  // HSAtomicCommand
    FUN_1401e14a0(7, DAT_1458df458, DAT_1436db838, 0, true);  // HSZetaInvaders
    FUN_1401e14a0(7, DAT_1458df460, DAT_1436db850, 0, true);  // HSPipfall
    FUN_1401e14a0(7, DAT_1458df468, DAT_1436db868, 0, true);  // HSJangles
    FUN_1401e14a0(7, DAT_1458df470, DAT_1436db880, 0, true);  // HSGrognak
    FUN_1401e14a0(7, DAT_1458df478, DAT_1436db898, 0, true);  // HSAutomatron
    FUN_1401e14a0(7, DAT_1458df480, DAT_1436db8b0, 0, true);  // PlayedFutureRetroHolotape
    FUN_1401e14a0(7, DAT_1458df3b0, "", 0, true);
    FUN_1401e14a0(7, DAT_1458df178, "", 0, true);
    FUN_1401e14a0(7, DAT_1458df2e8, "", 0, true);
    FUN_1401e14a0(7, DAT_1458df3b8, "", 0, true);
    FUN_1401e14a0(7, DAT_1458df3c0, "", 0, true);
    FUN_1401e14a0(7, DAT_1458df360, "", 0, true);
}
}   // namespace f4m_1401e7180

// @f4 0x1401e7d70
namespace f4m_1401e7d70 {
class NiAVObject;
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    const char* data;
};
extern BSFixedString DAT_145c08ef8, DAT_145c08f00;
extern char DAT_1436dba00[];
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fd0(BSTArrayHeapAllocator*);
struct SmallObjectArray {
    unsigned int capacity;
    union { NiAVObject* heap; NiAVObject* local[4]; } storage;
    BSTArrayBase base;
    SmallObjectArray() : capacity(0x80000000) { FUN_141b10d00(&base); }
};
void FUN_1401eaf70(SmallObjectArray*,NiAVObject*);
struct SegmentMap {
    char traits[12];
    unsigned int uiSize, uiFree, uiLastFree;
    const void* pTerminator;
    char allocator[8];
    void* pTable;
    SegmentMap() : uiSize(0),uiFree(0),uiLastFree(0),pTerminator(DAT_1436dba00),pTable(0) {}
};
class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData() : BaseBoneName(DAT_145c08f00) {}
    void SetAllSegmentBoneNames(const BSFixedString&);
    SegmentMap SegmentDeltas;
    BSFixedString BaseBoneName;
};
struct SegmentStateArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SegmentStateArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned int refCount;
};
class VatsEffectTarget : public BSIntrusiveRefCounted {
public:
    VatsEffectTarget(NiAVObject* apObject);
    SmallObjectArray Objects;
    BSGeometrySegmentFlagData Parts;
    SegmentStateArray SavedSegmentStates;
    void* OcclusionQueries[2];
    unsigned int QueryResults[2];
    bool bPartiallyLit;
};
// src: PC_PDB_2019 0x1401e7d70
VatsEffectTarget::VatsEffectTarget(NiAVObject* apObject) : bPartiallyLit(false) {
    if (apObject) FUN_1401eaf70(&Objects,apObject);
    Parts.SetAllSegmentBoneNames(DAT_145c08ef8);
    for (unsigned int i=0;i<2;++i) {
        OcclusionQueries[i]=0;
        QueryResults[i]=0xffffffff;
    }
}
}   // namespace f4m_1401e7d70

// @f4 0x1401e7e60
namespace f4m_1401e7e60 {
struct Element
{
    virtual void vf0();
    virtual void vf1();
    long refs;
};

struct SmallArray
{
    uint32_t capacity;
    uint32_t pad4;
    void* data;
    uint8_t pad10[0x18];
    uint32_t size;
    uint32_t pad2c;
};

struct VatsEffectTarget
{
    uint8_t pad0[0x8];
    SmallArray objects;
    uint8_t parts[0x8];
    uint8_t table[0x28];
    uint8_t fixedString[0x8];
    uint8_t savedStates[0x18];
    Element* queries[2];
    uint32_t results[2];
    uint8_t partiallyLit;
};

extern unsigned char DAT_1461e0900[];
void FUN_141b41e60(void*);
void FUN_141b10fc0(void*);
void FUN_1401ec110(void*);
void FUN_1401ec390(void*);
void FUN_141b11be0(void*);
void FUN_141d11c50(void*, void*);

void FUN_1401e7e60(VatsEffectTarget* apThis)
{
    Element** query = apThis->queries;
    __int64 index = 2;
    do
    {
        Element* q = *query;
        if (q != nullptr)
        {
            FUN_141d11c50(DAT_1461e0900, q);
            *query = nullptr;
        }
        ++query;
    } while (--index != 0);

    FUN_1401ec110(&apThis->savedStates[0]);
    FUN_141b41e60(&apThis->fixedString[0]);
    FUN_1401ec390(&apThis->table[0]);

    SmallArray* arr = &apThis->objects;
    uint32_t isLocal = arr->capacity >> 31;

    void** first = &arr->data;
    if (isLocal == 0)
        first = (void**)arr->data;
    if (first != nullptr)
    {
        uint32_t count = arr->size;
        void** p = &arr->data;
        if (isLocal == 0)
            p = (void**)arr->data;
        if (count != 0)
        {
            uint64_t n = count;
            do
            {
                Element* e = (Element*)*p;
                if (e != nullptr)
                {
                    long refs = _InterlockedDecrement(&e->refs);
                    if (refs == 0)
                        e->vf1();
                }
                ++p;
            } while (--n != 0);
        }
        FUN_141b11be0(&arr->capacity);
        arr->size = 0;
    }
    FUN_141b10fc0(&arr->size);
}
}   // namespace f4m_1401e7e60

// @f4 0x1401e7f40
namespace f4m_1401e7f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1401ecb60(void*);

void FUN_1401e7f40(Object* apArg1)
{
    FUN_1401ecb60(&apArg1->m8);
}
}   // namespace f4m_1401e7f40

// @f4 0x1401e7f50
namespace f4m_1401e7f50 {
struct SlotPool;
extern char DAT_1461e0900;
void* FUN_141d11c30(void* table);

struct SlotOwner {
    char pad[0x88];
    void* handles[2];
    int indices[2];
    void FUN_1401e7f50();
};

void SlotOwner::FUN_1401e7f50()
{
    for (int i = 0; i < 2; i++) {
        handles[i] = FUN_141d11c30(&DAT_1461e0900);
        indices[i] = -1;
    }
}
}   // namespace f4m_1401e7f50

// @f4 0x1401e7fb0
namespace f4m_1401e7fb0 {
extern uint8_t DAT_1461e0900;

uint32_t FUN_141d11cd0(void* manager, void* object, int a3, int a4);
void FUN_141d11c50(void* manager, void* object);

struct Entry_1401e7fb0
{
    uint8_t unk00[0x88];
    void* objects[2];
    uint32_t results[2];
};

void FUN_1401e7fb0(Entry_1401e7fb0* entry)
{
    void** objectSlot = entry->objects;
    uint32_t* resultSlot = entry->results;
    uint64_t remaining = 2;
    while (remaining != 0)
    {
        void* object = *objectSlot;
        if (object != 0)
        {
            *resultSlot = FUN_141d11cd0(&DAT_1461e0900, object, 0, 0);
        }
        if (*resultSlot < 0xFFFFFFFF)
        {
            FUN_141d11c50(&DAT_1461e0900, *objectSlot);
            *objectSlot = 0;
        }
        ++resultSlot;
        ++objectSlot;
        --remaining;
    }
}
}   // namespace f4m_1401e7fb0
