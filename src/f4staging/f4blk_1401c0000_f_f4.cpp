// src/f4staging/f4blk_1401c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1401cf3f0
namespace f4m_1401cf3f0 {
// src: FNV recursive scene-child traversal reference. FO4 virtual slots, property creation/flagging and node child storage recovered independently.
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ctor_FUN_1401d11c0{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short flags,field2a;unsigned field2c;Ctor_FUN_1401d11c0();};struct Scene;struct Node{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;Scene** children;unsigned short capacity,count;};struct Geometry{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;Ctor_FUN_1401d11c0* property;};struct Scene{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual Node* AsNode();virtual void v5();virtual void v6();virtual void v7();virtual Geometry* AsGeometry();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void SetProperty(Ctor_FUN_1401d11c0*);};
void FUN_1401cf3f0(Scene* object){if(!object)return;Geometry* geometry=object->AsGeometry();if(geometry){if(geometry->property)return;if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(Ctor_FUN_1401d11c0),0,false);Ctor_FUN_1401d11c0* property=memory?new(memory)Ctor_FUN_1401d11c0:0;property->flags|=1;object->SetProperty(property);return;}Node* node=object->AsNode();if(node){for(unsigned i=0;i<node->count;++i)FUN_1401cf3f0(node->children[i]);}}
}   // namespace f4m_1401cf3f0

// @f4 0x1401cf6d0
namespace f4m_1401cf6d0 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);

class BSFixedString
{
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* QString() const;
    const char* data;
};

struct NoteKey
{
    float time;
    BSFixedString text;
};

struct NiTextKeyExtraData
{
    char pad[0x18];
    unsigned int count;
    NoteKey* keys;
};

class NiControllerSequence
{
public:
    char pad[0x38];
    NiTextKeyExtraData* textKeys;
};

class NiObjectNET;
class NiAVObject;

class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& name);
};

// src: PC_PDB_2019 0x1401cf6d0
float FindTimeForNoteKey(NiAVObject* pObject, const char* pcSequenceName, const char* pcKeyName)
{
    if (!pObject)
        return 0.0f;
    NiControllerManager* manager = NiControllerManager::GetNiControllerManager((NiObjectNET*)pObject);
    if (manager) {
        NiControllerSequence* sequence = manager->GetSequenceByName(BSFixedString(pcSequenceName));
        if (sequence) {
            NiTextKeyExtraData* keys = sequence->textKeys;
            unsigned int count = keys->count;
            NoteKey* array = keys->keys;
            size_t len = strlen(pcKeyName);
            if (len) {
                for (unsigned int i = 0; i < count; ++i) {
                    const char* text = array[i].text.QString();
                    if (text && _strnicmp(text, pcKeyName, len) == 0)
                        return array[i].time;
                }
            }
        }
    }
    return 0.0f;
}
}   // namespace f4m_1401cf6d0

// @f4 0x1401cf850
namespace f4m_1401cf850 {
namespace Json
{
    class Value;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject) { apObject->DecRef(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kError = 1   // name is a guess: returned when the stream is not readable
    };

    class Location;

    // src: PC_PDB_2019 (vtable slots and fields as used by the resource code)
    class Stream
    {
    public:
        virtual ~Stream();                                                              // 0x00
        virtual ErrorCode DoOpen() = 0;                                                 // 0x08
        virtual void DoClose() = 0;                                                     // 0x10
        virtual uint64_t DoGetKey() const;                                              // 0x18
        virtual ErrorCode DoGetInfo(void* apInfo);                                      // 0x20
        virtual void DoClone(void* apClone) const;                                      // 0x28
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) = 0; // 0x30

        // src: reasoned (the flag and reference-count updates the engine inlines)
        ErrorCode Open()
        {
            uint32_t uiOld;
            do
            {
                uiOld = uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&uiFlags, (long)(uiOld | 0xE), (long)uiOld) != uiOld);
            return DoOpen();
        }

        void Close()
        {
            uint32_t uiOld;
            do
            {
                uiOld = uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&uiFlags, (long)(uiOld & 0xFFFFFFF1), (long)uiOld) != uiOld);
            DoClose();
        }

        ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead)
        {
            if (uiFlags & 1)
                return kError;
            return DoRead(apBuffer, auiBytes, auiRead);
        }

        void DecRef()
        {
            uint32_t uiFlagsNow = uiFlags;
            uint32_t uiOld;
            uint32_t uiNew;
            do
            {
                uiOld = uiFlagsNow;
                uiNew = uiOld - 0x1000;
                uiFlagsNow = (uint32_t)_InterlockedCompareExchange((long*)&uiFlags, (long)uiNew, (long)uiOld);
            } while (uiFlagsNow != uiOld);
            if ((uiNew & 0xFFFFF000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;   // 0x08
        uint32_t uiFlags;       // 0x0C
    };

    ErrorCode GetOrCreateStream(const char* apName, BSTSmartPointer<Stream>& arspStream, bool abWritable, Location* apLocation);
}

// src: PC_PDB_2019 (constructor, DoGetSize and DoRead signatures)
class BSSystemFile
{
public:
    enum AccessMode
    {
        AM_READ = 0
    };
    enum OpenMode
    {
        OM_NONE = 0
    };

    BSSystemFile(const char* apName, AccessMode aeAccess, OpenMode aeOpen, bool abSync, uint64_t auiBufferSize, bool abUnknown);
    ~BSSystemFile();

    enum ErrorCode
    {
        EC_NONE = 0
    };

    // src: reasoned (public wrappers keep the last error in the low bits of uiFlags)
    ErrorCode GetSize(uint64_t& auiSize)
    {
        ErrorCode eResult = DoGetSize(auiSize);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }

    ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead)
    {
        ErrorCode eResult = DoRead(apBuffer, auiBytes, auiRead);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }

private:
    ErrorCode DoGetSize(uint64_t& auiSize) const;
    ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;

    unsigned int uiFlags;   // 0x00: last error, high bit = unbuffered/overlapped mode
    void* hFile;            // 0x08
};

struct lambda_fd467079604679cd9eea2070834c9966   // src: PC_PDB_2019 0x1401cf850 (fndoParse)
{
    bool& bresult;
    Json::Value& arkData;

    void operator()(const char* apBuffer, uint64_t auiLength);
};

// src: PC_PDB_2019 0x1401cf850
bool ReadJSONFile(const char* apFilename, Json::Value& arkData)
{
    uint64_t uiread = 0;
    bool bresult = false;
    lambda_fd467079604679cd9eea2070834c9966 fndoParse = { bresult, arkData };
    BSTSmartPointer<BSResource::Stream> spstream;
    if (BSResource::GetOrCreateStream(apFilename, spstream, false, 0) == BSResource::kNone && spstream.pPtr)
    {
        if (spstream.pPtr->Open() == BSResource::kNone)
        {
            if (spstream.pPtr->uiTotalSize)
            {
                MemoryManager::AutoScrapBuffer kbuf(spstream.pPtr->uiTotalSize + 1, 8);
                spstream.pPtr->Read(kbuf.pPtr, spstream.pPtr->uiTotalSize, uiread);
                if (uiread == spstream.pPtr->uiTotalSize)
                    fndoParse((const char*)kbuf.pPtr, uiread);
            }
            spstream.pPtr->Close();
        }
    }

    if (!bresult)
    {
        BSSystemFile inFile(apFilename, BSSystemFile::AM_READ, BSSystemFile::OM_NONE, false, 0, false);
        uint64_t uilength;
        if (inFile.GetSize(uilength) == BSSystemFile::EC_NONE && uilength)
        {
            MemoryManager::AutoScrapBuffer kbuf(uilength + 1, 8);
            if (inFile.Read(kbuf.pPtr, uilength, uiread) == BSSystemFile::EC_NONE && uiread == uilength)
                fndoParse((const char*)kbuf.pPtr, uiread);
        }
    }
    return bresult;
}
}   // namespace f4m_1401cf850
