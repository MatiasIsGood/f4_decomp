// src/f4staging/f4blk_141d10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <comdef.h>
#include <string.h>

// @f4 0x141d19050
namespace f4m_141d19050 {
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11Resource {};
struct ID3D11Texture2D : ID3D11Resource {};
struct _GUID;
enum DXGI_FORMAT { RGBA8 = 28, BGRA8 = 87, BGRX8 = 88 };
namespace DirectX {
struct Image {
  size_t width, height;
  DXGI_FORMAT format;
  size_t rowPitch, slicePitch;
  unsigned char *pixels;
};
struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  int dimension;
};
class ScratchImage {
  size_t _nimages, _size;
  TexMetadata _metadata;
  Image *_image;
  unsigned char *_memory;

public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  void Release();
  const Image *GetImage(size_t, size_t, size_t) const;
};
enum WICCodecs { BMP = 1, JPEG, PNG };
long CaptureTexture(ID3D11Device *, ID3D11DeviceContext *, ID3D11Resource *,
                    ScratchImage &);
long Convert(const Image &, DXGI_FORMAT, unsigned long, float, ScratchImage &);
long SaveToDDSFile(const Image *, size_t, const TexMetadata &, unsigned long,
                   const wchar_t *);
long SaveToTGAFile(const Image &, const wchar_t *);
const _GUID &GetWICCodec(WICCodecs);
long SaveToWICFile(const Image &, unsigned long, const _GUID &,
                   const wchar_t *);
} // namespace DirectX
struct RendererDevice {
  char rendererState[0x48];
  ID3D11Device *device;
  ID3D11DeviceContext *context;
};
extern RendererDevice *DAT_14609bf80;
namespace BSGraphics {
enum TextureFileFormat { Bitmap, Jpeg, Targa, Png, Dds };
// src: PC_PDB_2019 0x141d19050
void SaveD3D11TextureToFile(ID3D11Texture2D *apTexture, const char *apFilename,
                            TextureFileFormat eFormat, bool abSaveAlphaChannel,
                            bool abNoConversion) {
  using namespace DirectX;
  ScratchImage captured;
  CaptureTexture(DAT_14609bf80->device, DAT_14609bf80->context, apTexture,
                 captured);
  wchar_t pfilenameW[260];
  mbstowcs(pfilenameW, apFilename, 260);
  const Image *image = captured.GetImage(0, 0, 0);
  if (abSaveAlphaChannel && image->format == RGBA8) {
    abSaveAlphaChannel = false;
    const unsigned char *row = image->pixels;
    for (size_t y = 0; y < image->height && !abSaveAlphaChannel;
         row += image->rowPitch, ++y) {
      const unsigned char *alpha = row + 3;
      const unsigned char *end = alpha + 4 * image->width;
      for (; alpha < end && !abSaveAlphaChannel; alpha += 4)
        if (*alpha != 255)
          abSaveAlphaChannel = true;
    }
  }
  ScratchImage converted;
  if (!abNoConversion || eFormat != Dds) {
    Convert(*image, abSaveAlphaChannel ? BGRA8 : BGRX8, 0, 0.0f, converted);
    image = converted.GetImage(0, 0, 0);
  }
  switch (eFormat) {
  case Bitmap:
    SaveToWICFile(*image, 0, GetWICCodec(BMP), pfilenameW);
    break;
  case Jpeg:
    SaveToWICFile(*image, 0, GetWICCodec(JPEG), pfilenameW);
    break;
  case Targa:
    SaveToTGAFile(*image, pfilenameW);
    break;
  case Png:
    SaveToWICFile(*image, 0, GetWICCodec(PNG), pfilenameW);
    break;
  case Dds: {
    TexMetadata meta;
    memset(&meta, 0, sizeof(meta));
    meta.width = image->width;
    meta.height = image->height;
    meta.depth = 1;
    meta.arraySize = 1;
    meta.mipLevels = 1;
    meta.format = image->format;
    meta.dimension = 3;
    SaveToDDSFile(image, 1, meta, 0, pfilenameW);
    break;
  }
  }
}
} // namespace BSGraphics
}   // namespace f4m_141d19050

// @f4 0x141d192a0
namespace f4m_141d192a0 {
extern const char DAT_142e35f50[];  // "Last Win32 COM error: '%s'"

void FUN_141b15ea0(const char* format, const char* text);

// BSGraphics::`anonymous namespace'::DebugPrintLastComError
void FUN_141d192a0()  // src: PC_PDB_2019 0x141d192a0
{
    HRESULT lastError = (HRESULT)GetLastError();
    if (lastError > 0)
        lastError = (HRESULT)((unsigned short)lastError | 0x80070000u);

    _com_error cerr(lastError);
    FUN_141b15ea0(DAT_142e35f50, cerr.ErrorMessage());
}
}   // namespace f4m_141d192a0

// @f4 0x141d19330
namespace f4m_141d19330 {
// FUN_141d19330: copies a .bmp file image to the clipboard as CF_DIB (skipping the 14-byte
// file header). Returns whether the clipboard took the data.

extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* a_window);
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) void* __stdcall SetClipboardData(unsigned int a_format, void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int a_flags, unsigned long long a_bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* a_memory);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* a_memory);

struct WindowState
{
    unsigned char pad00[0x58];
    void* window;
};

extern WindowState* DAT_14609bf80;

bool FUN_141d19330(const unsigned char* a_bitmapFile, unsigned int a_size)
{
    if (!OpenClipboard(DAT_14609bf80->window)) {
        return false;
    }
    if (!EmptyClipboard()) {
        return false;
    }
    a_size -= 14;
    void* memory = GlobalAlloc(2, a_size);
    if (!memory) {
        return false;
    }
    void* locked = GlobalLock(memory);
    memcpy(locked, a_bitmapFile + 14, a_size);
    GlobalUnlock(memory);
    if (!SetClipboardData(8, memory)) {
        CloseClipboard();
        return false;
    }
    CloseClipboard();
    GlobalFree(memory);
    return true;
}
}   // namespace f4m_141d19330

// @f4 0x141d19400
namespace f4m_141d19400 {
struct D3D11_SHADER_DESC
{
    unsigned int Version;
    const char* Creator;
    unsigned int Flags;
    unsigned int ConstantBuffers;
    unsigned int BoundResources;
    unsigned int InputParameters;
};

struct D3D11_SIGNATURE_PARAMETER_DESC
{
    const char* SemanticName;
    unsigned int SemanticIndex;
    unsigned int Register;
    unsigned int SystemValueType;
    unsigned int ComponentType;
    unsigned char Mask;
    unsigned char ReadWriteMask;
    unsigned int Stream;
    unsigned int MinPrecision;
};

struct ID3D11ShaderReflection
{
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(D3D11_SHADER_DESC*) = 0;
    virtual void* GetConstantBufferByIndex(unsigned int) = 0;
    virtual void* GetConstantBufferByName(const char*) = 0;
    virtual long GetResourceBindingDesc(unsigned int, void*) = 0;
    virtual long GetInputParameterDesc(unsigned int, D3D11_SIGNATURE_PARAMETER_DESC*) = 0;
};

unsigned __int64 FUN_141d19400(ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC& shader)
{
    struct Attribute
    {
        const char* semantic;
        unsigned int index;
        unsigned __int64 mask;
    };
    bool present[10] = {};
    const Attribute attributes[] = {
        {"POSITION", 0, 0x0040100000000000ull},
        {"TEXCOORD", 0, 0x0080200000000f00ull},
        {"TEXCOORD", 1, 0x010040000000f000ull},
        {"NORMAL", 0, 0x02008000000f0000ull},
        {"BINORMAL", 0, 0x0401000000f00000ull},
        {"COLOR", 0, 0x080200000f000000ull},
        {"BLENDWEIGHT", 0, 0x10040000f0000000ull},
        {"TEXCOORD", 3, 0x2008000f00000000ull},
        {"TEXCOORD", 2, 0x401000f000000000ull},
        {"TEXCOORD", 4, 0x80200f0000000000ull}
    };
    for (unsigned int input = 0; input < shader.InputParameters; ++input) {
        D3D11_SIGNATURE_PARAMETER_DESC desc;
        reflection->GetInputParameterDesc(input, &desc);
        for (unsigned int attr = 0; attr < 10; ++attr) {
            if (strcmp(desc.SemanticName, attributes[attr].semantic) == 0 &&
                desc.SemanticIndex == attributes[attr].index) {
                present[attr] = true;
                break;
            }
        }
    }

    if (present[7])
        present[8] = false;
    unsigned __int64 mask = 0xff;
    for (unsigned int attr = 0; attr < 10; ++attr) {
        if (present[attr])
            mask |= attributes[attr].mask;
    }
    return mask;
}
}   // namespace f4m_141d19400

// @f4 0x141d196d0
namespace f4m_141d196d0 {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_FUN_141d196d0
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_FUN_141d196d0
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_FUN_141d196d0 buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void FUN_141d196d0(Shader_FUN_141d196d0* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* buffers[3];
	buffers[0] = 0;
	buffers[1] = 0;
	buffers[2] = 0;
	for (uint32_t i = 0; i < desc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC bufferDesc;
		buffer->GetDesc(&bufferDesc);
		if (!strncmp("PerTechnique", bufferDesc.Name, 10))
			buffers[0] = buffer;
		if (!strncmp("PerMaterial", bufferDesc.Name, 10))
			buffers[1] = buffer;
		if (!strncmp("PerGeometry", bufferDesc.Name, 10))
			buffers[2] = buffer;
	}

	memset(shader->constantOffsets, 0xFF, sizeof(shader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = buffers[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC bufferDesc;
			buffer->GetDesc(&bufferDesc);
			for (uint32_t v = 0; v < bufferDesc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC variableDesc;
				variable->GetDesc(&variableDesc);
				uint32_t k;
				for (k = 0; k < constantCount; ++k)
				{
					const char* variableName = variableDesc.Name;
					const char* constantName = GetConstantName(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < constantCount && (variableDesc.uFlags & 2))
					shader->constantOffsets[k] = (uint8_t)(variableDesc.StartOffset >> 2);
			}
			shader->buffers[b].registerCount = (bufferDesc.Size + 15) >> 4;
		}
		else
			shader->buffers[b].registerCount = 0;
	}
}
}   // namespace f4m_141d196d0

// @f4 0x141d19910
namespace f4m_141d19910 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* DAT_142c173b8;
extern "C" void* DAT_142c17470;
extern "C" void* DAT_142c17508;
extern "C" char DAT_14384f890;

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share, void* sa, uint32_t disposition, uint32_t flags, void* template_);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t bytes, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct Cls_141d19910 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

extern "C" void FUN_141d19910(const char* name, uint32_t id, Cls_141d19910* data)
{
    if (DAT_14384f890 == 0) {
        return;
    }
    char path[0x104];
    FUN_1400431d0(path, 0x104, "Data/ShaderCache/%s%X.vsc", name, id);
    void* file = CreateFileA(path, 0x40000000U, 0, nullptr, 2, 0x80, nullptr);
    if (file == reinterpret_cast<void*>(-1)) {
        return;
    }
    uint32_t written;
    uint32_t size = data->unk10 + 0x88;
    WriteFile(file, &size, 4, &written, nullptr);
    WriteFile(file, data, size, &written, nullptr);
    CloseHandle(file);
}
}   // namespace f4m_141d19910

// @f4 0x141d19a00
#pragma push_macro("FILE_ATTRIBUTE_NORMAL")
#pragma push_macro("GENERIC_READ")
#pragma push_macro("INVALID_HANDLE_VALUE")
#pragma push_macro("OPEN_EXISTING")
namespace f4m_141d19a00 {
// Win32 declarations (the kit has no Windows SDK).
typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;

struct FILETIME
{
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

struct BY_HANDLE_FILE_INFORMATION
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD dwVolumeSerialNumber;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD nNumberOfLinks;
    DWORD nFileIndexHigh;
    DWORD nFileIndexLow;
};

struct SECURITY_ATTRIBUTES;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(const char* lpFileName, DWORD dwDesiredAccess,
    DWORD dwShareMode, SECURITY_ATTRIBUTES* lpSecurityAttributes, DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
extern "C" __declspec(dllimport) BOOL __stdcall GetFileInformationByHandle(HANDLE hFile,
    BY_HANDLE_FILE_INFORMATION* lpFileInformation);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FILETIME* lpFileTime1, const FILETIME* lpFileTime2);
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);

#define INVALID_HANDLE_VALUE ((HANDLE)(__int64)-1)
#define GENERIC_READ 0x80000000
#define OPEN_EXISTING 3
#define FILE_ATTRIBUTE_NORMAL 0x80

namespace BSGraphics
{
    void* IsCacheFileValid(const char* apCacheFilename, const char* apShaderFilename);
}

// src: PC_PDB_2019 0x141d19a00
// Opens the shader cache file; if its shader source is newer, closes it again and returns INVALID_HANDLE_VALUE.
void* BSGraphics::IsCacheFileValid(const char* apCacheFilename, const char* apShaderFilename)
{
    HANDLE hCacheFile = CreateFileA(apCacheFilename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hCacheFile != INVALID_HANDLE_VALUE)
    {
        HANDLE hShaderFile = CreateFileA(apShaderFilename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (hShaderFile != INVALID_HANDLE_VALUE)
        {
            BY_HANDLE_FILE_INFORMATION cacheInfo;
            BY_HANDLE_FILE_INFORMATION shaderInfo;
            GetFileInformationByHandle(hCacheFile, &cacheInfo);
            GetFileInformationByHandle(hShaderFile, &shaderInfo);
            if (CompareFileTime(&shaderInfo.ftLastWriteTime, &cacheInfo.ftLastWriteTime) == 1)
            {
                CloseHandle(hCacheFile);
                hCacheFile = INVALID_HANDLE_VALUE;
            }
            CloseHandle(hShaderFile);
        }
    }
    return hCacheFile;
}
}   // namespace f4m_141d19a00
#pragma pop_macro("FILE_ATTRIBUTE_NORMAL")
#pragma pop_macro("GENERIC_READ")
#pragma pop_macro("INVALID_HANDLE_VALUE")
#pragma pop_macro("OPEN_EXISTING")

// @f4 0x141d19af0
namespace f4m_141d19af0 {
// src: strings "Data/ShaderCache/%s%X.vsc" and "Data/Shaders/%s": loads a compiled vertex shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};
MemoryManager* FUN_1400048a0();

struct RenderDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual long CreateVertexShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* DAT_14609bf88;

struct VertexShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
VertexShader* FUN_141d168a0(uint32_t size);

extern bool DAT_14384f890;
extern "C" const char DAT_142e35fc0[];
extern "C" const char DAT_142e35fe0[];

VertexShader* FUN_141d19af0(const char* name, const char* prefix, uint32_t id)
{
    VertexShader* result = 0;
    if (DAT_14384f890) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, DAT_142e35fc0, prefix, id);
        FormatTextBuffer(sourcePath, 0x104, DAT_142e35fe0, name);
        void* file = CreateFileA(cachePath, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(sourcePath, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t size = 0;
                uint32_t read;
                if (ReadFile(file, &size, 4, &read, 0) && read == 4) {
                    result = FUN_141d168a0(size);
                    if (ReadFile(file, result, size, &read, 0) && read == size) {
                        DAT_14609bf88->CreateVertexShader(result->code, result->length, 0, &result->shader);
                    } else {
                        FUN_1400048a0()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace f4m_141d19af0

// @f4 0x141d19d20
namespace f4m_141d19d20 {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_FUN_141d19d20
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_FUN_141d19d20
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_FUN_141d19d20 buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void FUN_141d19d20(Shader_FUN_141d19d20* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* buffers[3];
	buffers[0] = 0;
	buffers[1] = 0;
	buffers[2] = 0;
	for (uint32_t i = 0; i < desc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC bufferDesc;
		buffer->GetDesc(&bufferDesc);
		if (!strncmp("PerTechnique", bufferDesc.Name, 10))
			buffers[0] = buffer;
		if (!strncmp("PerMaterial", bufferDesc.Name, 10))
			buffers[1] = buffer;
		if (!strncmp("PerGeometry", bufferDesc.Name, 10))
			buffers[2] = buffer;
	}

	memset(shader->constantOffsets, 0xFF, sizeof(shader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = buffers[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC bufferDesc;
			buffer->GetDesc(&bufferDesc);
			for (uint32_t v = 0; v < bufferDesc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC variableDesc;
				variable->GetDesc(&variableDesc);
				uint32_t k;
				for (k = 0; k < constantCount; ++k)
				{
					const char* variableName = variableDesc.Name;
					const char* constantName = GetConstantName(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < constantCount && (variableDesc.uFlags & 2))
					shader->constantOffsets[k] = (uint8_t)(variableDesc.StartOffset >> 2);
			}
			shader->buffers[b].registerCount = (bufferDesc.Size + 15) >> 4;
		}
		else
			shader->buffers[b].registerCount = 0;
	}
}
}   // namespace f4m_141d19d20

// @f4 0x141d19f60
namespace f4m_141d19f60 {
typedef void* HANDLE;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(const char* fileName, unsigned long access,
    unsigned long shareMode, void* security, unsigned long creation, unsigned long flags, HANDLE templateFile);
extern "C" __declspec(dllimport) int __stdcall WriteFile(HANDLE file, const void* buffer, unsigned long bytesToWrite,
    unsigned long* bytesWritten, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE object);

int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

extern bool DAT_14384f890;

struct ShaderCacheBlob
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t dataSize;
};

void FUN_141d19f60(const char* prefix, uint32_t id, ShaderCacheBlob* blob)
{
    if (!DAT_14384f890)
        return;

    char path[0x104];
    FormatTextBuffer(path, 0x104, "Data/ShaderCache/%s%X.hsc", prefix, id);
    HANDLE file = CreateFileA(path, 0x40000000, 0, 0, 2, 0x80, 0);
    if (file == (HANDLE)-1)
        return;

    unsigned long written;
    unsigned long size = blob->dataSize + 0x88;
    WriteFile(file, &size, 4, &written, 0);
    WriteFile(file, blob, size, &written, 0);
    CloseHandle(file);
}
}   // namespace f4m_141d19f60
