// src/f4staging/f4blk_142880000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1428887a0
namespace f4m_1428887a0 {
void FUN_1428887a0(const void* shader, unsigned int flags, char* name, unsigned int capacity)
{
    strcpy_s(name, capacity, "BSEffect");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Tex");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "I");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "Fo");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "Ab");
    if (flags & (1u << 6))
        strcat_s(name, capacity, "Mb");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "Ptcl");
    if (flags & (1u << 8))
        strcat_s(name, capacity, "Sptcl");
    if (flags & (1u << 9))
        strcat_s(name, capacity, "Mem");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "Lit");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "Projuv");
    if (flags & (1u << 12))
        strcat_s(name, capacity, "Soft");
    if ((flags & (1u << 13)) && (flags & (1u << 14)))
        strcat_s(name, capacity, "Grayca");
    else if (flags & (1u << 13))
        strcat_s(name, capacity, "Grayc");
    else if (flags & (1u << 14))
        strcat_s(name, capacity, "Graya");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Notexa");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Mbdecal");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "At");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "Sky");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "Env");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "Pip");
    if (flags & (1u << 21))
        strcat_s(name, capacity, "Rgbfo");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Dist");
    if (flags & (1u << 23))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 24))
        strcat_s(name, capacity, "Envr");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "Envs");
    if (flags & (1u << 26))
        strcat_s(name, capacity, "Eye");
    if (flags & (1u << 27))
        strcat_s(name, capacity, "Uimr");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "D");
    if (flags & (1u << 29))
        strcat_s(name, capacity, "Mi");
    if (flags & (1u << 30))
        strcat_s(name, capacity, "Pma");
}
}   // namespace f4m_1428887a0

// @f4 0x142888af0
namespace f4m_142888af0 {
extern float DAT_146732cb0;
extern float DAT_146732cb4;

void FUN_142888af0(float value, float value2)
{
    DAT_146732cb0 = value;
    DAT_146732cb4 = value2;
}
}   // namespace f4m_142888af0

// @f4 0x142888b10
namespace f4m_142888b10 {
// Does nothing (an empty override or callback).
void FUN_142888b10()
{
}
}   // namespace f4m_142888b10

// @f4 0x142888b20
namespace f4m_142888b20 {
class BSEffectShader;

unsigned int FUN_142888b20(const BSEffectShader*)
{
    return 2u;
}
}   // namespace f4m_142888b20

// @f4 0x142888b30
namespace f4m_142888b30 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142888b30(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142888b30

// @f4 0x142888b40
namespace f4m_142888b40 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142888b40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142888b40

// @f4 0x142888bd0
namespace f4m_142888bd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142888bd0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142888bd0

// @f4 0x142888bf0
namespace f4m_142888bf0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142888bf0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142888bf0

// @f4 0x142888c20
namespace f4m_142888c20 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSEffectShader (src: RTTI)
struct BSEffectShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSEffectShader@@6B@
extern const void* const DAT_1430996c8[];
// src: RTTI vtable ??_7BSEffectShader@@6BBSReloadShaderI@@@
extern const void* const DAT_143099738[];
extern void* DAT_146732ca8;
void FUN_142890d10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSEffectShader vtable)
BSEffectShader* BSEffectShader_ScalarDeletingDestructor(BSEffectShader* object, uint32_t flags)
{
    object->vtable = DAT_1430996c8;
    object->vtableBSReloadShaderI = DAT_143099738;
    DAT_146732ca8 = 0;
    FUN_142890d10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142888c20

// @f4 0x142888e20
namespace f4m_142888e20 {
struct Source_142888e20 {
    void* handle;               // 0x0
    char pad08[0x3c - 0x8];
    uint8_t slot;               // 0x3c
};

struct RenderState_142888e20 {
    char pad00[0x14];
    uint32_t dirtyA;            // 0x14
    uint32_t dirtyB;            // 0x18
    char pad1c[0x3e0 - 0x1c];
    void* pointers[16];         // 0x3e0
    uint32_t slots[16];         // 0x460
};

struct Context_142888e20 {
    char pad[0x1b70];
    RenderState_142888e20 state;
};

extern __declspec(thread) Context_142888e20* DAT_146a8cb20;
extern Context_142888e20* DAT_1461ddc68;

void FUN_142888e20(void* unused, uint32_t index, Source_142888e20* source, uint32_t minSlot)
{
    void* pointer = source ? source->handle : 0;
    RenderState_142888e20& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    if (s.pointers[index] != pointer)
    {
        s.pointers[index] = pointer;
        s.dirtyA |= 1 << index;
    }
    uint32_t slot = source->slot;
    if (slot > minSlot)
        minSlot = slot;
    if (s.slots[index] != minSlot)
    {
        s.slots[index] = minSlot;
        s.dirtyB |= 1 << index;
    }
}
}   // namespace f4m_142888e20

// @f4 0x142888ef0
namespace f4m_142888ef0 {
// BSDistantTreeShaderProperty::CreateClone
// src: PC_PDB_2019 0x142888ef0


class NiCloningProcess;

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) throw() : m_pObject(pObject) { // Q14:
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer<T>& operator=(T* pObject) throw() { // Q14:
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer<T>& operator=(const NiPointer<T>& ptr) throw() { // Q14:
        T* pOld = m_pObject;
        T* pNew = ptr.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

protected:
    T* m_pObject;
};

class NiObject {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* p) {
        MemoryManager::Instance().Deallocate(p, false);
    }

    virtual void _dtorSlot0();
    virtual void DeleteThis() throw(); // Q14:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void IncRefCount() throw() { // Q14:
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int DecRefCount() throw() { // Q14:
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!uiCount) {
            DeleteThis();
        }
        return uiCount;
    }

    unsigned int m_uiRefCount;
    uint32_t pad_0c;
};

class NiSourceTexture : public NiObject {
};

class BSShaderProperty : public NiObject {
public:
    BSShaderProperty() throw(); // Q14:
    void CopyMembers(BSShaderProperty* pDest, NiCloningProcess& kCloning);

    uint8_t pad_10[0x60];
};

class BSDistantTreeShaderProperty : public BSShaderProperty {
public:
    BSDistantTreeShaderProperty() throw() { // Q14:
        m_uiType = 0x4b;
        for (uint32_t i = 0; i < 1; ++i) {
            m_spTextures[i] = 0;
        }
        m_pRenderPass = 0;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(BSDistantTreeShaderProperty* pDest, NiCloningProcess& kCloning) {
        BSShaderProperty::CopyMembers(pDest, kCloning);
        for (uint32_t i = 0; i < 1; ++i) {
            m_spTextures[i] = pDest->m_spTextures[i];
        }
    }

    uint32_t m_uiType;
    NiPointer<NiSourceTexture> m_spTextures[1];
    void* m_pRenderPass;
};

NiObject* BSDistantTreeShaderProperty::CreateClone(NiCloningProcess& kCloning) {
    BSDistantTreeShaderProperty* pClone = new BSDistantTreeShaderProperty();
    CopyMembers(pClone, kCloning);
    return pClone;
}
}   // namespace f4m_142888ef0

// @f4 0x142888ff0
namespace f4m_142888ff0 {
// The engine's reference-counted base object.  src: modding community
class NiRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer to a reference-counted object.  src: modding community
template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& other) {
        T* old = object;
        T* incoming = other.object;
        if (old != incoming) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    T* object;
};

struct CopyBase;
void FUN_1427bb730(CopyBase* target, const CopyBase* source);

// A copyable object with a counted pointer at 0x78.
struct CopyTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    NiPointer<NiRefObject> shared;
};

// Copies the base part, then shares other's counted object.
void FUN_142888ff0(CopyTarget* target, const CopyTarget* source) {
    FUN_1427bb730(reinterpret_cast<CopyBase*>(target), reinterpret_cast<const CopyBase*>(source));
    target->shared = source->shared;
}
}   // namespace f4m_142888ff0
