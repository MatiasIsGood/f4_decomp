// src/f4staging/f4blk_1412b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412bd010
namespace f4m_1412bd010 {
struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct _SYSTEMTIME {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const _FILETIME* lpFileTime, _FILETIME* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const _FILETIME* lpFileTime, _SYSTEMTIME* lpSystemTime);

class BSString {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int FormatBSString(BSString* apString, const char* apFormat, ...);

class BGSSaveLoadFileEntry {
public:
    void GetSaveCreationFileTime(_FILETIME& arFileTime);
};

class UISaveLoadManager {
public:
    bool FUN_1412bd010(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const;
};

// src: PC_PDB_2019 0x1412bd010 (UISaveLoadManager::ParseDateString)
bool UISaveLoadManager::FUN_1412bd010(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const {
    _FILETIME fileTime;
    apSaveEntry->GetSaveCreationFileTime(fileTime);
    if (fileTime.dwHighDateTime == 0 && fileTime.dwLowDateTime == 0) {
        return false;
    }
    _FILETIME localTime;
    FileTimeToLocalFileTime(&fileTime, &localTime);
    _SYSTEMTIME systemTime;
    FileTimeToSystemTime(&localTime, &systemTime);
    FormatBSString(&arOutString, "%u/%u/%d", systemTime.wMonth, systemTime.wDay, systemTime.wYear % 100);
    return true;
}
}   // namespace f4m_1412bd010

// @f4 0x1412bd0b0
namespace f4m_1412bd0b0 {
struct SoundEvent
{
    const char* resourceName;
    uint8_t initializationState[0x30];
    uint32_t instanceId;
    float volume;
    float pitch;
};

struct AudioManager
{
    uint8_t managerState[0x40];
    uint32_t flags;
    SoundEvent* activeEvent;
};

struct AudioEventVisitor;

extern AudioManager* DAT_145a735c8;
extern uint32_t DAT_145adbe00;
extern float DAT_145adbe04;
extern float DAT_145adbe08;

void FUN_140cdad80(SoundEvent* event);
uint32_t FUN_140cdaa30(SoundEvent* event);

void FUN_1412bd0b0(AudioEventVisitor* visitor, SoundEvent* event)
{
    if (event)
    {
        FUN_140cdad80(event);
        const float pitch = event->pitch;
        const float volume = event->volume;
        DAT_145adbe00 = FUN_140cdaa30(event);
        DAT_145adbe04 = volume;
        DAT_145adbe08 = pitch;
        AudioManager* manager = DAT_145a735c8;
        manager->flags |= 0x40;
        manager->activeEvent = event;
    }
}
}   // namespace f4m_1412bd0b0

// @f4 0x1412bd150
namespace f4m_1412bd150 {
// src: PC_PDB_2019 0x1412bd150
// anonymous-namespace helper that writes a save entry's display name into a movie text field.

struct Movie;

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void* vtable;
        Movie* pMovie;
        bool SetMember(void* object, const char* name, const Value& value, bool convert);
        void ObjectRelease(Value* value, void* object);
    };
    struct ValueUnion { void* pObject; };

    ObjectInterface* pObjectInterface;
    int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

} // namespace GFx
} // namespace Scaleform

struct BGSSaveLoadFileEntry;
extern void FUN_140cdad80(BGSSaveLoadFileEntry* entry);

struct BGSSaveLoadFileEntry {
    char* pFileName;
    char* pPlayerName;
    char* pPlayerTitle;
    char* pLocation;
    char* pPlayTime;
    char* pRaceName;
    int iVersion;
    unsigned int uiSaveGameNumber;
    unsigned int iPlayerLevel;
    float fLevelProgress;
    float fLevelThreshold;
    unsigned int iScreenshotWidth;
    unsigned int iScreenshotHeight;
    unsigned int iScreenshotOffset;

    bool IsAutosave();
    bool IsQuicksave();
    bool IsModded();
    // LoadData called by placeholder below
    const char* GetLocation() const {
        if (!pLocation)
            FUN_140cdad80((BGSSaveLoadFileEntry*)this);
        return pLocation;
    }
};

static __inline const char* EnsureLocation(BGSSaveLoadFileEntry* e) {
    if (!e->pLocation)
        FUN_140cdad80(e);
    return e->pLocation;
}

extern bool FUN_140cdad40(BGSSaveLoadFileEntry* entry);
extern void FUN_1412c1230(Movie& movie, Scaleform::GFx::Value* value, const char* text);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);

extern const char DAT_142c4bb83[];
extern const char* DAT_14372e930;
extern const char* DAT_14372e948;
extern const char* DAT_14372e990;

void FUN_1412bd150(Scaleform::GFx::Value& arPanelObj, BGSSaveLoadFileEntry* apEntry)
{
    char ptemp[0x104];
    strcpy_s(ptemp, sizeof(ptemp), FUN_140cdad40(apEntry) ? "[M] " : DAT_142c4bb83);

    const char* location;
    if (apEntry->IsQuicksave()) {
        location = DAT_14372e948;
    } else if (apEntry->IsAutosave()) {
        location = DAT_14372e930;
    } else {
        const char* loc = EnsureLocation(apEntry);
        if (loc && loc[0]) {
            loc = EnsureLocation(apEntry);
            location = loc;
        } else {
            location = DAT_14372e990;
        }
    }
    strcat_s(ptemp, sizeof(ptemp), location);

    Scaleform::GFx::Value newValue;
    newValue.pObjectInterface = 0;
    newValue.Type = 0;
    FUN_1412c1230(*arPanelObj.pObjectInterface->pMovie, &newValue, ptemp);

    arPanelObj.pObjectInterface->SetMember(arPanelObj.mValue.pObject, "text", newValue,
                                            (arPanelObj.Type & 0x8f) == 0xa);

    bool release = (((unsigned int)newValue.Type >> 6) & 1) != 0;
    if (release)
        newValue.pObjectInterface->ObjectRelease(&newValue, newValue.mValue.pObject);
}
}   // namespace f4m_1412bd150

// @f4 0x1412bd700
namespace f4m_1412bd700 {
struct FUN_1412bd700_Target;

struct FUN_1412bd700_Registry {
    uint8_t base[0x200];
    uint8_t table[1];
};

void FUN_140006a20(void* table, FUN_1412bd700_Target* target, uint32_t id);

extern FUN_1412bd700_Registry* DAT_1438ccfd0;

// Registers the target under the given id when one is supplied; always reports false.
bool FUN_1412bd700(const uint32_t* id, FUN_1412bd700_Target** target)
{
    if (*target) {
        FUN_140006a20(DAT_1438ccfd0->table, *target, *id);
    }
    return false;
}
}   // namespace f4m_1412bd700

// @f4 0x1412bd780
namespace f4m_1412bd780 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412bd780(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bd780

// @f4 0x1412bd810
namespace f4m_1412bd810 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412bd810 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412bd810 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412bd810* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1412bd810* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412bd810(void* context, Entry1412bd810** item)
{
    EntryManager1412bd810* manager = DAT_1438ccfd0;
    Entry1412bd810* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412bd810

// @f4 0x1412bd860
namespace f4m_1412bd860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412bd860(ManagedObject* const& object)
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
}   // namespace f4m_1412bd860

// @f4 0x1412bd8e0
namespace f4m_1412bd8e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412bd8e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412bd8e0

// @f4 0x1412bd900
namespace f4m_1412bd900 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412bd900(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412bd900

// @f4 0x1412bd940
namespace f4m_1412bd940 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StringTable {
public:
    struct Entry {
        uint64_t key;
        BSFixedString value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_1f2d4251e3d5752285bb7ed3bee06bcd_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1412bd940(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_: the work done on each entry (its type has no name in C++).
struct Work1f2d4251 {
    // _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_1412bd5a0(uint64_t key, BSFixedString& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSFixedString& value) { return FUN_1412bd5a0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void StringTable::FUN_1412bd940<Work1f2d4251>(Work1f2d4251& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412bd940

// @f4 0x1412bdac0
namespace f4m_1412bdac0 {
extern "C" {
void FUN_14000eea0(void* a, void* b, uint32_t c);
extern void* DAT_1458cd0a0;
}

// FUN_1412bdac0: forward a non-null pointer to the global dispatcher.
bool FUN_1412bdac0(void* self, void** arg)
{
    void* value = *arg;
    if (value) {
        void* global = DAT_1458cd0a0;
        FUN_14000eea0((char*)global + 0x200, value, *(uint32_t*)self);
    }
    return false;
}
}   // namespace f4m_1412bdac0

// @f4 0x1412bdb10
namespace f4m_1412bdb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412bdb10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412bdb10

// @f4 0x1412bdb60
namespace f4m_1412bdb60 {
// src: PC_PDB_2019 0x1412bdb60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (SaveGame)
class HelpMessageManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class FavoritesManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class HolotapeDataManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// The three managers' singleton instances: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<T,
// BSTSingletonSDMOpStaticBuffer<T> > >::QInstancePtr for each (src: PDB 1.10.155), one instance each, not named in the
// shared map
extern HelpMessageManager* DAT_1459da118;
extern FavoritesManager* DAT_145a5fc90;
extern HolotapeDataManager* DAT_145a67e60;

namespace UISaveLoadStaticData
{
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Marks the interface's data as present, then lets the help message, favorites and holotape managers save theirs.
// The metadata argument is unused by this write and the game's code shows no value for it: written 0.
void UISaveLoadStaticData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        bool bmisc = true;
        apSaveGameBuffer->SaveData(&bmisc, sizeof(bmisc), 0);
        DAT_1459da118->SaveGame(apSaveGameBuffer);
        DAT_145a5fc90->SaveGame(apSaveGameBuffer);
        DAT_145a67e60->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1412bdb60

// @f4 0x1412bdbe0
namespace f4m_1412bdbe0 {
void FUN_140d06e20(char*, uint8_t*, uint32_t, uint32_t);
void FUN_140c4b7f0(uint8_t);
void FUN_141276f40(char*, char*);
void FUN_141270af0(char*, char*);
void FUN_140b82070(char*, char*);
extern char* DAT_1459da118;
extern char* DAT_145a5fc90;
extern char* DAT_145a67e60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412bdbe0(char* arg0)
{
    uint8_t out1;
    if (arg0 != 0) {
        out1 = 0x0;
        FUN_140d06e20(arg0, &out1, 1, 1);
        uint8_t value2 = out1;
        FUN_140c4b7f0(value2);
        char* value4 = DAT_1459da118;
        FUN_141276f40(value4, arg0);
        char* value6 = DAT_145a5fc90;
        FUN_141270af0(value6, arg0);
        char* value8 = DAT_145a67e60;
        FUN_140b82070(value8, arg0);
    }
}
}   // namespace f4m_1412bdbe0

// @f4 0x1412bdc50
namespace f4m_1412bdc50 {
extern void* DAT_1459d9dd0;
extern void* DAT_1459da118;
extern void* DAT_145a5fc90;
extern void* DAT_145a67e60;
void FUN_140b82230(void*);
void FUN_140c20660(void*, void*);
void FUN_141270f30(void*, void*);
void FUN_141277050(void*, void*);

void FUN_1412bdc50(void* apArg1)
{
    FUN_141277050(DAT_1459da118, apArg1);
    FUN_141270f30(DAT_145a5fc90, apArg1);
    FUN_140c20660(DAT_1459d9dd0, apArg1);
    FUN_140b82230(DAT_145a67e60);
}
}   // namespace f4m_1412bdc50

// @f4 0x1412bdca0
namespace f4m_1412bdca0 {
extern void* DAT_1459da118;
extern void* DAT_145a5fc90;
void FUN_1412710d0(void*, void*);
void FUN_141277120(void*, void*);

void FUN_1412bdca0(void* apArg1)
{
    FUN_141277120(DAT_1459da118, apArg1);
    FUN_1412710d0(DAT_145a5fc90, apArg1);
}
}   // namespace f4m_1412bdca0

// @f4 0x1412bdce0
namespace f4m_1412bdce0 {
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
int FUN_1412bdce0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412bdce0

// @f4 0x1412bdd10
namespace f4m_1412bdd10 {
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
int FUN_1412bdd10(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412bdd10

// @f4 0x1412bdd50
namespace f4m_1412bdd50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412bdd50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bdd50

// @f4 0x1412bddd0
namespace f4m_1412bddd0 {
extern unsigned __int64 DAT_1458d0800;

void FUN_14010d0b0(__int64, __int64, int);

// Handle whose first member is the database entry pointer.  // src: PDB 1.10.155
struct ResHandle
{
	const void* pEntry;
};

// Reschedules a texture-streaming entry for the loaded handle.  // src: PDB 1.10.155
bool FUN_1412bddd0(const ResHandle* aHandle, void** aEntries)
{
	void* entry = *aEntries;
	if (entry != nullptr)
		FUN_14010d0b0((__int64)(DAT_1458d0800 + 0x200), (__int64)entry,
			(int)(unsigned __int64)aHandle->pEntry);
	return false;
}
}   // namespace f4m_1412bddd0

// @f4 0x1412bde50
namespace f4m_1412bde50 {
struct QueuedObject;
struct ReleaseQueue;

struct PendingQueues
{
    uint8_t queueState[0x200];
    uint64_t releaseQueueState;

    ReleaseQueue* GetReleaseQueue()
    {
        return reinterpret_cast<ReleaseQueue*>(&releaseQueueState);
    }
};

extern PendingQueues* DAT_1458cf070;

void FUN_14010ced0(ReleaseQueue* queue, QueuedObject* object, uint32_t reason);

struct ReleaseVisitor
{
    uint32_t reason;

    bool FUN_1412bde50(QueuedObject* const& object) const;
};

bool ReleaseVisitor::FUN_1412bde50(QueuedObject* const& object) const
{
    QueuedObject* current = object;
    if (current)
        FUN_14010ced0(DAT_1458cf070->GetReleaseQueue(), current, reason);
    return false;
}
}   // namespace f4m_1412bde50

// @f4 0x1412bded0
namespace f4m_1412bded0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412bded0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bded0

// @f4 0x1412bdf50
namespace f4m_1412bdf50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412bdf50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bdf50

// @f4 0x1412bdfc0
namespace f4m_1412bdfc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412bdfc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412bdfc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412bdfc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412bdfc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412bdfc0(void* context, Entry1412bdfc0** item)
{
    EntryManager1412bdfc0* manager = DAT_1458cd0a0;
    Entry1412bdfc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412bdfc0
