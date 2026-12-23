// src/f4staging/f4blk_1427f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427fbc50
namespace f4m_1427fbc50 {
extern "C" void FUN_1428c8150(void* self, const char* name);
extern "C" void FUN_142805d00(void* self, int value);
extern "C" void FUN_1428c8fb0(void* self);

extern "C" void* DAT_14308faf8;
extern "C" void* DAT_14308fb90;
extern "C" void* DAT_14308fba8;

struct BSImagespaceShaderWaterDisplacementClearSimulation_1427fbc50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x100];
    uint64_t unk118;
    uint8_t unk120[0x38];
    uint64_t unk158;
    uint8_t unk160[0x68];
    const char* unk1c8;
    const char* unk1d0;
};

extern "C" void* FUN_1427fbc50(BSImagespaceShaderWaterDisplacementClearSimulation_1427fbc50* self)
{
    FUN_1428c8150(self, "ISWaterDisplacementClearSimulation");
    self->unk00 = (uint64_t)&DAT_14308faf8;
    self->unk10 = (uint64_t)&DAT_14308fb90;
    self->unk118 = (uint64_t)&DAT_14308fba8;
    FUN_142805d00(&self->unk158, 1);
    self->unk1c8 = "BSISWaterDisplacementClearSimulation";
    self->unk1d0 = "ISWaterDisplacement";
    FUN_1428c8fb0(self);
    return self;
}
}   // namespace f4m_1427fbc50

// @f4 0x1427fbcd0
namespace f4m_1427fbcd0 {
bool FUN_141b10f40(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return FUN_141b10f40(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

// src: RTTI.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool clearCache);
};

namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class BSTriShape;

// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterDisplacementNormals : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementNormals();
};

static_assert(sizeof(BSImagespaceShaderWaterDisplacementNormals) == 0x240, "Shader size");

void FUN_1428c8fb0(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fbcd0
BSImagespaceShaderWaterDisplacementNormals::BSImagespaceShaderWaterDisplacementNormals()
    : BSImagespaceShader("ISWaterDisplacementNormals")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterDisplacementNormals";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("DisplaceMap");

    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fbcd0

// @f4 0x1427fbf70
namespace f4m_1427fbf70 {
struct Object;

struct Member158_Object
{
	char data[0x70];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0x38];
	Member158_Object k158;
	char* p1c8;
	char* p1d0;
};

extern char DAT_143090148[];
extern char DAT_14308fc58[];
extern char DAT_143090128[];
extern void* DAT_143090018[];
extern void* DAT_1430900b0[];
extern void* DAT_1430900c8[];
void FUN_1428c8150(Object*, void*);
void FUN_142805d00(void*, unsigned int);
void FUN_1428c8fb0(Object*);

Object* FUN_1427fbf70(Object* apThis)
{
	FUN_1428c8150(apThis, DAT_143090128);
	apThis->pVtable = DAT_143090018;
	apThis->pVtable10 = DAT_1430900b0;
	apThis->pVtable118 = DAT_1430900c8;
	FUN_142805d00(&apThis->k158, 1);
	apThis->p1c8 = DAT_143090148;
	apThis->p1d0 = DAT_14308fc58;
	FUN_1428c8fb0(apThis);
	return apThis;
}
}   // namespace f4m_1427fbf70

// @f4 0x1427fbff0
namespace f4m_1427fbff0 {
bool FUN_141b10f40(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return FUN_141b10f40(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

// src: RTTI.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool clearCache);
};

namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class BSTriShape;

// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterDisplacementTexOffset : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementTexOffset();
};

static_assert(sizeof(BSImagespaceShaderWaterDisplacementTexOffset) == 0x240, "Shader size");

void FUN_1428c8fb0(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fbff0
BSImagespaceShaderWaterDisplacementTexOffset::BSImagespaceShaderWaterDisplacementTexOffset()
    : BSImagespaceShader("ISWaterDisplacementTexOffset")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterDisplacementTexOffset";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("DisplaySampler");

    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fbff0
