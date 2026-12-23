// src/f4staging/f4blk_142410000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14241b340
namespace f4m_14241b340 {
// Does nothing (an empty override or callback).
void FUN_14241b340()
{
}
}   // namespace f4m_14241b340

// @f4 0x14241b350
namespace f4m_14241b350 {
// Does nothing (an empty override or callback).
void FUN_14241b350()
{
}
}   // namespace f4m_14241b350

// @f4 0x14241b360
namespace f4m_14241b360 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_14241b360()
{
    return 0x1;
}
}   // namespace f4m_14241b360

// @f4 0x14241b780
namespace f4m_14241b780 {
// Always false (a trivial override).
bool FUN_14241b780()
{
    return false;
}
}   // namespace f4m_14241b780

// @f4 0x14241ba40
namespace f4m_14241ba40 {
// Always false (a trivial override).
bool FUN_14241ba40()
{
    return false;
}
}   // namespace f4m_14241ba40

// @f4 0x14241ba50
namespace f4m_14241ba50 {
// Always false (a trivial override).
bool FUN_14241ba50()
{
    return false;
}
}   // namespace f4m_14241ba50

// @f4 0x14241bb00
namespace f4m_14241bb00 {
// Always false (a trivial override).
bool FUN_14241bb00()
{
    return false;
}
}   // namespace f4m_14241bb00

// @f4 0x14241bb10
namespace f4m_14241bb10 {
// Always false (a trivial override).
bool FUN_14241bb10()
{
    return false;
}
}   // namespace f4m_14241bb10

// @f4 0x14241bb20
namespace f4m_14241bb20 {
// Always false (a trivial override).
bool FUN_14241bb20()
{
    return false;
}
}   // namespace f4m_14241bb20

// @f4 0x14241bcd0
namespace f4m_14241bcd0 {
// Does nothing (an empty override or callback).
void FUN_14241bcd0()
{
}
}   // namespace f4m_14241bcd0

// @f4 0x14241bce0
namespace f4m_14241bce0 {
// Does nothing (an empty override or callback).
void FUN_14241bce0()
{
}
}   // namespace f4m_14241bce0

// @f4 0x14241bcf0
namespace f4m_14241bcf0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    void Release() const;
};

namespace GFx {

class Sprite;

class TextField : public RefCountNTSImpl {
public:
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280();
    virtual int GetType() const; // +0x288

    void SetCandidateListFont(Sprite* psprite);
};

} // namespace GFx

struct WeakPtrProxy {
    unsigned int RefCount;   // +0x00
    unsigned int pad04;
    GFx::TextField* pObject; // +0x08

    void Release() {
        if (--RefCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
    GFx::TextField* GetObjectAddRef() {
        GFx::TextField* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr_14241bcf0 {
    WeakPtrProxy* pProxy;

    __forceinline GFx::TextField* GetPtr() {
        GFx::TextField* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup_14241bcf0 {
    WeakPtr_14241bcf0 LastFocused; // +0x00
    char pad08[0x58];
}; // size 0x60

struct MovieImpl_14241bcf0 {
    char pad00[0x2978];
    FocusGroup_14241bcf0 FocusGroups[15]; // +0x2978
    char pad2F18[0x3C];
    unsigned char ControllerToGroup[16];  // +0x2F54
};

namespace GFx {
namespace AS3 {
class IMEManager {
public:
    char pad00[0x20];
    MovieImpl_14241bcf0* pMovie; // +0x20
    char pad28[0x58];
    TextField* pTextField;       // +0x80

    Sprite* GetCandidateListSprite();
    void SetCandidateListFont_14241bcf0();
};

void IMEManager::SetCandidateListFont_14241bcf0() {
    if (!pMovie) {
        return;
    }
    TextField* ptf = pTextField;
    if (!ptf) {
        TextField* focused = pMovie->FocusGroups[pMovie->ControllerToGroup[0]].LastFocused.GetPtr();
        if (!focused) {
            return;
        }
        if (focused->GetType() == 4) {
            ptf = focused;
            focused->Release();
        } else {
            focused->Release();
            return;
        }
    }
    Sprite* spr = GetCandidateListSprite();
    if (spr) {
        ptf->SetCandidateListFont(spr);
    }
}
}
}

}
}   // namespace f4m_14241bcf0

// @f4 0x14241bde0
namespace f4m_14241bde0 {
// Does nothing (an empty override or callback).
void FUN_14241bde0()
{
}
}   // namespace f4m_14241bde0

// @f4 0x14241bdf0
namespace f4m_14241bdf0 {
// Does nothing (an empty override or callback).
void FUN_14241bdf0()
{
}
}   // namespace f4m_14241bdf0

// @f4 0x14241be00
namespace f4m_14241be00 {
uint64_t FUN_1420c6790(uint64_t, uint64_t);

void FUN_14241be00(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = value1 - 0x1;
            return;
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            FUN_1420c6790(value1, arg1);
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_14241be00

// @f4 0x14241be30
namespace f4m_14241be30 {
struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	char pad28[0x58];
	unsigned __int64 u80;
};


void FUN_14241be30(Object* apThis)
{
	apThis->u80 = 0;
	apThis->u20 = 0;
}
}   // namespace f4m_14241be30

// @f4 0x14241be40
namespace f4m_14241be40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14241be40(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14241be40

// @f4 0x14241be50
namespace f4m_14241be50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_14241be50(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_14241be50

// @f4 0x14241be60
namespace f4m_14241be60 {
// Always false (a trivial override).
bool FUN_14241be60()
{
    return false;
}
}   // namespace f4m_14241be60

// @f4 0x14241be70
namespace f4m_14241be70 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void FUN_14241be70(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14241be70

// @f4 0x14241be80
namespace f4m_14241be80 {
// Does nothing (an empty override or callback).
void FUN_14241be80()
{
}
}   // namespace f4m_14241be80

// @f4 0x14241be90
namespace f4m_14241be90 {
extern "C" void FUN_142123970(void* self, const char* text);
// src: PC_PDB_2019 0x14241be90
void FUN_14241be90(void* self, const char* text) { FUN_142123970((char*)self + 0x10, text); }
}   // namespace f4m_14241be90

// @f4 0x14241bea0
namespace f4m_14241bea0 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void FUN_1421ab6f0(void*);

void FUN_14241bea0(Object* apArg1)
{
    FUN_1421ab6f0(&apArg1->m60);
}
}   // namespace f4m_14241bea0

// @f4 0x14241beb0
namespace f4m_14241beb0 {
struct RefCountedResource;
void FUN_14210ebf0(RefCountedResource* resource);
void FUN_14210ec90(RefCountedResource* resource);

struct ResourceReference
{
    RefCountedResource* resource;

    void Retain() const
    {
        if (resource)
            FUN_14210ebf0(resource);
    }

    void Release() const
    {
        if (resource)
            FUN_14210ec90(resource);
    }
};

struct ResourceOwner
{
    ResourceReference& StoredResource()
    {
        return *reinterpret_cast<ResourceReference*>(reinterpret_cast<unsigned char*>(this) + 0x50);
    }


    void FUN_14241beb0(ResourceReference& incoming);
};

void ResourceOwner::FUN_14241beb0(ResourceReference& incoming)
{
    incoming.Retain();
    StoredResource().Release();
    StoredResource().resource = incoming.resource;
    incoming.Release();
}
}   // namespace f4m_14241beb0

// @f4 0x14241bf00
namespace f4m_14241bf00 {
// FUN_14241bf00: clears the pointer at +0x20.
// src: reasoned (name unknown)
struct Object_14241bf00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20

    void FUN_14241bf00();
};

void Object_14241bf00::FUN_14241bf00()
{
    value = 0;
}
}   // namespace f4m_14241bf00

// @f4 0x14241bf10
namespace f4m_14241bf10 {
void FUN_1420b9c80(void* first, void* second, void* third);

struct Handle_14241bf10
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct Owner_14241bf10
{
    char pad00[0x20];
    void* unk20;
};

struct Holder_14241bf10
{
    char pad00[0xB8];
    Handle_14241bf10 handle;
};

void FUN_14241bf10(Owner_14241bf10* self)
{
    Handle_14241bf10* handle = &((Holder_14241bf10*)self)->handle;
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        FUN_1420b9c80(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
        handle->flags = 0;
        self->unk20 = 0;
    }
    else
    {
        handle->flags = 0;
        self->unk20 = 0;
    }
}
}   // namespace f4m_14241bf10

// @f4 0x14241bfc0
namespace f4m_14241bfc0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14241bfc0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142f1a690[];
uint8_t* FUN_142122ec0(uint8_t*);
void FUN_142123970(uint8_t*, uint8_t*);

struct Vol14241bfc0_0_uint32_t
{
    uint32_t volatile f;
};

uint64_t FUN_14241bfc0(uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3)
{
    uint32_t v0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142d274a0;
    ((Vol14241bfc0_0_uint32_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x8))->f = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142f1a690;
    FUN_142122ec0((uint8_t*)(a0 + (uint64_t)0x10));
    FUN_142123970((uint8_t*)(a0 + (uint64_t)0x10), (uint8_t*)a2);
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = (uint8_t)0x1;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) = 3;
    if ((a3 != 0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) = 0x1003;
        v0 = a3;
    } else {
        v0 = 0;
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = a1;
    *(uint32_t*)((uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x2c) + 4) = (uint32_t)0x0; *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x2c) = (uint32_t)0x0;
    return a0;
}
}   // namespace f4m_14241bfc0
