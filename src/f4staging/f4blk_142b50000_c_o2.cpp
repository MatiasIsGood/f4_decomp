// src/f4staging/f4blk_142b50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b5c520
namespace f4m_142b5c520 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436daf28;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c520()
{
    DAT_1436daf28.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436daf28);
    FUN_141c91ef0(&DAT_1436daf28);
}
}   // namespace f4m_142b5c520

// @f4 0x142b5c560
namespace f4m_142b5c560 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db2c0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c560()
{
    DAT_1436db2c0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db2c0);
    FUN_141c91ef0(&DAT_1436db2c0);
}
}   // namespace f4m_142b5c560

// @f4 0x142b5c5a0
namespace f4m_142b5c5a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db458;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c5a0()
{
    DAT_1436db458.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db458);
    FUN_141c91ef0(&DAT_1436db458);
}
}   // namespace f4m_142b5c5a0

// @f4 0x142b5c5e0
namespace f4m_142b5c5e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db5f0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c5e0()
{
    DAT_1436db5f0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db5f0);
    FUN_141c91ef0(&DAT_1436db5f0);
}
}   // namespace f4m_142b5c5e0

// @f4 0x142b5c620
namespace f4m_142b5c620 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db710;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c620()
{
    DAT_1436db710.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db710);
    FUN_141c91ef0(&DAT_1436db710);
}
}   // namespace f4m_142b5c620

// @f4 0x142b5c660
namespace f4m_142b5c660 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db518;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c660()
{
    DAT_1436db518.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db518);
    FUN_141c91ef0(&DAT_1436db518);
}
}   // namespace f4m_142b5c660

// @f4 0x142b5c6a0
namespace f4m_142b5c6a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db3c8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c6a0()
{
    DAT_1436db3c8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db3c8);
    FUN_141c91ef0(&DAT_1436db3c8);
}
}   // namespace f4m_142b5c6a0

// @f4 0x142b5c6e0
namespace f4m_142b5c6e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db230;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c6e0()
{
    DAT_1436db230.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db230);
    FUN_141c91ef0(&DAT_1436db230);
}
}   // namespace f4m_142b5c6e0

// @f4 0x142b5c720
namespace f4m_142b5c720 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db320;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c720()
{
    DAT_1436db320.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db320);
    FUN_141c91ef0(&DAT_1436db320);
}
}   // namespace f4m_142b5c720

// @f4 0x142b5c760
namespace f4m_142b5c760 {
struct GameSetting
{
    const void* dispatch;
};

struct GameSettingCollection
{
    virtual ~GameSettingCollection();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern const void* DAT_142c4a918;
extern GameSetting DAT_1436db788;
extern GameSettingCollection* DAT_1458e1030;

void FUN_1400240b0();
void FUN_141c91ef0(GameSetting* setting);

void FUN_142b5c760()
{
    DAT_1436db788.dispatch = &DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db788);
    return FUN_141c91ef0(&DAT_1436db788);
}
}   // namespace f4m_142b5c760

// @f4 0x142b5c7a0
namespace f4m_142b5c7a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db0b0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c7a0()
{
    DAT_1436db0b0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db0b0);
    FUN_141c91ef0(&DAT_1436db0b0);
}
}   // namespace f4m_142b5c7a0

// @f4 0x142b5c7e0
namespace f4m_142b5c7e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db620;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c7e0()
{
    DAT_1436db620.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db620);
    FUN_141c91ef0(&DAT_1436db620);
}
}   // namespace f4m_142b5c7e0

// @f4 0x142b5c820
namespace f4m_142b5c820 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db188;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c820()
{
    DAT_1436db188.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db188);
    FUN_141c91ef0(&DAT_1436db188);
}
}   // namespace f4m_142b5c820

// @f4 0x142b5c860
namespace f4m_142b5c860 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db0f8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c860()
{
    DAT_1436db0f8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db0f8);
    FUN_141c91ef0(&DAT_1436db0f8);
}
}   // namespace f4m_142b5c860

// @f4 0x142b5c8a0
namespace f4m_142b5c8a0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db6e0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c8a0()
{
    DAT_1436db6e0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db6e0);
    FUN_141c91ef0(&DAT_1436db6e0);
}
}   // namespace f4m_142b5c8a0

// @f4 0x142b5c8e0
namespace f4m_142b5c8e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db308;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c8e0()
{
    DAT_1436db308.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db308);
    FUN_141c91ef0(&DAT_1436db308);
}
}   // namespace f4m_142b5c8e0

// @f4 0x142b5c920
namespace f4m_142b5c920 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db200;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c920()
{
    DAT_1436db200.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db200);
    FUN_141c91ef0(&DAT_1436db200);
}
}   // namespace f4m_142b5c920

// @f4 0x142b5c960
namespace f4m_142b5c960 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db470;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c960()
{
    DAT_1436db470.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db470);
    FUN_141c91ef0(&DAT_1436db470);
}
}   // namespace f4m_142b5c960

// @f4 0x142b5c9a0
namespace f4m_142b5c9a0 {
struct GameSetting
{
    const void* const* dispatch;
    uint64_t value;
    const char* name;
};

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Insert(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern const void* const DAT_142c4a918[];
extern GameSetting DAT_1436db4e8;
extern GameSettingCollection* DAT_1458e1030;

void FUN_1400240b0();
void FUN_141c91ef0(GameSetting* setting);

void FUN_142b5c9a0()
{
    DAT_1436db4e8.dispatch = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db4e8);
    FUN_141c91ef0(&DAT_1436db4e8);
}
}   // namespace f4m_142b5c9a0

// @f4 0x142b5c9e0
namespace f4m_142b5c9e0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db428;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5c9e0()
{
    DAT_1436db428.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db428);
    FUN_141c91ef0(&DAT_1436db428);
}
}   // namespace f4m_142b5c9e0

// @f4 0x142b5ca20
namespace f4m_142b5ca20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db068;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5ca20()
{
    DAT_1436db068.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db068);
    FUN_141c91ef0(&DAT_1436db068);
}
}   // namespace f4m_142b5ca20

// @f4 0x142b5ca60
namespace f4m_142b5ca60 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db350;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5ca60()
{
    DAT_1436db350.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db350);
    FUN_141c91ef0(&DAT_1436db350);
}
}   // namespace f4m_142b5ca60

// @f4 0x142b5caa0
namespace f4m_142b5caa0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db050;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5caa0()
{
    DAT_1436db050.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db050);
    FUN_141c91ef0(&DAT_1436db050);
}
}   // namespace f4m_142b5caa0

// @f4 0x142b5cae0
namespace f4m_142b5cae0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db758;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cae0()
{
    DAT_1436db758.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db758);
    FUN_141c91ef0(&DAT_1436db758);
}
}   // namespace f4m_142b5cae0

// @f4 0x142b5cb20
namespace f4m_142b5cb20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db560;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cb20()
{
    DAT_1436db560.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db560);
    FUN_141c91ef0(&DAT_1436db560);
}
}   // namespace f4m_142b5cb20

// @f4 0x142b5cb60
namespace f4m_142b5cb60 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db7b8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cb60()
{
    DAT_1436db7b8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db7b8);
    FUN_141c91ef0(&DAT_1436db7b8);
}
}   // namespace f4m_142b5cb60

// @f4 0x142b5cba0
namespace f4m_142b5cba0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db638;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cba0()
{
    DAT_1436db638.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db638);
    FUN_141c91ef0(&DAT_1436db638);
}
}   // namespace f4m_142b5cba0

// @f4 0x142b5cbe0
namespace f4m_142b5cbe0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db128;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cbe0()
{
    DAT_1436db128.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db128);
    FUN_141c91ef0(&DAT_1436db128);
}
}   // namespace f4m_142b5cbe0

// @f4 0x142b5cc20
namespace f4m_142b5cc20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db5a8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cc20()
{
    DAT_1436db5a8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db5a8);
    FUN_141c91ef0(&DAT_1436db5a8);
}
}   // namespace f4m_142b5cc20

// @f4 0x142b5cc60
namespace f4m_142b5cc60 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db1a0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cc60()
{
    DAT_1436db1a0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db1a0);
    FUN_141c91ef0(&DAT_1436db1a0);
}
}   // namespace f4m_142b5cc60

// @f4 0x142b5cca0
namespace f4m_142b5cca0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db548;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cca0()
{
    DAT_1436db548.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db548);
    FUN_141c91ef0(&DAT_1436db548);
}
}   // namespace f4m_142b5cca0

// @f4 0x142b5cce0
namespace f4m_142b5cce0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db590;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cce0()
{
    DAT_1436db590.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db590);
    FUN_141c91ef0(&DAT_1436db590);
}
}   // namespace f4m_142b5cce0

// @f4 0x142b5cd20
namespace f4m_142b5cd20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db7e8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cd20()
{
    DAT_1436db7e8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db7e8);
    FUN_141c91ef0(&DAT_1436db7e8);
}
}   // namespace f4m_142b5cd20

// @f4 0x142b5cd60
namespace f4m_142b5cd60 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatHoursSlept" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db080;

void SettingDestructor_sMiscStatHoursSlept()
{
    DAT_1436db080 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db080);

    FUN_141c91ef0(&DAT_1436db080);
}
}   // namespace f4m_142b5cd60

// @f4 0x142b5cda0
namespace f4m_142b5cda0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatHoursWaiting" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db098;

void SettingDestructor_sMiscStatHoursWaiting()
{
    DAT_1436db098 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db098);

    FUN_141c91ef0(&DAT_1436db098);
}
}   // namespace f4m_142b5cda0

// @f4 0x142b5cde0
namespace f4m_142b5cde0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatInstQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db3e0;

void SettingDestructor_sMiscStatInstQuestsCompleted()
{
    DAT_1436db3e0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db3e0);

    FUN_141c91ef0(&DAT_1436db3e0);
}
}   // namespace f4m_142b5cde0

// @f4 0x142b5ce20
namespace f4m_142b5ce20 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatIntimidations" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db2f0;

void SettingDestructor_sMiscStatIntimidations()
{
    DAT_1436db2f0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db2f0);

    FUN_141c91ef0(&DAT_1436db2f0);
}
}   // namespace f4m_142b5ce20

// @f4 0x142b5ce60
namespace f4m_142b5ce60 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatInvestmentsMade" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db2a8;

void SettingDestructor_sMiscStatInvestmentsMade()
{
    DAT_1436db2a8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db2a8);

    FUN_141c91ef0(&DAT_1436db2a8);
}
}   // namespace f4m_142b5ce60

// @f4 0x142b5cea0
namespace f4m_142b5cea0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatItemsScrapped" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db668;

void SettingDestructor_sMiscStatItemsScrapped()
{
    DAT_1436db668 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db668);

    FUN_141c91ef0(&DAT_1436db668);
}
}   // namespace f4m_142b5cea0

// @f4 0x142b5cee0
namespace f4m_142b5cee0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatItemsStolen" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db6f8;

void SettingDestructor_sMiscStatItemsStolen()
{
    DAT_1436db6f8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db6f8);

    FUN_141c91ef0(&DAT_1436db6f8);
}
}   // namespace f4m_142b5cee0

// @f4 0x142b5cf20
namespace f4m_142b5cf20 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436db0e0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5cf20()
{
    DAT_1436db0e0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db0e0);
    FUN_141c91ef0(&DAT_1436db0e0);
}
}   // namespace f4m_142b5cf20

// @f4 0x142b5cf60
namespace f4m_142b5cf60 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatLegendaryEnemiesKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db4d0;

void SettingDestructor_sMiscStatLegendaryEnemiesKilled()
{
    DAT_1436db4d0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db4d0);

    FUN_141c91ef0(&DAT_1436db4d0);
}
}   // namespace f4m_142b5cf60

// @f4 0x142b5cfa0
namespace f4m_142b5cfa0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatLocationsDiscovered" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db038;

void SettingDestructor_sMiscStatLocationsDiscovered()
{
    DAT_1436db038 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db038);

    FUN_141c91ef0(&DAT_1436db038);
}
}   // namespace f4m_142b5cfa0

// @f4 0x142b5cfe0
namespace f4m_142b5cfe0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sMiscStatLocksPicked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db6b0;

void SettingDestructor_sMiscStatLocksPicked()
{
    DAT_1436db6b0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db6b0);

    FUN_141c91ef0(&DAT_1436db6b0);
}
}   // namespace f4m_142b5cfe0
