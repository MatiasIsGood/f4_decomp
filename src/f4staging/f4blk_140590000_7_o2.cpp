// src/f4staging/f4blk_140590000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1405970e0
namespace f4m_1405970e0 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_1405970e0
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_1405970e0* a_previous);
};

struct Owner58_1405970e0
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_1405970e0* current;
};

void FUN_1405970e0(Owner58_1405970e0* a_this, Handler58_1405970e0* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_1405970e0

// @f4 0x140597410
namespace f4m_140597410 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
  uint32_t saved;
};

void *AllocateDefaultAlignedBytes(unsigned __int64 aSize) throw();

class TESTopic;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSKeyword;

enum SCENE_ACTION_TYPE {
  SCENE_ACTION_DIALOGUE,
  SCENE_ACTION_PACKAGE,
  SCENE_ACTION_TIMER,
  SCENE_ACTION_PLAYER_DIALOGUE,
  SCENE_ACTION_START_SCENE,
  SCENE_ACTION_NPC_RESPONSE_DIALOGUE,
  SCENE_ACTION_RADIO
};

class BGSSceneAction {
public:
  static void *operator new(size_t size) throw() {
    return AllocateDefaultAlignedBytes(size);
  }
  BGSSceneAction() throw()
      : iActorID(0xffffffff), iStartPhase(0), iEndPhase(0), iFlags(0),
        bActive(false), bActionComplete(false), iUniqueID(0) {}
  virtual ~BGSSceneAction() throw();
  static BGSSceneAction *CreateAction(SCENE_ACTION_TYPE aeType);

  unsigned int iActorID;
  unsigned short iStartPhase;
  unsigned short iEndPhase;
  unsigned int iFlags;
  bool bActive : 1;
  bool bActionComplete : 1;
  unsigned int iUniqueID : 30;
};

class BGSSceneActionDialogue : public BGSSceneAction {
public:
  BGSSceneActionDialogue() throw();
  char data[0x78 - 0x20];
};

class BGSSceneActionPackage : public BGSSceneAction {
public:
  BGSSceneActionPackage() throw();
  char data[0x40 - 0x20];
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
  BGSSceneActionTimer() throw();
  char data[0x38 - 0x20];
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
  BGSSceneActionPlayerDialogue() throw();
  char data[0xe8 - 0x20];
};

class BGSSceneActionStartScene : public BGSSceneAction {
public:
  BGSSceneActionStartScene() throw();
  char data[0x48 - 0x20];
};

class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  BGSSceneActionConversationBase() throw();
  char data[0x90 - 0x20];
};

class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
  virtual ~BGSSceneActionNPCResponseDialogue() throw();
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  BGSSceneActionRadio() throw()
      : pTopic(0), pSound(0), pOutputModel(0), pSubtypeKeyword(0),
        pTopicSound(0), fSoundDuration(-1.0f), uiSoundID(0xffffffff),
        bSoundDone(false), pCurrentTopic(0), fFailTimer(0.0f) {}
  virtual ~BGSSceneActionRadio() throw();
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned int uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
};

// src: PC_PDB_2019 0x140597410
BGSSceneAction *BGSSceneAction::CreateAction(SCENE_ACTION_TYPE aeType) {
  ScopedMemoryContext context(107);
  BGSSceneAction *paction = 0;
  switch (aeType) {
  case SCENE_ACTION_DIALOGUE:
    paction = new BGSSceneActionDialogue;
    break;
  case SCENE_ACTION_PACKAGE:
    paction = new BGSSceneActionPackage;
    break;
  case SCENE_ACTION_TIMER:
    paction = new BGSSceneActionTimer;
    break;
  case SCENE_ACTION_PLAYER_DIALOGUE:
    paction = new BGSSceneActionPlayerDialogue;
    break;
  case SCENE_ACTION_START_SCENE:
    paction = new BGSSceneActionStartScene;
    break;
  case SCENE_ACTION_NPC_RESPONSE_DIALOGUE:
    paction = new BGSSceneActionNPCResponseDialogue;
    break;
  case SCENE_ACTION_RADIO:
    paction = new BGSSceneActionRadio;
    break;
  }
  return paction;
}
}   // namespace f4m_140597410

// @f4 0x1405975e0
namespace f4m_1405975e0 {
enum ChunkID
{
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_ALID = 0x44494C41,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_NAM0 = 0x304D414E,
    CHUNK_INAM = 0x4D414E49,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool FUN_1401317f0(void* buffer, uint32_t size);              // reads the current chunk
};

// src: RTTI (BGSSceneAction); field names reasoned from the chunks
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    uint32_t m_actorID;         // 08 ALID
    uint16_t m_startPhase;      // 0c SNAM
    uint16_t m_endPhase;        // 0e ENAM
    uint32_t m_flags;           // 10 FNAM
    uint32_t pad14;             // 14
    uint32_t m_index : 30;      // 18 INAM
    uint32_t m_status : 2;      // 18
};

// src: RTTI (vtable slot 1 of BGSSceneAction)
bool BGSSceneAction::Load(TESFile* file)
{
    bool result = true;
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        switch (file->FUN_1401316e0()) {
        case CHUNK_ENAM: {
            uint32_t phase;
            result = file->FUN_1401317f0(&phase, 4);
            m_endPhase = (uint16_t)phase;
            done = true;
            break;
        }
        case CHUNK_NAM0:
            break;
        case CHUNK_ALID: {
            uint32_t actorID;
            result = file->FUN_1401317f0(&actorID, 4);
            m_actorID = actorID;
            break;
        }
        case CHUNK_FNAM:
            file->FUN_1401317f0(&m_flags, 4);
            break;
        case CHUNK_INAM: {
            uint32_t index;
            result = file->FUN_1401317f0(&index, 4);
            m_index = index;
            break;
        }
        case CHUNK_SNAM: {
            uint32_t phase;
            result = file->FUN_1401317f0(&phase, 4);
            m_startPhase = (uint16_t)phase;
            break;
        }
        default:
            result = false;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1405975e0

// @f4 0x140597710
namespace f4m_140597710 {
struct IndexedHandle_140597710
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t index;
};

struct OwnerWithTable_140597710
{
    uint8_t unk00[0xa8];
    void* table;
};

void* FUN_1405d98e0(void* table, uint32_t index);

void FUN_140597710(IndexedHandle_140597710* handle, OwnerWithTable_140597710* owner)
{
    uint32_t index = handle->index;
    void* entry = FUN_1405d98e0(owner->table, index);
    uint32_t result = (entry != 0) ? index : 0xffffffff;
    handle->index = result;
}
}   // namespace f4m_140597710

// @f4 0x140597750
namespace f4m_140597750 {
// BGSSceneAction virtual function slot 4.  src: RTTI (class key and vtable).
// Sets the action state word to zero.
class BGSSceneAction {
public:
    void FUN_140597750();

    uintptr_t unk00;
    uintptr_t unk08;
    uint32_t  state;   // offset 0x10
};

void BGSSceneAction::FUN_140597750() {
    state = 0;
}
}   // namespace f4m_140597750

// @f4 0x140597760
namespace f4m_140597760 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned short uc;
	unsigned short ue;
	unsigned int u10;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned short uc;
	unsigned short ue;
	unsigned int u10;
};



void FUN_140597760(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned short)apArg1->uc;
	apThis->ue = (unsigned short)apArg1->ue;
	unsigned int v0 = apArg1->u10;
	apThis->u10 = v0;
}
}   // namespace f4m_140597760

// @f4 0x140597790
namespace f4m_140597790 {
class BGSSceneAction;

bool FUN_140597790(const BGSSceneAction*)
{
    return false;
}
}   // namespace f4m_140597790

// @f4 0x1405977a0
namespace f4m_1405977a0 {
class BGSSceneAction;

bool FUN_1405977a0(const BGSSceneAction*)
{
    return true;
}
}   // namespace f4m_1405977a0

// @f4 0x1405977b0
namespace f4m_1405977b0 {
class BGSSceneAction;

bool FUN_1405977b0(const BGSSceneAction*)
{
    return false;
}
}   // namespace f4m_1405977b0

// @f4 0x1405977c0
namespace f4m_1405977c0 {
struct Obj {
    uint8_t unk00[0x14];
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
};

extern void FUN_140d06e20(void* a3, uint8_t* out, uint32_t a, uint32_t b);

// src: reasoned from disassembly
void FUN_1405977c0(Obj* obj, int unused, void* a3) {
    uint8_t v;
    FUN_140d06e20(a3, &v, 1, 1);
    obj->bit0 = v;
    FUN_140d06e20(a3, &v, 1, 1);
    obj->bit1 = v;
}
}   // namespace f4m_1405977c0

// @f4 0x140597830
namespace f4m_140597830 {
// src: PC_PDB_2019 0x140597830 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)

class BGSLoadFormBuffer;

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

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSScene;

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 11, SaveGame in slot 12, members and bit fields; the size,
// 0x20)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void LoadGame(BGSScene* apScene, BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    uint8_t unknown008[0xC];
    bool bActive : 1;
    bool bActionComplete : 1;
    uint8_t unknown015[0xB];
};

// Saves whether the action is active, then whether it is complete. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void BGSSceneAction::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool btemp = bActive;
    apSaveGameBuffer->SaveData(&btemp, sizeof(btemp), 0);
    btemp = bActionComplete;
    apSaveGameBuffer->SaveData(&btemp, sizeof(btemp), 0);
}
}   // namespace f4m_140597830

// @f4 0x1405978d0
namespace f4m_1405978d0 {
// BGSSceneAction virtual slot 13: clears two flag bits. // src: RTTI (owner in pack.json)

void FUN_1405978d0(void* self)
{
    *(unsigned char*)((char*)self + 0x14) &= 0xfc;
}
}   // namespace f4m_1405978d0

// @f4 0x1405978e0
namespace f4m_1405978e0 {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool FUN_140597790();  // vtable slot 6
    virtual bool FUN_1405977a0();  // vtable slot 7
    virtual bool FUN_1405977b0();  // vtable slot 10
    virtual void FUN_1405978e0();  // vtable slot 14
    virtual void FUN_140597980();  // vtable slot 20
    virtual void FUN_140597990();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::FUN_1405978e0()
{
}
}   // namespace f4m_1405978e0

// @f4 0x1405978f0
namespace f4m_1405978f0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	char pad08[0xc];
	unsigned char u14;
};



void FUN_1405978f0(Object* apThis)
{
	apThis->u14 = apThis->u14 & 0xfc;
	apThis->V20();
}
}   // namespace f4m_1405978f0

// @f4 0x140597910
namespace f4m_140597910 {
// Two sixteen-bit bounds held inside a larger block; the fields ahead of them are not read here.
struct Bounds
{
    uint8_t earlier[0x0c];
    uint16_t lowest;
    uint16_t highest;
};

// FUN_140597910  // src: unknown
//
// Whether a value lies between the two bounds, counting both ends. A value below the lower bound
// answers no without looking at the upper one.
bool FUN_140597910(const Bounds* bounds, unsigned int value)
{
    bool inside = false;

    if (value >= bounds->lowest && value <= bounds->highest)
        inside = true;
    return inside;
}
}   // namespace f4m_140597910

// @f4 0x140597940
namespace f4m_140597940 {
// BGSSceneAction virtual slot 18: sets a flag bit. // src: RTTI (owner in pack.json)

void FUN_140597940(void* self)
{
    *(unsigned char*)((char*)self + 0x14) |= 1;
}
}   // namespace f4m_140597940

// @f4 0x140597950
namespace f4m_140597950 {
// Updates the action's flags: clears bit 0, and sets bit 1 unless the virtual at +0x30 says otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction); virtual slots and the flags field are named by their offset
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool unknown030();

    void FUN_140597950();

    unsigned char unknown008[0xC];
    uint8_t unknown014;   // 014
};

void BGSSceneAction::FUN_140597950()
{
    unknown014 &= ~1;
    if (!unknown030())
        unknown014 |= 2;
}
}   // namespace f4m_140597950

// @f4 0x140597980
namespace f4m_140597980 {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool FUN_140597790();  // vtable slot 6
    virtual bool FUN_1405977a0();  // vtable slot 7
    virtual bool FUN_1405977b0();  // vtable slot 10
    virtual void FUN_1405978e0();  // vtable slot 14
    virtual void FUN_140597980();  // vtable slot 20
    virtual void FUN_140597990();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::FUN_140597980()
{
}
}   // namespace f4m_140597980

// @f4 0x140597990
namespace f4m_140597990 {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool FUN_140597790();  // vtable slot 6
    virtual bool FUN_1405977a0();  // vtable slot 7
    virtual bool FUN_1405977b0();  // vtable slot 10
    virtual void FUN_1405978e0();  // vtable slot 14
    virtual void FUN_140597980();  // vtable slot 20
    virtual void FUN_140597990();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::FUN_140597990()
{
}
}   // namespace f4m_140597990

// @f4 0x1405979a0
namespace f4m_1405979a0 {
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
int FUN_1405979a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405979a0

// @f4 0x1405979d0
namespace f4m_1405979d0 {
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
int FUN_1405979d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405979d0

// @f4 0x140597a10
namespace f4m_140597a10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140597a10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140597a10

// @f4 0x140597a90
namespace f4m_140597a90 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140597a90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140597a90

// @f4 0x140597b20
namespace f4m_140597b20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140597b20(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140597b20

// @f4 0x140597b70
namespace f4m_140597b70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140597b70(ManagedObject* const& object)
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
}   // namespace f4m_140597b70

// @f4 0x140597bf0
namespace f4m_140597bf0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140597bf0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140597bf0

// @f4 0x140597c10
namespace f4m_140597c10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140597c10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140597c10

// @f4 0x140597c40
namespace f4m_140597c40 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140597c40(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140597c40

// @f4 0x140597d10
namespace f4m_140597d10 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// Array of pointers built from its two out-of-line base constructors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    PointerArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

// Base of every scene action.  src: RTTI
class BGSSceneAction {
public:
    virtual void* DeleteThis(uint32_t flags);

    BGSSceneAction() : unk08(0xFFFFFFFF), unk0C(0), unk10(0) {
        unk14a = 0;
        unk14b = 0;
        unk18a = 0;
    }

    uint32_t unk08;     // +0x08
    uint32_t unk0C;  // +0x0C
    uint32_t unk10;    // +0x10
    uint8_t unk14a : 1;  // +0x14
    uint8_t unk14b : 1;
    uint8_t unk14c : 6;
    uint32_t unk18a : 30;  // +0x18
    uint32_t unk18b : 2;
};

// Dialogue scene action.  src: RTTI
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    BGSSceneActionDialogue();

    void* unk20;               // +0x20
    float unk28;          // +0x28
    float unk2C;          // +0x2C
    PointerArray unk30;   // +0x30
    uint32_t unk48;     // +0x48
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

BGSSceneActionDialogue::BGSSceneActionDialogue()
    : unk20(0), unk28(10.0f), unk2C(1.0f), unk48(0), unk50(0), unk58(0), unk60(0), unk68(0), unk70(0) {
}
}   // namespace f4m_140597d10

// @f4 0x140597da0
namespace f4m_140597da0 {
extern char DAT_142cb7608;

struct VtableObject {
    void* vtable;
};

void FUN_1402c0d20(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140597da0(VtableObject* object)
{
    FUN_1402c0d20(object);
    object->vtable = &DAT_142cb7608;
    return object;
}
}   // namespace f4m_140597da0

// @f4 0x140597e90
namespace f4m_140597e90 {
// src: PC_PDB_2019 0x140597e90 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_143714984;
extern uint32_t DAT_143714988;
extern uint64_t DAT_143714990;
extern uint64_t DAT_1437149a0;
extern uint8_t DAT_142c6b658[];
extern uint8_t DAT_142cb7488[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t* DAT_142c18048;
uint32_t FUN_141b22460(uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b10830(uint8_t*, uint64_t, uint32_t);
void FUN_141b10fc0(uint8_t*);
void FUN_141b111f0(uint8_t*);
void FUN_141b11250(uint8_t*);

void FUN_140597e90(uint8_t* a0)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t t0;
    uint32_t t1;
    uint32_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint32_t r7;
    uint64_t t8;
    uint32_t r9;
    *(uint64_t*)(a0) = (uint64_t)DAT_142cb7488;
    FUN_141b10830((uint8_t*)&h8, (uint64_t)a0, 0);
    t0 = DAT_1437149a0;
    if ((t0 != (uint64_t)0)) {
        t1 = DAT_143714984;
        t2 = h8;
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t0 + (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (t0 + ((((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * (uint64_t)8));
            t3 = DAT_143714990;
            do {
                t4 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)v1) == (uint64_t)a0)) {
                    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t5 == t3)) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = t3;
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))DAT_142c18048)(v1, 0x18, t5, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x10) = (uint64_t)0;
                    }
                    DAT_143714988 = (DAT_143714988 + 1);
                    t6 = *(uint64_t*)(a0 + 0x68);
                    if ((t6 != (uint64_t)0)) {
                        r7 = FUN_141b22460((uint8_t*)t6);
                        if ((r7 == 0)) {
                            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
                            }
                            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t6, false);
                        }
                        v3 = t6;
                    } else {
                        v3 = (uint64_t)0;
                    }
                    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
                        FUN_141b111f0((a0 + 0x30));
                        *(uint32_t*)(a0 + 0x40) = 0;
                    }
                    FUN_141b10fc0((a0 + 0x40));
                    FUN_141b11250((a0 + 0x30));
                    *(uint64_t*)(a0) = (uint64_t)DAT_142c6b658;
                    return;
                }
                v0 = v1;
                v1 = t4;
            } while ((v1 != t3));
            v4 = v0;
            v5 = t3;
        } else {
            v4 = (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2));
            v5 = t0;
        }
        v6 = v5;
    } else {
        v6 = (uint64_t)0;
    }
    t8 = *(uint64_t*)(a0 + 0x68);
    if ((t8 != (uint64_t)0)) {
        r9 = FUN_141b22460((uint8_t*)t8);
        if ((r9 == 0)) {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t8, false);
        }
        v7 = t8;
    } else {
        v7 = (uint64_t)0;
    }
    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
        FUN_141b111f0((a0 + 0x30));
        *(uint32_t*)(a0 + 0x40) = 0;
    }
    FUN_141b10fc0((a0 + 0x40));
    FUN_141b11250((a0 + 0x30));
    *(uint64_t*)(a0) = (uint64_t)DAT_142c6b658;
}
}   // namespace f4m_140597e90

// @f4 0x140597fc0
namespace f4m_140597fc0 {
extern "C" void* DAT_142c6b658[];
extern "C" void FUN_141b10fc0(void* p);
extern "C" void FUN_141b11250(void* p);

struct _140597fc0_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140597fc0_ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    _140597fc0_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140597fc0_ExtraObj();
};

_140597fc0_ExtraObj::~_140597fc0_ExtraObj() {
    arr.Clear();
    FUN_141b10fc0(&arr.base);
    FUN_141b11250(&arr.alloc);
    vtbl = DAT_142c6b658;
}
}   // namespace f4m_140597fc0
