// src/f4staging/f4blk_1402c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402c40d0
namespace f4m_1402c40d0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c40d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c40d0

// @f4 0x1402c4120
namespace f4m_1402c4120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c4120(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c4120

// @f4 0x1402c4170
namespace f4m_1402c4170 {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	volatile unsigned int u90;
	char pad94[0x4];
	volatile unsigned __int64 u98;
	volatile unsigned __int64 ua0;
	volatile unsigned __int64 ua8;
	volatile unsigned __int64 ub0;
	volatile unsigned __int64 ub8;
	volatile unsigned __int64 uc0;
	volatile unsigned __int64 uc8;
	volatile unsigned __int64 ud0;
	volatile unsigned __int64 ud8;
	volatile unsigned int ue0;
};
void FUN_1402c0d20(Object* apThis);
extern void* DAT_142c6ba68[];

Object* FUN_1402c4170(Object* apThis)
{
	FUN_1402c0d20(apThis);
	apThis->u90 = 0xffffffff;
	apThis->ue0 = 4;
	apThis->pVtable = DAT_142c6ba68;
	apThis->ud8 = 0;
	apThis->u98 = 0;
	apThis->ub8 = 0;
	apThis->ua0 = 0;
	apThis->uc0 = 0;
	apThis->ua8 = 0;
	apThis->uc8 = 0;
	apThis->ub0 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace f4m_1402c4170

// @f4 0x1402c41f0
namespace f4m_1402c41f0 {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_DTID = 0x44495444,
    CHUNK_DTGT = 0x54475444,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool FUN_1401317f0(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
};

extern const uint32_t DAT_1436e0350[4];                           // player topic chunks (NPOT NNGT NNUT NQUT)
extern const uint32_t DAT_1436e0360[4];                           // shared topic chunks (NPOS NNGS NNUS NQUS)

class TESTopic;

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool FUN_1405975e0(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool FUN_1402c0dc0(TESFile* file);                            // loads the chunks shared by the conversation actions

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionPlayerDialogue)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual bool Load(TESFile* file);                             // slot 1

    uint32_t m_dialogueTarget;      // 90 DTGT (DTID before form version 0x42)
    TESTopic* m_playerTopics[4];    // 98
    TESTopic* m_sharedTopics[4];    // b8
};

// src: RTTI (vtable slot 1 of BGSSceneActionPlayerDialogue)
bool BGSSceneActionPlayerDialogue::Load(TESFile* file)
{
    bool result = FUN_1405975e0(file);
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        bool handled = false;
        const ChunkID chunk = file->FUN_1401316e0();
        for (uint32_t i = 0; !handled && i < 4; ++i) {
            if (chunk == DAT_1436e0350[i]) {
                uint32_t formID = 0;
                file->FUN_1401317f0(&formID, 4);
                m_playerTopics[i] = (TESTopic*)(uintptr_t)formID;
                handled = true;
            } else if (chunk == DAT_1436e0360[i]) {
                uint32_t formID = 0;
                file->FUN_1401317f0(&formID, 4);
                m_sharedTopics[i] = (TESTopic*)(uintptr_t)formID;
                handled = true;
            }
        }
        if (!handled && !FUN_1402c0dc0(file)) {
            switch (chunk) {
            case CHUNK_DTID:
                if (file->m_formVersion < 0x42) {
                    uint32_t target;
                    result = file->FUN_1401317f0(&target, 4);
                    m_dialogueTarget = target;
                }
                break;
            case CHUNK_DTGT: {
                uint32_t target;
                result = file->FUN_1401317f0(&target, 4);
                m_dialogueTarget = target;
                break;
            }
            case CHUNK_ANAM:
                done = true;
                break;
            default:
                done = true;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1402c41f0

// @f4 0x1402c4380
namespace f4m_1402c4380 {
class TESFile;
class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

TESForm* FUN_140152c90(uint32_t formID);                          // looks a form up by its form ID

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

class TESTopic : public TESForm
{
public:
    void FUN_1402c26e0(BGSScene* scene);                          // registers the scene with the topic

    uint8_t pad20[0x40 - 0x20];
    TESQuest* m_ownerQuest;     // 40
};

class BGSKeyword : public TESForm
{
};

template <class T>
inline bool FixupForm(T*& form, BGSScene* scene)
{
    uint32_t formID = (uint32_t)(uintptr_t)form;
    if (formID && scene) {
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        form = dynamic_cast<T*>(FUN_140152c90(formID));
        return form != 0;
    }
    return true;
}
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    void FUN_1402c0fd0(BGSScene* scene);                          // BGSSceneActionConversationBase::InitItem (slot 2), called directly

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionPlayerDialogue)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint32_t m_dialogueTarget;      // 90
    TESTopic* m_playerTopics[4];    // 98
    BGSKeyword* m_playerKeywords[4]; // b8
};

// src: RTTI (vtable slot 2 of BGSSceneActionPlayerDialogue)
void BGSSceneActionPlayerDialogue::InitItem(BGSScene* scene)
{
    FUN_1402c0fd0(scene);
    for (uint32_t i = 0; i < 4; ++i) {
        if (FixupForm(m_playerTopics[i], scene) && m_playerTopics[i]) {
            m_playerTopics[i]->m_ownerQuest = scene->m_parentQuest;
            m_playerTopics[i]->FUN_1402c26e0(scene);
        }
        FixupForm(m_playerKeywords[i], scene);
    }
}
}   // namespace f4m_1402c4380

// @f4 0x1402c44a0
namespace f4m_1402c44a0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x90];
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

void FUN_1402c1180();

void FUN_1402c44a0(Object* apThis, Arg1* apArg1)
{
	FUN_1402c1180();
	apThis->u90 = apArg1->u90;
	apThis->u98 = apArg1->u98;
	apThis->ub8 = apArg1->ub8;
	apThis->ua0 = apArg1->ua0;
	apThis->uc0 = apArg1->uc0;
	apThis->ua8 = apArg1->ua8;
	apThis->uc8 = apArg1->uc8;
	apThis->ub0 = apArg1->ub0;
	unsigned __int64 v0 = apArg1->ud0;
	apThis->ud0 = v0;
}
}   // namespace f4m_1402c44a0

// @f4 0x1402c4660
namespace f4m_1402c4660 {
class BGSSceneActionPlayerDialogue;

unsigned int FUN_1402c4660(const BGSSceneActionPlayerDialogue*)
{
    return 0x3u;
}
}   // namespace f4m_1402c4660

// @f4 0x1402c4670
namespace f4m_1402c4670 {
struct Type_145aa4388;
struct Object;

struct Type_145aa4388
{
	char pad00[0xd3c];
	unsigned int ud3c;
};

struct Object
{
	char pad00[0xe0];
	unsigned int ue0;
};

extern Type_145aa4388* DAT_145aa4388;

void FUN_1402c4670(Object* apThis)
{
	Type_145aa4388* v0 = DAT_145aa4388;
	apThis->ue0 = DAT_145aa4388->ud3c;
}
}   // namespace f4m_1402c4670
