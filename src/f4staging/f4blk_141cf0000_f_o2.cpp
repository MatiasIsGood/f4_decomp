// src/f4staging/f4blk_141cf0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141cff2f0
namespace f4m_141cff2f0 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_141cff2f0(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141cff2f0

// @f4 0x141cff340
namespace f4m_141cff340 {
void FUN_141ba69f0(void*);
void FUN_141cff370(void*);

void FUN_141cff340(void* apArg1)
{
    FUN_141ba69f0(apArg1);
    FUN_141cff370(apArg1);
}
}   // namespace f4m_141cff340

// @f4 0x141cff440
namespace f4m_141cff440 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfec00();

void FUN_141cff440(void)
{
    FUN_141cfec00();
    return;
}
}   // namespace f4m_141cff440

// @f4 0x141cff460
namespace f4m_141cff460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ba6950(void*, int);

void* FUN_141cff460(void* apArg1, int apArg2)
{
    FUN_141ba6950(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cff460

// @f4 0x141cff4d0
namespace f4m_141cff4d0 {
class NiRTTI;
class BSLagBoneController;
extern const NiRTTI DAT_14609bf28;

// src: RTTI identifies the receiver of FUN_141cff4d0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLagBoneController_GetRTTI(const BSLagBoneController*)
{
    return &DAT_14609bf28;
}
}   // namespace f4m_141cff4d0

// @f4 0x141cff4e0
namespace f4m_141cff4e0 {
// movss xmm0, dword ptr [rcx + 0x64]. // src: reasoned name

float FUN_141cff4e0(void* self, void* a2)
{
    return *(float*)((char*)self + 0x64);
}
}   // namespace f4m_141cff4e0

// @f4 0x141cff4f0
namespace f4m_141cff4f0 {
// lea rax, [rcx + 0x58]. // src: reasoned name

void* FUN_141cff4f0(void* self)
{
    return (char*)self + 0x58;
}
}   // namespace f4m_141cff4f0

// @f4 0x141cff500
namespace f4m_141cff500 {
// lea rax, [rcx + 0x48]. // src: reasoned name

void* FUN_141cff500(void* self)
{
    return (char*)self + 0x48;
}
}   // namespace f4m_141cff500

// @f4 0x141cff510
namespace f4m_141cff510 {
// movss xmm0, dword ptr [rcx + 0x6c]. // src: reasoned name

float FUN_141cff510(void* self, void* a2)
{
    return *(float*)((char*)self + 0x6c);
}
}   // namespace f4m_141cff510

// @f4 0x141cff520
namespace f4m_141cff520 {
// movss xmm0, dword ptr [rcx + 0x68]. // src: reasoned name

float FUN_141cff520(void* self, void* a2)
{
    return *(float*)((char*)self + 0x68);
}
}   // namespace f4m_141cff520

// @f4 0x141cff530
namespace f4m_141cff530 {
// movss dword ptr [rcx + 0x64], xmm1. // src: reasoned name

void FUN_141cff530(void* self, float a1)
{
    *(float*)((char*)self + 0x64) = a1;
}
}   // namespace f4m_141cff530

// @f4 0x141cff540
namespace f4m_141cff540 {
// src: REASONED copies the observed fields in order.
void CopyDword0To58And4To5CAnd8To60(uint32_t* dest, const uint32_t* src) {
    dest[22] = src[0];
    dest[23] = src[1];
    dest[24] = src[2];
}
}   // namespace f4m_141cff540

// @f4 0x141cff560
namespace f4m_141cff560 {
// src: REASONED copies the observed fields in order.
void CopyDword0To48And4To4CAnd8To50AndCTo54(uint32_t* dest, const uint32_t* src) {
    dest[18] = src[0];
    dest[19] = src[1];
    dest[20] = src[2];
    dest[21] = src[3];
}
}   // namespace f4m_141cff560

// @f4 0x141cff580
namespace f4m_141cff580 {
// movss dword ptr [rcx + 0x6c], xmm1. // src: reasoned name

void FUN_141cff580(void* self, float a1)
{
    *(float*)((char*)self + 0x6c) = a1;
}
}   // namespace f4m_141cff580

// @f4 0x141cff590
namespace f4m_141cff590 {
class BSNonUniformScaleExtraData;

BSNonUniformScaleExtraData* FUN_141cff590(BSNonUniformScaleExtraData* self)
{
    return self;
}
}   // namespace f4m_141cff590

// @f4 0x141cff5a0
namespace f4m_141cff5a0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void FUN_141b963c0();

void FUN_141cff5a0(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg1->u20 = v0;
}
}   // namespace f4m_141cff5a0

// @f4 0x141cff5e0
namespace f4m_141cff5e0 {
extern "C" {
    void FUN_141b96400(void* self, void* stream);
    void FUN_141b8f960(void* param1, void* param2);
}

struct NiExtraData {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    void* data_field;
};

void FUN_141cff5e0(NiExtraData* self, void* stream) {
    FUN_141b96400(self, stream);
    FUN_141b8f960((uint8_t*)self + 0x18, stream);
}
}   // namespace f4m_141cff5e0

// @f4 0x141cff620
namespace f4m_141cff620 {
void FUN_141b96440();

void FUN_141cff620(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141cff620

// @f4 0x141cff630
namespace f4m_141cff630 {
void FUN_141b96450();

void FUN_141cff630(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141cff630

// @f4 0x141cff640
namespace f4m_141cff640 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void FUN_141cff640(Arg* arg);
};

void FUN_141b964a0(Owner* owner, Arg* arg);
void FUN_141b8f9f0(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_141cff640(Arg* arg)
{
    FUN_141b964a0(this, arg);
    FUN_141b8f9f0(&member, arg);
}
}   // namespace f4m_141cff640

// @f4 0x141cff710
namespace f4m_141cff710 {
struct MemoryManager;
struct FixedString;
struct ScaleExtraData;

struct Scale3
{
    float x;
    float y;
    float z;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e34b08[];
extern const FixedString DAT_14609bf48;
extern const Scale3 DAT_1438487d0;
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b965e0(ScaleExtraData* extra);
void FUN_141b966c0(ScaleExtraData* extra, const FixedString& name);
void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142b57d10();

struct ScaleExtraData
{
    const void* dispatch;
    uint32_t references;
    void* name;
    Scale3 scale;

    ScaleExtraData* Initialize()
    {
        FUN_141b965e0(this);
        dispatch = DAT_142e34b08;
        scale.x = DAT_1438487d0.x;
        scale.y = DAT_1438487d0.y;
        scale.z = DAT_1438487d0.z;
        FUN_141b966c0(this, DAT_14609bf48);
        return this;
    }
};

ScaleExtraData* FUN_141cff710()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    ScaleExtraData* storage = static_cast<ScaleExtraData*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ScaleExtraData), 0, false));
    ScaleExtraData* extra = storage ? storage->Initialize() : 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    FUN_141b966c0(extra, DAT_1458d4170);
    return extra;
}
}   // namespace f4m_141cff710

// @f4 0x141cff810
namespace f4m_141cff810 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cff710();

void FUN_141cff810(void)
{
    FUN_141cff710();
    return;
}
}   // namespace f4m_141cff810

// @f4 0x141cff820
namespace f4m_141cff820 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
	float f1c;
	float f20;
};

extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern char DAT_14609bf48[];
extern void* DAT_142e34b08[];
void FUN_141b965e0();
void FUN_141b966c0(Object*, void*);

Object* FUN_141cff820(Object* apThis)
{
	FUN_141b965e0();
	apThis->pVtable = DAT_142e34b08;
	apThis->f18 = DAT_1438487d0;
	float v0 = DAT_1438487d4;
	apThis->f1c = v0;
	float v1 = DAT_1438487d8;
	apThis->f20 = v1;
	FUN_141b966c0(apThis, DAT_14609bf48);
	return apThis;
}
}   // namespace f4m_141cff820

// @f4 0x141cff890
namespace f4m_141cff890 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (BSNonUniformScaleExtraData, vtable slot 0 is its scalar deleting destructor)
class BSNonUniformScaleExtraData
{
public:
	virtual ~BSNonUniformScaleExtraData() { FUN_141b96670(this); }

	void* FUN_141cff890(unsigned int flags);
};

void* BSNonUniformScaleExtraData::FUN_141cff890(unsigned int flags)
{
	this->BSNonUniformScaleExtraData::~BSNonUniformScaleExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cff890

// @f4 0x141cff8f0
namespace f4m_141cff8f0 {
class NiRTTI;
class BSNonUniformScaleExtraData;
extern const NiRTTI DAT_14609bf38;

// src: RTTI identifies the receiver of FUN_141cff8f0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNonUniformScaleExtraData_GetRTTI(const BSNonUniformScaleExtraData*)
{
    return &DAT_14609bf38;
}
}   // namespace f4m_141cff8f0

// @f4 0x141cff900
namespace f4m_141cff900 {
extern char DAT_14609bf48;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cff900() const;
};

const void* BGSProcedureRangeExecState::FUN_141cff900() const
{
    return &DAT_14609bf48;
}
}   // namespace f4m_141cff900

// @f4 0x141cff910
namespace f4m_141cff910 {
struct CountTable {
    void FUN_141cff910(uint32_t count);
    void FUN_141d02420();

    uint32_t* counts;
    uint64_t unk08;
    uint64_t total;
    uint64_t pending;
    bool dirty;
};

// Resets the table and zeroes the first count entries.
void CountTable::FUN_141cff910(uint32_t count) {
    FUN_141d02420();
    for (uint32_t i = 0; i < count; ++i) {
        counts[i] = 0;
    }
    total = 0;
    pending = 0;
    dirty = false;
}
}   // namespace f4m_141cff910

// @f4 0x141cff960
namespace f4m_141cff960 {
class BSCombinedTriShape
{
public:
    struct TextureArrayDescription
    {
        unsigned int* pIndices;
        unsigned int uiCount;
        void* pTextureArray;
        void* pMasterTexture;
        bool bValid;
    };

    struct TextureArrayInfo
    {
        void Initialize(unsigned int auiObjectCount);

        TextureArrayDescription Descs[5];
    };
};

// src: PC_PDB_2019 0x141cff960
void BSCombinedTriShape::TextureArrayInfo::Initialize(unsigned int auiObjectCount)
{
    for (unsigned int i = 0; i < 5; ++i)
    {
        TextureArrayDescription& rDesc = Descs[i];
        if (auiObjectCount != rDesc.uiCount)
        {
            unsigned int* pOld = rDesc.pIndices;
            if (pOld)
            {
                MemoryManager::Instance().Deallocate(pOld, false);
                rDesc.pIndices = 0;
            }
            rDesc.uiCount = auiObjectCount;
            if (auiObjectCount > 0)
            {
                uint64_t uiBytes = static_cast<uint64_t>(auiObjectCount) * sizeof(unsigned int);
                rDesc.pIndices = static_cast<unsigned int*>(MemoryManager::Instance().Allocate(uiBytes, 0, false));
            }
            else
            {
                rDesc.pIndices = 0;
            }
        }

        for (unsigned int j = 0; j < auiObjectCount; ++j)
        {
            rDesc.pIndices[j] = 0;
        }

        rDesc.pTextureArray = 0;
        rDesc.pMasterTexture = 0;
        rDesc.bValid = false;
    }
}
}   // namespace f4m_141cff960

// @f4 0x141cffb40
namespace f4m_141cffb40 {
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

static __forceinline void MemoryManagerFree(void* apMem, bool abAligned) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apMem, abAligned);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw()
    {
        unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs) throw()
    {
        T* pOld = m_pObject;
        T* pNew = rhs.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw()
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                T::Delete(pOld);
        }
        return *this;
    }
    T* pPtr;
};

namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void IncRef(StructuredBuffer* apBuffer) throw();
        void DecRef(StructuredBuffer* apBuffer) throw();
    };
}
extern BSGraphics::Renderer DAT_1461e0900;

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    };
}

namespace BSCombinedTriShapeUtil
{
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        void* pData;

        void IncRef() throw() { _InterlockedIncrement(&iRefCount); }
        void DecRef() throw()
        {
            if (_InterlockedDecrement(&iRefCount) == 0 && pData)
                MemoryManagerFree(pData, true);
        }
    };
}

class NiCloningProcess;

class BSTriShape
{
public:
    virtual ~BSTriShape() throw();
    void CopyMembers(BSTriShape* pkDest, NiCloningProcess& kCloning) throw();
    char pad08[0x168];
};

class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureFileNameArray
    {
        static void Delete(TextureFileNameArray* apArray) throw();
        volatile long uiRefCount;
    };
    struct WorldData
    {
        char data[0x40];
    };
    struct CombinedData;

    virtual ~BSCombinedTriShape() throw();
    void CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning);

    BSTSmartPointer<TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    BSTArray<WorldData, BSTArrayHeapAllocator> WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
    BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator> EnvMapArray;
};

extern void FUN_141d018d0(BSCombinedTriShape::TextureFileNameArray* self) throw();  // BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray
extern bool FUN_141d012a0(BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>* self, BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>& arDestArray) throw();  // BSTArray<WorldData>::CopyTo

__forceinline void BSCombinedTriShape::TextureFileNameArray::Delete(TextureFileNameArray* apArray) throw()
{
    FUN_141d018d0(apArray);
    MemoryManagerFree(apArray, false);
}

// src: PC_PDB_2019 0x141cffb40
void BSCombinedTriShape::CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning)
{
    BSTriShape::CopyMembers(pkDest, kCloning);
    if (pDynamicData)
        DAT_1461e0900.IncRef(pDynamicData);
    if (pMaterialData)
        DAT_1461e0900.IncRef(pMaterialData);
    if (pLocalMaterialData)
        pLocalMaterialData->IncRef();
    if (pkDest->pDynamicData)
        DAT_1461e0900.DecRef(pkDest->pDynamicData);
    if (pkDest->pMaterialData)
        DAT_1461e0900.DecRef(pkDest->pMaterialData);
    if (pkDest->pLocalMaterialData)
        pkDest->pLocalMaterialData->DecRef();
    pkDest->pDynamicData = pDynamicData;
    pkDest->pMaterialData = pMaterialData;
    pkDest->pLocalMaterialData = pLocalMaterialData;
    FUN_141d012a0(&WorldDatas, pkDest->WorldDatas);
    for (int i = 0; i < 5; ++i)
        pkDest->pStaticTextures[i] = pStaticTextures[i];
    for (int i = 0; i < 5; ++i)
        pkDest->pTextureFileNames[i] = pTextureFileNames[i];
}
}   // namespace f4m_141cffb40

// @f4 0x141cffd20
namespace f4m_141cffd20 {
class BSCombinedTriShape;

void FUN_141cffd20(BSCombinedTriShape*)
{
}
}   // namespace f4m_141cffd20

// @f4 0x141cffd30
namespace f4m_141cffd30 {
struct Object;
struct Type1_1f0;

struct Object
{
	char pad00[0x1e8];
	unsigned __int64 u1e8;
	Type1_1f0* p1f0;
	unsigned int u1f8;
	unsigned int u1fc;
};

struct Type1_1f0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern char DAT_1461e0900[];
void FUN_141bb6340();
unsigned __int64 FUN_141d0e040(void*, unsigned int, unsigned int, unsigned char, unsigned char, unsigned __int64, unsigned char, unsigned char);

void FUN_141cffd30(Object* apThis)
{
	FUN_141bb6340();
	unsigned __int64 r1 = FUN_141d0e040(DAT_1461e0900, apThis->u1fc, apThis->u1f8, 1, 1, apThis->p1f0->u8, 0, 0);
	unsigned __int64 v0 = r1;
	apThis->u1e8 = v0;
}
}   // namespace f4m_141cffd30

// @f4 0x141cffd90
namespace f4m_141cffd90 {
void FUN_141bb6350();

void FUN_141cffd90(void)
{
    FUN_141bb6350();
    return;
}
}   // namespace f4m_141cffd90

// @f4 0x141cffda0
namespace f4m_141cffda0 {
class BSCombinedTriShape;

void FUN_141cffda0(BSCombinedTriShape*)
{
}
}   // namespace f4m_141cffda0

// @f4 0x141cffdb0
namespace f4m_141cffdb0 {
class BSCombinedTriShape;

bool FUN_141cffdb0(const BSCombinedTriShape*)
{
    return false;
}
}   // namespace f4m_141cffdb0

// @f4 0x141cffdc0
namespace f4m_141cffdc0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141cffdc0
{
    explicit ScopedMemoryContext_141cffdc0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141cffdc0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class Object_FUN_141cffe50
{
public:
    Object_FUN_141cffe50() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0x10, true);
    }

    char data[0x220];
};

Object_FUN_141cffe50* FUN_141cffdc0()
{
    ScopedMemoryContext_141cffdc0 context(0x3b);
    return new Object_FUN_141cffe50;
}
}   // namespace f4m_141cffdc0

// @f4 0x141cffe50
namespace f4m_141cffe50 {
extern "C" {
    void FUN_141bb6640(void* p);
    void FUN_141b10fd0(void* p);
    void FUN_141b10d00(void* p);

    extern char DAT_142e34c98[];
}

struct ArrayWrap_141cffe50 {
    uint8_t alloc[0x10];
    uint8_t base[8];

    __forceinline void Init() {
        FUN_141b10fd0(alloc);
        FUN_141b10d00(base);
    }
};

struct CombinedTriShape_141cffe50 {
    void* vftable;
    uint8_t pad08[0x150];
    uint8_t flag158;
    uint8_t pad159[0x17];
    uint64_t q170[10];
    ArrayWrap_141cffe50 arr1;
    uint64_t q1d8[5];
    ArrayWrap_141cffe50 arr2;

    CombinedTriShape_141cffe50* Ctor();
};

// src: PC_PDB_2019 0x141cffe50
CombinedTriShape_141cffe50* CombinedTriShape_141cffe50::Ctor() {
    FUN_141bb6640(this);
    vftable = DAT_142e34c98;
    q170[0] = 0; q170[1] = 0; q170[2] = 0; q170[3] = 0; q170[4] = 0;
    q170[5] = 0; q170[6] = 0; q170[7] = 0; q170[8] = 0; q170[9] = 0;
    arr1.Init();
    q1d8[0] = 0; q1d8[1] = 0; q1d8[2] = 0; q1d8[3] = 0; q1d8[4] = 0;
    arr2.Init();
    flag158 = 0xf;
    return this;
}
}   // namespace f4m_141cffe50
