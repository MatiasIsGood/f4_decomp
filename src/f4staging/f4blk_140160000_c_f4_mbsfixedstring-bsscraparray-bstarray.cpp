// src/f4staging/f4blk_140160000_c_f4_mbsfixedstring-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "Setting.h"
#include <new.h>
#include <string.h>
#include <utility>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14016c210
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14016c210 {
// BGSAnimSoundStateManager::ProcessEvent (src: PC_PDB_2019 0x14016c210)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject {
public:
    unsigned char unknown000[0xa0];
    NiPoint3 unknown0a0;
};

class TESObjectREFR;
class BGSSoundDescriptorForm;
class HandleManager;

struct HandleEntry
{
    unsigned int flags;
    unsigned char unknown004[4];
    BSHandleRefObject* object;
};
extern "C" HandleEntry DAT_1438cd030[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle, NiPointer<T>& smartPointer);
};

template<class Manager>
class BSPointerHandleSmartPointer {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >& handle)
    {
        ptr = 0;
        Manager::GetSmartPointer(handle, reinterpret_cast<NiPointer<TESObjectREFR>&>(ptr));
    }
    ~BSPointerHandleSmartPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    TESObjectREFR* ptr;
};

enum MEM_CONTEXT
{
    MC_ANIM_SOUND = 0x2f
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > TESObjectREFRHandle;

class RefPrimaryBase {
public:
    virtual ~RefPrimaryBase();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool formal) const;
    virtual void unknownVirtual468();

    unsigned char unknown008[0x18];
};

class TESObjectREFR : public RefPrimaryBase, public BSHandleRefObject {
public:
    TESObjectREFRHandle GetHandle();
    void AddAnimSound(const BSFixedString& soundName, const BSFixedString& nodeName, unsigned int descriptorId);
    void RemoveAnimSound(const BSFixedString& soundName);

    unsigned char unknown030[0xe0];
};

class BGSSoundDescriptorForm {
public:
    unsigned char unknown000[0x14];
    unsigned int unknown014;
};

class BSSoundHandle {
public:
    bool Release(bool formal);
    unsigned char unknown000[12];
};

struct BSTSmartPointerIntrusiveRefCount {
    template<class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
        {
            ptr->~T();
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
};

template<class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() { Policy::Release(ptr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* newPtr = other.ptr;
        if (ptr != newPtr)
        {
            T* oldPtr = ptr;
            ptr = newPtr;
            if (newPtr)
                _InterlockedIncrement(&newPtr->refCount);
            if (oldPtr)
                Policy::Release(oldPtr);
        }
        return *this;
    }

    T* ptr;
};

extern "C" void DAT_140170490();
extern "C" void FUN_14016e550(void* scatterTable, void* destroyValue, bool formal);
extern "C" bool FUN_1403f4d70(TESObjectREFR* owner);
extern "C" bool FUN_1404bf080(BGSSoundDescriptorForm* descriptor);
extern "C" bool FUN_141ac8110(void* soundHandle);
extern "C" bool FUN_14016dba0(void* scatterTable, void* entries, unsigned int hash, const BSFixedString* key, void* outFunctor);
extern "C" bool FUN_14016da90(void* scatterTable, void* entries, unsigned int hash, const void* key, void* outFunctor);

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

namespace {

class AnimSoundEntry {
public:
    long refCount;
    BSSoundHandle soundHandle;
    BSFixedString unknown010;
    unsigned char unknown018[13];
    bool unknown025;
    unsigned char unknown026[2];
};

struct AnimSoundTable {
    unsigned char unknown000[4];
    unsigned int capacity;
    unsigned char unknown008[8];
    void* sentinel;
    unsigned char unknown018[8];
    void* entries;

    ~AnimSoundTable() { FUN_14016e550(this, reinterpret_cast<void*>(&DAT_140170490), true); }
    __forceinline bool RemoveAt(const BSFixedString& key, BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount>& value)
    {
        unsigned int soundHash;
        BSCRC32::GenerateCRC(soundHash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        struct OutFunctor { BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount>* outValue; };
        OutFunctor outFunctor;
        outFunctor.outValue = &value;
        return FUN_14016dba0(this, entries, soundHash, &key, &outFunctor);
    }
};

class RefAnimSounds {
public:
    void StopAllSounds();

    unsigned char unknown000[8];
    AnimSoundTable table;
    long refCount;
    unsigned char unknown034[4];
};

struct RefAnimSoundsTableEntry {
    TESObjectREFRHandle key;
    unsigned char unknown004[4];
    BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> value;
    RefAnimSoundsTableEntry* next;
};

struct RefAnimSoundsTable {
    __forceinline bool GetAt(const TESObjectREFRHandle& key, BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount>& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.iBits, 0);
        RefAnimSoundsTableEntry* found = 0;
        if (entries)
        {
            RefAnimSoundsTableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.iBits == key.iBits)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    __forceinline bool RemoveAt(const TESObjectREFRHandle& key, BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount>& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.iBits, 0);
        struct OutFunctor { BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount>* outValue; };
        OutFunctor outFunctor;
        outFunctor.outValue = &value;
        return FUN_14016da90(this, entries, hash, &key, &outFunctor);
    }

    unsigned char unknown000[4];
    unsigned int capacity;
    unsigned char unknown008[8];
    RefAnimSoundsTableEntry* sentinel;
    unsigned char unknown018[8];
    RefAnimSoundsTableEntry* entries;
};

BGSSoundDescriptorForm* GetDescriptorForTag(TESObjectREFR& owner, const BSFixedString& tag);
void PlayAnimSound(TESObjectREFR& owner, const BSFixedString& soundName, const BSFixedString& nodeName, NiAVObject& node, BGSSoundDescriptorForm& descriptor, bool formal);

}

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() { Clear(); }
    void Clear()
    {
        if (data)
        {
            unsigned int n = size;
            T* item = static_cast<T*>(data);
            for (unsigned int i = 0; i < n; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
    void Add(T&& value)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(std::move(value));
    }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

struct BGSAnimSoundEvent {
    unsigned char unknown000[8];
    BSFixedString tag;
    unsigned char unknown010[8];
    BSFixedString soundName;
    TESObjectREFRHandle hOwner;
    unsigned char unknown024[4];
};

extern "C" BSFixedString DAT_1458d4430;
extern "C" BSFixedString DAT_1458d4438;
extern "C" BSFixedString DAT_1458d4440;
extern "C" BSFixedString DAT_1458d4448;
extern "C" BSFixedString DAT_1458d4450;
extern "C" BSSpinLock DAT_1458d4428;
extern "C" TESObjectREFR* DAT_1459d6fd0;
extern "C" RefAnimSoundsTable DAT_1436d7f98;
extern "C" char DAT_142c4bb84[];

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool formal1, bool formal2);
};

namespace TESAudio {
    bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& owner, const NiPoint3* point);
}

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };


template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle, NiPointer<T>& smartPointer)
{
    if (handle.iBits != 0)
    {
        unsigned int index = handle.iBits & 0x1fffff;
        unsigned int age = handle.iBits & 0x3e00000;
        HandleEntry* entry = &DAT_1438cd030[index];
        T* object = entry->object ? static_cast<T*>(entry->object) : static_cast<T*>(0);
        smartPointer = object;
        if (((entry->flags & 0x4000000) == 0) || ((entry->flags & 0x3e00000) != age) || ((static_cast<T*>(smartPointer)->GetRefCount() >> 11) != index))
            smartPointer = static_cast<T*>(0);
    }
    else
    {
        smartPointer = static_cast<T*>(0);
    }
    return static_cast<T*>(smartPointer) != 0;
}

namespace BGSAnimSoundStateManager {

BSEventNotifyControl ProcessEvent(const BGSAnimSoundEvent& arEvtC)
{
    AutoMemContext memContext(MC_ANIM_SOUND, false, __FILE__, __LINE__);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spownerRef(arEvtC.hOwner);
    if (spownerRef.ptr)
    {
        NiAVObject* node = spownerRef.ptr->Get3D();
        if (node && (arEvtC.tag.pData == DAT_1458d4430.pData || arEvtC.tag.pData == DAT_1458d4438.pData))
        {
            BSFixedString nodeName;
            BGSSoundDescriptorForm* descriptor = 0;
            if (arEvtC.tag.pData == DAT_1458d4430.pData)
            {
                descriptor = GetDescriptorForTag(*spownerRef.ptr, arEvtC.soundName);
            }
            else
            {
                BSScrapArray<BSFixedString> splitResults;
                splitResults.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&splitResults), 2, sizeof(BSFixedString));
                const char* soundText = arEvtC.soundName.QString();
                unsigned int textLength = static_cast<unsigned int>(strlen(soundText)) + 1;
                {
                    MemoryManager::AutoScrapBuffer buffer(textLength, 8);
                    char* pBuf = static_cast<char*>(buffer.pPtr);
                    strcpy_s(pBuf, textLength, soundText);
                    splitResults.Clear();
                    char* context = 0;
                    char* token = strtok_s(pBuf, DAT_142c4bb84, &context);
                    while (token)
                    {
                        splitResults.Add(BSFixedString(token));
                        token = strtok_s(0, DAT_142c4bb84, &context);
                    }
                }
                if (splitResults.size >= 2)
                {
                    descriptor = GetDescriptorForTag(*spownerRef.ptr, splitResults[0]);
                    node = BSUtilities::GetObjectByName(node, splitResults[1], true, true);
                    nodeName = splitResults[1];
                }
            }
            if (descriptor && node && TESAudio::SoundDistanceTest(*descriptor, *spownerRef.ptr, &node->unknown0a0))
            {
                DAT_1458d4428.Lock(0);
                if (FUN_1403f4d70(spownerRef.ptr))
                    PlayAnimSound(*spownerRef.ptr, arEvtC.soundName, nodeName, *node, *descriptor, spownerRef.ptr == DAT_1459d6fd0);
                if (FUN_1404bf080(descriptor))
                    spownerRef.ptr->AddAnimSound(arEvtC.soundName, nodeName, descriptor->unknown014);
                DAT_1458d4428.Unlock();
            }
        }
        else if (arEvtC.tag.pData == DAT_1458d4440.pData)
        {
            DAT_1458d4428.Lock(0);
            {
                BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount> spentry;
                BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> sprefSounds;
                if (DAT_1436d7f98.GetAt(spownerRef.ptr->GetHandle(), sprefSounds))
                {
                    if (sprefSounds.ptr->table.RemoveAt(arEvtC.soundName, spentry))
                    {
                        if (spentry.ptr->unknown025)
                            spownerRef.ptr->RemoveAnimSound(arEvtC.soundName);
                        FUN_141ac8110(&spentry.ptr->soundHandle);
                    }
                }
            }
            DAT_1458d4428.Unlock();
        }
        else if (arEvtC.tag.pData == DAT_1458d4448.pData)
        {
            DAT_1458d4428.Lock(0);
            {
                BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount> spentry;
                BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> sprefSounds;
                if (DAT_1436d7f98.GetAt(spownerRef.ptr->GetHandle(), sprefSounds))
                {
                    if (sprefSounds.ptr->table.RemoveAt(arEvtC.soundName, spentry))
                    {
                        if (spentry.ptr->unknown025)
                            spownerRef.ptr->RemoveAnimSound(arEvtC.soundName);
                        spentry.ptr->soundHandle.Release(true);
                    }
                }
            }
            DAT_1458d4428.Unlock();
        }
        else if (arEvtC.tag.pData == DAT_1458d4450.pData)
        {
            DAT_1458d4428.Lock(0);
            {
                BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> sprefSounds;
                if (DAT_1436d7f98.RemoveAt(spownerRef.ptr->GetHandle(), sprefSounds))
                    sprefSounds.ptr->StopAllSounds();
            }
            DAT_1458d4428.Unlock();
        }
    }

    return BSEventNotifyControl_Continue;
}

}
}   // namespace f4m_14016c210
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
