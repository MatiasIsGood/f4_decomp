// src/f4staging/f4blk_140bf0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bf1950
namespace f4m_140bf1950 {
// The object DAT_145a67180 points to; slot 1 is called when the workshop closes.
struct WorkshopListener140bf1950 {
    virtual void Slot0();
    virtual void OnWorkshopClosed();
};

struct WorkshopMenu140bf1950 {
    void FUN_140bf1950();
};

extern bool DAT_145a67188;
extern WorkshopListener140bf1950* DAT_145a67180;
extern void* DAT_1458d0898;
// The base menu's slot 4.
void FUN_14210eed0(WorkshopMenu140bf1950* menu);
void* FUN_14204b0d0();
bool FUN_142042160(void* manager, void* menuName);
bool FUN_140b14ed0();
void FUN_140b14ee0(bool value);

// src: RTTI - WorkshopMenu, virtual function slot 4: after the base menu's handling, notify the listener once
// (unless suppressed by DAT_145a67188 or the menu is still open) and reset the workshop state.
void WorkshopMenu140bf1950::FUN_140bf1950()
{
    FUN_14210eed0(this);
    bool suppressed = DAT_145a67188;
    DAT_145a67188 = false;
    if (suppressed || DAT_145a67180 == NULL)
    {
        return;
    }
    void* manager = DAT_1458d0898;
    if (!FUN_142042160(manager, FUN_14204b0d0()))
    {
        if (FUN_140b14ed0())
        {
            DAT_145a67180->OnWorkshopClosed();
        }
        FUN_140b14ee0(false);
    }
}
}   // namespace f4m_140bf1950

// @f4 0x140bf19d0
namespace f4m_140bf19d0 {
void FUN_141b10930(void* lock) throw();
void FUN_141b10bf0(void* lock) throw();
uint32_t FUN_141b42170(void* arg) throw();
extern void* DAT_145a69168;

// Stand-in for the menu base class; FUN_14210f310 / FUN_14210f680 are its members.
class MenuBase_FUN_14210f310
{
public:
    virtual ~MenuBase_FUN_14210f310();
    bool FUN_14210f310() throw();
    bool FUN_14210f680() throw();

    char pad08[0x58 - 0x8];
    uint32_t menuFlags;             // 0x58
    char pad5C[0x63 - 0x5C];
    bool flag63;                    // 0x63
    char pad64[0x188 - 0x64];
    uint32_t count188;              // 0x188
    char pad18C[0x1a0 - 0x18C];
    uint32_t count1a0;              // 0x1A0
    char pad1A4[4];
    char lock[8];                   // 0x1A8
};

// src: RTTI (class name; virtual slot 7)
class WorkshopMenu : public MenuBase_FUN_14210f310
{
public:
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual bool FUN_140bf19d0(int message, void** arg);
};

bool WorkshopMenu::FUN_140bf19d0(int message, void** arg)
{
    bool result = FUN_14210f310();
    if (message == 3 && FUN_14210f680() && flag63 && (menuFlags & 0x8000) > 0 && FUN_141b42170(arg) && *arg == DAT_145a69168)
    {
        void* guard = lock;
        FUN_141b10930(guard);
        result |= (count188 != 0 || count1a0 != 0);
        if (guard)
            FUN_141b10bf0(guard);
    }
    return result;
}
}   // namespace f4m_140bf19d0

// @f4 0x140bf1a90
namespace f4m_140bf1a90 {
class WorkshopMenu;
class WorkshopEventSource;
class WorkshopEventTarget;

void FUN_141b10930(void* lock) throw(); // BSSpinLock::Lock (the lock's out-of-line acquire)
void FUN_141b10bf0(void* lock) throw(); // BSSpinLock::Unlock (the lock's out-of-line release)

// src: modding community (BSAutoLock: holds the lock for its scope)
struct WorkshopAutoLock {
    void* lock;

    explicit WorkshopAutoLock(void* l) throw() : lock(l) { FUN_141b10930(lock); }
    ~WorkshopAutoLock() throw()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

// src: reasoned layout from this function: the event (its source first)
struct WorkshopMenuEvent {
    void* source;   // 00
};

// src: RTTI (.?AVWorkshopMenu@@); fields from this function
struct WorkshopMenuView {
    uint8_t unk000[0x48];
    void* source;          // 48 (the menu's own source)
    uint8_t unk050[0x128];
    uint8_t unk178[0x18];  // 178
    uint8_t unk190[0x18];  // 190
    uint8_t lock[8];       // 1A8
};

extern void* DAT_145a69168;                                                // the workshop event source
WorkshopEventTarget* FUN_140ae5ca0(void* source) throw();                        // the source's current target
void FUN_140ae7120(WorkshopEventTarget* target, void* first, void* second) throw(); // fills the target from the two lists
void FUN_140b32900(WorkshopMenuView* menu, const WorkshopMenuEvent* event); // the menu's own event handling

// src: RTTI (slot 17 of WorkshopMenu's vtable); the function's name is not known. Handles events from the menu's own
// source; for workshop events, fills the current target from the lists at +0x178 and +0x190 under the lock at +0x1A8.
void FUN_140bf1a90(WorkshopMenuView* menu, const WorkshopMenuEvent* event)
{
    if (event->source == menu->source) {
        FUN_140b32900(menu, event);
        return;
    }
    if (event->source == DAT_145a69168) {
        WorkshopEventTarget* target = FUN_140ae5ca0(&DAT_145a69168);
        if (target) {
            WorkshopAutoLock locker(menu->lock);
            FUN_140ae7120(target, menu->unk178, menu->unk190);
        }
    }
}
}   // namespace f4m_140bf1a90

// @f4 0x140bf1bf0
namespace f4m_140bf1bf0 {
struct Localm38;
struct Object;

struct Localm38
{
	char pad00[0x30];
};

struct Object
{
	char pad00[0x42e];
	unsigned char u42e;
};

extern unsigned __int64 DAT_145aa4388;
extern unsigned int DAT_1438cce04;
extern unsigned char DAT_1458df5e4;
extern unsigned int DAT_1458df96c;
void FUN_1401f8830(void*, unsigned __int64);
unsigned char FUN_14021af60();
void FUN_14020b0a0(void*);
unsigned char FUN_14020b690();
void FUN_14020b6e0(void*);

void FUN_140bf1bf0(Object* apThis)
{
	Localm38 kLocalm38;
	FUN_1401f8830(&kLocalm38, DAT_145aa4388);
	unsigned char r1 = FUN_14021af60();
	if ((unsigned char)r1)
	{
	FUN_14020b0a0(&kLocalm38);
	}
	else
	{
	unsigned char r3 = FUN_14020b690();
	if ((unsigned char)r3)
	{
	FUN_14020b6e0(&kLocalm38);
	}
	}
	apThis->u42e = 0;
	unsigned int v0 = DAT_1438cce04;
	DAT_1458df5e4 = 0;
	DAT_1458df96c = v0;
}
}   // namespace f4m_140bf1bf0
