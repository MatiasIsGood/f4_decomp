#include <stddef.h>
typedef void *HANDLE;
typedef unsigned long DWORD;
struct FILETIME {
  DWORD dwLowDateTime, dwHighDateTime;
};
struct BY_HANDLE_FILE_INFORMATION {
  DWORD dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  DWORD dwVolumeSerialNumber, nFileSizeHigh, nFileSizeLow, nNumberOfLinks,
      nFileIndexHigh, nFileIndexLow;
};
extern "C" {
__declspec(dllimport) HANDLE CreateFileA(const char *, DWORD, DWORD, void *,
                                         DWORD, DWORD, HANDLE);
__declspec(dllimport) int CloseHandle(HANDLE);
__declspec(dllimport) int
GetFileInformationByHandle(HANDLE, BY_HANDLE_FILE_INFORMATION *);
__declspec(dllimport) long CompareFileTime(const FILETIME *, const FILETIME *);
__declspec(dllimport) int ReadFile(HANDLE, void *, DWORD, DWORD *, void *);
}
#define INVALID_HANDLE_VALUE ((HANDLE) - 1)
enum {
  MAX_PATH = 260,
  GENERIC_READ = 0x80000000,
  OPEN_EXISTING = 3,
  FILE_ATTRIBUTE_NORMAL = 128
};
struct ID3D11PixelShader;
struct ID3D11Device {
  virtual void QueryInterface() = 0;
  virtual void AddRef() = 0;
  virtual void Release() = 0;
  virtual void CreateBuffer() = 0;
  virtual void CreateTexture1D() = 0;
  virtual void CreateTexture2D() = 0;
  virtual void CreateTexture3D() = 0;
  virtual void CreateShaderResourceView() = 0;
  virtual void CreateUnorderedAccessView() = 0;
  virtual void CreateRenderTargetView() = 0;
  virtual void CreateDepthStencilView() = 0;
  virtual void CreateInputLayout() = 0;
  virtual void CreateVertexShader() = 0;
  virtual void CreateGeometryShader() = 0;
  virtual void CreateGeometryShaderWithStreamOutput() = 0;
  virtual long CreatePixelShader(const void *, size_t, void *,
                                 ID3D11PixelShader **) = 0;
};
#include "MemoryManager.h"

extern bool DAT_14384f890;
extern ID3D11Device *DAT_14609bf88;
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern MemoryManager &FUN_1400048a0();
class ScrapHeap {
public:
  void *Allocate(size_t, size_t);
  void Deallocate(void *);
};
namespace BSGraphics {
struct ConstantGroup {
  void *buffer;
  float *data;
  bool dataIsCPUWorkBuffer;
};
class PixelShader {
public:
  unsigned id;
  ID3D11PixelShader *shader;
  ConstantGroup constantBuffers[3];
  signed char constantTable[32];
};
PixelShader *CreatePixelShader();

// src: PC_PDB_2019 0x141d1b160
PixelShader *CreatePixelShaderFromCache(const char *apFilename,
                                        const char *apShadername,
                                        unsigned auiID) {
  PixelShader *result = 0;
  if (DAT_14384f890) {
    char pcachefilename[MAX_PATH], pshaderfilename[MAX_PATH];
    FormatTextBuffer(pcachefilename, sizeof(pcachefilename),
                     "Data/ShaderCache/%s%X.psc", apShadername, auiID);
    FormatTextBuffer(pshaderfilename, sizeof(pshaderfilename),
                     "Data/Shaders/%s", apFilename);
    HANDLE cache = CreateFileA(pcachefilename, GENERIC_READ, 0, 0,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (cache != INVALID_HANDLE_VALUE) {
      HANDLE source = CreateFileA(pshaderfilename, GENERIC_READ, 0, 0,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
      if (source != INVALID_HANDLE_VALUE) {
        BY_HANDLE_FILE_INFORMATION cacheInfo, sourceInfo;
        GetFileInformationByHandle(cache, &cacheInfo);
        GetFileInformationByHandle(source, &sourceInfo);
        if (CompareFileTime(&sourceInfo.ftLastWriteTime,
                            &cacheInfo.ftLastWriteTime) == 1) {
          CloseHandle(cache);
          cache = INVALID_HANDLE_VALUE;
        }
        CloseHandle(source);
      }
      if (cache != INVALID_HANDLE_VALUE) {
        result = CreatePixelShader();
        DWORD uibytesRead, uisize;
        if (ReadFile(cache, result, sizeof(*result), &uibytesRead, 0) &&
            uibytesRead == sizeof(*result) &&
            ReadFile(cache, &uisize, sizeof(uisize), &uibytesRead, 0) &&
            uibytesRead == sizeof(uisize)) {
          void *bytecode =
              FUN_1400048a0().GetThreadScrapHeap()->Allocate(uisize, 8);
          if (ReadFile(cache, bytecode, uisize, &uibytesRead, 0) &&
              uibytesRead == uisize)
            DAT_14609bf88->CreatePixelShader(bytecode, uisize, 0,
                                             &result->shader);
          else
            result = 0;
          FUN_1400048a0().GetThreadScrapHeap()->Deallocate(bytecode);
        } else
          result = 0;
        CloseHandle(cache);
      }
    }
  }
  return result;
}
} // namespace BSGraphics
