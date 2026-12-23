// src/f4staging/f4blk_1423f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423f04c0
namespace f4m_1423f04c0 {
struct Item_1423f04c0
{
    char pad00[0x44];
    uint16_t refCount;                // 0x44
};

struct ItemArray_1423f04c0
{
    Item_1423f04c0** data;            // 0x00
    int size;                         // 0x08
};

struct Result_1423f04c0
{
    ItemArray_1423f04c0* array;       // 0x00
    int64_t index;                    // 0x08
};

struct Inner_1423f04c0
{
    char pad00[0x10];
    void* context;                    // 0x10
    char pad18[0x14b - 0x18];
    uint8_t flags;                    // 0x14b
};

struct Middle_1423f04c0
{
    char pad00[0x10];
    Inner_1423f04c0* inner;           // 0x10
};

struct Owner_1423f04c0
{
    char pad00[0x18];
    Middle_1423f04c0* middle;         // 0x18
};

class Base_1423f04c0
{
public:
    virtual void Dummy0();
    virtual void* GetKey();
    char pad08[0x18 - 0x8];
    Middle_1423f04c0* middle;         // 0x18

    void FUN_1423f04c0();
};

void FUN_14227ca50(void* context, Result_1423f04c0* out, void* key, int flag);

void Base_1423f04c0::FUN_1423f04c0()
{
    Result_1423f04c0 result;
    void* key = GetKey();
    Inner_1423f04c0* inner = middle->inner;
    FUN_14227ca50(inner->context, &result, key, 0);
    if (result.array && result.index >= 0 && result.index < result.array->size)
    {
        Item_1423f04c0* item = result.array->data[result.index];
        if (item)
        {
            ++item->refCount;
            middle->inner->flags |= 1;
        }
    }
}
}   // namespace f4m_1423f04c0

// @f4 0x1423f0540
namespace f4m_1423f0540 {
extern "C" void FUN_14210ebf0(void* self);
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_1423f04c0(void* self);

struct Cls_1423f0540 {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void FUN_1423f0540(Cls_1423f0540* self)
{
    void* p = self->ptr28;
    if (p != nullptr) {
        FUN_14210ebf0(p);
        void* q = self->ptr28;
        if (q != nullptr) {
            FUN_14210ec90(q);
        }
        self->ptr28 = nullptr;
        FUN_1423f04c0(q);
        if (q != nullptr) {
            FUN_14210ec90(q);
        }
    }
}
}   // namespace f4m_1423f0540

// @f4 0x1423f05a0
namespace f4m_1423f05a0 {
// src: Scaleform GFx 4.3.28, Kernel/SF_Range.h, RangeDataArray<T,Array>::Iterator::Remove (ArrayLH::RemoveAt inline)
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

extern "C" void* memmove(void* dst, const void* src, UPInt n);

struct RangeDataStub
{
    void* pData;
    UPInt Length;
    SPInt Index;
};

class ArrayLHStub;
void FUN_1423f0810(ArrayLHStub* array, int mode);

class ArrayLHStub
{
public:
    RangeDataStub* pData;
    UPInt Size;
    UPInt GetSize() const { return Size; }

    void RemoveAt(UPInt index)
    {
        UPInt count = Size;
        if (count == 1)
        {
            FUN_1423f0810(this, 0);
            return;
        }
        memmove(pData + index, pData + index + 1, (count - index - 1) * sizeof(RangeDataStub));
        --Size;
    }
};

class RangeDataArrayStub
{
public:
    class Iterator
    {
    public:
        RangeDataArrayStub* pArray;
        SPInt Index;
        void Remove();
    };

    UPInt Count() const { return Ranges.GetSize(); }

    ArrayLHStub Ranges;
};

void RangeDataArrayStub::Iterator::Remove()
{
    if (Index >= 0 && UPInt(Index) < pArray->Count())
        pArray->Ranges.RemoveAt(Index);
}
} // Scaleform
}   // namespace f4m_1423f05a0

// @f4 0x1423f0610
namespace f4m_1423f0610 {
extern "C" void* FUN_142936d6e(void* dest, const void* src, size_t count);
extern "C" void FUN_1423f0810(void* self, uint64_t index);

struct Cls_1423f0610 {
    void* data;
    uint64_t size;
};

extern "C" void FUN_1423f0610(Cls_1423f0610* self, uint64_t index)
{
    uint64_t count = self->size;
    if (count == 1) {
        FUN_1423f0810(self, 0);
        return;
    }
    uint8_t* base = static_cast<uint8_t*>(self->data);
    uint64_t remaining = count - index - 1;
    uint8_t* dest = base + (index + index * 2) * 8;
    FUN_142936d6e(dest, dest + 0x18, remaining * 0x18);
    --self->size;
}
}   // namespace f4m_1423f0610

// @f4 0x1423f0660
namespace f4m_1423f0660 {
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
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T> struct RangeData { char data[24]; };

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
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

	// src: PC_PDB_2019 0x1423f0660
	template <>
	void ArrayDataBase<RangeData<void*>, AllocatorLH<RangeData<void*>, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<RangeData<void*>, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (RangeData<void*>*)Alloc::Realloc(Data, sizeof(RangeData<void*>) * capacity);
			else
				Data = (RangeData<void*>*)Alloc::Alloc(pheapAddr, sizeof(RangeData<void*>) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1423f0660

// @f4 0x1423f0700
namespace f4m_1423f0700 {
extern "C" void* DAT_146577eb0;

struct Cls_1423f0700 {
    void* ptr;
    uint8_t flag;
};

struct RefCounted_1423f0700 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1423f0700(Cls_1423f0700* self, void* value, bool owned)
{
    void* old = self->ptr;
    if (old != value) {
        if (old != nullptr && self->flag != 0) {
            self->flag = 0;
            RefCounted_1423f0700* rc = reinterpret_cast<RefCounted_1423f0700*>(
                reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(old) + 0x18)) & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(DAT_146577eb0);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(DAT_146577eb0, rc);
            }
            void** vtbl2 = *reinterpret_cast<void***>(DAT_146577eb0);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(DAT_146577eb0, *reinterpret_cast<void**>(old));
            void** vtbl3 = *reinterpret_cast<void***>(DAT_146577eb0);
            reinterpret_cast<void(*)(void*, void*)>(vtbl3[0xc])(DAT_146577eb0, old);
        }
        self->ptr = value;
    }
    if (value != nullptr && owned) {
        self->flag = 1;
    } else {
        self->flag = 0;
    }
}
}   // namespace f4m_1423f0700

// @f4 0x1423f07a0
namespace f4m_1423f07a0 {
struct StateObject_1423f07a0
{
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10();

    uint8_t unk08_pad[0x68];
    uint64_t unk70;
    uint8_t unk78_pad[0x28];
    uint16_t flags;
};

void FUN_1423f07a0(StateObject_1423f07a0* self, uint8_t allowFlag, uint8_t enableFlag)
{
    bool ready = self->unk10();
    if (!ready && allowFlag != 0)
    {
        self->flags |= 0x8;
    }
    else
    {
        self->flags &= 0xFFF7;
    }
    self->unk70 = 0;
    if (enableFlag != 0)
    {
        self->flags |= 0x10;
    }
}
}   // namespace f4m_1423f07a0

// @f4 0x1423f0810
namespace f4m_1423f0810 {
// Scaleform RangeData<void*> // src: PDB 1.10.155
struct RangeData
{
    __int64 Index;    // offset 0
    __int64 Length;   // offset 8
    void* Ptr;        // offset 0x10
};

// Scaleform ArrayData // src: PDB 1.10.155
struct ArrayData
{
    RangeData* Data;        // offset 0
    unsigned __int64 Size;  // offset 8
    unsigned __int64 Capacity; // offset 0x10
};

// Reserve callee // src: PDB 1.10.155
void FUN_1423f0660(ArrayData* pArrayData, ArrayData* pThis, unsigned __int64 newCapacity);

// Scaleform::ArrayData::Resize // src: PDB 1.10.155
void FUN_1423f0810(ArrayData* pThis, unsigned __int64 newSize)
{
    unsigned __int64 Size = pThis->Size;
    if (newSize < Size)
    {
        if (newSize >= pThis->Capacity >> 1)
        {
            goto skip_reserve;
        }
        FUN_1423f0660(pThis, pThis, newSize);
        goto skip_reserve;
    }
    if (newSize > pThis->Capacity)
    {
        unsigned __int64 v5 = newSize + (newSize >> 2);
        FUN_1423f0660(pThis, pThis, v5);
    }
skip_reserve:
    pThis->Size = newSize;
    if (newSize > Size)
    {
        RangeData* v6 = &pThis->Data[Size];
        for (__int64 i = newSize - Size; i != 0; --i)
        {
            if (v6 != nullptr)
            {
                v6->Index = 0;
                v6->Length = 0;
            }
            ++v6;
        }
    }
}
}   // namespace f4m_1423f0810

// @f4 0x1423f08a0
namespace f4m_1423f08a0 {
extern "C" void FUN_1423f0660(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_1423f08a0(void* alloc, size_t newSize);
};
void GArr::FUN_1423f08a0(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_1423f0660(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_1423f0660(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1423f08a0

// @f4 0x1423f0b30
namespace f4m_1423f0b30 {
namespace Scaleform {
namespace Render {
namespace Text {

class StyledText;

// src: PDB 1.10.155
struct GlyphEntry {
    unsigned int glyphIndex;
    unsigned short LenAndFontSize;
};

// src: PDB 1.10.155
class EditorKitBase {
public:
    virtual void ReleaseRef() = 0;
    virtual void AddDrawCursorInfo() = 0;
    virtual bool IsReadOnly() = 0;
    unsigned __int64 refCount;
};

class DocView;

// src: PDB 1.10.155
class DocumentListener {
public:
    virtual void ReleaseRef() = 0;
    virtual bool View_OnLineFormat() = 0;
    virtual bool View_PrepareBidiText() = 0;
    virtual void View_OnHScroll() = 0;
    virtual void View_OnVScroll() = 0;
    virtual void View_OnMaxScrollChanged() = 0;
    virtual void View_OnChanged() = 0;
    virtual unsigned int Editor_OnKey() = 0;
    virtual wchar_t Editor_OnCharacter() = 0;
    virtual void Editor_OnChanged() = 0;
    virtual void Editor_OnCursorMoved(void* editor) = 0;
};

// src: PDB 1.10.155
struct __declspec(align(16)) CachedCursorRect {
    float bounds[4];
    unsigned short FormatCounter;
    unsigned short reserved12;
    unsigned int reserved14;
    unsigned __int64 reserved18;
};

// src: PDB 1.10.155
class DocView {
public:
    void* vtable;
    unsigned __int64 refCount;
    StyledText* pDocument;
    void* reserved18;
    DocumentListener* pDocumentListener;
    void* reserved28;
    void* pImageSubstitutor;
    unsigned __int64 BeginSelection;
};

} // namespace Text
} // namespace Render
} // namespace Scaleform

namespace Scaleform {
namespace GFx {
namespace Text {

// src: PDB 1.10.155
class EditorKit : public Scaleform::Render::Text::EditorKitBase {
public:
    void SetCursorPos(unsigned __int64 pos, bool selectionAllowed); // src: PC_PDB_2019 0x1423f0b30

    Scaleform::Render::Text::DocView* pDocView;
    void* pClipboard;
    void* pKeyMap;
    void* pComposStr;
    void* pRestrict;
    unsigned __int64 reserved38;
    unsigned __int64 CursorPos;
    unsigned int CursorColor;
    int SelectPos;
    Scaleform::Render::Text::CachedCursorRect CursorRect;
    double CursorTimer;
    double LastAdvanceTime;
    float LastHorizCursorPos;
    unsigned char reserved84[0x1c];
    unsigned short Flags;
    unsigned char reservedA2[0x0e];
};

} // namespace Text
} // namespace GFx
} // namespace Scaleform

extern "C" {
unsigned __int64 FUN_14227c8d0(void* text);
const Scaleform::Render::Text::GlyphEntry* FUN_1423ee670(
    Scaleform::GFx::Text::EditorKit* kit, unsigned __int64 pos, unsigned __int64* textPos);
void FUN_14228d2c0(Scaleform::Render::Text::DocView* view, unsigned __int64 pos);
void FUN_14228d860(Scaleform::Render::Text::DocView* view, unsigned __int64 begin, unsigned __int64 end, bool extend);
bool FUN_1423f0920(Scaleform::GFx::Text::EditorKit* kit, unsigned __int64 pos, bool toCursor, bool force);
}

void Scaleform::GFx::Text::EditorKit::SetCursorPos(unsigned __int64 pos, bool selectionAllowed)
{
    unsigned __int64 newPos = pos;
    unsigned __int64 textPos;

    if (pos != (unsigned __int64)-1)
    {
        Scaleform::Render::Text::StyledText* text = this->pDocView->pDocument;
        unsigned __int64 length = FUN_14227c8d0(text);
        if (newPos > length)
            newPos = length;
        if (!this->IsReadOnly())
            this->Flags |= 8u;
        else
            this->Flags &= ~8u;
        Scaleform::Render::Text::DocView* docView = this->pDocView;
        this->CursorTimer = 0.0;
        if (docView->pImageSubstitutor != nullptr)
        {
            const Scaleform::Render::Text::GlyphEntry* glyph =
                FUN_1423ee670(this, newPos, &textPos);
            if (glyph != nullptr)
            {
                unsigned short lenAndFontSize = glyph->LenAndFontSize;
                if ((lenAndFontSize & 0xF000) != 0x1000 && textPos != newPos)
                {
                    if (newPos >= this->CursorPos)
                        newPos = textPos + ((unsigned __int64)lenAndFontSize >> 12);
                    else
                        newPos = textPos;
                }
            }
        }
    }

    unsigned __int64& cursor = this->CursorPos;
    this->CursorPos = newPos;
    unsigned short& formatCounter = this->CursorRect.FormatCounter;
    --formatCounter;
    this->LastHorizCursorPos = -1.f;
    if (cursor != (unsigned __int64)-1)
    {
        FUN_1423f0920(this, cursor, true, (this->Flags & 0x100) != 0);
        FUN_14228d2c0(this->pDocView, this->CursorPos);
    }

    unsigned short flags = this->Flags;
    if ((unsigned char)((unsigned int)flags >> 1) & 1)
    {
        if (selectionAllowed && ((unsigned char)((unsigned int)flags >> 6) & 1 || (unsigned char)((unsigned int)flags >> 5) & 1))
            FUN_14228d860(this->pDocView, this->pDocView->BeginSelection, this->CursorPos, true);
        else
            FUN_14228d860(this->pDocView, this->CursorPos, this->CursorPos, true);
    }

    Scaleform::Render::Text::DocumentListener* listener = this->pDocView->pDocumentListener;
    if (listener != nullptr)
        listener->Editor_OnCursorMoved(this);
}
}   // namespace f4m_1423f0b30

// @f4 0x1423f0ca0
namespace f4m_1423f0ca0 {
struct Target_1423f0ca0
{
    virtual void v0();
    virtual void v1();
    virtual bool Query();
    char pad[0x70 - 8];
    int64_t field70;
    char pad2[0xa0 - 0x78];
    union { uint16_t flags; uint8_t flagBytes[2]; };
};

void FUN_1423f0920(Target_1423f0ca0* t, int64_t pos, int64_t zero, uint8_t flag);

struct Owner_1423f0ca0
{
    virtual void v0();
    virtual int64_t GetBase();
    char pad[0x18 - 8];
    Target_1423f0ca0* target;
    char pad2[0x70 - 0x20];
    int64_t offset;

    void FUN_1423f0ca0(int64_t newOffset);
};

void Owner_1423f0ca0::FUN_1423f0ca0(int64_t newOffset)
{
    Target_1423f0ca0* t = target;
    offset = newOffset;
    if (!t->Query())
        t->flags |= 8;
    else
        t->flags &= 0xfff7;
    t->field70 = 0;
    uint8_t f = target->flagBytes[1] & 1;
    FUN_1423f0920(target, offset + GetBase(), 0, f);
}
}   // namespace f4m_1423f0ca0

// @f4 0x1423f0d30
namespace f4m_1423f0d30 {
struct RefObject1423f0d30;

void FUN_14210ebf0(RefObject1423f0d30* object);
void FUN_14210ec90(RefObject1423f0d30* object);

struct Owner1423f0d30 {
    uint8_t unk00[0xd8];
    RefObject1423f0d30* object;
};

// Replaces the held object, taking a reference to the new one and dropping the old one.
void FUN_1423f0d30(Owner1423f0d30* owner, RefObject1423f0d30* object)
{
    if (object)
        FUN_14210ebf0(object);
    if (owner->object)
        FUN_14210ec90(owner->object);
    owner->object = object;
}
}   // namespace f4m_1423f0d30

// @f4 0x1423f0df0
namespace f4m_1423f0df0 {
struct Owner1423f0df0 {
    char pad00[0x60];
    void* target;
};

void FUN_1423f04c0(Owner1423f0df0* owner, void* target);

// src: reasoned name (stores the new target, then refreshes the owner with it)
void SetTarget_1423f0df0(Owner1423f0df0* owner, void* target)
{
    owner->target = target;
    FUN_1423f04c0(owner, target);
}
}   // namespace f4m_1423f0df0
