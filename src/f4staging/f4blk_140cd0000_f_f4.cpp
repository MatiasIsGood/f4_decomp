// src/f4staging/f4blk_140cd0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <new>

// @f4 0x140cdf570
namespace f4m_140cdf570 {
class BGSSaveLoadFile;

class BGSSaveGameBuffer
{
public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();
    void Save(BGSSaveLoadFile* apFile);
    void SaveString(const char* apString, unsigned int auiVersion);
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);

    void SaveData(const unsigned char* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned char uiValue = *apValues;
            unsigned int uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned char*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned char), auiVersion);
        }
    }

    void SaveData(const unsigned short* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned short uiValue = *apValues;
            unsigned int uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned short*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned short), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiPosition;
};

class TESFile
{
public:
    uint64_t uiUnknown00;   // meaning unknown (fields before the name not used here)
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    char m_Filename[260];   // real fixed-size path buffer in the source
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// Member names guessed (pdb gives only the type and size).
struct TESFileCollection
{
    BSTArray<TESFile*> files;
    BSTArray<TESFile*> smallFiles;
};

template <class Event> class BSTEventSink;
class BGSHotloadCompletedEvent;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

// Gamebryo array (24 bytes); member names follow Gamebryo.
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// Gamebryo list (24 bytes); member names are guesses.
template <class T>
class NiTList
{
public:
    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
};

class TESObjectList;
class TESForm;
class TESRegionList;
class TESObjectCELL;
class BGSAddonNode;

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
};

extern TESDataHandler* DAT_1458cf080; // TESDataHandler::pinstanceS

class BGSSaveLoadGame
{
protected:
    void SavePluginList(BGSSaveLoadFile* apFile);
};

// src: PC_PDB_2019 0x140cdf570
void BGSSaveLoadGame::SavePluginList(BGSSaveLoadFile* apFile)
{
    BGSSaveGameBuffer saveBuffer;
    TESDataHandler* pDataHandler = DAT_1458cf080;

    unsigned char scount = (unsigned char)pDataHandler->CompiledFileCollection.files.size;
    saveBuffer.SaveData(&scount, 1, 0);
    for (unsigned int i = 0; i < scount; ++i) {
        TESFile* pFile = 0;
        if (i < pDataHandler->CompiledFileCollection.files.size)
            pFile = pDataHandler->CompiledFileCollection.files[i];
        saveBuffer.SaveString(pFile->m_Filename, 0);
    }

    unsigned short ccount = (unsigned short)pDataHandler->CompiledFileCollection.smallFiles.size;
    saveBuffer.SaveData(&ccount, 1, 0);
    for (unsigned int i = 0; i < ccount; ++i) {
        TESFile* pFile = 0;
        if (i < pDataHandler->CompiledFileCollection.smallFiles.size)
            pFile = pDataHandler->CompiledFileCollection.smallFiles[i];
        saveBuffer.SaveString(pFile->m_Filename, 0);
    }

    saveBuffer.Save(apFile);
}
}   // namespace f4m_140cdf570

// @f4 0x140cdf6d0
namespace f4m_140cdf6d0 {
class BGSSaveLoadFile;
class BGSLoadGameBuffer;
extern void FUN_140d069a0(BGSLoadGameBuffer *);
extern void FUN_140d069d0(BGSLoadGameBuffer *);
class BGSLoadGameBuffer {
public:
    BGSLoadGameBuffer() { FUN_140d069a0(this); }
    ~BGSLoadGameBuffer() { FUN_140d069d0(this); }
    struct Operations { void *destroy; unsigned char (*GetVersion)(const BGSLoadGameBuffer *); } *ops;
    unsigned char GetVersion() const { return ops->GetVersion(this); }
    char Buffer[24]; unsigned iBufferSize,iBufferPosition;
    void Load(BGSSaveLoadFile *);
    void LoadDataEndian(void *,unsigned,unsigned);
    char *LoadStringA(char *);
};
class TESFile { public: bool IsCompiledFile() const; };
class TESDataHandler { public: TESFile *GetListFile(const char *); };
extern TESDataHandler *DAT_1458cf080;
extern const char DAT_142d36b10[];
extern void SaveGameWarning(const char *,...);
extern const void *DAT_142c4a948[], *DAT_142c496c8[], *DAT_142c49db8[];
struct ArrayAllocation { const void **vtable; void *allocator; };
class BSFixedString {
    const char *pData;
public:
    BSFixedString(const char *);
    BSFixedString(BSFixedString &&);
    ~BSFixedString();
};
template<class T> class BSScrapArray {
public:
    void *pScrapHeap; T *pBuffer; unsigned uiAllocSize;
    unsigned allocatorAlignment;
    BSTArrayBase base;
    void Add(T &&value) {
        ArrayAllocation functor={DAT_142c49db8,this};
        unsigned i=base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),uiAllocSize,sizeof(T));
        functor.vtable=DAT_142c496c8;
        new (pBuffer+i) T(static_cast<T &&>(value));
    }
};
struct FileArray {
    BSTArrayHeapAllocator allocator; BSTArrayBase base;
    void Clear() {
        if (allocator.data) { allocator.Deallocate(); base.size=0; }
    }
    void Add(TESFile *file) {
        ArrayAllocation functor={DAT_142c4a948,&allocator};
        unsigned i=base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),allocator.capacity,sizeof(file));
        functor.vtable=DAT_142c496c8;
        if (i!=~0u) new (static_cast<TESFile **>(allocator.data)+i) TESFile *(file);
    }
};
struct TESFileCollection { FileArray FileA,SmallFileA; };
class BGSSaveLoadGame {
    TESFileCollection SavedFiles;
protected: bool LoadPluginList(BGSSaveLoadFile *,BSScrapArray<BSFixedString> &);
};
// src: PC_PDB_2019 0x140cdf6d0
bool BGSSaveLoadGame::LoadPluginList(BGSSaveLoadFile *apFile,BSScrapArray<BSFixedString> &arMissingFilesA) {
    BGSLoadGameBuffer loadBuffer;
    loadBuffer.Load(apFile);
    bool success=true;
    SavedFiles.FileA.Clear();
    SavedFiles.SmallFileA.Clear();
    unsigned char ccount=0;
    loadBuffer.LoadDataEndian(&ccount,sizeof(ccount),sizeof(ccount));
    char pfileName[260];
    for (unsigned char i=0;i<ccount;++i) {
        loadBuffer.LoadStringA(pfileName);
        TESFile *file=DAT_1458cf080->GetListFile(pfileName);
        if (file && file->IsCompiledFile()) SavedFiles.FileA.Add(file);
        else {
            success=false;
            SavedFiles.FileA.Add(0);
            SaveGameWarning(DAT_142d36b10,pfileName);
            arMissingFilesA.Add(BSFixedString(pfileName));
        }
    }
    if (loadBuffer.GetVersion()>=68) {
        unsigned short scount=0;
        loadBuffer.LoadDataEndian(&scount,sizeof(scount),sizeof(scount));
        for (unsigned short i=0;i<scount;++i) {
            loadBuffer.LoadStringA(pfileName);
            TESFile *file=DAT_1458cf080->GetListFile(pfileName);
            if (file && file->IsCompiledFile()) SavedFiles.SmallFileA.Add(file);
            else {
                success=false;
                SavedFiles.SmallFileA.Add(0);
                SaveGameWarning(DAT_142d36b10,pfileName);
                arMissingFilesA.Add(BSFixedString(pfileName));
            }
        }
    }
    return success;
}
}   // namespace f4m_140cdf6d0
