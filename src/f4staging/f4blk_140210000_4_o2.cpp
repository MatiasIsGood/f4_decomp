// src/f4staging/f4blk_140210000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140214030
namespace f4m_140214030 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

enum FormType { kFormList = 0x5e, kMaterialType = 0x66 };
class BGSMaterialType : public TESForm {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int id);
    bool IsDescendant(const BGSMaterialType* parent) const;
};
namespace Workshop { struct MatchMaterial; }
class BGSListForm : public TESForm {
public:
    // Walk the list in order, stopping when the visitor finds a match.
    void FUN_140225900(const Workshop::MatchMaterial& visit);
};
class BGSDefaultObject : public TESForm {
public:
    TESForm* form;
};

namespace Workshop {
struct MatchMaterial {
    bool& matched;
    BGSMaterialType*& material;

    bool operator()(const TESForm* entry) const
    {
        const BGSMaterialType* parent = entry && entry->formType == kMaterialType ?
            static_cast<const BGSMaterialType*>(entry) : 0;
        matched = material->IsDescendant(parent);
        return !matched;
    }
};

// src: PC_PDB_2019 0x140214030
bool IsMatchingMaterial(unsigned int materialID, const BGSDefaultObject& defaultObject)
{
    bool matched = false;
    BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialID);
    if (defaultObject.form && material) {
        if (defaultObject.form->formType == kFormList) {
            MatchMaterial visit = { matched, material };
            static_cast<BGSListForm*>(defaultObject.form)->FUN_140225900(visit);
        } else {
            TESForm* form = defaultObject.form;
            return material->IsDescendant(form->formType == kMaterialType ? static_cast<BGSMaterialType*>(form) : 0);
        }
    }
    return matched;
}
}
}   // namespace f4m_140214030

// @f4 0x1402140d0
namespace f4m_1402140d0 {
struct Form_1402140d0
{
    char pad00[0x1a];
    uint8_t type;       // 0x1a
};

struct Target_1402140d0
{
    bool FUN_1404b3540(Form_1402140d0* form);
};

struct Closure_1402140d0
{
    bool* result;                   // 0x00
    Target_1402140d0** target;      // 0x08

    int FUN_1402140d0(Form_1402140d0* form);
};

int Closure_1402140d0::FUN_1402140d0(Form_1402140d0* form)
{
    Form_1402140d0* typed = form && form->type == 0x66 ? form : 0;
    *result = (*target)->FUN_1404b3540(typed);
    return *result == 0;
}
}   // namespace f4m_1402140d0

// @f4 0x140214120
namespace f4m_140214120 {
class hknpBSWorld;
struct hknpCollisionResult;

extern void* DAT_1459d6fd0;
TESObjectREFR* FUN_14063baf0(const hknpBSWorld&, uint32_t);
bool FUN_14020eaa0(TESObjectREFR&);

bool FUN_140214120(const hknpBSWorld& arWorld, const hknpCollisionResult& arHit, bool aHitActors, TESObjectREFR** apHitReference)
{
    const uint8_t* hitBytes = (const uint8_t*)&arHit;
    uint32_t typeA = *(const uint32_t*)(hitBytes + 0x34);
    uint32_t typeB = *(const uint32_t*)(hitBytes + 0x4c);
    TESObjectREFR** hitReferenceOut = apHitReference;
    bool result = true;

    if (!aHitActors)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        typeA &= 0x7f;
        if (typeA == 8 ||
            (uint32_t)(typeA - 0x20) <= 1 ||
            ((typeA - 0x16) & 0xfffffff7) == 0)
        {
            goto Done;
        }

        typeB &= 0x7f;
        if (typeB == 8 ||
            (uint32_t)(typeB - 0x20) <= 1 ||
            ((typeB - 0x16) & 0xfffffff7) == 0)
        {
            goto Done;
        }
    }

    {
        uint32_t bodyId = *(const uint32_t*)(hitBytes + 0x40);
        TESObjectREFR* hitReference = FUN_14063baf0(arWorld, bodyId);

        if (hitReferenceOut != 0)
        {
            *hitReferenceOut = hitReference;
        }

        if (hitReference != 0)
        {
            TESForm* baseForm = *(TESForm**)((uint8_t*)hitReference + 0xe0);
            uint32_t formType = baseForm->cFormType;
            {
                uint32_t& formType_in1 = formType;
                TESObjectREFR* hitReference_in1 = hitReference;
                bool& result_in1 = result;
                formType_in1 += (uint32_t)-0x27;

                if ((formType_in1 & 0xfffffffd) != 0)
                {
                    if (FUN_14020eaa0(*hitReference_in1) ||
                        hitReference_in1 == DAT_1459d6fd0)
                    {
                        result_in1 = true;
                }
                else
                {
                    result_in1 = false;
                    }
                }
            }
        }
        else
        {
            result = false;
        }
    }

Done:
    return result;
}
}   // namespace f4m_140214120

// @f4 0x140214220
namespace f4m_140214220 {
struct Obj_140214220;
int* FUN_141d7f7c0(Obj_140214220* obj, int* out);

class ChunkedQueue14024b590
{
public:
    uint32_t* AddEntry();
};

struct Owner_140214220
{
    char pad00[0x90];
    ChunkedQueue14024b590 queue;    // 0x90
};

struct Sink_140214220
{
    Owner_140214220* owner;

    int FUN_140214220(Obj_140214220* obj);
};

int Sink_140214220::FUN_140214220(Obj_140214220* obj)
{
    if (obj)
    {
        int status;
        int* value = FUN_141d7f7c0(obj, &status);
        uint32_t* entry = owner->queue.AddEntry();
        if (entry)
            *entry = *value;
    }
    return 0;
}
}   // namespace f4m_140214220

// @f4 0x140214e10
namespace f4m_140214e10 {
struct Point3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
	float pad0C;  // 0C
};

struct Object;

void FUN_140200080(Object* a_object, void* a_arg, Point3& a_position);  // position

extern float DAT_1436dbd20;  // range

bool FUN_140214e10(Object* a_lhs, Object* a_rhs)
{
	Point3 lhs;
	FUN_140200080(a_lhs, 0, lhs);
	Point3 rhs;
	FUN_140200080(a_rhs, 0, rhs);
	float dx = lhs.x - rhs.x;
	float dy = lhs.y - rhs.y;
	float dz = lhs.z - rhs.z;
	float distanceSq = dx * dx + dy * dy + dz * dz;
	return distanceSq <= DAT_1436dbd20 * DAT_1436dbd20;
}
}   // namespace f4m_140214e10

// @f4 0x140214f60
namespace f4m_140214f60 {
void FUN_140227de0(void*, void*);

int FUN_140214f60(void* apArg1, void* apArg2)
{
    FUN_140227de0(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140214f60

// @f4 0x140214fa0
namespace f4m_140214fa0 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void* FUN_14008b090(const void* extraData);
extern "C" void FUN_1401fc6f0(void* self);
extern "C" void* DAT_1458dff40;

struct Cls_140214fa0 {
    uint8_t unk00[8];
};

struct RefCounted_140214fa0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Extra_140214fa0 {
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" int FUN_140214fa0(void** self, Cls_140214fa0* obj)
{
    void* result = nullptr;
    FUN_14000ab60(&obj->unk00[8], &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (*reinterpret_cast<void**>(obj) == DAT_1458dff40) {
            Extra_140214fa0* extra = reinterpret_cast<Extra_140214fa0*>(ptr);
            void* resolved = FUN_14008b090(extra->unk100);
            if (*self == resolved) {
                void** vtbl = *reinterpret_cast<void***>(ptr);
                void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(ptr);
                if (r != nullptr) {
                    FUN_1401fc6f0(r);
                }
            }
        }
        RefCounted_140214fa0* rc = reinterpret_cast<RefCounted_140214fa0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140214fa0
