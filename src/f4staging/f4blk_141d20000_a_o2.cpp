// src/f4staging/f4blk_141d20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141d2a020
namespace f4m_141d2a020 {
// src: PC_PDB_2019 0x141d2a020
extern const char* DAT_14384fd00; // pstartPrefix ("meshes\\")

template <unsigned int N> class BSStaticStringT
{
public:
    BSStaticStringT() : pString(0), uiLength(0) {}
    ~BSStaticStringT() { uiLength = 0; }
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[N];
    const char* pString;     // +0x108
    unsigned int uiLength;   // +0x110
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

const char* BSstristr(const char* apString, const char* apSubString);
int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...); // BSsprintf

namespace BSGraphics { namespace Utility {

void GetSSFMetadataFilename(const char* apNIFName, char* apSSFBuffer, unsigned __int64 auiBufferSize)
{
    BSStaticStringT<260> kBase;
    BSStaticStringT<260> kExt;
    FilePathUtilities::SplitExt(apNIFName, kBase, kExt);
    const char* pName = kBase.c_str();
    const char* pPrefix = "";
    const char* pFound = BSstristr(pName, DAT_14384fd00);
    pName = pFound ? pFound : pName;
    pPrefix = !pFound ? "meshes\\" : pPrefix;
    FormatTextBuffer(apSSFBuffer, auiBufferSize, "%s%s.ssf", pPrefix, pName);
}

} }
}   // namespace f4m_141d2a020

// @f4 0x141d2a2f0
namespace f4m_141d2a2f0 {
namespace BSResource {
class Location;
}

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* apBuffer, size_t auiBytes);   // slot 0x28/8

    size_t Read(void* apBuffer, size_t auiBytes)
    {
        size_t uiBytesRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    size_t m_uiAbsoluteCurrentPos;   // 0x08
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    BSResourceNiBinaryStream(const char* apName, bool abWrite, BSResource::Location* apLocation, bool abUnk);
    virtual ~BSResourceNiBinaryStream();
    unsigned int GetSize() const;

    char pad10[0x30 - 0x10];
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();
        void* GetPtr() const { return pData; }

    private:
        void* pData;
    };
};

namespace Json {
class Value;

class Reader {
public:
    Reader();
    ~Reader();
    bool parse(const char* beginDoc, const char* endDoc, Value& root, bool collectComments);

    char data[0xc0];
};
}

namespace BSGraphics {
namespace Utility {

bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot);

// src: PC_PDB_2019 0x141d2a2f0
bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot)
{
    bool bresult = false;
    if (apSSFName && *apSSFName) {
        BSResourceNiBinaryStream stream(apSSFName, false, 0, false);
        unsigned int uiSize = stream.GetSize();
        if (uiSize) {
            MemoryManager::AutoScrapBuffer buffer(uiSize + 1, 8);
            char* pbuffer = static_cast<char*>(buffer.GetPtr());
            stream.Read(pbuffer, stream.GetSize());
            pbuffer[uiSize] = 0;
            for (unsigned int i = 0; i < uiSize; ++i) {
                if (pbuffer[i] == '\\' && pbuffer[i + 1] != '\\')
                    pbuffer[i] = '/';
            }
            Json::Reader reader;
            const char* pend = strrchr(pbuffer, '}');
            if (pend && reader.parse(pbuffer, pend + 1, arOutJSONRoot, false))
                bresult = true;
        }
    }
    return bresult;
}

}
}
}   // namespace f4m_141d2a2f0

// @f4 0x141d2a7f0
namespace f4m_141d2a7f0 {
class ScrapHeap {
public:
  void *FUN_141b13f70(uint64_t aSize, uint64_t aAlignment);
  void FUN_141b14580(void *apMem);
};
class MemoryManager {
public:
  static void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

inline void XMStoreFloat3(NiPoint3 *pDestination, const __m128 &V) {
  __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&pDestination->x, V);
  _mm_store_ss(&pDestination->y, T1);
  _mm_store_ss(&pDestination->z, T2);
}

class BSTriShape {
public:
  char pad000[0x164];
  unsigned short usVertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess;
namespace Utility {
void ApplySkinningToGeometry(BSTriShape *apTriShape, __m128 *apVerticesOut, __m128 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
void ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut, NiPoint3 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
}
}
// src: PC_PDB_2019 0x141d2a7f0
void BSGraphics::Utility::ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut,
                                                  NiPoint3 *apNormalsOut,
                                                  TriShapeDataAccess *apTriShapeDataAccess) {
  unsigned int uiVertexCount = apTriShape->usVertexCount;
  __m128 *pVertices = static_cast<__m128 *>(
      GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(uiVertexCount * sizeof(__m128), 16));
  __m128 *pNormals = 0;
  if (apNormalsOut)
    pNormals = static_cast<__m128 *>(
        GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(uiVertexCount * sizeof(__m128), 16));
  ApplySkinningToGeometry(apTriShape, pVertices, pNormals, apTriShapeDataAccess);
  for (unsigned int i = 0; i < uiVertexCount; ++i) {
    XMStoreFloat3(&apVerticesOut[i], pVertices[i]);
    if (apNormalsOut)
      XMStoreFloat3(&apNormalsOut[i], pNormals[i]);
  }
  GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(pVertices);
  GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(pNormals);
}
}   // namespace f4m_141d2a7f0
