#include "229E0.h"
#include "40600.h"


// 0x00: branch and link, saving the node index and return index
void geo_layout_cmd_branch_and_link(void)
{
  s32 p = sGeoCmd;
  s32 i = sGeoStackIndex;
  if (sGeoStackIndex)
  {
  }
  sGeoStack[i] = p + 8;
  sGeoStackIndex = i + 1;
  sGeoStack[sGeoStackIndex] = (sGeoNodeIndex << 16) + sGeoReturnIndex;
  sGeoStackIndex = sGeoStackIndex + 1;
  sGeoReturnIndex = sGeoStackIndex;
  sGeoCmd = (s32) Util_ConvertAddrToVirtAddr(((unk_geo_layout_cmd_branch *) p)->unk_04);
}

// 0x2A: branch and link through a pointer variable
void geo_layout_cmd_2A(void) {
    s32 new_var;
    s32 p = sGeoCmd;
    s32 i = sGeoStackIndex;
    if (sGeoStackIndex)
    {
    }
    new_var = p;
    sGeoStack[i] = p + 8;
    sGeoStackIndex = i + 1;
    sGeoStack[sGeoStackIndex] = (sGeoNodeIndex << 16) + sGeoReturnIndex;
    sGeoStackIndex = sGeoStackIndex + 1;
    sGeoReturnIndex = sGeoStackIndex;
    sGeoCmd = (s32)Util_ConvertAddrToVirtAddr(*((s32 *) (*((s32 **) (new_var + 4)))));
}

// 0x01: end of a layout: return from the last branch and link
/* Geo layout command 0x01 (entry 1 of the command table D_80094BB4): ends a layout by unwinding to the frame of the
 * last branch and link, restoring the saved node index (sGeoNodeIndex), frame base (sGeoReturnIndex) and return address. At the end
 * of the top-level layout the restored address is 0, which stops process_geo_layout. */
void geo_layout_cmd_end(void) {
    s16 temp_v0;
    sGeoStackIndex = sGeoReturnIndex;
    temp_v0 = sGeoStackIndex - 1;
    sGeoStackIndex = temp_v0;
    sGeoReturnIndex = sGeoStack[temp_v0] & 0xFFFF;
    sGeoNodeIndex = (u32)sGeoStack[sGeoStackIndex] >> 16;
    temp_v0 = sGeoStackIndex - 1;
    sGeoStackIndex = temp_v0;
    sGeoCmd = sGeoStack[temp_v0];
}

// 0x02: jump
void geo_layout_cmd_jump(void) {
    unk_geo_layout_cmd_branch *p = (unk_geo_layout_cmd_branch *)(u32)sGeoCmd;
    sGeoCmd = (s32)Util_ConvertAddrToVirtAddr(p->unk_04);
}

// 0x03: branch
/* Geo layout command 0x03 (entry 3 of the command table D_80094BB4): pushes the address of the next command
 * (current + 8) and jumps to the segmented address in the command's second word; geo_layout_cmd_return (0x04) pops it.
 * Operation fully determined by the body. */
void geo_layout_cmd_branch(void) {
    s32 (*command)[2] = (s32 (*)[2])sGeoCmd;
    sGeoStack[sGeoStackIndex] = sGeoCmd + 8;
    sGeoStackIndex++;
    sGeoCmd = (s32)Util_ConvertAddrToVirtAddr((*command)[1]);
}

// 0x27: branch through a pointer variable
void geo_layout_cmd_27(void)
{
    s32 new_var;
    s32 i = sGeoStackIndex;
    s32 p = sGeoCmd;
    new_var = p;
    sGeoStack[i] = p + 8;
    if (sGeoCmd)
    {
    }
    sGeoStackIndex = i + 1;
    sGeoCmd = (s32)Util_ConvertAddrToVirtAddr(*((s32 *) (*((s32 **) (new_var + 4)))));
}

// 0x04: return
void geo_layout_cmd_return(void) { s16 temp_v0; temp_v0 = sGeoStackIndex - 1; sGeoStackIndex = temp_v0; sGeoCmd = sGeoStack[temp_v0]; }

void geo_layout_cmd_open_node(void) {
    s32 i = sGeoNodeIndex;
    s32 *table = sGeoNodeList;
    table[i + 1] = table[i];
    sGeoNodeIndex = i + 1;
    sGeoCmd += 4;
}

void geo_layout_cmd_close_node(void) {
    sGeoNodeIndex--;
    sGeoCmd += 4;
}

/* Adds a node created by a geo layout command to the current parent (or makes
 * it the root) and records it in the node list. Same as Stadium 1's
 * register_graph_node. */
void register_graph_node(void *arg0) {
    s32 *entry;
    s16 index;
    if (arg0 != NULL) {
        index = sGeoNodeIndex;
        entry = &sGeoNodeList[index];
        *entry = (s32)arg0;
        if (index == 0) {
            if (D_80126454 == NULL) {
                D_80126454 = arg0;
            }
        } else {
            GraphNode_AppendChild(entry[-1], arg0);
        }
    }
}

void geo_layout_cmd_attach_node(void) {
    struct Cmd {
        u8 pad[4];
        void *child;
    } *cmd;

    cmd = (struct Cmd *)(u32)sGeoCmd;
    register_graph_node(cmd->child);
    sGeoCmd += 8;
}

/* Geo layout command 0x08 (entry 8 of the command table D_80094BB4): sets the callback and callback data of the
 * current node (sGeoNodeList[sGeoNodeIndex]) with GeoNode_SetCallback, then advances 12 bytes. Operation fully determined by
 * the body. */
void geo_layout_cmd_set_callback(void) {
    S1_unk_D_800ABE00_cmd8 *cmd = (S1_unk_D_800ABE00_cmd8 *)(u32)sGeoCmd;
    S1_GraphNode *node = (S1_GraphNode *)sGeoNodeList[sGeoNodeIndex];
    if (node != NULL) {
        GeoNode_SetCallback(node, cmd->callback, cmd->callbackData);
    }
    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd8);
}

/* Geo layout command: creates a container node. Same as Stadium 1's
 * geo_layout_cmd_create_container. */
void geo_layout_cmd_create_container(void) {
    register_graph_node(GeoNode_CreateContainer(sGeoPool, NULL));
    sGeoCmd += 4;
}

void geo_layout_cmd_create_reference(void) {
    struct Cmd {
        u8 pad[4];
        S1_GraphNode *reference;
    } *cmd;

    cmd = (struct Cmd *)(u32)sGeoCmd;
    register_graph_node(GeoNode_CreateWithReference(sGeoPool, NULL, cmd->reference));
    sGeoCmd += 8;
}

/* Geo layout command: creates a camera node from the command's viewport, field
 * of view, look-at point, distance and angles. Same as Stadium 1's
 * geo_layout_cmd_create_camera. */
void geo_layout_cmd_create_camera(void) {
    S1_unk_D_800ABE00_cmdB *cmd = (S1_unk_D_800ABE00_cmdB *)(u32)sGeoCmd;
    S1_unk_D_86002F34_00C *node = GeoNode_CreateCamera(sGeoPool, NULL, (s16)cmd->viewportX, (s16)cmd->viewportY, cmd->viewportWidth, cmd->viewportHeight);
    if (node != NULL) {
        node->unk_24.fovy = (f32)cmd->fovy;
        Vec3f_FromVec3s(&node->unk_60.at, &cmd->lookAt);
        Camera_ComputeEyeFromAngles(&node->unk_60.at, &node->unk_60.eye, (f32)cmd->eyeDistance, (cmd->yaw << 15) / 180, (cmd->pitch << 15) / 180);
    }
    register_graph_node(node);
    sGeoCmd += 0x18;
}

void geo_layout_cmd_create_type3(void) {
    struct Cmd {
        u8 command;
        u8 pad;
        s16 value;
    } *cmd;

    cmd = (struct Cmd *)(u32)sGeoCmd;
    register_graph_node(GeoNode_CreateType3((S1_MemoryBlock *)sGeoPool, NULL, cmd->value));
    sGeoCmd += 4;
}

void geo_layout_cmd_create_type4(void) {
    struct Cmd {
        u8 command;
        u8 pad;
        s16 value;
    } *cmd;

    cmd = (struct Cmd *)(u32)sGeoCmd;
    register_graph_node(GeoNode_CreateType4((S1_MemoryBlock *)sGeoPool, NULL, cmd->value));
    sGeoCmd += 4;
}

void geo_layout_cmd_create_ortho(void) {
    struct Cmd {
        u8 command;
        u8 pad;
        s16 value;
    } *cmd;

    cmd = (struct Cmd *)(u32)sGeoCmd;
    register_graph_node(GeoNode_CreateOrtho(sGeoPool, 0, cmd->value));
    sGeoCmd += 4;
}

void geo_layout_cmd_create_perspective(void) {
    struct Cmd {
        u8 command;
        u8 pad;
        s16 value;
    } *cmd;

    cmd = (struct Cmd *)(u32)sGeoCmd;
    register_graph_node(GeoNode_CreatePerspective(sGeoPool, 0, cmd->value));
    sGeoCmd += 4;
}

void geo_layout_cmd_create_background(void) {
    struct TargetCmd16 { u8 cmd; u8 r; u8 g; u8 b; } *cmd;
    cmd = (struct TargetCmd16 *)(u32)sGeoCmd;
    register_graph_node(GeoNode_CreateBackground(sGeoPool, NULL, cmd->r, cmd->g, cmd->b));
    sGeoCmd += sizeof(struct TargetCmd16);
}

void geo_layout_cmd_create_clear_depth(void) {
    register_graph_node((void *)(S1_uintptr_t)GeoNode_CreateClearDepth((s32)(S1_uintptr_t)sGeoPool, 0));
    sGeoCmd += 4;
}

void geo_layout_cmd_noop(void) {
}

void geo_layout_cmd_create_fog(void) {
    S1_unk_D_800ABE00_cmd13* cmd = (S1_unk_D_800ABE00_cmd13*)sGeoCmd;

    register_graph_node(GeoNode_CreateFog((s32)(S1_uintptr_t)sGeoPool, NULL, cmd->fogNear, cmd->fogFar, cmd->r, cmd->g, cmd->b, 0xFF));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd13);
}

void geo_layout_cmd_create_light(void) {
    S1_unk_D_800ABE00_cmd14 *cmd = (S1_unk_D_800ABE00_cmd14 *)(u32)sGeoCmd;
    register_graph_node(GeoNode_CreateLight(sGeoPool, NULL, (cmd->pitch << 15) / 180, (cmd->yaw << 15) / 180, cmd->r, cmd->g, cmd->b, cmd->a));
    sGeoCmd += 12;
}

void geo_layout_cmd_28(void) {
    S1_GraphNode *node = (S1_GraphNode *)sGeoNodeList[sGeoNodeIndex];
    if (node != NULL) {
        node->unk_02 |= 1;
    }
    sGeoCmd += 4;
}

void geo_layout_cmd_29(void) {
    register_graph_node((void *)(S1_uintptr_t)GeoNode_CreateUpdateLights((s32)(S1_uintptr_t)sGeoPool, 0));
    sGeoCmd += 4;
}

 void geo_layout_cmd_skip(void) { sGeoCmd += 0xC; }

void geo_layout_cmd_create_ambient_light(void) {
    S1_unk_D_800ABE00_cmd16* cmd = (S1_unk_D_800ABE00_cmd16*)sGeoCmd;

    register_graph_node(GeoNode_CreateAmbientLight(sGeoPool, NULL, cmd->r, cmd->g, cmd->b));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd16);
}

// 0x17: model context: three counts and the tables they size.
void geo_layout_cmd_17(void) {
    s32 var_v1;

    var_v1 = 0;
    if (((unk_geo_layout_cmd_17 *)sGeoCmd)->unk_01 & 1) {
        var_v1 = 1;
    }
    register_graph_node(GeoNode_CreateModelContext(sGeoPool, 0, ((unk_geo_layout_cmd_17 *)sGeoCmd)->unk_02, ((unk_geo_layout_cmd_17 *)sGeoCmd)->unk_08, (s32)((unk_geo_layout_cmd_17 *)sGeoCmd)->unk_04, ((unk_geo_layout_cmd_17 *)sGeoCmd)->unk_0C, (s32)((unk_geo_layout_cmd_17 *)sGeoCmd)->unk_06, ((unk_geo_layout_cmd_17 *)sGeoCmd)->unk_10, var_v1));
    sGeoCmd += 0x14;
}

void geo_layout_cmd_create_shadow(void) {
    S1_unk_D_800ABE00_cmd18* cmd = (S1_unk_D_800ABE00_cmd18*)sGeoCmd;

    register_graph_node(GeoNode_CreateShadow(sGeoPool, NULL, cmd->unk_01, cmd->unk_04, cmd->unk_06, cmd->unk_02));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd18);
}

void geo_layout_cmd_create_cull_distance(void) {
    S1_unk_D_800ABE00_cmd19* cmd = (S1_unk_D_800ABE00_cmd19*)sGeoCmd;

    register_graph_node(GeoNode_CreateCullDistance(sGeoPool, NULL, cmd->nearDistance, cmd->farDistance));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd19);
}

void geo_layout_cmd_create_switch_case(void) {
    S1_unk_D_800ABE00_cmd1A* cmd = (S1_unk_D_800ABE00_cmd1A*)sGeoCmd;

    register_graph_node(GeoNode_CreateSwitchCase(sGeoPool, NULL, cmd->unk_01, cmd->caseIndex));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd1A);
}

void geo_layout_cmd_create_translate_rotate(void) {
    S1_Vec3s sp30;
    S1_Vec3f sp24;
    UNUSED s32 pad;
    S1_unk_D_800ABE00_cmd1B* cmd = (S1_unk_D_800ABE00_cmd1B*)sGeoCmd;

    Vec3f_FromVec3s(&sp24, &cmd->translation);
    Vec3s_SetComponents(&sp30, (cmd->rotX << 0xF) / 180, (cmd->rotY << 0xF) / 180, (cmd->rotZ << 0xF) / 180);
    register_graph_node(GeoNode_CreateTranslateRotate(sGeoPool, NULL, &sp24, &sp30));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd1B);
}

void geo_layout_cmd_create_scale(void) {
    S1_Vec3f sp24;
    S1_unk_D_800ABE00_cmd1C* cmd = (S1_unk_D_800ABE00_cmd1C*)sGeoCmd;

    sp24.x = cmd->scaleX / 65536.0f;
    sp24.y = cmd->scaleY / 65536.0f;
    sp24.z = cmd->scaleZ / 65536.0f;
    register_graph_node(GeoNode_CreateScale(sGeoPool, NULL, &sp24));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd1C);
}

void geo_layout_cmd_create_animated_part(void) {
    S1_Vec3f sp3C;
    s16 var_a3 = 1;
    S1_unk_D_800ABE00_cmd1D* cmd = (S1_unk_D_800ABE00_cmd1D*)sGeoCmd;

    sp3C.x = cmd->translateX / 65536.0f;
    sp3C.y = cmd->translateY / 65536.0f;
    sp3C.z = cmd->translateZ / 65536.0f;

    if (cmd->flags & 1) {
        var_a3 = 0;
    }

    if (cmd->flags & 2) {
        var_a3 |= 2;
    }

    register_graph_node(
        GeoNode_CreateAnimatedPart(sGeoPool, NULL, cmd->partIndex, var_a3, cmd->animIndex, &cmd->rotationA, &cmd->rotationB, &sp3C));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd1D);
}

void geo_layout_cmd_create_display_list_part(void) {
    S1_unk_D_800ABE00_cmd1E* cmd = (S1_unk_D_800ABE00_cmd1E*)sGeoCmd;

    register_graph_node(GeoNode_CreateDisplayListPart(sGeoPool, NULL, cmd->partIndex, cmd->displayList, cmd->unk_02));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd1E);
}

void geo_layout_cmd_create_model_part(void) {
    S1_Vec3s sp40;
    S1_Vec3f sp34;
    S1_Vec3f sp28;
    S1_unk_D_86002F58_004_000* tmp;
    S1_unk_D_800ABE00_cmd1F* cmd = (S1_unk_D_800ABE00_cmd1F*)sGeoCmd;

    Vec3f_FromVec3s(&sp34, &cmd->position);

    sp28.x = cmd->scaleX / 100.0f;
    sp28.y = cmd->scaleY / 100.0f;
    sp28.z = cmd->scaleZ / 100.0f;

    Vec3s_SetComponents(&sp40, (cmd->rotX << 0xF) / 180, (cmd->rotY << 0xF) / 180, (cmd->rotZ << 0xF) / 180);
    tmp = GeoNode_CreateModelPart(sGeoPool, NULL, cmd->modelIndex, &sp34, &sp40, &sp28);
    register_graph_node(tmp);

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd1F);
}

void geo_layout_cmd_create_display_list_matrix(void) {
    S1_Vec3f sp34;
    S1_Vec3s sp2C;
    void *node;
    S1_unk_D_800ABE00_cmd20 *cmd = (S1_unk_D_800ABE00_cmd20 *)sGeoCmd;
    Vec3f_FromVec3s(&sp34, &cmd->position);
    Vec3s_SetComponents(&sp2C, (cmd->rotX << 15) / 180, (cmd->rotY << 15) / 180, (cmd->rotZ << 15) / 180);
    node = GeoNode_CreateDisplayListMatrixFromTransform((s32)sGeoPool, 0, cmd->partIndex, (s32)cmd->displayList, (s32)&sp34, (s32)&sp2C);
    register_graph_node(node);
    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd20);
}

void geo_layout_cmd_create_billboard(void) {
    S1_Vec3f sp2C;
    S1_unk_D_86002F34_alt9* tmp;
    S1_unk_D_800ABE00_cmd21* cmd = (S1_unk_D_800ABE00_cmd21*)sGeoCmd;

    Vec3f_FromVec3s(&sp2C, &cmd->position);
    tmp = GeoNode_CreateBillboard(sGeoPool, NULL, cmd->partIndex, cmd->displayList, &sp2C, cmd->scale / 65536.0f);
    register_graph_node(tmp);

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd21);
}

void geo_layout_cmd_create_display_list(void) {
    S1_unk_D_800ABE00_cmd22* cmd = (S1_unk_D_800ABE00_cmd22*)sGeoCmd;

    register_graph_node(GeoNode_CreateDisplayList(sGeoPool, NULL, cmd->partIndex, cmd->displayList));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd22);
}

void geo_layout_cmd_create_shadow_texture(void) {
    S1_unk_D_800ABE00_cmd23* cmd = (S1_unk_D_800ABE00_cmd23*)sGeoCmd;

    register_graph_node(GeoNode_CreateShadowTexture(sGeoPool, NULL, cmd->colorOverrideFlag, cmd->eventFrame, cmd->displayList, cmd->textureIndex1, cmd->textureIndex2,
                                cmd->r, cmd->g, cmd->b, cmd->a));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd23);
}

void geo_layout_cmd_create_anchor(void) {
    S1_unk_D_800ABE00_cmd24* cmd = (S1_unk_D_800ABE00_cmd24*)sGeoCmd;

    register_graph_node(GeoNode_CreateAnchor(sGeoPool, NULL, cmd->anchorId));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd24);
}

void geo_layout_cmd_set_node_flag4(void) {
    u8 *entry = (u8 *)sGeoNodeList[sGeoNodeIndex];
    if (entry != 0) { entry[2] |= 4; }
    sGeoCmd += 4;
}

void geo_layout_cmd_create_group(void) {
    S1_unk_D_800ABE00_cmd26* cmd = (S1_unk_D_800ABE00_cmd26*)sGeoCmd;

    register_graph_node(GeoNode_CreateGroup(sGeoPool, NULL, cmd->unk_01, cmd->unk_04, cmd->unk_06, cmd->unk_08, cmd->unk_0A,
                                cmd->unk_02, cmd->unk_03, cmd->unk_0C, cmd->r, cmd->g, cmd->b, cmd->a));

    sGeoCmd += sizeof(S1_unk_D_800ABE00_cmd26);
}

void *process_geo_layout(S1_MemoryBlock *pool, void *script) {
    D_80126454 = NULL;
    sGeoNodeIndex = 0;
    sGeoStackIndex = 2;
    sGeoReturnIndex = 2;
    sGeoCmd = (s32)Util_ConvertAddrToVirtAddr(script);
    sGeoPool = (S1_MainPoolState *)pool;
    D_80094BB0 = 0;
    sGeoNodeList[0] = 0;
    sGeoStack[0] = 0;
    sGeoStack[1] = 0;
    while (sGeoCmd != 0) {
        D_80094BB4[*((u8 *)(u32)sGeoCmd)]();
    }
    return D_80126454;
}

