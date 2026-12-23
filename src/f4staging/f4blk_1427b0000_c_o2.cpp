// src/f4staging/f4blk_1427b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1427bc2c0
namespace f4m_1427bc2c0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

extern uint64_t DAT_1467331b0;  // current frame stamp

struct CachedRecord
{
	uint64_t unk00;   // 00
	uint64_t stamp;   // 08
	void*    owner;   // 10
	void*    arg;     // 18
	uint8_t  unk20[0x28];
	uint32_t flags;   // 48
};

struct CachedRecordPtr
{
	void FUN_1427bbb70(void* a1, void* a2, void* a3, uint32_t a4, bool a5, void* a6, void* a7, void* a8, void* a9);  // create

	CachedRecord* record;
};

// src: reasoned - the cached record, created on demand and refreshed once per frame stamp while flags are set.
class RecordSource
{
public:
	virtual void Unk00();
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
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual uint32_t GetRecordFlags();  // 1E8

	CachedRecordPtr* FUN_1427bc2c0(void* a_arg);

	uint8_t         unk08[0x38];
	CachedRecordPtr cached;  // 40
};

CachedRecordPtr* RecordSource::FUN_1427bc2c0(void* a_arg)
{
	AllocContext context(28);
	uint32_t flags = GetRecordFlags();
	if (flags) {
		if (!cached.record)
			cached.FUN_1427bbb70(0, 0, 0, 0, false, 0, 0, 0, 0);
		CachedRecord* record = cached.record;
		if (record->stamp != DAT_1467331b0) {
			record->stamp = DAT_1467331b0;
			record->owner = this;
			record->flags = flags | 0x80000;
			record->arg = a_arg;
		}
	}
	context.Restore();
	return &cached;
}
}   // namespace f4m_1427bc2c0

// @f4 0x1427bc3a0
namespace f4m_1427bc3a0 {
struct Object_1427bc3a0 {
    char pad00[0x10];
    uint64_t b;  // 10
    char pad18[0x18];
    uint64_t a;  // 30
    char pad38[0x20];
    void* c;     // 58
};
bool FUN_14283abc0(void* a, void* b);

// True when both objects agree on +0x30 and +0x10 and FUN_14283abc0 accepts their +0x58 members.
bool FUN_1427bc3a0(const Object_1427bc3a0* first, const Object_1427bc3a0* second)
{
    if (first->a == second->a && first->b == second->b && FUN_14283abc0(first->c, second->c)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1427bc3a0

// @f4 0x1427bc3e0
namespace f4m_1427bc3e0 {
// A shader property: the render pass state at 0x2c, its 64 flags at 0x30.  src: modding community (F4SE BSShaderProperty)
class BSShaderProperty {
public:
    void SetFlag(uint32_t flag, bool enable);

    char unk00[0x2c];
    int32_t lastRenderPassState;
    uint64_t flags;
};

// Sets or clears one flag; a change makes the render passes be rebuilt.  src: modding community (F4SE 0.6.23)
void BSShaderProperty::SetFlag(uint32_t flag, bool enable)
{
    uint64_t bit = 1ULL << flag;
    if (enable) {
        if (!(flags & bit)) {
            lastRenderPassState = 0x7FFFFFFF;
        }
        flags |= bit;
    } else {
        if (flags & bit) {
            lastRenderPassState = 0x7FFFFFFF;
        }
        flags &= ~bit;
    }
}
}   // namespace f4m_1427bc3e0

// @f4 0x1427bc470
namespace f4m_1427bc470 {
extern int DAT_1467218a8;
extern unsigned char DAT_1467218a0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c07fc0();

void* FUN_1427bc470()
{
    if ((DAT_1467218a8 & 1) == 0)
    {
        DAT_1467218a8 = DAT_1467218a8 | 1;
        FUN_141b41ca0(DAT_1467218a0);
        FUN_142936bcc(FUN_142c07fc0);
    }
    return DAT_1467218a0;
}
}   // namespace f4m_1427bc470

// @f4 0x1427bc4c0
namespace f4m_1427bc4c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSNonReentrantSpinLock {
    volatile long uiLock;

    void Lock() {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            if (spinCount < 10000) {
                ++spinCount;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }
};

class BSShaderProperty {
public:
    struct RenderPassArray {
        void* pHead;
        void Clear();
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void OnClearRenderPasses();

    void ClearRenderPasses();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float fAlpha;
    int32_t iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    void* pFadeNode;
    void* pEffectData;
    void* pMaterial;
    uint32_t uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
};

// src: PC_PDB_2019 0x1427bc4c0
void BSShaderProperty::ClearRenderPasses() {
    BSNonReentrantSpinLock* pLock = &ClearRenderPassesLock;
    pLock->Lock();
    OnClearRenderPasses();
    kRenderPassList.Clear();
    iLastRenderPassState = 0x7FFFFFFF;
    if (pLock) {
        pLock->Unlock();
    }
}
}   // namespace f4m_1427bc4c0

// @f4 0x1427bc560
namespace f4m_1427bc560 {
class BSShaderProperty;
class BSShaderMaterial;
class BSMaterialManager;

// src: PDB 1.10.155 (BSShaderProperty virtual table; slots counted from offset 0)
struct BSShaderPropertyVtbl
{
	void* slots[52];
	BSFixedString* (*GetRootName)(BSShaderProperty*); // 0x1a0
};

// src: PDB 1.10.155 (BSShaderProperty : NiShadeProperty); only the members this function touches.
class BSShaderProperty
{
public:
	BSShaderPropertyVtbl* vtable;   // 0x0
	char pad_0008[0x10];            // 0x8: NiObjectNET reference count and name
	void* m_spControllers;          // 0x18: m_spControllers.m_pObject
	char pad_0020[0x10];            // 0x20
	unsigned __int64 ulFlags;       // 0x30
	char pad_0038[0x20];            // 0x38: render pass arrays, fade node, effect data
	BSShaderMaterial* pMaterial;    // 0x58
};

// src: PDB 1.10.155 (BSShaderMaterial virtual table)
struct BSShaderMaterialVtbl
{
	void* slots[7];
	void (*ReceiveValuesFromRootMaterial)(BSShaderMaterial*, BSShaderProperty*); // 0x38
};

// src: PDB 1.10.155
class BSShaderMaterial
{
public:
	BSShaderMaterialVtbl* vtable; // 0x0
};

// src: PDB 1.10.155 (material bookkeeping singleton instance)
extern BSMaterialManager* DAT_1459d96a0;

extern unsigned int FUN_141b42170(BSFixedString* apName);
extern BSShaderMaterial* FUN_14285fb00(BSMaterialManager* apManager, BSShaderMaterial* apMaterial, bool abUnique, bool abFlagged);
extern void FUN_14285ffa0(BSMaterialManager* apManager, BSShaderMaterial* apMaterial);

// BSShaderProperty::SetMaterial  // src: PDB 1.10.155
void FUN_1427bc560(BSShaderProperty* apThis, BSShaderMaterial* apMaterial, bool abUnique)
{
	BSShaderMaterial* pOldMaterial = apThis->pMaterial;
	BSShaderMaterial* pNewMaterial;

	if (apMaterial != nullptr)
	{
		BSFixedString* pRootName = apThis->vtable->GetRootName(apThis);
		if (FUN_141b42170(pRootName) != 0)
			apMaterial->vtable->ReceiveValuesFromRootMaterial(apMaterial, apThis);

		pNewMaterial = FUN_14285fb00(DAT_1459d96a0, apMaterial,
			abUnique || apThis->m_spControllers != nullptr,
			(apThis->ulFlags & 0x4000000000ULL) > 0);
	}
	else
	{
		pNewMaterial = nullptr;
	}

	apThis->pMaterial = pNewMaterial;

	if (pOldMaterial != nullptr)
		FUN_14285ffa0(DAT_1459d96a0, pOldMaterial);
}
}   // namespace f4m_1427bc560

// @f4 0x1427bc620
namespace f4m_1427bc620 {
extern "C" void FUN_14285ffa0(void* self, void* ptr);
extern "C" void* DAT_1459d96a0;

struct RefCounted_1427bc620 {
    uint64_t unk00;
    volatile long refCount;
};

struct Target_1427bc620 {
    uint64_t unk00[11];
    void* unk58;
};

extern "C" void FUN_1427bc620(Target_1427bc620* self, RefCounted_1427bc620* ptr)
{
    void* old = self->unk58;
    _InterlockedIncrement(&ptr->refCount);
    if (old != nullptr) {
        FUN_14285ffa0(DAT_1459d96a0, old);
    }
    self->unk58 = ptr;
}
}   // namespace f4m_1427bc620

// @f4 0x1427bc670
namespace f4m_1427bc670 {
typedef __int64 (*Callback)(void);
typedef __int64 (*Callback2)(__int64);
void FUN_1427bc670(__int64);

void FUN_1427bc670(__int64 obj)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int value;
    __int64 cursor;
    __int64 count;
    __int64 value2;
    if (obj != 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)obj + 0x40))() == 0) {
            ptr = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x20))(obj);
            ptr2 = ptr;
            if (ptr != 0) {
                value = *(unsigned short*)((char*)ptr + 0x132);
                if (value != 0) {
                    cursor = 0;
                    count = value;
                    do {
                        value2 = *(__int64*)((char*)cursor + *(__int64*)((char*)ptr2 + 0x128));
                        if (value2 != 0) {
                            FUN_1427bc670(value2);
                        }
                        cursor += 8;
                        --count;
                    } while (count != 0);
                }
            }
        }
    }
}
}   // namespace f4m_1427bc670

// @f4 0x1427bc700
namespace f4m_1427bc700 {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* IsGeometry();
};

class NiNode
{
public:
    char pad[0x128];
    NiAVObject** m_kChildren;       // 0x128
    uint16_t m_usArrayCount;        // 0x130 (size)
    uint16_t m_usSize;              // 0x132
};

class BSShaderProperty
{
public:
    static void SetMotionBlurRecurse(NiAVObject* apObject, bool abMotionBlur);
};

// src: PC_PDB_2019 0x1427bc700
void BSShaderProperty::SetMotionBlurRecurse(NiAVObject* apObject, bool abMotionBlur)
{
    if (apObject)
    {
        if (!apObject->IsGeometry())
        {
            NiNode* node = apObject->IsNode();
            if (node)
            {
                unsigned int n = node->m_usSize;
                for (unsigned int i = 0; i < n; ++i)
                {
                    NiAVObject* child = node->m_kChildren[i];
                    if (child)
                        SetMotionBlurRecurse(child, abMotionBlur);
                }
            }
        }
    }
}
}   // namespace f4m_1427bc700

// @f4 0x1427bc790
namespace f4m_1427bc790 {
struct NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiAlphaProperty;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAVObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

template <class T> class NiPointer {
public:
    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 rows[3]; };
struct NiTransform { NiMatrix3 rotation; NiPoint3 translation; float scale; };
struct NiBound { NiPoint3 center; float radius; };

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& operator[](unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren[index].get(); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class NiShadeProperty : public NiObjectNET {};

class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { kFlagCount = 64 };

    static bool SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool enable,
                               bool lightingShaderOnly, EShaderPropertyFlag dontSetFlag);
    void SetFlag(unsigned int flag, bool enable);

private:
    uint64_t GetFlags() const { return ulFlags; }

    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    BSShaderProperty* GetShaderProperty() const { return shaderProperty.get(); }

private:
    NiBound modelBound;
    NiPointer<NiAlphaProperty> alphaProperty;
    NiPointer<BSShaderProperty> shaderProperty;
};

extern "C" const NiRTTI DAT_146721908;  // BSLightingShaderProperty::ms_RTTI

// src: PC_PDB_2019 0x1427bc790
bool BSShaderProperty::SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool enable,
                                      bool lightingShaderOnly, EShaderPropertyFlag dontSetFlag)
{
    bool found = false;
    if (object) {
        if (object->AsGeometry()) {
            if (BSShaderProperty* property = static_cast<BSGeometry*>(object)->GetShaderProperty()) {
                if (!lightingShaderOnly || property->GetRTTI() == &DAT_146721908) {
                    if (dontSetFlag == kFlagCount || (property->GetFlags() & (1ULL << dontSetFlag)) <= 0)
                        property->SetFlag(flag, enable);
                    found = true;
                }
            }
        } else if (NiNode* node = object->AsNode()) {
            const unsigned int childCount = node->GetArrayCount();
            for (unsigned int index = 0; index < childCount; ++index) {
                if (NiAVObject* child = node->GetAt(index))
                    found |= SetFlagRecurse(child, flag, enable, lightingShaderOnly, dontSetFlag);
            }
        }
    }
    return found;
}
}   // namespace f4m_1427bc790

// @f4 0x1427bc940
namespace f4m_1427bc940 {
// src: PC_PDB_2019 (class name and member)
class BSShaderProperty {
protected:
    static bool ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                        int& aiLastRenderPassState);
};

template <class T>
inline T Max(T a, T b)
{
    return a > b ? a : b;
}

template <class T>
inline T Min(T a, T b)
{
    return a >= b ? b : a;
}

// src: PC_PDB_2019 0x1427bc940
bool BSShaderProperty::ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                               int& aiLastRenderPassState)
{
    bool bVisible = true;
    if (afCurrentLod > afFadeEnd) {
        if (!(afPreviousLOD > afFadeEnd)) {
            aiLastRenderPassState = 0x7fffffff;
        }
        bVisible = false;
    } else if (afCurrentLod > afFadeStart) {
        afFadeAmount = Min(Max((afCurrentLod - afFadeEnd) / (afFadeStart - afFadeEnd), 0.0f), 1.0f);
        if (afPreviousLOD > afFadeEnd) {
            aiLastRenderPassState = 0x7fffffff;
        }
    } else {
        afFadeAmount = 1.0f;
    }
    return bVisible;
}
}   // namespace f4m_1427bc940

// @f4 0x1427bc9c0
namespace f4m_1427bc9c0 {
class BSShaderProperty {
public:
    static bool ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int& aiLastRenderPassState);
};

// src: PC_PDB_2019 0x1427bc9c0
bool BSShaderProperty::ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int& aiLastRenderPassState)
{
    bool result;
    if (afEnd >= afPreviousLOD && !(afEnd > afCurrentLod)) {
        aiLastRenderPassState = 0x7fffffff;
        result = false;
    } else if (afCurrentLod > afEnd) {
        result = false;
    } else {
        result = true;
        if (afEnd >= afCurrentLod && !(afEnd > afPreviousLOD))
            aiLastRenderPassState = 0x7fffffff;
    }
    return result;
}
}   // namespace f4m_1427bc9c0

// @f4 0x1427bca00
namespace f4m_1427bca00 {
class BSShaderProperty;

void FUN_1427bca00(BSShaderProperty*)
{
}
}   // namespace f4m_1427bca00

// @f4 0x1427bca10
namespace f4m_1427bca10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1427bca10(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1427bca10

// @f4 0x1427bca20
namespace f4m_1427bca20 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1427bca20(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1427bca20

// @f4 0x1427bcab0
namespace f4m_1427bcab0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1427bcab0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427bcab0

// @f4 0x1427bcad0
namespace f4m_1427bcad0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1427bcad0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427bcad0

// @f4 0x1427bcb20
namespace f4m_1427bcb20 {
void FUN_14287d350(void*, int);
void FUN_14287d600(void*, int);

void* FUN_1427bcb20(void* apArg1, int apArg2)
{
    FUN_14287d350(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_14287d600(apArg1, 0x58);
    }
    return apArg1;
}
}   // namespace f4m_1427bcb20

// @f4 0x1427bcb60
namespace f4m_1427bcb60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Shader property of a geometry (RTTI); its destructor body is FUN_1427bb9d0.
class BSShaderProperty
{
public:
    BSShaderProperty* FUN_1427bcb60(uint32_t flags);
};

void FUN_1427bb9d0(BSShaderProperty* property);

// Deleting destructor: runs the destructor, then frees the object when asked to.
BSShaderProperty* BSShaderProperty::FUN_1427bcb60(uint32_t flags)
{
    FUN_1427bb9d0(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1427bcb60

// @f4 0x1427bcbc0
namespace f4m_1427bcbc0 {
class BSShaderProperty;

bool FUN_1427bcbc0(const BSShaderProperty*)
{
    return false;
}
}   // namespace f4m_1427bcbc0

// @f4 0x1427bcbd0
namespace f4m_1427bcbd0 {
class BSShaderProperty;

int FUN_1427bcbd0(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcbd0

// @f4 0x1427bcbe0
namespace f4m_1427bcbe0 {
class BSShaderProperty;

void FUN_1427bcbe0(BSShaderProperty*)
{
}
}   // namespace f4m_1427bcbe0

// @f4 0x1427bcbf0
namespace f4m_1427bcbf0 {
class BSShaderProperty;

int FUN_1427bcbf0(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcbf0

// @f4 0x1427bcc00
namespace f4m_1427bcc00 {
class BSShaderProperty;

int FUN_1427bcc00(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc00

// @f4 0x1427bcc10
namespace f4m_1427bcc10 {
class BSShaderProperty;

unsigned int FUN_1427bcc10(const BSShaderProperty*)
{
    return 1u;
}
}   // namespace f4m_1427bcc10

// @f4 0x1427bcc20
namespace f4m_1427bcc20 {
class BSShaderProperty;

int FUN_1427bcc20(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc20

// @f4 0x1427bcc30
namespace f4m_1427bcc30 {
class BSShaderProperty;

int FUN_1427bcc30(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc30

// @f4 0x1427bcc40
namespace f4m_1427bcc40 {
class BSShaderProperty;

unsigned int FUN_1427bcc40(const BSShaderProperty*)
{
    return 1u;
}
}   // namespace f4m_1427bcc40

// @f4 0x1427bcc50
namespace f4m_1427bcc50 {
struct NiRTTI;
extern const NiRTTI DAT_146721890;

class BSShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSShaderProperty::GetRTTI() const
{
    return &DAT_146721890;
}
}   // namespace f4m_1427bcc50

// @f4 0x1427bcc60
namespace f4m_1427bcc60 {
class BSShaderProperty;

int FUN_1427bcc60(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc60

// @f4 0x1427bcc70
namespace f4m_1427bcc70 {
class BSShaderProperty;

int FUN_1427bcc70(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc70

// @f4 0x1427bcc80
namespace f4m_1427bcc80 {
struct Object_1427bcc80
{
    bool FUN_1427bcc80() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_1427bcc80::FUN_1427bcc80() const
{
    return value == NULL;
}
}   // namespace f4m_1427bcc80

// @f4 0x1427bcc90
namespace f4m_1427bcc90 {
// src: REASONED combines the inputs with a left shift of eight bits.
uint32_t CombineDwordsWithByteShift(uint32_t low, uint32_t high) {
    return (high << 8) | low;
}
}   // namespace f4m_1427bcc90

// @f4 0x1427bcca0
namespace f4m_1427bcca0 {
class BSShaderProperty;

void FUN_1427bcca0(BSShaderProperty*)
{
}
}   // namespace f4m_1427bcca0

// @f4 0x1427bccb0
namespace f4m_1427bccb0 {
uint32_t FUN_1427bccb0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x175);
}
}   // namespace f4m_1427bccb0

// @f4 0x1427bccc0
namespace f4m_1427bccc0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1427bccc0(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_1427bccc0

// @f4 0x1427bccd0
namespace f4m_1427bccd0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x140.  src: reasoned name
struct Part {
    char unknown000[0x140];
    Member member;
};

// An object with an optional part at +0x48.  src: reasoned name
struct Owner {
    char unknown000[0x48];
    Part* part;

    Member* FUN_1427bccd0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_1427bccd0() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1427bccd0

// @f4 0x1427bccf0
namespace f4m_1427bccf0 {
// Reader of a 32-bit field at offset 8 of the object in rcx.
class Object
{
public:
    int32_t unk00;
    int32_t unk04;
    int32_t value;
};

int32_t FUN_1427bccf0(Object *self)
{
    return self->value;
}
}   // namespace f4m_1427bccf0

// @f4 0x1427bcd00
namespace f4m_1427bcd00 {
extern float DAT_142c48d60;

float FUN_1427bcd00()
{
    return DAT_142c48d60;
}
}   // namespace f4m_1427bcd00

// @f4 0x1427bcd10
namespace f4m_1427bcd10 {
struct UnkObject {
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
    void* unk58;
};

void* FUN_1427bcd10(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1427bcd10

// @f4 0x1427bcd20
namespace f4m_1427bcd20 {
class BSShaderProperty;

int FUN_1427bcd20(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcd20

// @f4 0x1427bcd30
namespace f4m_1427bcd30 {
struct UnkObject {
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
    void* unk58;
};

void* FUN_1427bcd30(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1427bcd30

// @f4 0x1427bcd40
namespace f4m_1427bcd40 {
class BSShaderProperty;

void FUN_1427bcd40(BSShaderProperty*)
{
}
}   // namespace f4m_1427bcd40

// @f4 0x1427bcd50
namespace f4m_1427bcd50 {
void FUN_141b94a40();

void FUN_1427bcd50(void)
{
    FUN_141b94a40();
    return;
}
}   // namespace f4m_1427bcd50

// @f4 0x1427bcd60
namespace f4m_1427bcd60 {
void FUN_141b94a50();

void FUN_1427bcd60(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_1427bcd60

// @f4 0x1427bcd70
namespace f4m_1427bcd70 {
void FUN_141b94a60();

void FUN_1427bcd70(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_1427bcd70

// @f4 0x1427bcd80
namespace f4m_1427bcd80 {
void FUN_141b94a80();

void FUN_1427bcd80(void)
{
    FUN_141b94a80();
    return;
}
}   // namespace f4m_1427bcd80

// @f4 0x1427bcd90
namespace f4m_1427bcd90 {
void FUN_141b94a90();

void FUN_1427bcd90(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_1427bcd90

// @f4 0x1427bcda0
namespace f4m_1427bcda0 {
// src: PC_PDB_2019 0x1427bcda0
// Fallout 4's deferred texture lookup: when the prefetched resource handle is
// already resolved this stores its texture; otherwise it falls back to the
// texture set's own accessor for the requested texture type.

// Private stand-ins until include/ has these types (Q5).
// Gamebryo's reference-counted base.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// src: PC_PDB_2019 (NiTexture)
class NiTexture : public NiRefObject
{
};

// Gamebryo's reference-counting pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    template <class TDB>
    class EntryDB;

    template <class TDB, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // src: PC_PDB_2019 (BSResource::Entry); the resolved value sits at +0x20.
    template <class TValue, class TArgs>
    class Entry
    {
    public:
        uint8_t unknown000[0x20];
        TValue value;
    };

    // src: PC_PDB_2019 (BSResource::RHandleType): a strong reference to a database entry.
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;
    };
}

namespace BSTextureDB
{
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits,
            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry,
        BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    BSResource::ErrorCode WaitFor(const TextureHandle& arHandle, bool abWait);
}

namespace BSShaderProperty
{
    enum TextureTypeEnum
    {
        kTextureTypeNone = 0
    };
}

// src: RTTI (BSTextureSet, virtual function slot 42).
class BSTextureSet : public NiObject
{
public:
    // The interface's remaining virtual slots are the other texture accessors;
    // they are declared in order so that the two below land on slots 42 and 43.
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();

    virtual void GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
        BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;

    // The texture set's own lookup, used when the prefetched handle has no
    // texture ready yet.
    virtual void ApplyTexture(BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;
};

void BSTextureSet::GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
    BSShaderProperty::TextureTypeEnum aiType,
    NiPointer<NiTexture>& aspTexture,
    bool abSRGB) const
{
    if (arPrefetchedHandle.pEntry != 0
        && BSTextureDB::WaitFor(arPrefetchedHandle, true) == BSResource::kErrorNone)
        aspTexture = arPrefetchedHandle.pEntry->value;
    else
        ApplyTexture(aiType, aspTexture, abSRGB);
}
}   // namespace f4m_1427bcda0

// @f4 0x1427bce40
namespace f4m_1427bce40 {
class NiTexture;
template <class T>
class NiPointer;

class BSShaderProperty {
public:
    enum TextureTypeEnum : int;
};

extern __declspec(thread) bool DAT_146a8d540;

namespace BSResource {
enum ErrorCode : int;

template <class T, class A>
class Entry;

template <class T>
class EntryDB;

template <class DB, class DBEntry>
struct EntryDBTraits {
    struct CArgs;
};

template <class E, class DB>
class RHandleType {
public:
    E* pEntry;
};
}  // namespace BSResource

namespace BSTextureDB {
struct DBTraits;

class NameContext {
public:
    NameContext(const char* name) throw();
    ~NameContext() throw();

    char m_buffer[260];
    const char* m_resolved;
};

BSResource::ErrorCode RequestStreamerPrefetch(
    const char* name,
    BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiTexture>,
                          BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> >& handle,
    bool useAlternate, unsigned int levelA, unsigned int priority, bool bSRGB, bool flag) throw();
}  // namespace BSTextureDB

class NiTexture {
public:
    static unsigned int QLoadLevel() throw();
};

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    TextureHandle;

class BSTextureSet {
public:
    struct PrefetchArgs {
        BSShaderProperty::TextureTypeEnum eTextureType;
        bool bSRGB;
    };

    void AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA, unsigned int auiArgCount,
                         unsigned int auiPriority) const;
};

typedef const char* (*TextureNameFn)(const BSTextureSet* self, int textureType);

// src: PC_PDB_2019 0x1427bce40
void BSTextureSet::AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA,
                                   unsigned int auiArgCount, unsigned int auiPriority) const {
    if (auiArgCount == 0) {
        return;
    }

    PrefetchArgs const* args = apArgsA;
    size_t remaining = auiArgCount;
    do {
        const int textureType = args->eTextureType;
        const bool bSRGB = args->bSRGB;
        TextureNameFn* vtbl = *(TextureNameFn* const*)this;
        const char* name = vtbl[41](this, textureType);
        if (name != nullptr) {
            BSTextureDB::NameContext ctx(name);
            const char* resolved = ctx.m_resolved;
            BSTextureDB::RequestStreamerPrefetch(resolved, apOutHandles[textureType], textureType == 4,
                                                 NiTexture::QLoadLevel(), auiPriority, bSRGB, DAT_146a8d540);
        }
        ++args;
    } while (--remaining != 0);
}
}   // namespace f4m_1427bce40

// @f4 0x1427bcf70
namespace f4m_1427bcf70 {
extern "C" void FUN_141c95d10(void* self, void* obj);
extern "C" void* FUN_141b6f0e0(void* self, void* a);
extern "C" void FUN_141c95d50(void* self);

struct Cls_1427bcf70 {
    uint8_t unk00[0x148];
};

struct Out_1427bcf70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" bool FUN_1427bcf70(Cls_1427bcf70* self, void* a2, Out_1427bcf70* out)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void* (*Fn_148)(Cls_1427bcf70*, void*);
    void* rax = reinterpret_cast<Fn_148>(vtbl[0x148 / 8])(self, a2);
    bool bl = rax != nullptr;
    if (bl) {
        uint8_t buf[0x120];
        FUN_141c95d10(buf + 0x10, rax);
        void* rdx = *reinterpret_cast<void**>(buf + 0x118);
        void* rax2 = FUN_141b6f0e0(buf, rdx);
        uint8_t* p = static_cast<uint8_t*>(rax2);
        out->unk08 = *reinterpret_cast<uint32_t*>(p + 8);
        uint32_t ecx = *reinterpret_cast<uint32_t*>(p);
        uint64_t rdx2 = *reinterpret_cast<uint32_t*>(p + 4);
        rdx2 <<= 0x20;
        rdx2 |= ecx;
        *reinterpret_cast<uint32_t*>(out) = static_cast<uint32_t>(rdx2);
        rdx2 >>= 0x20;
        out->unk04 = static_cast<uint32_t>(rdx2);
        FUN_141c95d50(buf + 0x10);
    }
    return bl;
}
}   // namespace f4m_1427bcf70
