// src/f4staging/f4blk_140f60000_5_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new.h>
#include <string.h>

// @f4 0x140f65360
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140f65360 {
// LoadResponseDefinition<MapResponseLookup>: reads an actor animation response definition file line by line,
// resolves or creates handler functors through the shared dictionary and factory manager, tracks any backup
// response via the map lookup functor, and constructs the resulting BSResponse object.
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class Actor;
class DoNothingUnhandledPolicy
{
};

extern const char DAT_142c4bb83[];   // DAT_142c4bb83

bool operator==(const BSFixedString& string, const char* text);

class FixedLengthMemoryManagementPol
{
public:
    char unknown000[260];
};

template <class CharType, int BufferSize, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const char* text) : pString(0), sLen(0), sMaxLen(0) { Set(text, 0); }
    bool Set(const char* text, unsigned __int64 length);
    BSStringT& operator+=(const char* text);
    operator const char*() const { return pString ? pString : DAT_142c4bb83; }

    char* pString;              // 0x108
    unsigned short sLen;        // 0x110
    unsigned short sMaxLen;     // 0x112
};

template <int BufferSize>
class BSStaticStringT : public BSStringT<char, BufferSize, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
    BSStaticStringT(const char* text) : BSStringT<char, BufferSize, FixedLengthMemoryManagementPol>(text) {}
};

namespace FilePathUtilities
{
    bool Join(const char* directory, const char* name, BSStaticStringT<260>& result);
}

namespace BSStringUtilities
{
    char* Rstrip(char* text);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0)
    {
    }
    BSTSmartPointer(T* ptr) : pPtr(ptr)
    {
        if (pPtr)
            pPtr->AddRef();
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            pPtr->AddRef();
    }
    ~BSTSmartPointer()
    {
        T* ptr = pPtr;
        if (ptr && ptr->ReleaseRef())
            delete ptr;
    }
    BSTSmartPointer& operator=(T* ptr)
    {
        if (ptr != pPtr)
        {
            T* pOld = pPtr;
            if (ptr)
                ptr->AddRef();
            pPtr = ptr;
            if (pOld && pOld->ReleaseRef())
                delete pOld;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (other.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = other.pPtr;
            if (pPtr)
                pPtr->AddRef();
            if (pOld && pOld->ReleaseRef())
                delete pOld;
        }
        return *this;
    }
    T* GetPtr() const { return pPtr; }
    void SetPtr(T* ptr)
    {
        if (ptr)
            ptr->AddRef();
        pPtr = ptr;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x0
};

namespace BSResource
{
    enum ErrorCode
    {
        ErrorCode_Success = 0
    };
    class Location;

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void unknown008();
        virtual void unknown010();

        void AddRef()
        {
            long current = static_cast<long>(uiFlags);
            long next;
            do
            {
                next = current + 0x1000;
                long observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, current);
                if (observed == current)
                    break;
                current = observed;
            } while (true);
        }
        bool ReleaseRef()
        {
            long current = static_cast<long>(uiFlags);
            long expected;
            long next;
            do
            {
                expected = current;
                next = expected - 0x1000;
                current = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, expected);
            } while (current != expected);
            return (next & 0xfffff000) == 0;
        }
        void Close()
        {
            long current;
            long next;
            do
            {
                current = static_cast<long>(uiFlags);
                next = current & 0xfffffff1;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, current) != current);
            unknown010();
        }

        unsigned int uiTotalSize;   // 0x8
        unsigned int uiFlags;       // 0xc
    };

    ErrorCode GetOrCreateStream(const char* path, BSTSmartPointer<Stream>& stream, bool create, Location* location);
}

class NiBinaryStreamBufferInfo
{
};

class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream>& stream, bool open, bool buffer);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 position);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStreamBufferInfo& bufferInfo);
    virtual unsigned __int64 DoRead(void* buffer, unsigned __int64 size);
    virtual unsigned __int64 DoWrite(const void* buffer, unsigned __int64 size);

    unsigned int GetSize() const;
    unsigned int GetLine(char* buffer, unsigned int size, int terminator);

private:
    unsigned char unknown008[8];
    BSTSmartPointer<BSResource::Stream> spStream;   // 0x10
    void* pBuffer;                                  // 0x18
    unsigned __int64 uiStreamPos;                   // 0x20
    unsigned int eLastError;                        // 0x28
    unsigned int unknown02C;
};

template <class TargetType, class StringType>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();

    void AddRef() { _InterlockedIncrement(&iRefCount); }
    bool ReleaseRef() { return _InterlockedDecrement(&iRefCount) == 0; }

    long iRefCount;   // 0x8
};

template <class FunctorType>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual FunctorType* Create();
};

typedef BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>> HandlerFunctorPointer;

struct HandlerEntry
{
    BSFixedString key;
    HandlerFunctorPointer value;
    HandlerEntry* pNext;
};

struct NoOpPreviousValueFunctor
{
};

extern HandlerEntry DAT_14379b72c;   // DAT_14379b72c

// Q14: stand-in declarations for same-unit BSTScatterTable bodies; noalias reflects that they only access memory through their arguments.
__declspec(noalias) bool FUN_140f65af0(void* table, HandlerEntry* entries, unsigned int hash, const BSFixedString* key, const HandlerFunctorPointer* value, const NoOpPreviousValueFunctor* previousValueFunctor);
__declspec(noalias) void FUN_140f66ea0(void* table);
void FUN_140f65fa0(void* table, unsigned int reserve);
__declspec(noalias) void FUN_140f64960(void* table, void** destination);
void FUN_140f66d00(const BSFixedString& key, const HandlerFunctorPointer& value);
__declspec(noalias) void FUN_140f64b90(void* table, void (*entryDestroy)(const BSFixedString&, const HandlerFunctorPointer&), bool clear);

struct HandlerScatterTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    HandlerEntry* pTerminator;
    unsigned __int64 unknown018;
    HandlerEntry* pTable;

    HandlerScatterTable()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_14379b72c), pTable(0)
    {
    }
    explicit HandlerScatterTable(unsigned int reserve) { FUN_140f65fa0(this, reserve); }

    HandlerEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        HandlerEntry* result = 0;
        if (pTable)
        {
            HandlerEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool GetAt(const BSFixedString& key, HandlerFunctorPointer& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        HandlerEntry* result = 0;
        if (pTable)
        {
            HandlerEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        bool bFound = result != 0;
        if (bFound)
        {
            IHandlerFunctor<Actor, BSFixedString>* pVal = result->value.GetPtr();
            if (pVal)
            {
                pVal->AddRef();
                value.pPtr = pVal;
            }
        }
        return bFound;
    }

    void InsertValue(unsigned int hash, const BSFixedString& key, const HandlerFunctorPointer& value)
    {
        NoOpPreviousValueFunctor previousValueFunctor;
        while (!FUN_140f65af0(this, pTable, hash, &key, &value, &previousValueFunctor))
            FUN_140f66ea0(this);
    }
};

struct BSTDefaultScatterTable
{
};

template <class KeyType, class ValueType, class TablePolicyType>
class BSTHashMap
{
public:
    BSTHashMap() {}
    explicit BSTHashMap(unsigned int reserve) : table(reserve) {}
    BSTHashMap(unsigned int reserve, const BSTHashMap& src) : table(reserve)
    {
        BSTHashMap* p = this;
        FUN_140f64960(const_cast<HandlerScatterTable*>(&src.table), reinterpret_cast<void**>(&p));
    }
    ~BSTHashMap() { FUN_140f64b90(&table, FUN_140f66d00, true); }

    unsigned int QCount() const { return table.uiSize - table.uiFree; }

    unsigned char unknown000[8];
    HandlerScatterTable table;
};

typedef BSTHashMap<BSFixedString, HandlerFunctorPointer, BSTDefaultScatterTable> HandlerMap;

extern const char DAT_142d4bc7c[];   // DAT_142d4bc7c
extern const char DAT_142c55330[];   // DAT_142c55330
extern const char DAT_142d4bc80[];   // DAT_142d4bc80
extern const char DAT_142c9e8d4[];   // DAT_142c9e8d4

struct ResponseRefCount
{
    ResponseRefCount() : iRefCount(0) {}
    long iRefCount;
};

template <class KeyType, class TargetType, class ResponseKeyType, class UnhandledPolicyType>
class BSResponse : public ResponseRefCount
{
public:
    BSResponse(unsigned int reserve, const HandlerMap& src) : mHandlerMap(reserve, src) {}
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    virtual ~BSResponse();

    void AddRef() { _InterlockedIncrement(&iRefCount); }
    bool ReleaseRef() { return _InterlockedDecrement(&iRefCount) == 0; }

    BSTHashMap<BSFixedString, HandlerFunctorPointer, BSTDefaultScatterTable> mHandlerMap;     // 0x10
    BSResponse<KeyType, TargetType, ResponseKeyType, UnhandledPolicyType>* pBackupResponse;   // 0x40
};

struct FactoryEntry
{
    BSFixedString key;
    BSTSmartPointer<IBSTCreator<IHandlerFunctor<Actor, BSFixedString>>> value;
    FactoryEntry* pNext;
};

struct HandlerFactoryTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    FactoryEntry* pTerminator;
    unsigned char unknown018[0x1800];
    FactoryEntry* pTable;

    // Q14: forced inline to match the inlined factory-table lookup at this call site.
    __forceinline FactoryEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        FactoryEntry* result = 0;
        if (pTable)
        {
            FactoryEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
};

struct HandlerFactoryManager
{
    unsigned char unknown000[8];
    HandlerFactoryTable table;
};

HandlerFactoryManager* FUN_140f66d10();

struct HandlerDictionary
{
    unsigned char unknown000[0x20];
    HandlerScatterTable table;
    BSSpinLock lock;
};

extern BSFixedString DAT_145ad49d0;          // DAT_145ad49d0
extern HandlerDictionary* DAT_145ad6210;     // DAT_145ad6210

typedef BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> ResponseObject;
typedef BSTSmartPointer<ResponseObject> ResponsePointer;

struct ResponseEntry
{
    BSFixedString key;
    ResponsePointer value;
    ResponseEntry* pNext;
};

struct ResponseScatterTable
{
    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ResponseEntry* pTerminator;
    unsigned __int64 unknown018;
    ResponseEntry* pTable;

    ResponseEntry* FindEntry(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        ResponseEntry* result = 0;
        if (pTable)
        {
            ResponseEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
};

struct ResponseMap
{
    unsigned __int64 unknown000;
    ResponseScatterTable table;
};

namespace
{

struct MapResponseLookup
{
    void operator()(const BSFixedString& key, ResponsePointer& spBackup) const
    {
        ResponseEntry* pEntry = pMapToInitialize->table.FindEntry(key);
        if (pEntry != 0)
            spBackup = pEntry->value;
    }

    const ResponseMap* pMapToInitialize;
};

template <class T>
bool LoadResponseDefinition(const BSFixedString& arsIdentifier, const T& arFunctor, ResponsePointer& arspReturnedObject);

// src: PC_PDB_2019 0x140f65360
template <>
bool LoadResponseDefinition<MapResponseLookup>(const BSFixedString& arsIdentifier, const MapResponseLookup& arFunctor, ResponsePointer& arspReturnedObject)
{
    BSStaticStringT<260> smyPath(DAT_145ad49d0.QString());
    const char* pIdentifier = arsIdentifier.QString();
    FilePathUtilities::Join(smyPath.pString ? smyPath.pString : DAT_142c4bb83, pIdentifier, smyPath);
    smyPath += DAT_142c9e8d4;

    bool bResult = false;
    BSTSmartPointer<BSResource::Stream> spstream;

    if (BSResource::GetOrCreateStream(smyPath, spstream, false, 0) == 0)
    {
        BSResourceNiBinaryStream responseDataFile(spstream, true, false);
        if (responseDataFile)
        {
            char cmyBufferA[1024];
            HandlerMap mtempMap;
            ResponsePointer spbackupResponse;
            char* pcontext = 0;
            unsigned int uiPosition;
            unsigned int uiFileSize = responseDataFile.GetSize();
            int iLen;

            do
            {
                uiPosition = static_cast<unsigned int>(responseDataFile.GetPosition());
                responseDataFile.GetLine(cmyBufferA, 0x400, '\n');
                iLen = static_cast<int>(strlen(cmyBufferA));
                if (iLen != 0 && cmyBufferA[0] != '\r')
                {
                    char* pKeyToken = strtok_s(cmyBufferA, DAT_142d4bc7c, &pcontext);
                    if (pKeyToken != 0)
                    {
                        char* pValueToken = strtok_s(0, DAT_142c55330, &pcontext);
                        BSFixedString skey(pKeyToken);
                        BSFixedString svalue(BSStringUtilities::Rstrip(pValueToken + 2));
                        if (skey == DAT_142d4bc80)
                        {
                            arFunctor(svalue, spbackupResponse);
                        }
                        else
                        {
                            HandlerDictionary* pDictionary = DAT_145ad6210;
                            HandlerFunctorPointer sphandlerFunctor;
                            bool bValidHandler = true;
                            {
                                BSAutoLock<BSSpinLock> autoLock(pDictionary->lock);
                                if (!pDictionary->table.GetAt(svalue, sphandlerFunctor))
                                {
                                    HandlerFactoryManager* pFactoryManager = FUN_140f66d10();
                                    FactoryEntry* pFactoryEntry = pFactoryManager->table.FindEntry(svalue);
                                    IHandlerFunctor<Actor, BSFixedString>* pNewHandler = 0;
                                    if (pFactoryEntry == 0 || pFactoryEntry->value.pPtr == 0 || (pNewHandler = pFactoryEntry->value.pPtr->Create()) == 0)
                                    {
                                        bValidHandler = false;
                                    }
                                    else
                                    {
                                        sphandlerFunctor.SetPtr(pNewHandler);
                                        unsigned int uiHash;
                                        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(svalue.pData), 0);
                                        pDictionary->table.InsertValue(uiHash, svalue, sphandlerFunctor);
                                    }
                                }
                            }
                            if (bValidHandler)
                            {
                                HandlerFunctorPointer spPreviousHandler;   // Q14: retains any overwritten entry's handler until after InsertValue completes.
                                HandlerEntry* pPreviousEntry = mtempMap.table.FindEntry(skey);
                                if (pPreviousEntry != 0)
                                {
                                    IHandlerFunctor<Actor, BSFixedString>* pPrev = pPreviousEntry->value.GetPtr();
                                    if (pPrev)
                                    {
                                        spPreviousHandler.pPtr = pPrev;
                                        pPrev->AddRef();
                                    }
                                }
                                unsigned int uiHash;
                                BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(skey.pData), 0);
                                mtempMap.table.InsertValue(uiHash, skey, sphandlerFunctor);
                            }
                        }
                    }
                }
            } while (uiPosition + iLen < uiFileSize);

            ResponseObject* pNewResponse = new ResponseObject(mtempMap.QCount(), mtempMap);
            if (pNewResponse != 0)
            {
                pNewResponse->pBackupResponse = spbackupResponse.GetPtr();
                if (pNewResponse->pBackupResponse)
                    pNewResponse->pBackupResponse->AddRef();
            }
            arspReturnedObject = pNewResponse;
            bResult = true;
        }
        spstream->Close();
    }
    return bResult;
}

} // namespace
}   // namespace f4m_140f65360
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
