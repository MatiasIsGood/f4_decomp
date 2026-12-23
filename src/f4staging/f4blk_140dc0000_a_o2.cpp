// src/f4staging/f4blk_140dc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140dca3e0
namespace f4m_140dca3e0 {
class Actor;
class ActorValueInfo;
class BGSObjectInstance;
class HitData;

// src: PC_PDB_2019 0x140dc9790
class BGSBodyPart {
public:
    // Only the fields used by the limb predicate are mapped here.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    const ActorValueInfo* actorValue;
    uint64_t : 64;
    uint32_t : 32;
    uint8_t flags;
    uint8_t limb;
};

// src: PC_PDB_2019 0x1402adb60
namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    kTorso = 0
};
}

// src: Paged arena for the limbs already queued for dismemberment.
class LimbArena {
    typedef BGSBodyPartDefs::LIMB_ENUM Limb;

    struct Page {
        Limb limbs[32];
        Page* next;
    };

public:
    struct Iterator {
        Limb* limb;
        Page* page;

        explicit Iterator(Limb* end) : limb(end), page(nullptr) {}
        Iterator(Page* owner, Limb* first) : limb(owner ? first : nullptr), page(owner) {}

    };

    Iterator Begin() const
    {
        return first == last ? End() : Iterator(head, first);
    }

    Iterator End() const
    {
        return Iterator(EndPosition());
    }

    Limb* EndPosition() const
    {
        return EndLimb(tail, last);
    }

private:
    static Limb* EndLimb(Page* page, Limb* limb)
    {
        if (page && limb >= page->limbs + 32) {
            Page* next = page->next;
            if (next)
                limb = next->limbs;
        }
        return limb;
    }

    uint64_t : 64;
    Page* head;
    uint64_t : 64;
    Page* tail;
    uint64_t : 64;
    Limb* last;
    Limb* first;
};

class LimbResultHandler;

// src: PC_PDB_2019 0x140dca3e0
struct lambda_bc9255b12e996b8e22f39a5cd82a7c46 {
    const LimbArena& queuedLimbs;
    const bool& headOnly;
    bool& dismember;
    bool& explode;
    const bool& allowExplosion;
    Actor* actor;
    const HitData& hitData;
    const BGSObjectInstance& weapon;
    const bool& forceDismember;
    const LimbResultHandler& handleResult;

    bool operator()(const BGSBodyPart& arBodyPart) const;
};

void CheckLimbExplodeOrDismember(Actor* actor, const BGSBodyPart* bodyPart, const HitData& hitData,
                                const BGSObjectInstance& weapon, bool forceDismember, bool& explode,
                                bool& dismember); // src: PC_PDB_2019 0x140dc9790
void FUN_140dc9b40(const LimbResultHandler& handler, const BGSBodyPart& bodyPart, bool explode,
                   bool dismember, bool allowExplosion, bool forceDismember);

// src: PC_PDB_2019 0x140dca3e0
bool lambda_bc9255b12e996b8e22f39a5cd82a7c46::operator()(const BGSBodyPart& arBodyPart) const
{
    if (!arBodyPart.limb || !arBodyPart.actorValue)
        return true;

    const BGSBodyPartDefs::LIMB_ENUM limb = static_cast<BGSBodyPartDefs::LIMB_ENUM>(arBodyPart.limb);
    const LimbArena& arena = queuedLimbs;
    const auto& begin = arena.Begin();
    auto* part = begin.limb;
    auto* page = begin.page;
    const auto* end = arena.EndPosition();
    bool alreadyQueued;
    for (;;) {
        if (part == end) {
            alreadyQueued = false;
            break;
        }
        if (*part == limb) {
            alreadyQueued = true;
            break;
        }
        ++part;
        if (part >= page->limbs + 32) {
            page = page->next;
            if (page)
                part = page->limbs;
        }
    }

    const uint8_t kIsHead = 0x10; // src: Head restriction on additional limb processing.
    const bool canProcess = !headOnly || (arBodyPart.flags & kIsHead) != 0;
    if (!alreadyQueued && canProcess) {
        dismember = alreadyQueued;
        explode = allowExplosion;
        CheckLimbExplodeOrDismember(actor, &arBodyPart, hitData, weapon,
                                    forceDismember, explode, dismember);
        FUN_140dc9b40(handleResult, arBodyPart, explode, dismember,
                      allowExplosion, forceDismember);
    }
    return true;
}
}   // namespace f4m_140dca3e0

// @f4 0x140dca8b0
namespace f4m_140dca8b0 {
char* FUN_141daae30(char*, uint32_t, char*, char*);
void FUN_141da6c30(char*, char*);
char* FUN_141bb33a0(char*, char*);
void FUN_141bb14c0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dca8b0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* result3 = FUN_141daae30(arg1, 0, (value1 + 0x70), value2);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg0);
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>((value4 + 0x148));
            FUN_141da6c30(result3, value5);
            char* value7 = *reinterpret_cast<char**>((arg0 + 0x20));
            *reinterpret_cast<uint8_t*>(value7) = 1;
        }
    }
    char* value10 = *reinterpret_cast<char**>((arg1 + 0x140));
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* result12 = FUN_141bb33a0(value10, value11);
        FUN_141bb14c0(arg1, result12);
    }
    return 0;
}
}   // namespace f4m_140dca8b0

// @f4 0x140dca930
namespace f4m_140dca930 {
extern unsigned char DAT_146723118[];
void FUN_141b97a60(void*, void*);

int FUN_140dca930(void* apArg1, void* apArg2)
{
    FUN_141b97a60(apArg2, DAT_146723118);
    return 0;
}
}   // namespace f4m_140dca930

// @f4 0x140dca950
namespace f4m_140dca950 {
extern unsigned char DAT_146723118[];
void FUN_141b97a60(void*, void*);

int FUN_140dca950(void* apArg1)
{
    FUN_141b97a60(apArg1, DAT_146723118);
    return 0;
}
}   // namespace f4m_140dca950

// @f4 0x140dca980
namespace f4m_140dca980 {
extern int FUN_140165ba0(void* object, void* data);

// src: reasoned name; resolves the lookup value for a selector, falling back to the selector itself.
// The lookup operates on the field at offset 0x30 of the object.
int ResolveSelectorValue(unsigned int selector, void* object, void* data)
{
    int value = FUN_140165ba0(&((unsigned char*)object)[0x30], data);
    switch (selector) {
    case 0: return value;
    case 1:
        if (value != 0) return value;
        break;
    case 3:
        if (value == 2) return value;
        break;
    }
    return selector;
}
}   // namespace f4m_140dca980

// @f4 0x140dcac70
namespace f4m_140dcac70 {
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern uint32_t DAT_1437925c0;
extern void* DAT_1458e0ad8;
bool FUN_141d89040(void* table, const BSFixedString& name, uint32_t* out) throw();

uint64_t FUN_140dcac70()
{
    if (DAT_1437925c0 == 0x40) {
        void* table = DAT_1458e0ad8;
        bool missing = !FUN_141d89040(table, BSFixedString("L_FXCOLLIDER"), &DAT_1437925c0);
        uint32_t bit = DAT_1437925c0;
        if (missing)
            bit = 0;
        DAT_1437925c0 = bit;
    }
    return (1ull << DAT_1437925c0) | 0x1027413631full;
}
}   // namespace f4m_140dcac70

// @f4 0x140dcad00
namespace f4m_140dcad00 {
// The object's virtual table; slot 192 is at +0x600.  src: reasoned name
struct ObjectVtbl {
    void* m_pad000[192];
    bool (*Check)(void* pSelf, bool bFlag);   // +0x600
};

// The object reached through the owner.  src: reasoned name
struct CheckedObject {
    ObjectVtbl* m_pVTable;   // +0x00
    uint8_t m_pad008[8];
    uint32_t m_uField10;     // +0x10
};

// The owner holding the object pointer.  src: reasoned name
struct OwnerObject {
    CheckedObject* m_pField00;   // +0x00
};

// Tests whether the object may be used.  src: reasoned name
bool FUN_140dcad00(OwnerObject* self)
{
    CheckedObject* pObject = self->m_pField00;
    if (!pObject)
        goto accepted;

    {
        uint32_t uFlags = pObject->m_uField10;
        uint8_t bit11 = (uint8_t)(uFlags >> 11) & 1;
        uint8_t bit5 = (uint8_t)(uFlags >> 5) & 1;

        if (bit11 || bit5 || pObject->m_pVTable->Check(pObject, true))
            return false;
    }

accepted:
    return true;
}
}   // namespace f4m_140dcad00

// @f4 0x140dcad60
namespace f4m_140dcad60 {
extern "C" {
    void FUN_140d979b0(void* param_rcx, uint32_t param_edx);
}

struct TargetStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

int32_t FUN_140dcad60(TargetStruct* self, TargetStruct* param_rdx)
{
    uint32_t val = param_rdx->unk18;
    void* target = *(void**)((uint8_t*)self);
    FUN_140d979b0(target, val);
    return 1;
}
}   // namespace f4m_140dcad60

// @f4 0x140dcad90
namespace f4m_140dcad90 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcad90(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((value1 + 0x58));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0x58)))[1]((value1 + 0x58));
    return 1;
}
}   // namespace f4m_140dcad90

// @f4 0x140dcadd0
namespace f4m_140dcadd0 {
extern "C" void FUN_14004c8a0(void* object, void** source);

int FUN_140dcadd0(void** pointer, void* source)
{
    if (source != NULL)
    {
        FUN_14004c8a0(*pointer, &source);
    }
    return 1;
}
}   // namespace f4m_140dcadd0

// @f4 0x140dcae00
namespace f4m_140dcae00 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcae00(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[20](value1);
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[5](value4, 0);
    }
    return 1;
}
}   // namespace f4m_140dcae00

// @f4 0x140dcae40
namespace f4m_140dcae40 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcae40(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[20](value1);
        char* value4 = *reinterpret_cast<char**>(arg0);
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[5](value4, 0);
    }
    return 1;
}
}   // namespace f4m_140dcae40

// @f4 0x140dcaea0
namespace f4m_140dcaea0 {
extern __declspec(thread) unsigned char DAT_146a8d539;
extern unsigned char DAT_146544208;
extern void* FUN_141d7f370(void* input);
extern void* FUN_141d7f860(void* node);
extern void FUN_141d6d890(void* object);
extern void FUN_141d6d8f0(void* object);
extern void FUN_141d6d8b0(void* object);
extern void FUN_141d81840(void* node);
extern void* FUN_141b97a10(void* input, void* type);
extern void FUN_141da6c30(void* object, unsigned int flags);

struct OwnershipHandle
{
    void* object;
    unsigned int mode;

};

// src: reasoned name; replaces an ownership handle from an input node and marks the node processed.
int ReplaceOwnershipHandleFromInput(OwnershipHandle** destination, void* input)
{
    void* node = FUN_141d7f370(input);
    if (node) {
        void* replacement = FUN_141d7f860(node);
        unsigned int mode = 1;
        if (!DAT_146a8d539) {
            if (replacement)
                FUN_141d6d890(replacement);
        } else {
            replacement = 0;
            mode = 2;
        }
        OwnershipHandle* handle = *destination;
        if (handle->object != replacement) {
            if (handle->object) {
                if (!handle->mode)
                    FUN_141d6d8f0(handle->object);
                else
                    FUN_141d6d8b0(handle->object);
                handle->object = 0;
                handle->mode = 2;
            }
            handle->object = replacement;
            handle->mode = mode;
        } else if (replacement) {
            if (!mode)
                FUN_141d6d8f0(replacement);
            else
                FUN_141d6d8b0(replacement);
        }
        FUN_141d81840(node);
        *reinterpret_cast<unsigned short*>(static_cast<char*>(node) + 0x18) |= 0x80;
    }
    void* specialized = FUN_141b97a10(input, &DAT_146544208);
    if (specialized)
        FUN_141da6c30(specialized, 0);
    return 0;
}
}   // namespace f4m_140dcaea0

// @f4 0x140dcafc0
namespace f4m_140dcafc0 {
extern unsigned char DAT_146544208[];

void* FUN_141b97a10(void*, void*);
void FUN_141da6c00(void*);

int FUN_140dcafc0(void*, void* object)
{
    void* result = FUN_141b97a10(object, DAT_146544208);
    if (result != 0) {
        FUN_141da6c00(result);
    }
    return 0;
}
}   // namespace f4m_140dcafc0

// @f4 0x140dcaff0
namespace f4m_140dcaff0 {
char* FUN_141b97a10(char*, char*);
void FUN_141da6c00(char*);
extern char DAT_146544208[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcaff0(char* arg0)
{
    char* result1 = FUN_141b97a10(arg0, DAT_146544208);
    if (result1 != 0) {
        FUN_141da6c00(result1);
    }
    return 0;
}
}   // namespace f4m_140dcaff0
