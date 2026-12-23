// src/f4staging/f4blk_1402c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1402c7000
namespace f4m_1402c7000 {
// BGSSceneActionRadio::Load - chunk loader (virtual slot 1). src: PDB 1.10.155
struct TESFile;
class BGSSceneActionRadio;

extern "C" {
bool FUN_1405975e0(void* self, TESFile* file);
void FUN_140131730(TESFile* file);
int FUN_1401316e0(TESFile* file);
bool FUN_1401317f0(TESFile* file, void* buffer, unsigned int size);
}

static bool hasMore(bool ok, BGSSceneActionRadio* self)
{
	return ok && (self == self);
}

class BGSSceneActionRadio
{
public:
	bool FUN_1402c7000(TESFile* file);

	void* vtable;
	unsigned int unk08;
	unsigned int unk0C;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long pTopic;
	unsigned long long pSound;
	unsigned long long pOutputModel;
	unsigned long long pSubtypeKeyword;
};

bool BGSSceneActionRadio::FUN_1402c7000(TESFile* file)
{
	bool ok = FUN_1405975e0(this, file);
	unsigned int sharedValue;
	unsigned int soundValue;
	unsigned int outputValue;
	while (hasMore(ok, this))
	{
		FUN_140131730(file);
		switch (FUN_1401316e0(file))
		{
		case 'ATAD':
			sharedValue = 0;
			ok = FUN_1401317f0(file, &sharedValue, 4);
			pTopic = sharedValue;
			break;
		case 'CNEV':
			sharedValue = 0;
			FUN_1401317f0(file, &sharedValue, 4);
			pSubtypeKeyword = sharedValue;
			break;
		case 'DITH':
			ok = FUN_1401317f0(file, &soundValue, 4);
			pSound = soundValue;
			break;
		case 'MANA':
			goto done;
		case 'XAMD':
			ok = FUN_1401317f0(file, &outputValue, 4);
			pOutputModel = outputValue;
			break;
		default:
			break;
		}
	}
done:
	return ok;
}
}   // namespace f4m_1402c7000

// @f4 0x1402c7110
namespace f4m_1402c7110 {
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

class BGSSoundOutput : public TESForm
{
};

class BGSSoundDescriptorForm : public TESForm
{
};

template <class T>
__forceinline bool FixupForm(T*& form, BGSScene* scene, uint32_t& formID)
{
    formID = (uint32_t)(uintptr_t)form;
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

    void FUN_140597710(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionRadio)
class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    TESTopic* m_topic;                      // 20 DATA
    BGSSoundDescriptorForm* m_sound;        // 28 HTID
    BGSSoundOutput* m_soundOutput;          // 30 DMAX
    BGSKeyword* m_keyword;                  // 38 VENC
};

// src: RTTI (vtable slot 2 of BGSSceneActionRadio)
void BGSSceneActionRadio::InitItem(BGSScene* scene)
{
    uint32_t topicID;
    uint32_t soundID;
    uint32_t outputID;
    uint32_t keywordID;
    FUN_140597710(scene);
    if (FixupForm(m_topic, scene, topicID) && m_topic) {
        m_topic->m_ownerQuest = scene->m_parentQuest;
        m_topic->FUN_1402c26e0(scene);
    }
    FixupForm(m_sound, scene, soundID);
    FixupForm(m_soundOutput, scene, outputID);
    FixupForm(m_keyword, scene, keywordID);
}
}   // namespace f4m_1402c7110

// @f4 0x1402c72a0
namespace f4m_1402c72a0 {
class TESTopic;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSKeyword;

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    void FUN_140597760(const BGSSceneAction& source);

    uint32_t actorID;
    uint16_t startPhase;
    uint16_t endPhase;
    uint32_t flags;
    uint8_t status;
    uint32_t uniqueID;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
    void FUN_1402c72a0(const BGSSceneActionRadio& source);

    TESTopic* topic;
    BGSSoundDescriptorForm* sound;
    BGSSoundOutput* outputModel;
    BGSKeyword* subtypeKeyword;
};

// RTTI: BGSSceneActionRadio, slot 5 (Copy).
void BGSSceneActionRadio::FUN_1402c72a0(const BGSSceneActionRadio& source)
{
    BGSSceneAction::FUN_140597760(source);
    topic = source.topic;
    sound = source.sound;
    outputModel = source.outputModel;
    subtypeKeyword = source.subtypeKeyword;
}
}   // namespace f4m_1402c72a0

// @f4 0x1402c72f0
namespace f4m_1402c72f0 {
class BGSSceneActionRadio;

unsigned int FUN_1402c72f0(const BGSSceneActionRadio*)
{
    return 0x6u;
}
}   // namespace f4m_1402c72f0

// @f4 0x1402c7300
namespace f4m_1402c7300 {
class Actor;
class BGSKeyword;
class BGSSoundDescriptorForm;
class BGSScene;
class BGSSoundOutput;
class ExtraDataList;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};
class BSHandleRefObject : public NiRefObject {
public:
    void release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 1023))
            DeleteThis();
    }
};
struct RefMethods {
    void* preceding[192];
    bool (*IsDead)(TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  bool IsDead(bool check) { return (*reinterpret_cast<RefMethods **>(this))->IsDead(this, check); }
  bool TestFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class BGSScene : public TESForm {
public:
  char sceneData[0xa8 - 0x20];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(ObjectHandle &h) throw();
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &h, NiPointer<T> &out) throw() {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(ObjectHandle &h) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class BGSSceneAction {
public:
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *) throw();
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID : 30;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
  virtual void StartAction(BGSScene *) throw(); // Q14: nonthrowing radio action override
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
class BGSStoryTeller;
class TESTopicInfo : public TESForm { public: TESTopic* pParentTopic; };
class BSSoundHandle {
public:
    BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
    unsigned iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
class DialogueItem {
public:
    struct Responses : BSTArrayHeapAllocator, BSTArrayBase {} lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned CurrentResponse;
    bool bEndResponse, bCanSkip, bSubtitle;
    DialogueItem();
    ~DialogueItem();
};
extern unsigned DAT_145aa4390;
extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern BGSStoryTeller* DAT_1458d0778;
extern bool FUN_140cc28b0(class TESObjectREFR & arTransmitterRef);
extern class TESTopicInfo * FUN_1407fa8e0(BGSStoryTeller *self, int aeType, int aeSubtype, class TESObjectREFR * apActor, class TESObjectREFR * apTarget, class TESTopic * apPrevTopic, class BGSDialogueBranch * apBranch, class BGSKeyword * apKeyword);
extern bool FUN_14061a310(TESTopic *self, class DialogueItem & arOutItem, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, class TESTopicInfo * apInfo, class TESTopic * apPreviousTopic, void * apConversationList);
extern void FUN_140ca0c40(DialogueItem *self, int aeScript, bool abMenuWaiting);
extern void FUN_140ca0cc0(DialogueItem *self);
extern class BGSSoundOutput const * FUN_14082fe80();
extern class BGSSoundCategory * FUN_14082fc50();
extern void FUN_1403f8220(TESObjectREFR *self, bool aForce);
extern bool FUN_1403ee470(TESObjectREFR *self, class BSSoundHandle & arOutHandle, class TESTopic * apTopic, class Actor * apTarget, class BGSSoundOutput const * apOutputModel, class BGSSoundCategory const * apCategory);
extern void FUN_140eb9f10(PlayerCharacter *self, class BGSSoundDescriptorForm & apSound, class BGSSoundOutput const * apOutputModel, class BGSSoundCategory const * apCategory);
extern unsigned int FUN_140cc1e00(unsigned int auiSceneID, class TESObjectREFR & arTransmitterRef, class BGSSoundDescriptorForm & arSound, float afDurationRemaining);
extern void FUN_1400940e0(ExtraDataList *self, unsigned int aSoundID);
// src: PC_PDB_2019 0x1402c7300
void BGSSceneActionRadio::StartAction(BGSScene* apParentScene) throw() {
    bActive = true;
    iFlags &= ~0x4000u;
    fFailTimer = 0.0f;
    ObjectHandle hquestRef = apParentScene->pParentQuest->GetAliasedRef(iActorID);
    NiPointer<TESObjectREFR> spref(hquestRef);
    TESObjectREFR* ref = spref.ptr;
    bool listening = hquestRef.value == DAT_145aa4390 || (ref && FUN_140cc28b0(*ref));
    if (listening) apParentScene->uiFlags |= 128;
    else apParentScene->uiFlags &= ~128u;
    TESTopic* topic = pTopic;
    TESTopicInfo* info = 0;
    if (TestFlag(10)) {
        info = FUN_1407fa8e0(DAT_1458d0778, 0, pSubtypeKeyword ? 0 : 2, ref, DAT_145aa4388, 0, 0, pSubtypeKeyword);
        topic = info ? info->pParentTopic : 0;
        bSoundDone = true;
    }
    pCurrentTopic = topic;
    if (!listening) {
        if (topic && ref) {
            DialogueItem item;
            if (FUN_14061a310(topic, item, ref, DAT_145aa4388, info, 0, 0)) {
                FUN_140ca0c40(&item, 0, false);
                FUN_140ca0cc0(&item);
                FUN_140ca0c40(&item, 1, false);
            }
        }
        bSoundDone = true;
        EndAction(apParentScene);
        return;
    }
    const BGSSoundOutput* output = pOutputModel ? pOutputModel : FUN_14082fe80();
    BGSSoundCategory* category = FUN_14082fc50();
    if (ref) {
        if (!ref->IsDead(true) && !ref->TestFormFlag(11) && !ref->TestFormFlag(5)) {
            FUN_1403f8220(ref, false);
            if (topic) {
                bSoundDone = true;
                if (ref == DAT_1459d6fd0) {
                    BSSoundHandle handle;
                    if (FUN_1403ee470(DAT_145aa4388, handle, topic, DAT_145aa4388, output, category))
                        iFlags |= 0x4000;
                    else EndAction(apParentScene);
                } else if (FUN_140cc28b0(*ref)) {
                    BSSoundHandle hunused;
                    if (!FUN_1403ee470(ref, hunused, topic, DAT_145aa4388, pOutputModel, 0))
                        EndAction(apParentScene);
                }
            }
            if (pSound) {
                bSoundDone = false;
                if (ref == DAT_1459d6fd0)
                    FUN_140eb9f10(DAT_145aa4388, *pSound, output, category);
                else
                    uiSoundID = FUN_140cc1e00(apParentScene->iFormID, *ref, *pSound, 0.0f);
                FUN_1400940e0(ref->spExtraList, uiSoundID);
            }
            if (!pSound && !pTopic) EndAction(apParentScene);
        } else {
            if (topic) {
                DialogueItem item;
                if (FUN_14061a310(topic, item, ref, DAT_145aa4388, info, 0, 0)) {
                    FUN_140ca0c40(&item, 0, false);
                    FUN_140ca0cc0(&item);
                    FUN_140ca0c40(&item, 1, false);
                }
            }
            bSoundDone = true;
            EndAction(apParentScene);
        }
    } else {
        EndAction(apParentScene);
    }
}
}   // namespace f4m_1402c7300

// @f4 0x1402c7ad0
namespace f4m_1402c7ad0 {
// src: RTTI
class BGSSoundDescriptorForm : public TESForm
{
public:
    virtual ~BGSSoundDescriptorForm();
};

// src: RTTI
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

struct File_1402c7ad0
{
    bool FUN_140d06bc0(uint32_t* value) throw();
};

TESForm* FUN_140152c90(uint32_t formId) throw();
void FUN_140d06e20(File_1402c7ad0* file, void* data, uint32_t size, uint32_t count) throw();

static inline TESForm* ReadForm_1402c7ad0(File_1402c7ad0* file)
{
    uint32_t formId = 0;
    file->FUN_140d06bc0(&formId);
    return FUN_140152c90(formId);
}

class SceneActionRadio_1402c7ad0
{
public:
    void FUN_1402c7ad0(void* arg, File_1402c7ad0* file);
    void FUN_1405977c0(void* arg, File_1402c7ad0* file);

    char pad[0x40];
    BGSSoundDescriptorForm* sound;  // 0x40
    uint32_t value48;               // 0x48
    uint32_t value4c;               // 0x4c
    uint8_t value50;                // 0x50
    TESTopic* topic;                // 0x58
};

void SceneActionRadio_1402c7ad0::FUN_1402c7ad0(void* arg, File_1402c7ad0* file)
{
    sound = dynamic_cast<BGSSoundDescriptorForm*>(ReadForm_1402c7ad0(file));
    FUN_140d06e20(file, &value48, 4, 4);
    FUN_140d06e20(file, &value50, 1, 1);
    FUN_140d06e20(file, &value4c, 4, 4);
    topic = dynamic_cast<TESTopic*>(ReadForm_1402c7ad0(file));
    FUN_1405977c0(arg, file);
}
}   // namespace f4m_1402c7ad0

// @f4 0x1402c7bd0
namespace f4m_1402c7bd0 {
class TESForm;
class TESTopic;
class BGSSoundDescriptorForm;

// stand-in: BGSSaveFormBuffer (the save game write buffer)
class BGSSaveFormBuffer
{
public:
    virtual ~BGSSaveFormBuffer();

    void FUN_140d09aa0(const TESForm* form, uint32_t flags);      // writes a form ID
    void FUN_140d0a110(uint32_t size);                            // grows the buffer to size bytes

    template <class T>
    void Write(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            FUN_140d0a110(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    void FUN_140597830(BGSSaveFormBuffer* buffer);                // BGSSceneAction::SaveGame (slot 12), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionRadio)
class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer);             // slot 12

    uint8_t pad20[0x40 - 0x20];
    BGSSoundDescriptorForm* m_sound;    // 40
    float m_volume;                     // 48
    uint32_t m_soundID;                 // 4c
    bool m_playing;                     // 50
    TESTopic* m_currentTopic;           // 58
};

// src: reasoned name (vtable slot 12 of BGSSceneActionRadio: writes the running radio state to the save game)
void BGSSceneActionRadio::SaveGame(BGSSaveFormBuffer* buffer)
{
    buffer->FUN_140d09aa0((const TESForm*)m_sound, 0);
    buffer->Write(m_volume);
    buffer->Write(m_playing);
    buffer->Write(m_soundID);
    buffer->FUN_140d09aa0((const TESForm*)m_currentTopic, 0);
    FUN_140597830(buffer);
}
}   // namespace f4m_1402c7bd0

// @f4 0x1402c7cb0
namespace f4m_1402c7cb0 {
// src: reasoned name
struct Tracker {
    char unknown000[0x10];
    uint32_t flags;
    char unknown014[0x2c];
    void* target;
    float distance;
    int32_t index;
    bool active;
    char unknown051[7];
    void* other;
    uint32_t count;

    void FUN_1402c7cb0();
};

void FUN_1405978d0(Tracker* tracker);

// Forgets the target, then finishes the reset.
void Tracker::FUN_1402c7cb0()
{
    flags &= ~0x4000u;
    active = false;
    target = 0;
    other = 0;
    count = 0;
    distance = -1.0f;
    index = -1;
    FUN_1405978d0(this);
}
}   // namespace f4m_1402c7cb0

// @f4 0x1402c7d70
namespace f4m_1402c7d70 {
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
int FUN_1402c7d70(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c7d70

// @f4 0x1402c7da0
namespace f4m_1402c7da0 {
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
int FUN_1402c7da0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c7da0

// @f4 0x1402c7de0
namespace f4m_1402c7de0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c7de0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1402c7de0

// @f4 0x1402c7e10
namespace f4m_1402c7e10 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c7e10(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1402c7e10

// @f4 0x1402c7e40
namespace f4m_1402c7e40 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c7e40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c7e40

// @f4 0x1402c7ec0
namespace f4m_1402c7ec0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c7ec0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c7ec0

// @f4 0x1402c7f50
namespace f4m_1402c7f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c7f50(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c7f50

// @f4 0x1402c7fa0
namespace f4m_1402c7fa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c7fa0(ManagedObject* const& object)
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
}   // namespace f4m_1402c7fa0
