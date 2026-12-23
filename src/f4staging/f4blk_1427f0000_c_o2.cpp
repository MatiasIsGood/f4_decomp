// src/f4staging/f4blk_1427f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427fc3f0
namespace f4m_1427fc3f0 {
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
class BSImagespaceShaderWaterRainHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterRainHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterRainHeightmap) == 0x240, "Shader size");

void FUN_1428c8fb0(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc3f0
BSImagespaceShaderWaterRainHeightmap::BSImagespaceShaderWaterRainHeightmap()
    : BSImagespaceShader("ISWaterRainHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterRainHeightmap";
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
    textureNames.Add("HeightMap");

    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fc3f0

// @f4 0x1427fc690
namespace f4m_1427fc690 {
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
class BSImagespaceShaderWaterSmoothHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterSmoothHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterSmoothHeightmap) == 0x240, "Shader size");

void FUN_1428c8fb0(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc690
BSImagespaceShaderWaterSmoothHeightmap::BSImagespaceShaderWaterSmoothHeightmap()
    : BSImagespaceShader("ISWaterSmoothHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterSmoothHeightmap";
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
    textureNames.Add("HeightMap");

    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fc690

// @f4 0x1427fc930
namespace f4m_1427fc930 {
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
class BSImagespaceShaderWaterWadingHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterWadingHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterWadingHeightmap) == 0x240, "Shader size");

void FUN_1428c8fb0(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc930
BSImagespaceShaderWaterWadingHeightmap::BSImagespaceShaderWaterWadingHeightmap()
    : BSImagespaceShader("ISWaterWadingHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterWadingHeightmap";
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
    textureNames.Add("HeightMap");

    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427fc930

// @f4 0x1427fcbd0
namespace f4m_1427fcbd0 {
void FUN_14284c680(void* apThis);

void* FUN_1427fcbd0(void* apThis)
{
	FUN_14284c680(apThis);
	return apThis;
}
}   // namespace f4m_1427fcbd0
