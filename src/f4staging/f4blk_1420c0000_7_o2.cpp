// src/f4staging/f4blk_1420c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x1420c7060
namespace f4m_1420c7060 {
struct MemoryManager_1420ce500;

extern MemoryManager_1420ce500* DAT_146577eb0;

void FUN_1420cbcc0(void* array, void* element, uint64_t unused);
void FUN_142936d6e(void* dest, const void* src, size_t size);

struct PtrArray_1420c7060
{
    void** data;
    uint64_t size;
};

void FUN_1420c7060(PtrArray_1420c7060* array, uint64_t index)
{
    if (array->size == 1)
    {
        FUN_1420cbcc0(array, array, 0);
        return;
    }

    void* item = array->data[index];
    if (item != 0)
    {
        if (--*(int*)item == 0)
        {
            void* manager = (*reinterpret_cast<void**>(&DAT_146577eb0));
            void** vtable = *(void***)manager;
            ((void (*)(void*, void*))vtable[12])(manager, item);
        }
    }

    FUN_142936d6e(&array->data[index], &array->data[index + 1], (array->size - index - 1) * 8);
    --array->size;
}
}   // namespace f4m_1420c7060

// @f4 0x1420c7240
namespace f4m_1420c7240 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t n);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VMAppDomain;

template <class T> struct SPtr {
    T* pObject;
};

struct GASRefCountBase {
    char pad[0x20];
    unsigned refCount;
};

void FUN_1420c6790(void* obj);
void FUN_1420cbb20(void* array, const void* newSize, unsigned long long size);

struct DomainArray {
    SPtr<VMAppDomain>* Data;
    unsigned long long Size;
    void RemoveAt(unsigned long long i)
    {
        unsigned long long* slot = (unsigned long long*)&Data[i];
        unsigned long long v = *slot;
        if (v) {
            if (v & 1) {
                *slot = v - 1;
            } else {
                GASRefCountBase* rc = (GASRefCountBase*)v;
                if (rc->refCount & 0x3FFFFF) {
                    rc->refCount--;
                    FUN_1420c6790(rc);
                }
            }
        }
        FUN_142936d6e(&Data[i], &Data[i + 1], (Size - i - 1) * 8);
        Size--;
    }
};

class VMAppDomain {
public:
    bool RemoveChild(VMAppDomain& childDomain);

    char base[0x28];
    VMAppDomain* ParentDomain;
    char classTraitsSet[0x10];
    DomainArray ChildDomains;
};

// src: PC_PDB_2019 0x1420c7240
bool VMAppDomain::RemoveChild(VMAppDomain& childDomain)
{
    for (unsigned long long i = 0; i < ChildDomains.Size; i++) {
        VMAppDomain* child = ChildDomains.Data[i].pObject;
        if (child == &childDomain) {
            if (ChildDomains.Size == 1) {
                FUN_1420cbb20(&ChildDomains, &ChildDomains, 0);
            } else {
                ChildDomains.RemoveAt(i);
            }
            return true;
        }
        if (child->RemoveChild(childDomain))
            return true;
    }
    return false;
}

} } }
}   // namespace f4m_1420c7240

// @f4 0x1420c7320
namespace f4m_1420c7320 {
namespace Scaleform
{
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

private:
    mutable int RefCount;
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
    mutable WeakPtrProxy* pWeakProxy;
};

namespace Render
{
class TreeNode;
class TreeContainer;
class Cxform;
class FilterSet;
template <class T> class Matrix2x4;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Rect;
template <class T> class Point;
enum BlendMode : int;
}

namespace GFx
{
class AvmDisplayObjContainerBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmTextFieldBase;
class CharacterDef;
class CharacterHandle;
class DisplayObject;
class DisplayObjectBase;
class DrawingContext;
class EventId;
class FontManager;
class InteractiveObject;
class MovieDefImpl;
class MovieDefRootNode;
class ResourceId;

class MovieImpl
{
public:
    void RemoveTopmostLevelCharacter(DisplayObjectBase* child);
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();

    // src: reasoned from the movie-root access
    int AVMVersion;
    MovieImpl* pMovieImpl;
};

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual bool OnEvent(const EventId&);
    virtual bool OnKeyEvent(const EventId&, unsigned char*);
    virtual bool HasEventHandler(const EventId&) const;
    virtual bool DetachChild(DisplayObjectBase*);
    virtual void ForceShutdown();
    virtual const char* GetDefaultASClassName() const;
    virtual unsigned int CreateASInstance(bool);
    virtual void OnAdded(bool);
    virtual void OnRemoved(bool);
};

// src: PC_PDB_2019 0x1420c7320
class DisplayObjectBase : public RefCountWeakSupportImpl
{
public:
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual FontManager* GetFontManager() const;
    virtual CharacterDef* GetCharacterDef() const;
    virtual unsigned int GetVersion() const;
    virtual bool OnEvent(const EventId&);
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading();
    virtual void AdvanceFrame(bool, float);
    virtual void Restart();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual void UpdateTransform3D();
    virtual void UpdateViewAndPerspective();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void SetX(double);
    virtual void SetY(double);
    virtual void SetZ(double);
    virtual void SetXScale(double);
    virtual void SetYScale(double);
    virtual void SetZScale(double);
    virtual void SetRotation(double);
    virtual void SetXRotation(double);
    virtual void SetYRotation(double);
    virtual void SetWidth(double);
    virtual void SetHeight(double);
    virtual void SetAlpha(double);
    virtual void SetCxform(const Render::Cxform&);
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void SetRatio(float);
    virtual float GetRatio() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual void SetFilters(const Render::FilterSet*);
    virtual void SetCacheAsBitmap(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual bool Has3D();
    virtual Render::TreeContainer* GetRenderContainer();
    virtual void SetScrollRect(const Render::Rect<double>*);
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>&) const;
    virtual Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>&) const;
    virtual bool PointTestLocal(const Render::Point<float>&, unsigned char) const;
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual Render::Rect<float> GetScale9Grid() const;
    virtual void PropagateScale9GridExists();
    virtual InteractiveObject* GetTopParent(bool) const;
    virtual bool GetAcceptAnimMoves() const;
    virtual void SetAcceptAnimMoves(bool);

    AvmDisplayObjBase* GetAvmObj()
    {
        // src: PC_PDB_2019 0x1420c7320
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint32_t*>(this) + AvmObjOffset);
    }

    bool IsTopmostLevelFlagSet() const
    {
        return (Flags / 32768u) % 2u == 1u;
    }

    bool IsInteractiveObject() const
    {
        return (static_cast<unsigned char>(Flags) / 128u) % 2u == 1u;
    }

    bool IsDisplayObject() const
    {
        return (Flags / 256u) % 2u == 1u;
    }

    // src: reasoned from the display-object flags
    struct CharacterFlags
    {
        unsigned short : 7;
        unsigned short Interactive : 1;
        unsigned short DisplayObject : 1;
        unsigned short : 6;
        unsigned short TopmostLevel : 1;
    };

    class LogBase
    {
    public:
        virtual void LogMessage();
    };

    LogBase Log;
    ASMovieRootBase* pASRoot;
    unsigned int Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX;
    float LastHitTestY;
    Render::TreeNode* pRenNode;
    struct GeomDataType* pGeomData;
    struct PerspectiveDataType* pPerspectiveData;
    struct IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    union
    {
        unsigned short Flags;
        CharacterFlags Character;
    };
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase
{
public:
    void SetMask(DisplayObject* mask);

    // src: reasoned from timeline detach and mask handling
    enum { TimelineObject = 1 };
    CharacterHandle* pNameHandle;
    DisplayObject* pMaskCharacter;
    struct ScrollRectInfo* pScrollRect;
    unsigned short Flags;
};

class InteractiveObject : public DisplayObject
{
public:
    bool IsInPlayList() const;

    // src: reasoned from the play lists and focus handling
    InteractiveObject* pPlayPrev;
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrevOpt;
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pNextUnloaded;
    void (*pDisplayCallback)(void*);
    void* pDisplayCallbackUserData;
    unsigned int Flags;
    unsigned short FocusGroupMask;
    unsigned short RollOverCount;
};

class DisplayList
{
public:
    void RemoveEntryAtIndex(DisplayObjectBase* owner, size_t index);

    // src: reasoned from lookup and removal of display list entries
    struct DisplayEntry
    {
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    enum { DepthMappingsInvalid = 3 };
    DisplayEntry* Entries;
    size_t Size;
    size_t Capacity;
    DisplayObject* pCachedChar;
    void* pDepthToIndexMap;
    unsigned short ModId;
    unsigned char Flags;
};

class DisplayObjContainer : public InteractiveObject
{
public:
    MovieDefRootNode* pRootNode; // src: reasoned from AssignRootNode
    DisplayList mDisplayList;
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3
{
class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    void OnDetachFromTimeline();

    // src: reasoned from the display object and its script binding
    void* pAS3Obj;
    void* pAppDomain;
    DisplayObject* pDispObj;
    const char* pClassName;
    void* pClass;
    unsigned int Flags;
};

class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    void MoveBranchInPlayList();

    unsigned int MouseOverCnt; // src: reasoned from DecrementMouseOverCnt
};

// src: PC_PDB_2019 0x1420c7320
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    DisplayObjectBase* RemoveChildAt(unsigned int index);
};

DisplayObjectBase* AvmDisplayObjContainer::RemoveChildAt(unsigned int index)
{
    if (index >= static_cast<unsigned int>(static_cast<DisplayObjContainer*>(pDispObj)->mDisplayList.Size))
        return nullptr;

    DisplayList& displayList = static_cast<DisplayObjContainer*>(pDispObj)->mDisplayList;
    DisplayObjectBase* child = displayList.Entries[index].pCharacter;
    if (child)
        child->AddRef();

    if (static_cast<unsigned char>(child->Flags >> 8) & 1)
        static_cast<DisplayObject*>(child)->SetMask(nullptr);

    if (child->IsTopmostLevelFlagSet())
        pDispObj->pASRoot->pMovieImpl->RemoveTopmostLevelCharacter(child);

    displayList.RemoveEntryAtIndex(pDispObj, index);
    displayList.Flags |= DisplayList::DepthMappingsInvalid;

    const unsigned short flags = child->Flags;
    const bool isInteractive = (flags / 128u) % 2u == 1u;
    const bool isDisplayObject = (flags / 256u) % 2u == 1u;
    InteractiveObject* interactive = isInteractive ? static_cast<InteractiveObject*>(child) : nullptr;
    DisplayObject* display = isDisplayObject ? static_cast<DisplayObject*>(child) : nullptr;
    AvmDisplayObjBase* avmDisplay;
    if (!display)
        avmDisplay = nullptr;
    else
        avmDisplay = display->GetAvmObj();
    avmDisplay->OnRemoved(false);
    child->pParent = nullptr;

    if (interactive && interactive->IsInPlayList())
        static_cast<AvmInteractiveObj*>(interactive->GetAvmObj()->ToAvmInteractiveObjBase())->MoveBranchInPlayList();

    DisplayObject* displayChild = static_cast<DisplayObject*>(child);
    if (static_cast<unsigned char>(displayChild->Flags) & DisplayObject::TimelineObject)
    {
        displayChild->Flags &= static_cast<unsigned short>(~DisplayObject::TimelineObject);
        displayChild->SetAcceptAnimMoves(false);
        child->CreateFrame = 0;
        AvmDisplayObj* avmChild = static_cast<AvmDisplayObj*>(child->GetAvmObj());
        child->Depth = -1;
        avmChild->OnDetachFromTimeline();
    }

    child->Release();
    return child;
}
}
}
}
}   // namespace f4m_1420c7320

// @f4 0x1420c74a0
namespace f4m_1420c74a0 {
extern void FUN_1420c7990(uint64_t, uint64_t);

void FUN_1420c74a0(int64_t argument1,uint64_t argument2)
{

  FUN_1420c7990((uint64_t)(argument1 + 0x30), (uint64_t)(&argument2));
  return;
}
}   // namespace f4m_1420c74a0

// @f4 0x1420c74c0
namespace f4m_1420c74c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1420c7990(void*, void*);

void FUN_1420c74c0(Object* apArg1, void* apArg2)
{
    void* tmp;
    Object2* value = apArg1->m30;
    tmp = apArg2;
    FUN_1420c7990(&value->m30, &tmp);
}
}   // namespace f4m_1420c74c0

// @f4 0x1420c74e0
namespace f4m_1420c74e0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420c74e0() {
}
}   // namespace f4m_1420c74e0

// @f4 0x1420c74f0
namespace f4m_1420c74f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Impl {

class SparseArray
{
public:
    uint32_t count000;
    void CutMultipleAt(uint64_t start, uint64_t end, SparseArray * output);
};

}
}

namespace Value {

struct ObjectData
{
    uint8_t unknown000[0x40];
    AS3::Impl::SparseArray array040;
};

class ObjectInterface
{
public:
    bool FUN_1420c74f0(void * object, unsigned int index, int count);
};

bool ObjectInterface::FUN_1420c74f0(void * object, unsigned int index, int count)
{
    ObjectData * data = (ObjectData *)object;
    AS3::Impl::SparseArray * array = &data->array040;
    uint32_t length = array->count000;
    if (index >= length)
        return false;
    uint32_t limit;
    if (count < 0)
        limit = length - index;
    else
        limit = (uint32_t)count;
    uint32_t remaining = length - index;
    if (remaining < limit)
        limit = remaining;
    array->CutMultipleAt(index, limit, nullptr);
    return true;
}

}
}
}
}   // namespace f4m_1420c74f0

// @f4 0x1420c7540
namespace f4m_1420c7540 {
// src: PC_PDB_2019 0x1420c7540
// Finds the accelerometer in the movie's list and clears the slot it found.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl_sensors
				{
					class Accelerometer
					{
					};
				}
			}

			class MovieRoot
			{
			public:
				void RemoveFromAccelerometers(Instances::fl_sensors::Accelerometer* pAccelerometer);

			private:
				struct AccelerometerArray
				{
					Instances::fl_sensors::Accelerometer** pData;   // 0x0
					unsigned __int64 Size;                          // 0x8
					unsigned __int64 Capacity;                      // 0x10

					unsigned __int64 Find(Instances::fl_sensors::Accelerometer* pItem, unsigned __int64 uiSize) const
					{
						for (unsigned __int64 i = 0; i < uiSize; i++)
						{
							if (pData[i] == pItem)
								return i;
						}

						return (unsigned __int64)-1;
					}
				};

				unsigned char m_unk0[0x478];            // 0x0
				AccelerometerArray* m_pAccelerometers;  // 0x478
			};

			void MovieRoot::RemoveFromAccelerometers(Instances::fl_sensors::Accelerometer* pAccelerometer)
			{
				if (m_pAccelerometers)
				{
					unsigned __int64 size = m_pAccelerometers->Size;
					unsigned __int64 idx = m_pAccelerometers->Find(pAccelerometer, size);

					if (idx != (unsigned __int64)-1)
						m_pAccelerometers->pData[idx] = 0;
				}
			}
		}
	}
}
}   // namespace f4m_1420c7540

// @f4 0x1420c7590
namespace f4m_1420c7590 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};

extern __int64 DAT_146577eb0;
__int64 FUN_14209b6e0(__int64, __int64, __int64, __int64);

void FUN_1420c7590(__int64 obj, int value, __int64 value2)
{
    __int64 ptr;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 ptr2;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value11;
    __int64 ptr6;
    __int64 ptr7;
    __int64 ptr8;
    ptr = *(__int64*)obj;
    if (ptr != 0) {
        value3 = *(__int64*)((char*)ptr + 8);
        value4 = value & value3;
        value5 = ptr + 16;
        value6 = value4;
        value7 = value4;
        ptr2 = value5 + (value6 << 5);
        if (*(__int64*)ptr2 != -2) {
            if ((*(int*)((char*)ptr2 + 8) & value3) == value4) {
                again:
                value8 = *(int*)((char*)ptr2 + 8);
                if ((value8 & value3) == value4) {
                    if ((unsigned int)value8 == value) goto done;
                }
                value7 = *(__int64*)ptr2;
                if (value7 == -1) goto done2;
                ptr2 = ptr + 16 + (value7 << 5);
                goto again;
                done:
                if (value7 >= 0) {
                    value9 = ptr + 24;
                    value10 = value7 << 5;
                    ptr3 = value9 + value10;
                    if (ptr3 != 0) {
                        ptr4 = ptr3 + 8;
                        if (ptr4 != 0) {
                            ptr5 = *(__int64*)ptr4;
                            value11 = FUN_14209b6e0(obj, ptr5, value2, value10);
                            if (value11 != -1) {
                                ptr6 = *(__int64*)ptr5;
                                ptr7 = *(__int64*)((char*)ptr6 + value11 * 8);
                                ptr8 = ptr6 + (value11 << 3);
                                if (ptr7 != 0) {
                                    *(int*)ptr7 -= 1;
                                    if (*(int*)ptr7 == 0) {
                                        ((VObject*)DAT_146577eb0)->Unk_0C(ptr7);
                                    }
                                }
                                *(__int64*)ptr8 = 0;
                            }
                        }
                    }
                }
            }
        }
        done2:;
    }
}
}   // namespace f4m_1420c7590

// @f4 0x1420c77c0
namespace f4m_1420c77c0 {
// src: PC_PDB_2019 0x1420c77c0 (Scaleform::GFx::AS3::MovieRoot::RemoveLoadedMovieDef, Scaleform/GFx/AS3/AS3_All.cpp)
// Drops one use of a loaded movie definition; the entry is removed once nothing uses it.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T, int SID>
struct AllocatorLH {
};

// src: Scaleform SDK (IdentityHash)
template <class C>
class IdentityHash {
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeAltHashF {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    template <class K>
    bool operator==(const K& src) const { return First == src; }

    C First;
    U Second;
};

// src: Scaleform SDK (HashsetNodeEntry)
template <class C, class HashF>
class HashsetNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value.First) & maskValue; }

    SPInt NextInChain;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue)
    {
        UPInt index = hashValue;
        Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    template <class K>
    SPInt findIndexAlt(const K& key)
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    C* GetAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    template <class K>
    void RemoveAlt(const K& key);

    TableType* pTable;
};

// src: Scaleform SDK (HashIdentityLH, reduced to the container)
template <class C, class U, int SID, class HashF>
class HashIdentityLH {
public:
    typedef HashNode<C, U, HashF> NodeType;
    typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, AllocatorLH<C, SID>,
                        HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > Container;

    U* Get(const C& key)
    {
        NodeType* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }

    void Remove(const C& key) { mHash.RemoveAlt(key); }

    Container mHash;
};

namespace GFx {

class MovieDefImpl;

namespace AS3 {

class MovieRoot {
public:
    struct LoadedMovieDefInfo {
        void* pLoaderInfo;
        int UseCnt;
    };

    bool RemoveLoadedMovieDef(MovieDefImpl* defImpl);

    char Pad[0x468];
    HashIdentityLH<MovieDefImpl*, LoadedMovieDefInfo, 2, IdentityHash<MovieDefImpl*> > LoadedMovieDefs;
};

bool MovieRoot::RemoveLoadedMovieDef(MovieDefImpl* defImpl)
{
    LoadedMovieDefInfo* pdefInfo = LoadedMovieDefs.Get(defImpl);
    if (pdefInfo && --pdefInfo->UseCnt == 0)
    {
        LoadedMovieDefs.Remove(defImpl);
        return true;
    }
    return false;
}

}
}
}
}   // namespace f4m_1420c77c0

// @f4 0x1420c78d0
namespace f4m_1420c78d0 {
// memmove import thunk (unnamed in the symbol map)
extern "C" void* FUN_142936d6e(void* dest, const void* src, unsigned __int64 count);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* DAT_146577eb0;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template <class T, int SID>
    struct AllocatorLH_POD
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
        static void Construct(T* p, const T& src) { *p = src; }
        static bool IsMovable() { return true; }
        static void Destruct(T*) {}
        static void DestructArray(T*, UPInt) {}
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                FUN_142936d6e(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class VMAbcFile;

            class VM
            {
            public:
                virtual ~VM();

                bool RemoveVMAbcFileWeak(VMAbcFile* f);

                bool Initialized;
                bool InDestructor;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                void* unkA8;
                void* unkB0;
                void* unkB8;
                void* unkC0;
                void* unkC8;
                void* unkD0;
                void* unkD8;
                void* unkE0;
                void* unkE8;
                void* unkF0;
                void* unkF8;
                void* unk100;
                void* unk108;
                void* unk110;
                void* unk118;
                void* unk120;
                void* unk128;
                void* unk130;
                void* unk138;
                void* unk140;
                void* unk148;
                void* unk150;
                void* unk158;
                void* unk160;
                void* unk168;
                void* unk170;
                void* unk178;
                void* unk180;
                void* unk188;
                void* unk190;
                void* unk198;
                void* unk1A0;
                void* unk1A8;
                void* unk1B0;
                void* unk1B8;
                void* unk1C0;
                void* unk1C8;
                void* unk1D0;
                void* unk1D8;
                void* unk1E0;
                void* unk1E8;
                void* unk1F0;
                void* unk1F8;
                void* unk200;
                void* unk208;
                void* unk210;
                void* unk218;
                void* unk220;
                void* unk228;
                void* unk230;
                void* unk238;
                void* unk240;
                void* unk248;
                void* unk250;
                void* unk258;
                void* unk260;
                void* unk268;
                void* unk270;
                void* unk278;
                void* unk280;
                void* unk288;
                void* unk290;
                void* unk298;
                void* unk2A0;
                void* unk2A8;
                void* unk2B0;
                ArrayLH_POD<VMAbcFile*, 329> VMAbcFilesWeak;
            };

            // src: PC_PDB_2019 0x1420c78d0
            bool VM::RemoveVMAbcFileWeak(VMAbcFile* f)
            {
                if (!InDestructor)
                {
                    for (UPInt i = 0; i < VMAbcFilesWeak.GetSize(); ++i)
                    {
                        if (VMAbcFilesWeak[i] == f)
                        {
                            VMAbcFilesWeak.RemoveAt(i);
                            return true;
                        }
                    }
                }
                return false;
            }
        }
    }
}
}   // namespace f4m_1420c78d0

// @f4 0x1420c7990
namespace f4m_1420c7990 {
// src: PC_PDB_2019 0x1420c7990 (Scaleform/GFx/AS3/AS3_All.cpp)
// MultinameHash<T>::RemoveValue: walk the entries and remove the first one whose value is v.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode
{
    C First;
    U Second;

    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};

// src: Scaleform SDK (AllocatorDH)
template <class T, int SID>
struct AllocatorDH
{
};

// src: Scaleform SDK (HashsetCachedNodeEntry)
template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    struct ConstIterator
    {
        ConstIterator(const SelfType* h, SPInt i) : pHash(h), Index(i) {}

        const C* operator->() const { return &pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }

        const SelfType* pHash;
        SPInt Index;
    };

    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }

    template <class K>
    void RemoveAlt(const K& key);

    TableType* pTable;
};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }

// src: PC_PDB_2019 (MultinameHash)
template <class T, int SID>
class MultinameHash
{
public:
    struct Key
    {
        const Instances::fl::Namespace* Ns;
        const void* Name;

        struct HashFunctor
        {
        };
    };

    typedef HashNode<Key, T, typename Key::HashFunctor> NodeType;
    typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, AllocatorDH<NodeType, SID>,
                        HashsetCachedNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

    void RemoveValue(const T& v);

    ContainerType Entries;
};

template <class T, int SID>
void MultinameHash<T, SID>::RemoveValue(const T& v)
{
    typename ContainerType::ConstIterator it = Entries.Begin();
    for (; !it.IsEnd(); ++it)
    {
        if (it->Second == v)
        {
            Entries.RemoveAlt(it->First);
            return;
        }
    }
}

template class MultinameHash<ClassTraits::Traits*, 329>;

}
}
}
}   // namespace f4m_1420c7990

// @f4 0x1420c7c80
namespace f4m_1420c7c80 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};


	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1420c7c80
	template <>
	void ArrayDataBase<unsigned char, AllocatorGH<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<unsigned char, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (unsigned char*)AllocatorGH<unsigned char, 2>::Realloc(Data, newCapacity);
			else
				Data = (unsigned char*)AllocatorGH<unsigned char, 2>::Alloc(pheapAddr, newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1420c7c80

// @f4 0x1420c7d20
namespace f4m_1420c7d20 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1420c7d20
template <>
void ArrayDataBase<unsigned char, AllocatorGH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH_POD<unsigned char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c7d20

// @f4 0x1420c7e60
namespace f4m_1420c7e60 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Accelerometer; }}}}}
namespace Scaleform {

// src: PC_PDB_2019 0x1420c7e60
template void ArrayDataBase<GFx::AS3::Instances::fl_sensors::Accelerometer*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Accelerometer*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1420c7e60

// @f4 0x1420c7f00
namespace f4m_1420c7f00 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_external {
class ExtensionContext;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c7f00
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*, AllocatorLH<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c7f00

// @f4 0x1420c7fa0
namespace f4m_1420c7fa0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_sensors {
class Geolocation;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c7fa0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*, AllocatorLH<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c7fa0
