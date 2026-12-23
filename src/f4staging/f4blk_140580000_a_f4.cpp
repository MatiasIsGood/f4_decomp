// src/f4staging/f4blk_140580000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14058a560
namespace f4m_14058a560 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SceneArray {
    SceneArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A list of conditions.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    void* head;
};
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) char DAT_146a8c000[0x9c0];
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};
// A handle to an object.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct SceneHandle {
    SceneHandle() : handle(0) {}
    SceneHandle(const SceneHandle& other) : handle(other.handle) {}
    SceneHandle& operator=(const SceneHandle& other) { handle = other.handle; return *this; }
    uint32_t handle;
};
// A set of flag bits.  src: PC_PDB_2019 (class name); layout src: reasoned (one value of type T)
template <class T, class Owner>
class NiTFlags {
public:
    NiTFlags() : m_uFlags(0) {}
    T m_uFlags;
};
// The empty handle.  src: reasoned
extern const SceneHandle DAT_1438cce04;

// A scene.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESQuest;
class BGSScene;
class BGSScene : public TESForm, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSScene();
    virtual ~BGSScene();

    NiTFlags<uint32_t, BGSScene> m_uFlags;  // +28
    SceneArray PhasesA;  // +30
    SceneArray ActorsA;  // +48
    SceneArray ActorFlagsA;  // +60
    SceneArray ActorProgressionFlagsA;  // +78
    SceneArray ActionsA;  // +90
    TESQuest* pParentQuest;         // +A8
    BGSScene* pTemplateScene;        // +B0
    uint32_t uiFlags;     // +B8
    TESCondition RepeatConditions; // +C0
    uint32_t iSpeakerID;      // +C8
    uint32_t iCurrentActivePhase;      // +CC
    uint32_t iStartPhase;      // +D0
    float fRandomSceneTimer;        // +D4
    float fMaxREFDistanceCenter;     // +D8
    SceneHandle hTargetRef;  // +DC
    bool bShouldNotRotateToTrack;         // +E0
};

// Builds an empty scene.
// src: PC_PDB_2019 0x14058a560
BGSScene::BGSScene() : pParentQuest(0), pTemplateScene(0)
{
    MemoryContextScope scope(0x32);
    uiFlags = 0;
    formType = 0x7e;
    (&m_uFlags.m_uFlags)[0] = 0;
    iSpeakerID = 0xFFFFFFFF;
    iCurrentActivePhase = 0xFFFFFFFF;
    fRandomSceneTimer = 3.402823466e+38f;
    fMaxREFDistanceCenter = 0.0f;
    iStartPhase = 0xFFFFFFFF;
    hTargetRef = DAT_1438cce04;
    bShouldNotRotateToTrack = false;
}
}   // namespace f4m_14058a560
