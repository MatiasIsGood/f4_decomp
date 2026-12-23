// src/f4staging/f4blk_140200000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140204070
namespace f4m_140204070 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};

class BGSKeyword : public TESForm {
};

class TESObjectREFR;

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRefChild(BGSKeyword* apKeyword, TESObjectREFR* apParent);
};

class TESObjectREFR : public TESForm {
public:
    void SetLinkedRef(TESObjectREFR* apTarget, BGSKeyword* apKeyword);
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown20;          // meaning unknown
    uint64_t uiUnknown28;          // meaning unknown
    uint64_t uiUnknown30;          // meaning unknown
    uint64_t uiUnknown38;          // meaning unknown
    uint64_t uiUnknown40;          // meaning unknown
    uint64_t uiUnknown48;          // meaning unknown
    uint64_t uiUnknown50;          // meaning unknown
    uint64_t uiUnknown58;          // meaning unknown
    uint64_t uiUnknown60;          // meaning unknown
    uint64_t uiUnknown68;          // meaning unknown
    uint64_t uiUnknown70;          // meaning unknown
    uint64_t uiUnknown78;          // meaning unknown
    uint64_t uiUnknown80;          // meaning unknown
    uint64_t uiUnknown88;          // meaning unknown
    uint64_t uiUnknown90;          // meaning unknown
    uint64_t uiUnknown98;          // meaning unknown
    uint64_t uiUnknownA0;          // meaning unknown
    uint64_t uiUnknownA8;          // meaning unknown
    uint64_t uiUnknownB0;          // meaning unknown
    void* pParentCell;              // +B8
    uint64_t uiDataC0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataC8;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataD0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataD8;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataE0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataE8;             // OBJ_REFR data, meaning unknown
    void* pLoadedData;              // +F0
    void* pInventoryList;           // +F8
    ExtraDataList* spExtraList;     // +100
};

namespace DeferredDeleter {
    void Add(const BSPointerHandle<TESObjectREFR>& ahHandle);
}

extern TESForm* DAT_1458df6b0;

namespace SoundUtils {

// src: PC_PDB_2019 0x140204070
void DestroyAcousticSpaceForRef(TESObjectREFR& arRef)
{
    BGSKeyword* pKeyword = DAT_1458df6b0 && DAT_1458df6b0->cFormType == 4 ? static_cast<BGSKeyword*>(DAT_1458df6b0) : 0;
    if (pKeyword) {
        TESObjectREFR* pChild = arRef.spExtraList->GetLinkedRefChild(pKeyword, 0);
        if (pChild) {
            pChild->SetLinkedRef(0, pKeyword);
            DeferredDeleter::Add(pChild->GetHandle());
        }
    }
}

}
}   // namespace f4m_140204070

// @f4 0x140204390
namespace f4m_140204390 {
struct FUN_140204390_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual const char* GetName();
};

extern const char* DAT_1436dbd68;

// Tests whether the object's name begins with a fixed prefix string (case-insensitive).
bool FUN_140204390(FUN_140204390_Object* object)
{
    if (object) {
        const char* prefix = DAT_1436dbd68;
        if (_strnicmp(object->GetName(), prefix, strlen(prefix)) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140204390

// @f4 0x140204400
namespace f4m_140204400 {
// addr: 0x140204400
// src: reasoned from PC_PDB_2019 0x140204400
// TerminalUtils::GetTerminalLinkKeyword(TESObjectREFR const& arRefr)

extern const char* DAT_1436dbd68;
extern "C" __declspec(dllimport) int _strnicmp(const char*, const char*, unsigned long long);
extern "C" void FUN_141b10d00(void* base);
extern "C" void FUN_141b10fc0(void* base);
extern "C" void FUN_141b114b0(void* array);

struct Keyword_140204400 {
    unsigned char pad[0x20];
};

struct LocalArray_140204400 {
    void* data;              // +0
    void* capacity;          // +8
    unsigned int pad10;          // +0x10
    unsigned int pad14;
    unsigned int size;           // +0x18
    unsigned char unused[4];
};

struct KeywordOwner_140204400 {
    void** vtable;
};

struct ObjectRef_140204400 {
    unsigned char pad00[0x50];
    KeywordOwner_140204400 keywordSource;  // +0x50
};

void* FUN_140204400(ObjectRef_140204400& refr)
{
    int zero = 0;
    Keyword_140204400* found = nullptr;
    LocalArray_140204400 keywords;
    keywords.data = nullptr;
    keywords.capacity = nullptr;
    keywords.pad10 = (unsigned int)zero;
    FUN_141b10d00(&keywords.size);

    void** vtable = *(void***)&refr.keywordSource;
    ((void(__fastcall*)(void*, void*, int))vtable[2])(&refr.keywordSource, &keywords, 0);

    Keyword_140204400** begin = (Keyword_140204400**)keywords.capacity;
    if (keywords.size == 0)
        begin = nullptr;
    Keyword_140204400** end = nullptr;
    if (keywords.size != 0)
        end = (Keyword_140204400**)keywords.capacity + keywords.size;
    (void)zero;
    for (; begin != end; ++begin) {
        Keyword_140204400* keyword = *begin;
        if (keyword == nullptr)
            continue;
        const char* prefix = DAT_1436dbd68;
        unsigned long long length = strlen(prefix);
        const unsigned long long& lengthRef = length;
        void** kvtable = *(void***)keyword;
        const char* name = ((const char*(__fastcall*)(Keyword_140204400*))kvtable[0x1d0 / 8])(keyword);
        if (_strnicmp(name, prefix, lengthRef) == 0) {
            found = keyword;
            break;
        }
    }

    if (keywords.capacity != nullptr) {
        FUN_141b114b0(&keywords);
        keywords.size = 0;
    }
    FUN_141b10fc0(&keywords.size);
    return found;
}
}   // namespace f4m_140204400

// @f4 0x140204520
namespace f4m_140204520 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

struct Result0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

Result0* FUN_140154b60(unsigned __int64, unsigned int);

unsigned char FUN_140204520(Object* apThis)
{
	Result0* r0 = FUN_140154b60(apThis->ue0, 0x52544e43);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140204520

// @f4 0x140204580
namespace f4m_140204580 {
struct BGSKeyword;
struct TESObjectCELL;
struct ActorValueSink;

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct SinkStorage
{
    ActorValueSink** entries;
    uint32_t capacity;
};

struct SinkArray
{
    SinkStorage storage;
    uint32_t count;
};

struct ActorValueEventSource
{
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    uint32_t lockOwner;
    uint32_t lockCount;
    bool notifying;
};

struct __declspec(align(16)) Point3A
{
    float x;
    float y;
    float z;
};

struct TESObjectREFR
{
    FormHeader form;
    const void* handleVtable;
    uint32_t packedRefCount;
    const void* activeGraphSinkVtable;
    const void* animationGraphSinkVtable;
    const void* inventorySinkVtable;
    const void* animationManagerVtable;
    const void* keywordVtable;
    const void* actorValueVtable;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    Point3A rotation;
    Point3A position;
    FormHeader* baseObject;
};

BGSKeyword* FUN_140204400(TESObjectREFR* reference);
void FUN_140481020(TESObjectREFR* source, TESObjectREFR* target, BGSKeyword* keyword);

void FUN_140204580(TESObjectREFR* target, TESObjectREFR* source)
{
    BGSKeyword* keyword = FUN_140204400(source);
    if (target->baseObject->type == 0x37 && keyword)
    {
        FUN_140481020(source, target, keyword);
    }
}
}   // namespace f4m_140204580

// @f4 0x1402045d0
namespace f4m_1402045d0 {
void* FUN_140204400(void*);
void FUN_140481020(void*, int, void*);

void FUN_1402045d0(void* object)
{
    void* result = FUN_140204400(object);
    if (result != 0) {
        FUN_140481020(object, 0, result);
    }
}
}   // namespace f4m_1402045d0

// @f4 0x140204b30
namespace f4m_140204b30 {
struct HandleRefObject_140204b30
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct BaseForm_140204b30
{
    char pad00[0x1A];
    uint8_t formType;
};

struct Reference_140204b30
{
    char pad000[0x20];
    HandleRefObject_140204b30 handleRef;   // 0x20
    char pad30[0xE0 - 0x30];
    BaseForm_140204b30* baseForm;          // 0xE0
};

struct Component_140204b30
{
    uint64_t unk00;
    void* data;
};


struct RefList_140204b30 {};

void FUN_14000ab60(const uint32_t* handle, Reference_140204b30** reference);
void* FUN_1401f7950(void* inner, Reference_140204b30* reference);
Component_140204b30* FUN_140154b60(void* form, uint32_t type);
void FUN_14021ee80(RefList_140204b30* list, Reference_140204b30** reference);

class Visitor_140204b30
{
public:
    int FUN_140204b30(const uint32_t* handle);

    void** context;
    RefList_140204b30* listA;
    RefList_140204b30* listB;
};

int Visitor_140204b30::FUN_140204b30(const uint32_t* handle)
{
    Reference_140204b30* found = 0;
    FUN_14000ab60(handle, &found);
    Reference_140204b30* reference = found;
    if (reference)
    {
        if (FUN_1401f7950(*context, reference))
        {
            if (reference->baseForm->formType == 0x37)
            {
                Reference_140204b30* r = reference;
                FUN_14021ee80(listA, &r);
            }
            else
            {
                Component_140204b30* component = FUN_140154b60(reference->baseForm, 'RTNC');
                if (component && component->data)
                    {
                        Reference_140204b30* r = reference;
                        FUN_14021ee80(listB, &r);
                    }
            }
        }
        HandleRefObject_140204b30* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_140204b30

// @f4 0x140204d90
namespace f4m_140204d90 {
extern float DAT_1436dbe70;
extern float DAT_1436dbe88;
extern float DAT_1458df60c;

uint8_t FUN_1401f3000();

void FUN_140204d90()
{
    if (FUN_1401f3000() != 0) {
        DAT_1458df60c = DAT_1436dbe88;
        return;
    }
    DAT_1458df60c = DAT_1436dbe70;
}
}   // namespace f4m_140204d90

// @f4 0x140204e80
namespace f4m_140204e80 {
extern "C" bool FUN_1401fc4e0(void* self, void* arg);
extern "C" void FUN_1401c8070(void* self, void* arg);

extern "C" int FUN_140204e80(void* self, void* arg)
{
    if (FUN_1401fc4e0(arg, arg)) {
        void* p = *reinterpret_cast<void**>(self);
        FUN_1401c8070(reinterpret_cast<uint8_t*>(p) + 0x38, arg);
    }
    return 1;
}
}   // namespace f4m_140204e80

// @f4 0x140204ed0
namespace f4m_140204ed0 {
struct SettingReader;
struct SettingKey;

struct NumericSettingRequest
{
    float* result;
    const SettingKey* key;
};

void FUN_14022b0f0(SettingReader* reader, NumericSettingRequest* request);

void FUN_140204ed0(SettingReader* reader, uint32_t* result, const SettingKey* key)
{
    float value = 0.0f;
    NumericSettingRequest request = { &value, key };
    FUN_14022b0f0(reader, &request);
    const float zero = 0.0f;
    float rounded = static_cast<float>(static_cast<int32_t>(value));
    if (!(rounded - value >= zero))
    {
        rounded += 1.0f;
    }
    *result = static_cast<uint32_t>(!(rounded >= zero) ? zero : rounded);
}
}   // namespace f4m_140204ed0

// @f4 0x140204f70
namespace f4m_140204f70 {
// src: reasoned name unknown; kept as the placeholder.

extern float DAT_1436dc140;

// The object whose mode decides the weight.
class Mode140204f70 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual int GetMode();
};

struct Holder140204f70 {
    uint8_t unk00[0x58];
    Mode140204f70* pMode;
};

class Item140204f70 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void* GetBase();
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
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual int GetValue(int aiKind);

    uint32_t QType() const { return ucType; }

    uint8_t unk008[0x108 - 0x008];
    uint8_t ucFlags;
    uint8_t unk109[0x138 - 0x109];
    Holder140204f70* pHolder;
    uint8_t unk140[0x158 - 0x140];
    uint32_t ucType : 8;
    uint32_t unk159 : 24;
    uint8_t unk15c[0x160 - 0x15c];
    int iValue;
};

// Totals of a pass over items: a weighted count and a value sum.
struct Totals140204f70 {
    float* pfWeight;
    int* piValue;

    uint32_t FUN_140204f70(Item140204f70* apItem);
};

// Adds one item to the totals; disabled items are skipped. Always continues.
uint32_t Totals140204f70::FUN_140204f70(Item140204f70* apItem)
{
    if (apItem && !(apItem->ucFlags & 1)) {
        if (apItem->pHolder && apItem->pHolder->pMode->GetMode() == 1)
            *pfWeight = DAT_1436dc140 + *pfWeight;
        else
            *pfWeight += 1.0f;
        bool bOwnValue = false;
        if (apItem->GetBase()) {
            switch (apItem->ucType) {
            case 5:
            case 6:
            case 10:
                break;
            default:
                bOwnValue = true;
                break;
            }
        }
        if (bOwnValue)
            *piValue += apItem->iValue;
        else
            *piValue += apItem->GetValue(3);
    }
    return 0;
}
}   // namespace f4m_140204f70
