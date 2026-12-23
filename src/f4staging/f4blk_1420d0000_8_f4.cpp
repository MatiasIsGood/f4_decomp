// src/f4staging/f4blk_1420d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420d8100
namespace f4m_1420d8100 {
// src: PC_PDB_2019 0x1420d8100 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumeration, enumerator and parameter names, layouts, base
// classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class Element, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class Element, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class Element, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<Element, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class Element, class Allocation, class Sizing>
    class ArrayBase<ArrayData<Element, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const Element& operator[](unsigned __int64 position) const { return Data.Data[position]; }

        ArrayData<Element, Allocation, Sizing> Data;
    };

    template <class Element, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<Element, AllocatorLH<Element, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, constructor, destructor, the conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Ptr(Element* object)
        {
            if (object)
            {
                object->AddRef();
            }
            pObject = object;
        }

        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator Element*() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };

    namespace Render
    {
        class TreeCacheNode;

        namespace ContextImpl
        {
            class EntryChange;
            class EntryData;

            // src: PDB 1.10.155 (members with their unions, GetParent, AddRef, Release, destroyHelper): an entry of the
            // render tree, counted by its users
            class Entry
            {
            public:
                Entry* GetParent() const { return pParent; }

                void AddRef() { RefCount++; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        destroyHelper();
                    }
                }

            protected:
                void destroyHelper();

                union
                {
                    Entry* pPrev;
                    EntryChange* pChange;
                };
                union
                {
                    Entry* pNext;
                    unsigned __int64 RefCount;
                };
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                uint8_t unknown028[0x10];
            };
        }

        // src: PDB 1.10.155 (base, GetParent): a node of the render tree
        class TreeNode : public ContextImpl::Entry
        {
        public:
            TreeNode* GetParent() const { return static_cast<TreeNode*>(ContextImpl::Entry::GetParent()); }
        };

        // src: PDB 1.10.155 (base, GetSize, Remove, Add): a node of the render tree that holds child nodes
        class TreeContainer : public TreeNode
        {
        public:
            unsigned __int64 GetSize() const;
            void Remove(unsigned __int64, unsigned __int64);
            bool Add(TreeNode*);
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enumeration, enumerators)
        enum PlayState
        {
            State_Playing,
            State_Stopped
        };

        class InteractiveObject;
        class DisplayObject;
        class DisplayObjContainer;
        class Sprite;

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots 0 and 1 with their names); the other slots are named by their vtable offsets (slots 4
        // and 8 as unknownVirtual..., their offset names being fields' of the derived classes)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual void unknown010() = 0;
            virtual void unknown018() = 0;
            virtual void unknownVirtual020() = 0;
            virtual void unknown028() = 0;
            virtual void unknown030() = 0;
            virtual void unknown038() = 0;
            virtual void unknownVirtual040() = 0;
            virtual void unknown048() = 0;
            virtual void unknown050() = 0;
            virtual void unknown058() = 0;
        };

        // src: PDB 1.10.155 (slot 0 with its name)
        class AvmButtonBase
        {
        public:
            virtual void CreateCharacters() = 0;
        };

        // src: PDB 1.10.155 (members with the parent's union, FlagMasks with the values used here, slot 0, slot 69 with
        // its name, GetParent, SetParent, GetRenderNode, IsUnloaded, IsUnloading, IsUnloadQueuedUp, IsScriptableObject,
        // IsDisplayObjContainer, IsSprite, CharToScriptableObject, CharToDisplayObjContainer, CharToSprite_Unsafe,
        // GetAvmObjImpl); the other slots are named by their vtable offsets (slots 1, 6 and 8, and slots 14, 18 and 27
        // of the derived classes, as unknownVirtual..., their offset names being fields')
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_Unloaded = 0x10,
                Mask_ScriptableObject = 0x100,
                Mask_DisplayObjContainer = 0x200,
                Mask_Sprite = 0x400,
                Mask_Unloading = 0x1000
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual void unknown038();
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknownVirtual070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknownVirtual090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknownVirtual0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual Render::TreeContainer* GetRenderContainer();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();

            InteractiveObject* GetParent() const { return pParent; }
            void SetParent(InteractiveObject* owner) { pParent = owner; }
            Render::TreeNode* GetRenderNode() const;

            bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
            bool IsUnloadQueuedUp() const { return Depth < -1; }
            bool IsUnloading() const { return (Flags & Mask_Unloading) != 0 || IsUnloadQueuedUp(); }
            bool IsScriptableObject() const { return (Flags & Mask_ScriptableObject) != 0; }
            bool IsDisplayObjContainer() const { return (Flags & Mask_DisplayObjContainer) != 0; }
            bool IsSprite() const { return (Flags & Mask_Sprite) != 0; }

            DisplayObject* CharToScriptableObject();
            DisplayObjContainer* CharToDisplayObjContainer();
            Sprite* CharToSprite_Unsafe();

            // the display object's ActionScript side sits AvmObjOffset four-byte units into it
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown008[0x24];
            int Depth;
            uint8_t unknown030[0x8];
            union
            {
                InteractiveObject* pParent;
                DisplayObjectBase* pParentChar;
            };
            uint8_t unknown040[0x2a];
            unsigned short Flags;
            uint8_t unknown06c[0x1];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout, slots 82 to 84, named by their vtable offsets)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();

        private:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, layout, slots 110 and 114 with their names and parameters' types); the slots between
        // are named by their vtable offsets
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual void unknown358();
            virtual void unknown360();
            virtual void unknown368();
            virtual void GotoFrame(unsigned int);
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void SetPlayState(PlayState);

        private:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (members, DisplayEntry with its member and GetDisplayObject, GetCount, GetDisplayObject)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

            private:
                DisplayObjectBase* pCharacter;
                uint8_t unknown008[0x8];
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 position) const { return DisplayObjectArray[position].GetDisplayObject(); }

        private:
            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
        };

        // src: PDB 1.10.155 (base, member, GetDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            const DisplayList& GetDisplayList() const { return mDisplayList; }

        private:
            DisplayList mDisplayList;
        };

        // src: PDB 1.10.155 (base)
        class Sprite : public DisplayObjContainer
        {
        };

        inline DisplayObject* DisplayObjectBase::CharToScriptableObject()
        {
            return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
        }

        inline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer()
        {
            return IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(this) : 0;
        }

        // the caller has checked that this is a sprite
        inline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        // src: PDB 1.10.155 (base, members, ButtonState with its enumerators, CharToRec and StateCharacters with their
        // members, GetCharacters, GetStateRenderContainer)
        class Button : public InteractiveObject
        {
        public:
            enum ButtonState
            {
                Up,
                Over,
                Down,
                Hit,
                StatesCount
            };

            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                uint8_t unknown008[0x8];
            };

            struct StateCharacters
            {
                Ptr<Render::TreeContainer> pRenNode;
                ArrayLH<CharToRec, 2, ArrayDefaultPolicy> Characters;
            };

            StateCharacters& GetCharacters(ButtonState which) { return States[which]; }
            Render::TreeContainer* GetStateRenderContainer(ButtonState which) const { return States[which].pRenNode; }

        private:
            uint8_t unknown0d8[0x8];
            StateCharacters States[StatesCount];
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, layout, slot 21 with its name and parameter's type); the slots between are named
            // by their vtable offsets
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();
                virtual void unknown0a0();
                virtual bool DetachChild(DisplayObjectBase*);

            protected:
                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (function name and parameter): the ActionScript side of a display object, none for none
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (bases, layout, MoveBranchInPlayList)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                void MoveBranchInPlayList();

            private:
                uint8_t unknown040[0x8];
            };

            // src: PDB 1.10.155 (function name and parameter)
            inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            // src: PDB 1.10.155 (bases, GetButton, SwitchStateIntl)
            class AvmButton : public AvmInteractiveObj, public AvmButtonBase
            {
            public:
                Button* GetButton() const { return static_cast<Button*>(pDispObj); }

            private:
                void SwitchStateIntl(Button::ButtonState bs);
            };

            // Shows the characters of state bs: every other state's characters leave their parents, and the render
            // node of bs becomes the button's one child node.
            void AvmButton::SwitchStateIntl(Button::ButtonState bs)
            {
                Button* buttonChar = GetButton();
                if (buttonChar->IsUnloaded() || buttonChar->IsUnloading())
                {
                    return;
                }

                // take the state shown until now out of the render tree
                if (buttonChar->GetRenderContainer()->GetSize() > 0)
                {
                    buttonChar->GetRenderContainer()->Remove(0, 1);
                }

                // detach the characters of the other states (the hit state is never shown)
                for (unsigned int state = 0; state < Button::StatesCount - 1; ++state)
                {
                    const ArrayLH<Button::CharToRec, 2, ArrayDefaultPolicy>& records =
                        buttonChar->GetCharacters(static_cast<Button::ButtonState>(state)).Characters;
                    if (records.GetSize() > 0)
                    {
                        DisplayObject* child = records[0].Char->CharToScriptableObject();
                        DisplayObjContainer* container = child->CharToDisplayObjContainer();
                        if (state != static_cast<unsigned int>(bs))
                        {
                            if (child->GetParent())
                            {
                                ToAvmDisplayObj(child->GetParent())->DetachChild(child);
                                child->SetParent(0);
                                if (container)
                                {
                                    ToAvmInteractiveObj(container)->MoveBranchInPlayList();
                                }
                            }
                        }
                    }
                }

                const ArrayLH<Button::CharToRec, 2, ArrayDefaultPolicy>& shown = buttonChar->GetCharacters(bs).Characters;
                if (shown.GetSize() > 0)
                {
                    DisplayObject* child = shown[0].Char->CharToScriptableObject();
                    DisplayObjContainer* container = child->CharToDisplayObjContainer();
                    Ptr<Render::TreeContainer> stateNode = buttonChar->GetStateRenderContainer(bs);

                    // a character under another parent, or under another render node, is taken out first
                    if (child->GetParent() &&
                        (child->GetParent() != buttonChar || child->GetRenderNode()->GetParent() != stateNode))
                    {
                        ToAvmDisplayObj(child->GetParent())->DetachChild(child);
                    }
                    if (!child->GetRenderNode()->GetParent())
                    {
                        stateNode->Add(child->GetRenderNode());
                    }
                    if (!child->GetParent())
                    {
                        child->SetParent(buttonChar);
                        if (container)
                        {
                            ToAvmInteractiveObj(container)->MoveBranchInPlayList();

                            // every clip of the state starts over from its first frame
                            const DisplayList& list = container->GetDisplayList();
                            for (unsigned __int64 position = 0; position < list.GetCount(); ++position)
                            {
                                DisplayObjectBase* object = list.GetDisplayObject(position);
                                if (object->IsSprite())
                                {
                                    Sprite* clip = object->CharToSprite_Unsafe();
                                    clip->GotoFrame(0);
                                    clip->SetPlayState(State_Playing);
                                }
                            }
                        }
                    }
                    buttonChar->GetRenderContainer()->Add(stateNode);
                }
            }
        }
    }
}
}   // namespace f4m_1420d8100
