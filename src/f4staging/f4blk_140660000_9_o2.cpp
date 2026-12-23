// src/f4staging/f4blk_140660000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdint.h>

// @f4 0x140669050
namespace f4m_140669050 {
enum SEX { Male, Female };
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  bool IsPlaying() const;
  unsigned GetPlaybackPosition() const;
};
extern unsigned char FUN_141ac81f0(const BSSoundHandle *);
class LipSynchAnim {
public:
  unsigned iNumFrames;
  float Duration() const { return iNumFrames * (1.0f / 30.0f); }
  bool IsOldVersion() const;
  bool GetPhonemesForTime(float, float *, unsigned, SEX);
};
// src: PC_PDB_2019 bscore/bscoremath.h:141; Value is volatile unsigned int.
template<class T> class BSTAtomicValue {
public:
  operator T() const { return Value; }
  T Value;
};
struct LipResourceEntry {
  unsigned fileID[3];
  BSTAtomicValue<volatile unsigned> Ctrl; // src: PC_PDB_2019 BSResource::EntryBase +0xc
  void *pStream;
  LipResourceEntry *pNext;
  LipSynchAnim *Data;
};
struct LipResourceHandle {
  LipResourceEntry *entry;
  bool IsReady() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
class BSFixedString;
namespace FaceEmotionalIdles {
struct InstanceData { unsigned uiInstanceHandle; };
extern const BSFixedString &GetCurrentExpression(const InstanceData &);
extern bool GetValuesForState(const BSFixedString &, float *);
}
extern float DAT_143733350, DAT_143733440, DAT_143733428;
extern bool DAT_143733338;
extern bool FUN_140669840(float, float, float *, unsigned);
extern void FUN_1406696a0(float, float, float *, unsigned, bool);

namespace BSFaceGenAnimationUtils {
struct UpdateChannelsFromLipFile {
  const LipResourceHandle &hLip;
  BSSoundHandle hSound;
  float *pSpeechChannelData, *pEmotionalData;
  unsigned uiNumChannels;
  float fCurrentTime;
  const float fBlendInTime, fBlendOutTime;
  SEX eSex;
};
enum UpdateFromLipResult { Unavailable = -1, Playing, Finished };
// src: PC_PDB_2019 0x140669050
UpdateFromLipResult UpdateChannelsFromLip(UpdateChannelsFromLipFile &arData,
    float afDeltaTime, const FaceEmotionalIdles::InstanceData &arEmotionalData) {
  if (!arData.hLip.IsReady())
    return Unavailable;
  LipSynchAnim *lip = arData.hLip.entry->Data;
  float duration = lip ? lip->Duration() : 0.0f;
  float time = 0.0f, offset = 0.0f;
  if (!FUN_141ac81f0(&arData.hSound)) {
    time = arData.fCurrentTime + afDeltaTime;
  } else if (arData.hSound.IsPlaying()) {
    offset = lip && lip->IsOldVersion() ? DAT_143733350 : 0.0f;
    time = arData.hSound.GetPlaybackPosition() * 0.001f + offset;
    if (arData.fCurrentTime >= time)
      time = arData.fCurrentTime + afDeltaTime;
  }
  float blendIn = lip && lip->IsOldVersion() ? DAT_143733440 : arData.fBlendInTime;
  UpdateFromLipResult result;
  if (lip && !(time >= duration - 1.0f / 30.0f)) {
    if (time > lip->Duration() - arData.fBlendOutTime &&
        lip->Duration() > arData.fBlendOutTime + blendIn) {
      lip->GetPhonemesForTime(time, arData.pSpeechChannelData, arData.uiNumChannels, arData.eSex);
      float elapsed = time - (lip->Duration() - arData.fBlendOutTime);
      bool active = FUN_140669840(arData.fBlendOutTime, elapsed, arData.pSpeechChannelData, arData.uiNumChannels);
      if (arData.pEmotionalData && DAT_143733338) {
        float stateData[54];
        if (!lip->IsOldVersion() && arEmotionalData.uiInstanceHandle != ~0u &&
            FaceEmotionalIdles::GetValuesForState(FaceEmotionalIdles::GetCurrentExpression(arEmotionalData), stateData))
          memcpy_s(arData.pEmotionalData, sizeof(stateData), stateData, sizeof(stateData));
        float weight = elapsed / arData.fBlendOutTime;
        for (unsigned i = 0; i < arData.uiNumChannels; ++i)
          arData.pEmotionalData[i] *= weight;
      }
      result = static_cast<unsigned char>(active) ? Playing : Finished;
    } else {
      unsigned active = lip->GetPhonemesForTime(time, arData.pSpeechChannelData, arData.uiNumChannels, arData.eSex);
      if (!(time >= blendIn + offset) && lip->Duration() > blendIn + arData.fBlendOutTime) {
        float elapsed = time - offset;
        float weight = elapsed / blendIn;
        float lips = elapsed / DAT_143733428;
        if (lips > 1.0f) lips = 1.0f;
        else if (!(lips >= 0.0f)) lips = 0.0f;
        FUN_1406696a0(weight, lips, arData.pSpeechChannelData, arData.uiNumChannels, lip->IsOldVersion());
        if (arData.pEmotionalData && DAT_143733338) {
          float emotional = 1.0f - weight;
          for (unsigned i = 0; i < arData.uiNumChannels; ++i)
            arData.pEmotionalData[i] *= emotional;
        }
      } else if (arData.pEmotionalData && DAT_143733338)
        memset(arData.pEmotionalData, 0, arData.uiNumChannels * sizeof(float));
      result = static_cast<unsigned char>(active) ? Playing : Finished;
    }
  } else {
    memset(arData.pSpeechChannelData, 0, arData.uiNumChannels * sizeof(float));
    result = time - afDeltaTime > duration ? Finished : Playing;
  }
  arData.fCurrentTime = time;
  return result;
}
}
}   // namespace f4m_140669050

// @f4 0x140669490
namespace f4m_140669490 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140669490(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140669490

// @f4 0x1406694c0
namespace f4m_1406694c0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406694c0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406694c0

// @f4 0x140669660
namespace f4m_140669660 {
extern float DAT_143733008;   // the blend speed that goes with fBlendInTimeAtStartOfLine

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlendInTimeAtStartOfLine)
void OnBlendInTimeChanged(const Setting& setting)
{
    const float time = setting.Float();
    if (time > 0.001f)
        DAT_143733008 = 1.0f / time;
    else
        DAT_143733008 = 0.0f;
}
}   // namespace f4m_140669660

// @f4 0x1406696a0
namespace f4m_1406696a0 {
// FUN_1406696a0: 287 bytes.
// Real name (PC_PDB_2019): `anonymous namespace'::BlendInLipFile
// Declaration: void `anonymous namespace'::BlendInLipFile(float afWeight, float afWeightLips, float* apModify, unsigned int auiNumValues, bool abGenerated)
// Original source file: Shared/FaceGen/BSFaceGenAnimationData.cpp
// Tag it: // src: PC_PDB_2019 0x1406696a0
// Read it with `python3 f4check.py --disasm 0x1406696a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1406696a0

namespace {
typedef struct {
    unsigned char generated;
    unsigned char pad[15];
} LipEntry;
}

extern "C" const LipEntry DAT_145a00f08[];

namespace {
void BlendInLipFile(float afWeight, float afWeightLips, float* apModify,
                    unsigned int auiNumValues, bool abGenerated)
{
    unsigned int i = 0;
    for (; i < auiNumValues; ++i) {
        apModify[i] *= (abGenerated && !DAT_145a00f08[i].generated) ? afWeightLips : afWeight;
    }
}
}
}   // namespace f4m_1406696a0

// @f4 0x140669930
namespace f4m_140669930 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140669930(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140669930

// @f4 0x1406699b0
namespace f4m_1406699b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406699b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406699b0

// @f4 0x140669a60
namespace f4m_140669a60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140669a60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140669a60

// @f4 0x140669a80
namespace f4m_140669a80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140669a80(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140669a80

// @f4 0x140669ad0
namespace f4m_140669ad0 {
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

bool FUN_140669ad0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140669ad0

// @f4 0x140669b20
namespace f4m_140669b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140669b20(ManagedObject* const& object)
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
}   // namespace f4m_140669b20

// @f4 0x140669ba0
namespace f4m_140669ba0 {
class TESForm;
class FormEntryArray;

struct FormEntry140669ba0 {
    TESForm* form;
};

struct FormTypeCollector140669ba0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140669ba0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140669ba0(FormTypeCollector140669ba0* collector, const FormEntry140669ba0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140669ba0

// @f4 0x140669be0
namespace f4m_140669be0 {
// The item appended by the shared array-append routine.
struct AppendedItem;

// Appends an item to a dynamic array; the second argument is the source item.
extern "C" void FUN_1400115b0(void* array, const AppendedItem* item);

struct OwnerHolder {
    void* array;          // +0x00
};

struct OwnerRoot {
    OwnerHolder* holder;  // +0x00
};

// src: reasoned name -- forwards an item to the array held by a nested owner.
int AppendViaOwner(OwnerRoot* root, const AppendedItem* item) {
    FUN_1400115b0(root->holder->array, item);
    return 1;
}
}   // namespace f4m_140669be0

// @f4 0x140669c20
namespace f4m_140669c20 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140669c20(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140669c20

// @f4 0x140669c90
namespace f4m_140669c90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406685f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140669c90(void* object, uint32_t flags)
{
    FUN_1406685f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140669c90

// @f4 0x140669cf0
namespace f4m_140669cf0 {
struct NiRTTI;
extern const NiRTTI DAT_1459de7c0;

class BSFaceGenAnimationData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenAnimationData::GetRTTI() const
{
    return &DAT_1459de7c0;
}
}   // namespace f4m_140669cf0

// @f4 0x140669d00
namespace f4m_140669d00 {
bool FUN_140669d00(const int* value)
{
    return *value != -1;
}
}   // namespace f4m_140669d00

// @f4 0x140669d10
namespace f4m_140669d10 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x34F0.
uint8_t FUN_140669d10(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x34F0);
}
}   // namespace f4m_140669d10

// @f4 0x140669d20
namespace f4m_140669d20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140669d20(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140669d20

// @f4 0x140669d30
namespace f4m_140669d30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140669d30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140669d30

// @f4 0x140669d80
namespace f4m_140669d80 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140669d80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140669d80

// @f4 0x140669dd0
namespace f4m_140669dd0 {
extern const void* const DAT_142cea548[];
extern uint8_t* FUN_14292de40(uint8_t*, const void* path);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSResourceFaceGenBinaryFile(uint8_t* fields, const void* path) {
    FUN_14292de40(fields, path);
    *reinterpret_cast<const void* const**>(fields) = DAT_142cea548;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    return fields;
}
}   // namespace f4m_140669dd0
