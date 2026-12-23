// src/f4staging/f4blk_1423e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423efe00
namespace f4m_1423efe00 {
// src: PC_PDB_2019 0x1423efe00 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, virtual slots, local pstr)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* memory, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (AllocAutoHeap)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* address, size_t size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(address, size, &info);
        }
    };

    // src: PDB 1.10.155 (type of the address argument of operator new)
    struct MemAddressStub
    {
    };

    // src: PDB 1.10.155 (operator new next to an address)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            return Memory::AllocAutoHeap(address, size, AllocInfo(Id, 0, 0));
        }
        static void operator delete(void* memory, MemAddressStub* address);
        static void operator delete(void* memory);
    };

    // src: PDB 1.10.155 (member, constructor)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, constructor, GetSize)
    template <class T, int Id = 2, class Sizing = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        unsigned __int64 GetSize() const { return Size; }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (members, SetRange)
    class Range
    {
    public:
        Range(__int64 index, unsigned __int64 length) { SetRange(index, length); }

        void SetRange(__int64 index, unsigned __int64 length)
        {
            Index = index;
            Length = length;
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, constructor)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData(__int64 index, unsigned __int64 length, const T& data) : Range(index, length), Data(data) {}

        T Data;
    };

    // src: PDB 1.10.155 (member, Count, SetRange, ClearRange)
    template <class T, class ArrayType>
    class RangeDataArray
    {
    public:
        unsigned __int64 Count() const { return Ranges.GetSize(); }

        void SetRange(__int64 index, unsigned __int64 length, const T& data)
        {
            SetRange(RangeData<T>(index, length, data));
        }
        void SetRange(const RangeData<T>& range);
        void ClearRange(__int64 index, unsigned __int64 length);

        ArrayType Ranges;
    };

    // src: PDB 1.10.155 (constructor, size)
    class StringLH
    {
    public:
        StringLH();
        ~StringLH();

        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (members, assignment from a pointer, operator bool)
    template <class Elem>
    class AutoPtr
    {
    public:
        AutoPtr& operator=(Elem* p);
        Elem* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        Elem* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (DecodeNextChar_Advance0, DecodeNextChar)
    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** cursor);

        inline unsigned long DecodeNextChar(const char** cursor)
        {
            unsigned long decoded = DecodeNextChar_Advance0(cursor);
            if (decoded == 0)
            {
                (*cursor)--;
            }
            return decoded;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, RestrictParams layout, ParseRestrict)
            class EditorKit
            {
            public:
                struct RestrictParams : public NewOverrideBase<325>
                {
                    RangeDataArray<void*, ArrayLH<RangeData<void*> > > RestrictRanges;
                    StringLH RestrictString;
                };

                bool ParseRestrict(const char* restrStr, unsigned __int64 restrStrLen);

                uint8_t unknown000[0x30];
                AutoPtr<RestrictParams> pRestrict;
            };

            bool EditorKit::ParseRestrict(const char* restrStr, unsigned __int64 restrStrLen)
            {
                if (!(pRestrict = new (reinterpret_cast<MemAddressStub*>(this)) RestrictParams()))
                {
                    return false;
                }
                void* noData = 0;

                const char* pstr = restrStr;
                bool excluding = false;
                const char* end = pstr + restrStrLen;
                unsigned long rangeStart = 0;
                unsigned long lastChar = 0;
                while (pstr < end)
                {
                    unsigned long c = UTF8Util::DecodeNextChar(&pstr);
                    if (c == '^')
                    {
                        excluding = !excluding;
                        continue;
                    }
                    else if (c == '\\')
                    {
                        if (pstr >= end)
                        {
                            break;
                        }
                        c = UTF8Util::DecodeNextChar(&pstr);
                    }
                    else if (c == '-')
                    {
                        rangeStart = lastChar;
                        continue;
                    }

                    if (!rangeStart)
                    {
                        rangeStart = c;
                    }
                    if (c < rangeStart)
                    {
                        c = rangeStart;
                    }

                    if (!excluding)
                    {
                        pRestrict->RestrictRanges.SetRange(static_cast<__int64>(rangeStart), c - rangeStart + 1, noData);
                    }
                    else
                    {
                        if (pRestrict->RestrictRanges.Count() == 0)
                        {
                            pRestrict->RestrictRanges.SetRange(0, 0x10000, noData);
                        }
                        pRestrict->RestrictRanges.ClearRange(static_cast<__int64>(rangeStart), c - rangeStart + 1);
                    }

                    lastChar = c;
                    rangeStart = 0;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_1423efe00

// @f4 0x1423effd0
namespace f4m_1423effd0 {
// src: PC_PDB_2019 0x1423effd0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void*, size_t) = 0;
        virtual void unknown060(void*) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (the library's atomic layers: AtomicOps over its union of the value and the raw word, then the raw 4-byte
    // operations; the pointer parameters are volatile where the PDB prototypes declare them, the members they take are volatile too).
    // Written after the Scaleform GFx 4.3 source, in our own words.
    typedef volatile long* InterlockTPtr;

    struct AtomicOpsRaw_4ByteImpl
    {
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };
    template<class Impl> struct AtomicOpsRaw_DefImpl : public Impl
    {
    };
    template<int Bytes> struct AtomicOpsRaw;
    template<> struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };
    // src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
    template <class T>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(T)> Raw;
        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

    public:
        static T ExchangeAdd_NoSync(volatile T* dest, T delta)
        {
            ValueAndRaw amount;
            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(reinterpret_cast<InterlockTPtr>(dest), amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (class String: the destructor releases the shared data block, DataDesc with RefCount)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    DAT_146577eb0->unknown060(this);
            }
        };

        ~String() { GetData()->Release(); }

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<size_t>(HT_Mask));
            return word.pData;
        }

        unsigned long GetCharAt(size_t index) const;

    private:
        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (WStringBuffer: the text pointer, the length and the reserve header)
    class WStringBuffer
    {
    public:
        struct ReserveHeader
        {
            wchar_t* pBuffer;
            size_t Size;

            ReserveHeader() : pBuffer(0), Size(0) {}
        };

        WStringBuffer() : pText(0), Length(0) {}
        ~WStringBuffer();

        const wchar_t* ToWStr() const { return pText ? pText : L""; }
        size_t GetLength() const { return Length; }

        wchar_t* pText;
        size_t Length;
        ReserveHeader Reserved;
    };

    int SFtowupper(wchar_t charCode);
    int SFtowlower(wchar_t charCode);

    // src: PDB 1.10.155 (class RefCountNTSImpl: vptr and the non-atomic count; Release stays in the library)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void AddRef() const { ++RefCount; }
        void Release() const;

        mutable unsigned RefCount;
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p) { if (p) p->AddRef(); }
        ~Ptr() { if (pObject) pObject->Release(); }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template AutoPtr: pointer and owner flag)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        T* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (struct RangeData and the array class the restrict ranges use: element array with data pointer, count, capacity)
    template <class T>
    class RangeData
    {
    public:
        __int64 Index;
        size_t Length;
        T Data;
    };
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };
    template <class Item, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        size_t GetSize() const { return Size; }

        Item* Data;
        size_t Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (class template RangeDataArray: FindRangeIndex, Count, GetIteratorAt, and its Iterator)
    template <class Held, class Store>
    class RangeDataArray
    {
    public:
        size_t FindRangeIndex(__int64 index) const;

        size_t Count() const { return Ranges.GetSize(); }

        class Iterator
        {
        public:
            Iterator() : pArray(0), Index(-1) {}
            Iterator(RangeDataArray& array, size_t found) : pArray(&array), Index(0)
            {
                if ((__int64)found < 0)
                    Index = 0;
                else if (found >= array.Count())
                    Index = (__int64)array.Count() - 1;
                else
                    Index = (__int64)found;
            }

            bool IsFinished() const { return Index < 0 || (size_t)Index >= pArray->Count(); }

            RangeDataArray* pArray;
            __int64 Index;
        };

        Iterator GetIteratorAt(__int64 index);

        Store Ranges;
    };

    // src: PC_PDB_2019 0x1423ee860 (function name, parameter name; kept copy)
    // the library defines it after the class
    template <class Held, class Store>
    typename RangeDataArray<Held, Store>::Iterator RangeDataArray<Held, Store>::GetIteratorAt(__int64 index)
    {
        size_t found = FindRangeIndex(index);
        if (found != (size_t)-1)
            return Iterator(*this, found);
        return Iterator();
    }

    namespace Render
    {
        namespace Text
        {
            class EditorKitBase;

            // src: PDB 1.10.155 (class StyledText: reference counted text document; GetLength and GetText stay in the library)
            class StyledText : public RefCountNTSImpl
            {
            public:
                size_t GetLength() const;
                void GetText(WStringBuffer* pBuffer) const;

                unsigned char unknown010[0x38];
            };

            // src: PDB 1.10.155 (class DocView: the document, the listener and the edit commands)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                public:
                    unsigned char unknown048[8];
                };

                // src: PDB 1.10.155 (class DocumentListener: only the two editor hooks used here are named, the others by vtable offset)
                class DocumentListener
                {
                public:
                    virtual ~DocumentListener();
                    virtual void unknown008();
                    virtual void unknown010();
                    virtual void unknown018();
                    virtual void unknown020();
                    virtual void unknown028();
                    virtual void unknown030();
                    virtual void unknown038();
                    virtual void unknown040();
                    virtual void unknown048();
                    virtual void unknown050();
                    virtual void unknown058();
                    virtual bool Editor_OnInsertingText(EditorKitBase&, size_t, size_t, const wchar_t*);
                    virtual bool Editor_OnRemovingText(EditorKitBase&, size_t, size_t);
                };

                enum CommandType
                {
                    Cmd_InsertChar = 0,
                    Cmd_InsertPlainText = 1,
                    Cmd_InsertStyledText = 2,
                    Cmd_DeleteChar = 3,
                    Cmd_DeleteText = 4,
                    Cmd_ReplaceTextByChar = 5,
                    Cmd_ReplaceTextByPlainText = 6,
                    Cmd_ReplaceTextByStyledText = 7,
                    Cmd_BackspaceChar = 8
                };

                struct InsertStyledTextCommand
                {
                    size_t PosAt;
                    const StyledText* pText;

                    InsertStyledTextCommand(size_t at, const StyledText* ptext) : PosAt(at), pText(ptext) {}
                };
                struct ReplaceTextByStyledTextCommand
                {
                    size_t BeginPos;
                    size_t EndPos;
                    const StyledText* pText;

                    ReplaceTextByStyledTextCommand(size_t from, size_t to, const StyledText* ptext)
                        : BeginPos(from), EndPos(to), pText(ptext) {}
                };
                struct InsertPlainTextCommand
                {
                    size_t PosAt;
                    const wchar_t* pStr;
                    size_t Length;

                    InsertPlainTextCommand(size_t at, const wchar_t* chars, size_t length) : PosAt(at), pStr(chars), Length(length) {}
                };
                struct ReplaceTextByPlainTextCommand
                {
                    size_t BeginPos;
                    size_t EndPos;
                    const wchar_t* pStr;
                    size_t Length;

                    ReplaceTextByPlainTextCommand(size_t from, size_t to, const wchar_t* chars, size_t length)
                        : BeginPos(from), EndPos(to), pStr(chars), Length(length) {}
                };
                struct DeleteCharCommand
                {
                    size_t PosAt;

                    DeleteCharCommand(size_t at) : PosAt(at) {}
                };
                struct ReplaceTextByCharCommand
                {
                    size_t BeginPos;
                    size_t EndPos;
                    wchar_t CharCode;

                    ReplaceTextByCharCommand(size_t from, size_t to, wchar_t charCode)
                        : BeginPos(from), EndPos(to), CharCode(charCode) {}
                };

                size_t EditCommand(CommandType, const void*);
                String GetText() const;

                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;            // +0x10
                unsigned char unknown018[8];
                Ptr<DocumentListener> pDocumentListener; // +0x20
            };

            // src: PDB 1.10.155 (class EditorKitBase: vptr, count; the slot at 0x10 is named, the others by offset)
            class EditorKitBase
            {
            public:
                virtual ~EditorKitBase();
                virtual void unknown008() = 0;
                virtual bool IsReadOnly() const = 0;

                unsigned char unknown008b[8];
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class Clipboard: the plain and styled text getters; the other slots by offset)
        class Clipboard
        {
        public:
            virtual ~Clipboard();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual const WStringBuffer& GetText();
            virtual Render::Text::StyledText* GetStyledText();
            virtual bool ContainsRichText() const;
        };

        namespace Text
        {
            // src: PDB 1.10.155 (class EditorKit: the document, the clipboard, the restrict parameters and the flags)
            class EditorKit : public Render::Text::EditorKitBase
            {
            public:
                struct RestrictParams
                {
                    RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> > RestrictRanges;
                    unsigned char unknown018[8];
                };

                void ClearShiftPressed() { Flags &= ~0x40; }
                bool CheckRestrict(wchar_t wcharCode) const;
                size_t PasteFromClipboard(size_t startPos, size_t endPos, bool useRichClipboard);

                Ptr<Render::Text::DocView> pDocView;    // +0x10
                Ptr<Clipboard> pClipboard;              // +0x18
                unsigned char unknown020[0x10];
                AutoPtr<RestrictParams> pRestrict;      // +0x30
                unsigned char unknown040[0x60];
                unsigned short Flags;                   // +0xa0
            };

            // src: PC_PDB_2019 0x1423eda20
            // @f4-second-body 0x1423eda20
            bool EditorKit::CheckRestrict(wchar_t wcharCode) const
            {
                if (pRestrict)
                    return !pRestrict->RestrictRanges.GetIteratorAt(wcharCode).IsFinished();
                return true;
            }

            size_t EditorKit::PasteFromClipboard(size_t startPos, size_t endPos, bool useRichClipboard)
            {
                size_t pastedEnd = (size_t)-1;
                if (!IsReadOnly() && pClipboard)
                {
                    if (endPos < startPos)
                    {
                        size_t saved = endPos;
                        endPos = startPos;
                        startPos = saved;
                    }

                    if (useRichClipboard && pClipboard->ContainsRichText())
                    {
                        Ptr<Render::Text::StyledText> richText = pClipboard->GetStyledText();
                        if (richText && richText->GetLength() != 0)
                        {
                            ClearShiftPressed();
                            if (startPos == endPos)
                            {
                                if (pDocView->pDocumentListener)
                                {
                                    WStringBuffer buf;
                                    richText->GetText(&buf);
                                    if (!pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, buf.GetLength(), buf.ToWStr()))
                                        return (size_t)-1;
                                }
                                Render::Text::DocView::InsertStyledTextCommand cmd(startPos, richText);
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_InsertStyledText, &cmd);
                            }
                            else
                            {
                                if (pDocView->pDocumentListener)
                                {
                                    WStringBuffer buf;
                                    richText->GetText(&buf);
                                    if (!pDocView->pDocumentListener->Editor_OnRemovingText(*this, startPos, endPos - startPos)
                                        || !pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, buf.GetLength(), buf.ToWStr()))
                                        return (size_t)-1;
                                }
                                Render::Text::DocView::ReplaceTextByStyledTextCommand cmd(startPos, endPos, richText);
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_ReplaceTextByStyledText, &cmd);
                            }
                        }
                    }
                    else
                    {
                        const WStringBuffer& text = pClipboard->GetText();
                        if (text.GetLength() > 0)
                        {
                            ClearShiftPressed();
                            if (startPos == endPos)
                            {
                                if (pDocView->pDocumentListener
                                    && !pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, text.GetLength(), text.ToWStr()))
                                    return (size_t)-1;
                                Render::Text::DocView::InsertPlainTextCommand cmd(startPos, text.ToWStr(), text.GetLength());
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_InsertPlainText, &cmd);
                            }
                            else
                            {
                                if (pDocView->pDocumentListener
                                    && (!pDocView->pDocumentListener->Editor_OnRemovingText(*this, startPos, endPos - startPos)
                                        || !pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, text.GetLength(), text.ToWStr())))
                                    return (size_t)-1;
                                Render::Text::DocView::ReplaceTextByPlainTextCommand cmd(startPos, endPos, text.ToWStr(), text.GetLength());
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_ReplaceTextByPlainText, &cmd);
                            }
                        }
                    }

                    if (pRestrict)
                    {
                        size_t docLength = pDocView->pDocument->GetLength();
                        String s = pDocView->GetText();
                        for (size_t charIndex = 0, docPos = 0; charIndex < docLength; ++charIndex, ++docPos)
                        {
                            unsigned long code = s.GetCharAt(charIndex);
                            if (!CheckRestrict((wchar_t)code))
                            {
                                int upperCode = SFtowupper((wchar_t)code);
                                int lowerCode = SFtowlower((wchar_t)code);
                                int substitute = (code != (unsigned long)upperCode) ? upperCode : lowerCode;
                                if (CheckRestrict((wchar_t)substitute))
                                {
                                    Render::Text::DocView::ReplaceTextByCharCommand cmd(docPos, docPos + 1, (wchar_t)substitute);
                                    pDocView->EditCommand(Render::Text::DocView::Cmd_ReplaceTextByChar, &cmd);
                                }
                                else
                                {
                                    Render::Text::DocView::DeleteCharCommand cmd(docPos);
                                    pDocView->EditCommand(Render::Text::DocView::Cmd_DeleteChar, &cmd);
                                    --docPos;
                                }
                            }
                        }
                    }
                }

                return pastedEnd;
            }
        }
    }
}
}   // namespace f4m_1423effd0
