// src/f4staging/f4blk_140110000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14011d410
namespace f4m_14011d410 {
// src: PC_PDB_2019 (class name)
template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : ""; }

    char buffer[(N + 7) & ~7u];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace FilePathUtilities {
    bool SplitExt(const char* path, BSStaticStringT<260>& baseName, BSStaticStringT<260>& extension);
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSResource {
    class Location;
    class ArchiveFoundStreamCB;

    void RegisterArchive(const char* name, Location* location, ArchiveFoundStreamCB* callback);
    bool Exists(const char* name, Location* location);
}

namespace BSStaticTriShapeDB {
    void RegisterList(const char* list);
}

namespace BGSCombinedCellGeometryDB {
    void RegisterResourceIndexList(const char* list, size_t compileIndex);
}

// src: PC_PDB_2019 (class name)
class BGSGrassManager {
public:
    static void CreateCellGrassDirectory();
};

template <class T>
class BSTArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

class BSFixedString;

// src: PC_PDB_2019 (class name)
class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    static bool IsDLCMasterFile(const char* fileName);

    uint8_t unk000[0x6b0];
    BSTArray<BSFixedString*> kArchives;
};

// src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: RTTI
    class ArchiveRegistrationListener {
    public:
        virtual void ProcessEvent(const void* event, void* source);
    };

    // src: RTTI
    class PSGRegistrationListener {
    public:
        virtual void ProcessEvent(const void* event, void* source);
    };

    static void RegisterBaseArchivesForFile(const char* fileName);
    static void RegisterAdditionalArchivesForFile(const char* apPluginName, unsigned int aCompileIndex);
};

// BSResource::RegisterArchive2RegisteredEvent / UnregisterArchive2RegisteredEvent (bound in the shared symbol map)
void FUN_141b714c0(TESDataHandler::ArchiveRegistrationListener* listener);
void FUN_141b714e0(TESDataHandler::ArchiveRegistrationListener* listener);
// BSStaticTriShapeDB::RegisterPSGRegisteredEvent / UnregisterPSGRegisteredEvent (bound in the shared symbol map)
void FUN_141c82450(TESDataHandler::PSGRegistrationListener* listener);
void FUN_141c82470(TESDataHandler::PSGRegistrationListener* listener);

extern bool DAT_14378e4b0;
extern const char* DAT_1436d5118;
extern const char* DAT_1436d5120;
extern const char* DAT_1436d5128;
extern const char* DAT_1436d5130;
extern const char* DAT_1436d5138;
extern const char* DAT_1436d4b40;
extern const char* DAT_1436d51d8;

// src: PC_PDB_2019 0x14011d410
void TESDataHandler::RegisterAdditionalArchivesForFile(const char* apPluginName, unsigned int aCompileIndex)
{
    if (!aCompileIndex) {
        return;
    }
    BSStaticStringT<260> pluginBaseName;
    BSStaticStringT<260> pluginExt;
    FilePathUtilities::SplitExt(apPluginName, pluginBaseName, pluginExt);
    if (_stricmp(pluginExt.c_str(), ".ESP") && _stricmp(pluginExt.c_str(), ".ESM") &&
        _stricmp(pluginExt.c_str(), ".ESL")) {
        return;
    }
    ArchiveRegistrationListener archiveRegistrationListener;
    PSGRegistrationListener psgRegistrationListener;
    FUN_141b714c0(&archiveRegistrationListener);
    FUN_141c82450(&psgRegistrationListener);
    char ppattern[260] = {};
    if (!DAT_14378e4b0 || !BSGameDataSystemUtility::IsDLCMasterFile(apPluginName) ||
        !BSGameDataSystemUtility::QInstance().kArchives.size) {
        RegisterBaseArchivesForFile(apPluginName);
    }
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), DAT_1436d5118);
    BSStaticTriShapeDB::RegisterList(ppattern);
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), DAT_1436d5120);
    BSStaticTriShapeDB::RegisterList(ppattern);
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), DAT_1436d5128);
    BGSCombinedCellGeometryDB::RegisterResourceIndexList(ppattern, aCompileIndex);
    const char* language = DAT_1436d4b40;
    const char* defaultLanguage = DAT_1436d51d8;
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s%s%s", pluginBaseName.c_str(), DAT_1436d5130, language,
                     DAT_1436d5138);
    bool registerArchive = true;
    if (!BSResource::Exists(ppattern, nullptr)) {
        if (_stricmp(language, defaultLanguage)) {
            FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s%s%s", pluginBaseName.c_str(), DAT_1436d5130,
                             defaultLanguage, DAT_1436d5138);
        } else {
            registerArchive = false;
        }
    }
    if (registerArchive) {
        BSResource::RegisterArchive(ppattern, nullptr, nullptr);
    }
    BGSGrassManager::CreateCellGrassDirectory();
    FUN_141b714e0(&archiveRegistrationListener);
    FUN_141c82470(&psgRegistrationListener);
}
}   // namespace f4m_14011d410

// @f4 0x14011d700
namespace f4m_14011d700 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct RegisteredEvent
{
    uint8_t pad0[0x30];
    const char* name;
};

struct BSFixedString
{
    uint64_t data;
    uint64_t pad;
};

struct NoOpFunctor
{
    uint8_t dummy;
};

void FUN_141b41d40(BSFixedString* self, const char* str);
void FUN_141b41e60(BSFixedString* self);
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
bool FUN_140122c00(void* table, void* entries, uint32_t hash, BSFixedString* key, RegisteredEvent* value, NoOpFunctor* functor);
void FUN_14012b5f0(void* table);

extern long DAT_1458d30a4;
extern uint8_t DAT_1436d5358[];
extern void* DAT_1436d5378;

struct ArchiveRegistrationListener
{
    int FUN_14011d700(RegisteredEvent* aEvent, void* formal);
};

int ArchiveRegistrationListener::FUN_14011d700(RegisteredEvent* aEvent, void* formal)
{
    long releaseValue = 0;
    uint32_t spinCount = (uint32_t)releaseValue;

    while (_InterlockedCompareExchange(&DAT_1458d30a4, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t hash;
    BSFixedString name;
    NoOpFunctor functor;

    FUN_141b41d40(&name, aEvent->name);
    FUN_141b10830(&hash, name.data, 0);

    uint32_t selected = hash;

    if (!FUN_140122c00(DAT_1436d5358, DAT_1436d5378, selected, &name, aEvent, &functor))
    {
        do
        {
            FUN_14012b5f0(DAT_1436d5358);
        } while (!FUN_140122c00(DAT_1436d5358, DAT_1436d5378, selected, &name, aEvent, &functor));
    }

    FUN_141b41e60(&name);
    _mm_mfence();
    _InterlockedExchange(&DAT_1458d30a4, releaseValue);
    return 0;
}
}   // namespace f4m_14011d700

// @f4 0x14011d810
namespace f4m_14011d810 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct FixedString
{
    const char* text;
};

struct NoOpPreviousValueFunctor
{
    char unused;
};

struct Resource;
struct ResourceEntry
{
    void* owner;
    const char* name;
};

extern unsigned char DAT_1436d5358[];
extern unsigned __int64 DAT_1436d5378;
extern volatile long DAT_1458d30a4;

FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41e60(FixedString* string);
void FUN_141b10830(uint32_t* hash, const char* text, uint32_t seed);
bool FUN_140122c00(void* table, unsigned __int64 buckets, uint32_t hash,
    const FixedString* key, const ResourceEntry* entry, NoOpPreviousValueFunctor* previousValue);
void FUN_14012b5f0(void* table);

uint64_t FUN_14011d810(void* visitor, const ResourceEntry* entry, void* source)  // src: PDB 1.10.155 TESDataHandler::PSGRegistrationListener::ProcessEvent
{
    uint32_t retries = 0;
    while (_InterlockedCompareExchange(&DAT_1458d30a4, 1, 0) != 0)
    {
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    FixedString name;
    FUN_141b41d40(&name, entry->name);
    uint32_t hash;
    FUN_141b10830(&hash, name.text, 0);
    const uint32_t nameHash = hash;
    NoOpPreviousValueFunctor previousValue;
    while (!FUN_140122c00(&DAT_1436d5358, DAT_1436d5378, nameHash, &name, entry, &previousValue))
        FUN_14012b5f0(&DAT_1436d5358);

    FUN_141b41e60(&name);
    _mm_mfence();
    _InterlockedExchange(&DAT_1458d30a4, 0);
    return 0;
}
}   // namespace f4m_14011d810

// @f4 0x14011d930
namespace f4m_14011d930 {
extern unsigned __int64 DAT_145a73360;
unsigned __int64 FUN_140152c90(unsigned int);
unsigned char FUN_140cde380(unsigned __int64, unsigned int);
unsigned char FUN_140153090(unsigned int);

unsigned char FUN_14011d930(void*, unsigned int auiArg1)
{
	unsigned __int64 r0 = FUN_140152c90((unsigned int)auiArg1);
	if (!r0)
	{
	unsigned char r1 = FUN_140cde380(DAT_145a73360, (unsigned int)auiArg1);
	if (!(unsigned char)r1)
	{
	unsigned char r2 = FUN_140153090((unsigned int)auiArg1);
	if (!(unsigned char)r2)
	{
	return (unsigned char)r2;
	}
	}
	}
	return 1;
}
}   // namespace f4m_14011d930

// @f4 0x14011da20
namespace f4m_14011da20 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14011da20(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14011da20

// @f4 0x14011da50
namespace f4m_14011da50 {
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
int FUN_14011da50(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14011da50

// @f4 0x14011da90
namespace f4m_14011da90 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14011da90(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14011da90

// @f4 0x14011dac0
namespace f4m_14011dac0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14011dac0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14011dac0

// @f4 0x14011db10
namespace f4m_14011db10 {
void FUN_14058ca40(void*, void*);

int FUN_14011db10(void* apArg1, void* apArg2)
{
    FUN_14058ca40(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_14011db10

// @f4 0x14011db30
namespace f4m_14011db30 {
uint32_t FUN_14058ca40(void* first, void* second, void* third, void* fourth);

// Forward the incoming arguments to the queued worker and report success.
uint32_t FUN_14011db30(void* first, void* second, void* third, void* fourth)
{
    FUN_14058ca40(first, second, third, fourth);
    return 1;
}
}   // namespace f4m_14011db30

// @f4 0x14011db60
namespace f4m_14011db60 {
// FUN_14011db60: 41 bytes.
// With a non-null object argument it runs both calls on the object,
// in order, and reports success either way. The object type is not
// in the shared headers yet, so it is only declared.

struct GuardedObject;

void FUN_140133420(GuardedObject* object);
void FUN_140130530(GuardedObject* object);

int FUN_14011db60(void* context, GuardedObject* object)
{
    if (object != nullptr)
    {
        FUN_140133420(object);
        FUN_140130530(object);
    }
    return 1;
}
}   // namespace f4m_14011db60

// @f4 0x14011db90
namespace f4m_14011db90 {
void FUN_140130530(void*);
void FUN_140133420(void*);

int FUN_14011db90(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_140133420(apArg1);
        FUN_140130530(apArg1);
    }
    return 1;
}
}   // namespace f4m_14011db90

// @f4 0x14011dbd0
namespace f4m_14011dbd0 {
// src: PC_PDB_2019 0x14011dbd0
// Shared/FileIO/TESDataHandler.cpp
// Clears the quest-start bookkeeping table before the loaded data is discarded.

struct QuestStartEntry
{
    unsigned int uiQuestID;      // +0x00
    bool bStartsEnabled;         // +0x04
    QuestStartEntry* pNextEntry; // +0x08
};

struct QuestStartTable
{
    unsigned int uiUnk00;       // +0x00
    unsigned int uiCount;       // +0x04
    unsigned int uiCapacity;    // +0x08
    unsigned int uiUnk0C;       // +0x0C
    unsigned int uiUnk10;       // +0x10
    unsigned int uiUnk14;       // +0x14
    unsigned int uiUnk18;       // +0x18
    unsigned int uiUnk1C;       // +0x1C
    QuestStartEntry* pEntries;  // +0x20
};

extern "C"
{
    void FUN_140129bf0(const unsigned int& auiQuestID, const bool& abStartsEnabled);
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    void FUN_141b0f2e0(char* apBuffer, void* apData, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern QuestStartTable DAT_1436d5390;
}

inline void operator delete(void* apData)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apData, false);
}

void ClearStartsEnabledQuestsMap()
{
    if (DAT_1436d5390.pEntries)
    {
        QuestStartEntry* pEntry = DAT_1436d5390.pEntries;
        unsigned int i = DAT_1436d5390.uiCount;
        while (i != 0)
        {
            --i;
            if (pEntry->pNextEntry)
            {
                FUN_140129bf0(pEntry->uiQuestID, pEntry->bStartsEnabled);
                pEntry->pNextEntry = nullptr;
            }
            ++pEntry;
        }
        operator delete(DAT_1436d5390.pEntries);
        DAT_1436d5390.pEntries = nullptr;
    }
    *reinterpret_cast<unsigned __int64*>(&DAT_1436d5390.uiCount) = 0;
    DAT_1436d5390.uiUnk0C = 0;
}
}   // namespace f4m_14011dbd0

// @f4 0x14011dc80
namespace f4m_14011dc80 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

extern uint32_t DAT_1436d5394;
extern void* DAT_1436d53a0;
extern void* DAT_1436d53b0;

struct QuestIDEntry_1436d53b0 {
    uint32_t key;
    uint8_t pad04[4];
    QuestIDEntry_1436d53b0* next;
};

namespace {

// src: PC_PDB_2019 0x14011dc80
bool IsStartsEnabledQuestID(unsigned int auiID)
{
    uint32_t hash;
    FUN_141b107a0(&hash, auiID, 0);

    QuestIDEntry_1436d53b0* result = 0;
    QuestIDEntry_1436d53b0* entries = (QuestIDEntry_1436d53b0*)DAT_1436d53b0;
    if (entries) {
        QuestIDEntry_1436d53b0* entry = &entries[hash & (DAT_1436d5394 - 1)];
        if (entry && entry->next) {
            QuestIDEntry_1436d53b0* sentinel = (QuestIDEntry_1436d53b0*)DAT_1436d53a0;
            do {
                if (entry->key == auiID) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}

}
}   // namespace f4m_14011dc80

// @f4 0x14011dfb0
namespace f4m_14011dfb0 {
// Orders two named objects by their case-insensitive name.
struct NamedObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual const char* GetName();  // vtable slot 0x3a; src: reasoned name
};

// src: reasoned name
int CompareNamedObjects(NamedObject* left, NamedObject* right)  // FUN_14011dfb0
{
    const char* rightName = right->GetName();
    int cmp = _stricmp(left->GetName(), rightName);
    if (cmp > 0)
        return 1;
    return (cmp >= 0) - 1;
}
}   // namespace f4m_14011dfb0
