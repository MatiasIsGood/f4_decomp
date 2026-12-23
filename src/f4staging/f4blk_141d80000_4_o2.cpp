// src/f4staging/f4blk_141d80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141d84010
namespace f4m_141d84010 {
struct Item_141d84010 {
    char bytes[0x18];
};

// Returns the address of 0x18-byte item `index` of the table at +0x50 of the object's owner (+0x10).
Item_141d84010* FUN_141d84010(const char* object, int index)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x10);
    return *reinterpret_cast<Item_141d84010* const*>(owner + 0x50) + index;
}
}   // namespace f4m_141d84010

// @f4 0x141d84030
namespace f4m_141d84030 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_141d84030(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x48) : 0; }
}   // namespace f4m_141d84030

// @f4 0x141d84050
namespace f4m_141d84050 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_141d84050(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x58) : 0; }
}   // namespace f4m_141d84050

// @f4 0x141d84070
namespace f4m_141d84070 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_141d84070(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x38) : 0; }
}   // namespace f4m_141d84070

// @f4 0x141d84ef0
namespace f4m_141d84ef0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_141d84ef0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_141d84ef0

// @f4 0x141d84f00
namespace f4m_141d84f00 {
struct Obj {
    char m_pad_0[0x10];
    void* m_v;
};

extern "C" void FUN_141d72680(unsigned __int64, void*);
void FUN_141d84f00(Obj* self, unsigned __int64 a) { FUN_141d72680(a, self->m_v); }
}   // namespace f4m_141d84f00

// @f4 0x141d84f20
namespace f4m_141d84f20 {
// src: PC_PDB_2019 0x141d84f20
// bhkRagdollSystem::LoadBinary -- virtual slot 27

class NiStream {};
class hkClass {};

extern "C" hkClass const& FUN_1418baa30();

namespace bhkStream {
    unsigned int LoadBinary(NiStream& stream, void*& out, hkClass const& klass);
}

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unknown1();
    virtual void unknown2();
    virtual void deleteThisReferencedObject() const;

    union {
        struct {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        mutable volatile long m_sizeAndCount;
    };

    void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }
};

class bhkRagdollSystem {
public:
    virtual void LoadBinary(NiStream& arStream);
    char pad[8];
    hkReferencedObject* m_pkSystemData;  // offset 0x10
};

void bhkRagdollSystem::LoadBinary(NiStream& arStream)
{
    void* psystemData = nullptr;
    bhkStream::LoadBinary(arStream, psystemData, FUN_1418baa30());
    hkReferencedObject* old = static_cast<hkReferencedObject*>(m_pkSystemData);
    hkReferencedObject* fresh = static_cast<hkReferencedObject*>(psystemData);
    if (old && old != fresh)
        old->removeReference();
    m_pkSystemData = fresh;
}
}   // namespace f4m_141d84f20

// @f4 0x141d84fb0
namespace f4m_141d84fb0 {
void FUN_141b94a50();

void FUN_141d84fb0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141d84fb0

// @f4 0x141d84fc0
namespace f4m_141d84fc0 {
void FUN_141b94a60();

void FUN_141d84fc0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141d84fc0

// @f4 0x141d84fd0
namespace f4m_141d84fd0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 FUN_1418baa30();
void FUN_141dba420(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_141d84fd0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	unsigned __int64 r0 = FUN_1418baa30();
	FUN_141dba420(auiArg1, v0, r0);
}
}   // namespace f4m_141d84fd0
