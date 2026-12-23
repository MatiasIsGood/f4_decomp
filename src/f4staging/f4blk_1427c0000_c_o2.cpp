// src/f4staging/f4blk_1427c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1427cc000
namespace f4m_1427cc000 {
extern float DAT_142c5b73c;
struct Object_1427cc000 {
    char pad00[0xb5];
    uint8_t level;  // B5
};

// The byte at +0xb5 as a float, scaled by the constant at 0x142c5b73c.
float FUN_1427cc000(Object_1427cc000* object)
{
    return static_cast<float>(object->level) * DAT_142c5b73c;
}
}   // namespace f4m_1427cc000

// @f4 0x1427cc020
namespace f4m_1427cc020 {
class BSEffectShaderProperty;

unsigned int FUN_1427cc020(const BSEffectShaderProperty*)
{
    return 1u;
}
}   // namespace f4m_1427cc020

// @f4 0x1427cc030
namespace f4m_1427cc030 {
struct NiRTTI;
extern const NiRTTI DAT_1467218f8;

class BSEffectShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderProperty::GetRTTI() const
{
    return &DAT_1467218f8;
}
}   // namespace f4m_1427cc030

// @f4 0x1427cc040
namespace f4m_1427cc040 {
struct Obj {
    char m_pad_0x0[0x558];
    void* m_value;
};

void* FUN_1427cc040(Obj* self) { return self->m_value; }
}   // namespace f4m_1427cc040

// @f4 0x1427cc050
namespace f4m_1427cc050 {
struct Inner_1427cc050 {
    char pad00[0x78];
    uint32_t value;  // 78
};
struct Object_1427cc050 {
    char pad00[0x160];
    Inner_1427cc050* inner;  // 160
};

// Returns the value at +0x78 of the object at +0x160.
uint32_t FUN_1427cc050(Object_1427cc050* object)
{
    return object->inner->value;
}
}   // namespace f4m_1427cc050

// @f4 0x1427cc060
namespace f4m_1427cc060 {
// True for the values 13 to 17.
bool FUN_1427cc060(uint32_t value)
{
    return value - 13 <= 4;
}
}   // namespace f4m_1427cc060

// @f4 0x1427cc070
namespace f4m_1427cc070 {
struct Object_1427cc070 {
    char pad00[0x3d6];
    uint16_t flags;  // 3D6
};

// True when any of the given bits are set in the flags at +0x3d6.
bool FUN_1427cc070(Object_1427cc070* object, uint32_t mask)
{
    return (mask & object->flags) != 0;
}
}   // namespace f4m_1427cc070

// @f4 0x1427cc080
namespace f4m_1427cc080 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_1427cc080() const;
};

// The 1-bit field at bit 31.
uint32_t Flags::FUN_1427cc080() const
{
    return (bits >> 31) & 1;
}
}   // namespace f4m_1427cc080

// @f4 0x1427cc090
namespace f4m_1427cc090 {
uint32_t FUN_1427cc090(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xb0);
}
}   // namespace f4m_1427cc090

// @f4 0x1427cc0a0
namespace f4m_1427cc0a0 {
struct Obj {
    char m_pad_0x0[0x58];
    char* m_value;
};

float FUN_1427cc0a0(Obj* self) { return *(float*)(self->m_value + 0x84); }
}   // namespace f4m_1427cc0a0

// @f4 0x1427cc0b0
namespace f4m_1427cc0b0 {
struct Inner_1427cc0b0
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct Object_1427cc0b0
{
    void* FUN_1427cc0b0() const;

    uint8_t unk00[0x58];
    Inner_1427cc0b0* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427cc0b0::FUN_1427cc0b0() const
{
    return inner->value;
}
}   // namespace f4m_1427cc0b0

// @f4 0x1427cc0c0
namespace f4m_1427cc0c0 {
struct Inner_1427cc0c0
{
    uint8_t unk00[0x68];
    void* value; // 0x68
};

struct Object_1427cc0c0
{
    void* FUN_1427cc0c0() const;

    uint8_t unk00[0x58];
    Inner_1427cc0c0* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427cc0c0::FUN_1427cc0c0() const
{
    return inner->value;
}
}   // namespace f4m_1427cc0c0

// @f4 0x1427cc0d0
namespace f4m_1427cc0d0 {
struct Inner_1427cc0d0
{
    uint8_t unk00[0x70];
    void* value; // 0x70
};

struct Object_1427cc0d0
{
    void* FUN_1427cc0d0() const;

    uint8_t unk00[0x58];
    Inner_1427cc0d0* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427cc0d0::FUN_1427cc0d0() const
{
    return inner->value;
}
}   // namespace f4m_1427cc0d0

// @f4 0x1427cc0e0
namespace f4m_1427cc0e0 {
struct Inner_1427cc0e0
{
    uint8_t unk00[0x60];
    void* value; // 0x60
};

struct Object_1427cc0e0
{
    void* FUN_1427cc0e0() const;

    uint8_t unk00[0x58];
    Inner_1427cc0e0* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427cc0e0::FUN_1427cc0e0() const
{
    return inner->value;
}
}   // namespace f4m_1427cc0e0

// @f4 0x1427cc0f0
namespace f4m_1427cc0f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_1427cc0f0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1427cc0f0

// @f4 0x1427cc100
namespace f4m_1427cc100 {
struct Inner_1427cc100
{
    uint8_t unk00[0x54];
    float value; // 0x54
};

struct Object_1427cc100
{
    float FUN_1427cc100() const;

    uint8_t unk00[0x58];
    Inner_1427cc100* inner; // 0x58
};

// Returns the inner object's value.
float Object_1427cc100::FUN_1427cc100() const
{
    return inner->value;
}
}   // namespace f4m_1427cc100

// @f4 0x1427cc110
namespace f4m_1427cc110 {
struct Inner_1427cc110
{
    uint8_t unk00[0x78];
    void* value; // 0x78
};

struct Object_1427cc110
{
    void* FUN_1427cc110() const;

    uint8_t unk00[0x58];
    Inner_1427cc110* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427cc110::FUN_1427cc110() const
{
    return inner->value;
}
}   // namespace f4m_1427cc110

// @f4 0x1427cc120
namespace f4m_1427cc120 {
struct Object1427cc120;

uint8_t FUN_1427cc120(const Object1427cc120 *object)
{
    return *reinterpret_cast<const uint8_t *>(reinterpret_cast<const char *>(object) + 0x50);
}
}   // namespace f4m_1427cc120

// @f4 0x1427cc130
namespace f4m_1427cc130 {
struct Inner1427cc130 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58, unk60, unk68, unk70, unk78;
    float value; // 0x80
};

struct Self1427cc130 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50;
    Inner1427cc130* inner; // 0x58
};

// src: reasoned â€” reads a float at +0x80 of the object stored at +0x58.
float FUN_1427cc130(Self1427cc130* self)
{
    return self->inner->value;
}
}   // namespace f4m_1427cc130

// @f4 0x1427cc140
namespace f4m_1427cc140 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
};

unsigned int FUN_1427cc140(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1427cc140

// @f4 0x1427cc170
namespace f4m_1427cc170 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt3D6By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[491]) & 0x1;
}
}   // namespace f4m_1427cc170

// @f4 0x1427cc240
namespace f4m_1427cc240 {
// src: PC_PDB_2019 0x1427cc240

class NiCloningProcess;

class NiColor
{
public:
    float r, g, b;
};

class NiColorA
{
public:
    float r, g, b, a;
};

class BSShaderProperty
{
public:
    void CopyMembers(BSShaderProperty* pDest, NiCloningProcess& arCloneData);

    uint8_t pad00[0x30];
    unsigned long long uiFlags;         // 0x30
    uint8_t pad38[0x38];
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void CopyMembers(BSLightingShaderProperty* pDest, NiCloningProcess& arCloneData);
    void ReplaceEmitColor(NiColor* pColor);

    NiColorA kProjectedUVParams;        // 0x70
    NiColorA kProjectedUVColor;         // 0x80
    uint8_t pad90[0x28];                // 0x90
    NiColor* pEmitColor;                // 0xb8
    uint8_t padC0[8];                   // 0xc0 (rootName)
    float fEmitColorScale;              // 0xc8
};

void BSLightingShaderProperty::CopyMembers(BSLightingShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderProperty::CopyMembers(pDest, arCloneData);

    if ((uiFlags & 0x400000) > 0) {
        *pDest->pEmitColor = *pEmitColor;
    } else {
        pDest->ReplaceEmitColor(pEmitColor);
    }

    pDest->kProjectedUVParams = kProjectedUVParams;
    pDest->kProjectedUVColor = kProjectedUVColor;
    pDest->fEmitColorScale = fEmitColorScale;
}
}   // namespace f4m_1427cc240

// @f4 0x1427cc300
namespace f4m_1427cc300 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_1427cc880(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_1427cc300 {
    uint32_t prev;

    AutoTag_1427cc300(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_1427cc300()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_1427cc300()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xe8-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_1427cc300()
{
    AutoTag_1427cc300 guard(0x3b);
    void* obj = FUN_141b0efd0(GetMemMgr_1427cc300(), 0xe8, 0, false);
    if (obj) {
        return FUN_1427cc880(obj);
    }
    return 0;
}
}   // namespace f4m_1427cc300

// @f4 0x1427cc390
namespace f4m_1427cc390 {
class NiObjectGroup;
class NiSearchPath;
class NiObject;
class NiTimeController;
class NiExtraDataContainer;
class BSFadeNode;
class BSEffectShaderData;
class BSRenderPass;
class NiSourceTexture;
class BSShaderProperty;

template <class T> class NiPointer {
    T* object;
};

class BSStreamHeader {
public:
    unsigned int version;

private:
    char author[64];
    char processScript[64];
    char exportScript[64];
    char sourceFile[260];
};

template <class T, size_t N> struct BSTSmallArrayHeapAllocator {
    unsigned int capacityAndFlags;
    union {
        T inlineData[N];
        T* heapData;
    };
};

template <class T, size_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {};

template <class T> class NiTLargeArray {
    virtual ~NiTLargeArray();
    T* data;
    unsigned int capacity;
    unsigned int used;
    unsigned int size;
    unsigned int growBy;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    void Read(void* data, size_t length) { absoluteCurrentPos += DoRead(data, length); }

protected:
    virtual size_t DoRead(void* data, size_t length) = 0;
    virtual size_t DoWrite(const void* data, size_t length) = 0;

private:
    size_t absoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    void ReadLinkID();
    void LoadFixedString(BSFixedString& value);
    unsigned int GetBSVersion() const { return m_BSStreamHeader.version; }

    template <class T> void Load(T& value) { m_pkIstr->Read(&value, sizeof(value)); }

private:
    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiPointer<NiObject>> m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiPointer<NiObject>> m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
};

class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    NiColor& operator=(const NiColor& color)
    {
        r = color.r;
        g = color.g;
        b = color.b;
        return *this;
    }
    void LoadBinary(NiStream& stream);

private:
    float r, g, b;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial* source);
    virtual unsigned int ComputeCRC32(unsigned int seed, bool includeTextures) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* property);
    virtual bool IsCopy(const BSShaderMaterial* material) const;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    static BSLightingShaderMaterialBase* CreateOnScrapHeap(unsigned int feature);
    virtual bool HasTextureSet() const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiSourceTexture** textures) const;
    virtual void SaveBinary(NiStream& stream);
    virtual void LoadBinary(NiStream& stream);
};

class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};
class NiProperty : public NiObjectNET {};
class NiShadeProperty : public NiProperty {};

class BSShaderProperty : public NiShadeProperty {
public:
    virtual void LoadBinary(NiStream& stream);
    void SetMaterial(BSShaderMaterial* material, bool copy);

protected:
    enum ShaderFlag { OwnEmittance = 22 };
    bool GetFlag(ShaderFlag flag) const { return (ulFlags & (1ULL << flag)) > 0; }

    struct RenderPassArray { BSRenderPass* first; };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int clearRenderPassesLock;
};

class BSLightingShaderProperty : public BSShaderProperty {
public:
    void LoadBinary(NiStream& stream) override;

private:
    float refractionAndLighting[4];
    float debugTint[4];
    RenderPassArray shadowRenderPassLists[3];
    BSRenderPass* depthRenderPass;
    RenderPassArray auxiliaryRenderPasses;
    NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale;
};

static_assert(sizeof(BSShaderProperty) == 0x70, "Shader property layout");

// src: PC_PDB_2019 0x1427cc390
void BSLightingShaderProperty::LoadBinary(NiStream& stream)
{
    unsigned int feature;
    stream.Load(feature);
    BSLightingShaderMaterialBase* material = BSLightingShaderMaterialBase::CreateOnScrapHeap(feature);
    SetMaterial(nullptr, false);
    pMaterial = material;
    BSShaderProperty::LoadBinary(stream);
    stream.ReadLinkID();

    NiColor emitColor;
    emitColor.LoadBinary(stream);
    if (pEmitColor && GetFlag(OwnEmittance))
        *pEmitColor = emitColor;

    stream.Load(fEmitColorScale);
    if (stream.GetBSVersion() >= 125)
        stream.LoadFixedString(rootName);
    material->LoadBinary(stream);
}
}   // namespace f4m_1427cc390

// @f4 0x1427cc4b0
namespace f4m_1427cc4b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem) throw();
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

public:
    static __forceinline MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
    ScrapHeap* GetThreadScrapHeap() throw();
};


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator!() const throw() { return m_pObject == 0; }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
};

class BSTextureSet : public NiObject
{
};

struct BSShaderTextureSet : public BSTextureSet
{
};

BSShaderTextureSet* BSShaderTextureSet_Construct(BSShaderTextureSet* apSet) throw();

class NiStream
{
public:
    NiObject* GetObjectFromLinkID() throw();
    char pad000[0x208];
    char m_acFileName[0x104];
};

class BSFixedString
{
public:
    unsigned int QLength() const throw();
    const char* pString;
};

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    void Destroy() throw() { this->~BSShaderMaterial(); }
};

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    void LoadTextureSet(const char* apcFilename, BSTextureSet* apTextureSet, bool abDoXenonSpecularCheck) throw();
    char pad008[0x70];
    NiPointer<BSTextureSet> spTextureSet;
};

class BSShaderProperty;
extern void FUN_1427bb7c0(BSShaderProperty* self, NiStream& kStream) throw();

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique) throw();
    bool GetFlag(unsigned __int64 auiFlag) const throw() { return (Flags & auiFlag) > 0; }
    volatile long m_uiRefCount;
    BSFixedString m_kName;
    char pad018[0x18];
    unsigned __int64 Flags;
    char pad038[0x20];
    BSShaderMaterial* pMaterial;
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void LinkObject(NiStream& kStream);
};

// src: PC_PDB_2019 0x1427cc4b0
void BSLightingShaderProperty::LinkObject(NiStream& kStream)
{
    ScopedMemoryContext kContext(0x1c);
    FUN_1427bb7c0(this, kStream);
    BSLightingShaderMaterialBase* pLightingMaterial = static_cast<BSLightingShaderMaterialBase*>(pMaterial);
    pLightingMaterial->spTextureSet = static_cast<BSTextureSet*>(kStream.GetObjectFromLinkID());
    BSShaderMaterial* pOldMaterial = pMaterial;
    pMaterial = 0;
    SetMaterial(pOldMaterial, false);
    if (pOldMaterial) {
        pOldMaterial->Destroy();
        MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pOldMaterial);
    }
    if (!m_kName.QLength() && !GetFlag(0x1000000)) {
        if (!static_cast<BSLightingShaderMaterialBase*>(pMaterial)->spTextureSet) {
            void* pMem = MemoryManager::GetSingleton().Allocate(0x60, 0, false);
            static_cast<BSLightingShaderMaterialBase*>(pMaterial)->spTextureSet = pMem ? BSShaderTextureSet_Construct(static_cast<BSShaderTextureSet*>(pMem)) : 0;
        }
        static_cast<BSLightingShaderMaterialBase*>(pMaterial)->LoadTextureSet(kStream.m_acFileName, 0, !GetFlag(0x1000));
    }
}
}   // namespace f4m_1427cc4b0

// @f4 0x1427cc660
namespace f4m_1427cc660 {
extern "C" bool FUN_1427bb7d0(void* self, void* arg);

struct Cls_1427cc660 {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x60];
    uint8_t unk_c0;
};

struct Vtbl_1427cc660 {
    uint8_t unk00[0x38];
    void* (__fastcall* fn38)(void* self, void* arg);
};

struct Vtbl2_1427cc660 {
    uint8_t unk00[0xe8];
    void* (__fastcall* fnE8)(void* self, void* arg);
};

extern "C" bool FUN_1427cc660(Cls_1427cc660* self, void* arg)
{
    if (!FUN_1427bb7d0(self, arg)) {
        return false;
    }
    void* p = self->unk58;
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x78);
        if (q != nullptr) {
            Vtbl2_1427cc660* vtbl = *reinterpret_cast<Vtbl2_1427cc660**>(q);
            vtbl->fnE8(q, arg);
        }
    }
    Vtbl_1427cc660* vtbl = *reinterpret_cast<Vtbl_1427cc660**>(arg);
    vtbl->fn38(arg, &self->unk_c0);
    return true;
}
}   // namespace f4m_1427cc660

// @f4 0x1427cc6d0
namespace f4m_1427cc6d0 {
class NiObject;

// src: PC_PDB_2019 (class name)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    // Reads size bytes into buffer and returns the count read.  src: reasoned name
    virtual uint64_t ReadBytes(void* buffer, uint32_t size);
    // Writes size bytes from buffer and returns the count written.  src: reasoned name
    virtual uint64_t WriteBytes(const void* buffer, uint32_t size);

    uint64_t position;
};

// Appends count values to the stream.  src: PC_PDB_2019 (template name)
template <class T>
inline void NiBinaryStreamSave(NiBinaryStream& stream, const T* data, uint32_t count)
{
    stream.position += stream.WriteBytes(data, count * sizeof(T));
}

// src: PC_PDB_2019 (class name)
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    // Writes the link id of a saved object.  src: reasoned name
    virtual void SaveLinkID(NiObject* object);

    // src: PC_PDB_2019 0x141bb9af0
    void SaveFixedString(const BSFixedString& string);

    uint32_t version;
    uint32_t unk0C;
    uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068;
    uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8;
    uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8;
    uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8;
    uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8;
    uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8;
    uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308;
    uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338;
    uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368;
    uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390;
    NiBinaryStream* istr;
    NiBinaryStream* ostr;
};

// Appends one value to the stream's output.  src: PC_PDB_2019 (template name)
template <class T>
inline void NiStreamSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStreamSave(*stream.ostr, &value, 1);
}

// src: PC_PDB_2019 (class name)
class NiColor
{
public:
    // src: PC_PDB_2019 0x141ba9a10
    void SaveBinary(NiStream& stream);

    float r;
    float g;
    float b;
};

// src: PC_PDB_2019 (class name)
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    // src: modding community
    virtual uint32_t GetFeature() const;
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    // src: reasoned name
    virtual void SaveBinary(NiStream& stream);

    uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030;
    uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060;
    uint64_t unk068; uint64_t unk070;
    NiObject* textureSet;
};

// src: PC_PDB_2019 (class name)
class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    // src: PC_PDB_2019 0x1427bb7e0
    virtual void SaveBinary(NiStream& stream);

    uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030;
    uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050;
    BSShaderMaterial* material;
};

// src: PC_PDB_2019 (class name)
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual void SaveBinary(NiStream& stream);

    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0;
    NiColor* emitColor;
    BSFixedString rootName;
    float emitColorScale;
};

// src: PC_PDB_2019 0x1427cc6d0
void BSLightingShaderProperty::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, material->GetFeature());
    BSShaderProperty::SaveBinary(stream);
    stream.SaveLinkID(material->textureSet);
    if (emitColor) {
        emitColor->SaveBinary(stream);
    } else {
        NiStreamSaveBinary(stream, 0.0f);
        NiStreamSaveBinary(stream, 0.0f);
        NiStreamSaveBinary(stream, 0.0f);
    }
    NiStreamSaveBinary(stream, emitColorScale);
    if (stream.version >= 0x7D) {
        stream.SaveFixedString(rootName);
    }
    material->SaveBinary(stream);
}
}   // namespace f4m_1427cc6d0

// @f4 0x1427cc820
namespace f4m_1427cc820 {
class BSLightingShaderProperty;

bool FUN_1427cc820(const BSLightingShaderProperty*)
{
    return false;
}
}   // namespace f4m_1427cc820

// @f4 0x1427cc830
namespace f4m_1427cc830 {
struct BSLightingShaderProperty;
struct NiStream;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1427bb940(BSLightingShaderProperty* property, NiStream* stream) throw();

void FUN_1427cc830(BSLightingShaderProperty* property, NiStream* stream) {
    const unsigned int kShaderPropertyContext = 0x1C;
    const unsigned int previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = kShaderPropertyContext;
    FUN_1427bb940(property, stream);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1427cc830

// @f4 0x1427cc880
namespace f4m_1427cc880 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0;
    uint8_t pad8[0x68];
    void* volatile m70;
    void* volatile m78;
    int volatile m80;
    int volatile m84;
    int volatile m88;
    int volatile m8c;
    void* volatile m90;
    void* volatile m98;
    void* volatile ma0;
    void* volatile ma8;
    void* volatile mb0;
    void* volatile mb8;
    unsigned char mc0;
    uint8_t padc1[0x7];
    uint64_t volatile mc8;
    int volatile md0;
    int volatile md4;
    uint32_t volatile md8;
    uint8_t paddc[0x4];
    int volatile me0;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
};

extern "C" {
extern unsigned char DAT_1430859f8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
extern int DAT_145c0a048;
extern int DAT_145c0a04c;
extern int DAT_145c0a050;
extern void* DAT_146722da8;
Object2* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void* FUN_141b41ca0(void*);
void FUN_1427bb950(void*);
void FUN_1427bc3e0(void*, int, unsigned char);
void FUN_1427bc560(void*, void*, int);
}

void* FUN_1427cc880(Object* apArg1)
{
    FUN_1427bb950(apArg1);
    apArg1->m0 = DAT_1430859f8;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m80 = 0x3f19999a;
    apArg1->m84 = 0x3f333333;
    apArg1->m88 = 0x3f4ccccd;
    apArg1->m8c = 0x3f800000;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    FUN_141b41ca0(&apArg1->mc0);
    apArg1->mc8 = 0x3f800000;
    apArg1->md0 = 0x3f800000;
    apArg1->md4 = 0x3f800000;
    apArg1->md8 = 0xffffffff;
    apArg1->me0 = 0xffff;
    FUN_1427bc560(apArg1, DAT_146722da8, 0);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result5 = FUN_141b0efd0(DAT_1438cc980, 0 + 0xc, 0, 0);
    Object2* value6;
    if (result5 != 0)
    {
        result5->m0 = DAT_145c0a048;
        result5->m4 = DAT_145c0a04c;
        result5->m8 = DAT_145c0a050;
        value6 = result5;
    }
    else
    {
        value6 = 0;
    }
    apArg1->mb8 = value6;
    FUN_1427bc3e0(apArg1, 0x16, 1);
    FUN_1427bc3e0(apArg1, 0x1f, 1);
    FUN_1427bc3e0(apArg1, 0x20, 1);
    return apArg1;
}
}   // namespace f4m_1427cc880

// @f4 0x1427ccac0
namespace f4m_1427ccac0 {
class BSLightingShaderProperty;

unsigned int FUN_1427ccac0(const BSLightingShaderProperty*)
{
    return 8u;
}
}   // namespace f4m_1427ccac0

// @f4 0x1427ccad0
namespace f4m_1427ccad0 {
extern float DAT_1438c4c28;
extern float DAT_1438c4c40;
extern float DAT_1438c4c58;
extern float DAT_1438c4c70;
extern float DAT_1438c4c88;
extern float DAT_1438c4ce8;
extern float DAT_1438c4ca0;
extern float DAT_1438c4c00;
extern float DAT_1438c4c04;
extern float DAT_1438c4c08;
extern float DAT_1438c4c0c;
extern float DAT_1438c4c10;
extern float DAT_1438c4c14;
extern float DAT_1438c4c18;

void FUN_1427ccad0()
{
    float a = DAT_1438c4c28;
    float b = DAT_1438c4c40;
    float c = DAT_1438c4c58;
    float d = DAT_1438c4c70;
    float e = DAT_1438c4c88;
    float f = DAT_1438c4ce8;
    float g = DAT_1438c4ca0;

    DAT_1438c4c00 = a;
    DAT_1438c4c04 = b;
    DAT_1438c4c08 = c;
    DAT_1438c4c0c = d;
    DAT_1438c4c10 = e;
    DAT_1438c4c14 = g;
    DAT_1438c4c18 = f;
}
}   // namespace f4m_1427ccad0

// @f4 0x1427ccb50
namespace f4m_1427ccb50 {
// src: reasoned name

void FUN_1427ccb70();

bool FUN_1427ccb50()
{
    FUN_1427ccb70();
    return 1;
}
}   // namespace f4m_1427ccb50

// @f4 0x1427ccdf0
namespace f4m_1427ccdf0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1427ccdf0_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t DAT_143848c20;
extern uint32_t DAT_143848c24;
extern uint32_t DAT_143848c28;

uint64_t FUN_1427ccdf0(uint64_t arg1)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x30);
    if (!((value211 & 1) > 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value151 + 0x60);
        *reinterpret_cast<uint32_t*>(value151 + 0x8c) = 0;
        const uint32_t value401 = DAT_143848c20;
        *reinterpret_cast<uint32_t*>(value151 + 0x38) = value401;
        const uint32_t value491 = DAT_143848c24;
        *reinterpret_cast<uint32_t*>(value151 + 0x3c) = value491;
        const uint32_t value581 = DAT_143848c28;
        *reinterpret_cast<uint32_t*>(value151 + 0x88) = 0;
        *reinterpret_cast<uint32_t*>(value151 + 0x40) = value581;
        if (!(value301 == 0)) {
            *reinterpret_cast<uint64_t*>(value151 + 0x60) = static_cast<uint64_t>(0);
            const uint32_t atomicValue821 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value301)->value));
            if (!(atomicValue821 != 0)) {
                const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value301);
                reinterpret_cast<DispatchInterface1427ccdf0_5b*>(value301)->Invoke();
            }
        }
    }
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!((value941 & 0x8000) > 0)) {
        if (!((static_cast<uint8_t>(value941) & 4) > 0)) {
            *reinterpret_cast<uint32_t*>(value151 + 0x84) = 0;
        }
    }
    const uint8_t value1161 = *reinterpret_cast<const uint8_t*>(arg1 + 0x30);
    if (!((value1161 & 16) > 0)) {
        *reinterpret_cast<uint32_t*>(value151 + 0xb8) = 0;
    }
    return value941;
}
}   // namespace f4m_1427ccdf0
