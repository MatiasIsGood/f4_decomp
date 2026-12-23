// src/f4staging/f4blk_1412b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>

// @f4 0x1412be010
namespace f4m_1412be010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412be010(ManagedObject* const& object)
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
}   // namespace f4m_1412be010

// @f4 0x1412be070
namespace f4m_1412be070 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1412be070(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412be070

// @f4 0x1412be090
namespace f4m_1412be090 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_1412be090(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412be090

// @f4 0x1412be0c0
namespace f4m_1412be0c0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1412be0c0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412be0c0

// @f4 0x1412be0e0
namespace f4m_1412be0e0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_1412be0e0(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_1412be0e0

// @f4 0x1412be130
namespace f4m_1412be130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412be130(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412be130

// @f4 0x1412be180
namespace f4m_1412be180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412be180(ManagedObject* const& object)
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
}   // namespace f4m_1412be180

// @f4 0x1412be200
namespace f4m_1412be200 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1412be200(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1412be200

// @f4 0x1412be220
namespace f4m_1412be220 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412be220(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412be220

// @f4 0x1412be2b0
namespace f4m_1412be2b0 {
// src: modding community (BSSoundHandle)
struct SoundHandle_1412be2b0
{
    uint32_t id;    // 0x00
    bool     unk04;
    uint8_t  state; // 0x05
};

struct AudioManager_1412be2b0
{
    void FUN_141aca5d0(SoundHandle_1412be2b0* handle, void* sound, float unk, uint32_t flags, void* unk2);
};

AudioManager_1412be2b0* FUN_141ac9a70();
void                    FUN_141ac8040(SoundHandle_1412be2b0* handle);

struct SoundOwner_1412be2b0
{
    uint8_t unk00[0x20];
    uint8_t sound[1]; // 0x20
};

struct Object_1412be2b0
{
    SoundOwner_1412be2b0* FUN_14082f700();
    void                  FUN_1412be2b0();
};

// Plays the object's sound, when it has one.
void Object_1412be2b0::FUN_1412be2b0()
{
    SoundOwner_1412be2b0* owner = FUN_14082f700();
    if (owner)
    {
        SoundHandle_1412be2b0 handle;
        handle.id = 0xFFFFFFFF;
        handle.unk04 = false;
        handle.state = 0;
        FUN_141ac9a70()->FUN_141aca5d0(&handle, owner->sound, 0.0f, 0x12, NULL);
        FUN_141ac8040(&handle);
    }
}
}   // namespace f4m_1412be2b0

// @f4 0x1412be320
namespace f4m_1412be320 {
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
};

class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BGSSoundDescriptor
{
};

class BGSMusicType
{
public:
    virtual ~BGSMusicType();
};

class BGSMusicTypeForm : public TESForm, public BGSMusicType
{
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
};

class FollowTargetBase
{
public:
    virtual ~FollowTargetBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class FollowTarget : public FollowTargetBase, public NiAVObject
{
};

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    bool FUN_141ac8360(NiAVObject* node);
    bool FUN_141ac8040();
};

class BSAudioManager
{
public:
    bool FUN_141aca5d0(BSSoundHandle* handle, BGSSoundDescriptor* descriptor, float delay, uint32_t flags, void* extra);
};

struct MusicRequest
{
    BGSMusicType* type;
    uint32_t priority;
    const char* name;
};

BGSSoundDescriptorForm* FUN_14082f700(const char* name);
BSAudioManager* FUN_141ac9a70();
FollowTarget* FUN_14082ff20();
TESForm* FUN_140152eb0(const char* name);
void FUN_142486d40(MusicRequest* request);

// Plays the sound descriptor with this editor ID at the listener, or queues the music type with that ID.
void FUN_1412be320(const char* name)
{
    BGSSoundDescriptorForm* sound = FUN_14082f700(name);
    if (sound)
    {
        BSSoundHandle handle;
        FUN_141ac9a70()->FUN_141aca5d0(&handle, sound, 0.0f, 0x12, 0);
        handle.FUN_141ac8360(FUN_14082ff20());
        handle.FUN_141ac8040();
    }
    else
    {
        TESForm* form = FUN_140152eb0(name);
        if (form && form->formType == 0x71)
        {
            MusicRequest request = { static_cast<BGSMusicTypeForm*>(form), 0, "" };
            FUN_142486d40(&request);
        }
    }
}
}   // namespace f4m_1412be320

// @f4 0x1412be3f0
namespace f4m_1412be3f0 {
// src: Bethesda's BSSoundHandle
struct BSSoundHandle_1412be3f0
{
    BSSoundHandle_1412be3f0() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    void FUN_141ac8360(void* followObject); // SetObjectToFollow
    bool FUN_141ac8040();                   // Play

    uint32_t soundID;       // 0x00
    bool     assumeSuccess; // 0x04
    uint8_t  state;         // 0x05
};

// src: Bethesda's BSAudioManager
struct BSAudioManager_1412be3f0
{
    static BSAudioManager_1412be3f0* FUN_141ac9a70(); // GetSingleton
    bool FUN_141aca5d0(BSSoundHandle_1412be3f0* handle, void* descriptor, float delay, uint32_t flags, void* extra);
};

struct FUN_1412be3f0_Node
{
    uint8_t unk00[0x20];
    uint8_t object[8]; // 0x20, the scene object
};

FUN_1412be3f0_Node* FUN_14082ff20(); // the player's node

struct FUN_1412be3f0_Sound
{
    uint8_t unk00[0x20];
    uint8_t descriptor[8]; // 0x20
};

// Reasoned: plays a sound descriptor, optionally following the player.
void FUN_1412be3f0(FUN_1412be3f0_Sound* sound, bool followPlayer)
{
    if (sound)
    {
        BSSoundHandle_1412be3f0 handle;
        BSAudioManager_1412be3f0::FUN_141ac9a70()->FUN_141aca5d0(&handle, sound->descriptor, 0.0f, 0x12, NULL);
        if (followPlayer)
        {
            FUN_1412be3f0_Node* node = FUN_14082ff20();
            handle.FUN_141ac8360(node ? node->object : NULL);
        }
        handle.FUN_141ac8040();
    }
}
}   // namespace f4m_1412be3f0

// @f4 0x1412be490
namespace f4m_1412be490 {
extern bool DAT_145aa425d;

// A handle to a playing sound.  src: modding community (BSSoundHandle)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

// A file path built into a fixed buffer.
struct SoundPath {
    char buffer[0x104];
    const char* text;
};

// A resource id built from a path.
struct ResourceID {
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

// The part of the listener that sounds can follow.
struct SoundAnchor {
    uint64_t unknown00;
};

// The object returned as the current listener.
struct Listener {
    uint8_t unknown00[0x30];
};

struct AnchoredListener : Listener, SoundAnchor {
};

const char* FUN_141b7cd40(char* buffer, uint32_t size, const char* name, const char* folder);
void FUN_141b6f0e0(ResourceID* id, const char* path);
void* FUN_141ac9a70();
void FUN_141aca3d0(void* manager, BSSoundHandle* handle, const ResourceID* id, uint32_t flags, uint8_t priority, const char* name);
bool FUN_141ac81f0(BSSoundHandle* handle);
void FUN_141ac85b0(BSSoundHandle* handle, uint16_t value);
AnchoredListener* FUN_14082fcd0();
void FUN_141ac8310(BSSoundHandle* handle, SoundAnchor* anchor, uint32_t delay);
void FUN_141ac8040(BSSoundHandle* handle);

// Plays a sound file from the sound folder, following the listener when that option is on.
void FUN_1412be490(const char* name, uint32_t value)
{
    BSSoundHandle handle;
    SoundPath path;
    path.text = FUN_141b7cd40(path.buffer, sizeof(path.buffer), name, "sound\\");
    ResourceID id;
    FUN_141b6f0e0(&id, path.text);
    FUN_141aca3d0(FUN_141ac9a70(), &handle, &id, 0x12, 0x80, name);
    if (FUN_141ac81f0(&handle)) {
        FUN_141ac85b0(&handle, static_cast<uint16_t>(value));
        if (DAT_145aa425d) {
            FUN_141ac8310(&handle, FUN_14082fcd0(), 1000);
        }
        FUN_141ac8040(&handle);
    }
}
}   // namespace f4m_1412be490

// @f4 0x1412be590
namespace f4m_1412be590 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412be590(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412be590

// @f4 0x1412be5e0
namespace f4m_1412be5e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412be5e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412be5e0

// @f4 0x1412be980
namespace f4m_1412be980 {
extern void* DAT_145a5f668;
extern void* DAT_1459da210;

bool FUN_141b2bf40(void* object);
bool FUN_141b289a0(void* manager, void* arg, uint32_t mode, uint32_t flags, void* extra);
int FUN_141b42a90(void* object);

bool FUN_1412be980(void* arg, void* object, uint32_t flags)
{
    bool result = FUN_141b2bf40(DAT_145a5f668);
    if (result)
    {
        FUN_141b289a0(DAT_1459da210, arg, 2, flags, object);
    }
    else
    {
        if (!FUN_141b289a0(DAT_1459da210, arg, 0, flags, object))
            FUN_141b289a0(DAT_1459da210, arg, 1, flags, object);
    }
    return FUN_141b42a90(object) != 0;
}
}   // namespace f4m_1412be980

// @f4 0x1412bea10
namespace f4m_1412bea10 {
struct FixedString {
    const char* text;
};

struct IconEntry {
    FixedString name;
    char glyph;
    IconEntry* next;
};

struct ControllerIconMap {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const IconEntry* chainEnd;
    size_t allocatorState;
    IconEntry* entries;
};

struct IconKeyPolicy {};
struct InputDeviceManager;
struct ControlMap;
struct LabelOutput;
struct MemoryManager;

extern ControllerIconMap DAT_14380ac50;
extern InputDeviceManager* DAT_145a5f668;
extern ControlMap* DAT_1459da210;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

FixedString* FUN_141b42740(FixedString* name, const char* text);
FixedString* FUN_141b42770(FixedString* name, const FixedString* source);
void FUN_141b427e0(FixedString* name);
void FUN_141b426a0(FixedString* name);
void FUN_141b428c0(FixedString* name, const FixedString* source);
const char* FUN_141b42900(const FixedString* name);
uint32_t FUN_141b42a90(const FixedString* name);
FixedString* FUN_141b41d40(FixedString* name, const char* text);
void FUN_141b41e60(FixedString* name);
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
bool FUN_1412c3d20(ControllerIconMap* map, IconEntry* entries, uint32_t hash,
                   const FixedString& key, const char& glyph, const IconKeyPolicy& policy);
void FUN_1412c51b0(ControllerIconMap* map);
void FUN_1412c05b0(bool gamepad);
bool FUN_141b2bf40(InputDeviceManager* devices);
bool FUN_141b289a0(ControlMap* mappings, const FixedString* action, int32_t device, int32_t binding, FixedString* result);
void FUN_14006e490(LabelOutput* output, const char* format, ...);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct LabelBuffer {
    union {
        char local[16];
        char* heap;
    } text;
    size_t length;
    size_t capacity;

    void Initialize()
    {
        capacity = sizeof(text.local) - 1;
        length = 0;
        text.local[0] = '\0';
    }

    const char* Data() const
    {
        return capacity >= sizeof(text.local) ? text.heap : text.local;
    }

    size_t Find(const char* needle, size_t start, size_t count) const
    {
        if (!count && start <= length)
            return start;
        size_t remaining;
        if (start < length && count <= (remaining = length - start)) {
            remaining -= count - 1;
            const char* cursor = Data() + start;
            const char* found;
            while ((found = std::char_traits<char>::find(cursor, remaining, *needle)) != 0) {
                if (!std::char_traits<char>::compare(found, needle, count))
                    return found - Data();
                remaining -= found - cursor + 1;
                cursor = found + 1;
            }
        }
        return static_cast<size_t>(-1);
    }
    void ReleaseHeap() const
    {
        if (capacity >= sizeof(text.local)) {
            char* storage = text.heap;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
        }
    }
};

void FUN_1402627d0(LabelBuffer* text, const char* data, size_t length);
void FUN_140262680(LabelBuffer* result, const LabelBuffer* source, size_t offset, size_t count);

bool FUN_1412bea10(const FixedString* action, LabelOutput* label, uint32_t fontSize)
{
    if ((DAT_14380ac50.capacity - DAT_14380ac50.freeCount) == 0) {
        {
            const char glyph = 'A';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_A");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'B';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_B");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'C';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_X");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'D';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_Y");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'E';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_Select");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'F';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_LS");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'G';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_L1");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'H';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_L3");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'I';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_L2");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'K';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_RS");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'L';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_R1");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'M';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_R3");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'N';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_R2");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'O';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "Xenon_Start");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'a';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_A");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'b';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_Y");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'c';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_X");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'd';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_B");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'f';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_L3");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'g';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_L1");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'i';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_LS");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'j';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_L2");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'l';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_R3");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'm';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_R1");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'n';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_RS");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'o';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_R2");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'p';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_Start");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 's';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "_Dpad_None");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 't';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "DPad_Left");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'u';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "DPad_Right");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'v';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "DPad_Down");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'w';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "DPad_Up");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        {
            const char glyph = 'z';
            FixedString name;
            const FixedString* key = FUN_141b42740(&name, "PSN_Select");
            IconKeyPolicy policy;
            uint32_t hash;
            FUN_141b10830(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!FUN_1412c3d20(&DAT_14380ac50, DAT_14380ac50.entries, keyHash, *key, glyph, policy))
                FUN_1412c51b0(&DAT_14380ac50);
            FUN_141b427e0(&name);
        }
        FUN_1412c05b0(FUN_141b2bf40(DAT_145a5f668));
    }

    FixedString actionName;
    FUN_141b42770(&actionName, action);
    const char* text = FUN_141b42900(action);
    LabelBuffer fullName;
    fullName.Initialize();
    const size_t textLength = *text == '\0' ? 0 : strlen(text);
    FUN_1402627d0(&fullName, text, textLength);
    const char separatorChar = ':';
    const size_t separator = fullName.Find(&separatorChar, 0, 1);
    uint32_t bindingIndex = UINT32_MAX;
    if (separator != static_cast<size_t>(-1)) {
        LabelBuffer suffix;
        suffix.Initialize();
        FUN_140262680(&suffix, &fullName, separator + 1, static_cast<size_t>(-1));
        bindingIndex = atoi(suffix.Data());

        LabelBuffer prefix;
        prefix.Initialize();
        FUN_140262680(&prefix, &fullName, 0, separator);
        FixedString prefixName;
        FUN_141b428c0(&actionName, FUN_141b42740(&prefixName, prefix.Data()));
        FUN_141b427e0(&prefixName);
        prefix.ReleaseHeap();
        suffix.ReleaseHeap();
    }

    FixedString resolvedName;
    FUN_141b426a0(&resolvedName);
    char glyph = '\0';
    bool resolved;
    {
        FixedString lookupName;
        const FixedString* lookup = FUN_141b42740(&lookupName, FUN_141b42900(&actionName));
        uint32_t hash;
        FUN_141b10830(&hash, lookup->text, 0);
        IconEntry* initialIcon = nullptr;
        IconEntry* entries = DAT_14380ac50.entries;
        if (entries) {
            const size_t bucket = static_cast<size_t>(DAT_14380ac50.capacity - 1) & hash;
            IconEntry* entry = entries + bucket;
            if (entry && entry->next) {
                const char* key = lookup->text;
                const IconEntry* chainEnd = DAT_14380ac50.chainEnd;
                do {
                    if (entry->name.text == key) {
                        initialIcon = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        resolved = initialIcon != nullptr;
        if (resolved)
            glyph = initialIcon->glyph;
        FUN_141b427e0(&lookupName);
    }

    if (!resolved) {
        FixedString controlName;
        const FixedString* control = FUN_141b41d40(&controlName, FUN_141b42900(&actionName));
        if (FUN_141b2bf40(DAT_145a5f668)) {
            FUN_141b289a0(DAT_1459da210, control, 2, bindingIndex, &resolvedName);
        } else if (!FUN_141b289a0(DAT_1459da210, control, 0, bindingIndex, &resolvedName)) {
            FUN_141b289a0(DAT_1459da210, control, 1, bindingIndex, &resolvedName);
        }
        resolved = FUN_141b42a90(&resolvedName) != 0;
        FUN_141b41e60(&controlName);
        if (!resolved)
            FUN_14006e490(label, "[%s]", FUN_141b42900(&actionName));
    }

    if (resolved) {
        char glyphPattern[260] = { '\0', '\0' };
        if (fontSize)
            strcat_s(glyphPattern, sizeof(glyphPattern), "<font face='$Controller_Buttons_Inverted' size='%u'>%c</font>");
        else
            strcat_s(glyphPattern, sizeof(glyphPattern), "<font face='$Controller_Buttons_Inverted' size='26'>%c</font>");
        uint32_t hash;
        FUN_141b10830(&hash, resolvedName.text, 0);
        auto findIcon = [&]() -> IconEntry* {
            IconEntry* found = nullptr;
            IconEntry* entries = DAT_14380ac50.entries;
            if (entries) {
                const size_t bucket = static_cast<size_t>(DAT_14380ac50.capacity - 1) & hash;
                IconEntry* entry = entries + bucket;
                if (entry && entry->next) {
                    const char* key = resolvedName.text;
                    const IconEntry* chainEnd = DAT_14380ac50.chainEnd;
                    do {
                        if (entry->name.text == key) {
                            found = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != chainEnd);
                }
            }
            return found;
        };
        IconEntry* resolvedIcon = findIcon();
        if (resolvedIcon) glyph = resolvedIcon->glyph;
        if (glyph) {
            if (fontSize)
                FUN_14006e490(label, glyphPattern, fontSize, static_cast<int>(glyph));
            else
                FUN_14006e490(label, glyphPattern, static_cast<int>(glyph));
        } else {
            FUN_14006e490(label, "[%s]", FUN_141b42900(&resolvedName));
        }
    }

    FUN_141b427e0(&resolvedName);
    fullName.ReleaseHeap();
    fullName.Initialize();
    FUN_141b427e0(&actionName);
    return resolved;
}
}   // namespace f4m_1412bea10
