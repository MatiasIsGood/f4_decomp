// src/f4staging/f4blk_140c40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c440e0
namespace f4m_140c440e0 {
struct HashMap_140c440e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c42ba0(HashMap_140c440e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c43a20(HashMap_140c440e0* map);

void FUN_140c440e0(HashMap_140c440e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c42ba0(map, map->entries, keyHash, key, value, &result))
        FUN_140c43a20(map);
}
}   // namespace f4m_140c440e0

// @f4 0x140c44170
namespace f4m_140c44170 {
struct HashMap_140c44170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c42d10(HashMap_140c44170* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c43b30(HashMap_140c44170* map);

void FUN_140c44170(HashMap_140c44170* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c42d10(map, map->entries, keyHash, key, value, &result))
        FUN_140c43b30(map);
}
}   // namespace f4m_140c44170

// @f4 0x140c442d0
namespace f4m_140c442d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c442d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c442d0

// @f4 0x140c44320
namespace f4m_140c44320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c44320(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c44320

// @f4 0x140c449c0
namespace f4m_140c449c0 {
// src: RTTI (PipboyStatusData, virtual function slot 1). Registers the status
// data's event sinks, then refreshes the status object's boolean members.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);

struct BSFixedString
{
    void* data;
};

// member names
extern BSFixedString DAT_145a69ce0;
extern BSFixedString DAT_145a69ce8;
extern BSFixedString DAT_145a69cf0;
extern BSFixedString DAT_145a69cf8;
extern BSFixedString DAT_145a69d08;
extern BSFixedString DAT_145a69d10;
extern BSFixedString DAT_145a69d18;
extern BSFixedString DAT_145a69d28;
extern BSFixedString DAT_145a69d30;
extern BSFixedString DAT_145a69d38;
extern BSFixedString DAT_145a69d48;

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void NotifyChanged();

    uint64_t unk08;
    uint64_t unk10;
};

class PipboyBoolValue : public PipboyValue
{
public:
    void Set(bool v)
    {
        if (value != v) {
            value = v;
            NotifyChanged();
        }
    }

    bool value;                  // +0x18
};

struct MemberEntry
{
    void*            key;
    PipboyBoolValue* value;
    MemberEntry*     next;
};

struct MemberMap
{
    uint64_t     unk00;
    uint32_t     unk08;
    uint32_t     capacity;       // +0x0c
    uint32_t     freeCount;
    uint32_t     freeIndex;
    MemberEntry* sentinel;       // +0x18
    uint64_t     unk20;
    MemberEntry* entries;        // +0x28

    MemberEntry* FindEntry(uint32_t hash, void* key)
    {
        MemberEntry* found = 0;
        if (entries) {
            MemberEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    PipboyBoolValue* Find(const BSFixedString& key)
    {
        PipboyBoolValue* result = 0;
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        MemberEntry* e = FindEntry(hash, key.data);
        if (e)
            result = e->value;
        return result;
    }
};

class PipboyObject
{
public:
    uint64_t  unk00;
    uint64_t  unk08;
    uint64_t  unk10;
    MemberMap members;           // +0x18
};

class PipboyArray;

class PlayerCharacter
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool Slot192(int arg);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint32_t flags440;           // +0x440
};


extern PlayerCharacter* DAT_145aa4388;

class PipboyDataBase
{
public:
    virtual ~PipboyDataBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

struct StatusSink98 { virtual void Slot00(); };
struct StatusSinkA0 { virtual void Slot00(); };
struct StatusSinkA8 { virtual void Slot00(); };
struct StatusSinkB0 { virtual void Slot00(); };
struct StatusSinkB8 { virtual void Slot00(); };
struct StatusSinkC0 { virtual void Slot00(); };
struct StatusSinkC8 { virtual void Slot00(); };

struct EventHub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t source;             // +0x18
};

struct Workshop_FUN_1458ceb28;

extern EventHub* DAT_1458d0898;
extern void* DAT_1458d0780;
extern Workshop_FUN_1458ceb28* DAT_1458ceb28;

void FUN_140e96940(StatusSink98* sink);
void FUN_140e968b0(StatusSinkA0* sink);
void FUN_1405d12a0(uint64_t* source, StatusSinkA8* sink);
void FUN_1403fb380(PlayerCharacter* source, StatusSinkB0* sink);
void FUN_1400f4670(StatusSinkB8* sink);
void FUN_140fe70a0(StatusSinkC0* sink);
void FUN_141b20890(void* source, StatusSinkC8* sink);
bool FUN_14124e7f0(Workshop_FUN_1458ceb28* workshop, int mode);
PipboyArray* FUN_140c04160(void* memory, PipboyObject* parent);
void FUN_140c31a60(PipboyObject* object, BSFixedString* name, PipboyArray* value);
void FUN_140c15260(PipboyArray* array, uint32_t value);

// The block of a BSScrapArray.
struct ScrapArrayAllocator
{
    void*     heap;
    uint32_t* data;              // +0x08
    uint32_t  capacity;          // +0x10
};

struct ScrapArray : ScrapArrayAllocator, BSTArrayBase
{
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(ScrapArrayAllocator* allocator);
void FUN_140666560(ScrapArray* array);

class PipboyStatusData : public PipboyDataBase, public StatusSink98, public StatusSinkA0, public StatusSinkA8,
    public StatusSinkB0, public StatusSinkB8, public StatusSinkC0, public StatusSinkC8
{
public:
    bool FUN_140c45ef0();
    void FUN_140c45b70();
    void FUN_140c45d80();
    void FUN_140c45c30();
    void FUN_140c449c0(bool full);

    PipboyObject* object;        // +0xd0
};

void PipboyStatusData::FUN_140c449c0(bool full)
{
    FUN_140e96940(this);
    FUN_140e968b0(this);
    FUN_1405d12a0(&DAT_1458d0898->source, this);
    FUN_1403fb380(DAT_145aa4388, this);
    FUN_1400f4670(this);
    FUN_140fe70a0(this);
    FUN_141b20890(DAT_1458d0780, this);

    object->members.Find(DAT_145a69ce0)->Set(false);
    PlayerCharacter* player = DAT_145aa4388;
    object->members.Find(DAT_145a69cf0)->Set(player->Slot192(0));
    bool flag = (DAT_145aa4388->flags440 >> 3) & 1;
    object->members.Find(DAT_145a69cf8)->Set(flag);
    PipboyBoolValue* v = object->members.Find(DAT_145a69d10);
    v->Set(FUN_140c45ef0());
    object->members.Find(DAT_145a69d18)->Set(false);
    object->members.Find(DAT_145a69ce8)->Set(false);
    bool workshop = DAT_1458ceb28 && FUN_14124e7f0(DAT_1458ceb28, 1);
    object->members.Find(DAT_145a69d28)->Set(workshop);
    object->members.Find(DAT_145a69d30)->Set(false);
    object->members.Find(DAT_145a69d38)->Set(false);

    if (!object->members.Find(DAT_145a69d48)) {
        PipboyObject* parent = object;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
        PipboyArray* array;
        if (memory)
            array = FUN_140c04160(memory, parent);
        else
            array = 0;
        FUN_140c31a60(parent, &DAT_145a69d48, array);

        ScrapArray list;
        list.heap = 0;
        list.data = 0;
        list.capacity = 0;
        FUN_141b10d00(&list);
        FUN_140666560(&list);
        for (uint32_t i = 0; i < list.size; ++i)
            FUN_140c15260(array, list.data[i]);
        if (list.data) {
            FUN_141b114b0(&list);
            list.size = 0;
        }
        FUN_141b10fc0(&list);
    }

    FUN_140c45b70();
    FUN_140c45d80();
    if (full)
        object->members.Find(DAT_145a69d08)->Set(true);
    else
        FUN_140c45c30();
}
}   // namespace f4m_140c449c0
