// src/f4staging/f4blk_140040000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <typeinfo>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x14004a000
namespace f4m_14004a000 {
void FUN_14004a000(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14004a000

// @f4 0x14004a010
namespace f4m_14004a010 {
struct FormFile;
struct PluginFile;
struct ResolvedForm
{
    void* vtable;
    void* loadState;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct NamingRuleLink
{
    void* vtable;
    union
    {
        uintptr_t unresolvedForm;
        uint32_t formId;
        ResolvedForm* rules;
    };
};

PluginFile* FUN_140153690(FormFile* file, int32_t index);
void FUN_1401549f0(uint32_t* formId, PluginFile* plugin);
ResolvedForm* FUN_140152c90(uint32_t formId);

void FUN_14004a010(NamingRuleLink* link, FormFile* file)
{
    if (link->unresolvedForm && file)
    {
        uint32_t formId = link->formId;
        FUN_1401549f0(&formId, FUN_140153690(file, -1));
        ResolvedForm* form = FUN_140152c90(formId);
        if (form && form->type == 0x93)
            link->rules = form;
        else
            link->rules = 0;
    }
}
}   // namespace f4m_14004a010

// @f4 0x14004a080
namespace f4m_14004a080 {
extern "C" char DAT_1436cdee8[];
extern "C" char DAT_1436ce0c0[];
struct S { void* f0; void* f8; };
void FUN_14004a080(S* self, void* p) {
    void* r = __RTDynamicCast(p, 0, DAT_1436cdee8, DAT_1436ce0c0, 0);
    if (r) self->f8 = *(void**)((char*)r + 8);
}
}   // namespace f4m_14004a080

// @f4 0x14004a0d0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_14004a0d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_14004a0d0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14004a0d0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x14004a120
namespace f4m_14004a120 {
class BGSInstanceNamingRulesForm;

unsigned int FUN_14004a120(const BGSInstanceNamingRulesForm*)
{
    return 0x524e4943u;
}
}   // namespace f4m_14004a120

// @f4 0x14004a130
namespace f4m_14004a130 {
extern "C" uint64_t FUN_140153690(void*, int32_t);
extern "C" void FUN_1401549f0(uint32_t*, uint64_t);
namespace BGSMod { namespace Attachment { class Mod : public TESForm { public: virtual ~Mod() {} }; } }
extern "C" TESForm* FUN_140152c90(uint32_t);
struct S { void* f0; };
void FUN_14004a130(S* self, void* p)
{
    uint32_t v = *(uint32_t*)self;
    if (!v || !p)
        return;
    uint64_t a = FUN_140153690(p, -1);
    FUN_1401549f0(&v, a);
    TESForm* f = FUN_140152c90(v);
    self->f0 = dynamic_cast<BGSMod::Attachment::Mod*>(f);
    if (!self->f0)
        self->f0 = nullptr;
}
}   // namespace f4m_14004a130

// @f4 0x14004a1f0
namespace f4m_14004a1f0 {
struct Src {
    void* ptr;
    uint8_t b8;
    uint8_t b9;
};

struct Stream {
    uint8_t unk00[0x10];
    uint8_t* pos;
};

void FUN_14004a1f0(Src* self, Stream* s)
{
    if (!self->ptr)
        return;
    uint32_t v = *(uint32_t*)((char*)self->ptr + 0x14);
    *s->pos++ = (uint8_t)v;
    uint8_t* b = (uint8_t*)&v;
    *s->pos++ = b[1];
    *s->pos++ = b[2];
    *s->pos++ = b[3];
    *s->pos++ = self->b8;
    *s->pos++ = (uint8_t)(self->b9 & 1);
    *s->pos++ = (uint8_t)((self->b9 >> 1) & 1);
}
}   // namespace f4m_14004a1f0

// @f4 0x14004a280
namespace f4m_14004a280 {
struct SaveReader
{
    const uint8_t* start;
    const uint8_t* limit;
    const uint8_t* cursor;
    uint16_t version;

    template<class T>
    T Read()
    {
        T value;
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (size_t index = 0; index < sizeof(T); ++index)
            bytes[index] = *cursor++;
        return value;
    }
};

struct SavedReference
{
    uint64_t referenceId;
    uint8_t state;
    uint8_t active : 1;
    uint8_t visible : 1;
};

void FUN_14004a280(SavedReference* reference, SaveReader* reader)
{
    reference->referenceId = reader->Read<uint32_t>();
    if (reader->version > 0x30)
    {
        reference->state = *reader->cursor;
        ++reader->cursor;
        const uint8_t active = reader->Read<uint8_t>();
        const uint8_t visible = reader->Read<uint8_t>();
        reference->active = active;
        reference->visible = visible;
    }
    else
    {
        reference->active = 1;
        reference->visible = 1;
        reference->state = 0;
    }
}
}   // namespace f4m_14004a280

// @f4 0x14004a320
namespace f4m_14004a320 {
class TESForm;

namespace BGSMod
{
    namespace Property
    {
        // src: PC_PDB_2019 (BGSMod::Property::Mod: one property change, 0x10 bytes)
        class Mod
        {
        public:
            bool Compare(const Mod& arMod) const;

            char cData[0x10];
        };
    }

    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Instance: one attached object, 0x10 bytes: the mod form, its index
        // and two flags; member names assumed)
        class Instance
        {
        public:
            bool operator==(const Instance& arInstance) const
            {
                return pMod == arInstance.pMod && cIndex == arInstance.cIndex && bFlag0 == arInstance.bFlag0 && bFlag1 == arInstance.bFlag1;
            }

            TESForm* pMod;               // 0x0
            char cIndex;                 // 0x8
            unsigned char bFlag0 : 1;    // 0x9
            unsigned char bFlag1 : 1;
        };
    }

    namespace Container
    {
        // src: PC_PDB_2019 (BGSMod::Container::Data: the attachments, the property changes and their counts)
        struct Data
        {
            bool Compare(const Data& arData) const;

            Attachment::Instance* AttachmentA;   // 0x00
            Property::Mod* PropertyModA;         // 0x08
            unsigned int uiAttachmentCount;      // 0x10
            unsigned int uiPropertyModCount;     // 0x14
        };

        // Whether the two differ: in their counts, in any attachment, or in any property change.
        // src: PC_PDB_2019 0x14004a320
        bool Data::Compare(const Data& arData) const
        {
            bool bDiffers = false;
            if (uiAttachmentCount != arData.uiAttachmentCount)
                bDiffers = true;
            else if (uiPropertyModCount != arData.uiPropertyModCount)
                bDiffers = true;
            else
            {
                unsigned int i = 0;
                while (!bDiffers && i < uiAttachmentCount)
                {
                    if (AttachmentA[i] == arData.AttachmentA[i])
                        bDiffers = false;
                    else
                        bDiffers = true;
                    ++i;
                }
                i = 0;
                while (!bDiffers && i < uiPropertyModCount)
                {
                    bDiffers = PropertyModA[i].Compare(arData.PropertyModA[i]);
                    ++i;
                }
            }
            return bDiffers;
        }
    }
}
}   // namespace f4m_14004a320

// @f4 0x14004a400
namespace f4m_14004a400 {
struct ScrapStreamer
{
    uint8_t pad0[0x10];
    uint8_t* pCur;
    uint16_t uiRemaining;

    ScrapStreamer& operator>>(uint32_t& value)
    {
        ((uint8_t*)&value)[0] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[1] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[2] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[3] = *pCur;
        ++pCur;
        return *this;
    }
};

struct Data
{
    void* AttachmentA;
    void* PropertyModA;
    uint32_t uiAttachmentCount;
    uint32_t uiPropertyModCount;

    void FUN_14004a400(ScrapStreamer& arStream);
};

void Data::FUN_14004a400(ScrapStreamer& arStream)
{
    if (arStream.uiRemaining >= 0x30)
    {
        arStream >> uiAttachmentCount >> uiPropertyModCount;
    }
}
}   // namespace f4m_14004a400

// @f4 0x14004a490
namespace f4m_14004a490 {
extern "C" void FUN_14004cf30(void*, void**);
struct S { char pad[8]; void* f8; char pad2[4]; uint32_t f14; };
uint32_t FUN_14004a490(S* self)
{
    uint32_t v = 8;
    void* p = &v;
    FUN_14004cf30(self, &p);
    if (self->f8 && self->f14) {
        uint32_t n3 = self->f14 + self->f14 * 2;
        return v + n3 * 8;
    }
    return v;
}
}   // namespace f4m_14004a490

// @f4 0x14004a580
namespace f4m_14004a580 {
struct S { void* f0; uint32_t f8; };
struct Tmp { uint64_t a, b, c; };
extern "C" void FUN_14004e6a0(void* p, Tmp* t);
extern "C" void FUN_14004a6c0(S* self, Tmp* t);
S* FUN_14004a580(S* self, void* p) {
    self->f0 = nullptr;
    self->f8 = 0;
    Tmp t = {0, 0, 0};
    FUN_14004e6a0(p, &t);
    FUN_14004a6c0(self, &t);
    return self;
}
}   // namespace f4m_14004a580

// @f4 0x14004a5d0
namespace f4m_14004a5d0 {
class BSDataBufferHeapAllocator;

// Template parameter and field names are guesses.
template <unsigned int ALIGNMENT, class Allocator>
class BSTDataBuffer
{
public:
    BSTDataBuffer() : pBuffer(0), uiSize(0) {}

    void* pBuffer;
    unsigned int uiSize;
};

namespace BGSMod
{
namespace Attachment { struct Instance; }
namespace Property { struct Mod; }

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    struct Data
    {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned int uiAttachmentCount;
        unsigned int uiPropertyModCount;

        Data() : AttachmentA(0), PropertyModA(0), uiAttachmentCount(0), uiPropertyModCount(0) {}
    };

    Container(const Container& arCopy, const Data& arData);
    Data& GetData(Data& arData) const;
    void Set(const Data& arData);
};
}

// The two lambdas of the constructor; capture names are guesses.
struct lambda_e0b977ee06925b59690a47a89aa05611
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Attachment::Instance** ppSource;

    lambda_e0b977ee06925b59690a47a89aa05611(unsigned int* a, BGSMod::Container::Data* b, BGSMod::Attachment::Instance** c) : puiCount(a), pData(b), ppSource(c) {}
};

struct lambda_1586e76944aaf17bbb2946cb4482d236
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Property::Mod** ppSource;

    lambda_1586e76944aaf17bbb2946cb4482d236(unsigned int* a, BGSMod::Container::Data* b, BGSMod::Property::Mod** c) : puiCount(a), pData(b), ppSource(c) {}
};

void FUN_14004d020(BGSMod::Container* apContainer, const lambda_e0b977ee06925b59690a47a89aa05611& aLambda);
void FUN_14004d310(BGSMod::Container* apContainer, const lambda_1586e76944aaf17bbb2946cb4482d236& aLambda);

// src: PC_PDB_2019 0x14004a5d0
BGSMod::Container::Container(const BGSMod::Container& arCopy, const BGSMod::Container::Data& arData)
{
    Data copyData;
    arCopy.GetData(copyData);

    {
        Data newData = copyData;
        newData.AttachmentA = 0;
        newData.PropertyModA = 0;
        newData.uiAttachmentCount = arData.uiAttachmentCount + copyData.uiAttachmentCount;
        newData.uiPropertyModCount += arData.uiPropertyModCount;
        Set(newData);
    }

    unsigned int uicount = 0;
    Attachment::Instance* pmodA = arData.AttachmentA;
    FUN_14004d020(this, lambda_e0b977ee06925b59690a47a89aa05611(&uicount, &copyData, &pmodA));

    Property::Mod* poModA = arData.PropertyModA;
    uicount = 0;
    FUN_14004d310(this, lambda_1586e76944aaf17bbb2946cb4482d236(&uicount, &copyData, &poModA));
}
}   // namespace f4m_14004a5d0

// @f4 0x14004a6c0
namespace f4m_14004a6c0 {
class BSDataBufferHeapAllocator
{
};

template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
	void* pBuffer;
	uint32_t uiSize;
	uint32_t uiPad0C;

	bool Allocate(unsigned int auiBytes)
	{
		bool bResult = (uiSize == 0);
		if (bResult)
		{
			FUN_14004eb70(static_cast<BGSMod::Container*>(this), auiBytes);
		}
		return bResult;
	}

private:
	void _AllocateBuffer(unsigned int auiBytes);
	char* _AllocateBlock(unsigned char aucBlock, unsigned int auiBytes);

	friend class BGSMod_Container_Access;
};

namespace BGSMod
{
	namespace Attachment
	{
		struct Instance
		{
			uint64_t pMod;
			uint64_t uiIndexAndFlags;
		};
	}

	namespace Property
	{
		struct Mod
		{
			uint32_t uiValue1;
			uint32_t uiValue2;
			uint32_t uiFlags;
			uint32_t uiPad0C;
		};
	}

	class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
	{
	public:
		struct Data
		{
			Attachment::Instance* AttachmentA;
			Property::Mod* PropertyModA;
			unsigned int uiAttachmentCount;
			unsigned int uiPropertyModCount;
		};

		void Set(Data const& arData);
	};
}

struct AttachmentCapture
{
	BGSMod::Attachment::Instance** ppMods;
};

struct PropertyModCapture
{
	BGSMod::Property::Mod** ppMods;
};

extern void FUN_14004cdd0(BGSMod::Container* apThis, const AttachmentCapture& arFunctor);
extern void FUN_14004d610(BGSMod::Container* apThis, const PropertyModCapture& arFunctor);
extern void FUN_14004eb70(BGSMod::Container* apThis, unsigned int auiBytes);
extern char* FUN_14004eaa0(BGSMod::Container* apThis, unsigned char aucBlock, unsigned int auiBytes);

// src: PC_PDB_2019 0x14004a6c0
void BGSMod::Container::Set(Data const& arData)
{
	unsigned int uiAttachmentCount = arData.uiAttachmentCount;
	unsigned int uiPropertyModCount = arData.uiPropertyModCount;
	unsigned int uiValidPropertyMods = uiPropertyModCount;

	if (arData.AttachmentA)
	{
		for (unsigned int i = 0; i < arData.uiAttachmentCount; ++i)
		{
			if (!arData.AttachmentA[i].pMod)
			{
				--uiAttachmentCount;
			}
		}
	}

	if (arData.PropertyModA)
	{
		for (unsigned int i = 0; i < arData.uiPropertyModCount; ++i)
		{
			if ((arData.PropertyModA[i].uiFlags & 0xe000) == 0
				&& arData.PropertyModA[i].uiValue1 >= 0xFFFFFFFFu
				&& arData.PropertyModA[i].uiValue2 >= 0xFFFFFFFFu)
			{
				--uiValidPropertyMods;
			}
		}
	}

	if (Allocate((uiPropertyModCount + uiAttachmentCount) * 16))
	{
		FUN_14004eaa0(this, 0, uiAttachmentCount * 16);
		FUN_14004eaa0(this, 1, uiValidPropertyMods * 16);

		if (arData.AttachmentA)
		{
			Attachment::Instance* pmods = arData.AttachmentA;
			AttachmentCapture capture = { &pmods };
			FUN_14004cdd0(this, capture);
		}

		if (arData.PropertyModA)
		{
			Property::Mod* pmods = arData.PropertyModA;
			PropertyModCapture capture = { &pmods };
			FUN_14004d610(this, capture);
		}
	}
}
}   // namespace f4m_14004a6c0

// @f4 0x14004a7d0
namespace f4m_14004a7d0 {
// src: PC_PDB_2019
class BGSKeyword;
struct INSTANCE_FILTER;
template <class T> class BSScrapArray;
template <class First, class Second> struct BSTTuple;

class BSDataBufferHeapAllocator;

// src: reasoned name for the packed buffer's block table entry
struct BlockHeader {
    uint32_t byteSize : 24;
    uint32_t type : 8;
};

// src: PC_PDB_2019 for the buffer type, fields inferred from its block table lookup
template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
protected:
    // src: reasoned name for the lookup of a typed block
    uint32_t FindBlock(uint8_t blockType, uint32_t elementSize, const uint8_t*& block) const
    {
        const uint8_t* data = buffer;
        if (data) {
            const BlockHeader* blockTable = reinterpret_cast<const BlockHeader*>(data + blockTableOffset);
            if (blockTable) {
                // src: reasoned names for the header cursor and cumulative payload offset
                struct BlockCursor {
                    const BlockHeader* header;
                    uint32_t offset;
                    uint32_t index;
                };
                BlockCursor cursor = { blockTable, 0, 0 };
                while (cursor.index < BlockCount) {
                    const uint8_t type = static_cast<uint8_t>(cursor.header->type);
                    if (type == blockType) {
                        block = data + cursor.offset;
                        return cursor.header->byteSize / elementSize;
                    }
                    if (type == 0xff)
                        break;
                    cursor.offset += cursor.header->byteSize;
                    ++cursor.index;
                    ++cursor.header;
                }
            }
        }
        block = nullptr;
        return 0;
    }

    const uint8_t* buffer;
    uint32_t blockTableOffset;
};

namespace BGSMod {
namespace Attachment {
struct Instance;
}

// src: PC_PDB_2019 for the container name, layout inferred from its block table lookup
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    void CollectAttachments(const INSTANCE_FILTER& arFilter,
                            BSScrapArray<Attachment::Instance>& arOutModA,
                            BSScrapArray<const BGSKeyword*>& arOutParentA,
                            BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const;
};
}

// src: PC_PDB_2019, CollectModsFromModInstance
extern "C" void FUN_14004baa0(const BGSMod::Attachment::Instance& attachment,
                              const INSTANCE_FILTER& filter,
                              BSScrapArray<BGSMod::Attachment::Instance>& mods,
                              BSScrapArray<const BGSKeyword*>& parents,
                              BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& usedParents,
                              BGSKeyword* parent, int level);

// src: PC_PDB_2019 0x14004a7d0
void BGSMod::Container::CollectAttachments(
    const INSTANCE_FILTER& arFilter,
    BSScrapArray<Attachment::Instance>& arOutModA,
    BSScrapArray<const BGSKeyword*>& arOutParentA,
    BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const
{
    // src: reasoned names from the attachment block type and record size
    const uint8_t attachmentBlockType = 0;
    const uint32_t attachmentSize = 16;
    const uint8_t* attachments;
    const uint32_t count = FindBlock(attachmentBlockType, attachmentSize, attachments);

    for (uint32_t index = 0; index < count; ++index, attachments += attachmentSize) {
        const Attachment::Instance& attachment = *reinterpret_cast<const Attachment::Instance*>(attachments);
        FUN_14004baa0(attachment, arFilter, arOutModA, arOutParentA, arUsedParentsA, nullptr, -1);
    }
}
}   // namespace f4m_14004a7d0
