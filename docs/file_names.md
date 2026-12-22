# Proposed file names

A proposal, not a record of decisions: no file has been renamed. It covers all 490 `.c` files under `src/`; text and code were read at
`ff37094`. Delete a row once its file is renamed or the proposal is rejected, and delete this page when it is empty.

- New names use the Stadium 1 decomp's style: snake case, prefixed with the directory inside `src/fragments/`. The
  directory stays the same. "Stadium 1" in a row means a similar file in `pokestadium` or `pokestadium0`.
- **high** (293): the name follows from named functions, a matching Stadium 1 file, or text the file prints.
  **medium** (164): inferred from what the code does. **low** (20): a guess, or the purpose is unclear.
- "Text bank N" is the first argument of `Text_GetString`; bank text was decoded from the US ROM. "Page N" is the
  Academy's page id in `fragment44_1EE290.c`.
- Evidence is static: source, ROM text and the Stadium 1 decomp. Nothing was checked at runtime for this page.

## Files that keep their name

- `src/main.c`, `src/dp_intro.c`, `src/audio_cue_dispatch.c`, `src/legacy_link_aliases.c`
- All of `src/libaudio/` (9 files) and `src/libgsm/decode.c`
- Outside `src/`: `lib/ultralib/` keeps its upstream names, and the `.c` files in `tools/` are not game code

## `src/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `21C0.c` | `jp_dp_intro.c` | medium | JP-only counterpart of `dp_intro.c` (linked only in the JP build) |
| `2CA0.c` | `memmap.c` | high | Stadium 1 `memmap.c` |
| `3280.c` | `memory_main.c` | high | `main_pool_*`; Stadium 1 `memory_main.c` |
| `3A00.c` | `memory.c` | high | `mem_pool_*`; Stadium 1 `memory.c` |
| `3E40.c` | `util.c` | high | Stadium 1 `util.c` |
| `4420.c` | `asset_loader.c` | medium | DMA, Yay0, archive and JPEG loading; counterpart of Stadium 1 `jpeg_stream.c` |
| `57C0.c` | `scheduler.c` | high | Stadium 1 `scheduler.c` |
| `62E0.c` | `soft_reset.c` | high | `SoftReset_*`; Stadium 1 `reset.c` |
| `6670.c` | `controller.c` | high | `Cont_*`; Stadium 1 `controller.c` |
| `7140.c` | `storage.c` | high | `Storage_*` SRAM, ROM and flash; also RSP init and the DMA queue |
| `78D0.c` | `gfx_buffer.c` | high | `Gfx_*DisplayListBuffer`; Stadium 1 has `gfx_buffer.c` |
| `7A50.c` | `gfx_rect.c` | high | Stadium 1 `gfx_rect.c` |
| `8470.c` | `stage_loader.c` | high | Stadium 1 `stage_loader.c` |
| `95C0.c` | `text_renderer.c` | high | `TextRenderer_*`, `HAL_Printf` |
| `9E00.c` | `crash_screen.c` | high | Stadium 1 `crash_screen.c` |
| `AC80.c` | `profiler.c` | high | Stadium 1 `profiler.c` |
| `BF50.c` | `math_util.c` | high | Stadium 1 `math_util.c` |
| `C180.c` | `hal_libc.c` | high | Stadium 1 `hal_libc.c` |
| `C1E0.c` | `jp_functions.c` | medium | JP-only functions from many address ranges; better split than renamed |
| `C290.c` | `gb_pak_port_stub.c` | medium | One stub that `GbPak_InitializePorts` calls for port 3 |
| `C2C0.c` | `hand_asm.c` | low | No C functions; only holds hand-written assembly |
| `C380.c` | `jpegutils.c` | high | Stadium 1 `jpegutils.c` |
| `C890.c` | `jpeg_decoder.c` | high | Stadium 1 `jpeg_decoder.c` |
| `208A0.c` | `audio_stream.c` | high | `AudioStream_*`; Stadium 1 `audio_stream*.c` |
| `226C0.c` | `audio_task.c` | high | `Audio_InitPlayers`, `Audio_BuildSchedulerTask`, `Audio_Update` |
| `229E0.c` | `audio_bgm.c` | high | `Audio_PlayMusic`, `Audio_FadeOutMusic` |
| `23D10.c` | `audio_indexed_sfx.c` | low | One function: picks a sound effect by index from a 62-entry table |
| `23DA0.c` | `audio_move_sfx.c` | high | `Audio_PlayMoveSound`, move fade-out timer |
| `24610.c` | `audio_battle_sfx.c` | high | `Audio_PlayBattleSfx`, `Audio_StopBattleSfx` |
| `25080.c` | `audio_cry.c` | high | `Audio_PlayCry`, `Audio_IsCryPlaying`; Stadium 1 has `cry.c` |
| `254A0.c` | `audio_voice_cue.c` | high | `Audio_PlayVoiceCue`, voice cue cache |
| `25B20.c` | `audio_command_preset.c` | high | `Audio_ApplyCommandPreset`, `Audio_SetPreset` |
| `26850.c` | `audio_global_control.c` | medium | Sound mode, fade out all, mute all, pre-NMI |
| `269B0.c` | `audio_gb_stream.c` | high | `Audio_BuildGbStreamInstrument`, `Audio_PlayGbCry` |
| `26CC0.c` | `audio_mode.c` | high | `Audio_StartModeChange`, `Audio_SelectStageAudioConfig` |
| `27590.c` | `audio_sound_event.c` | high | Sound event engine: `Audio_BuildAndDispatchSoundEvent`, `Audio_PlaySoundForPlayer` |
| `28D40.c` | `audio_deferred_sound.c` | high | `Audio_QueueDeferredSound`, `Audio_UpdateDeferredSounds` |
| `290C0.c` | `announcer.c` | high | `Announcer_*`: battle commentary queue |
| `325D0.c` | `gb_audio_render.c` | high | Stadium 1 `gb_audio_render.c` |
| `33A40.c` | `gb_audio_channel_update.c` | high | `GbAudio_UpdateChannels`, `GbAudio_WriteChannelRegisters` |
| `340C0.c` | `gb_audio.c` | high | GB sound command interpreter (`GbAudio_Cmd*`), used for Pokedex cries; not the GB Tower emulator |
| `35BE0.c` | `rom_device.c` | high | Stadium 1 `rom_device.c` |
| `35D40.c` | `language_mode.c` | high | Only `Game_GetLanguageMode` |
| `35D60.c` | `audio_thread.c` | high | `Audio_ThreadMain`, `Thread4_CreateThread` |
| `36220.c` | `rom_table.c` | high | `RomTable_Load`, `RomTable_GetArchiveAddress` |
| `36300.c` | `matrix.c` | high | 33 functions match Stadium 1 `matrix.c`; also vector, step and color helpers |
| `38A00.c` | `geo_node.c` | high | Stadium 1 `geo_node.c` |
| `39C70.c` | `geo_render.c` | high | 29 functions match Stadium 1 `geo_render.c` |
| `3D630.c` | `geo_render_material.c` | high | Material half of Stadium 1 `geo_render.c`: combine mode, fog, prim color |
| `3EA20.c` | `model_animation.c` | high | Stadium 1 `model_animation.c`, `model_animation_events.c` |
| `3FBE0.c` | `model_renderer.c` | high | Stadium 1 `model_renderer.c` |
| `40600.c` | `geo_layout.c` | high | Stadium 1 `geo_layout.c` |
| `41B60.c` | `scene_loader.c` | high | `SceneLoader_*`; counterpart of Stadium 1 `display_object_textures.c` |
| `43700.c` | `model_preview.c` | high | `ModelPreview_*`; counterpart of Stadium 1 `poke_icon_preview.c` |
| `44300.c` | `poke_icon.c` | high | Stadium 1 `poke_icon.c` |
| `44E70.c` | `graphics_textures.c` | high | Stadium 1 `graphics_textures.c` |
| `47580.c` | `font.c` | high | `Font_*`, plus the `Text_*` markup tags |
| `4AAD0.c` | `input_repeat.c` | high | `Input_GetRepeatedDPad` |
| `4AC10.c` | `ui_graphics.c` | high | Stadium 1 `ui_graphics.c` |
| `4C2E0.c` | `species_model.c` | high | `SpeciesModel_*`, `SpeciesTable_*`, `IconPose_*` tables |
| `4CC20.c` | `resource_manager.c` | high | `ResourceManager_*`, `Texture_*`, `Text_GetString` |
| `4EE50.c` | `ui_script.c` | high | `UiScript_Cmd*` layout interpreter |
| `4F800.c` | `ui_tree.c` | medium | `UiNode_*`, `UiTree_*` |
| `51300.c` | `gb_tower.c` | high | `GbTower_*`: starts, runs and stops the Game Boy emulator |
| `517E0.c` | `save_data.c` | high | `Save_*`; Stadium 1 `save_data.c` |
| `56F90.c` | `gb_pak.c` | high | `GbPak_*` Transfer Pak access; counterpart of Stadium 1 `gb_tower.c` |
| `585D0.c` | `gb_save.c` | high | `GbSave_*`: Gen 1 and Gen 2 save files |
| `615D0.c` | `gb_data.c` | high | `GbText_*`, `GbMon_*`, `GbData_*`; Stadium 1 `gb_data.c` |
| `638E0.c` | `move_data.c` | high | `Move_Get*` |
| `63CF0.c` | `type_chart.c` | high | `Type_GetEffectiveness` |
| `641E0.c` | `pokemon_data.c` | medium | `Pokemon_*` base stats, learnsets and legality; also `Item_GetName` |
| `654A0.c` | `room_decor_sprites.c` | high | `RoomDecor_*Sprite*` |
| `65820.c` | `game_state.c` | high | `Game_SetState`, `Game_Thread`; Stadium 1 `game_state.c` |
| `65E20.c` | `state_title.c` | high | `Game_State01_TitleLoop`, `Title_RunAttractDemo` |
| `66720.c` | `state_boot.c` | high | Only `Game_State17_Boot`, which sets state 1 after the N64 logo fragment |
| `667B0.c` | `state_02.c` | low | Only `Game_State02_Run`; the state's purpose is not established |
| `66990.c` | `state_stadium_select.c` | high | `Game_State03_StadiumSelect` |
| `66B50.c` | `state_gb_tower.c` | high | `Game_State04_GbTower` |
| `66DF0.c` | `state_academy.c` | high | `Game_State06_Academy` |
| `672F0.c` | `state_my_room.c` | high | `Game_State07_MyRoom` |
| `674C0.c` | `state_12_nop.c` | high | Only `Game_State12_Nop` |
| `674D0.c` | `state_stadium.c` | high | `Game_State08_Stadium` |
| `67F00.c` | `state_gym_leader_castle.c` | high | `Game_State09_GymLeaderCastle` |
| `68F90.c` | `state_event_battle.c` | high | `Game_State13_EventBattle` |
| `69650.c` | `state_free_battle.c` | high | `Game_State16_FreeBattle` |
| `69F70.c` | `state_battle_now.c` | medium | `Game_State14_BattleNow`; also the ending, prize award and state 15 |
| `6AA10.c` | `state_18.c` | low | `Game_State18_Run` and padding stubs; purpose not established |
| `6AA80.c` | `battle_setup.c` | high | `BattleSetup_*` |
| `6DDA0.c` | `flag_group.c` | high | `FlagGroup_GetHalfwordPtr` |
| `6DEC0.c` | `frame_counter.c` | medium | `FrameCounter_Update`; also states 5 and 19 |
| `6E850.c` | `model_vertex.c` | high | `Model_*Vertex*`: vertex blending and deformation |
| `71E10.c` | `battle_rules.c` | high | `Rules_*`, `BattleRules_GetPreset` |
| `72540.c` | `model_library.c` | medium | `ModelLibrary_InitLoadTable` |
| `72720.c` | `preset_roster.c` | high | `Party_FromPresetRoster` |
| `728D0.c` | `preset_pokemon.c` | medium | `Pokemon_FromPresetRecord`, `BitArray_Test` |
| `72C30.c` | `state_minigames.c` | high | `Game_State10_MiniGames` and `Minigame_*` session setup |
| `73C80.c` | `team_order_copy.c` | low | Four copy helpers for a 476-byte team record used by battle order select |
| `74020.c` | `name_order.c` | high | `Species_GetByNameRank` and the move and item equivalents |

## `src/fragments/`, one file per directory

"Directory name kept" means the existing directory name is reused and was not re-checked.

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `analog_clock/fragment5_code.c` | `analog_clock.c` | medium | Directory name kept |
| `battle_engine_support/fragment27_code.c` | `battle_engine_support_particle_math.c` | medium | `ParticleMath_*` helpers |
| `battle_preview_ai/fragment81_code.c` | `battle_preview_ai_team_generator.c` | medium | Random team builder (`HeldItem_ForSpecies`, `MovePools_ClassifyLearnable`); the directory name looks wrong too |
| `battle_rules_viewer/fragment83_code.c` | `battle_rules_viewer.c` | high | Text bank 21 (rules viewer) |
| `battle_setup_ui_support/fragment18_code.c` | `battle_setup_ui_support.c` | low | Shared battle setup widgets; not read in detail |
| `chansey_game/fragment56_code.c` | `chansey_game.c` | medium | Directory name kept |
| `cleffa_game/fragment59_code.c` | `cleffa_game.c` | medium | Directory name kept |
| `credits/fragment66_code.c` | `credits.c` | high | Text bank 53 (credits) |
| `debug_ai_editor/fragment76_code.c` | `debug_ai_editor.c` | high | Entry in the debug menu (text bank 66) |
| `debug_backup_editor/fragment71_code.c` | `debug_backup_editor.c` | high | Entry in the debug menu (text bank 66) |
| `debug_clock_editor/fragment41_code.c` | `debug_clock_editor.c` | high | Entry in the debug menu (text bank 66) |
| `debug_creating_icon/fragment72_code.c` | `debug_creating_icon.c` | high | Entry in the debug menu (text bank 66) |
| `debug_gb_sram_editor/fragment78_code.c` | `debug_gb_sram_editor.c` | high | Entry in the debug menu (text bank 66) |
| `debug_item_editor/fragment42_code.c` | `debug_item_editor.c` | high | Entry in the debug menu (text bank 66) |
| `debug_making_vs/fragment84_code.c` | `debug_making_vs.c` | high | Entry in the debug menu; text bank 75 |
| `debug_menu/fragment68_code.c` | `debug_menu.c` | high | Text bank 66 (debug menu) |
| `debug_message_debug/fragment85_code.c` | `debug_message_debug.c` | high | Entry in the debug menu; text bank 74 |
| `debug_model_viewer/fragment69_code.c` | `debug_model_viewer.c` | high | Entry in the debug menu (text bank 66) |
| `debug_music_room/fragment73_code.c` | `debug_music_room.c` | high | Entry in the debug menu (text bank 66) |
| `debug_ogawanoyu/fragment75_code.c` | `debug_ogawanoyu.c` | high | Entry in the debug menu (text bank 66) |
| `debug_pokemon_editor/fragment77_code.c` | `debug_pokemon_editor.c` | high | Entry in the debug menu (text bank 66) |
| `debug_registered_pokemon_editor/fragment9_code.c` | `debug_registered_pokemon_editor.c` | high | Entry in the debug menu (text bank 66) |
| `debug_screen_viewer/fragment70_code.c` | `debug_screen_viewer.c` | high | Entry in the debug menu (text bank 66) |
| `debug_trainer_viewer/fragment74_code.c` | `debug_trainer_viewer.c` | high | Entry in the debug menu (text bank 66) |
| `delibird_game/fragment60_code.c` | `delibird_game.c` | medium | Directory name kept |
| `demo_battle_driver/fragment86_code.c` | `demo_battle_driver.c` | medium | Builds random level 100 teams (`Pokemon_GenerateLevel100`) for the attract battle |
| `eevee_game/fragment61_code.c` | `eevee_game.c` | medium | Directory name kept |
| `free_battle_rules/fragment6_code.c` | `free_battle_rules.c` | high | Text bank 44 (free battle) |
| `gameboy_debug/fragment62_code.c` | `gameboy_debug.c` | low | Directory name kept; not read in detail |
| `golbat_game/fragment49_code.c` | `golbat_game.c` | medium | Directory name kept |
| `lab_pc_support/fragment36_code.c` | `lab_pc_support_name_entry.c` | high | Name entry keyboard (text bank 36) |
| `lab_ui_support/fragment37_code.c` | `lab_ui_support_pokemon_summary.c` | high | Pokémon summary and move details (text bank 38) |
| `minigame_physics_support/fragment65_code.c` | `minigame_physics_support.c` | medium | Vector math; Stadium 1 `vector_math.c` |
| `minigame_shared_graphics/fragment2_code.c` | `minigame_shared_graphics.c` | medium | Pulsing models and debug readouts for four mini-games |
| `minigame_shared_math/fragment3_code.c` | `minigame_shared_math_pak_save_message.c` | medium | Not math: Transfer Pak save handshake behind a message box |
| `move_relearner_scene/fragment57_code.c` | `move_relearner_scene.c` | high | Text bank 73 (move relearner) |
| `move_relearner_select/fragment8_code.c` | `move_relearner_select.c` | medium | Move type, power and accuracy labels; directory name kept |
| `my_room_decor/fragment87_code.c` | `my_room_decor.c` | high | `RoomDecor_SetBed`, `RoomDecor_SetCarpet` |
| `mystery_gift_support/fragment88_code.c` | `mystery_gift_support.c` | high | `MysteryGift_Roll*`, `MysteryGift_ReceiveReward` |
| `n64_logo/fragment15_code.c` | `n64_logo.c` | medium | Directory name kept |
| `pichu_game/fragment54_code.c` | `pichu_game.c` | medium | Directory name kept |
| `pokedex_area_map/fragment46_code.c` | `pokedex_area_map.c` | high | Text bank 43 (area map) |
| `pokedex_model_viewer/fragment33_code.c` | `pokedex_model_viewer.c` | medium | Directory name kept |
| `prize_pokemon_award/fragment58_code.c` | `prize_pokemon_award.c` | high | Run by `Game_RunPrizeAward` |
| `room_of_legend/fragment28_code.c` | `room_of_legend.c` | medium | Only `fragment28_main`; directory name kept |
| `togepi_game/fragment55_code.c` | `togepi_game.c` | medium | Directory name kept |
| `transfer_pak_error/fragment23_code.c` | `transfer_pak_error.c` | medium | Directory name kept |

## `src/fragments/academy_shared_library/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment43_1E5A10.c` | `academy_shared_library_widgets.c` | medium | Clipped textures, overlays, scroll lists used by the academy and quiz |
| `fragment43_1EC950.c` | `academy_shared_library_particle_burst.c` | medium | Particle spawn, update and draw only |

## `src/fragments/area_select/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment17_10F9E0.c` | `area_select_main.c` | high | `AreaSelect_Main` |
| `fragment17_10FFC0.c` | `area_select_gb_ports.c` | high | Controller and Game Pak status per port, glow colors |
| `fragment17_113A60.c` | `area_select_message_window.c` | high | `AreaSelect_DrawMessageAndSubmenu`; also gate portals |
| `fragment17_1154C0.c` | `area_select_node_callbacks.c` | high | All functions are `*NodeCb`/`*Cb` UI callbacks |
| `fragment17_1162A0.c` | `area_select_scene.c` | high | `AreaSelect_DrawScene`, fades, exit delay |
| `fragment17_118870.c` | `area_select_cursor.c` | high | `AreaSelect_InitCursorModel`, cursor motion and shadow |
| `fragment17_11A7F0.c` | `area_select_confirm_burst.c` | high | `AreaSelect_*ConfirmBurst*` |
| `fragment17_11B210.c` | `area_select_suspend_prompt.c` | high | `AreaSelect_OpenSuspendPanel`; also landing effects |

## `src/fragments/battle_engine/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment79_36F8B0.c` | `battle_engine_particle_system.c` | high | Stadium 1 particle pool API |
| `fragment79_372DE0.c` | `battle_engine_particle_matrices.c` | high | `ParticleGfx_BuildBillboardMatrix*` |
| `fragment79_373F70.c` | `battle_engine_model_effects.c` | medium | `BattleAnim_BindModelAnim*`: extra effect models |
| `fragment79_374840.c` | `battle_engine_animated_texture_node.c` | medium | One geo callback that loads texture frame N |
| `fragment79_3749B0.c` | `battle_engine_move_animation.c` | medium | Queues and dispatches move and non-move animation ids |
| `fragment79_375110.c` | `battle_engine_camera_ray.c` | medium | `BattleAnim_GetPointAlongCameraRay` |
| `fragment79_375530.c` | `battle_engine_particle_emitters.c` | medium | Spawns particles at actor bones |
| `fragment79_377570.c` | `battle_engine_effect_script.c` | medium | Steps the effect command stream |
| `fragment79_377F80.c` | `battle_engine_animation_owner.c` | medium | Owner species, bone and look queries for an animation |
| `fragment79_379450.c` | `battle_engine_stage_lighting.c` | high | Geo callbacks on the stage light nodes |
| `fragment79_379E90.c` | `battle_engine_scene.c` | medium | Per-frame scene update and draw, called by the battle main loop |
| `fragment79_37A6E0.c` | `battle_engine_move_cameras.c` | high | Per-move camera handlers (`BattleAnim_ModelDispatch_*`) |
| `fragment79_380210.c` | `battle_engine_move_camera_dispatch.c` | medium | Remaining camera handlers and camera input |
| `fragment79_381170.c` | `battle_engine_actor_animation.c` | medium | Largest animation file: actor models, stage callbacks, model loading |
| `fragment79_38D510.c` | `battle_engine_actor_state.c` | medium | Per-side species, model and position getters |
| `fragment79_38EBD0.c` | `battle_engine_actor_portrait.c` | low | Renders a second copy of an actor model into its own image; use on screen not confirmed |
| `fragment79_38EFA0.c` | `battle_engine_stubs_38EFA0.c` | high | Three empty or constant functions |
| `fragment79_38EFE0.c` | `battle_engine_battle_events.c` | medium | Per-side state checks that start faint, status and similar animations |
| `fragment79_38FB60.c` | `battle_engine_actor_motion.c` | high | `BattleAnim_UpdateStagedTurn`, gravity and rotated motion |
| `fragment79_393B40.c` | `battle_engine_idle_callbacks.c` | low | Two empty callbacks and their dispatcher |
| `fragment79_393BF0.c` | `battle_engine_type_table_check.c` | low | One lookup in a 3-byte (a, b, value) table that looks like the type chart |
| `fragment79_393CA0.c` | `battle_engine_battle_mechanics.c` | high | `BattleCommand_*`, accuracy, damage and faint resolution |
| `fragment79_3A4250.c` | `battle_engine_battle_main.c` | high | `Battle_UpdatePhase`, battle thread, command menus; see PR #2841 |
| `fragment79_3ADCA0.c` | `battle_engine_hud.c` | high | `BattlePanel_*`, `BattleUi_DrawNameRow` |
| `fragment79_3B7DA0.c` | `battle_engine_stub.c` | low | A single stub that returns 0 |
| `fragment79_3B7DB0.c` | `battle_engine_com_ratio.c` | medium | Clamped ratio helpers next to the COM AI |
| `fragment79_3B7EA0.c` | `battle_engine_com_damage_estimate.c` | high | `MoveDamage_ComputeBase` |
| `fragment79_3B9B80.c` | `battle_engine_com_decision.c` | medium | Top of the COM plan evaluation |
| `fragment79_3BC290.c` | `battle_engine_com_effect_plan.c` | high | `BattleEffects_Plan*` |
| `fragment79_3BE6B0.c` | `battle_engine_com_plan.c` | medium | Runs the scoring passes in order on one plan, over a pushed battle state |
| `fragment79_3BEAF0.c` | `battle_engine_com_plan_weights.c` | medium | Scales plan amounts by per-move weights |
| `fragment79_3BF4C0.c` | `battle_engine_com_accuracy.c` | high | `BattlePlan_UpdateMoveAccuracy` |
| `fragment79_3BFC40.c` | `battle_engine_com_status_scoring.c` | high | `BattlePlan_ScoreSleep`, `BattlePlan_Add*Bonus` |
| `fragment79_3C40B0.c` | `battle_engine_com_battle_state.c` | high | `BattleState_PushSnapshot`, `BattleRecord_HasMove` |
| `fragment79_3C50B0.c` | `battle_engine_com_move_state.c` | high | `BattleMoveState_*` |
| `fragment79_3C60B0.c` | `battle_engine_mesh_effect_callbacks.c` | high | Stadium 1 `battle_engine_mesh_effect_callbacks.c` |
| `fragment79_3CB430.c` | `battle_engine_lasso.c` | high | Stadium 1 `battle_engine_lasso.c` |
| `fragment79_3CE960.c` | `battle_engine_ripple_grid.c` | high | `RippleGrid16_*` |
| `fragment79_3CFAE0.c` | `battle_engine_sing_ripple.c` | high | Stadium 1 `battle_engine_sing_ripple.c` |
| `fragment79_3D0D70.c` | `battle_engine_flat_grid_and_ribbon.c` | high | `FlatGrid16_*`, `TexturedRibbonSheet_*` |
| `fragment79_3D2C10.c` | `battle_engine_beam_renderer.c` | medium | One function that draws a beam mesh |
| `fragment79_3D3260.c` | `battle_engine_four_stream_trail.c` | high | `FourStreamTrail_*`; same name in Stadium 1 |
| `fragment79_3D4060.c` | `battle_engine_spike_cannon_trail.c` | high | `OwnerLinkedFourStream_*`; Stadium 1 `spike_cannon_trail.c` |
| `fragment79_3D4DA0.c` | `battle_engine_owner_anchored_trail.c` | high | `OwnerAnchoredFourStream_*` |
| `fragment79_3D59C0.c` | `battle_engine_razor_leaf.c` | high | `TrailEffectPool_*`; Stadium 1 `battle_engine_razor_leaf.c` |
| `fragment79_3D67F0.c` | `battle_engine_double_texture_trail.c` | high | `DoubleTextureTrail_*` |
| `fragment79_3D7DD0.c` | `battle_engine_hyper_beam_ice_beam_trails.c` | high | Stadium 1 file of the same name |
| `fragment79_3D9410.c` | `battle_engine_auxiliary_effect.c` | high | `AuxiliaryEffect_*` |
| `fragment79_3D99F0.c` | `battle_engine_stub_3D99F0.c` | high | One empty function |

## `src/fragments/battle_order_select/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment12_E5330.c` | `battle_order_select_panels.c` | high | `fragment12_main`, `Fragment12_Draw*Panel` |
| `fragment12_E7C00.c` | `battle_order_select_selection.c` | high | `Fragment12_HandleSelectionInput`, slot assignment |

## `src/fragments/battle_order_select_support/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment80_4194A0.c` | `battle_order_select_support_type_score.c` | high | `fragment80_main`, `TypeScore_*`: COM order choice |
| `fragment80_41A5F0.c` | `battle_order_select_support_move_damage.c` | high | `MoveDamage_*` |
| `fragment80_41AC50.c` | `battle_order_select_support_team_candidates.c` | high | `TeamCandidates_*` |
| `fragment80_41C8C0.c` | `battle_order_select_support_getters.c` | medium | Nine getters that each return one byte |
| `fragment80_41C930.c` | `battle_order_select_support_stub_41C930.c` | high | One function that returns its first argument |

## `src/fragments/battle_prep/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment20_1280F0.c` | `battle_prep_main.c` | high | Entry and setup |
| `fragment20_1286C0.c` | `battle_prep_display.c` | medium | Frame begin, draw and end |
| `fragment20_128B10.c` | `battle_prep_team_records.c` | high | `RecordSelection_*`, `RecordNames_*` |
| `fragment20_12BB60.c` | `battle_prep_trail_effect.c` | high | `TrailEffect_*` |
| `fragment20_12C460.c` | `battle_prep_panels.c` | medium | Panel drawing and input |

## `src/fragments/cup_select/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment19_121100.c` | `cup_select_main.c` | high | `CupSelect_*` state, info window, result |
| `fragment19_124E40.c` | `cup_select_banners.c` | high | `CupSelect_ConfigureBanners`, banner cursor |

## `src/fragments/custom_rules_editor/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment82_420EA0.c` | `custom_rules_editor_input.c` | high | `DeckMenu_HandleSettingsInput`, entry list |
| `fragment82_4238F0.c` | `custom_rules_editor_draw.c` | medium | Draw functions for the same menu |

## `src/fragments/demo_scenes/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment67_33CB20.c` | `demo_scenes_main.c` | high | Entry picks scene 0-4; shared window and texture drawing |
| `fragment67_33D6A0.c` | `demo_scenes_intro.c` | high | Scene 0, run at boot after the N64 logo; also the text "Controller 1 is not connected" |
| `fragment67_33F420.c` | `demo_scenes_champion_camera.c` | medium | Loads camera records next to scene 1 |
| `fragment67_33FAE0.c` | `demo_scenes_champion.c` | high | Scene 1, run after a won cup; letterbox parade |
| `fragment67_3422F0.c` | `demo_scenes_champion_lighting.c` | medium | Color steps for the scene lights |
| `fragment67_342DB0.c` | `demo_scenes_champion_sparkles.c` | medium | 40 fading quads with a texture that only scene 1 loads |
| `fragment67_343510.c` | `demo_scenes_color_step.c` | medium | Steps vectors toward a target over N frames |
| `fragment67_344D70.c` | `demo_scenes_hall_of_fame.c` | high | Scene 2, run before the credits; 39 Pokémon groups, root named `sHofRoot` |
| `fragment67_34AB40.c` | `demo_scenes_spline_path.c` | medium | Blends four control points |
| `fragment67_34B0F0.c` | `demo_scenes_rival.c` | high | Scene 3; text "I didn't think you'd make it this far" |
| `fragment67_34C8B0.c` | `demo_scenes_gb_speed_unlock.c` | high | Scene 4; text "You got the DODUO Game Boy!" and the Dodrio line |

## `src/fragments/donphan_game/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment52_27E4E0.c` | `donphan_game_main.c` | high | Entry, race update, four player records |
| `fragment52_2853B0.c` | `donphan_game_background_models.c` | low | Pooled animated models moving on their own; what they show is not confirmed |
| `fragment52_285750.c` | `donphan_game_camera.c` | high | Applies camera triplets per mode |
| `fragment52_285F60.c` | `donphan_game_shadow.c` | medium | Shadow quads |
| `fragment52_2862C0.c` | `donphan_game_menu_tiles.c` | low | Tiled 2D drawing; exact screen not confirmed |
| `fragment52_2870A0.c` | `donphan_game_music.c` | high | Delayed music change: fade out, wait, `Audio_PlayMusic` |
| `fragment52_2871C0.c` | `donphan_game_effect_slots.c` | medium | Fixed pool of effects |

## `src/fragments/earls_pokemon_academy/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment44_1EE290.c` | `earls_pokemon_academy_main.c` | high | Page dispatcher (switch over page ids 1-36) |
| `fragment44_1F0680.c` | `earls_pokemon_academy_scroll_list.c` | high | `Fragment44_*ScrollRecord*` |
| `fragment44_1F1850.c` | `earls_pokemon_academy_lecture.c` | high | Text "TRAINER CLASS LECTURES" and the two others |
| `fragment44_1F53D0.c` | `earls_pokemon_academy_page_2.c` | low | Page 2: three tiny functions |
| `fragment44_1F5480.c` | `earls_pokemon_academy_main_menu.c` | medium | Page 1: two choices, leading to the library (page 7) and the classroom (page 36) |
| `fragment44_1F5BD0.c` | `earls_pokemon_academy_lecture_page.c` | medium | Page 5; picks the lecture table for each class |
| `fragment44_1F5F20.c` | `earls_pokemon_academy_library_menu.c` | high | Page 7: nodes for Pokémon, items, moves, types |
| `fragment44_1F6BF0.c` | `earls_pokemon_academy_pokemon_menu.c` | high | Page 8: choose Pokémon by name or type |
| `fragment44_1F7DD0.c` | `earls_pokemon_academy_pokemon_list.c` | high | Page 9: list for the chosen name range or type |
| `fragment44_1F85B0.c` | `earls_pokemon_academy_pokemon_details.c` | high | Page 10: height, weight, stats, matchups |
| `fragment44_1F9DB0.c` | `earls_pokemon_academy_pokemon_moves.c` | high | Page 11: level, TM/HM and Egg moves |
| `fragment44_1FD260.c` | `earls_pokemon_academy_evolution_and_move_menu.c` | high | Page 12 evolution (`ogSetPage_PM_SINKA`) and page 13 move menu; better split |
| `fragment44_200630.c` | `earls_pokemon_academy_move_list.c` | medium | Page 14: move list for the chosen type or category |
| `fragment44_201DA0.c` | `earls_pokemon_academy_move_details.c` | medium | Page 15: move name and how each Pokémon learns it |
| `fragment44_2030B0.c` | `earls_pokemon_academy_type_chart.c` | high | Page 16: matchup grid |
| `fragment44_204950.c` | `earls_pokemon_academy_type_lists.c` | high | Pages 17-18: Pokémon and moves of a type |
| `fragment44_205C30.c` | `earls_pokemon_academy_item_menu.c` | high | Page 19: `ogSetPage_ITEM_MENU` |
| `fragment44_207AF0.c` | `earls_pokemon_academy_item_list.c` | high | Page 20; also page 21, the controls menu |
| `fragment44_209740.c` | `earls_pokemon_academy_controls_menu.c` | medium | Page 21: a two-choice menu |
| `fragment44_209BD0.c` | `earls_pokemon_academy_controls.c` | medium | Page 22, entered from the controls menu |
| `fragment44_20A610.c` | `earls_pokemon_academy_egg_group_menu.c` | high | Page 23: choose by name, group or baby |
| `fragment44_20BDB0.c` | `earls_pokemon_academy_egg_pokemon_list.c` | high | Page 24: Pokémon by name range |
| `fragment44_20C560.c` | `earls_pokemon_academy_egg_group_pokemon.c` | high | Page 25: Pokémon in one Egg group |
| `fragment44_20CBF0.c` | `earls_pokemon_academy_baby_list.c` | medium | Page 28: reached from "Check by baby" |
| `fragment44_20D3A0.c` | `earls_pokemon_academy_baby_combinations.c` | medium | Page 29: opened from the baby list; five linked panes |
| `fragment44_20EBC0.c` | `earls_pokemon_academy_egg_partners_one_group.c` | high | Page 26: chosen when both Egg groups are equal |
| `fragment44_20F140.c` | `earls_pokemon_academy_egg_partners_two_groups.c` | high | Page 27 (`ogSetPage_EGG_NAME_S2`); also page 31, class battles |
| `fragment44_212740.c` | `earls_pokemon_academy_medals_and_tests.c` | high | Page 36: `ogMedalCheck`, `ogSetPage_QUIZ_Recover` |

## `src/fragments/event_battle/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment24_14FE20.c` | `event_battle_main.c` | medium | Entry, Transfer Pak port refresh, result packing |
| `fragment24_150C10.c` | `event_battle_panels.c` | high | `TeamRules_ValidateSelection`, `Panel_*` |

## `src/fragments/furret_game/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment50_266A60.c` | `furret_game_main.c` | high | Entry, scene loop, `SceneMotion_*` |
| `fragment50_26BF40.c` | `furret_game_players.c` | high | `SceneModel_InitPlayers` |
| `fragment50_26D1D0.c` | `furret_game_com_input.c` | high | `SceneInput_UpdateCpuSelection` |
| `fragment50_26DCC0.c` | `furret_game_model_pairs.c` | high | `SceneModels_CreatePairs` |
| `fragment50_26E090.c` | `furret_game_aux_models.c` | high | `SceneAux_*` |
| `fragment50_26E4C0.c` | `furret_game_geometry.c` | high | `Geometry_*` contact tests |

## `src/fragments/gb_tower_emulator/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `gb_tower_emulator_15877C0.c` | `gb_tower_emulator_main.c` | medium | Emulator front end, Game Pak ROM banks |
| `gb_tower_emulator_15953C0.c` | `gb_tower_emulator_audio_heap.c` | high | Heap allocation and `osAiSetFrequency` |
| `gb_tower_emulator_1595740.c` | `gb_tower_emulator_ai_set_next_buffer.c` | high | One function, the libultra AI call |
| `gb_tower_emulator_15957C0.c` | `gb_tower_emulator_audio.c` | medium | GB sound channels |

## `src/fragments/gym_leader_castle/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment21_13FFA0.c` | `gym_leader_castle_node_callbacks.c` | high | UI node callbacks |
| `fragment21_140700.c` | `gym_leader_castle_trainer_picture_callback.c` | medium | One callback that fades a picture per trainer slot |
| `fragment21_140B40.c` | `gym_leader_castle_menu.c` | medium | Menu state and input |
| `fragment21_143DD0.c` | `gym_leader_castle_main.c` | high | Entry and loop |
| `fragment21_144790.c` | `gym_leader_castle_trainer_window.c` | high | Trainer record windows |
| `fragment21_147D10.c` | `gym_leader_castle_cellular_transition.c` | high | `CellularTransition_*` |

## `src/fragments/gym_leader_castle_clear/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment1_code.c` | `gym_leader_castle_clear_scene.c` | medium | Scene drawing, texture strips |
| `fragment1_tail.c` | `gym_leader_castle_clear_main.c` | medium | Entry; calls into the scene file |

## `src/fragments/hitmontop_game/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment47_246640.c` | `hitmontop_game_com_input.c` | medium | Time to closest approach between tops, then steering flags |
| `fragment47_2471D0.c` | `hitmontop_game_physics.c` | medium | Top models and motion |
| `fragment47_24AE60.c` | `hitmontop_game_main.c` | high | Round loop and model grid |
| `fragment47_24E0A0.c` | `hitmontop_game_steering.c` | medium | Steering and collision response |
| `fragment47_2507E0.c` | `hitmontop_game_hud.c` | medium | Slot textures and counters |
| `fragment47_251C30.c` | `hitmontop_game_debug_menu.c` | high | Registers rows with the shared debug menu |
| `fragment47_2533F0.c` | `hitmontop_game_entry.c` | medium | Fragment entry and stage flags |

## `src/fragments/lab_common_support/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment39_1DA300.c` | `lab_common_support_box_storage.c` | medium | Box access |
| `fragment39_1DA9F0.c` | `lab_common_support_item_storage.c` | medium | Item container access |

## `src/fragments/lab_pc/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment31_1732A0.c` | `lab_pc_windows.c` | medium | Window setup |
| `fragment31_1736F0.c` | `lab_pc_storage_file.c` | medium | Loads and saves the opened storage |
| `fragment31_174460.c` | `lab_pc_storage_edit.c` | medium | Moves Pokémon between containers |
| `fragment31_175260.c` | `lab_pc_pokemon_panel.c` | medium | Selected Pokémon panel |
| `fragment31_1768F0.c` | `lab_pc_storage_list.c` | medium | List position helpers |
| `fragment31_177430.c` | `lab_pc_mode_select.c` | high | Text bank 31 (PC menu) |
| `fragment31_179030.c` | `lab_pc_list_view.c` | medium | Shared list drawing and scrolling |
| `fragment31_17B150.c` | `lab_pc_pokemon_screen.c` | high | Text bank 32 |
| `fragment31_17F280.c` | `lab_pc_item_screen.c` | high | Text bank 33 |
| `fragment31_183700.c` | `lab_pc_box_screen.c` | high | Text bank 34 |
| `fragment31_186690.c` | `lab_pc_mail_screen.c` | high | Text bank 35; `StorageList_*` |
| `fragment31_189760.c` | `lab_pc_list_screen.c` | high | Text bank 37; `StorageList_DrawCategoryLabel` |
| `fragment31_18E660.c` | `lab_pc_list_filter.c` | high | `StorageList_FilterPointers` |
| `fragment31_18F6D0.c` | `lab_pc_list_sort.c` | high | `LabPCList_CompareByPointer` |
| `fragment31_1900C0.c` | `lab_pc_main.c` | high | Entry and screen switch |
| `fragment31_190BB0.c` | `lab_pc_item_and_mail_actions.c` | medium | Give, take and store actions |
| `fragment31_193D50.c` | `lab_pc_held_item_checks.c` | medium | Held item and capacity checks |
| `fragment31_1941C0.c` | `lab_pc_message_box.c` | low | Opens a small text box from text bank 31 and waits for a button |
| `fragment31_194450.c` | `lab_pc_held_item_menu.c` | high | Give and take menu |
| `fragment31_194C30.c` | `lab_pc_list_options_menu.c` | high | Text bank 37 menu |
| `fragment31_195910.c` | `lab_pc_filter_level.c` | high | Filter dialog: level |
| `fragment31_1965A0.c` | `lab_pc_filter_type.c` | high | Filter dialog: type |
| `fragment31_197640.c` | `lab_pc_filter_move.c` | high | Filter dialog: move, with group choice |
| `fragment31_19BCA0.c` | `lab_pc_quit_dialog.c` | high | Text bank 39 |
| `fragment31_19C000.c` | `lab_pc_no_pokemon_dialog.c` | high | Dialog text |
| `fragment31_19C390.c` | `lab_pc_save_dialog.c` | high | Text bank 39 |
| `fragment31_19CD60.c` | `lab_pc_filter_menu.c` | high | Text bank 37 |
| `fragment31_19D160.c` | `lab_pc_filter_cup.c` | high | Filter dialog: cup |
| `fragment31_19DCA0.c` | `lab_pc_exchange_items_dialog.c` | high | Dialog text |
| `fragment31_19DFC0.c` | `lab_pc_container_window.c` | medium | Window listing one container's contents |
| `fragment31_19E800.c` | `lab_pc_store_item_dialog.c` | high | Dialog text |
| `fragment31_19F570.c` | `lab_pc_item_case_select.c` | medium | Chooses the item container |
| `fragment31_1A03C0.c` | `lab_pc_sort_dialog.c` | high | `LabPC_UpdateSortDialogInput` |
| `fragment31_1A1AF0.c` | `lab_pc_pokemon_summary.c` | medium | Opens the `lab_ui_support` summary window with open and close callbacks |
| `fragment31_1A1BD0.c` | `lab_pc_box_contents.c` | medium | Box contents view, called by the box screen |
| `fragment31_1A3540.c` | `lab_pc_box_name_entry.c` | high | Renames a box |
| `fragment31_1A3730.c` | `lab_pc_items_full_message.c` | high | One message |
| `fragment31_1A3960.c` | `lab_pc_transfer_transition.c` | medium | Shared timing for the transfer animations |
| `fragment31_1A4160.c` | `lab_pc_field_overwrite_animation.c` | medium | Cross-fades one value into another |
| `fragment31_1A43F0.c` | `lab_pc_move_summary_popup.c` | medium | Opens the summary fragment's popup |
| `fragment31_1A46B0.c` | `lab_pc_swap_animation.c` | high | `LabPC_DrawInColumnSwap*`, `LabPC_DrawCrossColumnSwap*` |
| `fragment31_1A4B70.c` | `lab_pc_quantity_transfer_animation.c` | high | `LabPC_DrawQuantityTransfer*` |
| `fragment31_1A4FF0.c` | `lab_pc_cross_column_swap_animation.c` | high | `LabPC_DrawCrossColumnListSwap*` |
| `fragment31_1A51E0.c` | `lab_pc_cross_column_move_animation.c` | high | `LabPC_DrawCrossColumnListMove*` |
| `fragment31_1A53B0.c` | `lab_pc_list_exchange_animation.c` | high | `LabPC_DrawListExchange*` |
| `fragment31_1A5AE0.c` | `lab_pc_field_swap_animation.c` | high | `LabPC_DrawFieldSwap*` |
| `fragment31_1A5E10.c` | `lab_pc_record_transfer_animation.c` | high | `LabPC_DrawRecordTransfer*` |
| `fragment31_1A60F0.c` | `lab_pc_move_field_animation.c` | high | `LabPC_StartMoveFieldAnimation` |
| `fragment31_1A6360.c` | `lab_pc_stat_change_animation.c` | high | `LabPC_StartStatChangeAnimation` |

## `src/fragments/lab_widget_tree/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment38_1D5610.c` | `lab_widget_tree_evolution_view.c` | high | `LabPC_InitEvolutionView` |
| `fragment38_1D8160.c` | `lab_widget_tree_evolution_data.c` | high | `LabPC_Find*Evolution` |
| `fragment38_1D8990.c` | `lab_widget_tree_dialogs.c` | high | `LabPC_OpenMessageDialog` |

## `src/fragments/menu_ui_support/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment4_AE600.c` | `menu_ui_support_draw_util.c` | medium | `Gfx_SetupOrthoProjection` and drawing helpers |
| `fragment4_AFAA0.c` | `menu_ui_support_widget_records.c` | high | `WidgetText_*`, `WidgetTexture_*` |
| `fragment4_B2D00.c` | `menu_ui_support_widget_state.c` | high | `WidgetState_*`, `WidgetTree_*` |

## `src/fragments/menu_widget_library/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment11_D7BC0.c` | `menu_widget_library_main.c` | medium | Entry and widget list |
| `fragment11_D9520.c` | `menu_widget_library_item_list_panel.c` | medium | Item rows |
| `fragment11_D9DE0.c` | `menu_widget_library_panel_draw.c` | high | `Fragment11_Draw*Panel*`, scroll bar |
| `fragment11_E1E10.c` | `menu_widget_library_party_panel.c` | medium | Party rows |
| `fragment11_E35C0.c` | `menu_widget_library_field_setters.c` | medium | Twelve small setters |
| `fragment11_E3850.c` | `menu_widget_library_float_modulo.c` | high | One function: remainder of a float division |

## `src/fragments/minigame_actor_framework/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment48_256020.c` | `minigame_actor_framework_math.c` | medium | `fragment48_main` and vector math |
| `fragment48_257730.c` | `minigame_actor_framework_model_animation.c` | high | Reads model transform tracks |
| `fragment48_258080.c` | `minigame_actor_framework_rigid_body.c` | high | Inertia and rotation integration |
| `fragment48_258D80.c` | `minigame_actor_framework_render.c` | medium | Actor drawing |
| `fragment48_2597B0.c` | `minigame_actor_framework_projection.c` | medium | World to screen conversion |

## `src/fragments/minigame_select/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment63_303990.c` | `minigame_select_main.c` | high | Entry and session loop |
| `fragment63_305090.c` | `minigame_select_player_count_cards.c` | low | Animated list of cards; which screen is not confirmed |
| `fragment63_306150.c` | `minigame_select_port_cards.c` | medium | Card per controller port |
| `fragment63_307D60.c` | `minigame_select_option_panels.c` | low | Framed 100x26 panels in a list; which screen is not confirmed |
| `fragment63_308D70.c` | `minigame_select_game_select.c` | high | Game choice screen |
| `fragment63_30B540.c` | `minigame_select_round_flow.c` | medium | Steps between rounds |
| `fragment63_30E370.c` | `minigame_select_picker_panels.c` | medium | Picker panels |
| `fragment63_30F070.c` | `minigame_select_result_comment.c` | medium | Result message |
| `fragment63_310270.c` | `minigame_select_score_panels.c` | high | `ListSlots_*` score rows |
| `fragment63_312AE0.c` | `minigame_select_model_util.c` | medium | Model and effect helpers |
| `fragment63_315630.c` | `minigame_select_effects.c` | low | Effect update callbacks and their setup |
| `fragment63_315A90.c` | `minigame_select_player_icons.c` | medium | Icon per player |
| `fragment63_3166F0.c` | `minigame_select_motion_objects.c` | medium | Shared moving objects used by all card screens |
| `fragment63_317060.c` | `minigame_select_podium.c` | medium | Final ranking scene |
| `fragment63_319010.c` | `minigame_select_die_roll.c` | high | Die physics and throw |
| `fragment63_31BD80.c` | `minigame_select_row_menu.c` | medium | Row menu |
| `fragment63_31CB20.c` | `minigame_select_debug_readout.c` | medium | Debug text |

## `src/fragments/minigame_shared_library/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment64_322C90.c` | `minigame_shared_library_main.c` | high | `fragment64_main` |
| `fragment64_3235A0.c` | `minigame_shared_library_markers.c` | medium | Pulsing 2D sprites |
| `fragment64_324A10.c` | `minigame_shared_library_start_finish_text.c` | low | Colored sprites shown by round phase; wording not confirmed |
| `fragment64_324FB0.c` | `minigame_shared_library_slot_pool.c` | high | Fixed slot pool used by the mini-games |
| `fragment64_325920.c` | `minigame_shared_library_twinkle.c` | medium | Twinkle sprites |
| `fragment64_326160.c` | `minigame_shared_library_animation_event_sprite.c` | medium | Sprites spawned on animation frames |
| `fragment64_326820.c` | `minigame_shared_library_billboard_pool.c` | medium | Camera-facing objects removed when their lifetime ends |
| `fragment64_326ED0.c` | `minigame_shared_library_debug_menu.c` | high | Rows of editable debug values |
| `fragment64_328C20.c` | `minigame_shared_library_billboard_matrix.c` | high | Builds a camera-facing matrix |
| `fragment64_328E40.c` | `minigame_shared_library_digit_draw.c` | high | Draws one scaled digit |
| `fragment64_3290A0.c` | `minigame_shared_library_instructions.c` | medium | One layout per mini-game, with player names from text bank 68 |
| `fragment64_32AEF0.c` | `minigame_shared_library_image_mesh.c` | medium | Draws an image as a textured mesh |
| `fragment64_32BC10.c` | `minigame_shared_library_texture_load.c` | medium | Texture load commands |
| `fragment64_32C420.c` | `minigame_shared_library_player_panel.c` | high | `Fragment64_StartPlayerPanel` |
| `fragment64_32D260.c` | `minigame_shared_library_ui_node_util.c` | medium | UI node helpers |
| `fragment64_32D7D0.c` | `minigame_shared_library_picture_slots.c` | medium | Pokémon pictures with nickname and shiny colors |
| `fragment64_32DA50.c` | `minigame_shared_library_picture_nodes.c` | low | Allocates the nodes that carry a rendered picture |
| `fragment64_32DC40.c` | `minigame_shared_library_panel_draw.c` | medium | Tween and panel drawing |
| `fragment64_32EC70.c` | `minigame_shared_library_camera_blend.c` | medium | Blends two cameras |
| `fragment64_32F2C0.c` | `minigame_shared_library_pause.c` | medium | Controller check and pause |
| `fragment64_32F5F0.c` | `minigame_shared_library_timer.c` | high | Elapsed time from the refresh rate, drawn as digits |
| `fragment64_32FE10.c` | `minigame_shared_library_player_glow.c` | medium | Glow per player |
| `fragment64_330850.c` | `minigame_shared_library_value_tween.c` | medium | Eases a value over a frame count, with mode argument |
| `fragment64_331000.c` | `minigame_shared_library_input_wait.c` | medium | Waits for a button behind a message |
| `fragment64_3312D0.c` | `minigame_shared_library_pokemon_select.c` | medium | Species choice for the mini-game |
| `fragment64_3320F0.c` | `minigame_shared_library_music_fade_out.c` | medium | One function: fades the music out between mini-games |

## `src/fragments/mobile_stadium/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment7_BA250.c` | `mobile_stadium_main.c` | high | `Fragment7_RunSelectionMenu`, `Fragment7_HandleTeamActions`; trainer names from text bank 41 |
| `fragment7_C4C10.c` | `mobile_stadium_battle_data_banks.c` | high | `Fragment7_LoadRuleBank`, `Fragment7_SaveProfileBank` |

## `src/fragments/model_callback_library/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment26_15EA30.c` | `model_callback_library_particle_textures.c` | high | `ParticleGfx_LoadTexture*`; also light tracks |
| `fragment26_162090.c` | `model_callback_library_indexed_texture.c` | high | `DisplayList_BuildIndexedTextureSegment` |
| `fragment26_1622D0.c` | `model_callback_library_optional_segment.c` | high | `DisplayList_BuildOptionalPlusSegment` |
| `fragment26_162370.c` | `model_callback_library_selected_texture.c` | high | `DisplayList_BuildSelectedTextureSegment` |
| `fragment26_1624E0.c` | `model_callback_library_animation_range_flags.c` | high | `DisplayList_SetFlagInRange` |
| `fragment26_162710.c` | `model_callback_library_species_particles.c` | high | `Particle31_SpawnSpeciesEffect` |
| `fragment26_164280.c` | `model_callback_library_animated_texture.c` | high | `DisplayList_BuildAnimatedModelTexture` |
| `fragment26_164400.c` | `model_callback_library_scrolling_dual_texture.c` | high | `DisplayList_BuildScrollingDualTexture` |
| `fragment26_1646B0.c` | `model_callback_library_scrolling_frame_texture.c` | medium | Frame texture with scroll |
| `fragment26_164860.c` | `model_callback_library_stubs.c` | high | Six tiny functions |

## `src/fragments/mrmime_game/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment51_275E40.c` | `mrmime_game_main.c` | high | `Fragment51_UpdateResults`, `Fragment51_UpdateRoundProgress` |
| `fragment51_279A20.c` | `mrmime_game_camera.c` | medium | Camera setup |
| `fragment51_279D70.c` | `mrmime_game_effects.c` | medium | Effects and shadow |
| `fragment51_27A440.c` | `mrmime_game_slot_models.c` | low | One animated model per slot that swaps on an event; possibly the audience |
| `fragment51_27A740.c` | `mrmime_game_geometry.c` | medium | Hit geometry |
| `fragment51_27AC10.c` | `mrmime_game_com_input.c` | medium | COM player movement |
| `fragment51_27B9E0.c` | `mrmime_game_ball.c` | medium | Ball motion |

## `src/fragments/my_room/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment13_EE0A0.c` | `my_room_display_objects.c` | medium | Attaches and initializes arrays of display objects |
| `fragment13_EE5B0.c` | `my_room_main.c` | high | Entry and loop |
| `fragment13_EEC50.c` | `my_room_decoration_menu.c` | high | `Fragment13_InitAvailableGroupedList`, clock hands |

## `src/fragments/mystery_gift/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment40_1DC1F0.c` | `mystery_gift_main.c` | high | `fragment40_main` |
| `fragment40_1E0550.c` | `mystery_gift_rewards.c` | medium | Rewards and saving |

## `src/fragments/options/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment22_14A2E0.c` | `options_main.c` | high | Entry |
| `fragment22_14B090.c` | `options_menu.c` | high | Text bank 26 (options) |

## `src/fragments/pokedex/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment32_1B1330.c` | `pokedex_main.c` | high | Entry and screens |
| `fragment32_1B6E40.c` | `pokedex_list_panels.c` | medium | List panels |
| `fragment32_1B8010.c` | `pokedex_draw_util.c` | medium | Spinner and tile drawing |
| `fragment32_1B8DE0.c` | `pokedex_list_entry.c` | medium | One list row |
| `fragment32_1B92C0.c` | `pokedex_scroll_bar.c` | high | Maps the list offset to a 204 pixel track |
| `fragment32_1B9390.c` | `pokedex_dex_flags.c` | high | One function that fills the seen, owned and Unown flags |
| `fragment32_1B9840.c` | `pokedex_glyph_text.c` | medium | Two text drawing functions |

## `src/fragments/pokedex_support/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment35_1CCC20.c` | `pokedex_support_dex_state.c` | medium | Shared Pokédex state |
| `fragment35_1CCE70.c` | `pokedex_support_background.c` | medium | Scrolling background |

## `src/fragments/pokemon_lab/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment30_16D4F0.c` | `pokemon_lab_main.c` | high | Entry; text bank 30 |
| `fragment30_170430.c` | `pokemon_lab_gift_item_dialog.c` | high | Gift item text |
| `fragment30_170D70.c` | `pokemon_lab_gift_pokemon_dialog.c` | high | Gift Pokémon text |

## `src/fragments/pokemon_lab_support/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment29_166060.c` | `pokemon_lab_support_main.c` | medium | `fragment29_main` and shared UI drawing |
| `fragment29_167940.c` | `pokemon_lab_support_list_scroll.c` | medium | List scrolling |
| `fragment29_168330.c` | `pokemon_lab_support_input.c` | medium | Controller and UI node input |
| `fragment29_16AA30.c` | `pokemon_lab_support_pointer_sort.c` | high | `Sort_SelectMedianPointer` |
| `fragment29_16AEF0.c` | `pokemon_lab_support_dpad_repeat.c` | high | D-pad with a 10 frame delay, then every 2 frames |
| `fragment29_16B030.c` | `pokemon_lab_support_save_message.c` | medium | Save progress message |
| `fragment29_16BBA0.c` | `pokemon_lab_support_transition.c` | high | Timed transition with update, draw and done callbacks |

## `src/fragments/pokemon_quiz/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment45_2251A0.c` | `pokemon_quiz_main.c` | high | Entry, mode dispatch, shared quiz panels |
| `fragment45_22AB80.c` | `pokemon_quiz_academy_test.c` | high | Modes 0-3: `InitQuizKentei`, `QUIZ_MODE_KENTEI_1` |
| `fragment45_22D220.c` | `pokemon_quiz_multiplayer.c` | medium | Modes 4-5: "answer ten questions to win" |
| `fragment45_22FAD0.c` | `pokemon_quiz_time_attack.c` | high | Mode 6: "most correct answers in 100 seconds", `Save_SetQuizBestScore` |
| `fragment45_2324B0.c` | `pokemon_quiz_tiebreaker.c` | high | Mode 8: set by `Minigame_SetupTiebreakerQuizConfig`; includes COM players |
| `fragment45_2348E0.c` | `pokemon_quiz_lecture_quiz.c` | high | Mode 11: "I'm glad you listened carefully to my lessons" |

## `src/fragments/scyther_game/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment53_code.c` | `scyther_game_discs.c` | high | `Fragment53_UpdateTrajectoryPosition`, round setup |
| `fragment53_28E360.c` | `scyther_game_main.c` | high | `Fragment53_RunScene` |

## `src/fragments/stadium_select/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment25_15A060.c` | `stadium_select_main.c` | high | `fragment25_main`; text bank 28 |
| `fragment25_15BBC0.c` | `stadium_select_cursor_sparkles.c` | medium | Particles around the cursor |
| `fragment25_15C920.c` | `stadium_select_atan2.c` | high | One function: arctangent by continued fraction |
| `fragment25_15CBC0.c` | `stadium_select_vec2f.c` | high | 2D vector subtract, length, distance |

## `src/fragments/team_entry/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment14_F81B0.c` | `team_entry_main.c` | medium | Entry and selection state |
| `fragment14_FA520.c` | `team_entry_background.c` | medium | Background and preload |
| `fragment14_FAD40.c` | `team_entry_slot_panels.c` | medium | Team slot panels |
| `fragment14_FCD40.c` | `team_entry_registration_panel.c` | medium | Registration panel |
| `fragment14_FD770.c` | `team_entry_item_grid.c` | medium | Item grid |
| `fragment14_FF070.c` | `team_entry_rental_list.c` | medium | Rental Pokémon list |
| `fragment14_102A70.c` | `team_entry_box_list.c` | medium | Registered and box Pokémon list |
| `fragment14_104FC0.c` | `team_entry_pokemon_details.c` | high | Stat and move labels from text banks 13 and 15 |
| `fragment14_1077C0.c` | `team_entry_gb_pak_check.c` | medium | Transfer Pak and registration checks |
| `fragment14_109280.c` | `team_entry_text_menu.c` | medium | Text menu |

## `src/fragments/title_screen/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment16_code.c` | `title_screen_main.c` | high | `fragment16_main`; the logo grid fade, version stamp and command list |

## `src/fragments/trade_machine/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment34_1BD630.c` | `trade_machine_main.c` | high | Entry; text bank 52 |
| `fragment34_1BE300.c` | `trade_machine_box_select.c` | medium | Box choice |
| `fragment34_1C1BC0.c` | `trade_machine_game_pak_select.c` | medium | Game Pak choice |
| `fragment34_1C3FA0.c` | `trade_machine_trade_confirm.c` | medium | Confirm and save |
| `fragment34_1C5AA0.c` | `trade_machine_cable_animation.c` | medium | Cable model; Stadium 1 has the same scene |

## `src/fragments/transfer_pak_select/`

| Current | Proposed | Confidence | Evidence |
|---|---|---|---|
| `fragment10_D4C50.c` | `transfer_pak_select_main.c` | high | Entry; loads text bank 25 |
| `fragment10_D5250.c` | `transfer_pak_select_slots.c` | high | Slot drawing; text bank 25 |
