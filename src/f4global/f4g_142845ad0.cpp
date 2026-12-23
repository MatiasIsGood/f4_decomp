#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>

struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual bool good() const;
    virtual void seek(int);
    virtual size_t tell() const;
    virtual void info(void*);
    virtual size_t readBytes(void*, size_t);
    virtual size_t writeBytes(const void*, size_t);
    size_t m_uiAbsoluteCurrentPos;
    void read(void* data, unsigned bytes) { m_uiAbsoluteCurrentPos += readBytes(data, bytes); }
    template <class T> void readArray(T* data, unsigned count) { read(data, static_cast<unsigned>(count * sizeof(T))); }
};

struct BSStreamHeader {
    unsigned uiVersion;
    char pAuthor[64], pProcessScript[64], pExportScript[64], pMaxFilePath[260];
};

class NiStream {
public:
    char pad00[8];
    BSStreamHeader m_BSStreamHeader;
    char pad1d0[0x398 - 0x1d0];
    NiBinaryStream* m_pkIstr;
    template <class T> void read(T& v) { m_pkIstr->read(&v, sizeof(T)); }
};

extern const void* DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void* DAT_142c6b140[];  // BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor vtable
extern const void* DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vtable
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    __forceinline ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct ArrayFunctor {
    const void* const* vtable;
    void* allocator;
};

extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b114f0(void* self);
namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}
extern void FUN_142849c40(void* self, unsigned int auiSize);
extern void FUN_142849a10(void* self);

struct ElementTransform : NiTransform {
    ElementTransform() { m_fScale = 1.0f; }
    ElementTransform(const ElementTransform& src) {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
        m_fScale = 1.0f;
        // Translation and scale share one aligned row.
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
    NiBound(const NiBound& b) : m_kCenter(b.m_kCenter), m_fRadius(b.m_fRadius) {
        m_iRadiusAsInt = b.m_iRadiusAsInt;
    }
    void LoadBinary(NiStream& kStream);
};

struct GeomData {
    ElementTransform Transform;
    NiBound BoundingObject;
    float LookupScale;
};

struct ElementArray {
    void* data;
    unsigned capacity;
    unsigned pad0c;
    BSTArrayBase base;
    unsigned pad14;

    __forceinline ElementArray(unsigned reserve) {
        FUN_141b114f0(this);
        FUN_141b10d00(&base);
        ArrayFunctor functor;
        functor.vtable = DAT_142c6b140;
        functor.allocator = this;
        base.InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), reserve, sizeof(GeomData));
        functor.vtable = DAT_142c496c8;
    }
    __forceinline void Add(const GeomData& value) {
        ArrayFunctor functor;
        functor.vtable = DAT_142c6b140;
        functor.allocator = this;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(GeomData));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (&static_cast<GeomData*>(data)[index]) GeomData(value);
    }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};

struct ShapeData {
    ElementArray* pGeomDataA;
    unsigned uiPrims[3];
    unsigned uiOffsets[3];
    unsigned uiVerts;
};

struct ShapeDataArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline void Reserve(unsigned count) {
        ArrayFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        base.SetAllocSize(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, count, sizeof(ShapeData));
    }
    __forceinline unsigned AddUninit() {
        ArrayFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        unsigned capacity = allocator.capacity;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(ShapeData));
        functor.vtable = DAT_142c496c8;
        return index;
    }
    ShapeData& operator[](unsigned i) { return static_cast<ShapeData*>(allocator.data)[i]; }
};

namespace BSStaticTriShapeDB {
struct CpuBuffer;
struct ShapeID {
    unsigned FileID;
    unsigned Offset;
    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
}
// The resource error code is tested as a 32-bit integer against zero.
extern int FUN_141c81d10(const BSStaticTriShapeDB::ShapeID& aID, BSStaticTriShapeDB::CpuBuffer*& aOutTriShape, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV);

struct BufferTable {
    struct Entry {
        BSStaticTriShapeDB::CpuBuffer* key;
        unsigned value;
        Entry* next;
        Entry(BSStaticTriShapeDB::CpuBuffer* k, unsigned v, Entry* n) : key(k), value(v), next(n) {}
    };
    unsigned storagePolicy, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    Entry* bucket(unsigned value) const { return entries + (static_cast<size_t>(value) & (capacity - 1)); }
    __forceinline bool Insert(Entry* cells, unsigned h, BSStaticTriShapeDB::CpuBuffer* const& key, const unsigned& value) {
        if (!cells)
            return false;
        unsigned mask = capacity - 1;
        Entry* home = bucket(h);
        if (!home->next) {
            new (home) Entry(key, value, sentinel);
            --freeCount;
            return true;
        }
        Entry* p = home;
        do {
            if (p->key == key) {
                p->value = value;
                return true;
            }
            p = p->next;
        } while (p != sentinel);
        Entry* slot = 0;
        unsigned freeEntries = freeCount;
        if (!freeEntries)
            return false;
        do {
            freeIndex = (freeIndex - 1) & mask;
            Entry* entry = cells + freeIndex;
            if (!entry->next)
                slot = entry;
        } while (!slot);
        freeCount = freeEntries - 1;
        unsigned crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(home->key), 0);
        Entry* prev = cells + (size_t(crc) & (capacity - 1));
        if (home == prev) {
            new (slot) Entry(key, value, home->next);
            home->next = slot;
        } else {
            while (prev->next != home)
                prev = prev->next;
            memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
            prev->next = slot;
            new (home) Entry(key, value, sentinel);
        }
        return true;
    }
    __forceinline void SetAt(BSStaticTriShapeDB::CpuBuffer* const& key, const unsigned& value) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
        unsigned h = crc;
        while (!Insert(entries, h, key, value))
            FUN_142849a10(this);
    }
};

struct ShapeMap {
    void *storage;
    BufferTable table;
};

class NiExtraData : public NiRefObject {
public:
    BSFixedString m_kName;
    virtual void LoadBinary(NiStream& kStream);
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    ShapeMap DataMap;
    ShapeMap SrcDataMap;
    ShapeDataArray ShapeDataA;
    unsigned __int64 uiVertexDesc;
    unsigned uiTotalVerts;
    unsigned uiTotalPrims;
    union {
        unsigned __int64 leafAnimBits;
        float fExtraLeafAnimDatas[2];
    };
    bool bOwnShapeData;
};

class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra {
public:
    BSStaticTriShapeDB::ShapeID* pGeomDataIDA;
    virtual void LoadBinary(NiStream& arStream);
};

// src: PC_PDB_2019 0x142845ad0
void BSPackedCombinedSharedGeomDataExtra::LoadBinary(NiStream& arStream) {
    MemoryContext context(43);
    NiExtraData::LoadBinary(arStream);
    arStream.read(uiVertexDesc);
    arStream.read(uiTotalVerts);
    arStream.read(uiTotalPrims);
    if (arStream.m_BSStreamHeader.uiVersion < 0x80) {
        leafAnimBits = 0;
    } else {
        arStream.read(fExtraLeafAnimDatas[0]);
        arStream.read(fExtraLeafAnimDatas[1]);
    }
    unsigned uigeomdatacount = 0;
    arStream.read(uigeomdatacount);
    FUN_142849c40(&DataMap.table, uigeomdatacount);
    ShapeDataA.Reserve(uigeomdatacount);
    pGeomDataIDA = new BSStaticTriShapeDB::ShapeID[uigeomdatacount];
    arStream.m_pkIstr->readArray(pGeomDataIDA, uigeomdatacount);
    for (unsigned shapecount = 0; shapecount < uigeomdatacount; ++shapecount) {
        ShapeData& gd = ShapeDataA[ShapeDataA.AddUninit()];
        arStream.read(gd.uiVerts);
        unsigned uisavedmaxlevels = 0;
        arStream.read(uisavedmaxlevels);
        unsigned total = 0;
        for (unsigned i = 0; i < 3; ++i) {
            arStream.read(gd.uiPrims[i]);
            total += gd.uiPrims[i];
            arStream.read(gd.uiOffsets[i]);
        }
        unsigned count = 0;
        arStream.read(count);
        gd.pGeomDataA = new ElementArray(count);
        for (unsigned j = 0; j < count; ++j) {
            GeomData element;
            if (arStream.m_BSStreamHeader.uiVersion < 0x7b)
                element.LookupScale = 0.0f;
            else
                arStream.read(element.LookupScale);
            element.Transform.LoadBinary(arStream);
            if (arStream.m_BSStreamHeader.uiVersion >= 0x7e)
                element.BoundingObject.LoadBinary(arStream);
            gd.pGeomDataA->Add(element);
        }
        unsigned __int64 uivertexdesc = 0;
        arStream.read(uivertexdesc);
        BSStaticTriShapeDB::CpuBuffer* pdata = 0;
        if (FUN_141c81d10(pGeomDataIDA[shapecount], pdata, uivertexdesc, gd.uiVerts, total, true) == 0)
            DataMap.table.SetAt(pdata, shapecount);
    }
    bOwnShapeData = true;
}
