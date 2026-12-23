// src/f4staging/f4blk_140100000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x14010f010
namespace f4m_14010f010 {
class TESForm;
struct FormDispatch {
    void *baseSlots[41];
    void (*initialize)(TESForm *, bool);
    void *formSlots[17];
    bool (*setEditorID)(TESForm *, const char *);
    void *idSlots[5];
    void (*setFormID)(TESForm *, uint32_t, bool);
};
class TESForm {
  public:
    virtual ~TESForm();
    void *sourceFiles;
    uint32_t flags, id;
    uint16_t revision;
    uint8_t formType;
    FormDispatch *dispatch() { return *reinterpret_cast<FormDispatch **>(this); }
    void SetID(uint32_t id) { dispatch()->setFormID(this, id, true); }
    void SetEditorID(const char *name) { dispatch()->setEditorID(this, name); }
    void Initialize() { dispatch()->initialize(this, false); }
};
struct Model;
struct ModelDispatch {
    void *baseSlots[7];
    const char *(*getPath)(Model *);
    void (*setPath)(Model *, const char *);
};
struct Model {
    ModelDispatch *methods;
    const char *Path() { return methods->getPath(this); }
    void Set(const char *path) { methods->setPath(this, path); }
};
template <class T> struct FormArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
    T *data() const { return static_cast<T *>(heap.data); }
    T *begin() const { return base.size == 0 ? 0 : data(); }
    T *end() const { return base.size == 0 ? 0 : data() + base.size; }
    uint32_t IndexOf(const T& value) const {
        uint32_t found = ~0u;
        for (uint32_t i = 0; i < base.size && found == ~0u; ++i)
            if (data()[i] == value) found = i;
        return found;
    }
};
static_assert(sizeof(TESForm) == 0x20, "Form layout");
struct DataHandler {
    uint8_t formLists[0x758];
    FormArray<TESForm *> worlds;
};
struct NamedFormTable {
    uint8_t metadata[0x20];
    void *entries;
};
struct NamedFormMap {
    void *dispatch;
    NamedFormTable table;
};
struct StoryTree {
    void *state[2];
    TESForm *root;
};
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct AllocationContext {
    int32_t previous;
    void Enter() {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = 98;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};
extern uint8_t DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(void *, int32_t *);
void *FUN_141b0efd0(void *, size_t, uint32_t, bool);
inline void *Allocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}
TESForm *FUN_140152c90(uint32_t);
void FUN_14010e850(DataHandler *, TESForm *);
void *FUN_14006b1f0();
void FUN_14069b460(void *);
void FUN_14069b220();
extern void *DAT_1459d9850;
void FUN_1404a1e10(void *);
void FUN_1401b2e60(void *, const char *);
void FUN_140121ae0(FormArray<TESForm *> *, uint32_t, TESForm *);
void FUN_14012b900(FormArray<TESForm *> *, uint32_t, uint32_t);
extern uint8_t DAT_1458d4138;
extern NamedFormMap *DAT_1458d36d0;
void FUN_141b109b0(void *);
void FUN_141b10c00(void *);
void FUN_14012c7c0(NamedFormMap *, const char *, TESForm *);
extern void *DAT_145aa4388;
void FUN_140e99470(void *);
void *FUN_140128cb0();
void FUN_1406514a0(void *, unsigned, bool);
void FUN_14048d9f0(TESForm *);
void FUN_140398c40(TESForm *);
void FUN_140399c00(TESForm *);
void FUN_140399b90(TESForm *);
void FUN_14039b510(TESForm *);
void FUN_14039b5b0(TESForm *);
void FUN_1404ac860();
void FUN_14055f7a0();
void FUN_1404c4020();
void FUN_140373020();
const char **FUN_141b41d40(const char **, const char *);
void FUN_141b41e60(const char **);
void FUN_141b10830(uint32_t *, const char *, unsigned);
bool FUN_140122a90(void *, void *, uint32_t, const char **, TESForm **, bool *);
void FUN_14012b4e0(void *);
void FUN_14072aa00(void *);
void FUN_1407f1d80(TESForm *);
void FUN_141b10fd0(BSTArrayHeapAllocator *);
void FUN_141b10d00(BSTArrayBase *);
void FUN_140072bc0();
struct Initializer {
    void **methods;
    void Initialize() { reinterpret_cast<void (*)(Initializer *)>(methods[7])(this); }
};
Initializer *FUN_14006b2a0();
Initializer *FUN_14012adf0();
Initializer *FUN_14012ad40();
extern StoryTree *DAT_1458d32f8;
extern FormArray<TESForm *> *DAT_1458e2e78;
extern DataHandler *DAT_1458cf080;
class BGSExplosion : public TESForm {};
class BGSKeyword : public TESForm {};
class TESEyes : public TESForm {};
class TESNPC : public TESForm {};
class TESObjectACTI : public TESForm {};
class TESObjectDOOR : public TESForm {};
class TESObjectMISC : public TESForm {};
class TESObjectSTAT : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TESWaterForm : public TESForm {};
class TESWorldSpace : public TESForm {};
TESForm *FUN_140151e30(void *);
TESForm *FUN_1402ed140(void *);
TESForm *FUN_140327b50(void *);
TESForm *FUN_140338cb0(void *);
TESForm *FUN_14033ae70(void *);
TESForm *FUN_140344340(void *);
TESForm *FUN_140346350(void *);
TESForm *FUN_14034aec0(void *);
TESForm *FUN_140398880(void *);
TESForm *FUN_1403995e0(void *);
TESForm *FUN_14039a090(void *);
TESForm *FUN_140489ba0(void *);
TESForm *FUN_14048c090(void *);
TESForm *FUN_1404902c0(void *);
TESForm *FUN_1404b0210(void *);
TESForm *FUN_1404b4df0(void *);
TESForm *FUN_1404def70(void *);
TESForm *FUN_140568740(void *);
TESForm *FUN_1405a3c00(void *);
TESForm *FUN_1405ae800(void *);
extern TESForm *DAT_1458d3060;
extern TESForm *DAT_1458d3068;
extern TESForm *DAT_1459d6ee8;
extern TESForm *DAT_1459d6ef0;
extern TESForm *DAT_1459d6ef8;
extern TESForm *DAT_1459d6f00;
extern TESForm *DAT_1459d6f08;
extern TESForm *DAT_1459d6f10;
extern TESForm *DAT_1459d6f18;
extern TESForm *DAT_1459d6f20;
extern TESForm *DAT_1459d6f28;
extern TESForm *DAT_1459d6f30;
extern TESForm *DAT_1459d6f38;
extern TESForm *DAT_1459d6f40;
extern TESForm *DAT_1459d6f48;
extern TESForm *DAT_1459d6f50;
extern TESForm *DAT_1459d6f58;
extern TESForm *DAT_1459d6f60;
extern TESForm *DAT_1459d6f68;
extern TESForm *DAT_1459d6f70;
extern TESForm *DAT_1459d6f78;
extern TESForm *DAT_1459d6f80;
extern TESForm *DAT_1459d6f88;
extern TESForm *DAT_1459d6f90;
extern TESForm *DAT_1459d6f98;
extern TESForm *DAT_1459d6fa0;
extern TESForm *DAT_1459d6fa8;
extern TESForm *DAT_1459d6fb0;
extern TESForm *DAT_1459d6fb8;
extern TESForm *DAT_1459d6fc0;
extern TESForm *DAT_1459d6fc8;
extern TESForm *DAT_1459d9690;
extern TESForm *DAT_1459dac48;
template <size_t Offset> struct FormWithModel : TESForm {
    uint8_t boundObjectData[Offset - sizeof(TESForm)];
    Model model;
};
struct GlobalValue : TESForm {
    uint8_t editorNameData[0x10];
    float value;
};
struct WeaponDefaults : TESForm {
    uint8_t weaponProperties[0x2af];
    uint8_t weaponType;
};
extern "C" const char DAT_142c57a1c[];
// TESForm base as seen by the story manager node constructors.
class TESForm_FUN_140151e30 {
  public:
    TESForm_FUN_140151e30();
    virtual ~TESForm_FUN_140151e30();
    void *sourceFiles;
    uint32_t flags, id;
    uint16_t revision;
    uint8_t formType;
};
struct Condition_FUN_14072aa00 {
    Condition_FUN_14072aa00();
    void *head;
};
struct NodeArray {
    NodeArray() {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};
// src: RTTI
class BGSStoryManagerNodeBase : public TESForm_FUN_140151e30 {
  public:
    BGSStoryManagerNodeBase() : nodeType(0) { FUN_1407f1d80(reinterpret_cast<TESForm *>(this)); }
    virtual ~BGSStoryManagerNodeBase();
    uint32_t nodeType;
    uint8_t nodeData[0x1c];
    Condition_FUN_14072aa00 conditions;
};
// src: RTTI
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
  public:
    BGSStoryManagerBranchNode() { formType = 0x74; }
    virtual ~BGSStoryManagerBranchNode();
    NodeArray children;
};
// src: creates and registers default forms including GameYear, DefaultWaterExplosion and Root.
void InitializeDefaultForms(DataHandler *handler) {
    AllocationContext context;
    DAT_1459d6ee8 = 0;
    DAT_1459d6ef0 = 0;
    DAT_1459d6f18 = 0;
    DAT_1459d6f20 = 0;
    context.Enter();
    DAT_1459d6f30 = 0;
    DAT_1459d6f40 = 0;
    DAT_1459d6f48 = 0;
    DAT_1459d6f50 = 0;
    DAT_1459d6f58 = 0;
    DAT_1459d6f38 = 0;
    DAT_1459d6f60 = 0;
    DAT_1459d6f68 = 0;
    DAT_1459d9690 = 0;
    DAT_1459dac48 = 0;
    DAT_1459d6f70 = 0;
    DAT_1459d6f78 = 0;
    DAT_1459d6f80 = 0;
    DAT_1459d6f88 = 0;
    DAT_1459d6f90 = 0;
    DAT_1459d6fc0 = 0;
    FUN_14069b460(FUN_14006b1f0());
    FUN_14069b220();
    FUN_1404a1e10(DAT_1459d9850);
    DAT_1459d6f88 = dynamic_cast<BGSExplosion *>(FUN_140152c90(0x1f5));
    if (!DAT_1459d6f88) {
        void *memory = Allocate(0x148);
        DAT_1459d6f88 = memory ? FUN_1402ed140(memory) : 0;
        DAT_1459d6f88->SetID(0x1f5);
        DAT_1459d6f88->SetEditorID("DefaultWaterExplosion");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            FUN_1401b2e60(reinterpret_cast<char *>(DAT_1459d6f88) + 0x70, "Water Explosion");
            labelContext.Leave();
        }
        DAT_1459d6f88->Initialize();
        FUN_14010e850(handler, DAT_1459d6f88);
    }
    DAT_1459d6f90 = dynamic_cast<TESObjectWEAP *>(FUN_140152c90(0x1f6));
    if (!DAT_1459d6f90) {
        void *memory = Allocate(0x300);
        DAT_1459d6f90 = memory ? FUN_14034aec0(memory) : 0;
        DAT_1459d6f90->SetID(0x1f6);
        DAT_1459d6f90->SetEditorID("GasTrap Dummy");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            FUN_1401b2e60(reinterpret_cast<char *>(DAT_1459d6f90) + 0x70, "GasTrap Dummy");
            labelContext.Leave();
        }
        DAT_1459d6f90->Initialize();
        FUN_14010e850(handler, DAT_1459d6f90);
    }
    DAT_1459dac48 = dynamic_cast<TESEyes *>(FUN_140152c90(0x1a));
    if (!DAT_1459dac48) {
        void *memory = Allocate(0x48);
        DAT_1459dac48 = memory ? FUN_1405a3c00(memory) : 0;
        DAT_1459dac48->SetID(0x1a);
        DAT_1459dac48->SetEditorID("eyeReanimate");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            FUN_1401b2e60(reinterpret_cast<char *>(DAT_1459dac48) + 0x28, "Reanimate Eyes");
            labelContext.Leave();
        }
        DAT_1459dac48->Initialize();
        FUN_14010e850(handler, DAT_1459dac48);
    }
    DAT_1459d6f78 = dynamic_cast<TESObjectACTI *>(FUN_140152c90(0x1b));
    if (!DAT_1459d6f78) {
        void *memory = Allocate(0x148);
        DAT_1459d6f78 = memory ? FUN_140327b50(memory) : 0;
        DAT_1459d6f78->SetID(0x1b);
        DAT_1459d6f78->SetEditorID("DefaultAshPile1");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            FUN_1401b2e60(reinterpret_cast<char *>(DAT_1459d6f78) + 0x70, "Ash Pile 1");
            labelContext.Leave();
        }
        DAT_1459d6f78->Initialize();
        FUN_14010e850(handler, DAT_1459d6f78);
    }
    DAT_1459d6f80 = dynamic_cast<TESObjectACTI *>(FUN_140152c90(0x22));
    if (!DAT_1459d6f80) {
        void *memory = Allocate(0x148);
        DAT_1459d6f80 = memory ? FUN_140327b50(memory) : 0;
        DAT_1459d6f80->SetID(0x22);
        DAT_1459d6f80->SetEditorID("DefaultAshPile2");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            FUN_1401b2e60(reinterpret_cast<char *>(DAT_1459d6f80) + 0x70, "Ash Pile 2");
            labelContext.Leave();
        }
        DAT_1459d6f80->Initialize();
        FUN_14010e850(handler, DAT_1459d6f80);
    }
    DAT_1459d9690 = dynamic_cast<TESWaterForm *>(FUN_140152c90(0x18));
    if (!DAT_1459d9690) {
        void *memory = Allocate(0x228);
        DAT_1459d9690 = memory ? FUN_140489ba0(memory) : 0;
        DAT_1459d9690->SetID(0x18);
        DAT_1459d9690->SetEditorID("DefaultWater");
        DAT_1459d9690->Initialize();
        FUN_14010e850(handler, DAT_1459d9690);
    }
    DAT_1459d6f68 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x12));
    if (!DAT_1459d6f68) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f68 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f68->SetID(0x12);
        DAT_1459d6f68->SetEditorID("HorseMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f68)->model.Set("Marker_Horse.nif");
        DAT_1459d6f68->Initialize();
        FUN_14010e850(handler, DAT_1459d6f68);
    }
    DAT_1459d6f60 = dynamic_cast<TESObjectMISC *>(FUN_140152c90(0xa));
    if (!DAT_1459d6f60) {
        void *memory = Allocate(0x168);
        DAT_1459d6f60 = memory ? FUN_140344340(memory) : 0;
        DAT_1459d6f60->SetID(0xa);
        DAT_1459d6f60->SetEditorID("BobbyPin");
        DAT_1459d6f60->Initialize();
        FUN_14010e850(handler, DAT_1459d6f60);
    }
    DAT_1459d6ee8 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(1));
    if (!DAT_1459d6ee8) {
        void *memory = Allocate(0xe8);
        DAT_1459d6ee8 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6ee8->SetID(1);
        DAT_1459d6ee8->SetEditorID("DoorMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6ee8)->model.Set("MarkerTeleport.nif");
        DAT_1459d6ee8->Initialize();
        DAT_1459d6ee8->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6ee8);
    }
    TESForm *defaultWorld = dynamic_cast<TESWorldSpace *>(FUN_140152c90(0x3c));
    if (!defaultWorld) {
        void *memory = Allocate(0x2d0);
        TESForm *form = memory ? FUN_1404902c0(memory) : 0;
        form->SetID(0x3c);
        form->SetEditorID("DefaultWorld");
        form->Initialize();
        FUN_140121ae0(&handler->worlds, 0, form);
        FUN_141b109b0(&DAT_1458d4138);
        FUN_14012c7c0(DAT_1458d36d0, "DefaultWorld", form);
        FUN_141b10c00(&DAT_1458d4138);
    } else if (handler->worlds.data()[0] != defaultWorld) {
        uint32_t found = handler->worlds.IndexOf(defaultWorld);
        if (found != ~0u)
            FUN_14012b900(&handler->worlds, found, 1);
        FUN_140121ae0(&handler->worlds, 0, defaultWorld);
    }
    DAT_1459d6ef0 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x15));
    if (!DAT_1459d6ef0) {
        void *memory = Allocate(0xe8);
        DAT_1459d6ef0 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6ef0->SetID(0x15);
        DAT_1459d6ef0->SetEditorID("MultiBoundMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6ef0)->model.Set("");
        DAT_1459d6ef0->Initialize();
        DAT_1459d6ef0->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6ef0);
    }
    DAT_1459d6ef8 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x17));
    if (!DAT_1459d6ef8) {
        void *memory = Allocate(0xe8);
        DAT_1459d6ef8 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6ef8->SetID(0x17);
        DAT_1459d6ef8->SetEditorID("PlaneMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6ef8)->model.Set("");
        DAT_1459d6ef8->Initialize();
        DAT_1459d6ef8->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6ef8);
    }
    DAT_1459d6f00 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x1f));
    if (!DAT_1459d6f00) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f00 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f00->SetID(0x1f);
        DAT_1459d6f00->SetEditorID("RoomMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f00)->model.Set("");
        DAT_1459d6f00->Initialize();
        DAT_1459d6f00->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f00);
    }
    DAT_1459d6f08 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x20));
    if (!DAT_1459d6f08) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f08 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f08->SetID(0x20);
        DAT_1459d6f08->SetEditorID("PortalMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f08)->model.Set("");
        DAT_1459d6f08->Initialize();
        DAT_1459d6f08->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f08);
    }
    DAT_1459d6f10 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x21));
    if (!DAT_1459d6f10) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f10 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f10->SetID(0x21);
        DAT_1459d6f10->SetEditorID("CollisionMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f10)->model.Set("");
        DAT_1459d6f10->Initialize();
        DAT_1459d6f10->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f10);
    }
    DAT_1459d6fc8 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x23));
    if (!DAT_1459d6fc8) {
        void *memory = Allocate(0xe8);
        DAT_1459d6fc8 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6fc8->SetID(0x23);
        DAT_1459d6fc8->SetEditorID("LODClipVolume");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6fc8)->model.Set("");
        DAT_1459d6fc8->Initialize();
        DAT_1459d6fc8->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6fc8);
    }
    DAT_1459d6f18 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x3b));
    if (!DAT_1459d6f18) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f18 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f18->SetID(0x3b);
        DAT_1459d6f18->SetEditorID("XMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f18)->model.Set("MarkerX.nif");
        DAT_1459d6f18->Initialize();
        DAT_1459d6f18->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f18);
    }
    DAT_1459d6f20 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x34));
    if (!DAT_1459d6f20) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f20 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f20->SetID(0x34);
        DAT_1459d6f20->SetEditorID("XMarkerHeading");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f20)->model.Set("MarkerXHeading.nif");
        DAT_1459d6f20->Initialize();
        DAT_1459d6f20->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f20);
    }
    DAT_1459d6f28 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x32));
    if (!DAT_1459d6f28) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f28 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f28->SetID(0x32);
        DAT_1459d6f28->SetEditorID("COCMarkerHeading");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f28)->model.Set("MarkerCOCHeading.nif");
        DAT_1459d6f28->Initialize();
        DAT_1459d6f28->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f28);
    }
    DAT_1459d6f30 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x10));
    if (!DAT_1459d6f30) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f30 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f30->SetID(0x10);
        DAT_1459d6f30->SetEditorID("MapMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f30)->model.Set("Marker_Map.NIF");
        DAT_1459d6f30->Initialize();
        DAT_1459d6f30->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f30);
    }
    DAT_1459d6f38 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(2));
    if (!DAT_1459d6f38) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f38 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f38->SetID(2);
        DAT_1459d6f38->SetEditorID("TravelMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f38)->model.Set("Marker_Travel.nif");
        DAT_1459d6f38->Initialize();
        DAT_1459d6f38->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f38);
    }
    DAT_1459d6f40 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(3));
    if (!DAT_1459d6f40) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f40 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f40->SetID(3);
        DAT_1459d6f40->SetEditorID("NorthMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f40)->model.Set("Marker_North.nif");
        DAT_1459d6f40->Initialize();
        DAT_1459d6f40->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f40);
    }
    DAT_1459d6f48 = dynamic_cast<TESObjectDOOR *>(FUN_140152c90(4));
    if (!DAT_1459d6f48) {
        void *memory = Allocate(0x150);
        DAT_1459d6f48 = memory ? FUN_14033ae70(memory) : 0;
        DAT_1459d6f48->SetID(4);
        DAT_1459d6f48->SetEditorID("PrisonMarker");
        reinterpret_cast<FormWithModel<0x78> *>(DAT_1459d6f48)->model.Set("Marker_Prison.nif");
        DAT_1459d6f48->Initialize();
        DAT_1459d6f48->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f48);
    }
    DAT_1459d6f50 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(6));
    if (!DAT_1459d6f50) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f50 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f50->SetID(6);
        DAT_1459d6f50->SetEditorID("TempleMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f50)->model.Set("Marker_Temple.nif");
        DAT_1459d6f50->Initialize();
        DAT_1459d6f50->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f50);
    }
    DAT_1459d6f58 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(5));
    if (!DAT_1459d6f58) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f58 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f58->SetID(5);
        DAT_1459d6f58->SetEditorID("DivineMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f58)->model.Set("Marker_Divine.nif");
        DAT_1459d6f58->Initialize();
        DAT_1459d6f58->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f58);
    }
    DAT_1459d6f98 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x62));
    if (!DAT_1459d6f98) {
        void *memory = Allocate(0xe8);
        DAT_1459d6f98 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6f98->SetID(0x62);
        DAT_1459d6f98->SetEditorID("WaterCurrentMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6f98)->model.Set("");
        DAT_1459d6f98->Initialize();
        DAT_1459d6f98->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6f98);
    }
    DAT_1459d6fa0 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x61));
    if (!DAT_1459d6fa0) {
        void *memory = Allocate(0xe8);
        DAT_1459d6fa0 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6fa0->SetID(0x61);
        DAT_1459d6fa0->SetEditorID("CellWaterCurrentMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6fa0)->model.Set("");
        DAT_1459d6fa0->Initialize();
        DAT_1459d6fa0->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6fa0);
    }
    DAT_1459d6fa8 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0xc4));
    if (!DAT_1459d6fa8) {
        void *memory = Allocate(0xe8);
        DAT_1459d6fa8 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6fa8->SetID(0xc4);
        DAT_1459d6fa8->SetEditorID("WaterCurrentZoneMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6fa8)->model.Set("");
        DAT_1459d6fa8->Initialize();
        DAT_1459d6fa8->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6fa8);
    }
    DAT_1459d6fb0 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0xc2));
    if (!DAT_1459d6fb0) {
        void *memory = Allocate(0xe8);
        DAT_1459d6fb0 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6fb0->SetID(0xc2);
        DAT_1459d6fb0->SetEditorID("SplineEndpointMarker");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6fb0)->model.Set("SplineMarker.nif");
        DAT_1459d6fb0->Initialize();
        DAT_1459d6fb0->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6fb0);
    }
    DAT_1459d6fb8 = dynamic_cast<BGSKeyword *>(FUN_140152c90(0xc1));
    if (!DAT_1459d6fb8) {
        void *memory = Allocate(0x28);
        DAT_1459d6fb8 = memory ? FUN_140568740(memory) : 0;
        DAT_1459d6fb8->SetID(0xc1);
        DAT_1459d6fb8->SetEditorID("SplineLink");
        DAT_1459d6fb8->Initialize();
        FUN_14010e850(handler, DAT_1459d6fb8);
    }
    if (!FUN_140152c90(0xf)) {
        void *memory = Allocate(0x168);
        TESForm *form = memory ? FUN_140344340(memory) : 0;
        form->SetID(0xf);
        form->SetEditorID("Caps001");
        form->Initialize();
        FUN_14010e850(handler, form);
    }
    DAT_1458d3068 = FUN_140152c90(0xe);
    if (!DAT_1458d3068) {
        void *memory = Allocate(0x170);
        DAT_1458d3068 = memory ? FUN_140338cb0(memory) : 0;
        DAT_1458d3068->SetID(0xe);
        DAT_1458d3068->SetEditorID("LootBag");
        if (!reinterpret_cast<FormWithModel<0x90> *>(DAT_1458d3068)->model.Path() ||
            !strlen(reinterpret_cast<FormWithModel<0x90> *>(DAT_1458d3068)->model.Path()))
            reinterpret_cast<FormWithModel<0x90> *>(DAT_1458d3068)->model.Set("Clutter\\Sack01.NIF");
        DAT_1458d3068->Initialize();
        FUN_14010e850(handler, DAT_1458d3068);
        FUN_140e99470(DAT_145aa4388);
    }
    DAT_1459d6f70 = FUN_140152c90(0x1f4);
    if (!DAT_1459d6f70) {
        void *memory = Allocate(0x300);
        DAT_1459d6f70 = memory ? FUN_14034aec0(memory) : 0;
        DAT_1459d6f70->SetID(0x1f4);
        DAT_1459d6f70->SetEditorID("DefaultUnarmedWeapon");
        reinterpret_cast<WeaponDefaults *>(DAT_1459d6f70)->weaponType = 0;
        reinterpret_cast<FormWithModel<0xf0> *>(DAT_1459d6f70)->model.Set(0);
        DAT_1459d6f70->Initialize();
        FUN_14010e850(handler, DAT_1459d6f70);
    }
    if (!FUN_140152c90(0x28a)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? FUN_140151e30(memory) : 0;
        form->SetID(0x28a);
        form->SetEditorID("PapyrusPersistenceForm");
        form->Initialize();
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x28b)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? FUN_140151e30(memory) : 0;
        form->SetID(0x28b);
        form->SetEditorID("InventoryPersistenceForm");
        form->Initialize();
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x28c)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? FUN_140151e30(memory) : 0;
        form->SetID(0x28c);
        form->SetEditorID("RadioPersistenceForm");
        form->Initialize();
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x294)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? FUN_140151e30(memory) : 0;
        form->SetID(0x294);
        form->SetEditorID("CommandingActorPersistenceForm");
        form->Initialize();
        FUN_14010e850(handler, form);
    }
    uint32_t furnitureIDs[] = {100, 101, 102, 103, 104};
    const char *furnitureNames[] = {"FurnitureMarker01", "FurnitureMarker02", "FurnitureMarker03",
                                    "FurnitureMarker04", "FurnitureMarker05"};
    for (int i = 0; i < 5; ++i) {
        uint32_t markerID = furnitureIDs[i];
        if (!FUN_140152c90(markerID)) {
            void *memory = Allocate(0xe8);
            TESForm *form = memory ? FUN_140346350(memory) : 0;
            form->SetID(markerID);
            form->SetEditorID(furnitureNames[i]);
            form->Initialize();
            FUN_14010e850(handler, form);
        }
    }
    if (!FUN_140152c90(0x35)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? FUN_1404def70(memory) : 0;
        form->SetID(0x35);
        form->SetEditorID("GameYear");
        reinterpret_cast<GlobalValue *>(form)->value = 77.0f;
        FUN_141b109b0(&DAT_1458d4138);
        FUN_14012c7c0(DAT_1458d36d0, "GameYear", form);
        FUN_14010e850(handler, form);
        FUN_141b10c00(&DAT_1458d4138);
    }
    if (!FUN_140152c90(0x36)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? FUN_1404def70(memory) : 0;
        form->SetID(0x36);
        form->SetEditorID("GameMonth");
        reinterpret_cast<GlobalValue *>(form)->value = 8.0f;
        FUN_141b109b0(&DAT_1458d4138);
        FUN_14012c7c0(DAT_1458d36d0, "GameMonth", form);
        FUN_14010e850(handler, form);
        FUN_141b10c00(&DAT_1458d4138);
    }
    if (!FUN_140152c90(0x37)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? FUN_1404def70(memory) : 0;
        form->SetID(0x37);
        form->SetEditorID("GameDay");
        reinterpret_cast<GlobalValue *>(form)->value = 17.0f;
        FUN_141b109b0(&DAT_1458d4138);
        FUN_14012c7c0(DAT_1458d36d0, "GameDay", form);
        FUN_14010e850(handler, form);
        FUN_141b10c00(&DAT_1458d4138);
    }
    if (!FUN_140152c90(0x38)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? FUN_1404def70(memory) : 0;
        form->SetID(0x38);
        form->SetEditorID("GameHour");
        reinterpret_cast<GlobalValue *>(form)->value = 12.0f;
        FUN_141b109b0(&DAT_1458d4138);
        FUN_14012c7c0(DAT_1458d36d0, "GameHour", form);
        FUN_14010e850(handler, form);
        FUN_141b10c00(&DAT_1458d4138);
    }
    if (!FUN_140152c90(0x39)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? FUN_1404def70(memory) : 0;
        form->SetID(0x39);
        form->SetEditorID("GameDaysPassed");
        reinterpret_cast<GlobalValue *>(form)->value = 1.0f;
        FUN_141b109b0(&DAT_1458d4138);
        FUN_14012c7c0(DAT_1458d36d0, "GameDaysPassed", form);
        FUN_14010e850(handler, form);
        FUN_141b10c00(&DAT_1458d4138);
    }
    if (!FUN_140152c90(0x3a)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? FUN_1404def70(memory) : 0;
        form->SetID(0x3a);
        form->SetEditorID("TimeScale");
        reinterpret_cast<GlobalValue *>(form)->value = 30.0f;
        FUN_141b109b0(&DAT_1458d4138);
        FUN_14012c7c0(DAT_1458d36d0, "TimeScale", form);
        FUN_14010e850(handler, form);
        FUN_141b10c00(&DAT_1458d4138);
    }
    if (!dynamic_cast<TESNPC *>(FUN_140152c90(7))) {
        void *memory = Allocate(0x308);
        TESForm *form = memory ? FUN_1405ae800(memory) : 0;
        form->SetID(7);
        form->SetEditorID("Player");
        form->Initialize();
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x15e)) {
        void *memory = Allocate(0xfc8);
        TESForm *form = memory ? FUN_14048c090(memory) : 0;
        form->SetID(0x15e);
        form->SetEditorID("DefaultWeather");
        FUN_14048d9f0(form);
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x15f)) {
        void *memory = Allocate(0x88);
        TESForm *form = memory ? FUN_140398880(memory) : 0;
        form->SetID(0x15f);
        form->SetEditorID("DefaultClimate");
        FUN_140398c40(form);
        FUN_14010e850(handler, form);
    }
    FUN_1406514a0(FUN_140128cb0(), 0, true);
    if (!FUN_140152c90(0x163)) {
        void *memory = Allocate(0x48);
        TESForm *form = memory ? FUN_1404b0210(memory) : 0;
        form->SetID(0x163);
        form->SetEditorID("HelpManualPC");
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x165)) {
        void *memory = Allocate(0x48);
        TESForm *form = memory ? FUN_1404b0210(memory) : 0;
        form->SetID(0x165);
        form->SetEditorID("HelpManualXBox");
        FUN_14010e850(handler, form);
    }
    DAT_1459d6fc0 = dynamic_cast<TESObjectSTAT *>(FUN_140152c90(0x1f7));
    if (!DAT_1459d6fc0) {
        void *memory = Allocate(0xe8);
        DAT_1459d6fc0 = memory ? FUN_140346350(memory) : 0;
        DAT_1459d6fc0->SetID(0x1f7);
        DAT_1459d6fc0->SetEditorID("LightBox");
        reinterpret_cast<FormWithModel<0x68> *>(DAT_1459d6fc0)->model.Set("");
        DAT_1459d6fc0->Initialize();
        DAT_1459d6fc0->flags |= 0x800000;
        FUN_14010e850(handler, DAT_1459d6fc0);
    }
    const char *helpNames[32] = {0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 "HelpPipBoyItems",
                                 "HelpPipBoyRepair",
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 "HelpChargenTagSkills",
                                 "HelpChargenRace",
                                 "HelpLeveling",
                                 "HelpDialogue",
                                 0,
                                 "HelpHacking",
                                 "HelpLockpickingPC",
                                 "HelpVATSPC",
                                 "HelpContainer",
                                 "HelpBarter",
                                 "HelpTerminal",
                                 "HelpPipBoyStats",
                                 "HelpPipBoyData",
                                 "HelpVATSXBox",
                                 "HelpLockpickingXBox",
                                 0,
                                 0,
                                 0};
    for (unsigned i = 0; i < 32; ++i) {
        const char *helpName = helpNames[i];
        if (helpName) {
            void *memory = Allocate(0x80);
            TESForm *form = memory ? FUN_1404b4df0(memory) : 0;
            form->SetID(0x168 + i);
            form->SetEditorID(helpName);
            FUN_14010e850(handler, form);
        }
    }
    if (!FUN_140152c90(0x160)) {
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? FUN_1403995e0(memory) : 0;
            form->SetID(0x167);
            form->SetEditorID("DefaultImageSpace");
            FUN_140399c00(form);
            FUN_14010e850(handler, form);
        }
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? FUN_1403995e0(memory) : 0;
            form->SetID(0x160);
            form->SetEditorID("DefaultImageSpaceInterior");
            FUN_140399b90(form);
            FUN_14010e850(handler, form);
        }
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? FUN_1403995e0(memory) : 0;
            form->SetID(0x161);
            form->SetEditorID("DefaultImageSpaceExterior");
            FUN_140399c00(form);
            FUN_14010e850(handler, form);
        }
    }
    if (!FUN_140152c90(0x162)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? FUN_14039a090(memory) : 0;
        FUN_14039b510(form);
        form->SetID(0x162);
        form->SetEditorID("GetHit");
        FUN_14039b5b0(form);
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x166)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? FUN_14039a090(memory) : 0;
        FUN_14039b510(form);
        form->SetID(0x166);
        form->SetEditorID("ExplosionInFace");
        FUN_14039b5b0(form);
        FUN_14010e850(handler, form);
    }
    if (!FUN_140152c90(0x164)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? FUN_14039a090(memory) : 0;
        FUN_14039b510(form);
        form->SetID(0x164);
        form->SetEditorID("ImageSpaceConcussion");
        FUN_14039b5b0(form);
        FUN_14010e850(handler, form);
    }
    FUN_1404ac860();
    FUN_14055f7a0();
    FUN_1404c4020();
    FUN_140373020();
    DAT_1458d3060 = FUN_140152c90(0x63);
    if (!DAT_1458d3060) {
        void *memory = Allocate(0x38);
        DAT_1458d3060 = memory ? FUN_1404def70(memory) : 0;
        DAT_1458d3060->SetID(0x63);
        DAT_1458d3060->SetEditorID("PlayCredits");
        reinterpret_cast<GlobalValue *>(DAT_1458d3060)->value = 0.0f;
        FUN_141b109b0(&DAT_1458d4138);
        TESForm *value = DAT_1458d3060;
        NamedFormMap *map = DAT_1458d36d0;
        const char *key;
        const char **interned = FUN_141b41d40(&key, "PlayCredits");
        NamedFormTable *table = &map->table;
        uint32_t hash;
        bool inserted;
        FUN_141b10830(&hash, *interned, 0);
        const uint32_t keyHash = hash;
        while (!FUN_140122a90(table, table->entries, keyHash, interned, &value, &inserted))
            FUN_14012b4e0(table);
        FUN_141b41e60(&key);
        FUN_14010e850(handler, DAT_1458d3060);
        FUN_141b10c00(&DAT_1458d4138);
    }
    if (!FUN_140152c90(0x5b)) {
        void *memory = Allocate(0x60);
        BGSStoryManagerBranchNode *node = memory ? new (memory) BGSStoryManagerBranchNode : 0;
        TESForm *form = reinterpret_cast<TESForm *>(node);
        form->SetID(0x5b);
        form->SetEditorID(DAT_142c57a1c);
        form->Initialize();
        FUN_14010e850(handler, form);
        DAT_1458d32f8->root = form;
    }
    FUN_140072bc0();
    FUN_14006b2a0()->Initialize();
    FormArray<TESForm *> *pending = DAT_1458e2e78;
    if (pending) {
        for (TESForm **it = pending->begin(), **last = pending->end(); it != last; ++it)
            FUN_14010e850(DAT_1458cf080, *it);
    }
    FUN_14012adf0()->Initialize();
    FUN_14012ad40()->Initialize();
    context.Leave();
}

}   // namespace f4m_14010f010
