// src/f4staging/f4blk_140b90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140b99070
namespace f4m_140b99070 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b99070(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b99070

// @f4 0x140b99090
namespace f4m_140b99090 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b99090(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b99090

// @f4 0x140b990e0
namespace f4m_140b990e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b990e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b990e0

// @f4 0x140b99130
namespace f4m_140b99130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b99130(ManagedObject* const& object)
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
}   // namespace f4m_140b99130

// @f4 0x140b99190
namespace f4m_140b99190 {
extern "C" uint32_t FUN_140c04260(const void* obj);
extern "C" void FUN_140b98930(void* self, void* item);

struct ObjectWithValue28_140b99190 {
    uint64_t unk00[20];
    void* unkA0;
};

struct SubObject_140b99190 {
    uint64_t unk00[3];
    void** unk18;
};

extern "C" void FUN_140b99190(ObjectWithValue28_140b99190* self, void* param_rdx)
{
    uint32_t count = FUN_140c04260(self->unkA0);
    uint32_t i = 0;
    if (count != 0) {
        do {
            SubObject_140b99190* obj = static_cast<SubObject_140b99190*>(self->unkA0);
            void* item = obj->unk18[i];
            FUN_140b98930(param_rdx, item);
            ++i;
        } while (i < FUN_140c04260(self->unkA0));
    }
}
}   // namespace f4m_140b99190

// @f4 0x140b99210
namespace f4m_140b99210 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b99210 { uint64_t key; void* value; ScatterEntry_140b99210* next; };

struct ScatterTable_140b99210 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b99210* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b99210* entries;

    __forceinline ScatterEntry_140b99210* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b99210* result = 0;
        if (entries) {
            ScatterEntry_140b99210* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b99210 {
    uint8_t pad0[0x20];
    ScatterTable_140b99210 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b99210(Owner_140b99210* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b99210* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b99210

// @f4 0x140b992a0
namespace f4m_140b992a0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b992a0 { uint64_t key; void* value; ScatterEntry_140b992a0* next; };

struct ScatterTable_140b992a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b992a0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b992a0* entries;

    __forceinline ScatterEntry_140b992a0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b992a0* result = 0;
        if (entries) {
            ScatterEntry_140b992a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b992a0 {
    uint8_t pad0[0x20];
    ScatterTable_140b992a0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b992a0(Owner_140b992a0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b992a0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b992a0

// @f4 0x140b99330
namespace f4m_140b99330 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b99330 { uint64_t key; void* value; ScatterEntry_140b99330* next; };

struct ScatterTable_140b99330 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b99330* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b99330* entries;

    __forceinline ScatterEntry_140b99330* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b99330* result = 0;
        if (entries) {
            ScatterEntry_140b99330* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b99330 {
    uint8_t pad0[0x20];
    ScatterTable_140b99330 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b99330(Owner_140b99330* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b99330* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b99330

// @f4 0x140b993d0
namespace f4m_140b993d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyPerksMenu@@)
class PipboyPerksMenu : public PipboySubMenu {
public:
    virtual ~PipboyPerksMenu() {}
};

// src: RTTI (slot 0 of PipboyPerksMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPerksMenu* object, unsigned int flags)
{
    object->PipboyPerksMenu::~PipboyPerksMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b993d0

// @f4 0x140b994a0
namespace f4m_140b994a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b994a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b994a0

// @f4 0x140b994f0
namespace f4m_140b994f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b994f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b994f0

// @f4 0x140b99540
namespace f4m_140b99540 {
extern char DAT_142d234a8;

struct VtableObject {
    void* vtable;
};

void FUN_140b9ff90(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140b99540(VtableObject* object)
{
    FUN_140b9ff90(object);
    object->vtable = &DAT_142d234a8;
    return object;
}
}   // namespace f4m_140b99540

// @f4 0x140b99570
namespace f4m_140b99570 {
struct PipboyQuestMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct PipboyQuestMenu
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    void* m0;
    volatile uint32_t m8;
    int8_t padc[0x4];
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
{
    char pad0[0x5a0];
    Object5* m5a0;
};

struct Object5
{
    uint8_t pad0[0x18];
    void* m18;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj40
{
    Object3* m0;
    volatile uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern char DAT_142d234c0;
extern void* DAT_1458d0af0;
void* FUN_140b99a10(void*, void*);
unsigned int FUN_140c04260(void*);
void* FUN_1420a8060(void*, void*, const char*, void*, unsigned char);
void* FUN_1420b9c80(void*, void*, void*) throw();
void* FUN_1420c74f0(void*, void*, int, int);

void FUN_140b99570(PipboyQuestMenu* apThis)
{
    StackObj40 tmp;
    void* tmp2;
    StackObj30 tmp3;
    Object2* value = apThis->m8;
    tmp.m0 = 0;
    tmp.m8 = 0;
    FUN_1420a8060(value->m0, value->m10, &DAT_142d234c0, &tmp, (unsigned char)((value->m8 & 0x8f) == 0xau));
    uint32_t value11 = 0;
    if ((0x8f & tmp.m8) == 9)
    {
        tmp2 = tmp.m0->m8;
        FUN_1420c74f0(tmp.m0, tmp.m10, 0, -1);
        Object4* value5 = (Object4*)DAT_1458d0af0;
        Object5* obj = value5->m5a0;
        tmp3.m0 = &tmp2;
        tmp3.m8 = &tmp;
        uint32_t value10 = 0;
        if ((FUN_140c04260(obj)) != 0)
        {
            int cur = 0;
            int result5;
            do
            {
                auto t1 = (void**)value5->m5a0->m18;
                FUN_140b99a10(&tmp3, (t1)[(unsigned int)cur]);
                result5 = FUN_140c04260(value5->m5a0);
                cur = 1 + cur;
            } while (((unsigned int)(cur)) < (unsigned int)result5);
            value10 = (uint32_t)cur;
            value11 = value10;
        }
    }
    uint32_t flags = tmp.m8;
    if (0 != (((uint8_t)(flags >> 6) & 1)))
    {
        FUN_1420b9c80(tmp.m0, &tmp, tmp.m10);
    }
}
}   // namespace f4m_140b99570

// @f4 0x140b99680
namespace f4m_140b99680 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x4f0];
    unsigned char m4f0; // +0x4f0
};

struct Object5
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Locals
{
    uint32_t formID; // +0x0
    uint8_t pad0[0x4];
    uint32_t instance; // +0x8
    uint8_t pad1[0x4];
    void* oredText; // +0x10
    uint32_t textCount; // +0x18
    uint8_t pad2[0x4];
    void* tempValue; // +0x20
    uint32_t tempFlags; // +0x28
    uint8_t pad3[0x4];
    uint64_t tempData; // +0x30
    uint8_t pad4[0x8];
    void* objectiveData; // +0x40
    void* args[7]; // +0x48
};

extern Object4* DAT_1458d0af0;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b9acc0(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void* FUN_1420a8060(void*, void*, const char*, void*, unsigned char);
void FUN_1420b1d20(void*, void*, void*, const char*, void*, int64_t, uint8_t);
void* FUN_1420b9c80(void*, void*, void*);
void* FUN_1420c74f0(void*, void*, int, int);

void FUN_140b99680(void* apThis, Object2* arObjectiveArray, Object* arSelectedQuest, Object5* arQuestMenu)
{
    uint32_t questFlags = arSelectedQuest->m8 & 0x8f;
    if ((uint32_t)(questFlags - 8) <= 3)
    {
        uint32_t questType;
        uint32_t value5;
        uint32_t value6;
        Locals loc;

        loc.tempValue = 0;
        loc.tempFlags = 0;
        questType = 0;
        FUN_1420a8060(arSelectedQuest->m0, arSelectedQuest->m10, "formID", &loc.tempValue, (unsigned char)(questFlags == 0xau));
        value5 = (uint32_t)loc.tempData;
        FUN_1420a8060(arSelectedQuest->m0, arSelectedQuest->m10, "instance", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        value6 = (uint32_t)loc.tempData;
        FUN_1420a8060(arSelectedQuest->m0, arSelectedQuest->m10, "type", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        questType = (uint32_t)loc.tempData;
        loc.objectiveData = arObjectiveArray->m0->m8;
        FUN_1420c74f0(arObjectiveArray->m0, arObjectiveArray->m10, 0, -1);
        loc.args[3] = &loc.oredText;
        loc.args[4] = &loc.objectiveData;
        loc.oredText = 0;
        loc.args[5] = &questType;
        loc.textCount = 0;
        loc.args[6] = arObjectiveArray;
        loc.args[0] = &loc.formID;
        loc.instance = value6;
        loc.args[1] = &loc.instance;
        loc.args[2] = &loc.args[3];
        loc.formID = value5;
        FUN_140b9acc0(&DAT_1458d0af0->m4f0, loc.args);
        FUN_1420b1d20(arQuestMenu->m0, arQuestMenu->m10, 0, "onObjectivesReady", 0, 0, (unsigned char)((arQuestMenu->m8 & 0x8f) == 0xau));
        void* textValue = loc.oredText;
        if (loc.oredText != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, textValue, 0);
            loc.oredText = 0;
        }
        if (((uint8_t)(loc.tempFlags >> 6) & 1) != 0)
        {
            FUN_1420b9c80(loc.tempValue, &loc.tempValue, (void*)loc.tempData);
        }
    }
}
}   // namespace f4m_140b99680

// @f4 0x140b99880
namespace f4m_140b99880 {
// src: PC_PDB_2019 0x140b99880
namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pData, const char* name, Value* pval, bool isdobj) const throw();
        void ObjectRelease(Value* val, void* pData) throw();
    };
    union ValueUnion {
        unsigned int UInt;
        void* pData;
    };
    Value() throw() : pObjectInterface(0), Type(0) {}
    static bool TestFlag(unsigned f, int n) { return ((f >> n) & 1) != 0; }
    ~Value() throw() { if (TestFlag(Type, 6)) pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    unsigned int GetUInt() const { return mValue.UInt; }
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
} }

enum QUEST_TYPE { QT0 };
class QuestMenuUtils {
public:
    static void ToggleQuestActiveStatus(unsigned int uiFormID, unsigned int uiInstance, QUEST_TYPE eType) throw();
};

class PipboyQuestMenu {
public:
    void ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest);
};

void PipboyQuestMenu::ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest)
{
    Scaleform::GFx::Value kValue;
    if ((arSelectedQuest.Type & 0x8f) != 0) {
        unsigned int uiFormID = 0;
        if (arSelectedQuest.GetMember("formID", &kValue)) uiFormID = kValue.GetUInt();
        unsigned int uiInstance = 0;
        if (arSelectedQuest.GetMember("instance", &kValue)) uiInstance = kValue.GetUInt();
        unsigned int uiType = 0;
        if (arSelectedQuest.GetMember("type", &kValue)) uiType = kValue.GetUInt();
        QuestMenuUtils::ToggleQuestActiveStatus(uiFormID, uiInstance, (QUEST_TYPE)uiType);
    }
}
}   // namespace f4m_140b99880

// @f4 0x140b99990
namespace f4m_140b99990 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140b99990: notify the optional object, then report success.
int FUN_140b99990(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b99990

// @f4 0x140b999c0
namespace f4m_140b999c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140b999c0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140b999c0
