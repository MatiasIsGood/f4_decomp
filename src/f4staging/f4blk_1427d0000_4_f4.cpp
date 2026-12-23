// src/f4staging/f4blk_1427d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x1427d4410
namespace f4m_1427d4410 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* alloc);

// The scene node base that BSTreeNode builds on; its destructor is the shared tail call.
class BSTreeNodeBase_FUN_1427d3af0
{
public:
	virtual ~BSTreeNodeBase_FUN_1427d3af0();
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
};

struct HeapArray
{
	BSTArrayHeapAllocator alloc;
	BSTArrayBase base;

	~HeapArray()
	{
		if (alloc.data) {
			alloc.Deallocate();
			base.size = 0;
		}
		FUN_141b10fc0(&base);
		FUN_141b11250(&alloc);
	}
};

// src: RTTI (vtable name BSTreeNode): destructor that frees its two heap arrays.
class BSTreeNode : public BSTreeNodeBase_FUN_1427d3af0
{
public:
	virtual ~BSTreeNode();

	HeapArray array1F0;
	HeapArray array208;
};

BSTreeNode::~BSTreeNode()
{
}
}   // namespace f4m_1427d4410

// @f4 0x1427d4f90
namespace f4m_1427d4f90 {
// Renderer start-up: loads the shader package, builds the shader sets, fills the
// shader callback tables and makes the eye cube map and the gore test texture set.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_141b0f450(MemoryManager*, int*);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct RefObject {
    virtual ~RefObject();
    virtual void DeleteThis();
    long refCount;
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&refCount);
        if (count == 0) DeleteThis();
        return count;
    }
};

static inline void Assign(RefObject*& slot, RefObject* const& value)
{
    RefObject* previous = slot;
    if (previous != value) {
        if (value) _InterlockedIncrement((long*)&value->refCount);
        slot = value;
        if (previous) previous->DecRefCount();
    }
}

struct ShaderStream {
    void* file;
    void* buffer;
    bool open;
    const char* name;
};

extern bool DAT_146721abc;
extern unsigned DAT_1438c5090;
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void FUN_141cc5b30(ShaderStream*, const char*, void*, bool);
void FUN_141cc5dc0(ShaderStream*);
void FUN_142891450(RefObject*, ShaderStream*);
RefObject* FUN_142832b20(void*);
RefObject* FUN_142889380(void*);
RefObject* FUN_1428bee80(void*);
RefObject* FUN_14287abf0(void*);
RefObject* FUN_142885410(void*);
RefObject* FUN_14289ccf0(void*);
RefObject* FUN_1428ba060(void*);
RefObject* FUN_14288bc50(void*);
RefObject* FUN_142861e80(void*);
RefObject* FUN_1428c0130(void*);
RefObject* FUN_1428761e0(void*);
RefObject* FUN_1428839a0(void*);
extern RefObject* DAT_146721fa8;
extern RefObject* DAT_146721f70;
extern RefObject* DAT_146721f78;
extern RefObject* DAT_146721f98;
extern RefObject* DAT_146721f60;
extern RefObject* DAT_146721fa0;
extern RefObject* DAT_146721f68;
extern RefObject* DAT_146721fb0;
extern RefObject* DAT_146721f80;
extern RefObject* DAT_146721f88;
extern RefObject* DAT_146721f90;
extern RefObject* DAT_146721fb8;
void FUN_14286dc90(ShaderStream*);
void FUN_142860300(ShaderStream*);
void FUN_14286df30(ShaderStream*);
void FUN_14283afd0(ShaderStream*);
void FUN_1428604b0(ShaderStream*);

struct EffectState { void* vtable; bool enabled; };
struct EffectList { uint8_t header[0x88]; EffectState* fxaa; };
struct ShaderManager { void* vtable; void* device; void* renderer; EffectList* effects; };
ShaderManager* FUN_1427d9950(void*);
extern ShaderManager* DAT_1467220e8;
extern ShaderStream* DAT_146733320;

struct Renderer;
extern Renderer DAT_1461e0900;
extern Renderer DAT_146541ef0;
void FUN_141d120f0(Renderer*, ShaderStream*);
void FUN_141d21b90(Renderer*);
extern const char* DAT_1438c51b8;
extern int DAT_146541f98;
extern int DAT_1438ca538;
extern int DAT_1467333d0;
extern bool DAT_1438c4d00;
extern bool DAT_1438c4d18;
extern bool DAT_146721bd1;
extern bool DAT_146721bd2;
void FUN_1427d5d40();
void FUN_14287fae0();
void UpdateMeshLODFadeSettings();
void FUN_1427ccad0();
void FUN_14282a430();
void FUN_14285bb70();

typedef void (*ShaderCallback)();
extern ShaderCallback DAT_146722db0[40];
extern ShaderCallback DAT_146722ef0[40];
extern "C" void DAT_14282d6e0();
void FUN_14282d6f0();
void FUN_14282d770();
void FUN_14282d800();
void FUN_14282d900();
void FUN_14282d980();
void FUN_14282d000();
void FUN_14282da60();
void FUN_14282dc20();
void FUN_14282daf0();
void FUN_14282e530();
extern "C" void DAT_14282e460();
void FUN_14282e470();
void FUN_14282e4e0();
void FUN_14282e5f0();
void FUN_14282e6b0();
void FUN_14282e6f0();

extern float DAT_1438cb428;
extern float DAT_1467333d4;
extern float DAT_1467333d8;
extern float DAT_1438cb440;
extern float DAT_1467333dc;
extern float DAT_1467333e0;
extern float DAT_1438cb3ec;
extern float DAT_1438c93b0;
extern float DAT_1467333e4;
extern float DAT_1438c5040;
extern float DAT_1438c5058;
extern float DAT_146721bfc;
extern float DAT_146721c00;
int FUN_141ba5580();
void FUN_141c963b0(const char*, RefObject**, bool, bool, int, bool, bool, bool);
extern RefObject* DAT_146541fc8;

// One texture file name of a texture set.
struct TextureName_FUN_141b41ca0 {
    TextureName_FUN_141b41ca0();
    const char* name;
};

// The texture set base (NiObject + texture lookups).
class BSTextureSet_FUN_141b94ee0 {
public:
    BSTextureSet_FUN_141b94ee0();
    virtual ~BSTextureSet_FUN_141b94ee0();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeometry();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsBhkNPCollisionObject();
    virtual void* IsAccumulator();
    virtual void* CreateClone(void* cloning);
    virtual void LoadBinary(void* stream);
    virtual void LinkObject(void* stream);
    virtual bool RegisterStreamables(void* stream);
    virtual void SaveBinary(void* stream);
    virtual bool IsEqual(void* object);
    virtual void ProcessClone(void* cloning);
    virtual void PostLinkObject(void* stream);
    virtual bool StreamCanSkip();
    virtual void* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize();
    virtual void* GetGroup();
    virtual void SetGroup(void* group);
    virtual void* IsNiControllerManager();
    virtual void AddViewerStrings(void* strings);
    virtual const void* GetTextureFilenameFS(int type);
    virtual const char* GetTextureFilename(int type);
    virtual void GetTexture(int type, void* texture, bool srgb);
    virtual void SetTextureFilename(int type, const char* name);
    long refCount;
};

// src: RTTI (vtable ??_7BSShaderTextureSet@@6B@)
class BSShaderTextureSet : public BSTextureSet_FUN_141b94ee0 {
public:
    BSShaderTextureSet() {}
    TextureName_FUN_141b41ca0 textures[10];
};

extern BSTArrayHeapAllocator DAT_146721b58;
extern BSTArrayBase DAT_146721b68;

struct AllocationContext {
    int previous;
    void Enter(int context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

class BSShaderManager {
public:
    static void Initialize();
};

// src: PC_PDB_2019 0x1427d4f90
void BSShaderManager::Initialize()
{
    AllocationContext scope;
    scope.Enter(26);
    if (!DAT_146721abc) {
        char filename[260];
        FormatTextBuffer(filename, sizeof(filename), "SHADERSFX/Shaders%03u.fxp", DAT_1438c5090);
        ShaderStream stream;
        FUN_141cc5b30(&stream, filename, 0, true);
        void* storage;
        storage = HeapAllocate(0x120);
        Assign(DAT_146721fa8, storage ? FUN_142832b20(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f70, storage ? FUN_142889380(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f78, storage ? FUN_1428bee80(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f98, storage ? FUN_14287abf0(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f60, storage ? FUN_142885410(storage) : 0);
        storage = HeapAllocate(0x158);
        Assign(DAT_146721fa0, storage ? FUN_14289ccf0(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f68, storage ? FUN_1428ba060(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721fb0, storage ? FUN_14288bc50(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f80, storage ? FUN_142861e80(storage) : 0);
        storage = HeapAllocate(0x140);
        Assign(DAT_146721f88, storage ? FUN_1428c0130(storage) : 0);
        storage = HeapAllocate(0x128);
        Assign(DAT_146721f90, storage ? FUN_1428761e0(storage) : 0);
        storage = HeapAllocate(0x128);
        Assign(DAT_146721fb8, storage ? FUN_1428839a0(storage) : 0);
        FUN_142891450(DAT_146721fa8, &stream);
        FUN_142891450(DAT_146721f70, &stream);
        FUN_142891450(DAT_146721f78, &stream);
        FUN_142891450(DAT_146721f98, &stream);
        FUN_142891450(DAT_146721f60, &stream);
        FUN_142891450(DAT_146721fa0, &stream);
        FUN_142891450(DAT_146721f68, &stream);
        FUN_142891450(DAT_146721fb0, &stream);
        FUN_142891450(DAT_146721f80, &stream);
        FUN_142891450(DAT_146721f88, &stream);
        FUN_142891450(DAT_146721f90, &stream);
        FUN_142891450(DAT_146721fb8, &stream);
        FUN_14286dc90(&stream);
        FUN_142860300(&stream);
        FUN_14286df30(&stream);
        AllocationContext shaderContext;
        shaderContext.Enter(31);
        DAT_146733320 = &stream;
        storage = HeapAllocate(0x1b8);
        DAT_1467220e8 = storage ? FUN_1427d9950(storage) : 0;
        shaderContext.Leave();
        FUN_141d120f0(&DAT_1461e0900, &stream);
        FUN_14283afd0(&stream);
        FUN_1428604b0(&stream);
        FUN_1427d5d40();
        DAT_1467220e8->effects->fxaa->enabled = _stricmp(DAT_1438c51b8, "fxaa") == 0;
        DAT_146541f98 = _stricmp(DAT_1438c51b8, "taa") == 0;
        DAT_146721abc = true;
        DAT_1467333d0 = DAT_1438ca538;
        DAT_146721bd1 = DAT_1438c4d00;
        DAT_146721bd2 = DAT_1438c4d18;
        FUN_141cc5dc0(&stream);
    }
    for (unsigned index = 0; index < 39; ++index) DAT_146722ef0[index] = 0;
    for (unsigned index = 0; index < 39; ++index) DAT_146722db0[index] = FUN_14282d000;
    DAT_146722db0[19] = DAT_14282d6e0;
    DAT_146722db0[20] = FUN_14282d6f0;
    DAT_146722db0[18] = FUN_14282d770;
    DAT_146722db0[13] = FUN_14282d800;
    DAT_146722db0[15] = FUN_14282d800;
    DAT_146722db0[16] = FUN_14282d800;
    DAT_146722db0[17] = FUN_14282d800;
    DAT_146722db0[37] = FUN_14282d770;
    DAT_146722db0[21] = FUN_14282d900;
    DAT_146722db0[22] = FUN_14282d900;
    DAT_146722db0[33] = FUN_14282d980;
    DAT_146722db0[34] = FUN_14282d980;
    DAT_146722db0[35] = FUN_14282d980;
    DAT_146722db0[0] = FUN_14282d000;
    DAT_146722db0[36] = FUN_14282da60;
    DAT_146722ef0[0] = FUN_14282dc20;
    DAT_146722db0[14] = FUN_14282daf0;
    DAT_146722ef0[33] = FUN_14282e530;
    DAT_146722ef0[20] = DAT_14282e460;
    DAT_146722ef0[35] = FUN_14282e530;
    DAT_146722ef0[13] = FUN_14282e470;
    DAT_146722ef0[15] = FUN_14282e470;
    DAT_146722ef0[16] = FUN_14282e470;
    DAT_146722ef0[17] = FUN_14282e470;
    DAT_146722db0[39] = FUN_14282d000;
    DAT_146722ef0[21] = FUN_14282e4e0;
    DAT_146722ef0[22] = FUN_14282e4e0;
    DAT_146722ef0[34] = FUN_14282e5f0;
    DAT_146722ef0[39] = FUN_14282dc20;
    DAT_146722ef0[36] = FUN_14282e6b0;
    DAT_146722ef0[14] = FUN_14282e6f0;
    FUN_14287fae0();
    UpdateMeshLODFadeSettings();
    FUN_1427ccad0();
    FUN_14282a430();
    FUN_14285bb70();
    DAT_1467333d4 = DAT_1438cb428;
    DAT_1467333d8 = powf(DAT_1438cb428, 2.0f);
    DAT_1467333dc = DAT_1438cb440 > 1000.0f ? DAT_1438cb440 : 1000.0f;
    DAT_1467333e0 = 1.0f;
    DAT_1438cb3ec = 1.0f;
    DAT_1467333e4 = !(DAT_1438c93b0 >= 0.0f) ? 0.0f : DAT_1438c93b0;
    DAT_146721bfc = DAT_1438c5040;
    DAT_146721c00 = DAT_1438c5058;
    FUN_141d21b90(&DAT_146541ef0);
    RefObject* eye = 0;
    FUN_141c963b0("Textures\\Shared\\Cubemaps\\EyeCubeMap.dds", &eye, true, true, FUN_141ba5580(), false, true, false);
    if (!eye && DAT_146541fc8) {
        RefObject* fallback = DAT_146541fc8;
        _InterlockedIncrement((long*)&fallback->refCount);
        eye = fallback;
    }
    Assign(DAT_146541fc8, eye);
    RefObject* retained = eye;
    BSShaderTextureSet* textures;
    void* block = HeapAllocate(sizeof(BSShaderTextureSet));
    if (block) {
        textures = new (block) BSShaderTextureSet;
    } else {
        textures = 0;
    }
    char path[260];
    strcpy_s(path, sizeof(path), "Data\\Textures\\Effects\\TestMeatcapGore01_d.dds");
    textures->SetTextureFilename(0, path);
    strcpy_s(path, sizeof(path), "Data\\Textures\\Effects\\TestMeatcapGore01_n.dds");
    textures->SetTextureFilename(1, path);
    strcpy_s(path, sizeof(path), "Data\\Textures\\Effects\\TestMeatcapGore01_h.dds");
    textures->SetTextureFilename(3, path);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&DAT_146721b58);
    uint32_t index = DAT_146721b68.AddUninitialized(allocator, DAT_146721b58.capacity, sizeof(BSShaderTextureSet*));
    if (index != (uint32_t)-1) {
        BSShaderTextureSet** slot = static_cast<BSShaderTextureSet**>(DAT_146721b58.data) + index;
        if (slot) *slot = textures;
    }
    if (retained && !_InterlockedDecrement((long*)&retained->refCount)) eye->DeleteThis();
    scope.Leave();
}
}   // namespace f4m_1427d4f90
