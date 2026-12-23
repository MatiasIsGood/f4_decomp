// src/f4staging/f4blk_140140000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"

// @f4 0x140143020
namespace f4m_140143020 {
// Callees, named by their image address.
const char* FUN_141b41fe0(const void* field);
void FUN_1401433d0(void* self, void* other);
void FUN_1401430f0(void* self, bool open);

// Compares the text of a field of `other` against "Open" and "Close"; when either matches, notifies `self`
// and passes whether the text was "Open".
void FUN_140143020(void* self, void* other) {
    if (self == NULL || other == NULL) {
        return;
    }

    const char* text = FUN_141b41fe0(static_cast<char*>(other) + 0x10);
    bool isOpen = strcmp(text, "Open") == 0;
    if (!isOpen && strcmp(FUN_141b41fe0(static_cast<char*>(other) + 0x10), "Close") != 0) {
        return;
    }

    FUN_1401433d0(self, other);
    FUN_1401430f0(self, isOpen);
}
}   // namespace f4m_140143020

// @f4 0x1401433d0
namespace f4m_1401433d0 {
class NiAVObject;
class bhkWorld;
enum BIPED_PART;

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

// Names of the sequences that end an open or a close animation.
extern BSFixedString DAT_1458d4e98;
extern BSFixedString DAT_1458d4ea0;

extern SettingT<INISettingCollection> bAnimateDoorPhysics;

class TaskQueueInterface {
public:
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiFlags, BIPED_PART aePart);
};

extern TaskQueueInterface* DAT_145ac64f0;

struct LOADED_REF_DATA {
    bool HasHavok() const { return (ucFlags & 1) != 0; }

    uint64_t unk00[4];
    uint8_t ucFlags;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() const;

    bool HasLoadedHavok() const { return pLoadedData ? (bool)(pLoadedData->ucFlags & 1) : false; }

    uint64_t unk08[29];
    LOADED_REF_DATA* pLoadedData;
};

class NiControllerSequence {
public:
    uint64_t unk00[2];
    BSFixedString m_kName;
};

class BGSOpenCloseForm {
public:
    static bool HandleAnimEndHavok(TESObjectREFR* apAnimRef, NiControllerSequence* apEndSeq);
};

// src: PC_PDB_2019 0x1401433d0
bool BGSOpenCloseForm::HandleAnimEndHavok(TESObjectREFR* apAnimRef, NiControllerSequence* apEndSeq)
{
  bool bResult = false;
  if (apAnimRef && apEndSeq) {
    bResult = apEndSeq->m_kName == DAT_1458d4e98 || apEndSeq->m_kName == DAT_1458d4ea0;
    if (!bAnimateDoorPhysics.uValue.b && bResult) {
      NiAVObject* p3D = apAnimRef->Get3D();
      if (p3D && apAnimRef->HasLoadedHavok()) {
        DAT_145ac64f0->QueueHavokAdd(p3D, 0, 0, static_cast<BIPED_PART>(0x20));
      }
    }
  }
  return bResult;
}
}   // namespace f4m_1401433d0

// @f4 0x140143470
namespace f4m_140143470 {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
private:
    const char* data;
};

extern "C" BSFixedString DAT_1458d4e98, DAT_1458d4ea0, DAT_1458d3518, DAT_1458d3520;

class BGSOpenCloseForm
{
public:
    static bool IsOpenCloseEvent(const BSFixedString& event, bool& open);
};

// src: PC_PDB_2019 0x140143470
bool BGSOpenCloseForm::IsOpenCloseEvent(const BSFixedString& event, bool& open)
{
    bool recognized = false;
    if (event == DAT_1458d4e98 || event == DAT_1458d4ea0 || event == DAT_1458d3518 || event == DAT_1458d3520) {
        recognized = true;
        open = event == DAT_1458d4e98 || event == DAT_1458d3518;
    }
    return recognized;
}
}   // namespace f4m_140143470

// @f4 0x1401434c0
namespace f4m_1401434c0 {
class TESForm;
struct NiObjectNET {};
class NiAVObject : public NiObjectNET {};

class BSFixedString {
public:
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

private:
    const char* data;
};

// src: reasoned (open, close and idle controller sequence names)
extern "C" BSFixedString DAT_1458d4e98, DAT_1458d4ea0, DAT_1458d3510;

class NiControllerSequence {
public:
    const BSFixedString& GetName() const { return name; }

private:
    unsigned char objectData[0x10];
    BSFixedString name;
};

template <class T>
class NiPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <class T>
class NiTObjectArray {
public:
    unsigned short GetSize() const { return size; }
    const T& GetAt(unsigned int index) const { return elements[index]; }

private:
    const void* vtable;
    T* elements;
    unsigned short capacity;
    unsigned short size;
    unsigned short effectiveSize;
    unsigned short growBy;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object);
    const NiTObjectArray<NiPointer<NiControllerSequence>>& GetSequences() const { return sequences; }

private:
    unsigned char controllerData[0x48];
    NiTObjectArray<NiPointer<NiControllerSequence>> sequences;
};

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->get3D(this); }
    static bool HasTimeControllers(NiAVObject* object, bool checkChildren);
    TESForm* GetBaseObject() const { return baseObject; }

private:
    struct VTable {
        void* precedingMethods[0x460 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };
    const VTable* vtable;
    unsigned char referenceData[0xd8];
    TESForm* baseObject;
};

class BGSOpenCloseForm {
public:
    static bool IsOpenCloseForm(TESForm* form);
    static bool HasOnlyOpenCloseAnims(TESObjectREFR* reference);
};

// src: PC_PDB_2019 0x1401434c0
bool BGSOpenCloseForm::HasOnlyOpenCloseAnims(TESObjectREFR* reference)
{
    bool valid = false;
    if (reference && IsOpenCloseForm(reference->GetBaseObject())) {
        NiControllerManager* manager = NiControllerManager::GetNiControllerManager(reference->Get3D());
        if (manager) {
            const auto& sequences = manager->GetSequences();
            const unsigned int count = sequences.GetSize();
            if (count < 4) {
                valid = true;
                for (unsigned int i = 0; i < count && valid; ++i) {
                    const BSFixedString idleName = DAT_1458d3510;
                    const BSFixedString openName = DAT_1458d4e98;
                    const BSFixedString closeName = DAT_1458d4ea0;
                    NiControllerSequence* sequence = sequences.GetAt(i).get();
                    if (sequence) {
                        const BSFixedString& name = sequence->GetName();
                        valid = name == openName || name == closeName || name == idleName;
                    } else {
                        valid = false;
                    }
                }
                if (valid)
                    valid = !TESObjectREFR::HasTimeControllers(reference->Get3D(), true);
            }
        }
    }
    return valid;
}
}   // namespace f4m_1401434c0

// @f4 0x140143720
namespace f4m_140143720 {
class BSFixedString;
class ExtraDataList;
class NiAVObject;
class NiControllerManager;
class NiControllerSequence;
class NiObjectNET;
class NiTransform;
class NiUpdateData;
class TESForm;
class TESObjectREFR;
extern bool FUN_140142ba0(class TESForm * apForm);
extern bool FUN_140023f30(ExtraDataList const *self, unsigned char acType);
extern bool FUN_14008c690(ExtraDataList const *self, class NiTransform & arOutTrans);
extern class NiAVObject * FUN_141c93980(class NiAVObject * apScene, class BSFixedString const & aName, bool bTestScenegraph, bool abDefer);
extern void FUN_141ba3be0(NiAVObject *self, class NiUpdateData & arData);
extern void FUN_14008c760(ExtraDataList *self, class NiTransform const & arTrans);
extern class NiControllerManager * FUN_141c0f840(class NiObjectNET const * apObject);
extern class NiControllerSequence * FUN_14013ec10(NiControllerManager *self, class BSFixedString const & kName);
extern void FUN_140143c30(class TESObjectREFR * apRef, bool abOpen, bool abSnap);
extern void FUN_140145340(class TESObjectREFR & arRef, bool abOpening, bool abSnap);

class NiPoint4 {
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    NiPoint4& operator=(const NiPoint4& rhs) {
        Set(rhs.x, rhs.y, rhs.z, rhs.w);
        return *this;
    }
};
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z;
        return *this;
    }
};
class __declspec(align(16)) NiTransform {
public:
    NiPoint4 m_Rotate[3];
    NiPoint3 m_Translate;
    float m_fScale;
    NiTransform() : m_fScale(1.0f) {}
};
class NiObjectNET {};
class NiAVObject : public NiObjectNET {
public:
    char header[0x70];
    NiTransform m_kLocal;
};
class NiUpdateData {
public:
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
struct RefVTable {
    void* earlier[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
class TESObjectREFR {
public:
    RefVTable* vtable;
    char formHeader[0x10];
    unsigned short inGameFormFlags;
    bool TestInGameFlag(unsigned bit) const { return static_cast<unsigned char>(inGameFormFlags >> bit) & 1; }
    char refData[0xc6];
    TESForm* pObjectReference;
    char refState[0x18];
    ExtraDataList* pExtra;
    NiAVObject* Get3D() { return vtable->Get3D(this); }
};
extern BSFixedString DAT_1458d4e90, DAT_1458d4e98, DAT_1458d4ea0;
extern __declspec(thread) TESObjectREFR* DAT_146a8c720;
class BGSOpenCloseForm {
public:
    static bool SetOpenState(TESObjectREFR*, bool, bool);
};
// src: PC_PDB_2019 0x140143720
bool BGSOpenCloseForm::SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap) {
    bool result = false;
    if (apRef && FUN_140142ba0(apRef->pObjectReference)) {
        if (apRef->Get3D() && apRef->TestInGameFlag(2) && FUN_140023f30(apRef->pExtra, 0xad)) {
            NiTransform initialtransform;
            if (!FUN_14008c690(apRef->pExtra, initialtransform)) {
                NiAVObject* node = FUN_141c93980(apRef->Get3D(), DAT_1458d4e90, true, true);
                if (node) {
                    NiUpdateData ud;
                    FUN_141ba3be0(apRef->Get3D(), ud);
                    initialtransform = node->m_kLocal;
                    FUN_14008c760(apRef->pExtra, initialtransform);
                }
            }
        }
        NiControllerManager* manager = FUN_141c0f840(apRef->Get3D());
        if (manager)
            result = FUN_14013ec10(manager, DAT_1458d4e98) || FUN_14013ec10(manager, DAT_1458d4ea0);
        if (result && apRef != DAT_146a8c720)
            FUN_140145340(*apRef, abOpen, abSnap);
        else
            FUN_140143c30(apRef, abOpen, abSnap);
    }
    return result;
}
}   // namespace f4m_140143720

// @f4 0x1401439b0
namespace f4m_1401439b0 {
extern "C" bool FUN_140142ba0(void* self);
extern "C" bool FUN_1401450d0(void* self, uint32_t* out);
extern "C" bool FUN_1403f9170(void* self, uint32_t a);
extern "C" void* FUN_141c0f840(void* self);
extern "C" void* FUN_14013ec10(void* owner, const uint64_t* key);
extern "C" uint64_t DAT_1458d4e98;
extern "C" uint64_t DAT_1458d4ea0;

struct Cls_1401439b0 {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

struct Cls_1401439b0_vtbl {
    uint8_t unk00[0x460];
    void* (*unk460)(void*);
};

struct Result_1401439b0 {
    uint8_t unk00[0x68];
    uint32_t unk68;
};

extern "C" uint32_t FUN_1401439b0(Cls_1401439b0* self)
{
    uint32_t local = 0;
    if (self != nullptr) {
        if (FUN_140142ba0(self->unk_e0)) {
            if (!FUN_1401450d0(self, &local)) {
                uint32_t ebp = 4;
                bool b = FUN_1403f9170(self, ebp);
                uint32_t ebx = b ? 1 : 3;

                Cls_1401439b0_vtbl* vtbl = *reinterpret_cast<Cls_1401439b0_vtbl**>(self);
                void* r = vtbl->unk460(self);
                void* rsi = FUN_141c0f840(r);
                if (rsi != nullptr) {
                    Result_1401439b0* rdi = static_cast<Result_1401439b0*>(FUN_14013ec10(rsi, &DAT_1458d4e98));
                    Result_1401439b0* rax = static_cast<Result_1401439b0*>(FUN_14013ec10(rsi, &DAT_1458d4ea0));
                    if (rdi != nullptr && rax != nullptr) {
                        if (rdi->unk68 == 1U) {
                            return ebp - 2;
                        }
                        if (rax->unk68 == 1U) {
                            ebx = ebp;
                        }
                    }
                }
                return ebx;
            }
            return local;
        }
    }
    return 0;
}
}   // namespace f4m_1401439b0

// @f4 0x140143ab0
namespace f4m_140143ab0 {
struct Target_140143ab0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct Request_140143ab0
{
    float value;
    void* first;
    void* second;
    uint32_t flags;
};

class Owner_140143ab0
{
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
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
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
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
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
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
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
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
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
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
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
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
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
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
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
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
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
    virtual void v08a();
    virtual void v08b();
    virtual Target_140143ab0* GetTarget();     // 0x460
    void FUN_140143ab0();
};

void ProcessForwardableRequest(void*, void*);

void Owner_140143ab0::FUN_140143ab0()
{
    Target_140143ab0* t = GetTarget();
    if (t)
    {
        _InterlockedIncrement(&t->count);
        {
            Request_140143ab0 request = {0.0f, 0, 0, 0};
            ProcessForwardableRequest(t, &request);
        }
        if (_InterlockedDecrement(&t->count) == 0)
            t->DeleteThis();
    }
}
}   // namespace f4m_140143ab0

// @f4 0x140143b20
namespace f4m_140143b20 {
// src: PC_PDB_2019 0x140143b20

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

extern "C" {
    extern BSFixedString DAT_1458d4e98;
    extern BSFixedString DAT_1458d4ea0;
}

class NiObjectNET : public NiRefObject {
public:
    BSFixedString m_kName;
    void* m_spControllers;
};

class NiAVObject : public NiObjectNET {};

class NiControllerManager;

class NiControllerSequence : public NiRefObject {
public:
    BSFixedString m_kName;
    uint32_t m_uiArraySize;
    uint32_t m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    uint32_t m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
};

class NiControllerManager : public NiRefObject {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
};

class TESBoundObject : public TESForm {};

class BSHandleRefObject : public NiRefObject {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
    static bool IsAnimating(const TESObjectREFR& aRef);
};

bool BGSOpenCloseForm::IsAnimating(const TESObjectREFR& aRef) {
    bool bAnimating = false;
    TESForm* pForm = aRef.data.pObjectReference;
    bool bSupported = false;
    if (pForm) {
        switch (pForm->cFormType) {
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x22:
        case 0x2a:
        case 0x37:
            bSupported = true;
            break;
        case 0x1c:
        case 0x29:
            bSupported = false;
            break;
        }
    }
    if (bSupported) {
        NiControllerManager* pMgr = NiControllerManager::GetNiControllerManager(aRef.Get3D());
        if (pMgr) {
            NiControllerSequence* pOpen = pMgr->GetSequenceByName(DAT_1458d4e98);
            NiControllerSequence* pClose = pMgr->GetSequenceByName(DAT_1458d4ea0);
            if (pOpen && pClose) {
                bAnimating = (pOpen->m_eState == 1 || pClose->m_eState == 1);
            }
        }
    }
    return bAnimating;
}
}   // namespace f4m_140143b20

// @f4 0x140143f60
#pragma push_macro("DAT_142c48d60")
#pragma push_macro("DAT_1436d5fa8")
#pragma push_macro("DAT_145ac64f0")
namespace f4m_140143f60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_142c48d50[];
#define DAT_142c48d60 (*(float*)(DAT_142c48d50 + 0x10))
extern char DAT_1436d5f98[];
#define DAT_1436d5fa8 (*(uint8_t*)(DAT_1436d5f98 + 0x10))
extern char DAT_145ac64e0[];
#define DAT_145ac64f0 (*(void**)(DAT_145ac64e0 + 0x10))

struct FlagHolder_140143f60;
struct Controller_140143f60;

void FUN_1400886f0(void* list, void* reference);
bool FUN_141c15670(Controller_140143f60* seq, char a, bool b, float c, float d, Controller_140143f60* e, bool f);
void FUN_141ba3be0(void* first, void* second);
const char* FUN_141b41fe0(const void* str);
void FUN_1403edd20(void* reference, const char* name);
void FUN_140d5a090(void* queue, void* node, void* world, uint32_t count, uint32_t part);
void FUN_141d81150(void* node, bool reset);
void FUN_1403e1210(void* reference, bool b);

struct FlagHolder_140143f60 {
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct Flags_140143f60 {
    uint8_t unk00[0x10];
    uint16_t flags;
};

struct AllocationContextScope_140143f60 {
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct ControllerVtable_140143f60 {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(float a, bool b);
};

struct Controller_140143f60 : ControllerVtable_140143f60 {
    uint64_t unk08;
    uint64_t name;
    uint8_t unk18[0x30];
    float unk48;
    uint8_t unk4c[0x20];
    float unk6c;
};

struct ReferenceVtable_140143f60 {
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8();
    virtual void unk200(); virtual void unk208(); virtual void unk210(); virtual void unk218();
    virtual void unk220(); virtual void unk228(); virtual void unk230(); virtual void unk238();
    virtual void unk240(); virtual void unk248(); virtual void unk250(); virtual void unk258();
    virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298();
    virtual void unk2a0(); virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8();
    virtual void unk2c0(); virtual void unk2c8(); virtual void unk2d0(); virtual void unk2d8();
    virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0(); virtual void unk2f8();
    virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338();
    virtual void unk340(); virtual void unk348(); virtual void unk350(); virtual void unk358();
    virtual void unk360(); virtual void unk368(); virtual void unk370(); virtual void unk378();
    virtual void unk380(); virtual void unk388(); virtual void unk390(); virtual void unk398();
    virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8();
    virtual void unk3e0(); virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8();
    virtual void unk400(); virtual void unk408(); virtual void unk410(); virtual void unk418();
    virtual void unk420(); virtual void unk428(); virtual void unk430(); virtual void unk438();
    virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual void* unk460();
};

struct Reference_140143f60 : ReferenceVtable_140143f60 {
    uint8_t unk08[0xe8];
    FlagHolder_140143f60* unkF0;
    bool HasFlag0() const { return unkF0 ? (bool)(unkF0->flag & 1) : false; }
    uint64_t unkF8;
    void* extraData;
};

struct Request_140143f60 {
    float time;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

void FUN_140143f60(Reference_140143f60* reference, Flags_140143f60* flags,
                   Controller_140143f60* first, Controller_140143f60* second,
                   bool activateFirst)
{
    AllocationContextScope_140143f60 scope;
    scope.Enter(0x74);
    flags->flags |= 8;

    if (activateFirst)
    {
        FUN_1400886f0(reference->extraData, 0);
        first->unk140(0.0f, false);
        FUN_141c15670(second, 0, false, DAT_142c48d60, 0.0f, 0, false);
        second->unk6c = -3.4028234663852886e+38f;

        Request_140143f60 request;
        request.time = second->unk48;
        request.unk08 = 0;
        request.unk10 = 1;
        request.unk18 = 0;

        void* node = reference->unk460();
        FUN_141ba3be0(node, &request);

        second->unk140(0.0f, false);
        FUN_1403edd20(reference, FUN_141b41fe0(&first->name));

        node = reference->unk460();
        if (DAT_1436d5fa8 == 0 && reference->HasFlag0())
            FUN_140d5a090(DAT_145ac64f0, node, 0, 0, 0x20);

        FUN_141d81150(node, true);
    }
    else
    {
        second->unk140(0.0f, false);
        FUN_141c15670(first, 0, false, DAT_142c48d60, 0.0f, 0, false);
        first->unk6c = -3.4028234663852886e+38f;
    }

    FUN_1403e1210(reference, true);
    scope.Leave();
}
}   // namespace f4m_140143f60
#pragma pop_macro("DAT_142c48d60")
#pragma pop_macro("DAT_1436d5fa8")
#pragma pop_macro("DAT_145ac64f0")
