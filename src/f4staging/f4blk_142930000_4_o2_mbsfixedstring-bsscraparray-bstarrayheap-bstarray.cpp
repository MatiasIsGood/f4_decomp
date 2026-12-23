// src/f4staging/f4blk_142930000_4_o2_mbsfixedstring-bsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <string>
#include <cstdio>
#include <cstring>

// @f4 0x142934c40
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142934c40 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string&);
    virtual bool openForOverwrite(const std::string&);
    virtual bool openForUpdate(const std::string&);
    virtual bool openForAppend(const std::string&);
    virtual bool writeHeader(const void*, unsigned, unsigned);
    virtual bool readHeader(void*, unsigned, unsigned);
    virtual bool write(const void*, unsigned, unsigned);
    virtual bool read(void*, unsigned, unsigned);
    std::string m_fname, fileId;
    FILE* fptr;
};

enum FutErrorCodeE { FutInvalidData = 1 };
void futSetLastError(FutErrorCodeE err, std::string txt);

struct FffTriHeaderS {
    unsigned numVtx, numTri, numQuad, numVtxLabel, numSurfLabel, numTexPts;
    unsigned extraInfo, numDiffMorphs, numStatMorphs, numStatMorphVtx;
    char reserve[16];
    FffTriHeaderS() { memset(static_cast<void*>(this), 0, sizeof(*this)); }
};

template<class T> class FR2Vect3TC {
public:
    T x1, x2, x3;
};
struct ShortVert {
    short sX, sY, sZ;
};

class CompactingStore {
public:
    struct StoreBlock;
    class Accessor {
        StoreBlock* pStoreBlock;
        void* pAddress;
    public:
        Accessor();
        ~Accessor();
    };
};

template<class T> class CSArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    T* access(CompactingStore::Accessor&) {
        return this->size ? static_cast<T*>(this->data) : 0;
    }
    __forceinline bool SetSize(unsigned count) {
        if (!count) {
            if (this->data)
                this->size = 0;
        } else if (count != this->size && count > this->capacity) {
            if (!(!this->capacity ? this->Allocate(count, sizeof(T))
                                  : this->Reallocate(count, this->size, 0, 0, sizeof(T))))
                return false;
        }
        this->size = count;
        return true;
    }
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    __forceinline BSScrapArray(unsigned count, unsigned reserve) {
        this->size = 0;
        const unsigned initial = count > reserve ? count : reserve;
        if (this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                 initial, sizeof(T))) {
            if (count)
                this->size = count;
        }
    }
    __forceinline ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T* begin() { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return begin()[i]; }
};

struct FffTriMorphS {
    BSFixedString label;
    unsigned char cType;
};
struct FffTriDiffMorphS : FffTriMorphS {
    CSArray<short> vtxDelta;
    float fScale;
    unsigned uiVertCount, uiDestVertCount, uiRunCount;
};
struct FffTriStatMorphS : FffTriMorphS {
    unsigned firstVtxOffset;
    CSArray<unsigned> vtxIdxList;
};
struct FffTriFileDataS {
    CSArray<FffTriDiffMorphS> diffMorphList;
    CSArray<FffTriStatMorphS> statMorphList;
    CSArray<FR2Vect3TC<float> > AdditionalVertA;
};

// Each SetSize call passes the array as its first argument.
extern bool FUN_1429365b0(BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>* self, unsigned aiNewSize);
extern bool FUN_142936350(BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>* self, unsigned aiNewSize);
extern bool FUN_142936480(BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>* self, unsigned aiNewSize);
extern bool FUN_1429366b0(BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>* self, unsigned aiNewSize);
void RunLengthEncode(BSScrapArray<ShortVert>& arDataA, unsigned auiElements,
                     BSScrapArray<char>& arCodeA, unsigned& arVertCount, unsigned& arByteCount, float afMult);

// src: PC_PDB_2019 0x142934c40
bool fffReadTriFile(FutBinaryFileC& file, FffTriFileDataS& triData, unsigned auiBaseVerts)
{
    FffTriHeaderS triHdr;
    if (!file.readHeader(&triHdr, 1, sizeof(triHdr)))
        return false;

    BSScrapArray<FR2Vect3TC<float> > vtxList;
    FUN_1429365b0(&vtxList, triHdr.numVtx + triHdr.numStatMorphVtx);
    FUN_142936350(&triData.diffMorphList, triHdr.numDiffMorphs);
    FUN_142936480(&triData.statMorphList, triHdr.numStatMorphs);
    if (triHdr.numVtx + triHdr.numStatMorphVtx &&
        !file.read(vtxList.begin(), sizeof(FR2Vect3TC<float>), triHdr.numVtx + triHdr.numStatMorphVtx))
        return false;

    if (triHdr.numTri) {
        unsigned tmp3[3] = { 0, 0, 0 };
        for (unsigned nn = 0; nn < triHdr.numTri; ++nn)
            if (!file.read(tmp3, sizeof(tmp3), 1))
                return false;
    }
    if (triHdr.numQuad) {
        unsigned tmp4[4] = { 0, 0, 0, 0 };
        for (unsigned nn = 0; nn < triHdr.numQuad; ++nn)
            if (!file.read(tmp4, sizeof(tmp4), 1))
                return false;
    }
    char tmp[260];
    for (unsigned nn = 0; nn < triHdr.numVtxLabel; ++nn) {
        unsigned index, uitmp;
        if (!file.read(&index, sizeof(index), 1) || !file.read(&uitmp, sizeof(uitmp), 1))
            return false;
        if (uitmp && !file.read(tmp, 1, uitmp))
            return false;
    }
    for (unsigned nn = 0; nn < triHdr.numSurfLabel; ++nn) {
        unsigned index, uitmp;
        if (!file.read(&index, sizeof(index), 1))
            return false;
        FR2Vect3TC<float> vec;
        vec.x1 = 0;
        vec.x2 = 0;
        vec.x3 = 0;
        if (!file.read(&vec, sizeof(vec), 1) || !file.read(&uitmp, sizeof(uitmp), 1))
            return false;
        if (uitmp && !file.read(tmp, 1, uitmp))
            return false;
    }
    if (triHdr.extraInfo & 1) {
        if (!triHdr.numTexPts) {
            float tmp2[2] = { 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numVtx; ++nn)
                if (!file.read(tmp2, sizeof(tmp2), 1))
                    return false;
        } else {
            float tmp2[2] = { 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numTexPts; ++nn)
                if (!file.read(tmp2, sizeof(tmp2), 1))
                    return false;
            unsigned tmp3[3] = { 0, 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numTri; ++nn)
                if (!file.read(tmp3, sizeof(tmp3), 1))
                    return false;
            unsigned tmp4[4] = { 0, 0, 0, 0 };
            for (unsigned nn = 0; nn < triHdr.numQuad; ++nn)
                if (!file.read(tmp4, sizeof(tmp4), 1))
                    return false;
        }
    }

    if (triHdr.numDiffMorphs) {
        BSScrapArray<ShortVert> shortVertA(triHdr.numVtx, triHdr.numVtx);
        BSScrapArray<char> runCodeA(triHdr.numVtx, triHdr.numVtx);
        unsigned destCount = triHdr.numVtx;
        if (auiBaseVerts && auiBaseVerts < destCount)
            destCount = auiBaseVerts;
        CompactingStore::Accessor dmAccessor;
        FffTriDiffMorphS* morphs = triData.diffMorphList.access(dmAccessor);
        unsigned length;
        for (unsigned nn = 0; nn < triHdr.numDiffMorphs; ++nn) {
            FffTriDiffMorphS& morph = morphs[nn];
            morph.uiDestVertCount = destCount;

            if (!file.read(&length, sizeof(length), 1))
                return false;
            if (length) {
                if (!file.read(tmp, 1, length))
                    return false;
                if (length > 1)
                    morph.label = tmp;
            }
            if (!file.read(&morph.fScale, sizeof(float), 1) ||
                !file.read(shortVertA.begin(), sizeof(short), 3 * shortVertA.size))
                return false;
            morph.uiVertCount = 0;
            morph.uiRunCount = 0;
            if (destCount) {
                unsigned packedVerts, uirunCount;
                {
                    unsigned uivertCount = 0;
                    uirunCount = 0;
                    RunLengthEncode(shortVertA, destCount, runCodeA, uivertCount,
                                    uirunCount, morph.fScale);
                    packedVerts = uivertCount;
                }
                morph.uiVertCount = packedVerts;
                morph.uiRunCount = uirunCount;
                const size_t runBytes = uirunCount;
                // The run codes follow the packed vertices, rounded up to a whole short.
                morph.vtxDelta.SetSize(unsigned(
                    (size_t(uirunCount) + sizeof(short) - 1) / sizeof(short) +
                    packedVerts * (sizeof(ShortVert) / sizeof(short))));
                const unsigned bytes = packedVerts * sizeof(ShortVert);
                if (bytes) {
                    CompactingStore::Accessor access;
                    memcpy_s(morph.vtxDelta.access(access), bytes, shortVertA.begin(), bytes);
                }
                if (uirunCount) {
                    CompactingStore::Accessor access;
                    short* delta = morph.vtxDelta.access(access);
                    short* runs;
                    if (delta) {
                        const unsigned vert = morph.uiVertCount;
                        runs = delta + 3 * vert;
                    } else {
                        runs = 0;
                    }
                    memcpy_s(runs, runBytes, runCodeA.begin(), runBytes);
                }
            }
        }
    }

    unsigned first = ~0u;
    if (triHdr.numStatMorphs) {
        CompactingStore::Accessor smAccessor;
        FffTriStatMorphS* morphs = triData.statMorphList.access(smAccessor);
        unsigned offset = triHdr.numVtx;
        for (unsigned nn = 0; nn < triHdr.numStatMorphs; ++nn) {
            unsigned uitmp;
            if (!file.read(&uitmp, sizeof(uitmp), 1))
                return false;
            if (uitmp) {
                if (!file.read(tmp, 1, uitmp))
                    return false;
                if (uitmp > 1)
                    morphs[nn].label = tmp;
            }
            morphs[nn].firstVtxOffset = offset;
            FffTriStatMorphS& statMorph = morphs[nn];
            if (offset < first)
                first = offset;
            if (!file.read(&uitmp, sizeof(uitmp), 1))
                return false;
            statMorph.vtxIdxList.SetSize(uitmp);
            if (uitmp) {
                CompactingStore::Accessor access;
                if (!file.read(statMorph.vtxIdxList.access(access), sizeof(unsigned), uitmp))
                    return false;
            }
            offset += uitmp;
        }
        if (offset != triHdr.numVtx + triHdr.numStatMorphVtx) {
            futSetLastError(FutInvalidData, file.m_fname);
            return false;
        }
    }
    if (vtxList.size < first)
        first = vtxList.size;
    const unsigned baseVerts = auiBaseVerts ? auiBaseVerts : first;
    if (baseVerts && vtxList.size > baseVerts && baseVerts == first) {
        const unsigned count = vtxList.size - baseVerts;
        if (count) {
            FUN_1429366b0(&triData.AdditionalVertA, count);
            CompactingStore::Accessor access;
            FR2Vect3TC<float>* output = triData.AdditionalVertA.access(access);
            for (unsigned nn = 0; nn < triData.AdditionalVertA.size; ++nn, ++first)
                output[nn] = vtxList[first];
        }
    }
    return true;
}
}   // namespace f4m_142934c40
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
