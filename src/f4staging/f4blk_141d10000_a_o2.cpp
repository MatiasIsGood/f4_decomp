// src/f4staging/f4blk_141d10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>

// @f4 0x141d1a050
namespace f4m_141d1a050 {
// src: strings "Data/ShaderCache/%s%X.hsc" and "Data/Shaders/%s": loads a compiled hull shader from the shader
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
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual long CreateHullShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* DAT_14609bf88;

struct HullShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
HullShader* FUN_141d168a0(uint32_t size);

extern bool DAT_14384f890;
extern "C" const char DAT_142e35ff0[];
extern "C" const char DAT_142e35fe0[];

HullShader* FUN_141d1a050(const char* name, const char* prefix, uint32_t id)
{
    HullShader* result = 0;
    if (DAT_14384f890) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, DAT_142e35ff0, prefix, id);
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
                        DAT_14609bf88->CreateHullShader(result->code, result->length, 0, &result->shader);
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
}   // namespace f4m_141d1a050

// @f4 0x141d1a280
namespace f4m_141d1a280 {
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

struct ConstantBufferInfo_FUN_141d1a280
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_FUN_141d1a280
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_FUN_141d1a280 buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void FUN_141d1a280(Shader_FUN_141d1a280* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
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
}   // namespace f4m_141d1a280

// @f4 0x141d1a4c0
namespace f4m_141d1a4c0 {
// src: PC_PDB_2019 0x141d1a4c0

extern bool DAT_14384f890;

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace BSGraphics
{
    struct ConstantGroup
    {
        char pad[0x48];
    };

    class DomainShader
    {
    public:
        unsigned int uiID;                  // +0x00
        void* pShader;                      // +0x08
        unsigned int uiByteCodeSize;        // +0x10
        ConstantGroup ConstantBuffers;      // +0x18
        unsigned __int64 uiShaderDesc;      // +0x60
        unsigned char ConstantTable[32];    // +0x68
    };

    void CreateShaderCache(const char* apFilename, unsigned int auiID, DomainShader* apShader);
}

void BSGraphics::CreateShaderCache(const char* apFilename, unsigned int auiID, DomainShader* apShader)
{
    if (DAT_14384f890)
    {
        char pcachefilename[MAX_PATH];
        FormatTextBuffer(pcachefilename, MAX_PATH, "Data/ShaderCache/%s%X.dsc", apFilename, auiID);
        HANDLE hFile = CreateFileA(pcachefilename, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            DWORD uibytesWritten;
            unsigned int uisize = apShader->uiByteCodeSize + sizeof(DomainShader);
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, 0);
            WriteFile(hFile, apShader, uisize, &uibytesWritten, 0);
            CloseHandle(hFile);
        }
    }
}
}   // namespace f4m_141d1a4c0

// @f4 0x141d1a5b0
namespace f4m_141d1a5b0 {
// src: strings "Data/ShaderCache/%s%X.dsc" and "Data/Shaders/%s": loads a compiled domain shader from the shader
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
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual long CreateDomainShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* DAT_14609bf88;

struct DomainShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
DomainShader* FUN_141d168a0(uint32_t size);

extern bool DAT_14384f890;
extern "C" const char DAT_142e36010[];
extern "C" const char DAT_142e35fe0[];

DomainShader* FUN_141d1a5b0(const char* name, const char* prefix, uint32_t id)
{
    DomainShader* result = 0;
    if (DAT_14384f890) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, DAT_142e36010, prefix, id);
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
                        DAT_14609bf88->CreateDomainShader(result->code, result->length, 0, &result->shader);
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
}   // namespace f4m_141d1a5b0

// @f4 0x141d1a7d0
namespace f4m_141d1a7d0 {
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

struct ConstantBufferInfo_FUN_141d1a7d0
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_FUN_141d1a7d0
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_FUN_141d1a7d0 buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void FUN_141d1a7d0(Shader_FUN_141d1a7d0* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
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
}   // namespace f4m_141d1a7d0

// @f4 0x141d1aa10
namespace f4m_141d1aa10 {
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share, void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t size, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern char DAT_14384f890;

struct ShaderData_141d1aa10
{
    char pad00[0x10];
    uint32_t size;      // 0x10
};

void FUN_141d1aa10(const char* name, uint32_t id, ShaderData_141d1aa10* data)
{
    if (DAT_14384f890)
    {
        char path[0x104];
        uint32_t written;
        FormatTextBuffer(path, 0x104, "Data/ShaderCache/%s%X.csc", name, id);
        void* file = CreateFileA(path, 0x40000000, 0, 0, 2, 0x80, 0);
        if (file != (void*)-1)
        {
            uint32_t total = data->size + 0x88;
            WriteFile(file, &total, 4, &written, 0);
            WriteFile(file, data, total, &written, 0);
            CloseHandle(file);
        }
    }
}
}   // namespace f4m_141d1aa10

// @f4 0x141d1ab10
namespace f4m_141d1ab10 {
// src: strings "Data/ShaderCache/%s%X.csc" and "Data/Shaders/%s": loads a compiled compute shader from the shader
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
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual long CreateComputeShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* DAT_14609bf88;

struct ComputeShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
ComputeShader* FUN_141d168a0(uint32_t size);

extern bool DAT_14384f890;
extern "C" const char DAT_142e36030[];
extern "C" const char DAT_142e35fe0[];

ComputeShader* FUN_141d1ab10(const char* name, const char* prefix, uint32_t id)
{
    ComputeShader* result = 0;
    if (DAT_14384f890) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, DAT_142e36030, prefix, id);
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
                        DAT_14609bf88->CreateComputeShader(result->code, result->length, 0, &result->shader);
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
}   // namespace f4m_141d1ab10

// @f4 0x141d1ad40
namespace f4m_141d1ad40 {
struct D3D11_SHADER_DESC {
    unsigned Version;
    const char* Creator;
    unsigned Flags, ConstantBuffers;
};
struct D3D11_SHADER_BUFFER_DESC {
    const char* Name;
    unsigned Type, Variables, Size, uFlags;
};
struct D3D11_SHADER_VARIABLE_DESC {
    const char* Name;
    unsigned StartOffset, Size, uFlags;
    void* DefaultValue;
    unsigned StartTexture, TextureSize, StartSampler, SamplerSize;
};
enum { D3D_SVF_USED = 2 };
struct ID3D11ShaderReflectionVariable {
    virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC*) = 0;
};
struct ID3D11ShaderReflectionConstantBuffer {
    virtual long GetDesc(D3D11_SHADER_BUFFER_DESC*) = 0;
    virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(unsigned) = 0;
};
struct ID3D11ShaderReflection {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(D3D11_SHADER_DESC*) = 0;
    virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(unsigned) = 0;
};

struct ShaderConstantGroup {
    size_t registerCount;
    void* buffer;
    void* data;
};

struct ShaderProgram {
    void* shader;
    void* bytecode;
    ShaderConstantGroup groups[3];
    unsigned char offsets[32];
};

typedef const char* (*ConstantName)(unsigned);

void FUN_141d1ad40(ShaderProgram* shader, ID3D11ShaderReflection* reflection,
                   const D3D11_SHADER_DESC& description, unsigned names, ConstantName nameAt)
{
    ID3D11ShaderReflectionConstantBuffer* buffers[3] = {0, 0, 0};
    for (unsigned i = 0; i < description.ConstantBuffers; ++i) {
        ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        buffer->GetDesc(&desc);
        if (strncmp("PerTechnique", desc.Name, 10) == 0) buffers[0] = buffer;
        if (strncmp("PerMaterial", desc.Name, 10) == 0) buffers[1] = buffer;
        if (strncmp("PerGeometry", desc.Name, 10) == 0) buffers[2] = buffer;
    }
    memset(shader->offsets, 0xff, sizeof(shader->offsets));
    for (unsigned group = 0; group < 3; ++group) {
        ID3D11ShaderReflectionConstantBuffer* buffer = buffers[group];
        if (buffer) {
            D3D11_SHADER_BUFFER_DESC desc;
            buffer->GetDesc(&desc);
            for (unsigned j = 0; j < desc.Variables; ++j) {
                D3D11_SHADER_VARIABLE_DESC variable;
                buffer->GetVariableByIndex(j)->GetDesc(&variable);
                unsigned matches = 0;
                for (unsigned k = 0; k < names; ++k) {
                    const char* variableName = variable.Name;
                    const size_t length = strlen(variableName);
                    const char* name = nameAt(k);
                    if (strncmp(name, variableName, length) == 0 &&
                        (variable.uFlags & D3D_SVF_USED)) {
                        shader->offsets[k] = static_cast<unsigned char>((variable.StartOffset / 4) + 4 * matches);
                        ++matches;
                    }
                }
            }
            shader->groups[group].registerCount = (desc.Size + 15) / 16;
        } else {
            shader->groups[group].registerCount = 0;
        }
    }
}
}   // namespace f4m_141d1ad40

// @f4 0x141d1afc0
namespace f4m_141d1afc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3();
    virtual int vf4();
};

extern unsigned char DAT_14384f890;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(void*, int, int, int, int, int, __int64);
void* FUN_1400431d0(void*, int, const char*, void*, int);
extern "C" __declspec(dllimport) void* __stdcall WriteFile(void*, void*, int, void*, __int64);

void FUN_141d1afc0(void* apArg1, int apArg2, void* apArg3, Object* apArg4)
{
    unsigned char tmp[272];
    unsigned char tmp2[6];
    int tmp3;
    if (DAT_14384f890 != 0)
    {
        FUN_1400431d0(tmp, 0x104, "Data/ShaderCache/%s%X.psc", apArg1, apArg2);
        void* result2 = CreateFileA(tmp, 0x40000000, 0, 0, 2, 0x80, 0);
        if ((unsigned __int64)result2 != -1)
        {
            WriteFile(result2, apArg3, 0 + 0x78, tmp2, 0);
            int result4 = apArg4->vf4();
            tmp3 = result4;
            WriteFile(result2, &tmp3, 0 + 4, tmp2, 0);
            void* result6 = apArg4->vf3();
            WriteFile(result2, result6, tmp3, tmp2, 0);
            CloseHandle(result2);
        }
    }
}
}   // namespace f4m_141d1afc0
