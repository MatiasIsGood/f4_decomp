#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

class TESFile {
public:
    char fileState[0x2b8];
    unsigned uiChunkSize;
};

extern unsigned char FUN_1401312a0(TESFile*);
extern int FUN_1401316e0(TESFile*);
extern bool FUN_1401317f0(TESFile*, void*, unsigned);
extern bool FUN_140131730(TESFile*);
extern void FUN_140154520(TESForm*, TESFile*);
extern void FUN_140154230(const TESForm*, TESFile*);
extern void FUN_1401544d0(TESForm*, TESFile*);
extern void* FUN_1400030d0(size_t);
extern void FUN_141b107a0(unsigned&, unsigned, unsigned);

namespace BGSMod {
namespace Template {
class Items {
public:
    void Load(TESFile*);
};
}
}

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead() {}
    virtual bool DoReadNumericID(unsigned&, bool&);
};

class PathingStreamMasterFileRead : public BSPathingStreamRead {
public:
    char* pPointer;
    TESFile* pFile;
    PathingStreamMasterFileRead(char* p, TESFile* file)
        : pPointer(p), pFile(file) {}
    virtual bool DoReadNumericID(unsigned&, bool&);
};

struct MemoryContextScope {
    unsigned uiPrevious;
    MemoryContextScope(unsigned uiContext) : uiPrevious(DAT_146a8c9c0) {
        DAT_146a8c9c0 = uiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    long refCount;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

struct MeshReference {
    NavMesh* ptr;
    MeshReference() : ptr(0) {}
    void Set(NavMesh* mesh) {
        if (ptr != mesh) {
            if (mesh)
                _InterlockedIncrement(&mesh->refCount);
            NavMesh* old = ptr;
            ptr = mesh;
            if (old && !_InterlockedDecrement(&old->refCount))
                delete old;
        }
    }
    ~MeshReference() {
        if (ptr && !_InterlockedDecrement(&ptr->refCount))
            delete ptr;
    }
};

class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    char navmeshInfo[0x40 - 4];
    BSNavmesh* pNavMesh;
    char boundsAndCell[0x18];
    void Read(BSPathingStreamRead&);
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    NavMeshInfo();
    ~NavMeshInfo();
    static void* operator new(size_t n) { return FUN_1400030d0(n); }
    static void operator delete(void* p) {
        MemoryManager::Instance().Deallocate(p, false);
    }
    void CopyTo(NavMeshInfo*) const;
    void SetNavMesh(NavMesh*);
};

class BSNavmeshInfoMap {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual NavMeshInfo* GetNavMeshInfo(unsigned);
};

class BSPrecomputedNavmeshInfoPathMap {
public:
    char paths[0x48];
    void Read(BSPathingStreamRead&);
};

struct InfoTable {
    void* pAllocator;
    struct Kernel {
        unsigned counts[4];
        void* sentinel;
        void* allocator;
        void* entries;
        struct NoOp {};
        __declspec(noalias) bool FUN_140751d50(void*, unsigned, const unsigned&, NavMeshInfo* const&, NoOp&);
        void FUN_1407541e0();
        __forceinline void SetAt(const unsigned& key, NavMeshInfo* const& value) {
            NoOp handler;
            unsigned crc;
            FUN_141b107a0(crc, key, 0);
            unsigned hash = crc;
            while (!FUN_140751d50(entries, hash, key, value, handler))
                FUN_1407541e0();
        }
    } kernel;
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
    void* mapState;
    BSPrecomputedNavmeshInfoPathMap paths;
    bool bUpdateAll;
    char stale[0x98 - 0x79];
    InfoTable InfoMap;
    char secondaryMapAndLock[0x100 - 0xc8];
    bool bInit;

public:
    virtual bool Load(TESFile* apFile);
};

// src: PC_PDB_2019 0x14074db30
bool NavMeshInfoMap::Load(TESFile* apFile) {
    MemoryContextScope context(73);
    if (FUN_1401312a0(apFile) != 62)
        return false;
    FUN_140154520(this, apFile);
    int ifileVersionNumber = 1;
    do {
        switch (FUN_1401316e0(apFile)) {
        case 'IMVN': {
            NavMeshInfo* pnewInfo = new NavMeshInfo;
            unsigned size = apFile->uiChunkSize;
            MemoryManager::AutoScrapBuffer autoBuffer(size, 8);
            char* buffer = static_cast<char*>(autoBuffer.pPtr);
            FUN_1401317f0(apFile, buffer, size);
            PathingStreamMasterFileRead readHelper(buffer, apFile);
            pnewInfo->Read(readHelper);
            NavMeshInfo* previous = GetNavMeshInfo(pnewInfo->NavMeshID);
            if (previous) {
                MeshReference old;
                if (previous->pNavMesh)
                    old.Set(static_cast<NavMesh*>(previous->pNavMesh));
                bool hadMesh = previous->pNavMesh != 0;
                pnewInfo->CopyTo(previous);
                if (hadMesh)
                    previous->SetNavMesh(old.ptr);
                delete pnewInfo;
            } else {
                unsigned key = pnewInfo->NavMeshID;
                InfoMap.kernel.SetAt(key, pnewInfo);
            }
            break;
        }
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'DIDE': {
            MemoryContextScope editor(98);
            MemoryManager::AutoScrapBuffer autoBuffer(apFile->uiChunkSize, 8);
            char* buffer = static_cast<char*>(autoBuffer.pPtr);
            FUN_1401317f0(apFile, buffer, apFile->uiChunkSize);
            SetFormEditorID(buffer);
            break;
        }
        case 'DAMV':
            FUN_140154230(this, apFile);
            break;
        case 'LMBO':
        case 'TLBO':
        case 'ETBO': {
            BGSMod::Template::Items* items = GetObjectTemplate();
            if (items)
                items->Load(apFile);
            break;
        }
        case 'REVN':
            FUN_1401317f0(apFile, &ifileVersionNumber, 4);
            if (ifileVersionNumber < 5)
                bUpdateAll = true;
            break;
        case 'PPVN': {
            unsigned size = apFile->uiChunkSize;
            MemoryManager::AutoScrapBuffer autoBuffer(size, 8);
            char* buffer = static_cast<char*>(autoBuffer.pPtr);
            FUN_1401317f0(apFile, buffer, size);
            PathingStreamMasterFileRead readHelper(buffer, apFile);
            paths.Read(readHelper);
            break;
        }
        case 'PCTS':
            FUN_1401544d0(this, apFile);
            break;
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        }
    } while (FUN_140131730(apFile));
    bInit = false;
    return true;
}
