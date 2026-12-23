// src/f4staging/f4blk_140b90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140b96070
namespace f4m_140b96070 {
extern "C" void* DAT_1459d9dd0;
extern "C" bool FUN_140c1ffd0(void* self);
extern "C" void FUN_14210f6c0(void* self, bool flag);

struct Cls_140b96070 {
    uint8_t unk00[0x25B];
    uint8_t unk25B;
};

extern "C" void FUN_140b96070(Cls_140b96070* self)
{
    if (self->unk25B == 0) {
        if (FUN_140c1ffd0(DAT_1459d9dd0)) {
            FUN_14210f6c0(self, true);
            return;
        }
    }
    FUN_14210f6c0(self, false);
}
}   // namespace f4m_140b96070

// @f4 0x140b960c0
namespace f4m_140b960c0 {
void FUN_140b958d0(char*);
void FUN_140c20720(char*, uint32_t);
extern char* DAT_1459d9dd0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b960c0(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x25A)) = arg1;
    FUN_140b958d0(arg0);
    char* value2 = DAT_1459d9dd0;
    FUN_140c20720(value2, 3);
}
}   // namespace f4m_140b960c0

// @f4 0x140b960f0
namespace f4m_140b960f0 {
struct PageEventEntry {
    unsigned short key;
    const char* eventName;
    PageEventEntry* next;
};

extern void FUN_141b107a0(unsigned* hash, unsigned key, unsigned seed);

struct OverwriteExisting {};

struct PageEventMap {
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    PageEventEntry* end;
    void* allocator;
    PageEventEntry* entries;

    bool FUN_140b972b0(PageEventEntry*, unsigned, const unsigned short&, const char* const&, const OverwriteExisting&);
    void FUN_140b98190();

    unsigned size() const { return capacity - freeCount; }

    void insert(const unsigned short& key, const char* const& name)
    {
        unsigned hash;
        FUN_141b107a0(&hash, key, 0);
        const unsigned bucketHash = hash;
        OverwriteExisting overwrite;
        while (!FUN_140b972b0(entries, bucketHash, key, name, overwrite))
            FUN_140b98190();
    }

    bool find(unsigned short key, const char*& result) const
    {
        unsigned hash;
        FUN_141b107a0(&hash, key, 0);
        PageEventEntry* match = 0;
        if (entries) {
            PageEventEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        const bool found = match != 0;
        if (found)
            result = match->eventName;
        return found;
    }
};

struct EventString {
    const char* data;
};
struct PageEvent {
    EventString name;
    void* sender;
};
struct PageEventSource {};
struct MenuManager {
    unsigned char menuState[0x120];
    PageEventSource pageEvents;
};
extern PageEventMap DAT_1437815f8;
extern unsigned DAT_145a68260;
extern unsigned DAT_145a68268[];
extern MenuManager* DAT_1458d0898;
extern EventString* FUN_141b41d40(EventString*, const char*);
extern void FUN_141b41d70(EventString*, const EventString*);
extern void FUN_141b41e60(EventString*);
extern void FUN_140b14510(PageEventSource*, const PageEvent*);

void FUN_140b960f0(unsigned tab)
{
    if (!DAT_1437815f8.size()) {
        DAT_1437815f8.insert(0x000, "OnEnterPipBoyStatusPage");
        DAT_1437815f8.insert(0x100, "OnEnterPipBoyInvWeaponsPage");
        DAT_1437815f8.insert(0x101, "OnEnterPipBoyInvApparelPage");
        DAT_1437815f8.insert(0x102, "OnEnterPipBoyInvAidPage");
        DAT_1437815f8.insert(0x200, "OnEnterPipBoyDataQuestPage");
        DAT_1437815f8.insert(0x300, "OnEnterPipBoyMapPage");
        DAT_1437815f8.insert(0x400, "OnEnterPipBoyRadioPage");
        DAT_1437815f8.insert(0x0ff, "OnExitPipBoyStatTab");
        DAT_1437815f8.insert(0x1ff, "OnExitPipBoyInvTab");
        DAT_1437815f8.insert(0x2ff, "OnExitPipBoyDataTab");
        DAT_1437815f8.insert(0x3ff, "OnExitPipBoyMapTab");
        DAT_1437815f8.insert(0x4ff, "OnExitPipBoyRadioTab");
    }
    const char* eventName = 0;
    {
        EventString name;
        PageEvent event;
        EventString* acquired;
        if (tab < 5) {
            if (!DAT_1437815f8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(tab) << 8) | 0xff),
                    eventName))
                return;
            acquired = FUN_141b41d40(&name, eventName);
        } else {
            const unsigned active = DAT_145a68260;
            if (!DAT_1437815f8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(active) << 8) |
                                                static_cast<unsigned char>(DAT_145a68268[active])),
                    eventName))
                return;
            acquired = FUN_141b41d40(&name, eventName);
        }
        FUN_141b41d70(&event.name, acquired);
        event.sender = 0;
        FUN_140b14510(&DAT_1458d0898->pageEvents, &event);
        FUN_141b41e60(&event.name);
        FUN_141b41e60(&name);
    }
}
}   // namespace f4m_140b960f0

// @f4 0x140b96960
namespace f4m_140b96960 {
extern "C" void* DAT_1458d0af0;
extern "C" uint32_t DAT_145a68260;
extern "C" uint64_t DAT_145a68268;
extern "C" uint64_t DAT_145a68270;
extern "C" uint32_t DAT_145a68278;
extern "C" void FUN_140c063e0(void* self);
extern "C" void FUN_140c06420(void* self, uint8_t flag);
extern "C" void FUN_140b8eb00();

extern "C" void FUN_140b96960(uint8_t flag)
{
    FUN_140c063e0(DAT_1458d0af0);
    FUN_140c06420(DAT_1458d0af0, flag);
    DAT_145a68260 = 0;
    DAT_145a68268 = 0;
    DAT_145a68270 = 0;
    DAT_145a68278 = 0;
    FUN_140b8eb00();
}
}   // namespace f4m_140b96960

// @f4 0x140b96af0
namespace f4m_140b96af0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ab60(void*, void*);
void* FUN_14047fcc0(void*);
void* FUN_140e96e20(void*, void*, int, int);

int FUN_140b96af0(Object* apArg1, void* apArg2)
{
    void* tmp;
    tmp = 0;
    FUN_14000ab60(apArg2, &tmp);
    void* value8 = tmp;
    if (tmp != 0)
    {
        Object3* value2 = (Object3*)tmp;
        void* result2 = FUN_14047fcc0(tmp);
        if (result2 != 0)
        {
            FUN_140e96e20(apArg2, result2, apArg1->m0->m0, 0);
        }
        Object4* sub = (Object4*)&value2->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value8 = value2;
    }
    return 1;
}
}   // namespace f4m_140b96af0

// @f4 0x140b96b90
namespace f4m_140b96b90 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b96b90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96b90

// @f4 0x140b96c10
namespace f4m_140b96c10 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b96c10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96c10

// @f4 0x140b96c90
namespace f4m_140b96c90 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b96c90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96c90

// @f4 0x140b96d10
namespace f4m_140b96d10 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b96d10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96d10

// @f4 0x140b96d90
namespace f4m_140b96d90 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b96d90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96d90

// @f4 0x140b96e20
namespace f4m_140b96e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b96e20(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b96e20

// @f4 0x140b96e70
namespace f4m_140b96e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b96e70(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b96e70

// @f4 0x140b96ef0
namespace f4m_140b96ef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b96ef0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b96ef0

// @f4 0x140b96f10
namespace f4m_140b96f10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b96f10(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b96f10

// @f4 0x140b96f40
namespace f4m_140b96f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b96f40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b96f40

// @f4 0x140b96f90
namespace f4m_140b96f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b96f90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b96f90

// @f4 0x140b96ff0
namespace f4m_140b96ff0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b96ff0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b96ff0
