// src/f4staging/f4blk_141c80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <utility>

// @f4 0x141c83410
namespace f4m_141c83410 {
// Copies a shape's vertex and index data into a scratch buffer (from the GPU buffers' CPU copies when they match,
// otherwise through the renderer) and adds the packed data to the database.

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 aSize, unsigned __int64 aAlignment);
        ~AutoScrapBuffer();

        void* pData;
    };
};

namespace BSGraphics
{
    struct VertexBuffer
    {
        void* pUnk00;
        void* pData;            // 0x08
        char pad10[0x24];
        unsigned int uiSize;    // 0x34
    };

    struct IndexBuffer
    {
        void* pUnk00;
        void* pData;            // 0x08
        char pad10[0x24];
        unsigned int uiSize;    // 0x34
    };

    struct VertexDesc
    {
        static unsigned int GetSize(unsigned __int64 auiDesc) { return static_cast<unsigned int>((auiDesc << 2) & 0x3c); }
    };

    struct TriShape
    {
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class TriShapeDataAccess
    {
    public:
        const void* GetIndexData() const
        {
            if (pCombined)
                return pVertexData + uiIndexOffset;
            return pIndexData;
        }

        void* pCombined;        // 0x00
        char pad08[0x18];
        unsigned int uiIndexOffset;   // 0x20
        char* pVertexData;      // 0x28
        const void* pIndexData; // 0x30
    };

    class Renderer
    {
    public:

        TriShapeDataAccess* FUN_141d0dd30(TriShape* apShape, bool abRead);   // GetDynamicTriShapeStaticDataAccess
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;   // the renderer

namespace BSStaticTriShapeDB
{
    struct ShapeID
    {
        unsigned int FileID;
        unsigned int Offset;
    };

    class Builder
    {
    public:
        bool AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes,
                      ShapeID& aOutID);

    private:
        bool AddShape(unsigned __int64 aVertexDesc, void* apData, unsigned int aSize, unsigned int aTotalVertexes,
                      unsigned int aTotalIndexes, ShapeID& aOutID);
    };
}

// src: PC_PDB_2019 0x141c83410
bool BSStaticTriShapeDB::Builder::AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes,
                                           unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID& aOutID)
{
    unsigned int uiVertexBytes = BSGraphics::VertexDesc::GetSize(apShape->uiVertexDesc) * aTotalVertexes;
    unsigned int uiIndexBytes = aTotalIndexes * 2;
    unsigned int uiTotalBytes = uiVertexBytes + uiIndexBytes;
    MemoryManager::AutoScrapBuffer buff(uiTotalBytes, 8);
    char* pData = static_cast<char*>(buff.pData);

    if (apShape->pVB && apShape->pVB->pData && apShape->pVB->uiSize == uiVertexBytes
        && apShape->pIB && apShape->pIB->pData && apShape->pIB->uiSize == uiIndexBytes)
    {
        memcpy_s(pData, uiVertexBytes, apShape->pVB->pData, uiVertexBytes);
        memcpy_s(pData + uiVertexBytes, uiIndexBytes, apShape->pIB->pData, uiIndexBytes);
    }
    else
    {
        BSGraphics::TriShapeDataAccess* pAccess = DAT_1461e0900.FUN_141d0dd30(apShape, true);
        memcpy_s(pData, uiVertexBytes, pAccess->pVertexData, uiVertexBytes);
        memcpy_s(pData + uiVertexBytes, uiIndexBytes, pAccess->GetIndexData(), uiIndexBytes);
        DAT_1461e0900.ReleaseTriShapeDataAccess(pAccess);
    }

    return AddShape(apShape->uiVertexDesc, pData, uiTotalBytes, aTotalVertexes, aTotalIndexes, aOutID);
}
}   // namespace f4m_141c83410

// @f4 0x141c83970
namespace f4m_141c83970 {
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};
namespace BSResource {
    struct FileID { unsigned uiFile, uiExt; };
    struct ID : FileID { unsigned uiDir; };
    struct Info;
    enum ErrorCode { kNone, kUnsupported = 8 };
    class StreamBase {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen();
        virtual void DoClose();
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);
        unsigned uiTotalSize;
        long uiFlags;
        ErrorCode Open() {
            long expected;
            do {
                expected = uiFlags;
            } while (_InterlockedCompareExchange(&uiFlags, expected | 8, expected) != expected);
            return DoOpen();
        }
        void IncRef() {
            long current = uiFlags, expected;
            do {
                expected = current;
                current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
            } while (current != expected);
        }
        __forceinline void DecRef() {
            long current = uiFlags, expected, next;
            do {
                expected = current;
                next = expected - 0x1000;
                current = _InterlockedCompareExchange(&uiFlags, next, expected);
            } while (current != expected);
            if (!(next & 0xfffff000)) delete this;
        }
    };
    typedef unsigned __int64 FilePosition;
    class Stream : public StreamBase {
    public:
        virtual void DoClone(BSTSmartPointer<Stream>&) const;
        virtual ErrorCode DoRead(void*, FilePosition, FilePosition&) const;
        virtual ErrorCode DoReadAt(void*, FilePosition, FilePosition, FilePosition&) const;
        ErrorCode ReadAt(void* buffer, FilePosition size, FilePosition pos, FilePosition& read) const {
            return (uiFlags & 1) ? kUnsupported : DoReadAt(buffer, size, pos, read);
        }
    };
}
extern void* ourMalloc(size_t);
extern void ourFree(void*);
extern unsigned DAT_145c0c3fc, DAT_145c0c40c;
namespace BSStaticTriShapeDB {
    using BSResource::Stream;
    typedef BSTSmartPointer<Stream> StreamPtr;
    typedef BSResource::FilePosition FilePosition;
    struct CsgPageEntry { unsigned offset, size; };
    class CsgStream : public Stream {
    public:
        char CacheProt[40];
        unsigned EntryCount, TableSize;
        char* pMemoryRoot;
        char PageCache[64];
        StreamPtr Source;
        CsgPageEntry* pEntries;
        FilePosition CurrentOffset;
        CsgStream(const StreamPtr&, CsgPageEntry*&&, unsigned);
    };
    struct PsgHeader { unsigned signature, count; };
    struct CsgHeader { unsigned signature, count, pageCount; };
    struct PsgRegistrationCaptures {
        FilePosition& pos;
        FilePosition& read;
        const StreamPtr& stream;
        const BSResource::ID& id;
    };
    // Both calls pass the captured state as the first argument of the registration operator.
    extern void FUN_141c83d00(const PsgRegistrationCaptures*, unsigned, unsigned, const StreamPtr&);

// src: PC_PDB_2019 0x141c83970
void RegisterID(const BSResource::ID& aID, const StreamPtr& aStream) {
    if (aStream->Open() != BSResource::kNone) return;
    FilePosition pos = 0, read = 0;
    PsgRegistrationCaptures registerPsgEntries = {pos, read, aStream, aID};
    if (aID.uiExt == DAT_145c0c3fc) {
        PsgHeader hdr;
        if (aStream->ReadAt(&hdr, sizeof(hdr), pos, read) == BSResource::kNone && hdr.signature == 'gspb') {
            pos += read;
            FUN_141c83d00(&registerPsgEntries, hdr.count, sizeof(hdr) + 20 * hdr.count, aStream);
        }
    } else if (aID.uiExt == DAT_145c0c40c) {
        CsgHeader hdr;
        if (aStream->ReadAt(&hdr, sizeof(hdr), pos, read) != BSResource::kNone || hdr.signature != 'gscb') return;
        pos += read;
        CsgPageEntry* pentries;
        CsgPageEntry* pageData = static_cast<CsgPageEntry*>(ourMalloc(sizeof(CsgPageEntry) * hdr.pageCount));
        Stream* stream = aStream.pPtr;
        FilePosition tableSize = sizeof(CsgPageEntry) * hdr.pageCount;
        BSResource::ErrorCode status;
        CsgPageEntry* cleanup;
        // Q14: Bind the page table and its cleanup pointer in each arm of the access check.
        if (!(stream->uiFlags & 1)) {
            cleanup = pentries = pageData;
            status = stream->DoReadAt(pentries, tableSize, pos, read);
        } else {
            cleanup = pentries = pageData;
            status = BSResource::kUnsupported;
        }
        if (status != BSResource::kNone) {
            ourFree(cleanup);
            return;
        }
        pos += read;
        Stream* source = new CsgStream(aStream, std::move(pentries), hdr.pageCount);
        StreamPtr csgSource = {source};
        if (source) source->IncRef();
        FUN_141c83d00(&registerPsgEntries, hdr.count, 0, csgSource);
        if (source) source->DecRef();
    }
}
}
}   // namespace f4m_141c83970
