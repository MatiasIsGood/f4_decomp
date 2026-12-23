// src/f4staging/f4blk_140830000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdlib.h>
#include <math.h>
#include <new>

// @f4 0x140832000
namespace f4m_140832000 {
// `anonymous_namespace'::LooseAudioRegistrar: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_LooseAudioRegistrar {
public:
    virtual ~Anonymous_namespace_LooseAudioRegistrar();
};

extern Anonymous_namespace_LooseAudioRegistrar* g_145a58f88;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_LooseAudioRegistrarSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_LooseAudioRegistrarSingleton::KillSDM()
{
    if (g_145a58f88) {
        g_145a58f88->~Anonymous_namespace_LooseAudioRegistrar();
        g_145a58f88 = nullptr;
    }
}
}   // namespace f4m_140832000

// @f4 0x140832030
namespace f4m_140832030 {
// `anonymous_namespace'::LooseAudioRegistrar: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_LooseAudioRegistrar {
public:
    virtual ~Anonymous_namespace_LooseAudioRegistrar();
};

extern Anonymous_namespace_LooseAudioRegistrar* g_145a58f88;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::LooseAudioRegistrar>>>
struct Anonymous_namespace_LooseAudioRegistrarSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_LooseAudioRegistrarSDMBase::KillSDM()
{
    if (g_145a58f88) {
        g_145a58f88->~Anonymous_namespace_LooseAudioRegistrar();
        g_145a58f88 = nullptr;
    }
}
}   // namespace f4m_140832030

// @f4 0x140832060
namespace f4m_140832060 {
extern const char DAT_142d064e0[];

class BSFixedString {
public:
    BSFixedString(const char* apData) throw();
    ~BSFixedString() throw();
    const char* pData;
};

namespace BSResource {
    enum ErrorCode { E_ERROR_NONE = 0 };
    struct ID {
        ID(const char* apName) throw();
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
    class Location;
    struct NameFoundEvent {
        const char* pNameText;
        const ID& rID;
        Location& rLocation;
    };
    const char* PrepareName(char* apOut, unsigned int auiMaxLen, const char* apName, const char* apPrefix) throw();
    ErrorCode ReplicateAt(const BSFixedString& arName, const ID& arID, bool abReplace, Location* apLocation) throw();
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

template <class T> class BSTEventSource {
public:
    BSSpinLock mLock;
    uint8_t pad[0x50];
};

namespace {
    class LooseAudioRegistrar {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvent, BSTEventSource<BSResource::NameFoundEvent>*);
    };
}

// src: PC_PDB_2019 0x140832060
BSEventNotifyControl LooseAudioRegistrar::ProcessEvent(
    const BSResource::NameFoundEvent& arEvent,
    BSTEventSource<BSResource::NameFoundEvent>*)
{
    struct Area { char buf[0x104]; const char* saved; char dir[0x100]; } area;
    char pext[256];

    _splitpath_s(arEvent.pNameText, 0, 0, area.dir, sizeof(area.dir), 0, 0, pext, sizeof(pext));

    if (_strnicmp(pext, ".wav", 4) == 0 ||
        _strnicmp(pext, ".xwm", 4) == 0 ||
        _strnicmp(pext, ".fuz", 4) == 0 ||
        _strnicmp(pext, DAT_142d064e0, 2) == 0)
    {
        BSFixedString name(arEvent.pNameText);
        if (_strnicmp(area.dir, "data\\sound\\", 11) == 0) {
            area.saved = BSResource::PrepareName(area.buf, 0x104, arEvent.pNameText, "sound\\");
        } else {
            area.saved = BSResource::PrepareName(area.buf, 0x104, arEvent.pNameText, "music\\");
        }
        BSResource::ReplicateAt(name, BSResource::ID(area.saved), true, 0);

    }

    return kContinue;
}
}   // namespace f4m_140832060

// @f4 0x140832260
namespace f4m_140832260 {
extern "C" void* FUN_141ac9a70();
extern "C" void* FUN_141ac9a80();
extern "C" int FUN_141b25f50(int a, float b);

extern "C" uint8_t DAT_14374c9f0;
extern "C" float DAT_14374ca20;
extern "C" float DAT_14374ca38;
extern "C" float DAT_14374ca08;
extern "C" int DAT_14374c9a8;
extern "C" int DAT_14374c9ac;
extern "C" int DAT_14374c9a4;
extern "C" int DAT_14374c9a0;
extern "C" int DAT_14374c9b0;
extern "C" uint8_t DAT_145a58fa0;
extern "C" char DAT_145a58fa8;
extern "C" char DAT_145a58fb0;
extern "C" char DAT_145a58fb8;

extern "C" void FUN_140832260()
{
    FUN_141ac9a70();
    void* obj = FUN_141ac9a80();
    if (DAT_14374c9f0 != 0) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        int v1 = reinterpret_cast<int(*)(void*, float)>(vtbl[9])(obj, DAT_14374ca20);
        DAT_14374c9a8 = v1;
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        int v2 = reinterpret_cast<int(*)(void*, float)>(vtbl2[9])(obj, DAT_14374ca38);
        DAT_14374c9ac = v2;
        DAT_14374c9a4 = FUN_141b25f50(0, 0.0f);
        DAT_14374c9a0 = FUN_141b25f50(1, 0.0f);
        void** vtbl3 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, int)>(vtbl3[11])(obj, &DAT_145a58fa8, DAT_14374c9a8);
        void** vtbl4 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, int)>(vtbl4[11])(obj, &DAT_145a58fb0, DAT_14374c9ac);
    }
    void** vtbl5 = *reinterpret_cast<void***>(obj);
    int v3 = reinterpret_cast<int(*)(void*, float)>(vtbl5[9])(obj, DAT_14374ca08);
    DAT_14374c9b0 = v3;
    void** vtbl6 = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, char*, int)>(vtbl6[11])(obj, &DAT_145a58fb8, v3);
    DAT_145a58fa0 = 1;
}
}   // namespace f4m_140832260

// @f4 0x140832340
namespace f4m_140832340 {
struct RegistrationContext;
struct ResourceRegistry;

struct RegistryDispatch
{
    void (*otherOperations[10])();
    void (*update)(ResourceRegistry* registry, uint32_t id);
};

struct ResourceRegistry
{
    const RegistryDispatch* dispatch;

    void Update(uint32_t id)
    {
        dispatch->update(this, id);
    }
};

extern bool DAT_145a58fa0;
extern bool DAT_14374c9f0;
extern uint32_t DAT_14374c9a8;
extern uint32_t DAT_14374c9ac;
extern uint32_t DAT_14374c9b0;

RegistrationContext* FUN_141ac9a70();
ResourceRegistry* FUN_141ac9a80();

void FUN_140832340()
{
    if (DAT_145a58fa0)
    {
        FUN_141ac9a70();
        ResourceRegistry* registry = FUN_141ac9a80();
        if (DAT_14374c9f0)
        {
            registry->Update(DAT_14374c9a8);
            registry->Update(DAT_14374c9ac);
        }
        registry->Update(DAT_14374c9b0);
        DAT_145a58fa0 = false;
    }
}
}   // namespace f4m_140832340

// @f4 0x1408323b0
namespace f4m_1408323b0 {
extern bool DAT_145a58fa0;
extern bool DAT_14374c9f0;
extern float DAT_14374c9c0;
extern float DAT_14374c9d8;
extern const float DAT_142c4b198;
extern float* DAT_145a58fa8;
extern float* DAT_145a58fb0;
extern float* DAT_145a58fb8;
extern uint32_t DAT_14374c9a0;
extern uint32_t DAT_14374c9a4;

void FUN_141b26390(uint32_t category, float volume);
void FUN_14082f8e0(float volume);

// Applies the faded volumes for the two categories and the master volume.
void FUN_1408323b0(float fade) {
    if (DAT_145a58fa0) {
        if (DAT_14374c9f0) {
            float first = DAT_14374c9c0 + fade;
            if (!(first > DAT_142c4b198)) {
                first = DAT_142c4b198;
            }
            float second = DAT_14374c9d8 + fade;
            if (!(second > DAT_142c4b198)) {
                second = DAT_142c4b198;
            }
            FUN_141b26390(DAT_14374c9a0, powf(*DAT_145a58fa8, first));
            FUN_141b26390(DAT_14374c9a4, powf(*DAT_145a58fb0, second));
        }
        FUN_14082f8e0(*DAT_145a58fb8);
    }
}
}   // namespace f4m_1408323b0

// @f4 0x140832470
namespace f4m_140832470 {
extern uint8_t DAT_14374c9f0;

uint32_t FUN_140832470()
{
    return DAT_14374c9f0;
}
}   // namespace f4m_140832470

// @f4 0x140832480
namespace f4m_140832480 {
extern uint32_t DAT_14374c9a8;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_140832480()
{
    return DAT_14374c9a8;
}
}   // namespace f4m_140832480

// @f4 0x140832490
namespace f4m_140832490 {
extern uint32_t DAT_14374c9ac;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_140832490()
{
    return DAT_14374c9ac;
}
}   // namespace f4m_140832490

// @f4 0x1408324a0
namespace f4m_1408324a0 {
extern uint32_t DAT_14374c9b0;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_1408324a0()
{
    return DAT_14374c9b0;
}
}   // namespace f4m_1408324a0

// @f4 0x1408324b0
namespace f4m_1408324b0 {
struct Settings_1408324b0
{
    float value; // 0x00
};

extern Settings_1408324b0* DAT_145a58fa8;

// Returns the setting.
float FUN_1408324b0()
{
    return DAT_145a58fa8->value;
}
}   // namespace f4m_1408324b0

// @f4 0x1408324d0
namespace f4m_1408324d0 {
struct Settings_1408324d0
{
    float value; // 0x00
};

extern Settings_1408324d0* DAT_145a58fb0;

// Returns the setting.
float FUN_1408324d0()
{
    return DAT_145a58fb0->value;
}
}   // namespace f4m_1408324d0

// @f4 0x1408324f0
namespace f4m_1408324f0 {
struct Settings_1408324f0
{
    float value; // 0x00
};

extern Settings_1408324f0* DAT_145a58fb8;

// Returns the setting.
float FUN_1408324f0()
{
    return DAT_145a58fb8->value;
}
}   // namespace f4m_1408324f0

// @f4 0x140832500
namespace f4m_140832500 {
struct PointerAtStart {
  float *pointer;
};

float FUN_140832500(const PointerAtStart *object) { return *object->pointer; }
}   // namespace f4m_140832500

// @f4 0x140832510
namespace f4m_140832510 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140832510Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x140832510 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown140832510Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x140832510 (parameter type)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return first;
    }
    T* end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return last;
    }
};

// A music track.  src: PC_PDB_2019 BSIMusicTrack
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual bool Unknown38();

    int32_t eTrackStatus;
};

namespace BGSMusicUtil {
    bool QualifyTracks(const BSTArray<BSIMusicTrack*>& arSourceTracksA, BSScrapArray<uint32_t>& arQualifiedIndexesA, bool abExcludeIndex, uint32_t auiExcludedIndex);
}

// src: PC_PDB_2019 0x140832510
bool BGSMusicUtil::QualifyTracks(const BSTArray<BSIMusicTrack*>& arSourceTracksA, BSScrapArray<uint32_t>& arQualifiedIndexesA, bool abExcludeIndex, uint32_t auiExcludedIndex)
{
    uint32_t uiIndex = 0;
    bool bResult = false;
    for (BSIMusicTrack* pTrack : arSourceTracksA) {
        if ((!abExcludeIndex || uiIndex != auiExcludedIndex) && pTrack->Unknown38()) {
            arQualifiedIndexesA.Add(uiIndex);
            bResult = true;
        }
        ++uiIndex;
    }
    return bResult;
}
}   // namespace f4m_140832510

// @f4 0x1408327d0
namespace f4m_1408327d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408327d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408327d0

// @f4 0x140832820
namespace f4m_140832820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140832820(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140832820

// @f4 0x140832d30
namespace f4m_140832d30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140832d30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140832d30

// @f4 0x140832db0
namespace f4m_140832db0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140832db0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140832db0

// @f4 0x140832e30
namespace f4m_140832e30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140832e30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140832e30

// @f4 0x140832ec0
namespace f4m_140832ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140832ec0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140832ec0

// @f4 0x140832f10
namespace f4m_140832f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140832f10(ManagedObject* const& object)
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
}   // namespace f4m_140832f10

// @f4 0x140832f90
namespace f4m_140832f90 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140832f90(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140832f90

// @f4 0x140832fb0
namespace f4m_140832fb0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140832fb0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140832fb0

// @f4 0x140832fe0
namespace f4m_140832fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140832fe0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140832fe0
