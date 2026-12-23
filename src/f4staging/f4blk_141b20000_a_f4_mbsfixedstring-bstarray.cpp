// src/f4staging/f4blk_141b20000_a_f4_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSTSingletonSDM.h"
#include <new>
#include <stdio.h>

// @f4 0x141b2a1d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141b2a1d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// The memory contexts allocations are filed under.  src: PDB 1.10.155 (the enumerators are the game's)
enum MEM_CONTEXT
{
};

// Saves the current memory context and files this thread's allocations under one while it lives.  src: PDB 1.10.155
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// A binary stream over memory held by the caller.  src: PC_PDB_2019 (layout)
class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t iOffset) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiSize) = 0;
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiSize) = 0;

    unsigned __int64 GetLine(char* pBuffer, unsigned __int64 uiBufferSize);

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// A binary stream over a caller-owned memory block.  src: PC_PDB_2019 (layout)
class NiMemStream : public NiBinaryStream
{
public:
    NiMemStream(void* pBuffer, unsigned __int64 uiSize);
    virtual ~NiMemStream();
    virtual operator bool() const;
    virtual void Seek(int64_t iOffset);
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiSize);
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiSize);

    char* m_pBuffer;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiEnd;
    unsigned __int64 m_uiAllocSize;
    bool m_bUserMemory;
    bool m_bFreeze;
};

namespace UserEvents
{
    enum INPUT_CONTEXT_ID
    {
    };
    enum USER_EVENT_FLAG
    {
    };
}

enum INPUT_DEVICE
{
};

enum PC_GAMEPAD_TYPE
{
};

// The engine's dynamic array: the allocator holds the buffer and capacity, the base the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data != 0)
        {
            for (uint32_t i = 0; i < this->size; ++i)
                static_cast<T*>(this->data)[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t GetSize() const { return this->size; }
    T* QData() { return static_cast<T*>(this->data); }
    const T* QData() const { return static_cast<const T*>(this->data); }
    T* begin() { return this->size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size; }

    void Clear(bool bDeallocate)
    {
        if (this->data != 0)
        {
            if (bDeallocate)
                this->Deallocate();
            this->size = 0;
        }
    }

    bool InsertUninitialized(unsigned int uiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, uiIndex, sizeof(T));
    }

    bool Insert(unsigned int uiIndex, const T& arItem)
    {
        if (InsertUninitialized(uiIndex))
        {
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
            return true;
        }
        return false;
    }
};

// The strtok_s delimiter set and the sscanf_s format the file text is tokenized with.
extern const char DAT_142e0d7b4[]; // delimiter set
extern const char DAT_142d8b408[]; // numeric format

// Loads the control-mapping text: each input context owns the device mappings parsed from its lines.
// The static-buffer singleton base: the instance flag ahead of the derived members.
class ControlMap : public BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    // One user event bound to an input key.  src: PC_PDB_2019 (layout)
    struct UserEventMapping
    {
        UserEventMapping() : iInputKey(-1), byIndexInContext(0), bRemappable(false), bLinked(false), eUserEventGroupFlag(static_cast<UserEvents::USER_EVENT_FLAG>(-1)) {}

        BSFixedString EventID;
        int iInputKey;
        unsigned char byIndexInContext;
        bool bRemappable;
        bool bLinked;
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag;
    };

    // The mappings of one input context, one array per input device.
    struct InputContext
    {
        InputContext();

        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappings[3];
    };

    InputContext* pControlMapA[33];
    struct LinkedMapping;
    BSTArray<LinkedMapping, BSTArrayHeapAllocator> LinkedMappingsA;
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> ContextPriorityStack;
    unsigned char byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
    PC_GAMEPAD_TYPE pcGamePadMapType;

protected:
    static int MappingsValueCompFunc(const UserEventMapping& arFirst, const UserEventMapping& arSecond);
    void ClearControlMap();
    void ParseInputKey(const char* pKey, BSTArray<int, BSTArrayHeapAllocator>& arKeys, INPUT_DEVICE eDevice) const;
    void AddToLinkedMappings(BSTArray<int, BSTArrayHeapAllocator>& arKeys, const BSFixedString& arEventName, UserEvents::INPUT_CONTEXT_ID eContext, INPUT_DEVICE eDevice, const char* pKey);
    void DoLoadControlMapFile(const char* strMappings);
};

// Binary search of a sorted array: the index of an element equal to arValue, otherwise the index of the first
// element greater than arValue (the array's size when there is none). The result doubles as the found index while
// the search runs.
// src: PC_PDB_2019 0x141b2aab0
template <class TMapValue, class TMapCompare, class TMapAllocator, class TMapKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<TMapValue, TMapAllocator>& arArray, const TMapKey& arValue, const TMapCompare& arFunctor)
{
    unsigned int uiResult = (unsigned int)-1;
    if (arArray.GetSize() == 0)
    {
        uiResult = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1)
        {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp > 0)
                iLow = uiMid + 1;
            else if (iCmp < 0)
                iHigh = uiMid - 1;
            else
                uiResult = uiMid;
        }
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}

// src: PC_PDB_2019 0x141b2a1d0
void ControlMap::DoLoadControlMapFile(const char* strMappings)
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(0x56), true, 0, 0);
    NiMemStream stream(const_cast<char*>(strMappings), strlen(strMappings));
    char pbufferA[1024];
    pbufferA[0] = 0;
    memset(pbufferA + 1, 0, sizeof(pbufferA) - 1);

    int iContextIndex = 0; // the input context being filled
    char* pcontext = 0;
    unsigned char byTextEntryIndex = 0; // the entry index within the current context
    ClearControlMap();

    UserEventMapping newEntries[3];
    BSTArray<int, BSTArrayHeapAllocator> newInputKeys[3];

    while (stream.GetLine(pbufferA, sizeof(pbufferA)) != 0)
    {
        if (iContextIndex >= 33)
            break;

        switch (pbufferA[0])
        {
        case '\0':
        case '\t':
        case '\n':
        case '\r':
        case ' ':
            ++iContextIndex;
            byTextEntryIndex = 0;
            continue;
        }

        if (pbufferA[0] == '/' && pbufferA[1] == '/')
            continue;

        if (pControlMapA[iContextIndex] == 0)
            pControlMapA[iContextIndex] = new InputContext();

        char* token = strtok_s(pbufferA, DAT_142e0d7b4, &pcontext);
        BSFixedString tokenName(token);
        for (UserEventMapping* pEntry = newEntries; pEntry != newEntries + 3; ++pEntry)
        {
            pEntry->byIndexInContext = byTextEntryIndex;
            pEntry->EventID = tokenName;
        }
        ++byTextEntryIndex;

        for (int device = 0; device < 3; ++device)
        {
            newInputKeys[device].Clear(false);
            char* keyToken = strtok_s(0, DAT_142e0d7b4, &pcontext);
            if (keyToken != 0)
            {
                if (keyToken[0] == '!')
                    AddToLinkedMappings(newInputKeys[device], newEntries[device].EventID, static_cast<UserEvents::INPUT_CONTEXT_ID>(iContextIndex), static_cast<INPUT_DEVICE>(device), keyToken);
                else
                    ParseInputKey(keyToken, newInputKeys[device], static_cast<INPUT_DEVICE>(device));
            }
        }

        for (UserEventMapping* pEntry = newEntries; pEntry != newEntries + 3; ++pEntry)
        {
            char* flagToken = strtok_s(0, DAT_142e0d7b4, &pcontext);
            pEntry->bRemappable = flagToken[0] != '0';
        }

        char* valueToken = strtok_s(0, DAT_142e0d7b4, &pcontext);
        for (UserEventMapping* pEntry = newEntries; pEntry != newEntries + 3; ++pEntry)
        {
            if (valueToken != 0)
                sscanf_s(valueToken, DAT_142d8b408, &pEntry->eUserEventGroupFlag);
            else
                pEntry->eUserEventGroupFlag = static_cast<UserEvents::USER_EVENT_FLAG>(-1);
        }

        for (int device = 0; device < 3; ++device)
        {
            UserEventMapping& newEntry = newEntries[device];
            struct KeyIterator { int* current; } key = { newInputKeys[device].begin() };
            int* pEnd = newInputKeys[device].end();
            for (; key.current != pEnd; ++key.current)
            {
                int iKey = *key.current;
                if (iKey == 0xff && newEntry.bRemappable == false)
                    continue;

                UserEventMapping newMapping = newEntry;
                newMapping.iInputKey = iKey;
                newMapping.bLinked = iKey == 0x7fffffff;

                BSTArray<UserEventMapping, BSTArrayHeapAllocator>& mappings = pControlMapA[iContextIndex]->DeviceMappings[device];
                unsigned int uiInsertIndex = FindFirstGreaterEqualSorted(mappings, newMapping, MappingsValueCompFunc);
                if (uiInsertIndex != (unsigned int)-1)
                    mappings.Insert(uiInsertIndex, newMapping);
            }
        }
    }
}
}   // namespace f4m_141b2a1d0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
