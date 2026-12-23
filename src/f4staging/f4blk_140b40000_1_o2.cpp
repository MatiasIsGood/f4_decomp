// src/f4staging/f4blk_140b40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140b41160
namespace f4m_140b41160 {
namespace Scaleform
{
namespace GFx
{
    class Movie;

    class Value
    {
    public:
        enum ValueTypeControl
        {
            VTC_ManagedBit = 0x40,
            VTC_TypeMask = 0x8f
        };
        enum ValueType
        {
            VT_Undefined = 0,
            VT_UInt = 4,
            VT_DisplayObject = 10
        };

        class ObjectInterface
        {
        public:
            virtual ~ObjectInterface();

            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
            void ObjectRelease(Value* val, void* pobj) throw();

            Movie* pMovieRoot;  // 0x08
        };

        Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
        Value(unsigned int v) throw() : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = v; }
        ~Value() throw()
        {
            if (IsManagedValue())
                ReleaseManagedValue();
        }

        bool IsManagedValue() const { return (Type >> 6) & 1; }
        bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
        void ReleaseManagedValue() throw() { pObjectInterface->ObjectRelease(this, mValue.pData); }
        bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs) throw()
        {
            return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
        }

        ObjectInterface* pObjectInterface;  // 0x00
        unsigned int Type;                  // 0x08
        union ValueUnion { unsigned int UInt; int Int; double Number; const char* pString; void* pData; } mValue;  // 0x10
        void* pAux;                         // 0x18
    };
}
}

class BGSChargenUtils
{
public:
    void CopyFromCharacterPreset(unsigned int auiPreset) throw();
};

extern BGSChargenUtils* DAT_145a67420[];
extern unsigned int DAT_145a67440;

class LooksMenu
{
public:
    void CommitCharacterPresetChange(unsigned int aNewPreset) throw();
protected:
    void InitializeBoneRegions() throw();

    char pad00[0x20];
    Scaleform::GFx::Value root;     // 0x20
};

// src: PC_PDB_2019 0x140b41160
void LooksMenu::CommitCharacterPresetChange(unsigned int aNewPreset) throw()
{
    DAT_145a67420[DAT_145a67440]->CopyFromCharacterPreset(aNewPreset);
    InitializeBoneRegions();
    Scaleform::GFx::Value arg(aNewPreset);
    root.Invoke("onCommitCharacterPresetChange", 0, &arg, 1);
}
}   // namespace f4m_140b41160

// @f4 0x140b41210
namespace f4m_140b41210 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
static_assert(sizeof(BSTArray<unsigned char>) == 0x18, "Indexed facial region array layout");

class NiCamera {
public:
    bool WindowPointToRay(long x, long y, NiPoint3& origin, NiPoint3& direction, float width, float height) const;
};

class PlayerCamera {
public:
    unsigned char cameraState[0x140];
    NiCamera* camera;
};

enum SEX : unsigned int { kMale = 0, kFemale = 1 };
class Actor;

class TESForm {
protected:
    enum { kActorReference = 0x41 };
    unsigned char formState[0x1A];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

class Actor : public TESObjectREFR {
public:
    SEX GetSex() const;
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == kActorReference ? static_cast<Actor*>(this) : nullptr;
}

namespace BSFaceGenUtils {
enum PickFaceGeomType { kNoFace, kFace, kBoneRegion };
PickFaceGeomType PickFaceRegion(TESObjectREFR* reference, const NiPoint3& origin, const NiPoint3& direction,
    unsigned int& regionIndex, const BSTArray<unsigned char>& mask, unsigned int maskWidth, bool pickSkin);
}

extern PlayerCamera* DAT_145aa4358;
extern unsigned int DAT_146541f68;
extern unsigned int DAT_146541f6c;
extern float DAT_14377e198;
extern float DAT_14377e19c;
extern TESObjectREFR* DAT_145a67400;
extern TESObjectREFR* DAT_145a67408;
extern unsigned int DAT_145a67440;
extern unsigned int DAT_145a67430;
extern unsigned int DAT_14377e16c;
extern BSFaceGenUtils::PickFaceGeomType DAT_145a67444;
extern unsigned int DAT_145a67448[2];
extern BSTArray<unsigned char> DAT_145a674b0[2];

class LooksMenu {
public:
    static void ThrowPick();
};

namespace {
const unsigned int kLastFacePickMode = 2;
const unsigned int kEyeRegionMode = 3;
const unsigned int kNoRegion = UINT32_MAX;
}

// src: PC_PDB_2019 0x140b41210
void LooksMenu::ThrowPick()
{
    NiPoint3 origin;
    NiPoint3 direction;
    DAT_145aa4358->camera->WindowPointToRay(static_cast<long>(DAT_14377e198), static_cast<long>(DAT_14377e19c),
        origin, direction, static_cast<float>(DAT_146541f68), static_cast<float>(DAT_146541f6c));

    TESObjectREFR* reference = DAT_145a67440 && DAT_145a67408 ? DAT_145a67408 : DAT_145a67400;

    if (reference && reference->AsActor()) {
        const SEX sex = static_cast<Actor*>(reference)->GetSex();
        DAT_14377e16c = 0;
        DAT_145a67444 = BSFaceGenUtils::PickFaceRegion(reference, origin, direction, DAT_14377e16c,
            DAT_145a674b0[sex], DAT_145a67448[sex], DAT_145a67430 != kEyeRegionMode);
    }

    if (DAT_145a67444 == BSFaceGenUtils::kFace) {
        if (DAT_145a67430 > kLastFacePickMode) {
            DAT_145a67444 = BSFaceGenUtils::kNoFace;
            DAT_14377e16c = kNoRegion;
            return;
        }
    } else if (DAT_145a67444 == BSFaceGenUtils::kBoneRegion) {
        return;
    }
    DAT_14377e16c = kNoRegion;
}
}   // namespace f4m_140b41210

// @f4 0x140b41360
namespace f4m_140b41360 {
struct CountHolder { char pad[0x10]; uint32_t count; };
struct SlotOwner { char pad[0x70]; CountHolder* holder; };

struct ListArg {
    uint64_t data;
    uint32_t flags;
    union { uint32_t small; uint64_t wide; } size;
};

struct Reader {
    char pad20[0x20];
    void* ctx;
    uint32_t mode;
    char pad2c[4];
    void* stream;
};

extern uint32_t DAT_145a67440;
extern SlotOwner* DAT_145a67420[];

void FUN_140b41580(Reader* self);
void FUN_1420d05e0(void* ctx, void* stream, const char* name, ListArg* arg, bool flag);
void FUN_1420b9c80(uint64_t data, ListArg* arg, uint64_t size);
void FUN_1420b1d20(void* ctx, void* stream, void* a, const char* name, void* b, void* c, bool flag);

static inline bool IsWriteMode(uint32_t m) { return (m & 0x8f) == 0xa; }
static inline bool HasBit6(uint32_t f) { return ((f >> 6) & 1) != 0; }

void FUN_140b41360(Reader* self)
{
    FUN_140b41580(self);
    CountHolder* h = DAT_145a67420[DAT_145a67440]->holder;
    ListArg arg;
    uint32_t n = h ? h->count : 0;
    arg.size.small = n;
    arg.data = 0;
    arg.flags = 4;
    FUN_1420d05e0(self->ctx, self->stream, "characterPresetCount", &arg, IsWriteMode(self->mode));
    if (HasBit6(arg.flags))
        FUN_1420b9c80(arg.data, &arg, arg.size.wide);
    FUN_1420b1d20(self->ctx, self->stream, 0, "InitList", 0, 0, IsWriteMode(self->mode));
}
}   // namespace f4m_140b41360
