// src/f4staging/f4blk_140ae0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140aea570
namespace f4m_140aea570 {
typedef std::function<void(void*&)> HandlerCallback;

int FUN_140aeb090(HandlerCallback* callback, bool skipDisabled);

// Invokes every registered handler through the callback, then destroys the
// callback object; returns the number of handlers invoked.
int FUN_140aea570(HandlerCallback* callback, bool skipDisabled)
{
    int count = FUN_140aeb090(callback, skipDisabled);
    callback->~function();
    return count;
}
}   // namespace f4m_140aea570

// @f4 0x140aea610
namespace f4m_140aea610 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140ae7b70(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140aea610(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_140ae7b70(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140aea610

// @f4 0x140aea660
namespace f4m_140aea660 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_140ae7b70(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140aea660(void* object)
{
    if (object != 0) {
        FUN_140ae7b70(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_140aea660

// @f4 0x140aea6c0
namespace f4m_140aea6c0 {
class BSFixedString;

// BSFixedString::BSFixedString(const BSFixedString&): shares the pooled string and adds a reference.
void FUN_141b41d70(BSFixedString* string, const BSFixedString* source);

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source) { FUN_141b41d70(this, &source); }

    const void* data;  // 00 (string pool entry)
};


// src: reasoned name (an 8-byte key paired with a pooled string; owner type unknown)
struct KeyedFixedString
{
    KeyedFixedString(const void* key, const BSFixedString& name);

    const void* key;     // 00
    BSFixedString name;  // 08
};

KeyedFixedString::KeyedFixedString(const void* key, const BSFixedString& name) :
    key(key),
    name(name)
{
}
}   // namespace f4m_140aea6c0

// @f4 0x140aea720
namespace f4m_140aea720 {
class HandledKeyA720;
void FUN_140ae7310(HandledKeyA720* key);  // handles the key

// src: reasoned name. Handles the held key with 0x140ae7310 and returns 0.
uint32_t FUN_140aea720(HandledKeyA720* const* holder)
{
    FUN_140ae7310(*holder);
    return 0;
}
}   // namespace f4m_140aea720

// @f4 0x140aea750
namespace f4m_140aea750 {
class NiAlphaProperty;
class BSShaderProperty;
class BSShaderAccumulator;

class BSRenderPass
{
public:
    BSRenderPass() throw();
    ~BSRenderPass() throw();

    char* pCommandBuffer;
    void* pShader;
    BSShaderProperty* pShaderProperty;
    void* pGeometry;
    void* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    void* ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

class BSBatchRenderer
{
public:
    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiTechnique, bool abAlphaTest) throw();
};

struct RenderPassList
{
    BSRenderPass* pHead;
};

class BSGeometry
{
public:
    char Pad000[0x108];
    unsigned int uiFlags;
    char Pad10C[0x24];
    NiAlphaProperty* pAlphaProperty;
    BSShaderProperty* pShaderProperty;
};

struct MaterialColor
{
    char Pad00[0x48];
    float fR;
    float fG;
    float fB;
    float fA;
    char Pad58[0x2c];
    float fScale;
};

class BSShaderProperty
{
public:
    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual void Vfn05();
    virtual void Vfn06();
    virtual void Vfn07();
    virtual void Vfn08();
    virtual void Vfn09();
    virtual void Vfn10();
    virtual void Vfn11();
    virtual void Vfn12();
    virtual void Vfn13();
    virtual void Vfn14();
    virtual void Vfn15();
    virtual void Vfn16();
    virtual void Vfn17();
    virtual void Vfn18();
    virtual void Vfn19();
    virtual void Vfn20();
    virtual void Vfn21();
    virtual void Vfn22();
    virtual void Vfn23();
    virtual void Vfn24();
    virtual void Vfn25();
    virtual void Vfn26();
    virtual void Vfn27();
    virtual void Vfn28();
    virtual void Vfn29();
    virtual void Vfn30();
    virtual void Vfn31();
    virtual void Vfn32();
    virtual void Vfn33();
    virtual void Vfn34();
    virtual void Vfn35();
    virtual void Vfn36();
    virtual void Vfn37();
    virtual void Vfn38();
    virtual void Vfn39();
    virtual void Vfn40();
    virtual void Vfn41();
    virtual void Vfn42();
    virtual RenderPassList* GetRenderPasses(BSGeometry* apGeometry, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator) throw();

    char Pad08[0x50];
    MaterialColor* pMaterial;
};

class BSShader
{
public:
    virtual ~BSShader();
    void SetupGeometryAlphaBlending(const NiAlphaProperty* apAlphaProperty, BSShaderProperty* apShaderProperty) throw();

    char Pad008[0x110];
};

struct NiColorA
{
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}

    float r;
    float g;
    float b;
    float a;
};

class RenderTargetSource
{
public:
    virtual void Vfn00();
    virtual void SetTarget(void* apTarget, bool abFlag) throw();
};

class AlphaBlendShader : public BSShader, public RenderTargetSource
{
public:
    char Pad120[0x120];
    NiColorA kColor;
};

struct TargetSet
{
    char Pad000[0xb4];
    unsigned int uiCurrent;
    void* pTargets[11];
    bool bEnabled;
};

struct ShaderSet
{
    char Pad000[0x218];
    TargetSet* pTargetSet;
    char Pad220[0x458];
    RenderTargetSource* pAlphaBlendShader;
};

struct ShaderManager
{
    char Pad00[0x18];
    ShaderSet* pShaders;
};

extern ShaderManager* DAT_1467220e8;

template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }

    T* pObject;
};

class Interface3DRenderer
{
public:
    char Pad000[0x1a0];
    NiPointer<BSShaderAccumulator> spAccumulator;
};

struct RenderGeometryFunctor
{
    Interface3DRenderer* pRenderer;
};

// operator() of a lambda in Interface3DRenderer.cpp
bool FUN_140aea750(RenderGeometryFunctor* apFunctor, BSGeometry* apGeometry) throw()
{
    if (!(apGeometry->uiFlags & 1)) {
        BSShaderProperty* pShaderProperty = apGeometry->pShaderProperty;
        RenderPassList* pPasses = pShaderProperty->GetRenderPasses(apGeometry, 0, apFunctor->pRenderer->spAccumulator);
        if (pPasses) {
            BSRenderPass pass;
            BSRenderPass* pCurrent = pPasses->pHead;
            if (pCurrent->uiPassEnum & 0x100000) {
                ShaderSet* pShaders = DAT_1467220e8->pShaders;
                RenderTargetSource* pSource = pShaders->pAlphaBlendShader;
                TargetSet* pTargetSet = pShaders->pTargetSet;
                AlphaBlendShader* pShader = static_cast<AlphaBlendShader*>(pSource);
                pShader->SetupGeometryAlphaBlending(apGeometry->pAlphaProperty, pShaderProperty);
                MaterialColor* pMaterial = pShaderProperty->pMaterial;
                float fScale = pMaterial->fScale;
                pShader->kColor = NiColorA(pMaterial->fR * fScale, pMaterial->fG * fScale, pMaterial->fB * fScale, pMaterial->fA);
                void* pTarget = 0;
                if (pTargetSet->bEnabled) {
                    pTarget = pTargetSet->pTargets[pTargetSet->uiCurrent];
                }
                pShader->SetTarget(pTarget, false);
            } else {
                do {
                    BSBatchRenderer::RenderPassImmediately(pCurrent, pCurrent->uiPassEnum, true);
                    pCurrent = pCurrent->pNext;
                } while (pCurrent);
            }
        }
    }
    return true;
}
}   // namespace f4m_140aea750

// @f4 0x140aea8e0
namespace f4m_140aea8e0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual Object2* vf6(Object*);
    uint8_t pad8[0x100];
    unsigned __int64 m108;
};

struct Object2
{
    uint8_t pad0[0xbc];
    int mbc;
    uint8_t padc0[0x48];
    unsigned __int64 m108;
    uint8_t pad110[0x90];
    int m1a0;
};

int FUN_140aea8e0(void* apArg1, Object* apArg2)
{
    unsigned __int64 mask = apArg2->m108 >> 0xe;
    if (((uint8_t)mask & 1) != 0)
    {
        Object2* result = (Object2*)apArg2->vf6(apArg2);
        if (result != 0)
        {
            result->m1a0 = 0x3f800000;
            (&result->m108)[0] |= 0x800;
            result->mbc = 0x3f800000;
        }
    }
    return 0;
}
}   // namespace f4m_140aea8e0

// @f4 0x140aea930
namespace f4m_140aea930 {
class Target_140aea930
{
public:
    char pad00[0xbc];
    float scaleA;               // 0xbc
    char pad0c0[0x108 - 0xc0];
    uint64_t flags;             // 0x108
    char pad110[0x1a0 - 0x110];
    float scaleB;               // 0x1a0
    void SetFlag(uint64_t m) { flags |= m; }
    void Fill() { scaleB = 1.0f; flags |= 0x800; scaleA = 1.0f; }
};

class Owner_140aea930
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual Target_140aea930* GetTarget();      // 0x30

    int FUN_140aea930();
    bool IsX() const { return (flags >> 14) & 1; }

    char pad08[0x100];
    uint64_t flags;             // 0x108
};

int Owner_140aea930::FUN_140aea930()
{
    if (IsX())
    {
        Target_140aea930* t = GetTarget();
        if (t)
        {
            t->scaleB = 1.0f;
            uint64_t* f = &t->flags;
            *f |= 0x800;
            t->scaleA = 1.0f;
        }
    }
    return 0;
}
}   // namespace f4m_140aea930

// @f4 0x140aea9b0
namespace f4m_140aea9b0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Arr_140aea9b0 {
    void* data;
    uint64_t cap;
    uint32_t size;
    uint32_t unk14;
};

struct Arg1_140aea9b0 {
    uint32_t val00;
    uint8_t flag04;
};

struct Arg2_140aea9b0 {
    Arr_140aea9b0 arr00;
    Arr_140aea9b0 arr18;
    BSReadWriteLock lock30;
    uint8_t unk38[0x14];
    uint8_t flag4c;
    uint8_t unk4d[6];
    uint8_t flag53;
};

extern "C" {
void FUN_140ae8110(Arg2_140aea9b0* arg2);
void FUN_140ae8780(Arg2_140aea9b0* arg2, uint32_t val);
}

void FUN_140aea9b0(Arg1_140aea9b0* self, Arg2_140aea9b0* arg2) {
    if (arg2->flag53 == self->flag04) {
        if (arg2->flag4c) {
            FUN_140ae8110(arg2);
            FUN_140ae8780(arg2, self->val00);
        }
        AutoWriteLock guard(&arg2->lock30);
        if (arg2->arr00.data) {
            arg2->arr00.size = 0;
        }
        if (arg2->arr18.data) {
            arg2->arr18.size = 0;
        }
    }
}
}   // namespace f4m_140aea9b0

// @f4 0x140aeaa20
namespace f4m_140aeaa20 {
// src: reasoned name. An object whose virtual at slot 0x2d (+0x168) is called with false.
class SlotObject45 {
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
    virtual void Toggle(bool enable);  // slot 0x2d
};

// src: reasoned name. A visitor that switches each object off and stops after the first.
struct DisableObjectVisitor {
    uint32_t FUN_140aeaa20(SlotObject45* object) const;
};

// Calls the object's slot 0x2d virtual with false and stops the walk (0).
uint32_t DisableObjectVisitor::FUN_140aeaa20(SlotObject45* object) const
{
    object->Toggle(false);
    return 0;
}
}   // namespace f4m_140aeaa20

// @f4 0x140aeaa40
namespace f4m_140aeaa40 {
// src: reasoned name. The object asked (virtual slot 45).
class Slot45Target {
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
    virtual void Call(uint32_t value);  // 2D (reasoned name)
};

// src: reasoned name. Calls virtual slot 45 with 0 and returns 0.
uint32_t FUN_140aeaa40(Slot45Target* target)
{
    target->Call(0);
    return 0;
}
}   // namespace f4m_140aeaa40

// @f4 0x140aeaae0
namespace f4m_140aeaae0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class Element_140aeaae0;

// A BSTArray of NiPointer<Element_140aeaae0>: data, capacity, then the array base holding the size.
class PointerArray_140aeaae0
{
public:
	struct Allocator
	{
		NiPointer<Element_140aeaae0>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<Element_140aeaae0>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int FUN_140aebdb0(const NiPointer<Element_140aeaae0>& a_object);
	unsigned int FUN_140aeaae0(const NiPointer<Element_140aeaae0>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int PointerArray_140aeaae0::FUN_140aeaae0(const NiPointer<Element_140aeaae0>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = FUN_140aebdb0(a_object);
	}
	return index;
}
}   // namespace f4m_140aeaae0

// @f4 0x140aeab40
namespace f4m_140aeab40 {
// src: PC_PDB_2019 0x140aeab40

enum UI_DEPTH_PRIORITY {
	UI_DEPTH_PRIORITY_DEFAULT = 0
};

namespace Interface3D {
	class Renderer {
	public:
		void* unk00;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
		unsigned long long CachedQuadsLock;
		float fClearColorR;
		float fClearColorG;
		float fClearColorB;
		float fClearColorA;
		float OpacityAlpha;
		bool bEnabled;
		bool bOffscreen3DEnabled;
		bool bHideScreenWhenDisabled;
		bool bUsePremultAlpha;
		bool bClearRenderTarget;
		unsigned int unk54;
		unsigned int unk58;
		unsigned int unk5c;
		unsigned int unk60;
		unsigned int highlightfx;
		unsigned int omsize;
		unsigned int screenmode;
		unsigned int eMenuBlend;
		UI_DEPTH_PRIORITY eDepth;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct RendererDepthFunctor {
	int operator()(Interface3D::Renderer* apLeft, Interface3D::Renderer* apRight) const
	{
		if (apLeft->eDepth == apRight->eDepth)
			return 0;
		return apLeft->eDepth < apRight->eDepth ? -1 : 1;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<Interface3D::Renderer*, RendererDepthFunctor, BSTArrayHeapAllocator>(BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>&, const RendererDepthFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140aeab40

// @f4 0x140aeac30
namespace f4m_140aeac30 {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t FUN_140aeab40(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void FUN_140aeac30(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = FUN_140aeab40(array, compare, low, high);
        if (pivot > 0) {
            FUN_140aeac30(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_140aeac30

// @f4 0x140aeae10
namespace f4m_140aeae10 {
struct Entry_140aeae10 {
    uint8_t unk00[0x4c];
    uint8_t flag4c;              
    uint8_t unk4d[0x208 - 0x4d];
    uint64_t key208;             
};

struct Query_140aeae10 {
    Entry_140aeae10** out;       
    uint64_t key;                
};

extern uint8_t DAT_145a66b50;
extern Entry_140aeae10** DAT_145a66b58;
extern uint32_t DAT_145a66b68;

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

uint32_t FUN_140aeae10(Query_140aeae10* query, uint8_t skipFlagged)
{
    FUN_141b10930(&DAT_145a66b50);

    uint32_t count = DAT_145a66b68;
    uint32_t matched = 0;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (skipFlagged)
        {
            Entry_140aeae10* entry = DAT_145a66b58[index];
            if (entry->flag4c == 0)
                continue;
        }

        Entry_140aeae10* entry = DAT_145a66b58[index];
        if (entry->key208 == query->key)
        {
            *query->out = entry;
            count = DAT_145a66b68;
        }
        ++matched;
    }

    FUN_141b10bf0(&DAT_145a66b50);
    return matched;
}
}   // namespace f4m_140aeae10

// @f4 0x140aeafc0
namespace f4m_140aeafc0 {
// src: PC_PDB_2019 0x140aeafc0
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class Interface3DEnumHelper;

class MemoryManager {
    friend class Interface3DEnumHelper;
public:
    void Deallocate(void* ptr, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

namespace Interface3D {
    class Renderer {
        friend class Interface3DEnumHelper;
    private:
        ~Renderer();
    public:
        char unk00[0x4c];
        unsigned char unk4c;
    };
}

extern BSReadWriteLock DAT_145a66b50;
extern Interface3D::Renderer** DAT_145a66b58;
extern unsigned int DAT_145a66b68;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

class Interface3DEnumHelper {
public:
    static unsigned int Enumerate(void* unused, bool flag);
};

unsigned int Interface3DEnumHelper::Enumerate(void* unused, bool flag) {
    DAT_145a66b50.LockForRead();
    unsigned int count = 0;
    for (unsigned int i = 0; i < DAT_145a66b68; ++i) {
        if (!flag || DAT_145a66b58[i]->unk4c != 0) {
            Interface3D::Renderer* r = DAT_145a66b58[i];
            if (r) {
                r->~Renderer();
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(r, false);
            }
            ++count;
        }
    }
    DAT_145a66b50.UnlockRead();
    return count;
}
}   // namespace f4m_140aeafc0
