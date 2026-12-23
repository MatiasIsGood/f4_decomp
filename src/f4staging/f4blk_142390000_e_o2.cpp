// src/f4staging/f4blk_142390000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14239e030
namespace f4m_14239e030 {
namespace Scaleform
{

class File
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int Seek(int offset, int origin);
};

class DelegatedFile
{
public:
    virtual ~DelegatedFile();
    uint32_t refCount;
    File* pFile;
};

class BufferedFile : public DelegatedFile
{
public:
    enum BufferModeType
    {
        NoBuffer = 0,
        ReadBuffer = 1,
        WriteBuffer = 2
    };

    unsigned char* pBuffer;
    BufferModeType BufferMode;
    unsigned int Pos;
    unsigned int DataSize;
    uint64_t FilePos;

protected:
    void FlushBuffer();
public:
    virtual int Seek(int offset, int origin);
};

// src: PC_PDB_2019 0x14239e030
int BufferedFile::Seek(int offset, int origin)
{
    if (BufferMode == ReadBuffer)
    {
        if (origin == 1)
        {
            if (Pos + offset <= DataSize)
            {
                Pos += offset;
                return static_cast<int>(FilePos - DataSize + Pos);
            }
            origin = 0;
            offset += static_cast<int>(FilePos - DataSize + Pos);
            Pos = 0;
            DataSize = 0;
        }
        else if (origin == 0)
        {
            if (static_cast<uint64_t>(static_cast<uint32_t>(offset)) - FilePos + DataSize <= DataSize)
            {
                Pos = static_cast<unsigned int>(offset - (FilePos - DataSize));
                return offset;
            }
            Pos = 0;
            DataSize = 0;
        }
        else
        {
            FlushBuffer();
        }
    }
    else
    {
        FlushBuffer();
    }

    FilePos = pFile->Seek(offset, origin);
    return static_cast<int>(FilePos);
}

} // namespace Scaleform
}   // namespace f4m_14239e030

// @f4 0x14239e100
namespace f4m_14239e100 {
// Switches the controller to a new state: fails without a target (+0x18); same state is a no-op success; otherwise
// leaves the current state (FUN_14239dc30), and entering state 2 also needs the handler (+0x10) to agree (virtual
// slot 3). On success the state is stored and its two counters reset. Real names unknown.

class Handler14239e100
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool CanEnter();   // slot 3
};

struct Controller14239e100
{
    bool SetState(int32_t newState);
    void FUN_14239dc30();

    char unk00[0x10];
    Handler14239e100* handler;   // 10
    void* target;                // 18
    int32_t state;               // 20
    int32_t counter;             // 24
    int32_t elapsed;             // 28
};

bool Controller14239e100::SetState(int32_t newState)
{
    if (!target)
        return false;
    if (newState == state)
        return true;
    FUN_14239dc30();
    if (newState == 2 && (!handler || !handler->CanEnter()))
        return false;
    state = newState;
    counter = 0;
    elapsed = 0;
    return true;
}
}   // namespace f4m_14239e100

// @f4 0x14239e160
namespace f4m_14239e160 {
namespace Scaleform {

class DelegatedFile {
public:
    virtual ~DelegatedFile();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual uint64_t LTell();
    virtual int GetLength();
    virtual uint64_t LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char* pbuffer, int numBytes);
    virtual int Read(unsigned char* pbuffer, int numBytes);
    virtual int SkipBytes(int numBytes);

    int RefCount;
    int Pad0C;
    DelegatedFile* pFile;
};

class BufferedFile : public DelegatedFile {
public:
    enum BufferModeType {
        NoBuffer = 0,
        ReadBuffer = 1,
        WriteBuffer = 2
    };

    virtual int SkipBytes(int numBytes);

    unsigned char* pBuffer;
    BufferModeType BufferMode;
    unsigned int Pos;
    unsigned int DataSize;
    uint64_t FilePos;
};

// src: PC_PDB_2019 0x14239e160
int BufferedFile::SkipBytes(int numBytes) {
    int skipped = 0;

    if (BufferMode == ReadBuffer) {
        skipped = static_cast<int>(DataSize - Pos);
        if (skipped >= numBytes) {
            skipped = numBytes;
        }
        Pos += skipped;
        numBytes -= skipped;
    }

    if (numBytes) {
        int res = pFile->SkipBytes(numBytes);
        if (res != -1) {
            skipped += res;
            Pos = 0;
            DataSize = 0;
            FilePos += res;
        } else if (skipped <= 0) {
            skipped = -1;
        }
    }

    return skipped;
}

} // namespace Scaleform
}   // namespace f4m_14239e160

// @f4 0x14239e1d0
namespace f4m_14239e1d0 {
class Stream_14239e1d0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int GetSize();
};

struct Reader_14239e1d0
{
    char pad0[0x10];
    Stream_14239e1d0* stream;   // 0x10
    char pad1[8];
    int mode;                   // 0x20
    uint32_t pos;               // 0x24
    uint32_t start;             // 0x28
    char pad2[4];
    uint64_t extra;             // 0x30

    int FUN_14239e1d0();
};

int Reader_14239e1d0::FUN_14239e1d0()
{
    if (mode == 1)
        return (int)(extra + pos - start);
    int size = stream->GetSize();
    if (size != -1 && mode == 2)
        size += pos;
    return size;
}
}   // namespace f4m_14239e1d0

// @f4 0x14239e210
namespace f4m_14239e210 {
// The stream a buffered writer sits on (only the slots used here).
class RawStream
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual bool IsWritable();                                // 0x18
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
	virtual int Write(const void* data, int size);            // 0x48
	virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e();
	virtual int64_t Seek(int64_t offset, int origin);         // 0x78
};

// A stream with an 0x1ff8-byte buffer that is shared between reading and writing.
class BufferedStream
{
public:
	enum Mode
	{
		kModeRead = 1,
		kModeWrite = 2
	};

	char pad00[0x10];
	RawStream* stream;     // 0x10
	char* buffer;          // 0x18
	int mode;              // 0x20
	int bufferUsed;        // 0x24
	int bufferRead;        // 0x28
	int64_t position;      // 0x30

	void FUN_14239dc30();
	int BufferedWrite(const void* data, int size);
};

// Writes size bytes: small writes are gathered in the buffer, large ones go straight to the stream.
// Returns the number of bytes written.
// src: reasoned name (buffered stream write path)
int BufferedStream::BufferedWrite(const void* data, int size)
{
	if (mode != kModeWrite)
	{
		if (!buffer)
			goto direct;
		FUN_14239dc30();
		if (!stream || !stream->IsWritable())
			goto direct;
		mode = kModeWrite;
		bufferUsed = 0;
		bufferRead = 0;
	}
	if (0x1ff8 - bufferUsed < size)
	{
		switch (mode)
		{
		case kModeRead:
			if (bufferRead != bufferUsed)
				position = stream->Seek(bufferUsed - bufferRead, 1);
			bufferUsed = 0;
			bufferRead = 0;
			break;
		case kModeWrite:
			position += stream->Write(buffer, bufferUsed);
			bufferUsed = 0;
			break;
		}
		if (size > 0x1000)
		{
direct:
			int written = stream->Write(data, size);
			if (written > 0)
				position += written;
			return written;
		}
	}
	memcpy(buffer + (unsigned int)bufferUsed, data, size);
	bufferUsed += size;
	return size;
}
}   // namespace f4m_14239e210

// @f4 0x14239e310
namespace f4m_14239e310 {
// An object that counts its references through its second and third virtual functions.
class RefCountedInterface {
public:
    virtual void Unknown0();
    virtual void AddRef();
    virtual void Release();
};

// A counted reference to such an object.
struct InterfacePointer {
    InterfacePointer& FUN_14239e310(const InterfacePointer& source);

    RefCountedInterface* object;
};

// Assignment: takes a reference to the source's object, lets go of the old one, and returns this pointer.
InterfacePointer& InterfacePointer::FUN_14239e310(const InterfacePointer& source)
{
    if (source.object) {
        source.object->AddRef();
    }
    if (object) {
        object->Release();
    }
    object = source.object;
    return *this;
}
}   // namespace f4m_14239e310

// @f4 0x14239e350
namespace f4m_14239e350 {
extern "C" {
    bool FUN_14239ff00(void* param_rcx, void* param_rdx);
}

bool FUN_14239e350(void* param_rcx, void** param_rdx)
{
    void* ptr_rcx = *(void**)param_rcx;
    void* ptr_rdx = *param_rdx;

    if (ptr_rcx == ptr_rdx)
    {
        void* arg_rcx = *(void**)((uint8_t*)param_rcx + 8);
        void* arg_rdx = *(void**)((uint8_t*)param_rdx + 8);

        if (FUN_14239ff00(arg_rcx, arg_rdx))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14239e350

// @f4 0x14239e470
namespace f4m_14239e470 {
// src: reasoned (a key: a pointer and a 32-bit id)
struct Key_14239e470
{
    uint64_t pointer; // 0x00
    uint64_t unk08;
    uint32_t id;      // 0x10
};

// src: reasoned (the table block: mask at 0x08, 0x30-byte entries from 0x20)
struct Table_14239e470
{
    uint64_t unk00;
    uint64_t mask;    // 0x08
    uint8_t  unk10[0x10];
    uint8_t  entries[1]; // 0x20
};

// src: reasoned
struct Map_14239e470
{
    void*   FUN_14239e470(const Key_14239e470* key);
    int64_t FUN_14239e880(const Key_14239e470* key, uint64_t hash);

    Table_14239e470* table; // 0x00
};

// The entry for the key, or NULL.
void* Map_14239e470::FUN_14239e470(const Key_14239e470* key)
{
    if (table)
    {
        int64_t index = FUN_14239e880(key, (key->id ^ (key->pointer >> 6) ^ key->pointer) & table->mask);
        if (index >= 0)
            return table->entries + index * 0x30;
    }
    return NULL;
}
}   // namespace f4m_14239e470

// @f4 0x14239e4d0
namespace f4m_14239e4d0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx {
class FontGlyphPacker {
public:
    struct GlyphGeometryKey {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };
};
}

typedef GFx::FontGlyphPacker::GlyphGeometryKey KeyT;
typedef HashNode<KeyT, uint32_t, KeyT> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14239e4d0
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace f4m_14239e4d0

// @f4 0x14239e670
namespace f4m_14239e670 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx {
class FontGlyphPacker {
public:
    struct GlyphGeometryKey {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };
};
}

typedef GFx::FontGlyphPacker::GlyphGeometryKey KeyT;
typedef HashNode<KeyT, uint32_t, KeyT> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14239e670
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace f4m_14239e670

// @f4 0x14239e880
namespace f4m_14239e880 {
namespace Scaleform
{
namespace Render
{
class ShapeDataInterface;
}

namespace GFx
{
class FontResource;

bool IsEqualGeometry(const Render::ShapeDataInterface& shape1,
                     const Render::ShapeDataInterface& shape2);

namespace FontGlyphPacker
{
class GlyphGeometryKey
{
public:
    bool operator==(const GlyphGeometryKey& other) const
    {
        return pFont == other.pFont && IsEqualGeometry(*pShape, *other.pShape);
    }

private:
    const FontResource* pFont;
    const Render::ShapeDataInterface* pShape;
    unsigned long Hash;
};
}
}

template <class Key, int SID>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::FontGlyphPacker::GlyphGeometryKey GeometryKey;
typedef HashNode<GeometryKey, unsigned int, GeometryKey> GeometryNode;
typedef HashsetCachedNodeEntry<GeometryNode, GeometryNode::NodeHashF> GeometryEntry;
typedef HashSetBase<GeometryNode, GeometryNode::NodeHashF, GeometryNode::NodeAltHashF,
                    AllocatorLH<GeometryKey, 2>, GeometryEntry> GeometryHashSet;

// src: PC_PDB_2019 0x14239e880
template <>
template <>
intptr_t GeometryHashSet::findIndexCore<GeometryKey>(const GeometryKey& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const GeometryEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != GeometryEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == GeometryEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return GeometryEntry::EndOfChain;
}
}
}   // namespace f4m_14239e880

// @f4 0x14239eb20
namespace f4m_14239eb20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object2* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    uint8_t pad50[0xd8];
    unsigned char m128; // +0x128
    uint8_t pad129[0x2cf];
    void* m3f8; // +0x3f8
    unsigned char m400; // +0x400
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

extern unsigned char DAT_142f00cf0[];
extern void* DAT_146577eb0;
void* FUN_14210ebf0(void*);
void* FUN_142451280(void*);
void* FUN_142451fd0(void*, void*);

Object* FUN_14239eb20(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, unsigned char apArg7)
{
    apArg1->m8 = 1;
    apArg1->m10 = (Object2*)apArg2;
    apArg1->m0 = DAT_142f00cf0;
    (&apArg1->m18)[0] = 0x30;
    (&apArg1->m1c)[0] = 3;
    apArg1->m20 = 0x400;
    apArg1->m24 = 0x400;
    (&apArg1->m28)[0] = apArg5;
    if (apArg3 != 0)
    {
        FUN_14210ebf0(apArg3);
    }
    apArg1->m30 = apArg3;
    if (apArg4 != 0)
    {
        FUN_14210ebf0(apArg4);
    }
    (&apArg1->m38)[0] = apArg4;
    apArg1->m40 = apArg6;
    FUN_142451280(&apArg1->m48);
    FUN_142451fd0(&apArg1->m128, DAT_146577eb0);
    apArg1->m3f8 = 0;
    Object2* value5 = (&apArg1->m10)[0];
    apArg1->m400 = apArg7;
    if (0 != value5)
    {
        apArg1->m18 = value5->m18;
        apArg1->m1c = value5->m1c;
        apArg1->m20 = value5->m20;
        apArg1->m24 = value5->m24;
    }
    apArg1->m48 = apArg1->m20;
    apArg1->m4c = apArg1->m24;
    return apArg1;
}
}   // namespace f4m_14239eb20

// @f4 0x14239eda0
namespace f4m_14239eda0 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14239eda0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14239eda0

// @f4 0x14239ee00
namespace f4m_14239ee00 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14239ee00(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14239ee00

// @f4 0x14239ee60
namespace f4m_14239ee60 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14239ee60(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14239ee60

// @f4 0x14239eec0
namespace f4m_14239eec0 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14239eec0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14239eec0

// @f4 0x14239ef40
namespace f4m_14239ef40 {
class HandleManager_14239ef40;

class Manager_14239ef40
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern HandleManager_14239ef40* DAT_146577eb0;

struct TableEntry_14239ef40
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Table_14239ef40
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry_14239ef40 entries[1];
};

struct TableRef_14239ef40
{
    Table_14239ef40* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }
            ((Manager_14239ef40*)DAT_146577eb0)->unk60(table);
            table = 0;
        }
    }
};

struct Object_14239ef40
{
    const void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40[0x20];
    uint64_t unk60;
    uint8_t unk68[0x20];
    uint8_t unk88[0x28];
    uint64_t unkB0;
    uint8_t unkB8[0x20];
    uint64_t unkD8;
    uint8_t unkE0[0x20];
    void* unk100;
    void* unk108;
    void* unk110;
    uint8_t unk118[0x10];
    const void* vtable128;
    uint8_t unk130[0x2c8];
    TableRef_14239ef40 tableRef;
    uint8_t unk400[0x38];
};

extern const char DAT_142f00cf0;
extern void* DAT_142eeade0;

void FUN_14213f3f0(void* member);
void FUN_14239f4b0(void* member);
void FUN_14239f540(void* member);
void FUN_14239f5d0(void* member);
void FUN_14239f660(void* member);
void FUN_14210ec90(void* object);
void FUN_14210eae0(void* object);

void FUN_14239ef40(Object_14239ef40* object)
{
    object->vtable = &DAT_142f00cf0;
    object->tableRef.Clear();

    FUN_14213f3f0(&object->unk130);

    object->vtable128 = &DAT_142eeade0;
    FUN_14239f4b0(&object->unk100);
    FUN_14239f540(&object->unkD8);
    FUN_14239f5d0(&object->unkB0);
    FUN_14239f660(&object->unk88);
    FUN_14239f660(&object->unk60);

    if (object->unk38)
        FUN_14210ec90(object->unk38);
    if (object->unk30)
        FUN_14210ec90(object->unk30);

    FUN_14210eae0(object);
}
}   // namespace f4m_14239ef40
