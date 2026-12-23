// src/f4staging/f4blk_140eb0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x140eb3110
namespace f4m_140eb3110 {
extern "C" void* FUN_14006b1f0();
extern "C" float DAT_14372d098;

struct Cls_140eb3110 {
    void** vtable;
};

extern "C" void FUN_140eb3110(Cls_140eb3110* self, uint8_t flag)
{
    typedef bool (*Fn7f0)(Cls_140eb3110*);
    typedef void (*Fn840)(Cls_140eb3110*, void*, float, int);
    if (!reinterpret_cast<Fn7f0>(self->vtable[0x7f0 / 8])(self)) {
        return;
    }
    if (flag == 0) {
        return;
    }
    float f = DAT_14372d098;
    void* r = FUN_14006b1f0();
    void** vt = self->vtable;
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x228);
    reinterpret_cast<Fn840>(vt[0x840 / 8])(self, arg, f, 0);
}
}   // namespace f4m_140eb3110

// @f4 0x140eb3180
namespace f4m_140eb3180 {
// src: modding community (BSSoundHandle: the sound ID, -1 when none, then two state bytes)
struct PlayerSoundHandle {
    uint32_t soundID;      // 00
    bool assumeSuccess;    // 04
    uint8_t state;         // 05

    PlayerSoundHandle() throw() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
};

class BSAudioManager;
class NiAVObject;
BSAudioManager* FUN_141ac9a70() throw();  // BSAudioManager::GetSingleton (modding-community name)
bool FUN_141aca5d0(BSAudioManager* manager, PlayerSoundHandle* handle, void* descriptor, float delay, uint32_t flags,
                   void* extra) throw();  // builds the sound from its descriptor (modding community: BuildSoundDataFromDescriptor)
bool FUN_141ac8720(PlayerSoundHandle* handle, NiAVObject* node) throw();  // BSSoundHandle::SetObjectToFollow (modding-community name)
bool FUN_141ac8040(PlayerSoundHandle* handle) throw();                    // BSSoundHandle::Play (modding-community name)

// src: reasoned layout from this function: the sound descriptor's holder (the descriptor at +0x20)
struct PlayerSoundSource {
    uint8_t unk00[0x20];
    uint8_t descriptor[8];   // 20
};
PlayerSoundSource* FUN_140d70ab0() throw();  // the sound to play

// src: RTTI (.?AVPlayerCharacter@@); slot 140 gives the node the sound follows
class PlayerCharacterSoundView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* v140();

    uint8_t unk008[0xa28];
    uint32_t unkA30;   // A30 (0 lets the sound play)
};

// src: RTTI (slot 198 of PlayerCharacter's vtable); the function's name is not known. With an argument and +0xA30
// clear, plays FUN_140d70ab0's sound following the player's slot-140 node.
void FUN_140eb3180(PlayerCharacterSoundView* player, void* argument)
{
    if (argument && !player->unkA30) {
        PlayerSoundSource* source = FUN_140d70ab0();
        if (source) {
            PlayerSoundHandle handle;
            FUN_141aca5d0(FUN_141ac9a70(), &handle, source->descriptor, 0.0f, 0x10, 0);
            FUN_141ac8720(&handle, player->v140());
            FUN_141ac8040(&handle);
        }
    }
}
}   // namespace f4m_140eb3180

// @f4 0x140eb3220
namespace f4m_140eb3220 {
// Reasoned: the top bit of the flag byte at 0xdfd.
struct FUN_140eb3220_Object
{
    uint8_t FUN_140eb3220() const;

    uint8_t unk000[0xdfd];
    uint8_t unkLow : 7; // 0xdfd
    uint8_t top : 1;    // bit 7
};

uint8_t FUN_140eb3220_Object::FUN_140eb3220() const
{
    return top;
}
}   // namespace f4m_140eb3220

// @f4 0x140eb3240
namespace f4m_140eb3240 {
extern float DAT_145ac7bb0;

struct Object_140eb3240
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual void unk1D8();
    virtual void unk1E0();
    virtual void unk1E8();
    virtual void unk1F0();
    virtual void unk1F8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2A0();
    virtual void unk2A8();
    virtual void unk2B0();
    virtual void unk2B8();
    virtual void unk2C0();
    virtual void unk2C8();
    virtual void unk2D0();
    virtual void unk2D8();
    virtual void unk2E0();
    virtual void unk2E8();
    virtual void unk2F0();
    virtual void unk2F8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3A0();
    virtual void unk3A8();
    virtual void unk3B0();
    virtual void unk3B8();
    virtual void unk3C0();
    virtual void unk3C8();
    virtual void unk3D0();
    virtual void unk3D8();
    virtual void unk3E0();
    virtual void unk3E8();
    virtual void unk3F0();
    virtual void unk3F8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4A0();
    virtual void unk4A8();
    virtual void unk4B0();
    virtual void unk4B8();
    virtual void unk4C0();
    virtual void unk4C8();
    virtual void unk4D0();
    virtual void unk4D8();
    virtual void unk4E0();
    virtual void unk4E8();
    virtual void unk4F0();
    virtual void unk4F8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5A0();
    virtual void unk5A8();
    virtual void unk5B0();
    virtual void unk5B8();
    virtual void unk5C0();
    virtual void unk5C8();
    virtual void unk5D0();
    virtual void unk5D8();
    virtual void unk5E0();
    virtual void unk5E8();
    virtual void unk5F0();
    virtual void unk5F8();
    virtual void unk600();
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640(bool value);

    char pad08[0x2d0 - 0x08];
    uint32_t flags2d0;          
    char pad2d4[0xdfd - 0x2d4];
    uint8_t flagsDfd;           
    uint8_t flagsDfe;           
};

void FUN_140eb3240(Object_140eb3240* object, uint8_t value)
{
    if ((object->flagsDfd & 0x80) != 0)
    {
        if (value == 0)
            DAT_145ac7bb0 = 0.0f;
        else
            object->flags2d0 &= 0xfffeffff;
    }
    else if (value != 0)
    {
        object->flags2d0 &= 0xfffeffff;
    }

    object->flagsDfd &= 0x7f;
    uint8_t flagsDfe = object->flagsDfe;
    object->flagsDfd |= (uint8_t)(value << 7);

    if ((flagsDfe & 1) == 0 && (object->flagsDfd & 0x80) == 0 && (flagsDfe & 2) == 0)
        object->unk640(true);
    else
        object->unk640(false);
}
}   // namespace f4m_140eb3240

// @f4 0x140eb32b0
namespace f4m_140eb32b0 {
struct Object_140eb32b0
{
    bool FUN_140eb32b0() const;

    uint8_t unk00[0xDFE];
    bool flag : 1; // 0xDFE, bit 0
};

// Whether flag bit 0 is set.
bool Object_140eb32b0::FUN_140eb32b0() const
{
    return flag;
}
}   // namespace f4m_140eb32b0

// @f4 0x140eb32c0
namespace f4m_140eb32c0 {
extern float DAT_145ac7bb0;

struct Object_140eb32c0
{
    virtual void unk00();  virtual void unk08();  virtual void unk10();  virtual void unk18();  virtual void unk20();
    virtual void unk28();  virtual void unk30();  virtual void unk38();  virtual void unk40();  virtual void unk48();
    virtual void unk50();  virtual void unk58();  virtual void unk60();  virtual void unk68();  virtual void unk70();
    virtual void unk78();  virtual void unk80();  virtual void unk88();  virtual void unk90();  virtual void unk98();
    virtual void unka0();  virtual void unka8();  virtual void unkb0();  virtual void unkb8();  virtual void unkc0();
    virtual void unkc8();  virtual void unkd0();  virtual void unkd8();  virtual void unke0();  virtual void unke8();
    virtual void unkf0();  virtual void unkf8();  virtual void unk100(); virtual void unk108(); virtual void unk110();
    virtual void unk118(); virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158(); virtual void unk160();
    virtual void unk168(); virtual void unk170(); virtual void unk178(); virtual void unk180(); virtual void unk188();
    virtual void unk190(); virtual void unk198(); virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0();
    virtual void unk1b8(); virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8(); virtual void unk200();
    virtual void unk208(); virtual void unk210(); virtual void unk218(); virtual void unk220(); virtual void unk228();
    virtual void unk230(); virtual void unk238(); virtual void unk240(); virtual void unk248(); virtual void unk250();
    virtual void unk258(); virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298(); virtual void unk2a0();
    virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8(); virtual void unk2c0(); virtual void unk2c8();
    virtual void unk2d0(); virtual void unk2d8(); virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0();
    virtual void unk2f8(); virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338(); virtual void unk340();
    virtual void unk348(); virtual void unk350(); virtual void unk358(); virtual void unk360(); virtual void unk368();
    virtual void unk370(); virtual void unk378(); virtual void unk380(); virtual void unk388(); virtual void unk390();
    virtual void unk398(); virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8(); virtual void unk3e0();
    virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8(); virtual void unk400(); virtual void unk408();
    virtual void unk410(); virtual void unk418(); virtual void unk420(); virtual void unk428(); virtual void unk430();
    virtual void unk438(); virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual void unk460(); virtual void unk468(); virtual void unk470(); virtual void unk478(); virtual void unk480();
    virtual void unk488(); virtual void unk490(); virtual void unk498(); virtual void unk4a0(); virtual void unk4a8();
    virtual void unk4b0(); virtual void unk4b8(); virtual void unk4c0(); virtual void unk4c8(); virtual void unk4d0();
    virtual void unk4d8(); virtual void unk4e0(); virtual void unk4e8(); virtual void unk4f0(); virtual void unk4f8();
    virtual void unk500(); virtual void unk508(); virtual void unk510(); virtual void unk518(); virtual void unk520();
    virtual void unk528(); virtual void unk530(); virtual void unk538(); virtual void unk540(); virtual void unk548();
    virtual void unk550(); virtual void unk558(); virtual void unk560(); virtual void unk568(); virtual void unk570();
    virtual void unk578(); virtual void unk580(); virtual void unk588(); virtual void unk590(); virtual void unk598();
    virtual void unk5a0(); virtual void unk5a8(); virtual void unk5b0(); virtual void unk5b8(); virtual void unk5c0();
    virtual void unk5c8(); virtual void unk5d0(); virtual void unk5d8(); virtual void unk5e0(); virtual void unk5e8();
    virtual void unk5f0(); virtual void unk5f8(); virtual void unk600(); virtual void unk608(); virtual void unk610();
    virtual void unk618(); virtual void unk620(); virtual void unk628(); virtual void unk630(); virtual void unk638();
    virtual void unk640(bool arg);

    char pad08[0x2c8];          
    uint32_t unk2d0Value;       
    char pad2d4[0xb29];         
    uint8_t unkdfdValue;        
    uint8_t flags;              
};

void FUN_140eb32c0(Object_140eb32c0* object, bool enable)
{
    uint8_t flag = object->flags;
    if ((flag & 1) != 0 && !enable)
        DAT_145ac7bb0 = 0.0f;

    uint8_t mixed = flag;
    mixed ^= (uint8_t)enable;
    mixed &= 1;
    mixed ^= flag;
    (&object->flags)[0] = mixed;

    if (enable)
        object->unk2d0Value &= 0xfffeffff;

    uint8_t current = object->flags;
    if ((current & 1) != 0 || (object->unkdfdValue & 0x80) != 0 || (current & 2) != 0)
        object->unk640(false);
    else
        object->unk640(true);
}
}   // namespace f4m_140eb32c0

// @f4 0x140eb3340
namespace f4m_140eb3340 {
// One of the owner's 15 slots.
struct Slot {
    uint32_t type;
    uint32_t unk04;
    uint32_t unk08;
};

class SlotOwner {
public:
    bool FUN_140eb3340(int32_t index) const;
};

// True when slot index exists and is not of type 0x10.
bool SlotOwner::FUN_140eb3340(int32_t index) const {
    const Slot* slots = reinterpret_cast<const Slot*>(reinterpret_cast<const char*>(this) + 0xA6C);
    if (index < 15 && slots[index].type != 0x10) {
        return true;
    }
    return false;
}
}   // namespace f4m_140eb3340

// @f4 0x140eb3370
namespace f4m_140eb3370 {
// Reasoned: the level at 0xb18 when below 15, else 0.
struct FUN_140eb3370_Object
{
    int32_t FUN_140eb3370() const;

    uint8_t unk000[0xb18];
    int32_t level; // 0xb18
};

int32_t FUN_140eb3370_Object::FUN_140eb3370() const
{
    int32_t v = level;
    return v < 15 ? v : 0;
}
}   // namespace f4m_140eb3370

// @f4 0x140eb3390
namespace f4m_140eb3390 {
struct Entry
{
    int32_t m_uField0;
    int32_t m_uField4;
    int32_t m_uField8;
};

struct Self
{
    union
    {
        Entry m_auEntries[0xed];
        struct
        {
            uint8_t m_auGap00[0xb18];
            int32_t m_iFieldB18;
        };
    };
};
extern "C" int DAT_1438cce04;
int* FUN_140eb3390(Self* self, int* out)
{
    int idx = self->m_iFieldB18;
    int* p = (idx < 15) ? &self->m_auEntries[(int64_t)idx + 0xde].m_uField0 : &DAT_1438cce04;
    *out = *p;
    return out;
}
}   // namespace f4m_140eb3390

// @f4 0x140eb3400
namespace f4m_140eb3400 {
class TESObjectREFR {
public:
    void FUN_1403f4c10(bool referenced);

    unsigned char formAndHandleBase[0x28];
    uint32_t handleRefCount;
};

class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle();

private:
    UntypedHandle handle;
};

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object)
    {
        if (object && !(object->handleRefCount & 0x3ff)) {
            return DAT_1438cce04;
        }
        return CreateHandle(object);
    }
};

class ProcessLists {
public:
    unsigned char processData[0x200];
    float playerActionCommentTimer;
};

extern ProcessLists* DAT_1458cee98;
extern float DAT_14371abb0;

enum PLAYER_ACTION {
    kNoPlayerAction = 15,
    kUnusedPlayerAction = 16
};

struct PlayerActionEntry {
    float duration;
    BSPointerHandle<TESObjectREFR> object;
    PLAYER_ACTION next;
};

class PlayerCharacter {
public:
    void AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object);

private:
    struct VTable {
        void (*precedingSlots[0x7f0 / sizeof(void*)])();
        bool (*IsInCombat)(const PlayerCharacter* player);
    };

    const VTable* vtable;
    unsigned char actorAndPlayerData[0xa64 - sizeof(VTable*)];
    PlayerActionEntry playerActions[kNoPlayerAction];
    PLAYER_ACTION recentAction;
};

// src: PC_PDB_2019 0x140eb3400
void PlayerCharacter::AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object)
{
    if (vtable->IsInCombat(this)) {
        return;
    }

    if (DAT_1458cee98->playerActionCommentTimer < 0.1f) {
        DAT_1458cee98->playerActionCommentTimer = 0.1f;
    }

    PLAYER_ACTION current = recentAction;
    PLAYER_ACTION previous = kNoPlayerAction;
    PlayerActionEntry& entry = playerActions[action];
    while (current < kNoPlayerAction) {
        if (current == action) {
            if (recentAction == current) {
                recentAction = entry.next == kUnusedPlayerAction ? kNoPlayerAction : entry.next;
            } else {
                playerActions[previous].next = entry.next == kUnusedPlayerAction ? kNoPlayerAction : entry.next;
            }
            break;
        }
        const PlayerActionEntry& currentEntry = playerActions[current];
        previous = current;
        current = currentEntry.next;
    }

    entry.duration = DAT_14371abb0;
    if (object) {
        object->FUN_1403f4c10(true);
    }
    entry.object = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(object);
    entry.next = recentAction;
    recentAction = action;
}
}   // namespace f4m_140eb3400

// @f4 0x140eb3680
namespace f4m_140eb3680 {
class TESObjectREFR;
class HandleManager;

template <int ABits, int AShift>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    int handle;
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOutPointer);
};

class TESForm {
public:
    virtual void FormVirtual() {}
    char reserved[24];
};

class BSHandleRefObject {
public:
    virtual void FirstVirtual() {}
    virtual void DecRefCountImpl() {}

    void DecRefCount() {
        long previous = _InterlockedExchangeAdd((long*)&uiRefCount, -1L);
        long remaining = previous - 1;
        if ((remaining & 0x3ff) == 0)
            DecRefCountImpl();
    }

    volatile unsigned long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char reserved[240];
};

class PlayerActionObject {
public:
    float timer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    int nextIndex;
};

class PlayerCharacter {
public:
    // src: PC_PDB_2019 0x140eb3680
    void RemoveAllActionsForObject(TESObjectREFR* apActObject);

private:
    char reserved[2660];
    PlayerActionObject PlayerActionObjectsA[15];
    int eMostRecentAction;
};

// src: PC_PDB_2019 0x140eb3680
void PlayerCharacter::RemoveAllActionsForObject(TESObjectREFR* apActObject) {
    int previous = 15;
    int index = eMostRecentAction;
    if (index >= 15)
        return;
    while (index < 15) {
        PlayerActionObject* action = &PlayerActionObjectsA[index];
        NiPointer<TESObjectREFR> smartPointer;
        smartPointer.ptr = 0;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            action->handle, smartPointer);
        TESObjectREFR* referenced = smartPointer.ptr;
        bool sameObject = (apActObject == referenced);
        if (referenced)
            referenced->DecRefCount();
        if (sameObject) {
            if (index == eMostRecentAction)
                eMostRecentAction = action->nextIndex;
            else
                PlayerActionObjectsA[previous].nextIndex = action->nextIndex;
            int following = action->nextIndex;
            action->timer = -1.0f;
            action->nextIndex = 16;
            index = following;
        } else {
            previous = index;
            index = action->nextIndex;
        }
    }
}
}   // namespace f4m_140eb3680

// @f4 0x140eb3790
namespace f4m_140eb3790 {
// FUN_140eb3790: returns the 32-bit handle at +0xC58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140eb3790 {
    Handle_140eb3790(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140eb3790 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint32_t handle;  // C58

    Handle_140eb3790 FUN_140eb3790();
};

Handle_140eb3790 Object_140eb3790::FUN_140eb3790()
{
    return Handle_140eb3790(handle);
}
}   // namespace f4m_140eb3790

// @f4 0x140eb38a0
namespace f4m_140eb38a0 {
extern unsigned char DAT_145ac7bb7;
extern void* DAT_145ac7bc8;
void FUN_140396c50(void*);

void FUN_140eb38a0()
{
    DAT_145ac7bb7 = 0;
    FUN_140396c50(DAT_145ac7bc8);
}
}   // namespace f4m_140eb38a0

// @f4 0x140eb38c0
namespace f4m_140eb38c0 {
extern float DAT_143795a04;
extern uint8_t DAT_145ac7bc0;

void FUN_140396c50(void*);
void* FUN_14039b5d0();

void FUN_140eb38c0(void*, uint8_t value2)
{
    DAT_145ac7bc0 = value2;
    if (value2 == 0) {
        DAT_143795a04 = -1.0f;
        FUN_140396c50(FUN_14039b5d0());
    }
}
}   // namespace f4m_140eb38c0

// @f4 0x140eb3900
namespace f4m_140eb3900 {
extern void* DAT_145ac7bc8;

void FUN_140eb3900()
{
    DAT_145ac7bc8 = 0;
}
}   // namespace f4m_140eb3900

// @f4 0x140eb3920
namespace f4m_140eb3920 {
class TESForm {
public:
    void* vtable;
    unsigned char fileData[8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
struct INSTANCE_FILTER;
class TESObjectREFR;

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : m_ptr(other.m_ptr) {}
    T* m_ptr;
};

extern "C" void FUN_1403fbb00(TESObjectREFR* apRefr, TESBoundObject* apItem,
                   BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aExtraData,
                   unsigned int aiCount, TESBoundObject* apObject,
                   const INSTANCE_FILTER* apFilter, const TESBoundObject* apTemplate);

class PlayerCharacter;

struct PlayerCharacterVTable {
    unsigned char reserved[0x760];
    void (*HandleNote)(PlayerCharacter* apSelf, TESForm* apNote, int aiValue, bool abFlag);
};

class PlayerCharacter {
public:
    // src: PC_PDB_2019 0x140eb3920
    void AddNote(TESForm* apNote);
};

void PlayerCharacter::AddNote(TESForm* apNote) {
    if (!apNote)
        return;
    unsigned int formType = apNote->cFormType;
    switch (formType) {
    case 0x32:
        FUN_1403fbb00((TESObjectREFR*)this, (TESBoundObject*)apNote,
                      BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(),
                      1, 0, 0, 0);
        break;
    case 0x40: {
        PlayerCharacterVTable* vtable = *(PlayerCharacterVTable**)this;
        vtable->HandleNote(this, apNote, 1, true);
        break;
    }
    }
}
}   // namespace f4m_140eb3920

// @f4 0x140eb3c60
namespace f4m_140eb3c60 {
struct Type_145aa4388;

struct Type_145aa4388
{
	char pad00[0xdfd];
	unsigned char udfd;
};

extern Type_145aa4388* DAT_145aa4388;

void FUN_140eb3c60()
{
	Type_145aa4388* v0 = DAT_145aa4388;
	DAT_145aa4388->udfd = DAT_145aa4388->udfd & 0xfd;
}
}   // namespace f4m_140eb3c60

// @f4 0x140eb3c80
namespace f4m_140eb3c80 {
extern "C" void* FUN_140d702a0(void* object);
extern "C" bool FUN_140d73610(void* object);
extern "C" uint32_t FUN_140588d10(int type);
extern "C" uint32_t FUN_140588c50(void* owner, void* data);

// An object with a payload pointer at 0xe0.  src: reasoned name
struct PayloadOwner
{
    uint8_t m_auGap00[0xe0];  // 0x000
    void* m_pPayload;         // 0x0e0
};

// The payload's state word.  src: reasoned name
struct Payload
{
    uint8_t m_auGap00[0x70];  // 0x00
    uint32_t m_uiFlags;       // 0x70
};

// src: reasoned name — resolves the payload's category, or the default one.
uint32_t ResolvePayloadCategory(PayloadOwner* owner, PayloadOwner* source)
{
    Payload* payload = (Payload*)FUN_140d702a0(source);

    if (FUN_140d73610(source))
        return FUN_140588d10(3);

    if (payload != NULL && (uint8_t)((payload->m_uiFlags >> 5) & 1) != 0)
        return FUN_140588c50(FUN_140d702a0(owner), payload);

    return 0;
}
}   // namespace f4m_140eb3c80

// @f4 0x140eb3d10
namespace f4m_140eb3d10 {
class TESNPC;

class Actor
{
public:
    TESNPC* GetNPC() const throw();
};

enum RELATIONSHIP_LEVEL : int;

int FUN_140588c20(const TESNPC* npc1, const TESNPC* npc2) throw();
TESNPC* FUN_140da4320(const Actor* actor) throw();

class PlayerCharacter : public Actor
{
public:
    bool CalculateRelationshipShouldIgnoreCrime(Actor const* apActor, unsigned int aiCrimeGold);
};

extern int DAT_14371a2e0;
extern float DAT_14371a2f8;
extern int DAT_143714428[];

// src: PC_PDB_2019 0x140eb3d10
bool PlayerCharacter::CalculateRelationshipShouldIgnoreCrime(Actor const* apActor, unsigned int aiCrimeGold)
{
    bool result = true;
    if (apActor) {
        TESNPC* npc = FUN_140da4320(apActor);
        if (npc) {
            int threshold = (int)((float)aiCrimeGold * DAT_14371a2f8 + (float)DAT_14371a2e0);
            int level = FUN_140588c20(FUN_140da4320(this), npc);
            if (threshold <= DAT_143714428[level]) {
                result = false;
            }
        }
    }
    return result;
}
}   // namespace f4m_140eb3d10

// @f4 0x140eb3dd0
namespace f4m_140eb3dd0 {
struct Local8;
struct Result0;
struct Object;

struct Local8
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	char pad00[0xbb8];
	unsigned int ubb8;
};

Result0* FUN_1400229c0(void*);

void FUN_140eb3dd0(Object* apThis)
{
	Local8 kLocal8;
	Result0* r0 = FUN_1400229c0(&kLocal8);
	apThis->ubb8 = r0->u0;
}
}   // namespace f4m_140eb3dd0

// @f4 0x140eb3e00
namespace f4m_140eb3e00 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

extern BSReadWriteLock DAT_145ac7c20;           // guards the player's crime gold map

class TESFaction;

// src: PC_PDB_2019
struct CrimeGoldStruct
{
    CrimeGoldStruct() : iViolent(0), iNonViolent(0), iTotalNonViolentAccumulated(0), iTotalViolentAccumulated(0) {}
    uint32_t iViolent;                      // 00
    uint32_t iNonViolent;                   // 04
    uint32_t iTotalNonViolentAccumulated;   // 08
    uint32_t iTotalViolentAccumulated;      // 0c
};

typedef BSTScatterTableTraits<const TESFaction*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, CrimeGoldStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    CrimeGoldTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable>; layout from the code)
struct CrimeGoldHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<CrimeGoldTraits> m_table;       // 08
};

// src: PC_PDB_2019
namespace Bounty
{
    struct Event
    {
        Event(const TESFaction* apFaction, int32_t aiCurrent, int32_t aiOld)
            : pInFaction(apFaction), iCurrentBounty(aiCurrent), iOldBounty(aiOld)
        {
        }
        const TESFaction* pInFaction;   // 00
        int32_t iCurrentBounty;         // 08
        int32_t iOldBounty;             // 0c
    };
}

// src: PC_PDB_2019
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

BSTEventSource<Bounty::Event>* FUN_140ec26a0();     // the bounty event source

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool abViolent, uint32_t aiValue);

    uint8_t pad08[0x638 - 0x08];
    CrimeGoldHashMap CrimeGoldMap;                  // 638
};

// src: PC_PDB_2019 0x140eb3e00
void PlayerCharacter::SetCrimeGoldValue(TESFaction* apFaction, bool abViolent, uint32_t aiValue)
{
    if (apFaction) {
        CrimeGoldStruct goldstruct;
        DAT_145ac7c20.LockForWrite();
        CrimeGoldMap.m_table.GetAt(apFaction, goldstruct);
        const uint32_t iOldBounty = goldstruct.iViolent + goldstruct.iNonViolent;
        if (abViolent) {
            goldstruct.iViolent = aiValue;
            if (aiValue)
                goldstruct.iTotalViolentAccumulated += aiValue;
        } else {
            goldstruct.iNonViolent = aiValue;
            if (aiValue)
                goldstruct.iTotalNonViolentAccumulated += aiValue;
        }
        CrimeGoldMap.m_table.SetAt(apFaction, goldstruct);
        DAT_145ac7c20.UnlockWrite();
        FUN_140ec26a0()->Notify(Bounty::Event(apFaction, goldstruct.iViolent + goldstruct.iNonViolent, iOldBounty));
    }
}
}   // namespace f4m_140eb3e00

// @f4 0x140eb3fd0
namespace f4m_140eb3fd0 {
// src: RTTI
class TESFaction;
struct Player_140eb3fd0;

struct PlayerVtbl_140eb3fd0
{
    void* slots0[214];
    void (*unk6b0)(Player_140eb3fd0* self, TESFaction* apFaction, bool abViolent, unsigned int auiValue);
    void* slots215[93];
    int (*unk9a0)(Player_140eb3fd0* self, TESFaction* apFaction);
    int (*unk9a8)(Player_140eb3fd0* self, TESFaction* apFaction);
};

struct Player_140eb3fd0
{
    PlayerVtbl_140eb3fd0* vtbl;
};

// src: PC_PDB_2019 0x140eb3fd0
unsigned int FUN_140eb3fd0(Player_140eb3fd0* self, TESFaction* apFaction, bool abViolent, int aiValue)
{
    unsigned int uiNewValue = 0;
    if (apFaction)
    {
        int iSum = (abViolent ? self->vtbl->unk9a0(self, apFaction)
                              : self->vtbl->unk9a8(self, apFaction)) + aiValue;
        uiNewValue = iSum > 0 ? iSum : 0;
        self->vtbl->unk6b0(self, apFaction, abViolent, uiNewValue);
    }
    return uiNewValue;
}
}   // namespace f4m_140eb3fd0
