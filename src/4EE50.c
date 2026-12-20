#include "global.h"
#include "4EE50.h"
#include "3A00.h"


// Appends child to parent's circular child list.
/* Appends UI node `arg1` to the end of parent `arg0`'s circular child list (first child at +0x18, next/prev at +0x10/+0x14). Does nothing if either is NULL. */
void UiTree_AppendChild(void *arg0, void *arg1) {
    unk_func_8004E250 *parent = (unk_func_8004E250 *)arg0;
    unk_func_8004E250 *node = (unk_func_8004E250 *)arg1;
    unk_func_8004E250 *temp_v0;
    unk_func_8004E250 *temp_v1;

    if ((parent != NULL) && (node != NULL)) {
        temp_v0 = parent->unk_18;
        if (temp_v0 == NULL) {
            parent->unk_18 = node;
            node->unk_10 = node;
            node->unk_14 = node;
            return;
        }
        temp_v1 = temp_v0->unk_10;
        node->unk_14 = temp_v0;
        node->unk_10 = temp_v1;
        temp_v0->unk_10 = node;
        temp_v1->unk_14 = node;
    }
}

// Initializes the common node header. The node starts active and visible, alone in its sibling list.
/* Initializes UI node `arg0`: type `arg1`, four-character id `arg2`, rectangle `arg3`-`arg6`, status bits 1 and 2 set, alone in its sibling list, no children or callback.
 * Called by the node makers for type 0 (group), 1 (root), 2 (panel), 3 (image) and 4 (text). */
void UiTree_InitNode(s32 arg0, u8 arg1, s32 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    typedef struct {
        /* 0x00 */ u8 type;
        /* 0x01 */ u8 flags;
        /* 0x02 */ u16 status;
        /* 0x04 */ s32 value;
        /* 0x08 */ s16 a;
        /* 0x0A */ s16 b;
        /* 0x0C */ s16 c;
        /* 0x0E */ s16 d;
        /* 0x10 */ s32 next;
        /* 0x14 */ s32 prev;
        /* 0x18 */ s32 unk18;
        /* 0x1C */ s32 unk1C;
        /* 0x20 */ s32 unk20;
    } TargetNodeInit;
    TargetNodeInit *node = (TargetNodeInit *)(u32)arg0;
    if (node != NULL) {
        node->type = arg1;
        node->flags = 0;
        node->status = 0;
        node->value = arg2;
        node->a = arg3;
        node->b = arg4;
        node->c = arg5;
        node->d = arg6;
        node->status |= 1;
        node->next = arg0;
        node->prev = arg0;
        node->unk18 = 0;
        node->unk1C = 0;
        node->unk20 = 0;
        node->status |= 2;
    }
}

typedef struct TargetGraphNode TargetGraphNode;
typedef s32 (*TargetGraphCallback)(s32, struct TargetGraphNode*);
struct TargetGraphNode {
    u8 pad_00[0x1C];
    TargetGraphCallback unk_1C;
    void* unk_20;
};
// Attaches a callback to node and calls it with event 0.
void UiNode_SetCallback(TargetGraphNode* arg0, TargetGraphCallback arg1, void* arg2) {
    if (arg1 != NULL) {
        arg1 = Util_ConvertAddrToVirtAddr(arg1);
    }

    if (arg0 != NULL) {
        arg0->unk_20 = arg2;
        arg0->unk_1C = arg1;
        if (arg1 != NULL) {
            arg1(0, arg0);
        }
    }
}

void UiTree_InitNode(s32, u8, s32, s16, s16, s16, s16);
// The node makers allocate from pool when it is given, else initialize the node passed in.
/* Allocates a 0x24-byte UI node from pool `arg0` (or uses `arg1` when `arg0` is 0) and initializes it as the type-1 root with id 'ROOT'. Returns the node.
 * Called by UiScript_CmdRoot. */
s32 UiTree_MakeRootNode(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        arg1 = MainPool_AllocAligned(arg0, 0x24, 4);
    }
    if (arg1 != 0) {
        UiTree_InitNode(arg1, 1, 0x524F4F54, 0, 0, 0, 0);
    }
    return arg1;
}

s32 func_8004E3C8(arg0, arg1, arg2, arg3, arg4, arg5, arg6)
s32 arg0;
s32 arg1;
s32 arg2;
s16 arg3;
s16 arg4;
s16 arg5;
s16 arg6;
{
    if (arg0 != 0) {
        arg1 = MainPool_AllocAligned(arg0, 0x24, 4);
    }
    if (arg1 != 0) {
        UiTree_InitNode(arg1, 0, arg2, arg3, arg4, arg5, arg6);
    }
    return arg1;
}

s32 func_8004E438(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17, arg18, arg19, arg20, arg21)
s32 arg0;
s32 arg1;
s32 arg2;
s16 arg3;
s16 arg4;
s16 arg5;
s16 arg6;
s16 arg7;
s16 arg8;
s16 arg9;
s16 arg10;
u16 arg11;
u16 arg12;
u16 arg13;
u16 arg14;
u16 arg15;
u16 arg16;
u16 arg17;
u16 arg18;
s32 *arg19;
s32 *arg20;
s32 *arg21;
{
    if (arg0 != 0) {
        arg1 = MainPool_AllocAligned(arg0, 0x48, 4);
    }
    if (arg1 != 0) {
        unk_func_8004E438 *node = (unk_func_8004E438 *)arg1;

        node->unk_24 = arg7;
        node->unk_26 = arg8;
        node->unk_28 = arg9;
        node->unk_2A = arg10;
        node->unk_2C = arg11;
        node->unk_2E = arg12;
        node->unk_30 = arg13;
        node->unk_32 = arg14;
        node->unk_34 = arg15;
        node->unk_36 = arg16;
        node->unk_38 = arg17;
        node->unk_3A = arg18;
        node->unk_3C = *arg19;
        node->unk_40 = *arg20;
        node->unk_44 = *arg21;
        UiTree_InitNode(arg1, 2, arg2, arg3, arg4, arg5, arg6);
    }
    return arg1;
}

s32 func_8004E52C(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12)
s32 arg0;
s32 arg1;
s32 arg2;
s16 arg3;
s16 arg4;
s16 arg5;
s16 arg6;
u16 arg7;
u16 arg8;
u8 arg9;
u8 arg10;
u8 arg11;
u8 arg12;
{
    if (arg0 != 0) {
        arg1 = MainPool_AllocAligned(arg0, 0x38, 4);
    }
    if (arg1 != 0) {
        unk_func_8004E52C *node = (unk_func_8004E52C *)arg1;

        node->unk_24 = arg7;
        node->unk_26 = arg8;
        node->unk_28 = 1;
        node->unk_29 = arg10;
        node->unk_2A = arg11;
        node->unk_2B = arg12;
        node->unk_2C = -1;
        node->unk_30 = 0xFF;
        node->unk_34 = 0;
        UiTree_InitNode(arg1, 3, arg2, arg3, arg4, arg5, arg6);
        if (arg9 & 1) {
            node->unk_00.unk_01 |= 2;
        }
        if (arg9 & 2) {
            node->unk_00.unk_01 |= 1;
        }
    }
    return arg1;
}

s32 func_8004E610(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13)
s32 arg0;
s32 arg1;
s32 arg2;
s16 arg3;
s16 arg4;
s16 arg5;
s16 arg6;
u16 arg7;
s32 *arg8;
s32 *arg9;
u8 arg10;
u8 arg11;
u16 arg12;
u16 arg13;
{
    if (arg0 != 0) {
        arg1 = MainPool_AllocAligned(arg0, 52, 4);
    }

    if (arg1 != 0) {
        unk_func_8004E610 *node = (unk_func_8004E610 *)arg1;

        node->unk_24 = arg7;
        switch (arg7) {
        case 1:
            node->unk_26 = 10;
            break;
        case 2:
            node->unk_26 = 12;
            break;
        case 4:
            node->unk_26 = 16;
            break;
        case 8:
            node->unk_26 = 20;
            break;
        case 16:
            node->unk_26 = 24;
            break;
        case 32:
            node->unk_26 = 32;
            break;
        default:
            node->unk_26 = -2;
            break;
        }

        node->unk_26 += 2;
        {
            s16 shifted_high = arg11 << 4;
            node->unk_27 = shifted_high | (arg10 & 0xF);
        }
        node->unk_28 = *arg8;
        node->unk_2C = *arg9;
        node->unk_30 = arg12;
        node->unk_32 = arg13;
        UiTree_InitNode(arg1, 4, arg2, arg3, arg4, arg5, arg6);
    }

    return arg1;
}

// Links a new node after the last one at the current depth (or under the parent opened by command 1).
/* Records node `arg0` at the current UI script depth (D_801280A0[D_8012809C]); at depth 0 it becomes the result root D_80128094 if there is none yet, otherwise it is appended as a child of the node recorded one level up.
 * Called by every node-making command of UiScript_Build's command table. */
void UiScript_AttachNode(s32 arg0) {
    s32 index;
    s32 *entry;
    if (arg0 != 0) {
        index = D_8012809C;
        entry = &D_801280A0[index];
        entry[0] = arg0;
        if (index == 0) {
            if (D_80128094 == 0) {
                D_80128094 = arg0;
            }
        } else {
            UiTree_AppendChild((void *)(u32)entry[-1], (void *)(u32)arg0);
        }
    }
}

extern s32 D_80128098; void func_8004E7AC(void) { D_80128098 = 0; }

// Command 1: the nodes that follow are children of the last node made.
/* UI script command 1 (4 bytes): the nodes that follow become children of the last node made (pushes the depth).
 * Slot 1 of UiScript_Build's command table D_80097150. */
void UiScript_CmdOpenChildren(void) {
    s32 i = D_8012809C;
    s32 *table = D_801280A0;
    table[i + 1] = table[i];
    D_8012809C = i + 1;
    D_80128098 += 4;
}

extern s32 D_80128098;
// Command 2: back to the parent's level.
/* UI script command 2 (4 bytes): returns to the parent's level (pops the depth).
 * Slot 2 of UiScript_Build's command table D_80097150. */
void UiScript_CmdCloseChildren(void) {
    D_8012809C -= 1;
    D_80128098 += 4;
}

s32 UiTree_MakeRootNode(s32, s32);

// Command 0xF (0x10 bytes): the root node.
/* UI script command 0xF (0x10 bytes): makes the root node (id 'ROOT') with UiTree_MakeRootNode and attaches it.
 * Slot 0xF of UiScript_Build's command table D_80097150. */
void UiScript_CmdRoot(void) {
    UiScript_AttachNode(UiTree_MakeRootNode(D_80128090, 0));
    D_80128098 += 0x10;
}

s32 func_8004E3C8();
// Command 0x10 (0x10 bytes): a group node.
/* UI script command 0x10 (0x10 bytes): makes a type-0 group node (func_8004E3C8) with the command's id and rectangle and attaches it.
 * Slot 0x10 of UiScript_Build's command table D_80097150. */
void UiScript_CmdGroup(void) {
    struct Command {
        u8 pad_00[4];
        s32 value;
        s16 arg3;
        s16 arg4;
        u16 arg5;
        u16 arg6;
    } *cmd;
    cmd = (struct Command *)(u32)D_80128098;
    UiScript_AttachNode(func_8004E3C8(D_80128090, 0, cmd->value, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6));
    D_80128098 += 0x10;
}

s32 func_8004E438();
// Command 0x11 (0x34 bytes): a panel. 0x10 fill rectangle (4 halfwords), 0x18 four corner images (archive and
// entry halfwords), 0x28 fill color, 0x2C second fill color, 0x30 border color (RGBA).
/* UI script command 0x11 (0x34 bytes): makes a panel node (func_8004E438, type 2) from the command's rectangle, four corner images and colors and attaches it. UiPanelNode_Draw (//@src/4F800.c) fills it and draws its border.
 * Slot 0x11 of UiScript_Build's command table D_80097150. */
void UiScript_CmdPanel(void) {
    struct Command {
        u8 pad_00[4]; s32 value; s16 arg3; s16 arg4; u16 arg5; u16 arg6;
        s16 arg7; s16 arg8; s16 arg9; s16 arg10;
        u16 arg11; u16 arg12; u16 arg13; u16 arg14; u16 arg15; u16 arg16; u16 arg17; u16 arg18;
        s32 local1_value; s32 local2_value; s32 local3_value;
    } *cmd;
    s32 result;
    s32 local1;
    s32 local2;
    s32 local3;
    cmd = (struct Command *)(u32)D_80128098;
    local1 = cmd->local1_value;
    local2 = cmd->local2_value;
    local3 = cmd->local3_value;
    result = func_8004E438(D_80128090, 0, cmd->value, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7, cmd->arg8, cmd->arg9, cmd->arg10, cmd->arg11, cmd->arg12, cmd->arg13, cmd->arg14, cmd->arg15, cmd->arg16, cmd->arg17, cmd->arg18, &local1, &local2, &local3);
    UiScript_AttachNode(result);
    D_80128098 += 0x34;
}

s32 func_8004E52C();
// Command 0x12 (0x18 bytes): an image. 0x10 archive, 0x12 entry, 0x14 flags, 0x15 tiled, 0x16/0x17 tile grid.
/* UI script command 0x12 (0x18 bytes): makes an image node (func_8004E52C, type 3) from the command's archive, entry, flags and tile grid and attaches it. UiImageNode_Draw (//@src/4F800.c) draws it unscaled or tiled.
 * Slot 0x12 of UiScript_Build's command table D_80097150. */
void UiScript_CmdImage(void) {
    struct Command {
        u8 pad_00[4];
        s32 value;
        s16 arg3;
        s16 arg4;
        u16 arg5;
        u16 arg6;
        u16 arg7;
        u16 arg8;
        u8 arg9;
        u8 arg10;
        u8 arg11;
        u8 arg12;
    } *cmd;
    cmd = (struct Command *)(u32)D_80128098;
    UiScript_AttachNode(func_8004E52C(D_80128090, 0, cmd->value, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7, cmd->arg8, cmd->arg9, cmd->arg10, cmd->arg11, cmd->arg12));
    D_80128098 += 0x18;
}

s32 func_8004E610();
s32 func_8004EB1C(s32);
// Command 0x13 (0x24 bytes): a text. 0x10 font size code, 0x14 color, 0x18 second color, 0x1C/0x1D alignment,
// 0x20 archive, 0x22 entry.
/* UI script command 0x13 (0x24 bytes): makes a text node (func_8004E610, type 4) with the font size from func_8004EB1C, the command's colors, alignment and text entry, and attaches it. UiTextNode_Draw (//@src/4F800.c) draws it.
 * Slot 0x13 of UiScript_Build's command table D_80097150. */
void UiScript_CmdText(void) {
    struct Command {
        u8 pad_00[4]; s32 value; s16 arg3; s16 arg4; u16 arg5; u16 arg6;
        s32 shift; s32 local1_value; s32 local2_value; u8 arg10; u8 arg11; u16 pad_1E; u16 arg12; u16 arg13;
    } *cmd;
    s32 shift;
    s32 local1;
    s32 local2;
    cmd = (struct Command *)(u32)D_80128098;
    local1 = cmd->local1_value;
    local2 = cmd->local2_value;
    shift = func_8004EB1C(cmd->shift);
    UiScript_AttachNode(func_8004E610(D_80128090, 0, cmd->value, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, shift, &local1, &local2, cmd->arg10, cmd->arg11, cmd->arg12, cmd->arg13));
    D_80128098 += 0x24;
}

/*
 * Returns value unchanged when value <= 0; otherwise returns 1 << (value + 31). MIPS variable shifts use
 * only the low 5 bits of the count, so for value 1-32 this is 1 << (value - 1) (inferred from the ISA, not
 * checked against a trace).
 * Called by ResourceManager_LoadTextureFile (//@src/4CC20.c) and UiScript_CmdText (same file).
 */
s32 func_8004EB1C(s32 value) { s32 result = value; if (value > 0) result = 1 << (value + 31); return result; }

/*
 * Returns the u16 at arg0.
 * Called by ResourceManager_LoadTextureFile (//@src/4CC20.c).
 */
u16 func_8004EB38(u16 *arg0) { return *arg0; }

/*
 * Returns the size field (unk_00) of the table entry D_80097154[*arg0], which is the size of the command at arg0.
 * Called by ResourceManager_LoadTextureFile (//@src/4CC20.c).
 * PC port (glc_cup_cards.c) walks command lists by adding this size.
 */
s32 func_8004EB40(u16 *arg0) { u16 index = *arg0; return ((unk_D_80097154 *)D_80097154)[index].unk_00; }

/* Runs a UI layout command stream and builds its tree of UI nodes, returning
 * the root. */
s32 UiScript_Build(s32 arg0, s32 arg1) {
    typedef struct CallbackEntry {
        void (*callback)(void);
        s32 unused;
    } CallbackEntry;
    s32 current;
    u16 index;

    D_80128090 = arg0;
    D_80128094 = 0;
    D_80128098 = Util_ConvertAddrToVirtAddr(arg1);
    D_8012809C = 0;
    D_801280A0[0] = 0;
    current = D_80128098;
    if (current != 0) {
        do {
            index = *(u16 *)(u32)current;
            ((CallbackEntry *)D_80097150)[index].callback();
            current = D_80128098;
        } while (current != 0);
    }
    return D_80128094;
}
