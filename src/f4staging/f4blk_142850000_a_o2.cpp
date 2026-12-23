// src/f4staging/f4blk_142850000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14285a090
namespace f4m_14285a090 {
void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* pool, void* flag);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* allocator, size_t size, size_t alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Allocates sixteen-byte aligned memory: small sizes come from the pool's allocator, large ones directly from the pool.
void* FUN_14285a090(uint32_t size)
{
    if (size < 0x100000) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), size, 16);
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_14285a090

// @f4 0x14285a120
namespace f4m_14285a120 {
class ScrapHeap;

class MemoryManager
{
public:
	ScrapHeap* GetThreadScrapHeap();
	void Deallocate(void* memory, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
bool FUN_141b14700(ScrapHeap* heap, void* block);
void FUN_141b14580(ScrapHeap* heap, void* block);

inline MemoryManager* GetManager_14285a120()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return &DAT_1438cc980;
}

void FUN_14285a120(void* block)
{
	if (FUN_141b14700(GetManager_14285a120()->GetThreadScrapHeap(), block))
		FUN_141b14580(GetManager_14285a120()->GetThreadScrapHeap(), block);
	else
		GetManager_14285a120()->Deallocate(block, true);
}
}   // namespace f4m_14285a120

// @f4 0x14285a1e0
namespace f4m_14285a1e0 {
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;
class BSEventFlag;

namespace BSGraphics
{
	class Buffer;

	class VertexBuffer;

	class StructuredBuffer
	{
	public:
		ID3D11Buffer*              pBuffer;
		ID3D11ShaderResourceView*  pShaderResource;
		ID3D11UnorderedAccessView* pUnorderedAccess;
		ID3D11Buffer*              pReadBackBuffer;
		ID3D11Query*               pQuery;
		BSEventFlag*               pRequestEventToWait;
		unsigned int               PendingRequests;
		unsigned int               uiElements;
		unsigned int               uiRefCount;
	};

	// Per-thread render context (class name from the symbol map, Context::Context at 0x141d09960).
	// Only the first field is used here.
	struct Context
	{
		void* pUnknown00;   // meaning unknown; when set the thread does not take the renderer lock
	};

	class Renderer
	{
	public:
		void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
		void SetComputeConstants(unsigned char* apData, unsigned int auiSize);
		void ClearComputeShader();
		void ClearBufferUAVSRV(VertexBuffer* apBuffer);
	};
}

class BSComputeShader
{
public:
	virtual ~BSComputeShader();
	virtual void UnknownVirtual08();   // placeholder, not used here
	virtual void Run(unsigned int auiTechnique, unsigned int auiX, unsigned int auiY, unsigned int auiZ);
};

class BSMeshCombinerUtility
{
public:
	struct VBCopyConstantBuffer
	{
		unsigned int DstDescOffset;
		unsigned int SrcDescSize;
		unsigned int DstDescSize;
		unsigned int ShapeId;
		unsigned int VertexOffset;
		unsigned int VertCount;
		unsigned int pad[2];   // pdb: real padding to 32 bytes for the constant buffer
	};

	static void CopyVertexBuffer(BSGraphics::VertexBuffer* apSrc, BSGraphics::VertexBuffer* apDst, VBCopyConstantBuffer& arConstantBuffer, BSGraphics::StructuredBuffer* apShapeIds);
};

void FUN_141d0b390(BSGraphics::Renderer* apRenderer);   // pdb: BSGraphics::Renderer::Unlock (enters the renderer lock)
void FUN_141d0b3b0(BSGraphics::Renderer* apRenderer);   // pdb: BSGraphics::Renderer::Unlock
void FUN_141d0d940(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CSSetBufferSR
void FUN_141d0d980(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CSSetBufferSR
void FUN_141d0db90(BSGraphics::Renderer* apRenderer, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CreateBufferUAV

extern BSGraphics::Renderer DAT_1461e0900;                    // the renderer
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20; // this thread's render context
extern BSComputeShader* DAT_1467326a8;                        // the vertex copy compute shader (guess)
extern unsigned int DAT_1438c99b8;                            // log2 of the thread group size

// src: PC_PDB_2019 0x14285a1e0
void BSMeshCombinerUtility::CopyVertexBuffer(BSGraphics::VertexBuffer* apSrc, BSGraphics::VertexBuffer* apDst, VBCopyConstantBuffer& arConstantBuffer, BSGraphics::StructuredBuffer* apShapeIds)
{
	bool bHasContext = false;
	if (DAT_146a8cb20->pUnknown00)
		bHasContext = true;
	unsigned int uiTechnique = apShapeIds ? 0 : 1;
	unsigned int uiGroupSize = 1 << DAT_1438c99b8;
	unsigned int uiGroups = ((arConstantBuffer.VertCount - 1 + uiGroupSize) & ~(uiGroupSize - 1)) >> DAT_1438c99b8;

	// take the renderer lock only when the thread has no context of its own (the game tests the field again)
	if (!bHasContext && !DAT_146a8cb20->pUnknown00)
		FUN_141d0b390(&DAT_1461e0900);

	FUN_141d0db90(&DAT_1461e0900, apSrc);
	FUN_141d0d980(&DAT_1461e0900, 0, apSrc);
	FUN_141d0d940(&DAT_1461e0900, 0, apDst);
	if (apShapeIds)
		DAT_1461e0900.CSSetStructuredBufferUAV(1, apShapeIds);
	DAT_1461e0900.SetComputeConstants((unsigned char*)&arConstantBuffer, sizeof(VBCopyConstantBuffer));
	DAT_1467326a8->Run(uiTechnique, uiGroups, 1, 1);

	FUN_141d0d980(&DAT_1461e0900, 0, 0);
	FUN_141d0d940(&DAT_1461e0900, 0, 0);
	if (apShapeIds)
		DAT_1461e0900.CSSetStructuredBufferUAV(1, 0);
	DAT_1461e0900.ClearComputeShader();

	if (!bHasContext && !DAT_146a8cb20->pUnknown00)
		FUN_141d0b3b0(&DAT_1461e0900);

	DAT_1461e0900.ClearBufferUAVSRV(apSrc);
}
}   // namespace f4m_14285a1e0

// @f4 0x14285a390
namespace f4m_14285a390 {
namespace BSGraphics {
    class Buffer {
    public:
        char pad00[0x50];
    };

    class IndexBuffer : public Buffer {
    };

    // The per-thread render context (layout as used here).
    struct RenderContext {
        void* pLockedContext;  // 00: set while the renderer is locked
    };

    class Renderer {
    public:
        void FUN_141d0b390();  // lock
        void FUN_141d0b3b0();  // unlock
        void FUN_141d0dc20(unsigned int uiSlot, Buffer* pBuffer);  // bind a compute buffer
        void FUN_141d0dc60(unsigned int uiSlot, Buffer* pBuffer);  // bind a compute buffer
        void SetComputeConstants(unsigned char* pData, unsigned int uiSize);
    };
}

extern __declspec(thread) BSGraphics::RenderContext* DAT_146a8cb20;  // this thread's render context
extern BSGraphics::Renderer DAT_1461e0900;                           // the renderer
extern unsigned int DAT_1438c99b8;                                   // log2 of the copy shader's group size

// The compute shader that copies index ranges.
class IndexCopyShader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Dispatch(unsigned int uiTechnique, unsigned int uiGroupsX, unsigned int uiGroupsY,
                          unsigned int uiGroupsZ);  // 10
};

extern IndexCopyShader* DAT_1467326b0;

class BSMeshCombinerUtility {
public:
    struct IBOffsetConstantBuffer {
        unsigned int NumThreads;    // 00
        unsigned int SrcStartByte;  // 04
        unsigned int DstStartByte;  // 08
        unsigned int Offsets;       // 0C
        unsigned int IndexCount;    // 10
        unsigned int pad[3];        // 14
    };

    static void CopyIndexBuffer(BSGraphics::IndexBuffer* apSrc, BSGraphics::IndexBuffer* apDst,
                                IBOffsetConstantBuffer& arConstantBuffer);
};

// src: PC_PDB_2019 0x14285a390
void BSMeshCombinerUtility::CopyIndexBuffer(BSGraphics::IndexBuffer* apSrc, BSGraphics::IndexBuffer* apDst,
                                            IBOffsetConstantBuffer& arConstantBuffer)
{
    bool bAlreadyLocked = false;
    if (DAT_146a8cb20->pLockedContext)
        bAlreadyLocked = true;

    unsigned int uiGroupMask = (1 << DAT_1438c99b8) - 1;
    unsigned int uiGroups = ((arConstantBuffer.NumThreads + uiGroupMask) & ~uiGroupMask) >> DAT_1438c99b8;
    unsigned int uiTechnique = ((arConstantBuffer.DstStartByte & 3) ? 1 : 0) |
                               ((arConstantBuffer.SrcStartByte & 3) ? 2 : 0) |
                               ((arConstantBuffer.IndexCount & 1) << 2);

    if (!bAlreadyLocked && !DAT_146a8cb20->pLockedContext)
        DAT_1461e0900.FUN_141d0b390();
    DAT_1461e0900.FUN_141d0dc20(0, apDst);
    DAT_1461e0900.FUN_141d0dc60(0, apSrc);
    DAT_1461e0900.SetComputeConstants(reinterpret_cast<unsigned char*>(&arConstantBuffer),
                                      sizeof(IBOffsetConstantBuffer));
    DAT_1467326b0->Dispatch(uiTechnique, uiGroups, 1, 1);
    if (!bAlreadyLocked && !DAT_146a8cb20->pLockedContext)
        DAT_1461e0900.FUN_141d0b3b0();
}
}   // namespace f4m_14285a390

// @f4 0x14285a4d0
namespace f4m_14285a4d0 {
namespace BSGraphics {
class Context;
class StructuredBuffer;
class VertexBuffer;

class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(unsigned int, unsigned int, bool, bool, const void*, bool, bool);
    void FUN_141d0b390(); // Enter the renderer critical section.
    void FUN_141d0b3b0(); // Leave the renderer critical section.
    void CSSetStructuredBufferSR(unsigned int, StructuredBuffer*);
    void FUN_141d0d940(unsigned int, VertexBuffer*); // Bind a vertex buffer as a compute UAV.
    void CSSetStructuredBufferUAV(unsigned int, StructuredBuffer*);
    void SetComputeConstants(unsigned char*, unsigned int);
    void ClearComputeShader();
    void DecRef(StructuredBuffer*);
};
}

class BSComputeShader {
public:
    virtual ~BSComputeShader();
    virtual void DeleteThis();
    virtual void Run(unsigned int technique, unsigned int groupsX, unsigned int groupsY, unsigned int groupsZ);
};

struct RendererThreadContext {
    BSGraphics::Context* context;
};

extern BSGraphics::Renderer DAT_1461e0900;
extern BSComputeShader* DAT_1467326a0;
extern unsigned int DAT_1438c99b8;
extern __declspec(thread) RendererThreadContext* DAT_146a8cb20;

struct MeshCombinerVertexTransform;

struct MeshCombinerOrigin {
    float x;
    float y;
    float z;
};

class BSMeshCombinerUtility {
public:
    struct VertexBufferCSData {
        const MeshCombinerVertexTransform* transforms;
        BSGraphics::StructuredBuffer* vertexTransformIndices;
        BSGraphics::VertexBuffer* destination;
        const MeshCombinerOrigin* origin;
        uint64_t sourceDesc;
        uint64_t destinationDesc;
        unsigned int sourcePositionOffset;
        unsigned int vertexCount;
        unsigned int transformCount;
        bool writeColors;
        bool expandPositions;
    };

    static void ProcessBuffers(VertexBufferCSData& data);
};

namespace {
struct MeshCombinerConstants {
    unsigned int sourceNormalOffset;
    unsigned int destinationNormalOffset;
    unsigned int sourceTangentOffset;
    unsigned int destinationTangentOffset;
    unsigned int sourceColorOffset;
    unsigned int destinationColorOffset;
    unsigned int sourcePositionOffset;
    unsigned int destinationStride;
    MeshCombinerOrigin origin;
    unsigned int vertexCount;
};

const uint64_t kNormalAttributes = (1ULL << 47) | (1ULL << 57);
const uint64_t kTangentAttributes = (1ULL << 48) | (1ULL << 58);
const uint64_t kColorAttributes = (1ULL << 49) | (1ULL << 59);
const unsigned int kOffsetMask = 0x3c;

enum MeshCombinerTechnique {
    kExpandPositions = 1,
    kWriteNormals = 2,
    kWriteTangents = 4,
    kWriteColors = 8,
    kReadColors = 16
};
}

// src: PC_PDB_2019 0x14285a4d0
void BSMeshCombinerUtility::ProcessBuffers(VertexBufferCSData& data)
{
    bool hasRenderContext = false;
    if (DAT_146a8cb20->context) {
        hasRenderContext = true;
    }

    const unsigned int groupShift = DAT_1438c99b8;
    const unsigned int groupSize = 1u << groupShift;
    const unsigned int paddedCount = (groupSize - 1) + data.vertexCount;
    const unsigned int groupsX = (paddedCount & ~(groupSize - 1)) >> groupShift;

    unsigned int technique = data.writeColors ? kWriteColors : 0;
    if (data.expandPositions) {
        technique |= kExpandPositions;
    }

    MeshCombinerConstants constants;
    const uint64_t destinationDesc = data.destinationDesc;
    if (destinationDesc & kNormalAttributes) {
        constants.sourceNormalOffset = ((data.sourceDesc >> 14) & kOffsetMask) + data.sourcePositionOffset;
        constants.destinationNormalOffset = (destinationDesc >> 14) & kOffsetMask;
        technique |= kWriteNormals;
    }
    if (destinationDesc & kTangentAttributes) {
        constants.sourceTangentOffset = ((data.sourceDesc >> 18) & kOffsetMask) + data.sourcePositionOffset;
        constants.destinationTangentOffset = (destinationDesc >> 18) & kOffsetMask;
        technique |= kWriteTangents;
    }
    if (data.writeColors) {
        technique |= kWriteColors;
        constants.sourceColorOffset = ((data.sourceDesc >> 22) & kOffsetMask) + data.sourcePositionOffset;
        constants.destinationColorOffset = (destinationDesc >> 22) & kOffsetMask;
        if (data.sourceDesc & kColorAttributes) {
            technique |= kReadColors;
        }
    }

    constants.sourcePositionOffset = data.sourcePositionOffset;
    constants.vertexCount = data.vertexCount;
    constants.destinationStride = static_cast<unsigned int>((destinationDesc & 0xf) << 2);
    constants.origin.x = data.origin->x;
    constants.origin.y = data.origin->y;
    constants.origin.z = data.origin->z;

    BSGraphics::StructuredBuffer* transforms = DAT_1461e0900.CreateStructuredBuffer(
        80, data.transformCount, false, false, data.transforms, false, false);
    if (!hasRenderContext && !DAT_146a8cb20->context) {
        DAT_1461e0900.FUN_141d0b390();
    }
    DAT_1461e0900.CSSetStructuredBufferSR(0, transforms);
    DAT_1461e0900.CSSetStructuredBufferSR(1, data.vertexTransformIndices);
    DAT_1461e0900.FUN_141d0d940(0, data.destination);
    DAT_1461e0900.SetComputeConstants(reinterpret_cast<unsigned char*>(&constants), sizeof(constants));
    DAT_1467326a0->Run(technique, groupsX, 1, 1);
    DAT_1461e0900.CSSetStructuredBufferSR(0, nullptr);
    DAT_1461e0900.CSSetStructuredBufferSR(1, nullptr);
    DAT_1461e0900.CSSetStructuredBufferUAV(0, nullptr);
    DAT_1461e0900.ClearComputeShader();
    if (!hasRenderContext && !DAT_146a8cb20->context) {
        DAT_1461e0900.FUN_141d0b3b0();
    }
    DAT_1461e0900.DecRef(transforms);
}
}   // namespace f4m_14285a4d0

// @f4 0x14285a780
namespace f4m_14285a780 {
extern uint8_t DAT_1438c94f0;
extern uint8_t DAT_1438c9500;

bool FUN_14285a780()
{
    if (DAT_1438c94f0 != 0) {
        if (DAT_1438c9500 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14285a780

// @f4 0x14285a7a0
namespace f4m_14285a7a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14285a7a0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14285a7a0

// @f4 0x14285a7b0
namespace f4m_14285a7b0 {
struct Manager14285a7b0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14285a7b0* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void FUN_140006840(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14285a7b0 {
    uint32_t id;

    bool FUN_14285a7b0(void* const* object);
};

bool Visitor14285a7b0::FUN_14285a7b0(void* const* object)
{
    if (*object != NULL)
    {
        FUN_140006840(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14285a7b0

// @f4 0x14285a840
namespace f4m_14285a840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14285a840(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14285a840

// @f4 0x14285a860
namespace f4m_14285a860 {
// A global object pointer passed as the first argument to the helper below.
extern void* DAT_1438ccfd8;

// Helper bound to its address in the shared symbol map.
void FUN_140004050(void* a, void* b);

bool FUN_14285a860(void* arg)
{
    FUN_140004050(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_14285a860

// @f4 0x14285a930
namespace f4m_14285a930 {
extern long DAT_145c08e70;
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();

class NiRefObject {
public:
  NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
  virtual ~NiRefObject() throw();
  virtual void DeleteThis() throw();
  void DecRefCount() throw() {
    unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
  long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}
  NiPointer &operator=(T *rhs) throw() {
    T *old = m_pObject;
    if (old != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->m_uiRefCount);
      m_pObject = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

struct NiPoint3A {
  float x, y, z, w;
  NiPoint3A(const NiPoint3 &p) throw() : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 DAT_145c08da0;

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase array;
  BSTArray() throw() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&array);
  }
};

class BSPointerAllocator {
public:
  BSPointerAllocator() throw() : uiCount(0) {}
  void *Allocate() throw();
  unsigned int uiCount;
};

template <class T> class NiTPointerAllocator {};

template <class T> struct NiTListItem {
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};

template <class Allocator, class T> class NiTPointerListBase {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  BSPointerAllocator m_kAllocator;
  NiTPointerListBase() throw() {
    m_pkHead = 0;
    m_pkTail = 0;
  }
};

class BSFadeNode;
extern BSFadeNode *DAT_146723a10;

template <class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
  NiTListItem<T> *pSpareNode;
  FadeNodeListT() throw() {
    pSpareNode = static_cast<NiTListItem<T> *>(this->m_kAllocator.Allocate());
    pSpareNode->m_element = DAT_146723a10;
  }
};

struct FadeLock : BSSpinLock {
  FadeLock() throw() {
    owningThread = 0;
    lockCount = 0;
  }
};

class NiLight : public NiRefObject {};
class BSFadeNode : public NiRefObject {};
class BSMultiBoundNode;
class BSPortal;
class NiNode;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry : public NiRefObject {};
class NiCamera : public NiRefObject {};
class NiTexture : public NiRefObject {};
class BSLensFlareRenderData;

class BSLight : public NiRefObject {
public:
  enum eShape { SHAPE_NONE = 0 };
  BSLight();
  virtual ~BSLight() throw();

  float fLODDimmer;
  float fLuminance;
  unsigned int usFrustumCull;
  unsigned int pad1c;
  char kGoboProjection[0x40];
  char kShapeRotation[0x24];
  char pad84[0xc];
  NiPoint3A bPointPosition;
  float fCenterAndHalfExtents[6];
  NiPointer<NiLight> spLight;
  FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
  FadeLock FadeNodeListLock;
  void *kGeomListFence;
  BSTArray<BSMultiBoundNode *> kMultiboundRooms;
  BSTArray<BSPortal *> kPortals;
  BSTArray<NiNode *> kProcessedNodes;
  BSPortalGraph *pPortalGraph;
  BSCullingProcess *pCullingProcess;
  NiPointer<BSGeometry> spGeometry;
  NiPointer<NiCamera> spCamera;
  NiPointer<NiTexture> spGoboTexture;
  unsigned int uiAddFadeNodeLock;
  unsigned int LensFlareLastFrame;
  unsigned int LensFlareFrameCount;
  unsigned int LensFlareIndex;
  bool bPointLight;
  bool bAmbientLight;
  bool bDynamicLight;
  bool bPortalStrict;
  bool bShowDebugTexture;
  bool bAffectLand;
  bool bAffectWater;
  bool bLODFade;
  bool bSpecular;
  bool bAttenuationOnly;
  bool bIgnoreRoughness;
  bool bIgnoreRim;
  bool bOccluded;
  bool bStencilVolume;
  bool bTemporary;
  eShape kShape;
  BSLensFlareRenderData *pLensFlare;
};

// src: PC_PDB_2019 0x14285a930
BSLight::BSLight()
    : fLODDimmer(0), fLuminance(0), usFrustumCull(0), bPointPosition(DAT_145c08da0), kGeomListFence(0),
      pPortalGraph(0), pCullingProcess(0), uiAddFadeNodeLock(0), bPointLight(false), bAmbientLight(false),
      bDynamicLight(false), bPortalStrict(false), bShowDebugTexture(false), bAffectLand(true), bAffectWater(false),
      bLODFade(true), bSpecular(true), bAttenuationOnly(false), bIgnoreRoughness(false), bIgnoreRim(false),
      bOccluded(false), bStencilVolume(false), bTemporary(false), kShape(SHAPE_NONE), pLensFlare(0) {
}
}   // namespace f4m_14285a930

// @f4 0x14285aac0
namespace f4m_14285aac0 {
extern long DAT_145c08e70;
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();

class NiRefObject {
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();
    void DecRefCount() throw() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }
    long m_uiRefCount;
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* rhs) throw() {
        if (m_pObject != rhs) {
            if (rhs)
                _InterlockedIncrement(&rhs->m_uiRefCount);
            T* old = m_pObject;
            m_pObject = rhs;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~BSTArray() throw() {
        clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class BSPointerAllocator {
public:
    void Deallocate(void* p) throw();
    unsigned __int64 uiCount;
};

template<class T> class NiTPointerAllocator {};

template<class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class Allocator, class T> class NiTPointerListBase {
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
    ~NiTPointerListBase() throw() { RemoveAll(); }
    void RemoveAll() throw();
};

template<class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    NiTListItem<T>* pSpareNode;
    ~FadeNodeListT() throw() {
        NiTListItem<T>* pNode = pSpareNode;
        pNode->m_element = 0;
        this->m_kAllocator.Deallocate(pNode);
    }
};


class NiLight : public NiRefObject {};
class BSFadeNode : public NiRefObject {};
class BSMultiBoundNode;
class BSPortal;
class NiNode;
class BSPortalGraph;
class BSGeometry : public NiRefObject {};
class NiCamera : public NiRefObject {};
class NiTexture : public NiRefObject {};
class BSLensFlareRenderData;

class BSCullingProcess {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual ~BSCullingProcess() throw();
};

class BSLight : public NiRefObject {
public:
    virtual ~BSLight() throw();
    void RemoveAllObjects() throw();

    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    char kGoboProjection[0x40];
    char kShapeRotation[0x24];
    char pad84[0xc];
    char bPointPosition[0x10];
    char fCenterAndHalfExtents[0x18];
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<BSMultiBoundNode*> kMultiboundRooms;
    BSTArray<BSPortal*> kPortals;
    BSTArray<NiNode*> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool flags[15];
    int kShape;
    BSLensFlareRenderData* pLensFlare;
};

// src: PC_PDB_2019 0x14285aac0
BSLight::~BSLight()
{
    RemoveAllObjects();
    spLight = 0;
    usFrustumCull = 0;
    kGeomListFence = 0;
    kMultiboundRooms.clear();
    kPortals.clear();
    kProcessedNodes.clear();
    if (pCullingProcess)
        delete pCullingProcess;
}
}   // namespace f4m_14285aac0
