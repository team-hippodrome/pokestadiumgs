/* Descriptive compatibility names are aliases only; owners remain
 * address-stable until their C implementations are byte-matched.
 *
 * This file is hand-written and tracked outside the splat-generated
 * pokestadiumgs.ld so a re-split does not silently drop it (splat rewrites
 * that file from scratch on every `splat split`). It is linked in via an
 * extra `-T` script from the Makefile, the same way hardware_regs.ld,
 * undefined_syms.ld, and the other hand-written scripts are.
 */
Audio_ThreadEntry = Audio_ThreadMain;
/* Fragment 79 residual planning, record queries, and state snapshots. */
func_8414D348 = BattleEffects_PlanResidualDamage;
func_841555B4 = BattleRecord_HasPoweredMoveOfType;
func_8415565C = BattleRecord_HasMove;
func_84155750 = BattleState_PushSnapshot;
/* Fragment 79 calculated/shared HP and amount planning. */
func_8414DB14 = BattleEffects_AddMoveTypeResponse;
func_8414CA80 = BattleEffects_PlanCalculatedRecovery;
func_8414CE08 = BattleEffects_PlanSharedHP;
func_8414EB90 = BattleEffects_ApplyOpposingByteWeight;
func_8414ECE0 = BattleEffects_HalveAmountsForStatus;
/* Fragment 79 side-indexed effect bookkeeping. */
func_8414D910 = BattleEffects_CopyOpposingMove;
func_8414E224 = BattleEffects_SetOpposingAmountFromHP;
func_8414E508 = BattleEffects_ClearInsufficientAmount;
func_8414E5B0 = BattleEffects_DoubleConditionalScale;
func_8414E7D8 = BattleEffects_DoubleScaleForIncomingAmount;
/* Fragment 7 profile-entry validation and compaction. */
func_8300B54C = Fragment7_ValidateProfileEntries;
/* Fragment 7 rule swapping, retained no-op, and profile loading. */
func_8300AC8C = Fragment7_SwapRuleRecords;
func_8300B260 = Fragment7_TeamBankNoOp;
func_8300B8AC = Fragment7_LoadProfileBank;
/* Fragment 4 resource lifecycle and transition owners retain their ABI labels. */
func_81804720 = WidgetResources_Release;
func_818048A4 = WidgetDefinitions_Initialize;
func_81804A2C = WidgetState_AdvanceTransition;
func_81804B74 = WidgetResources_UseTransitionWeight;
func_81800A90 = Gfx_SetupOrthoProjection;
GbSave_GetMapObjectPtr = GbSave_GetMapObject;
/* Fragment 4 state construction and rectangle/resource drawing. */
func_81804954 = WidgetState_Initialize;
func_81805308 = WidgetDefinitions_Draw;
func_818057D0 = WidgetResources_DrawRecords;
/* Selection flags, rendering and the explicit state-aware reset interface. */
func_81803C9C = WidgetSelection_ResetToDefault;
func_81805428 = WidgetSelection_ResetFlaggedVariant;
func_8180567C = WidgetResources_DrawSelection;
/* Audio_AiSetNextBuffer reads and writes this byte (src/libaudio/os.c). */
Audio_AiHdwrBugFlag = D_8008FAA0;
/* Unused 64DD disk zone tables in src/libaudio/os.c (matches libleo leo_tbl.c and MM aisetnextbuf.c). */
sAudioDiskZoneBlockSizes = D_8008FAA4;
sAudioDiskZoneSizeIndexTable = D_8008FAB8;
sAudioDiskZoneLbaTable = D_8008FB28;
sAudioDiskZoneLbaStarts = D_8008FC18;
sAudioDiskZoneSizeIndices = D_8008FC1C;
/* Preserve address-keyed rectangle calls alongside the verified narrow API. */
func_80044270 = GfxRect_DrawTextured;
/* JPEG byte-stuffing state occupies the second byte of the existing flag slot. */
Jpeg_LastByteWasFF = D_800D1218 + 1;
/* Coordinate callback: structured access view of the existing scalar/data label.
 * This alias allocates no storage and preserves the original overlapping view. */
D_82E06138_view = D_82E06138;
/* Original data name aliases the counter's C-owned data slot. */
D_87F112A0 = fragments_minigame_shared_library_fragment64_32F2C0;
Audio_RequestEvent = Audio_RequestIfChanged;
func_8005805C = GbSave_IdentifyFormat;
func_8005A228 = GbTower_PollPortState;
func_8005ADD8 = GbTower_StartPortSession;
func_8410F6AC = BattleCam_CaptureEyeToTargetAngles;
func_8412A9F4 = BattleEffect_ApplyMist;
func_8413005C = BattleCommand_RollEffectChance;
func_84131538 = BattleCommand_EmitSecondaryStatDown;
func_84115E28 = BattleAnim_BeginDigEmerge;
func_8412A934 = BattleEffect_ApplyRecoilDamage;
func_8412BFEC = BattleEffect_ApplyMetronome;
func_8412D20C = BattleCommand_LockOn;
func_84130B40 = BattleCommand_AllStatsUp;
func_84113D7C = BattleAnim_RequestWeatherVfxResources;
func_8412D06C = BattleCommand_Conversion2;
func_8003F3BC = ModelAnim_SetEventTrack;
func_8411D594 = BattleAnim_InitDebugAnimPlaybackRow;
func_8412D8C8 = BattleCommand_FalseSwipe;
func_8412E94C = BattleAnim_Table_84186004_000;
func_84110910 = BattleCam_UpdateRevealOrbit;
func_84115FAC = BattleAnim_StartChargeMove;
func_84115A64 = BattleAnim_BeginDigBurrow;
func_8003AB68 = Geo_NodeBackground;
func_8412DBC0 = BattleCommand_ScaleTripleKickDamage;
func_8412EFFC = BattleCommand_FrustrationPower;
func_8003ABFC = Geo_NodeClearDepth;
func_861098CC = fragment49_main;
func_84130CE8 = BattleCommand_ApplyTriAttackStatus;
func_80040A9C = geo_layout_cmd_create_display_list_matrix;
func_8412C870 = BattleCommand_CheckRampage;
func_8412DD0C = BattleCommand_ApplyMeanLook;
func_84129D8C = BattleEffect_ApplyConversion;
func_84130284 = BattleCommand_BellyDrum;
func_8410FB0C = BattleCam_SetFixedArenaWideShot;
func_8003FC8C = geo_layout_cmd_return;
func_80040D9C = geo_layout_cmd_set_node_flag4;
func_80040244 = geo_layout_cmd_create_light;
func_84110860 = BattleCam_UpdateRecallTracking;
func_841109FC = BattleCam_InitVerticalSplitPreset;
func_8410F1A8 = BattleCam_InitTurnStartFocus;
func_82C04880 = fragment83_main;
func_8412A300 = BattleEffect_ForceSwitchOut;
func_8003A440 = Geo_NodeReference;
func_8003A9CC = Geo_NodeOrtho;
func_8003C080 = Geo_NodeDisplayList;
func_841312E8 = BattleCommand_EmitTrappingImpact;
func_84110A98 = BattleCam_InitSplitSidePreset;
func_8411B3B8 = BattleAnim_UpdateSubstituteCreate;
func_841155E8 = BattleAnim_BeginFlyAscent;
func_8411A4AC = BattleAnim_LoadFaintEffectResources;
func_8411AE08 = BattleAnim_RequestTransformModelLoad;
func_8411D2E4 = BattleAnim_Dispatch_211;
func_8412CB00 = BattleCommand_Counter;
func_8412F044 = BattleCommand_Safeguard;
func_84116138 = BattleAnim_BeginChargeMove;
func_8412E38C = BattleCommand_Spikes;
func_8412B51C = BattleEffect_ApplyScreen;
func_8412F208 = BattleCommand_BatonPass;
func_80037E9C = GeoNode_CreateContainer;
func_80032600 = GbAudio_RenderPulse2;
func_841639D0 = FourStreamTrail_Init;
func_84163B4C = FourStreamTrail_Start;
func_84163E60 = FourStreamTrail_UpdateNodeChain;
func_84164280 = FourStreamTrail_Draw;
func_841647D0 = OwnerLinkedFourStream_Init;
func_84164924 = OwnerLinkedFourStream_Start;
func_84164C28 = OwnerLinkedFourStream_UpdateNodeChain;

/* Particle callback defaults: scale and RGBA fields in the shared block. */
D_80128C58 = D_80128C54 + 0x4;
D_80128C5C = D_80128C54 + 0x8;

/* Fragment16 fade-state fields retain their original addresses inside the
 * C-owned data block (func_82000794's mode/counter/alpha words; the three
 * still-asm fade users and the in-file C externs keep these spellings). */
D_82001EA0 = fragments_title_screen_fragment16_code;
D_82001EA2 = fragments_title_screen_fragment16_code + 0x2;
D_82001EA4 = fragments_title_screen_fragment16_code + 0x4;
D_82001EA6 = fragments_title_screen_fragment16_code + 0x6;
D_82001EA8 = fragments_title_screen_fragment16_code + 0x8;
D_82001EAA = fragments_title_screen_fragment16_code + 0xA;
D_82001EAC = fragments_title_screen_fragment16_code + 0xC;
func_87D00020 = fragment65_main;
func_8F2007B4 = fragment70_main;
func_8F0007E8 = fragment68_main;
func_8F50086C = fragment73_main;
func_8FA01830 = fragment75_main;
func_80007A84 = StageFade_Start;
func_80008734 = BgStage_RunUntilCondition;
func_800087E8 = BgStage_WaitForCondition;
func_800088DC = BgStage_DrawFrame;
func_800080E0 = StageLoader_BeginFrame;
func_800082E0 = StageContext_Allocate;
func_80007870 = StageFade_Update;
func_80007E6C = StageLoader_SetupFrame;
func_80006F70 = Gfx_SetScissorRect;
func_80007328 = GfxImage_SetRenderTarget;
func_80007444 = GfxImage_FillRectangle;
func_8000766C = GfxImage_ClearDepthRectangle;
func_80008E30 = TextRenderer_DrawString;
func_80009138 = TextRenderer_QueuePersistentString;
func_80009384 = crash_screen_draw_rect;
func_8000948C = crash_screen_draw_glyph;
func_80009940 = crash_screen_draw;
func_80009F80 = crash_screen_printf_with_bg;
func_8000BC90 = Jpeg_DecodeMcus;
func_8000BEB8 = Jpeg_DecodeBlock;
func_8000C054 = Jpeg_DecodeHuffmanSymbol;
func_8000C190 = Jpeg_ReadBits;
func_82000C00 = Fragment16_DrawFadingOverlay;
func_82000FB0 = Fragment16_DrawVersionStamp;
func_820010BC = Fragment16_DrawSelectionList;
func_820011D8 = Fragment16_DrawSelectionPopup;
func_82001590 = Fragment16_HandleSelectionInput;
func_820016EC = Fragment16_HandleListInput;
func_82001ADC = fragment16_main;
func_81301030 = Fragment14_InitSelectionPreview;
func_813011B8 = Fragment14_InitSelectedController;
func_813013C0 = Fragment14_InitSelectionPanelMode2;
func_81301448 = Fragment14_InitSelectionPanelMode1;
func_81300F7C = Fragment14_InitSelectionAdvance;
func_813012C0 = Fragment14_InitSelectionPanelMode0;
func_8130015C = Fragment14_UpdateTitleText;
func_8130176C = Fragment14_UpdateSelectionPreview;
func_8130183C = Fragment14_UpdateSelectionPage;
func_81300390 = Fragment14_ConfigureControllerSelection;
func_813019C8 = Fragment14_UpdateSelectionCommit;
func_813018FC = Fragment14_UpdateControllerDialog;
func_81301F64 = Fragment14_EnterSelectionState;
func_813021B4 = Fragment14_DrawSelectionState;
func_81300730 = Fragment14_AdvanceSelectionSlot;
func_81300B50 = Fragment14_GetSelectionExitStatus;
func_81301548 = Fragment14_UpdateSlotDialog;
func_81302920 = Fragment14_PreloadSelectionResource;
func_81304CE0 = Fragment14_InterpolatePanelRectangle;
func_81304E80 = Fragment14_UpdatePanelInput;
func_813050D0 = Fragment14_UpdatePanelState;
func_813054F4 = Fragment14_DrawSelectionPanel;
func_813051B8 = Fragment14_DrawPanelContents;
func_8130559C = Fragment14_GetPanelResult;
func_81306178 = Fragment14_ConfirmGridSelection;
func_8130687C = Fragment14_UpdateGridCursorStep;
func_813069BC = Fragment14_UpdateGridState;
func_81306E90 = Fragment14_BeginGridClose;
func_81305AD0 = Fragment14_ComputeGridCursorPosition;
func_813063CC = Fragment14_ScrollGridForward;
func_81306B64 = Fragment14_ResetGrid;
func_81305780 = Fragment14_ComputeGridRectangles;
func_82405934 = Fragment13_UpdateSceneLightNode;
func_824059E4 = Fragment13_UpdateSceneDirectionalLightNode;
func_82405A84 = Fragment13_UpdateClockHourHand;
func_82405B24 = Fragment13_UpdateClockMinuteHand;
func_824048F0 = Fragment13_InitGroupedList;
func_82405F8C = Fragment13_StepVectorToward;
func_82407170 = Fragment13_FindNearestGroup;
func_82404990 = Fragment13_GetGroupedListItem;
func_82404AE8 = Fragment13_HasSelectionChanges;
func_82404B6C = Fragment13_LoadGroupSelections;
func_82404E50 = Fragment13_UpdateGroupTransition;
func_824049D0 = Fragment13_InitAvailableGroupedList;
func_82404C78 = Fragment13_ApplyGroupSelections;
func_82405C0C = Fragment13_ResetGroupCamera;
func_82405D38 = Fragment13_InitGroupState;
func_82405244 = Fragment13_LerpRgb;
func_82407228 = Fragment13_SyncSceneSelections;
func_82402A14 = Fragment13_GetGroupedItemLabel;
func_8240182C = Fragment13_DrawPanelCorners;
func_82401570 = Fragment13_DrawTexturedPanelBorder;
func_82401A28 = Fragment13_DrawColoredPanelFill;
func_82400BD0 = Fragment13_DrawClippedTextureRect;
func_824046A4 = Fragment13_DrawConfirmationDialog;
func_82404440 = Fragment13_HandleConfirmationInput;
/* Lighting iteration also uses this switch table as an end marker. */
PROVIDE(jtbl_82409058 = fragment13_RODATA_START + 0x158);
func_824045B4 = Fragment13_UpdateConfirmationDialog;
func_82406A78 = Fragment13_UpdateGroupScene;
func_865038A8 = Fragment53_ApplyPendingPrimaryAnimation;
func_86501FA0 = Fragment53_UpdateTrajectoryPosition;
func_8650A278 = Fragment53_RunSceneTransition;
func_86501D6C = Fragment53_CountTrajectorySamplesInRange;
func_82406880 = Fragment13_UpdateGroupListTransition;
func_82406E14 = Fragment13_DrawGroupScene;
func_824070E4 = Fragment13_GetInterpolatedListPosition;
func_824020B4 = Fragment13_DrawSelectionFooter;
func_82402904 = Fragment13_DrawSelectionHeader;
func_8650863C = Fragment53_UpdateTimedSecondaryAnimation;
func_86508780 = Fragment53_UpdateSecondaryAnimation;
func_8650455C = Fragment53_UpdateActorModelHeights;
func_86508484 = Fragment53_InitActorModels;
func_865082C8 = Fragment53_DrawSceneFrame;
func_8650A3E4 = Fragment53_RunScene;
func_86502958 = Fragment53_InitActorStateAndOrder;
func_86508B20 = Fragment53_UpdateStartState;
func_86502720 = Fragment53_InitRoundState;
func_86503938 = Fragment53_UpdatePrimaryAnimationState;
func_86501EA0 = Fragment53_SelectDifficultyOffset;
func_8AF02B88 = Fragment44_ShiftActiveScrollRecords;
func_8AF02FC8 = Fragment44_StepScrollUp;
func_8AF0304C = Fragment44_StepScrollDown;
func_8AF03104 = Fragment44_AlignAndStepScrollUp;
func_8AF03198 = Fragment44_AlignAndStepScrollDown;
func_8AF02684 = Fragment44_CullScrollRecordsAbove;
func_8AF02750 = Fragment44_CullScrollRecordsBelow;
func_8AF02A34 = Fragment44_PrepareTrailingScrollRow;
func_8AF02410 = Fragment44_RenderScrollRecord;
func_8AF02C28 = Fragment44_InitializeScrollList;
func_8003C9B8 = GeoRender_FindAnchorPosition;
func_80038894 = GeoNode_CreateModelPart;
func_8003C6B8 = Geo_RenderRootNode;
func_8003D0C8 = GeoRender_SetPrimitiveColor;
func_80037F40 = GeoNode_CreateCamera;
func_8003D55C = GeoRender_EnableTextureGeneration;
func_80040E80 = process_geo_layout;
func_8003A2C8 = Geo_ProcessNodeChildren;
func_8003A960 = Geo_NodeModelPartRoot;
func_8003AA58 = Geo_NodePerspective;
func_80040F60 = Model_AdjustTextureColors;
func_80024D6C = Audio_GetOrCacheResourceId;
func_80025EB0 = Audio_RenderNextBuffer;
func_800279C4 = Audio_PlayDefaultSound;
func_8002A1FC = Audio_ResetQueueAndBitmap;
func_800390D8 = GeoRender_CommitMatrix;
func_80039158 = GeoRender_SetMatrix;
func_80039204 = GeoRender_PushMultipliedMatrix;
func_800392B8 = GeoRender_PushScaledMatrix;
func_80025B54 = Audio_SetPreset;
func_8002B490 = Audio_RequestSlot;
func_8003B044 = Geo_NodeAmbientLight;
func_8003D888 = GeoRender_SubmitMaterial;
func_8002596C = Audio_ApplyCommandPreset;
func_800341C8 = AudioSeq_ReadWordParameter;
func_80035174 = Audio_ThreadMain;
func_800371B4 = Camera_ComputeEyeFromAngles;
func_8003B218 = Geo_NodeUpdateLights;
func_8003C848 = Geo_ProcessCallbacks;
func_8003B48C = Geo_NodeCullDistance;
func_8003B534 = Geo_NodeSwitchCase;
func_800382E4 = GeoNode_CreateLight;
func_8003A370 = Geo_PrepareChildren;
func_8003AC8C = Geo_NodeFog;
func_8003ADA4 = Geo_NodeLight;
func_8003B6D8 = Geo_NodeAnimatedPart;
func_8003B9F0 = Geo_PrepareAnimatedPart;
func_8003CC14 = GeoRender_SetRenderMode;
func_8003CFB8 = GeoRender_SetFogColor;
func_8003CD84 = GeoRender_ApplyMaterialState;
func_8003D270 = GeoRender_BindTexture;
func_8003D70C = GeoRender_SelectMaterialSlot;
func_8003DB38 = GeoRender_InitMaterialState;
func_8003ED18 = ModelAnim_BeginEventContext;
func_8003F210 = ModelAnim_SetAnimation;
func_8003F2C4 = ModelAnim_SetResourceAnimation;
func_8003F874 = PokeIcon_RequestBackgroundForObject;
func_80037B08 = Color_AdjustRGB5551;
func_80041BF0 = PokeIcon_InitLoadContext;
func_80041C98 = PokeIcon_AllocLoadContext;
func_80041D84 = PokeIcon_AllocSpecialModelContext;
func_80037C80 = Color_AdjustRGBA8;
func_8003DD2C = GeoRender_FlushMaterialSlots;
func_8003F9AC = SceneObject_SetModelVariant;
func_80041548 = Fragment_ProcessGeoLayout;
func_80041E2C = PokeIcon_InitResourceArchives;
func_80042484 = Model_FindLowestTextureAddress;
func_800425C0 = PokeIcon_ApplyResourceLoadResult;
func_800412B0 = Fragment_LoadResourceFromRomRange;
func_80041780 = PokeIcon_LoadResourceList;
func_800284C0 = Audio_LookupScaledRatio;
func_80033488 = GbAudio_UpdateChannelIfEnabled;
func_800355E4 = Audio_RequestIfChanged;
func_8002730C = Audio_FindEnabledChannel;
func_800273B4 = Audio_FindLowestPriorityChannel;
func_80033E34 = GbAudio_ReadChannelParameters;
func_80034C58 = GbAudio_StartSequenceChannel;
func_80034F30 = GbAudio_GetActiveChannelMask;
func_800319D0 = GbAudio_QueueRegisterWrite;
func_80033890 = GbAudio_UpdateNoiseRegisters;
func_80034D00 = GbAudio_QueueChannelReset;
func_80034ABC = GbAudio_StartSequence;
func_80035068 = Audio_ReadRomBlocking;
func_800334C0 = GbAudio_UpdateSquare1Registers;
func_80033670 = GbAudio_UpdateSquare2Registers;
func_80026BB4 = Audio_DebugSampleHistogram;
func_80034118 = GbAudio_ReadPackedChannelParameters;
func_80025F84 = Audio_InitializeBufferMemory;
func_80026E08 = Audio_ConfigureEventChannel;
func_80026F44 = Audio_SetupEventVoice;
func_800271DC = Audio_SelectEventChannel;
func_8002702C = Audio_UpdateEventVoiceParameters;
func_8002397C = Audio_GetSpeciesMaskBit;
func_800354B4 = Audio_SetModeBlocking;
func_800266F8 = Audio_GetEventConfigIndex;
func_800262F0 = Audio_ResetCategoryState;
func_80026C80 = Audio_ProcessChannelEvent;
func_8003691C = MtxF_SetOrthonormalBasis;
func_80035FFC = MtxF_SetRotationTranslation;
func_8003614C = MtxF_SetRotationTranslationF;
func_80036284 = MtxF_SetRotationAndTransformTranslation;
func_80036430 = MtxF_SetRotationScaleTranslation;
func_800365B8 = MtxF_SetRotationAndScaledTranslation;
func_80035D14 = MtxF_SetLookAt;
func_80036F0C = MtxF_ToFixed;
func_8003A7F4 = Geo_NodeModelRoot;
func_8003C10C = Geo_NodeShadowTexture;
func_8003BCB4 = Geo_NodeModelPart;
func_80033CA0 = GbAudio_ProcessChannelStream;
func_80032F0C = GbAudio_ResetState;
func_80028340 = Audio_UpdateDeferredSounds;
func_8002818C = Audio_QueueDeferredSound;
func_80031638 = Audio_UpdateCommandQueue;
func_80027BD4 = Audio_BuildAndDispatchSoundEvent;
func_8003946C = GeoOverlay_BuildFadeQuad;
func_8003C390 = Geo_NodeShadow;
func_8004300C = ModelPreview_TryCopySelection;
func_80043450 = ModelPreview_UpdateAutoRotation;
func_80042C68 = ModelPreview_Create;
func_80042D8C = ModelPreview_RefreshSelection;
func_80042EB8 = ModelPreview_SetSelection;
func_800430B4 = ModelPreview_ApplyEditControls;
func_8006179C = Pokemon_GetDVForStat;
func_8006183C = Pokemon_CalculateStat;
func_80061ADC = Pokemon_StatExpForTarget;
func_80061ED0 = Pokemon_LevelFromExp;
func_80060AC8 = GbText_DecodeCharForMode;
func_80060B74 = GbText_EncodeCharForMode;
func_80061D8C = Pokemon_LevelFromExpWithHint;
func_80062390 = Deck_ReadEntries;
func_8006249C = Deck_WriteEntries;
func_80062808 = Pokemon_ValidateSpeciesForGbPort;
func_80062884 = Pokemon_ValidateMovesForGbPort;
func_80062614 = GbMail_ImportRecord;
func_80061940 = Pokemon_ClampCurrentStat;
func_80064728 = Pokemon_GetDisplaySpecies;
func_80063A8C = Pokemon_FindEvolutionMethod;
func_80063D54 = Pokemon_CanLearnGen1Machine;
func_80063838 = Pokemon_GetBaseStat;
func_800640F8 = Pokemon_GetMoveLearnLevelForVersion;
func_800641CC = Pokemon_IsSmeargleMoveAllowed;
func_82D00108 = SpeciesMask_Invert_fragment82;
func_82D001C0 = MenuSelection_StepSkipping_fragment82;
func_82D00704 = DeckEntry_InitDefaults_fragment82;
func_82D00784 = MenuName_HasNonspace_fragment82;
func_82D0034C = DeckMenu_LoadEntries_fragment82;
func_82D007CC = DeckName_CommitEdit_fragment82;
func_82D00BB4 = DeckMenu_HandleSettingsInput_fragment82;
func_82D0183C = DeckMenu_EditBoundedValue_fragment82;
func_82D026C4 = DeckMenu_DispatchState_fragment82;
func_82D0213C = DeckMenu_SwapEntries_fragment82;
func_84200038 = Species_HasType_fragment80;
func_842000EC = Ratio_ScaleToByte_fragment80;
func_842001BC = TypeScore_AddCoefficient0D_fragment80;
func_84200258 = TypeScore_AddCoefficient0E_fragment80;
func_842002F4 = TypeScore_AddCoefficient0F_fragment80;
func_84201170 = MoveDamage_LoadStats_fragment80;
func_84201234 = MoveDamage_ComputeBase_fragment80;
func_8420138C = MoveDamage_ApplyTypeFactors_fragment80;
func_8420151C = MoveDamage_ApplyEffect_fragment80;
func_84201728 = MoveAccuracy_AdjustLevelDifference_fragment80;
func_84201408 = MoveDamage_ApplyPowerEffect_fragment80;
func_842018A8 = TeamCandidates_Reset_fragment80;
func_84202020 = TeamScores_Rank_fragment80;
func_84202198 = TeamCandidates_VisitMembers_fragment80;
func_8420300C = TeamCandidate_PromoteChoice_fragment80;
func_842018FC = MoveEffect_UsesDamageSimulation_fragment80;
func_84201DDC = TeamMember_SumMatchupValues_fragment80;
func_84202EE4 = TeamCandidate_SelectLead_fragment80;
func_842024CC = TeamCandidate_ApplySharedWeakness_fragment80;
func_84202798 = TeamCandidates_InsertRanked_fragment80;
func_842017D0 = TeamParameters_Load_fragment80;
func_84203090 = TeamRoster_ApplyCandidateOrder_fragment80;
func_84201AEC = TeamMember_ComputeMatchupValue_fragment80;
func_842022F0 = TeamCandidate_PassesRules_fragment80;
func_84300350 = ByteList_RemoveFirst_fragment81;
func_843005B8 = MoveRules_MatchesEffect_fragment81;
func_84301AEC = Pokemon_ShuffleMoves_fragment81;
func_8430022C = ByteList_ChooseRandom_fragment81;
func_8430049C = MoveLists_ApplySelectionWeights_fragment81;
MoveLists_ApplySpeciesWeights_fragment81 = MoveLists_ApplySelectionWeights_fragment81;
func_84300CC0 = MoveSelection_ChooseFirst_fragment81;
func_84301094 = MoveSelection_ChooseSecond_fragment81;
func_84301490 = MoveSelection_ChooseFourth_fragment81;
func_84300020 = HeldItem_ForSpecies_fragment81;
func_843000C8 = HeldItem_ForMoveType_fragment81;
func_8430188C = MovePools_ClassifyLearnable_fragment81;
func_843006B0 = HeldItem_IsRedundantForType_fragment81;
func_84300A54 = SpeciesCandidates_AddType_fragment81;
func_84300B30 = SpeciesCandidates_PopulateTypes_fragment81;
func_84301CB4 = TeamRoster_Shuffle_fragment81;
func_844000C4 = ByteList_ChooseRandom_fragment86;
func_84400348 = ByteList_FindIndex_fragment86;
func_844006F8 = MoveSelection_AssignThree_fragment86;
func_844007D8 = Pokemon_GenerateLevel100_fragment86;
func_844003E4 = MovePools_ClassifyCandidate_fragment86;
func_84400528 = MoveSelection_ChooseSlot_fragment86;
func_844008E4 = Teams_GenerateLevel100_fragment86;
func_81B00020 = RoomDecor_SetBed_fragment87;
func_81B000B4 = RoomDecor_SetCarpet_fragment87;
func_81B0019C = RoomDecor_SetPlant_fragment87;
func_81B00230 = RoomDecor_SetPoster_fragment87;
func_81B00CA0 = RoomDecor_RestoreSavedView_fragment87;
func_81B00E58 = RoomDecor_SetByCategory_fragment87;
func_81B00788 = RoomDecor_RebuildObjects_fragment87;
func_81C00050 = MysteryGift_RollItemIndex_fragment88;
func_81C004E4 = MysteryGift_SelectReward_fragment88;
func_81C00174 = MysteryGift_RollDecorationIndex_fragment88;
func_81C00408 = MysteryGift_ReceiveReward_fragment88;
func_81C0034C = MysteryGift_TryPrepareSelections_fragment88;
func_81C00584 = MysteryGift_BuildTeam_fragment88;
func_8822D140 = LabPC_SwapBytePairContents;
func_8822D180 = LabPC_SortBytePairContents;
func_8822D238 = LabPC_CompareRankedBytePairs;
func_8822D2F4 = LabPC_FindPrimaryByteOrderIndex;
func_8822D3A8 = LabPC_FindAlternateByteOrderIndex;
func_8822DB28 = LabPC_DestroyOwnedLists;
func_8822D7B4 = LabPC_UpdateSortDialogInput;
func_8822D89C = LabPC_CreateSortDialog;
func_8822DC84 = LabPC_UpdateListChoiceDialogInput;
func_8822DEBC = LabPC_DrawListChoiceDialog;
func_8822D45C = LabPC_ApplyBytePairSortOrder;
func_8823145C = LabPC_DrawInColumnSwapHighlights;
func_88231540 = LabPC_DrawInColumnSwapEntries;
func_882316D0 = LabPC_DrawCrossColumnSwapHighlights;
func_88231784 = LabPC_DrawCrossColumnSwapEntries;
func_882318F0 = LabPC_DrawQuantityTransferHighlights;
func_882319A4 = LabPC_DrawQuantityTransferEntries;
func_88231B20 = LabPC_DrawListSwapHighlights;
func_88231C04 = LabPC_DrawListSwapEntries;
func_88231D70 = LabPC_DrawCrossColumnListSwapHighlights;
func_88231E24 = LabPC_DrawCrossColumnListSwapEntries;
func_88231F60 = LabPC_DrawCrossColumnListMoveHighlights;
func_88232014 = LabPC_DrawCrossColumnListMoveEntry;
func_88232130 = LabPC_DrawListFadeHighlights;
func_882321F8 = LabPC_DrawListFadeEntry;
func_882322F0 = LabPC_MarkUnflaggedListEntries;
func_8823233C = LabPC_DrawListExchangeHighlights;
func_8823243C = LabPC_SetListExchangeAlphaCompare;
func_882324D4 = LabPC_DrawListExchangeEntries;
func_882328C0 = LabPC_DrawFieldSwapHighlights;
func_882329A4 = LabPC_DrawFieldSwapLabels;
func_88232B90 = LabPC_DrawRecordTransferHighlights;
func_88232C68 = LabPC_DrawRecordTransferEntries;
func_88232EC8 = LabPC_DrawMoveFieldHighlight;
func_88232F88 = LabPC_DrawMoveFieldValue;
func_88233040 = LabPC_StartMoveFieldAnimation;
func_882331D8 = LabPC_DrawStatChangeHighlights;
func_88233330 = LabPC_DrawStatChangeValues;
func_882330E0 = LabPC_FinishStatChangeAnimation;
func_88233484 = LabPC_StartStatChangeAnimation;
func_88902E8C = LabPC_FindLevelUpEvolution;
func_88902C3C = LabPC_FormatColoredMoveName;
func_889030D8 = LabPC_FindFireStoneEvolution;
func_88903150 = LabPC_FindWaterStoneEvolution;
func_889031A4 = LabPC_FindLeafStoneEvolution;
func_889033FC = LabPC_DrawSelectableTextList;
func_889034DC = LabPC_InitTwoChoiceDialog;
func_88903B2C = LabPC_CloseMessageDialog;
func_88903C50 = LabPC_OpenMessageDialog;
func_889035FC = LabPC_DrawMoveDetails;
func_88900030 = LabPC_InitEvolutionView;
func_889027A4 = LabPC_OpenEvolutionView;
func_8005F808 = GbSave_AccessEventFlag;
func_8005FA1C = GbSave_GetRoomDecorations;
func_8005FAB4 = GbSave_GetSavedMapX;
func_8005FB40 = GbSave_GetSavedMapY;
func_8005FD24 = GbSave_GetRoomSpriteIds;
func_8005FC7C = GbSave_SetRoomMapBlock;
func_8005FDB0 = GbSave_SetMapObjectState;
func_8005FE58 = GbSave_GetMapActor;
func_8005FF0C = GbSave_GetMapObject;
func_8005FFB4 = GbSave_GetRoomDecoration;
func_8005892C = GbSave_WriteGen1SaveBlock;
func_8005BF28 = GbSave_GetGen1BoxCount;
func_8005E12C = GbSave_IsGiftTrainerUnrecorded;
func_800601A4 = GbSave_GetUnownDexEntry;
func_8005A92C = GbSave_ReadAuxiliaryStatus;
func_8005BFA8 = GbSave_GetBoxCount;
func_8005C2B4 = GbSave_SetGen1ItemPair;
func_8005F5D4 = GbSave_SetRelativeRtcTime;
func_80058880 = GbSave_ReadGiftDataAndSyncFlags;
func_8005B280 = GbSave_GetGen2BoxBuffer;
func_889007A0 = LabPC_HandleChoiceInput;
func_88900B08 = LabPC_OpenChoiceWindow;
func_88900C78 = LabPC_HandleMovePaneInput;
func_8005C9E0 = GbSave_IsRecordTypeAvailable;
func_8005CAA4 = GbSave_GetRecordCapacity;
func_8005CBA0 = GbSave_GetRecordSize;
func_8006092C = GbSave_GetGen2HeaderFlag80;
func_8005BBD4 = GbSave_ReadGen2BoxPokemon;
func_8005BD4C = GbSave_WriteGen1BoxPokemon;
func_8005BE08 = GbSave_WriteGen2BoxPokemon;
func_8005BA88 = GbSave_ReadGen1BoxPokemon;
func_8005CCD8 = GbSave_GetGsRecordCount;
func_8005CDDC = GbSave_GetCrystalRecordCount;
func_8005D698 = GbSave_ReadRecord;
func_8005D778 = GbSave_WriteRecord;
func_8005C41C = GbSave_ClampInventoryPacket;
func_8005D194 = GbSave_TruncateCrystalRecordCount;
func_8005D4FC = GbSave_IncrementCrystalRecordCount;
func_8005EF78 = GbSave_WriteGen2BoxName;
func_8005B778 = GbSave_WriteGen1PartyPokemon;
func_8005A174 = GbSave_ResetPortCache;
func_8005F110 = GbSave_ResetPortState;
func_800564BC = GbPak_SelectRamBank;
func_80056870 = GbPak_ReadIdAndDetectRam;
func_80056F7C = GbPak_InitializeCartridge;
func_800574E0 = GbPak_ReadClock;
func_80057640 = GbPak_WriteClock;
func_80056390 = GbPak_EnableRamAccess;
func_80056C98 = GbPak_InitializePorts;
func_8005655C = GbPak_ReadWriteRam;
func_8005777C = GbPak_PollConnection;
func_80002178 = Memmap_SetSegments;
/* Segment (16 * 8 bytes) and fragment (240 * 8 bytes) memory maps in src/2CA0.c. */
gSegments = D_800CC5B0;
gFragments = D_800CC630;
func_84165510 = OwnerAnchoredFourStream_Init;
func_84165670 = OwnerAnchoredFourStream_Start;
func_841659A0 = OwnerAnchoredFourStream_UpdateNodeChain;
func_84166130 = TrailEffectPool_Init;
func_84166270 = TrailEffectPool_Start;
func_8416691C = TrailEffectPool_IsComplete;
func_84166F60 = DoubleTextureTrail_InitPool;
func_841670A8 = DoubleTextureTrail_Spawn;
func_841674C0 = DoubleTextureTrail_Update;
func_841677C4 = DoubleTextureTrail_UpdateAll;
func_84167864 = DoubleTextureTrail_DrawStrips;
func_84168000 = DoubleTextureTrail_DrawAll;
func_84168540 = BattleAnim_SixSlotTrail_ResetPool;
func_84168680 = BattleAnim_SixSlotTrail_Spawn;
func_84169BA8 = AuxiliaryEffect_Alloc;
func_84169C74 = AuxiliaryEffect_Spawn;
func_84169DBC = AuxiliaryEffect_Update;
func_84169F18 = AuxiliaryEffect_DrawOne;
func_8416A050 = AuxiliaryEffect_Draw;
func_84168CA4 = BattleAnim_SixSlotTrail_UpdateSlot;
func_84169040 = BattleAnim_SixSlotTrail_UpdateAll;
func_81804FD0 = WidgetState_Update;
func_81804BC8 = WidgetState_RefreshTransitionStatus;
func_81801FA0 = WidgetTexture_GetDescriptor;
func_81802168 = WidgetText_GetString;
func_818021B4 = WidgetText_GetBufferedString;
func_81803BB8 = WidgetSelection_GetValuePointer;
func_81803BE8 = WidgetSelection_GetMask;
func_81803558 = WidgetText_DrawRecord;
func_81803668 = WidgetText_DrawRecordList;
func_818036D8 = WidgetText_DrawRecordWithSetup;
func_81803720 = WidgetText_DrawRecordListWithSetup;
func_81801FE8 = WidgetTexture_TileViewport;
func_818024B0 = WidgetTexture_SetWeightedColors;
func_81802BAC = WidgetTexture_ApplyStyle;
func_81803964 = WidgetTexture_DrawRecord;
func_81803CD4 = WidgetSelection_WrapAngle;
func_81803D44 = WidgetSelection_AngleDifference;
func_81804534 = WidgetSelection_DrawMarker;
func_81802EA0 = WidgetFrame_DrawNineSlice;
func_83101244 = Fragment6_DrawSelectionControls;
func_83101C80 = Fragment6_InitializeSelectionState;
func_83101400 = Fragment6_DrawAvailableEntryList;
func_83101804 = Fragment6_DrawSavedEntryList;
func_83100DBC = Fragment6_HandleAvailableListScroll;
func_830018B0 = Fragment7_DrawSavedRecordList;
func_83002988 = Fragment7_DrawRecordSummary;
func_83008188 = Fragment7_DrawSelectedRecordView;
func_8300A898 = Fragment7_RunSelectionMenu;
func_83001A3C = Fragment7_DrawFirstRecordListPanel;
func_83001BA4 = Fragment7_DrawSecondRecordListPanel;
func_83008DC0 = Fragment7_SelectSavedRecord;
func_830096B8 = Fragment7_InitializeRecordCollections;
func_83008740 = Fragment7_DrawRecordStatus;
func_83008A68 = Fragment7_SelectTeamRecord;
func_83008BB8 = Fragment7_HandleTeamListScroll;
func_830090D0 = Fragment7_HandleRecordListScroll;
func_830095B8 = Fragment7_SelectOtherRecord;
func_83009BD0 = Fragment7_OpenRecordPanel;
func_830022F0 = Fragment7_HandleTeamGridScroll;
func_830061BC = Fragment7_RefreshRecordCompatibility;
func_83007D40 = Fragment7_DrawSlidingRecordPanel;
func_8300928C = Fragment7_DrawRecordListIndicators;
func_83000CB4 = Fragment7_RefreshCollectionCompatibility;
func_83001000 = Fragment7_LoadTeamVisualResources;
func_8300112C = Fragment7_LoadControllerDeck;
func_83007568 = Fragment7_HandleTeamActions;
func_83007788 = Fragment7_BuildControllerTeam;
func_830078E4 = Fragment7_HandleTeamPartActions;
func_83008494 = Fragment7_HandleRecordActions;
func_83000AA4 = Fragment7_ClassifyHeldItem;
func_830013A8 = Fragment7_DrawModeHeader;
func_83003F40 = Fragment7_DrawProfileRecordRow;
func_83004CBC = Fragment7_DrawTeamListRows;
func_830098A0 = Fragment7_InitializeRecordPanel;
func_83003000 = Fragment7_DrawRuleSelectionList;
func_830025AC = Fragment7_DrawSecondTeamListPanel;
func_83006B48 = Fragment7_HandleBankTransferActions;
func_8300AA58 = Fragment7_InitializeRuleBank;
func_8300AEEC = Fragment7_InitializeTeamBank;
func_8300B284 = Fragment7_LoadTeamBank;
func_8300B330 = Fragment7_InitializeProfileBank;
func_8300ADA4 = Fragment7_SaveRuleBank;
func_8300AE40 = Fragment7_LoadRuleBank;
func_8300B1CC = Fragment7_SaveTeamBank;
func_8300B504 = Fragment7_IsValidProfilePokemon;
func_8300B818 = Fragment7_SaveProfileBank;
func_8300ABCC = Fragment7_RemoveRuleRecord;
func_8300B038 = Fragment7_RemoveTeamRecord;
func_8300B0DC = Fragment7_SwapTeamRecords;
func_8300B468 = Fragment7_RemoveProfileRecord;
func_8300B728 = Fragment7_SwapProfileRecords;

func_84155A44 = BattleMoveState_CopySelectedMoves;
func_8415623C = BattleMoveState_RefreshSelectedMoves;
func_84155BD4 = BattleMoveState_ApplySelectedMoveEffects;

func_8415AC64 = BattleAnim_SetTerrainGridPointValue;
func_8415A9E4 = BattleAnim_InitializeTerrainGrid;
func_8415AD58 = BattleAnim_UpdateTerrainGrid;
func_84159D30 = BattleAnim_BuildTerrainCameraBounds;
func_84159FA8 = BattleAnim_SampleTerrainHeightAndSlope;
func_84156CCC = BattleAnim_StartEffect19Radial20_EmitVariantD;
func_8415782C = BattleAnim_StartEffect98Radial20_EmitVariantD;
func_84157ADC = BattleAnim_StartEffect11Trail50Alt_Update;
func_84157CDC = BattleAnim_StartEffect57Trail50_Update;
func_84157128 = BattleAnim_StartEffect7TexturedRibbonSheet_Emit;
func_8415839C = BattleAnim_StartEffect62OwnerLinkedFourStream_Upda;
func_84158588 = BattleAnim_StartEffect67OwnerAnchoredFourStream_In;
func_84158914 = BattleAnim_StartEffect26DoubleTextureTrail_Emit;
func_84158C4C = BattleAnim_StartEffect47SixSlotTrail_Emit;
func_84158F00 = BattleAnim_StartEffect4DoubleTextureTrail_Emit;
func_8415923C = BattleAnim_StartEffect77DoubleTextureTrail_Emit;
func_84159584 = BattleAnim_StartEffect70DoubleTextureTrail_Emit;
func_841597AC = BattleAnim_StartEffect39CombinedTrail_EmitDoubleTe;
func_84159A50 = BattleAnim_StartEffect39CombinedTrail_EmitSixSlot;
func_84157398 = BattleAnim_StartEffect33Radial20_Emit;
func_8415BBA0 = Strip400_Initialize;
func_8415C644 = Radial20_StartStraight;
func_8415C884 = Radial20_StartYVelocityWave;
func_8415CC74 = Radial20_StartZVelocityWave;
func_8415BD48 = Strip400_Update;
func_8415D074 = Radial20_StartPositionWaves;
func_8415D4C4 = Radial20_UpdateNodes;
func_8415C2E0 = Strip400_Draw;
func_8415DBBC = Radial20_Draw;
func_8415F264 = RippleGrid16_RecomputeNormal;
func_8415F8E8 = RippleGrid16_FillVertex;
func_8415F9A0 = RippleGrid16_Update;
func_8415FC60 = RippleGrid16_BuildViewMatrix;
func_8415FD8C = RippleGrid16_Draw;
func_8415F0D0 = RippleGrid16_Initialize;
func_841605F4 = PhaseGrid16_RecomputeNormal;
func_84160C20 = PhaseGrid16_FillVertex;
func_84160CD8 = PhaseGrid16_Update;
func_84160EEC = PhaseGrid16_BuildViewMatrix;
func_84160250 = PhaseGrid16_AddRipple;
func_841603A0 = PhaseGrid16_Initialize;
func_84161018 = PhaseGrid16_Draw;
func_841614E0 = FlatGrid16_Initialize;
func_84161CF4 = FlatGrid16_FillVertex;
func_84162078 = FlatGrid16_BuildViewMatrix;
func_84162C88 = TexturedRibbonSheet_IsComplete;
func_84161670 = FlatGrid16_RecomputeNormal;
func_84161DAC = FlatGrid16_Update;
func_841621A4 = FlatGrid16_Draw;
func_84162660 = TexturedRibbonSheet_Init;
func_84162798 = TexturedRibbonSheet_Start;
func_84162DE8 = TexturedRibbonSheet_Draw;
func_84155820 = BattleMoveState_RefreshSelectedStats;
func_84155DB4 = BattleMoveState_FindStrongestMove;
func_84155CB8 = BattleMoveState_UpdateMoveSlot;
func_84155AC4 = BattleMoveState_RecordMoveAgainstSlot;
func_841562BC = BattleMoveState_CopyPartyStatToRecord;
func_841502D0 = BattlePlan_ApplyPursuitMultiplier;
func_84152CD8 = BattlePlan_HasOnlyNormalOrFightingMoves;
func_84153780 = BattlePlan_AddConditionCountBonus;
func_84150268 = BattlePlan_UpdateMoveAccuracy;
func_84152600 = BattlePlan_AddStealableItemBonus;
func_84152D6C = BattlePlan_CountHitObstacles;
func_84152E10 = BattlePlan_AddHitObstacleBonus;
func_84151F9C = BattlePlan_AddLeechSeedBonus;
func_8415252C = BattlePlan_AddHealBellBonus;
func_84152EE8 = BattlePlan_AddPerishSongBonus;
func_841537FC = BattlePlan_AddRainDanceBonus;
func_84153930 = BattlePlan_AddSunnyDayBonus;
func_84153B10 = BattlePlan_HasUnfavorableStages;

/* Campaign rename aliases (branch-relative): forward aliases resolve
   old-name externs against included C; reverse aliases resolve our new-name
   references against origin's still-asm definitions. */
func_800052C4 = Sched_HandleRspEvent;
func_8000A080 = profiler_log_worker_time;
func_800162D0 = AudioLoad_DmaSlowCopy;
func_8001644C = AudioLoad_InitAsyncLoads;
func_8004A858 = Ui_DrawGradientQuad;
func_800630F0 = Type_IdToChartIndex;
func_800631B4 = Type_ChartIndexToId;
func_81800A90 = Gfx_SetupOrthoProjection;
func_82800490 = fragment10_main;
func_88000080 = Envelope_Advance;
func_8131001C = MathUtil_Atan2d_fragment14;
func_8840011C = ModelPreview_UpdateAutoRotation_fragment33;
func_88508B10 = TradeCable_UpdateLightWaitPulse;
func_88508CAC = TradeCable_UpdateLightFlashPulse;
func_885096E0 = TradeCable_SpawnBallTrailGhost;
func_87C00D14 = MathUtil_Atan2d_fragment48;
func_86706874 = GeoCallback_OrientToCamera;
func_86900020 = GeoCallback_InitCamera;
func_8FC00218 = Gfx_DrawTexturedFrame16;
func_8410A4F8 = BattleStage_SetBackdropBlendColor;
func_84120464 = BattleAnim_InitSwayOffset;
func_84124514 = BattleDamage_ComputeFlailReversalPower;
func_84149568 = MoveDamage_ComputeBase_fragment79;
func_81600450 = Rect_Contains;
func_816028E4 = Fragment11_SetClippedScissor;
func_816039B0 = Fragment11_DrawThickPanelFrame;
func_81603CD0 = Fragment11_DrawTexturedPanelBorder;
func_816044AC = Fragment11_DrawBorderedPanelFill;
func_8131001C = MathUtil_Atan2d_fragment14;
func_88000080 = Envelope_Advance;
func_8840011C = ModelPreview_UpdateAutoRotation_fragment33;
func_88508B10 = TradeCable_UpdateLightWaitPulse;
func_88508CAC = TradeCable_UpdateLightFlashPulse;
func_885096E0 = TradeCable_SpawnBallTrailGhost;
func_87C00D14 = MathUtil_Atan2d_fragment48;
func_86706874 = GeoCallback_OrientToCamera;
func_86900020 = GeoCallback_InitCamera;
func_8410A4F8 = BattleStage_SetBackdropBlendColor;
func_84120464 = BattleAnim_InitSwayOffset;
func_84124514 = BattleDamage_ComputeFlailReversalPower;
func_84149568 = MoveDamage_ComputeBase_fragment79;
func_8FC00218 = Gfx_DrawTexturedFrame16;
func_84153CB8 = BattlePlan_AddPsychUpBonus;
func_841514F8 = BattlePlan_CountResistingMoveSlots;
func_841515AC = BattlePlan_AddConversionBonus;
func_84151E44 = BattlePlan_AddMimicBonus;
func_8415169C = BattlePlan_AddFlinchBonus;
func_84152980 = BattlePlan_ScoreCurse;
func_84151270 = BattlePlan_AddRampageBonus;
func_84151128 = BattlePlan_ScoreHaze;
func_84150538 = BattlePlan_ScorePoison;
func_841506D0 = BattlePlan_ScoreBurn;
func_84150878 = BattlePlan_ScoreFreeze;
func_841503B0 = BattlePlan_ScoreSleep;
func_841509E0 = BattlePlan_ScoreParalysis;
func_84153028 = BattlePlan_AddSandstormBonus;
func_841531D4 = BattlePlan_ScoreEndure;
func_84150B14 = BattlePlan_ScoreStatIncrease;
func_84150EA4 = BattlePlan_ScoreStatReduction;
func_84153554 = BattlePlan_AddBatonPassBonus;
func_8412F49C = BattleEffect_HealByWeather;
func_841315C4 = BattleCommand_RunSequence;
func_84136CA8 = BattleSnapshot_AdvanceWriteSlot;
func_84127C88 = BattleDamage_RollCriticalHit;
func_8412D950 = BattleEffect_ClearPartyStatus;
func_82601A84 = RecordNames_LoadFourSlots;
func_82601BB0 = RecordNames_FormatTwoSlots;
func_82601D2C = RecordNames_LoadTwoSlots;
func_82601E70 = RecordNames_LoadSelectedOrDefaultSlots;
func_82601F90 = RecordText_SelectAndMeasure;
func_82601968 = RecordText_CopyUnassignedEntries;
func_82602AC0 = RecordNames_LoadUnassignedFourSlots;
func_82602CF4 = RecordNames_LoadSelectedOrDefaultPair;
func_82603814 = RecordOwners_AnyUnassigned;
func_82602B9C = RecordNames_LoadTwoSlotsOptionalDefaults;
func_826039A0 = RecordSelection_RunPhaseLoop;
func_82600BA0 = RecordSelection_ChooseSortedIndices;
func_82600D38 = RecordSelection_PrepareTwoParties;
func_841118E0 = BattleAnim_AllocateSideObjects;
func_841121CC = BattleAnim_SetAnimationAndFrame;
func_84112648 = BattleAnim_RunObjectCallbacks;
func_8411275C = BattleAnim_LoadModelResource;
func_8410DEB4 = BattleAnim_AdjustCameraDistance;
func_841146D4 = BattleAnim_ApplyAnimationRecord;
func_84116F7C = BattleAnim_BeginMoveAnimation;
func_8411D1A8 = BattleAnim_UpdateTimedEffectSequence;
func_84112B64 = BattleAnim_LoadSpecialModel;
func_84117744 = BattleAnim_UpdateMoveFramesAndCamera;
func_841187E4 = BattleAnim_DispatchAnimationStart;
func_84119AB4 = BattleAnim_UpdateModelEventSequence;
func_841193E0 = BattleAnim_DispatchDelayedCategory;
func_84119CF0 = BattleAnim_InitializeCategorySequence;
func_8410CF80 = BattleAnim_UpdateCameraHeightTarget;
func_84117E94 = BattleAnim_UpdateTimedMoveEvents;
func_841119CC = BattleAnim_SelectCameraPreset;
func_84110C6C = BattleAnim_UpdateCameraFromInput;
func_84110B2C = BattleAnim_UpdateCameraWave;
func_84116BC0 = BattleAnim_ConfigureAnimationCamera;
func_8411BB04 = BattleAnim_InitializePackedModelState;
func_84113590 = BattleAnim_LoadCameraTrackResource;
func_84113658 = BattleAnim_LoadSpeciesCameraPreset;
func_8411A7D8 = BattleAnim_ResetPackedModelState;
func_84111EC4 = BattleAnim_ClearFinishedEventTrack;
func_84111774 = BattleAnim_RunCameraStageCallbacks;
func_841156D0 = BattleAnim_UpdateAscentPhase;
func_8411DAE0 = BattleAnim_UpdateBothSideCallbacks;
func_84112C98 = BattleAnim_RefreshSpeciesModel;
func_82603B20 = TrailEffect_Advance;
func_826040D8 = TrailEffect_Initialize;
func_826042A0 = TrailEffect_DrawAll;
func_82507DC0 = CellularTransition_SeedCells;
func_82507EE8 = CellularTransition_FindEmptyNeighbors;
func_8250850C = CellularTransition_Draw;
func_841153DC = BattleAnim_UpdateTimedFinishPhase;
func_84117AA0 = BattleAnim_DispatchActionFeedback;
func_84115B34 = BattleAnim_UpdateBurrowTransition;
func_8411D7F8 = BattleAnim_InitializeActorFromSide;
func_84118C08 = BattleAnim_RefreshCategoryCamera;
func_841189EC = BattleAnim_DispatchCategoryRecord;
func_841114A8 = BattleAnim_UpdateAudioProjections;
func_8411CD38 = BattleAnim_UpdateSideViewportTransition;
func_84118DD4 = BattleAnim_UpdateCategoryActionTimeline;
func_8411C418 = BattleAnim_UpdateSideTrackViewportTransition;
func_841170A0 = BattleAnim_InitializeCategoryAction;
func_8411BCC8 = BattleAnim_UpdateCategoryCameraSequence;
func_84113E7C = BattleAnim_ConfigureGuardedCategoryCamera;
func_84114BF4 = BattleAnim_UpdateMoveTimeline;
func_8410D5CC = BattleAnim_AdjustCameraDistanceMild;
func_8410D9B8 = BattleAnim_AdjustCameraDistanceLowerBands;
func_8410DAC8 = BattleAnim_AdjustCameraDistanceStrong;
func_84122A0C = BattleAnim_UpdateTerrainPose;
func_84122EEC = BattleAnim_InitSignedRotatedMotion;
func_84123150 = BattleAnim_InitRotatedMotion;
func_841212A0 = BattleAnim_UpdateStagedTurn;
func_84121920 = BattleAnim_UpdateWideOscillation;
func_84123CF4 = BattleAnim_UpdateTimedOscillation;
func_84123F60 = BattleAnim_InitMovementByType;
func_84124104 = BattleAnim_UpdateMovementByType;
func_84123468 = BattleAnim_InitAuxiliaryGravityMotion;
func_84123664 = BattleAnim_UpdateAuxiliaryGravityMotion;
func_8412328C = BattleAnim_UpdateRotatedMotion;
func_84120700 = BattleAnim_InitActorFromActionFlags;
func_8620050C = SceneMotion_CreateThreeModels;
func_86201790 = SceneMotion_IsCrossXZNonnegative;
func_86203BA8 = SceneMotion_CopyNodePositionsToModels;
func_86203C58 = SceneMotion_RunSubsteps;
func_862009E4 = SceneCollision_TestBoundedPlaneHit;
func_86203DE8 = SceneFlags_MarkWhenCountsMatch;
func_86207D40 = Geometry_TestSphereContact;
func_86207F34 = Geometry_TestSegmentContact;
func_86207EB0 = Geometry_ComputePlaneParameter;
func_86207BC0 = Geometry_ComputeLineProjection;
func_86207A80 = Geometry_IsPointInTriangleXZ;
func_86207650 = SceneAux_UpdatePosition;
func_86207760 = SceneAux_RenderModel;
func_86207874 = SceneAux_CreateModels;
func_862079C0 = SceneAux_LoadResources;
func_86207280 = SceneModels_SelectAlternateAnimation;
func_862073CC = SceneModels_CreatePairs;
func_862067B4 = SceneMotion_ComputeNearbyDirection;
func_86206C34 = SceneInput_AdvanceSelectionPhase;
func_86206D20 = SceneInput_UpdateCpuSelection;
func_86206920 = SceneInput_SelectScoredDirection;
func_86205500 = SceneModel_InitPlayerAttachment;
func_86205B8C = SceneModel_StartPlayerAction;
func_86205C8C = SceneModel_SelectPlayerDirection;
func_86205D98 = SceneModel_UpdateAnimationState;
func_862057A8 = SceneMotion_RemoveInwardVelocity;
func_86205A7C = SceneMotion_ResolvePlayerContacts;
func_862061B0 = SceneModel_UpdateAnimatedPosition;
func_86205F34 = SceneModel_UpdateAlternateAnimation;
func_86206334 = SceneModel_InitPlayers;

func_8AB02F94 = TextReference_GetText;
func_8AB04BD4 = TextPanels_UpdateVisibility;
func_8AB03D10 = TextRow_SetOrangeState;
func_8AB0178C = TextNumber_DrawCallback;
func_8AB01850 = TextLabel_DrawCallback;
func_8AB01ED4 = TextPreview_InitializeModel;
func_8AB01FC8 = TextPreview_DrawRgba16Rect;
func_8AB02240 = TextPreview_DrawImage80;
func_8AB03ED4 = TextHighlight_AnimateScales;
func_8AB02A58 = TextReference_BuildShuffledRange;
func_8AB02438 = TextChoice_ShuffleAndRefresh;
func_8AB04C94 = TextInterface_DrawMarkers;
func_8AB02D14 = TextReference_BuildModeSelection;
func_8AB02644 = TextReference_BuildShuffledPairs;
func_8AB05300 = TextInterface_RunMainLoop;
func_8AB05538 = TextInterface_Run;
func_8AB0E350 = TextMode8_HandlePromptState;
func_8AB0D330 = TextMode8_InitCpuAnswerSettings;
func_8AB0D4BC = TextMode8_ChooseCpuAnswerMask;
func_8AB0F2F0 = TextMode8_HandleRowCleanupState;
func_8AB0DFC0 = TextMode8_UpdateState;
func_8AB0E0F4 = TextMode8_DrawState;
func_8AB0E8B4 = TextMode8_RevealPromptText;
func_8AB0E684 = TextMode8_HandlePrePromptState;
func_8AB0E9E8 = TextMode8_HandleAnswerInput;
func_81005B50 = DisplayList_BuildScrollingDualTexture;
func_81005DB4 = DisplayList_InitScrollingDualTexture;

/* Species-dependent particle emission. */
func_810045C4 = Particle31_UpdateSpeciesEffectTrigger;
func_81003F58 = Particle31_SpawnSpeciesEffect;
func_81005524 = Particle31_DisplayListCallback;

func_81004818 = Particle31_DrawAndUpdateSpeciesEffect;

func_80016890 = AudioLoad_ProcessAsyncLoad;

func_8001A5B4 = AudioPlayback_SetFontInstrument;

func_8001AFE0 = AudioPlayback_NoteReleaseAndTakeOwnership;

func_8001AA34 = AudioList_InitNoteFreeList;

func_8001AC38 = AudioList_FillNotePool;

func_8001B59C = AudioPlayback_NoteInitAll;

func_8001B218 = AudioPlayback_AllocNote;

func_8001AAD8 = AudioList_ClearNotePool;

func_80019C08 = AudioPlayback_NoteSetResamplingRate;

func_8001B8D0 = AudioScript_SequencePlayerProcessSound;

func_8001BD00 = AudioEffects_InitVibrato;

func_8001B6D0 = AudioScript_SequenceChannelProcessSound;

func_8001BABC = AudioEffects_UpdateVibrato;

func_8001BE44 = AudioEffects_UpdateAdsr;

func_8001A6F8 = AudioPlayback_SeqLayerDecayRelease;

func_80019760 = AudioPlayback_InitSampleState;

func_8001C97C = AudioScript_SequenceChannelEnable;

func_8001DEB0 = AudioScript_GetInstrument;

func_8001DF24 = AudioScript_SetInstrument;

func_8001F6D4 = AudioScript_ProcessSequences;

D_827032B0 = fragments_22_fragment22_14B090;
D_827032B4 = fragments_22_fragment22_14B090 + 4;

func_8001C6C8 = AudioScript_SeqLayerDisable;

func_8001CB9C = AudioScript_InitLayerFreelist;

func_8001CA3C = AudioScript_SequencePlayerDisable;

func_8001CCC8 = AudioScript_SeqLayerProcessScript;

func_8001CDE4 = AudioScript_SeqLayerProcessScriptStep1;

func_8001C570 = AudioScript_SeqChannelSetLayer;

func_8001F8C0 = AudioScript_InitSequencePlayerChannels;

func_86300FE4 = Fragment51_CloneScaledActor;

func_863036FC = Fragment51_UpdateState;

func_863024A8 = Fragment51_UpdateResults;

func_86300DD4 = Fragment51_ComputeActorInput;

func_863018C4 = Fragment51_DrawTintedMaterial;

func_86302F9C = Fragment51_DrawSceneFrame;

func_863001BC = Fragment51_UpdateScores;

func_86300074 = Fragment51_CountTopScorers;

func_863010A8 = Fragment51_UpdatePlayerAnimations;

func_863039DC = Fragment51_Run;

func_8630328C = Fragment51_UpdateRoundProgress;

func_86301B3C = Fragment51_InitPlayerActor;

func_86301250 = Fragment51_UpdateResultAnimations;

func_863031A4 = Fragment51_UpdateSpawnCount;

func_86301F0C = Fragment51_InitScene;

func_82506910 = Fragment21_SetRecordDefaults;

func_82507C98 = Fragment21_RequestClose;

func_82507D04 = Fragment21_SetRecordColorTransition;

func_82506AD4 = Fragment21_CreateType1Record;

func_82506E98 = Fragment21_CreateType1RecordWithValues;

func_82506888 = Fragment21_FindFreeRecord;

func_825068C4 = Fragment21_FindRecord;

func_825049DC = Fragment21_UpdateSelectionInput;

func_825075B0 = Fragment21_UpdateContextAndRecords;

func_82507078 = Fragment21_UpdateLayoutTransition;

func_825073B0 = Fragment21_UpdateCloseTransition;

func_82505758 = Fragment21_DrawTexturedBorder;

// Interior slot-coordinate pair named by re-extracted data.
D_8600D9B8 = D_8600D9B0 + 8;
/* Audio context (Ocarina of Time / Majora's Mask gAudioContext); src/libaudio/load.c reads it typed. */
gAudioContext = D_8011BE90;

// Interior labels of the command/event queues and selection state (src/2C1B0.c)
// and the recent-sound history (src/229E0.c), at their original runtime addresses.
D_800D1A90 = gAudioCommandQueue;
D_800D1A94 = gAudioCommandQueue + 4;
D_800D1A98 = gAudioCommandQueue + 8;
D_800D1AB8 = gAudioQueuedState;
D_800D1ABA = gAudioQueuedState + 2;
D_800D1ABC = gAudioQueuedState + 4;
D_800D1ACC = gAudioQueuedState + 20;
D_800D1ACE = gAudioQueuedState + 22;
D_800D1AD0 = gAudioQueuedState + 24;
D_800D1AD2 = gAudioQueuedState + 26;
D_800D1AD4 = gAudioQueuedState + 28;
D_800D1AD8 = gAudioRecentSoundHistory;
D_800D1ADC = gAudioRecentSoundHistory + 4;
D_800D1AE0 = gAudioRecentSoundHistory + 8;
D_800D1AE4 = gAudioRecentSoundHistory + 12;
D_800D1B34 = gAudioRecentSoundHistory + 92;
D_800D1B38 = gAudioHistorySelection;
D_800D1B3A = gAudioHistorySelection + 2;
D_800D1B3B = gAudioHistorySelection + 3;

// Labels inside the BSS spans that src/2C1B0.c defines as D_800D1B40, D_800D1B64,
// D_800D1B68, D_800D2610, D_800D2618 and D_800D2620.
D_800D1B5E = D_800D1B40 + 30;
D_800D1B60 = D_800D1B40 + 32;
D_800D1B62 = D_800D1B40 + 34;
D_800D1B65 = D_800D1B64 + 1;
D_800D1B6A = D_800D1B68 + 2;
D_800D1B6C = D_800D1B68 + 4;
D_800D1B6E = D_800D1B68 + 6;
D_800D1B70 = D_800D1B68 + 8;
D_800D1B78 = D_800D1B68 + 16;
D_800D1B7C = D_800D1B68 + 20;
D_800D1B80 = D_800D1B68 + 24;
D_800D1B84 = D_800D1B68 + 28;
D_800D1B88 = D_800D1B68 + 32;
D_800D1B8C = D_800D1B68 + 36;
D_800D1B90 = D_800D1B68 + 40;
D_800D1B98 = D_800D1B68 + 48;
D_800D1BEC = D_800D1B68 + 132;
D_800D1C40 = D_800D1B68 + 216;
D_800D1C48 = D_800D1B68 + 224;
D_800D2128 = D_800D1B68 + 1472;
D_800D2608 = D_800D1B68 + 2720;
D_800D260C = D_800D1B68 + 2724;
D_800D2614 = D_800D2610 + 4;
D_800D261C = D_800D2618 + 4;
D_800D2621 = D_800D2620 + 1;
D_800D2622 = D_800D2620 + 2;
D_800D2627 = D_800D2620 + 7;
D_800D2628 = D_800D2620 + 8;
D_800D2629 = D_800D2620 + 9;

// Compatibility entry for assembly callers of the command-queue clear.
func_80031564 = Audio_ClearCommandQueue;

// Compatibility entry for assembly callers of the command-queue disable.
func_800315E8 = Audio_DisableCommandQueue;
/* func_8130DEB8's loop end pointer, one past fragment14_104FC0's D_813127DC table. */
D_813127E0 = D_813127DC + 0x4;

func_8AE00AF4 = Fragment46_BuildLookupMatrices;
func_8AE013B4 = Fragment46_CollectRecordData;
func_8AE01600 = Fragment46_FindNeighborVariants;
func_8AE03BDC = Fragment46_DrawRecordRange;
func_8AE057A8 = Fragment46_UpdateSelectionVisibility;

func_8AC00028 = Fragment43_CopyMenuColors;
func_8AC013FC = Fragment43_DrawTextEntries;
func_8AC02DA0 = Fragment43_DualTextureCallback;
func_8AC039A4 = Fragment43_FillRectangleCallback;

// Complete typed view of the assembly-owned fragment 55 main state.
gStage55MainState = D_8670BB48;
/* func_867043AC: second name for the per-player state array so its end-of-turn block
 * gets its own address live range (retail register choice there), and an f32 scalar
 * view of D_8670B3D4 (declared as s32[][4] earlier in fragment55_code.c). */
D_86728408x = D_86728408;
D_8670B3D4f = D_8670B3D4;

func_8670018C = Stage55_DrawAnimatedResource;
func_86708EDC = Stage55_UpdateTransition;
func_86709934 = Stage55_UpdateResourcePools;
func_8670A790 = Stage55_RunStage;

func_8AC017B0 = Fragment43_DrawForwardTextureStrip;
func_8AC0198C = Fragment43_DrawReverseTextureStrip;
func_8AC02A34 = Fragment43_SecondaryTextureCallback;
func_8AC030EC = Fragment43_ClippedTextureCallback;

// Three-float view of the assembly-owned camera target.
gFragment46CameraTarget = D_8AE084D0;

func_8AE00020 = Fragment46_PlaySound;
func_8AE020FC = Fragment46_InitializeSelection;
func_8AE03324 = Fragment46_DrawVariantDetails;
func_8AE03970 = Fragment46_DrawCategoryDetails;
func_8AE05CB4 = Fragment46_HandleSelectionInput;

func_82402B1C = Fragment13_DrawScrollIndicatorPanel;
func_8240330C = Fragment13_DrawPageIndicatorPanel;
func_8AC01160 = Fragment43_DrawDarkOverlayRect;
func_8AC0479C = Fragment43_GrowthRectCallback;

func_8670408C = Stage55_UpdateModelSounds;
func_8670427C = Stage55_UpdateModelFade;
func_867068EC = Stage55_SpawnVariantEffect;
func_8AE05118 = Fragment46_DrawSelectionFrame;
func_8240239C = Fragment13_DrawTintedPanel;

func_8AE01738 = Fragment46_RefreshSavedSelection;

func_84127194 = BattleTurn_CheckMoveStatus;

func_82402E28 = Fragment13_DrawScrollingLabelPanel;

func_8413DE28 = Battle_InitState;

func_87F097B0 = Fragment64_IncrementMatchingCounters;
func_8AC0036C = Fragment43_TryGrantCompletionReward;

func_800318FC = Party_CountLivingGroupMembers;
func_84133B14 = Battle_ApplySwitchInState;
func_8413DA18 = Battle_LoadPlayerDeck;

func_87F098F4 = Fragment64_AdvancePanelAnimation;

func_87F0A3E8 = Fragment64_UpdateBounceAndConfirm;
func_87F09B7C = Fragment64_DrawExpandingPanel;

func_87F0A098 = Fragment64_StartPlayerPanel;

func_8260166C = RecordSelection_LoadSelectedParties;

func_82601070 = RecordSelection_LoadLevelMatchedParties;

func_82601298 = RecordSelection_InitializePartyRecords;

func_826030E4 = RecordSelection_InitializeDisplayContext;

func_82B07E18 = ImageFade_UpdateAndDraw;

func_8005EB3C = GbSave_CountBitmapBits;

func_86A059AC = ItemBounds_ContainsPlayerPosition;

func_87E0CEE4 = ListSlots_ResetEntryState;

func_88213450 = StorageList_GetEntry;

func_88213A94 = StorageList_UpdateScrollCount;

func_882157DC = Text_CopyCharacterPrefix;

func_8821B498 = StorageList_BuildPointers;

func_8821C004 = StorageList_FilterPointers;

func_86A03F48 = ItemQueue_TryPush;

func_86A05504 = CollisionBounds_ContainsPoint;

func_86A05B4C = ItemBounds_SumCostsAtPoint;

func_86A05C94 = ItemBounds_AnyContainsPoint;

func_82B02334 = Panel_InitializeAlternatingSlide;

func_80059B08 = GbSave_LoadMainSave;

func_8005F190 = GbSave_ReadRtcTime;

func_8005F37C = GbSave_ReadRtcTimeWithSavedOffset;

func_8005F3E0 = GbSave_WriteRtcTime;

func_8821B5EC = StorageList_Initialize;

func_88217DA8 = StorageList_DrawCategoryLabel;

func_8413EDF8 = BattleUi_DrawTexturedBorder;

func_84143F18 = BattleUi_DrawNameLabel;

func_84144410 = BattleUi_DrawNameRow;

func_84146DBC = BattleUi_UpdateElementColor;

func_87E0E88C = ListSlots_UpdateState;

func_80059EF8 = GbSave_LoadRequestedBuffers;

func_82B0128C = TeamRules_ValidateSelection;

func_87E0D278 = ListSlots_StartAlternatingAnimations;

func_87E0D520 = ListSlots_UpdateAlternatingAnimations;

func_822016C8 = AreaSelect_ResetPortAnims;

func_8FB024BC = Fragment9_UpdateSelectionPointers;

func_80059320 = GbSave_WriteRequestedBuffers;

func_80058614 = GbSave_ReadCrystalMainSave;

func_82B03538 = Panel_DrawHeadingAndOptions;

func_882159A0 = StorageList_DrawRows;

func_86A014D0 = StageCountdown_UpdateAndCheckExit;

func_87E0DC98 = ListSlots_UpdateTransferAnimation;

func_87E0E9B0 = ListSlots_DrawPanel;

func_8005B378 = GbSave_ReadGen1PartyPokemon;

func_8005B4B8 = GbSave_ReadGsPartyPokemon;

func_8005B5D4 = GbSave_ReadCrystalPartyPokemon;

func_84144EF4 = BattlePanel_DrawVerticalBorders;

func_841450B4 = BattlePanel_DrawColumnAndRowBorders;

func_84145340 = BattlePanel_DrawGridBorders;

func_8005E420 = GbSave_BuildGen1SpeciesBitmap;

func_86A0588C = ItemBounds_ContainsRotatedOffset;

func_87E0C900 = ListSlots_FindSelectedRecord;

func_87E0DB40 = ListSlots_UpdateEntryCycling;

func_86A001B0 = StageState_ResetPoolsAndDefaults;

func_86A05678 = PlayerBounds_ContainsPointExceptPlayer;

func_84143508 = BattlePanel_DrawPartyLevelHpColumns;

func_841436EC = BattlePanel_DrawPartyLevelHpGrid;

func_841438EC = BattlePanel_DrawSelectedLevelHpAndPp;

func_8005A364 = GbTower_ValidatePortCartridge;

func_82B01904 = Panel_InitCupSelection;

func_8005A60C = GbSave_CollectGsFeatureFlags;

func_8005A98C = GbSave_CollectCrystalFeatureFlags;

func_8005E8A0 = GbSave_SetSeenOwnedBits;
D_8160C10C = D_8160C0F0 + 0x1C;
D_81407954 = D_81407950 + 4;

func_80058288 = GbSave_ReadGoldSilverMainSave;

func_800589A4 = GbSave_WriteGoldSilverMainSave;

func_8006072C = GbSave_RepairCrystalEggTrainerNames;

func_8412DDC0 = BattleCommand_Nightmare;

func_8412DE90 = BattleCommand_NoOp074;

func_8412E82C = BattleCommand_RolloutPower;

func_8412E944 = BattleCommand_NoOp084;

func_8290A2F4 = Scene67_DefaultCallback;

func_8290B934 = Scene67_UpdateModelMotionPositiveX;

func_8290BADC = Scene67_UpdateModelMotionNegativeX;

func_84133714 = Battle_QueueSwitchInHpMessage;

func_84136440 = BattleDialogue_CollectEntriesForSide;

func_8412A804 = BattleEffect_ApplyOneHitKo;

func_8290B5A4 = Scene67_UpdateSpinningMotionNegativeX;

func_8290B76C = Scene67_UpdateSpinningMotionPositiveX;

func_8290C0F4 = Scene67_UpdateSpinningMotionPositiveY;

func_8290C2A8 = Scene67_UpdateSpinningMotionNegativeY;

func_84131664 = Battle_RunSideCommandSequence;

func_8290C45C = Scene67_UpdateDepthMotion;

func_8290C6D0 = Scene67_UpdateHeadingMotion;

func_8290C908 = Scene67_UpdateSpinningHeadingMotion;

func_8290CB2C = Scene67_UpdateCountdownFade;

func_8290BEEC = Scene67_UpdateAlternatingAnimationMotion;

func_8290CD54 = Scene67_UpdateStaggeredAnimations;

func_8290D124 = Scene67_UpdateFadeOutSequence;

func_8290D42C = Scene67_UpdateDirectionalMotion;

func_8412E510 = BattleCommand_PerishSong;

func_841330BC = Battle_ProcessLowHpHeldItems;

func_84128664 = BattleEffect_HandleMoveFailure;

func_841308A8 = BattleCommand_BeatUp;

func_8413BC64 = BattleSelection_HandleQuitDialogInput;

func_8413DB28 = BattleSelection_InitSideStates;

func_84128D48 = BattleEffect_ApplySecondaryPoison;

func_84129374 = BattleEffect_ApplySecondaryBurn;

func_84129900 = BattleEffect_ApplySecondaryParalyze;

func_8412E680 = BattleCommand_StartSandstorm;

func_8412AAE8 = BattleEffect_ApplyConfusion;

func_8412B958 = BattleEffect_ApplyParalyze;

func_8412B65C = BattleEffect_ApplyPoisonOrToxic;

func_8412C294 = BattleEffect_ApplyDisable;

func_8412DE98 = BattleCommand_Curse;

func_8412955C = BattleEffect_ApplySecondaryFreeze;

func_8413146C = BattleCommand_EmitSelfStatUpAnim;

func_8290A208 = Scene67_UpdateRecordTransform;

func_84138A0C = BattleSelection_ShowChoiceError;

func_84139618 = BattleSelection_HandlePartyChoice;

func_8413B870 = BattleSelection_HandleCoopRosterInput;

func_8413D7AC = BattleParty_InitializeFallbackTeam;

func_8413794C = BattleSnapshot_ApplySideChanges;

func_8413C820 = Battle_UpdatePhase;

func_8413DD94 = BattleSnapshot_InitializeBuffer;

func_84135A2C = BattleSnapshot_AppendText;

func_8413B468 = BattleSelection_HandleSmallRosterInput;

func_8413B5D4 = BattleSelection_HandleLargeRosterInput;

func_8413A6CC = BattleSelection_ShowRosterOverlay;

func_841350F4 = BattleSnapshot_SetPartyMember;

func_84137778 = BattleSnapshot_UpdateDisplay;

func_8413677C = BattleSnapshot_SetSideChange;

func_84136D9C = BattleSnapshot_AdvanceSideChanges;

func_84138EA4 = BattleSelection_ConfirmChoice;

func_84134A6C = BattleSnapshot_BuildHeader;

BattleAnim_StopOwnerCategoryParticles = BattleMove_IsSleepTalkEffectExcluded;

func_8412D390 = BattleMove_HasSleepTalkChoice;

func_8412D4A8 = BattleMove_IsSleepTalkSlotEligible;

func_84131F80 = BattleMove_GetCurrentPriority;

func_841339D0 = Battle_RefreshSideAfterSwitch;

func_841264CC = BattleMove_IsSleepTalkEffectExcluded;

func_841280D8 = BattleDamage_ApplyTypeAndWeather;

func_84126CD0 = BattleMove_ResolveSelectedMoves;

func_84125CF8 = BattleStats_ApplyGuardedStageChange;

func_84132B9C = Battle_ProcessPpRestoringHeldItems;

func_8412EE5C = BattleDamage_AccumulateBaseDamage;

func_841278E4 = BattleMove_AnnounceUse;

func_8412C95C = BattleDamage_ApplySpecialFormula;

func_8412CBE8 = BattleEffect_ApplyEncore;

func_8412CDA4 = BattleEffect_ApplyPainSplit;

func_84127DB8 = BattleDamage_PrepareAttackDefense;

func_8412EC70 = BattleEffect_ApplyPresent;

func_84131AF8 = Battle_ApplyResidualStatusDamage;

func_84132350 = Battle_ResolveFutureSight;

func_841320E8 = Battle_SelectTurnOrder;

func_84132778 = Battle_ApplyTrappingDamage;

func_841318C0 = Battle_InitializeActivePokemon;

func_8412ADF8 = BattleEffect_ApplySecondaryConfusion;

func_84128EC0 = BattleEffect_ApplySleep;

func_84124F40 = Battle_SeedRandomByteBuffer;

func_84133C10 = Battle_ResolveOpponentFaint;

func_84133F10 = Battle_ResolveSideAfterCommands;

func_86800298 = Fragment56_AnimatedTextureCallback;

func_86807120 = Fragment56_RunSceneLoop;

func_8680671C = Fragment56_UpdateModelGridTransforms;

func_868000AC = Fragment56_TextureFadeCallback;

func_86806CD8 = Fragment56_UpdateModelAnimations;

func_86800B98 = Fragment56_UpdateScaledParameters;

func_86805AA4 = Fragment56_InitModelGroups;

func_868058C0 = Fragment56_UpdatePoolCompletion;

func_86805DB8 = Fragment56_ResetMovingModels;

func_86800D5C = Fragment56_InitStateRecords;

func_86801160 = Fragment56_UpdateBallisticModels;

func_86806180 = Fragment56_UpdateMovingModels;

func_841334D8 = Battle_QueueHpLossFeedback;

func_80050878 = GbTower_LoadPartyIcons;

func_8004FC58 = UiImageNode_DrawUnscaled;

func_8004FA6C = UiImageNode_SetRenderState;

func_8004FE00 = UiImageNode_DrawTiled;

func_80050218 = UiTextNode_Draw;

func_8004F64C = UiPanelNode_Draw;

func_800505A4 = UiAnimationCursor_NextFrame;

func_80050640 = UiAnimationCursor_Step;

func_841252D0 = Battle_LoadMoveCommandStream;

func_8004F2D0 = Ui_DrawMirroredTextureBorder;

func_84124410 = Battle_ApplyAccuracyEvasionStages;

func_81400884 = Fragment12_DrawChoicePanel;

func_81400A50 = Fragment12_DrawCompactChoicePanel;

func_81400C24 = Fragment12_DrawMessagePanel;

func_81400DE8 = Fragment12_DrawValueMessagePanel;

func_81400FA4 = Fragment12_DrawCompactValueMessagePanel;

func_814025E8 = Fragment12_DrawScrollingFooter;

func_81401DB0 = Fragment12_DrawLowerAnimatedPanel;

D_81407877 = D_81407874 + 3;

func_814018F4 = Fragment12_DrawUpperAnimatedPanel;

func_81402A64 = Fragment12_RankActiveRows;

func_81403758 = Fragment12_GetInterpolatedPanelY;

func_8140487C = Fragment12_GetInterpolatedPanelRect;

func_81404E68 = Fragment12_HandleSelectionInput;

func_81403304 = Fragment12_AssignActiveRowsToSlots;

func_81406700 = Fragment12_DrawSelectionPanels;

func_814063A0 = Fragment12_DrawImageAndLabelPanels;
func_82000020 = Fragment16_InitGridState;
func_82000100 = Fragment16_UpdateGridFill;
func_822068E0 = AreaSelect_InitFadeState;
func_82205B00 = AreaSelect_OptionTextColorCb;

/* The caller already masks the renderer's argument to one byte. */
func_8AF0AB84_word_arg = func_8AF0AB84;

/* The vertex blend weight and its one-float aggregate share the O32 argument slot. */
func_8006E944_weight = func_8006E944;

/* The species filter narrows both halfword arguments to byte IDs. */
func_8AF1F490_halfwords = func_8AF1F490;
/* Interior addresses of src/6670.c D_800CE060[4] (ControllerState, 0x28 bytes
 * each) that other owners still name directly: the per-port records referenced
 * by the D_80087204/08/0C pointer table in asm/us/data/85DA0.data.s, and the
 * +0x10 view used by src/fragments/13/fragment13_EEC50.c. */
D_800CE070 = D_800CE060 + 0x10;
D_800CE088 = D_800CE060 + 0x28;
D_800CE0B0 = D_800CE060 + 0x50;
D_800CE0D8 = D_800CE060 + 0x78;
/* Fragment 54: row-offset views inside the C-defined D_86606B80/D_86606BC0 tables. */
D_86606B84 = D_86606B80 + 4;
D_86606BC4 = D_86606BC0 + 4;

/* Fragment 17 fade counter. Separate name preserves IDO's retail load/store sequence. */
sGbFadeInWaitTimerRead = D_8220D84C;

/* GB Tower APU: u16 view of NR43/NR44 inside D_815125E0 (gb_tower_emulator_15957C0.c). */
D_815125E6 = D_815125E0 + 0x6;

/* Names taken from the Diaulos port (team-hippodrome/diaulos) for bss the
 * decomp still splits by address. */
sSfxChannelRecords = D_80090BB8;
sGbRegQueue = D_800D27C0;
sBinArchive = D_82919D14;
sHofRoot = D_8291B868;
sHofModelBlob = D_8291B86C;
sHofTexture = D_8291B870;
sSelectedRecord = D_8AE084E8;
sUiRoot = D_8AE09948;
sMonTextures = D_8AE0A164;

/* Audio heap filter tables, AudioSpec presets, tempo ticks per beat, and sample-bank
 * cache direction flag (src/libaudio/heap.c); kept as aliases while the data stays split by address. */
sLowPassFilterData = D_8008D660;
sHighPassFilterData = D_8008D760;
sBandStopFilterData = D_8008D850;
sBandPassFilterData = D_8008DEE0;
gAudioSpecs = D_80094658;
sAudioTicksPerBeat = D_800A42A2;
sSampleBankCacheApply = D_800D12F0;

sPokedexResultCount = D_88601896;

/* Fragment 17 (area_select) geo callback aliases referenced by fragment17_data.data.s. */
func_82206FBC = AreaSelect_SlowkingPartDrawCb;
func_822072D0 = AreaSelect_MarillPartDrawCb;
func_822075D0 = AreaSelect_SentretPartDrawCb;
func_8220AA08 = AreaSelect_CursorSpriteDrawCb;
func_8220A5BC = AreaSelect_CursorShadowDrawCb;

/* Fragment 17 (area_select) semantic data/rodata/bss aliases (verified via code + pj64-stadium). */
sGbCheckFrameCount = D_8220D770;
sCartArcDuration = D_8220D778;
sCartArcInitVelX = D_8220D77C;
sCartArcInitVelY = D_8220D780;
sGbBurstTriggered = D_8220D784;
sGbExitMinY = D_8220D788;
sGbExitInitVelY = D_8220D78C;
sGbExitAccelY = D_8220D790;
sGbCheckPulseColorStart = D_8220D794;
sGbCheckPulseColorEnd = D_8220D797;
sGen1GlowColorRed = D_8220D79C;
sGen1GlowColorGreen = D_8220D7A0;
sGen1GlowColorBlue = D_8220D7A4;
sGen1GlowColorYellow = D_8220D7A8;
sGbParticleSetupDL = D_8220D7B0;
sGbGlowPulsePeriod = D_8220D7E8;
sGbGlowBurstDuration = D_8220D7EC;
sAButtonAnimData = D_8220D800;
sGbCartFlashSetupDL = D_8220D808;
sWin0PulseTimer = D_8220D840;
sMsg0PulseTimer = D_8220D844;
sCartArcStartDelay = D_8220D848;
sGbFadeInWaitTimer = D_8220D84C;
sBgClipMarginLeft = D_8220D850;
sBgClipMarginRight = D_8220D854;
sBgClipMarginTop = D_8220D858;
sBgClipMarginBottom = D_8220D85C;
sGateTextureRenderGfx = D_8220D860;
sAreaConfigs = D_8220D8D0;
sAreaConfigMsgIds = D_8220D8D2;
sSceneContext = D_8220DA08;
sInitialRound2Toggle = D_8220DA0C;
sRound2Unlocked = D_8220DA10;
sAreaSelectMainUiTree = D_8220DA14;
sMessageWindowUiTree = D_8220DA18;
sSubMenuUiTree = D_8220DA1C;
sStrippedQuadGfx = D_8220DA20;
sSlowkingAnimAngle = D_8220DA40;
sSlowkingPartLayouts = D_8220DA44;
sSlowkingPartTextureIds = D_8220DA5A;
sSlowkingPartPositions = D_8220DA6C;
sSlowkingPartOffsets = D_8220DA80;
sMarillAnimAngle = D_8220DA94;
sMarillPartLayouts = D_8220DA98;
sMarillPartTextureIds = D_8220DAAA;
sMarillPartPositions = D_8220DAB8;
sMarillPartOffsets = D_8220DAC8;
sSentretAnimAngle = D_8220DAD8;
sSentretPartLayouts = D_8220DADC;
sSentretPartTextureIds = D_8220DAEE;
sSentretPartPositions = D_8220DAFC;
sSentretPartOffsets = D_8220DB0C;
sSceneRootGeoLayout = D_8220DB1C;
sSubMenuIconAnimDesc = D_8220DB8C;
sMobileFlashStartColor = D_8220DB94;
sMobileFlashEndColor = D_8220DB98;
sMobileFlashFadeInFrames = D_8220DB9C;
sMobileFlashHoldFrames = D_8220DBA0;
sMobileFlashFadeOutFrames = D_8220DBA4;
sWhiteCityAltPrimColor = D_8220DBA8;
sWhiteCityAltEnvColor = D_8220DBAC;
sBattleNowAltPrimColor = D_8220DBB0;
sBattleNowAltEnvColor = D_8220DBB4;
sDifficultyIconScales = D_8220DBB8;
sFadeOverlayGfx = D_8220DBC8;
sCursorSpriteGfx = D_8220DEB0;
sCursorGeoLayouts = D_8220DED8;
sCursorTextureIds = D_8220DEE0;
sCursorDropAccel = D_8220DEF0;
sAreaCursorEntries = D_8220DEF4;
sAreaCursorGateFlags = D_8220DEF8;
sConfirmBurstSetupDL = D_8220E010;
sConfirmBurstSpeed = D_8220E048;
sConfirmBurstInitVelY = D_8220E04C;
sConfirmBurstGravity = D_8220E050;
sConfirmBurstFadeFrames = D_8220E054;
sSuspendPromptOptionMsgIds = D_8220E060;
sSuspendDeleteOptionMsgIds = D_8220E068;
sSuspendPanelSlideInFrames = D_8220E06C;
sSuspendPanelSlideOutFrames = D_8220E070;
sTrainerIdFmt = D_8220E0C0;
sGbParticleScaleRange = D_8220E0C8;
sGbParticleScaleMin = D_8220E0CC;
sLandingEffectFrames = D_8220E1D0;
sAreaSelectContext = D_8220E2D0;
sMaikoSlideOutFlag = D_8220E2F6;
sMaikoEyeAnimCursor = D_8220E2F8;
sGbPortEntries = D_8220E310;
sGbPort0GameId = D_8220E311;
sGbPort0Status = D_8220E315;
sGbPort2Entry = D_8220E338;
sGbCheckContext = D_8220E360;
sGbCheckUiTree = D_8220E364;
sN64ConsolePos = D_8220E368;
sN64ConsoleOffsetY = D_8220E36A;
sGbPortAnims = D_8220E378;
sGbPort0CartExitY = D_8220E3B2;
sGbPort1AnimState = D_8220E3B4;
sGbPort1CartExitY = D_8220E3EE;
sGbPort2AnimState = D_8220E3F0;
sGbPort2CartExitY = D_8220E42A;
sGbPort3AnimState = D_8220E42C;
sGbPort3CartExitY = D_8220E466;
sWindowMorphWin0 = D_8220E468;
sWindowMorphWin1 = D_8220E490;
sGbIntroTimer = D_8220E4B8;
sGbExitTimer = D_8220E4BC;
sGbCheckUiFlags = D_8220E4C0;
sGbBgClipRect = D_8220E4C8;
sGbBgClipRectY = D_8220E4CA;
sGbBgClipRectW = D_8220E4CC;
sGbBgClipRectH = D_8220E4CE;
sPortErrorNodes = D_8220E4D0;
sGbGlowEffects = D_8220E4E0;
sGbGlowEffectPort2 = D_8220E7F8;
sGbCheckFontGroups = D_8220EB10;
sAButtonAnimCursor = D_8220EB50;
sTrainerIdBuf = D_8220EB60;
sGen1WarpLabelOffsets = D_8220EB70;
sSceneHeaderAlias = D_8220EB80;
sSceneFlags = D_8220EB82;
sSceneExitTimer = D_8220EB84;
sPromptTextNode = D_8220EB88;
sMobileStadiumVisible = D_8220EB90;
sGatePanelStates = D_8220EB98;
sGatePanelStatesEnd = D_8220EBE0;
sOptionsSaveData = D_8220EC28;
sBattleNowMenuState = D_8220EC38;
sBackdropFadeStateAlias = D_8220EC40;
sBackdropFadeAlpha = D_8220EC44;
sBackdropFadeTimer = D_8220EC46;
sBackdropRedrawCountdown = D_8220EC48;
sBackdropClipBuffersEnd = D_8220F284;
sSlowkingPartRecords = D_8220F290;
sMarillPartRecords = D_8220F9D8;
sSentretPartRecords = D_8220FFA8;
sSceneRootGeoNode = D_82210578;
sSubMenuIconCursor0 = D_822105A0;
sSubMenuIconCursor1 = D_822105AC;
sSubMenuIconCursor2 = D_822105B8;
sSubMenuIconCursor3 = D_822105C4;
sSubMenuIconCursor4 = D_822105D0;
sSubMenuIconCursor5 = D_822105DC;
sMobileFlashStateAlias = D_822105E8;
sMessageWindowAnimAlias = D_822105F0;
sMessageWindowCurX = D_822105F4;
sMessageWindowCurY = D_822105F6;
sMessageWindowCurW = D_822105F8;
sMessageWindowCurH = D_822105FA;
sMessageWindowCurFillW = D_822105FC;
sMessageWindowCurFillH = D_822105FE;
sOptionTextColorCache = D_82210610;
sOptionTextColor2Cache = D_82210628;
sOptionPanelColorCache = D_82210648;
sOptionPanelColor2Cache = D_82210660;
sPlayerModeColorCache = D_82210678;
sPlayerModeColor2Cache = D_82210680;
sDifficultyColorCache = D_82210688;
sDifficultyColor2Cache = D_82210698;
sCursorStateAlias = D_822106B0;
sCursorFsmState = D_822106B2;
sCursorTimer = D_822106B4;
sCursorFlags = D_822106B6;
sCursorSelectedArea = D_822106B8;
sCursorResult = D_822106BA;
sCursorBobAngle = D_822106BE;
sCursorSwayAngle = D_822106C0;
sCursorScaleX = D_822106C4;
sCursorScaleY = D_822106C8;
sCursorPosX = D_822106CC;
sCursorPosY = D_822106CE;
sCursorSwayX = D_822106D0;
sCursorSwayY = D_822106D2;
sCursorLerpStart = D_822106D4;
sCursorModels = D_822106D8;
sCursorShadowTexture = D_82210844;
sCursorSpriteTexture = D_822109B4;
sConfirmBurstState = D_822109C0;
sConfirmBurstAlpha = D_822109C8;
sConfirmBurstPrimColor = D_822109CC;
sConfirmBurstEnvColor = D_822109CF;
sConfirmBurstTexture = D_822109D4;
sConfirmBurstParticles = D_822109D8;
sLandingEffectPool = D_82210B60;
sLandingEffectPoolEnd = D_82210C20;
sSuspendPrompt = D_82210C30;
sSuspendPromptFsmState = D_82210C32;
sSuspendPromptActivePanel = D_82210C36;
sSuspendPromptResult = D_82210C38;
sSuspendPromptSelection = D_82210C3A;
sSuspendDeleteSelection = D_82210C3C;
sSuspendBattleData = D_82210C40;
sSuspendPanels = D_82210C44;
func_80057C74 = GbSave_IsNameTerminated;
func_80057D74 = GbSave_IsGen1ChecksumValid;
func_80057E08 = GbSave_IsGsChecksumValid;
func_80057EB0 = GbSave_IsCrystalChecksumValid;
func_80058FD0 = GbSave_InvalidateMainSaveChecksum;
func_800590CC = GbSave_ReadGen1BoxBanks;
func_8005914C = GbSave_ReadBoxBanks;
func_800591BC = GbSave_WriteGen1BoxBank;
func_80059234 = GbSave_WriteGen1BoxBanks;
func_80059274 = GbSave_WriteGen2BoxBanks;
func_80059670 = GbSave_ClearBoxBuffers;
func_8005AFF4 = GbSave_SetGen1HasChangedBoxes;
func_8005B848 = GbSave_WriteGsPartyPokemon;
func_8005B924 = GbSave_WriteCrystalPartyPokemon;
func_8005C0B0 = GbSave_GetGen1ItemPair;
func_8005C12C = GbSave_GetGsItemPair;
func_8005C1AC = GbSave_GetCrystalItemPair;
func_8005C2FC = GbSave_SetGsItemPair;
func_8005C348 = GbSave_SetCrystalItemPair;
func_8005C52C = GbSave_ReadGen1Inventory;
func_8005C584 = GbSave_ReadGsInventory;
func_8005C5CC = GbSave_ReadCrystalInventory;
func_8005C694 = GbSave_WriteGen1Inventory;
func_8005C6D8 = GbSave_WriteGsInventory;
func_8005C714 = GbSave_WriteCrystalInventory;
func_8005CB38 = GbSave_GetRecordListCount;
func_8005CFE8 = GbSave_TruncateGen1RecordCount;
func_8005D0B0 = GbSave_TruncateGsRecordCount;
func_8005DAC8 = GbSave_SetTrainerId;
func_8005E278 = GbSave_GetMysteryGiftTimer;
func_8005E2BC = GbSave_SetMysteryGiftTimer;
func_8005E524 = GbSave_AddGen2BoxSpeciesToBitmap;
func_8005E5D8 = GbSave_BuildGsSpeciesBitmap;
func_8005E648 = GbSave_BuildCrystalSpeciesBitmap;
func_8005EE88 = GbSave_GetBoxName;
func_8005F668 = GbSave_AccessGiftDecorationFlag;
func_8005F7E0 = GbSave_ClearGiftDecorationFlag;
func_80060110 = GbSave_GetFirstUnownSeen;
func_80060368 = GbSave_GetCoins;
func_80060538 = GbSave_SetCoins;
func_80050CAC = Save_GetBankBuffer;
func_80050D20 = Save_GetRecordBank;
func_80050DE4 = Save_GetRecordSize;
func_80053230 = Save_GetRecordCapacity;
func_800532C4 = Save_GetRecordListCount;
func_800532F0 = Save_GetRecordEntrySize;
func_80053584 = Save_SetBoxName;
func_80053808 = Save_SetRecordEntryCount;
func_80053908 = Save_IncrementRecordEntryCount;
func_80054210 = Save_GetGbTowerSettings;
func_80054248 = Save_SetGbTowerSettings;
func_80054AA0 = Save_IsStageUnlocked;
func_80054AF4 = Save_UnlockStage;
func_80055A74 = Save_SelectTeamGroup;
func_80055A9C = Save_ReadTeam;
func_80055B14 = Save_WriteTeam;
func_80056024 = Save_GetCastleRoomClearBit;
func_800560F0 = Save_IsRivalUnlocked;
func_80056184 = Save_AreAllCupsCleared;
func_800561E4 = Save_GetGbTowerUnlockTier;
func_8006A35C = BattleSetup_TestFlags;
func_8006A388 = BattleSetup_IsRound2;
func_8006A3B8 = BattleSetup_SetModeCode;
func_8006A3E0 = BattleSetup_GetModeCode;
func_8006A400 = BattleSetup_SetRoom;
func_8006A444 = BattleSetup_SetRules;
func_8006A73C = BattleSetup_GetTrainerSetForRoom;
func_8006AB8C = BattleSetup_SetTrainerSet;
func_8006AC4C = BattleSetup_SetBattleIndex;
func_8006ACCC = BattleSetup_SetBattleCount;
func_8006AD10 = BattleSetup_GetStageForRoom;
func_8006AE90 = BattleSetup_SetStage;
func_8006AFB4 = BattleSetup_IsAcademyTrainerSet;
func_8006B7FC = BattleSetup_GetModeForTeamGroup;
func_8006B854 = BattleSetup_GetTeamGroupForMode;
func_8006CBA0 = BattleSetup_IsLastBattleIndex;
func_8006CDA0 = BattleSetup_RestoreSuspendData;
func_80054B7C = Save_WriteSuspendData;
func_8004B754 = SpeciesTable_GetIndex;
func_8004B920 = SpeciesTable_GetNicknameHueLimit;
func_8004B98C = SpeciesTable_GetShinyModelVariant;
func_8004B9E0 = SpeciesTable_GetShinyColorAdjustment;
func_8004BDB0 = SpeciesTable_SetNicknameHueLimit;
func_8004BE18 = SpeciesTable_SetShinyColorAdjustment;
func_8004C3B0 = BinArchive_GetLoadedFile;
func_8004CA74 = Texture_GetPixelDataSize;
func_8004CB28 = Texture_GetPalette;
func_800339EC = GbAudio_UpdateChannelEffects;
func_80033F20 = GbAudio_CmdReturn;
func_80033F74 = GbAudio_CmdLoop;
func_8003428C = GbAudio_CmdDutyCyclePattern;
func_80034348 = GbAudio_CmdToggleSfx;
func_80034464 = GbAudio_CmdNoteType;
func_80034518 = GbAudio_CmdDutyCycle;
func_8003455C = GbAudio_CmdVolumeEnvelope;
func_8003459C = GbAudio_CmdTempo;
func_800345E8 = GbAudio_CmdOctave;
func_80034614 = GbAudio_CmdTranspose;
func_80034654 = GbAudio_CmdStereoPanning;
func_800346A4 = GbAudio_CmdForceStereoPanning;
func_80034738 = GbAudio_CmdTempoRelative;
func_800347A4 = GbAudio_CmdSfxPriorityOn;
func_800347BC = GbAudio_CmdSfxPriorityOff;
func_8003492C = GbAudio_SetGroupTempo;
func_80034A50 = GbAudio_SetLRTracks;
func_80034D98 = GbAudio_LoadStreamByte;
func_80034EA4 = GbAudio_SetMasterVolumeMax;
func_80034EF0 = GbAudio_RunTicks;
func_80046AC0 = Font_StackSetFont;
func_80046B14 = Font_StackPopFont;
func_80046B2C = Font_SelectLoadedFont;
func_80046BB4 = Font_StackSetEnvColor;
func_80046D70 = Font_StackSetPrimColor;
func_80046F2C = Font_StateSetLineHeight;
func_800470B8 = Font_GetGlyphIndex;
func_80047104 = Font_IdToSlot;
func_80047158 = Font_SizeToId;
func_800471D8 = Font_GetGlyphAdvance;
func_80047244 = Font_GetFontHeight;
func_80047348 = Font_OnStateFreed;
func_80047558 = Font_GetFontAsset;
func_80047634 = Font_SetFlags;
func_80047670 = Font_EnableGlyphClipping;
func_80047790 = Font_IsTagSeparator;
func_800477C4 = Font_NextTagToken;
func_80047BD4 = Font_ParseTagInt;
func_80047D24 = Font_TagFont;
func_80047DC4 = Font_TagEnvColor;
func_80048188 = Font_TagLineHeight;
func_800481C0 = Font_StateSetLetterSpacing;
func_800481FC = Font_TagLetterSpacing;
func_80048344 = Text_ParseStatusTriggerTagArg;
func_80049064 = Font_DrawAlignedText;
func_800493B0 = Font_DrawFormattedV;
func_800496D8 = Font_SelectFont;
func_80049770 = Font_SetEnvColorMode;
func_80049828 = Font_SetPrimColorMode;
func_8006DC50 = Model_GetAnimVertexOffset;
func_8006DE08 = Model_GetVertexBlendWeightIndex;
func_8006DE74 = Model_GetVertexMatrixIndex;
func_8006E7DC = Model_TransformVertexPosition;
func_8006E858 = Model_BlendVertexPosition;
func_8006E944 = Model_AccumulateVertexOffset;
func_8006EFF0 = Model_ApplyLinkSpring;
func_8006F438 = Model_ApplyVertexLinks;
func_8006F548 = Model_ApplyVertexLinksWithOffset;
func_8007074C = ModelRenderer_ResetModelState;
func_80070FDC = Model_StripMatrixRotation;
func_80071068 = Model_ApplyCameraBillboard;
func_80060AAC = GbText_DecodeChar;
func_80060C08 = GbText_DecodeString;
func_80060E88 = GbText_DecodeTrainerName10;
func_80060EF8 = GbText_DecodeName8;
func_80060F88 = GbData_GetDefaultFriendship;
func_80060F90 = GbData_GetDefaultPokerus;
func_80060F98 = GbData_ConvertCatchRateToItem;
func_80061248 = Pokemon_UnpackSaveRecord;
func_800615D0 = Pokemon_PackSaveRecord;
func_800616BC = GbData_WriteGen2PartyMon;
func_80062008 = Species_FromInternalIndex;
func_80062030 = GbData_ValidateSpeciesId;
func_8006236C = Deck_SetCursor;
func_8006276C = GbMail_ExportRecord;
func_80062C30 = GbMail_SetNationalityForLanguage;
func_800637C0 = Pokemon_GetJohtoDexNumber;
func_80063804 = Pokemon_GetSpeciesByJohtoDexNumber;
func_80063A04 = Pokemon_GetGrowthRate;
func_80063A48 = Pokemon_GetEggGroups;
func_80063B7C = Pokemon_GetPreEvolution;
func_80063BF4 = Pokemon_CanLearnGen2Machine;
func_80063C90 = Pokemon_CanLearnGen2MachineMove;
func_80064070 = Pokemon_CanLearnByLevelAnyVersion;
func_800640B4 = Pokemon_CanLearnByLevelGoldSilver;
func_80064404 = Pokemon_IsMoveLegalGoldSilver;
func_8006443C = Pokemon_IsMoveLegalAnyVersion;
func_80064590 = HpBar_GetColorClass;
func_800646C8 = Pokemon_GetStatusText;
func_8006483C = Pokemon_GetEggHatchCategory;
func_80073420 = Species_GetByNameRank;
func_80073450 = Species_GetNameRank;
func_80073510 = Move_GetByNameRank;
func_80073540 = Move_GetNameRank;
func_80073570 = Item_GetByNameRank;
func_800735A0 = Item_GetNameRank;
func_800735D0 = Item_GetByAlternateRank;
func_80073600 = Item_GetAlternateRank;
func_80073828 = Text_CompareNamesForSort;
func_80043950 = PokeIcon_SetSlotSubject;
func_80043A0C = PokeIcon_SetSlotSpecies;
func_80043A30 = PokeIcon_SetSlotPokemon;
func_80043A54 = PokeIcon_SetSlotRotationY;
func_80043AA0 = PokeIcon_SetSlotAnimFrame;
func_80043AEC = PokeIcon_SetSlotPosition;
func_80043B48 = PokeIcon_SetSlotScale;
func_80043B8C = PokeIcon_SetSlotFillColor;
func_80043BD4 = PokeIcon_SetSlotBackdropCallback;
func_8004410C = PokeIcon_GetImage;
func_8004418C = PokeIcon_SetSlotPose;
func_80028CE8 = Audio_GetListNode;
func_80028E60 = Audio_TestAndSetMoveUsed;
func_80031530 = Audio_QueueDelay;
func_80031880 = Announcer_QueueLineWithBank;
func_8003F4DC = SceneObject_SetMaterialAlpha;
func_80003F54 = Flash_EraseSector;
func_800464F8 = Math_CeilDivide;
func_8000B5B0 = String_Append;
func_80002084 = Display_DisableBlackout;

/* cup_select (fragment 19) function aliases referenced from asm data */
func_823049A8 = CupSelect_DrawBannerPlateCallback;
func_82304C88 = CupSelect_DrawBannerLabelCallback;
func_823052FC = CupSelect_DrawBannerCursorCallback;

/* cup_select (fragment 19) data & runtime BSS aliases */
sBannerLabelTextureIds = D_82305BB0;
sPokeCupBannerPlateColors = D_82305BC0;
sPokeCupBannerLabelColor = D_82305BCC;
sPokeCupHighlightColors = D_82305BD0;
sBannerBasePositions = D_82305BD8;
sChallengeCupBannerPlateColors = D_82305BE8;
sChallengeCupBannerLabelColor = D_82305BF4;
sChallengeCupHighlightColors = D_82305C08;
sBannerSlideInFrames = D_82305C10;
sBannerSlideOutFrames = D_82305C14;
sBannerConfirmExitFrames = D_82305C18;
sBannerSpriteSetupDlist = D_82305C20;
sCursorGlowSetupDlist = D_82305C40;
sBannerSlideInStaggerFrames = D_82305C60;
sBannerSlideOutStaggerFrames = D_82305C64;
sBannerPlateGeoLayout = D_82305C70;
sBannerLabelGeoLayout = D_82305CA4;
sBannerCursorGeoLayout = D_82305CD8;
sStadiumSaveRecord = D_82305D70;
sTrophyGlints = D_82305D88;
sCupSelectStateWords = D_82305E68;
sCursorCup = D_82305E6A;
sConfirmedCup = D_82305E6C;
sCursorDivision = D_82305E6E;
sConfirmedDivision = D_82305E70;
sUiFlags = D_82305E72;
sUnlockedDivisions = D_82305E84;
sClearedCupMasks = D_82305E8C;
sClearedPrimeAndChallengeMasks = D_82305E90;
sBaseBgImage = D_82305E94;
sCupBgImage = D_82305E98;
sUiLayoutScript = D_82305E9C;
sUiTreeRoot = D_82305EA0;
sInfoWindowColorNode = D_82305EA4;
sSelectedRulesData = D_82305EA8;
sGeoRootNode = D_82305EAC;
sCupLabelSlideState = D_82305EB4;
sCupLabelSlideStartedCount = D_82305EB6;
sCupLabelSlideFrameCounter = D_82305EB8;
sCupLabelSlideXOffsets = D_82305EBA;
sCupLabelSlideTimer3 = D_82305EC8;
sInfoWindowState = D_82305EDC;
sInfoWindowTimer = D_82305EDE;
sInfoWindowScale = D_82305EE0;
sBgWipeStateVal = D_82305EE4;
sBgWipeReverse = D_82305EE8;
sLittleCupTrophy = D_82306850;
sLittleCupTrophyFlagsPtr = D_82306854;
sPokeCupTrophies = D_82306860;
sPrimeCupTrophy = D_823068A0;
sPrimeCupTrophyFlagsPtr = D_823068A4;
sChallengeCupTrophies = D_823068B0;
sCupNameSavedColor1 = D_823068F0;
sCupNameSavedColor2 = D_82306900;
sCupNameBasePos = D_82306910;
sCupLevelSavedColor1 = D_82306930;
sCupLevelSavedColor2 = D_82306940;
sCupLevelBasePos = D_82306950;
sCursorHandBasePos = D_82306970;
sBannerCursorModel = D_82306980;
sBannerCursorTexture = D_82306AE8;
sBannerPulseFrame = D_82306AEC;
sBannerCursorOffset = D_82306AF0;
sSelectedBannerPos = D_82306AF4;
sBannerState = D_82306AF8;
sBannerAnimState = D_82306AFA;
sBannerStyle = D_82306AFC;
sDivisionBanners = D_82306B00;
sDivisionBanner0Texture = D_82306DD0;
sDivisionBanner0State = D_82306DD4;
sDivisionBanner0RotZ = D_82306DDA;

/* fragment79_3A4030 (battle_engine) function and variable aliases */
func_841347A0 = BattleThread_MainLoop;
func_841348C0 = BattleThread_Create;
func_84134920 = BattleThread_Start;
func_84134944 = BattleThread_Destroy;
func_84134968 = BattleThread_WaitSyncMessage;
Display_QueueFramebufferRequest_fragment79 = BattleThread_SendSyncMessage;
func_841349C0 = Battle_RoundFloatHalfUp;
func_84134A10 = BattleSnapshot_StepDelayTimer;
func_84134CBC = BattleSnapshot_BuildCurrentHeader;
func_84134D04 = BattleSnapshot_GetCurrentCommand;
func_84134D28 = BattleSnapshot_BuildPrevHeader;
func_84134D80 = BattleSnapshot_BuildBookmarkedHeader;
func_84134DD8 = BattleSnapshot_SetCurrentMoveId;
func_84134E00 = BattleSnapshot_OrCurrentAnimFlags;
func_84134E30 = BattleSnapshot_SetCurrentHitResult;
func_84134E7C = BattleSnapshot_SetBookmarkedHitResult;
func_84134EC8 = BattleSnapshot_OrPrevAnimFlags;
func_84134F0C = BattleSnapshot_OrBookmarkedAnimFlags;
func_84134F50 = BattleSnapshot_SetSideFlags;
func_84134F78 = BattleSnapshot_SetCurrentSideFlags;
func_84134FC0 = BattleSnapshot_ClearSideFlags;
func_84134FEC = BattleSnapshot_ClearCurrentSideFlags;
func_84135034 = BattleSnapshot_SetCurrentAnimParams;
func_84135068 = BattleSnapshot_SetPrevAnimParams;
func_841350AC = BattleSnapshot_SetBookmarkedAnimParams;
func_841351EC = BattleSnapshot_SetSideAppearance;
func_8413523C = BattleSnapshot_SetCurrentPartyMember;
func_84135284 = BattleSnapshot_SetPrevPartyMember;
func_841352DC = BattleSnapshot_SetPrevSideAppearance;
func_84135338 = BattleHud_SlideOutSidePanels;
func_8413543C = BattleSnapshot_QueueIdleCamera;
func_84135700 = BattleSnapshot_AreSideChangesDone;
func_8413573C = BattleSnapshot_IsDialogueWaitDone;
func_84135778 = BattleSnapshot_IsReadyToDequeue;
func_84135808 = BattleSnapshot_CheckSwitchInReset;
func_8413584C = Battle_StartExitFadeOut;
func_841358B0 = BattleSnapshot_DequeueNext;
func_84135998 = BattleSnapshot_TryDequeueNext;
func_841359D0 = BattleSnapshot_UpdatePump;
func_84135B00 = BattleSnapshot_AppendCurrentText;
func_84135B40 = BattleSnapshot_AppendPrevText;
func_84135B8C = BattleSnapshot_AppendBookmarkedText;
func_84135BDC = BattleSnapshot_SetTrainerDialogue;
func_84135C78 = BattleSnapshot_SetCurrentDialogue;
func_84135CD4 = BattleSnapshot_SetPrevDialogue;
func_84135D3C = BattleDialogue_CompareEntries;
func_84135DD8 = BattleDialogue_MatchSubParam;
func_84135E4C = BattleDialogue_SelectEntry;
func_84135F94 = BattleDialogue_RollFrequency;
func_84136014 = BattleSnapshot_TryQueueDialogue;
func_841360C0 = BattleSnapshot_TryQueueCurrentDialogue;
func_84136124 = BattleSnapshot_TryQueuePrevDialogue;
func_84136194 = BattleSnapshot_TryQueueBookmarkedDialogue;
func_84136218 = BattleDialogue_ArmEvent;
func_84136294 = BattleDialogue_HasEventRule;
func_841362C8 = BattleDialogue_ClearArmedEvents;
func_841362E4 = BattleDialogue_AddEntry;
func_84136354 = BattleDialogue_RegisterDefaultEntries;
func_84136564 = BattleDialogue_InitAllSides;
func_841365F4 = BattleSnapshot_SetTextMetadata;
func_84136678 = BattleSnapshot_SetCurrentTextMeta;
func_841366C4 = BattleSnapshot_SetPrevTextMeta;
func_84136720 = BattleSnapshot_SetBookmarkedTextMeta;
func_84136A9C = BattleSnapshot_SetCurrentSideChange;
func_84136AF8 = BattleSnapshot_SetPrevSideChange;
func_84136B60 = BattleSnapshot_SetSideStatus;
func_84136B9C = BattleSnapshot_SetCurrentSideStatus;
func_84136BEC = BattleSnapshot_SetPrevSideStatus;
func_84136C48 = BattleSnapshot_SetBookmarkedSideStatus;
func_84136D00 = BattleSnapshot_GetReadSlot;
func_84136D20 = BattleSnapshot_GetWriteSlot;
func_84136D40 = BattleSnapshot_BookmarkWriteSlot;
func_84136D84 = BattleSnapshot_ClearBookmarks;
func_84137404 = BattleAnnouncer_DispatchTextId;
func_841374D0 = BattleAnnouncer_FlushTextBlock;
func_8413753C = BattleHud_ShowTrainerDialogue;
func_84137648 = BattleHud_HideTrainerDialogue;
func_841376B0 = BattleHud_ShowBattleText;
func_8413771C = BattleHud_HideBattleText;
func_84137BD4 = BattleSnapshot_FlushAllImmediate;
func_84137CA4 = BattleSnapshot_ClearFrameFlags;
func_84137D04 = BattleHud_RestoreBattleHpBox;
func_84137DB8 = BattleSnapshot_FlushAndWait;
func_84137ED4 = BattleHud_ShowSelectionMenu;
func_84138364 = BattleHud_SlideOutBattleHpBox;
func_841383B4 = BattleThread_RequestTurnChoices;
func_84138530 = BattleHud_InitSideDisplayState;
func_841385A8 = BattleReplay_RecordChoice;
func_8413860C = BattleReplay_ReadChoice;
func_84138658 = Battle_ScanIllegalPartyMoves;
func_8413882C = BattleSelection_IsAllowedPartnerSlot;
func_8413888C = Battle_HasMoveWithPp;
func_84138960 = Battle_HasUsableMove;
func_84138D74 = BattleSelection_DismissChoiceError;
func_84139244 = BattleSelection_ConfirmStruggle;
func_841392E0 = BattleSelection_ConfirmFirstUsableMove;
func_84139364 = BattleSelection_CancelConfirmedChoice;
func_84139528 = BattleSelection_HandleMoveChoice;
func_84139770 = BattleSelection_ConfirmFirstHealthyMon;
func_841397FC = BattleSelection_EnterSubMenu;
func_84139958 = BattleSelection_ReturnToMainMenu;
func_84139C54 = BattleSelection_OpenQuitDialog;
func_84139D94 = BattleSelection_CloseQuitDialog;
func_84139EB0 = BattleSelection_HandleMainMenuInput;
func_84139F44 = BattleSelection_ShowMoveOverlay;
func_8413A12C = BattleSelection_ShowMoveDetail;
func_8413A340 = BattleSelection_CloseMoveInspect;
func_8413A53C = BattleSelection_HandleMoveInput;
func_8413A8C4 = BattleSelection_ShowDualRosterOverlay;
func_8413AB2C = BattleSelection_ShowPartyMonDetail;
func_8413AD98 = BattleSelection_ShowCoopMonDetail;
func_8413B08C = BattleSelection_CloseRosterInspect;
func_8413B254 = BattleSelection_CloseDualRosterInspect;
func_8413BBEC = BattleSelection_HandleRosterInput;
func_8413BD94 = BattleSelection_HandleConfirmedInput;
func_8413BE1C = BattleSelection_HandleErrorInput;
func_8413BE84 = BattleSelection_UpdateHumanInput;
func_8413BF58 = BattleSelection_UpdateComDriver;
func_8413C0A4 = BattleSelection_AutoResolveTimeout;
func_8413C18C = BattleSelection_UpdateReplayDriver;
func_8413C2C0 = BattleSelection_UpdateDemoDriver;
func_8413C3A8 = BattleSelection_UpdateAllSides;
func_8413C500 = Battle_JudgeTimeUpWinner;
func_8413C6AC = Battle_StartEndSequence;
func_8413C7C0 = Battle_RenderBlankFallback;
func_8413CE84 = Battle_UpdateTimers;
func_8413D254 = BattleSnapshot_GetActiveTextBlock;
func_8413D260 = BattleSnapshot_GetActiveDialogue;
func_8413D26C = BattleHud_GetSideControllerPort;
func_8413D29C = BattleHud_GetSideDisplayState;
func_8413D2C0 = BattleSelection_SetSideUiReady;
func_8413D2E4 = Battle_SignalBattleEnd;
func_8413D358 = BattleHud_GetDisplayedHp;
func_8413D37C = Battle_MainLoop;
func_8413D6D4 = Battle_InitActiveMonFromParty;
func_8413E2EC = Battle_Entry;
sBattleLoopRunning = D_84186150;
sBattleTurnTimerExpired = D_84186154;
sBattleTimeLimitReached = D_84186158;
sBattleMidTurnSwitchFlag = D_8418615C;
sBattleSnapshotBookmarks = D_84186160;
sBattleSnapshotBookmark1 = D_84186164;
sBattleSnapshotBookmark2 = D_84186168;
sBattleSnapshotBookmark3 = D_8418616C;
sBattleSceneRenderEnabled = D_84186170;
sBattleHudRenderEnabled = D_84186174;
sBattleDemoTeamsGenerated = D_84187020;
sBattleThread = D_84193FB0;
sBattleThreadSyncMesg = D_84195160;
sBattleThreadSyncQueue = D_84195164;
sBattleCurrentDamage = D_841951C8;
sBattleThreadStopRequested = D_841951DC;
sBattleContext = D_841951F0;
sBattleTeams = D_841951F8;
sBattleActivePartyMons = D_84195200;
sBattleActivePartyMon1 = D_84195204;
sBattleActiveMons = D_84195208;
sBattleActiveMon1 = D_8419520C;
sBattleComControlEnabled = D_84195210;
sSideDisplayStates = D_84195218;
sSide0DisplayedHp = D_8419521C;
sSideSelectionStates = D_84195248;
sSide0ControllerPort0 = D_84195252;
sSide0ControllerPort1 = D_84195253;
sSide0UiReady = D_84195254;
sSide0MenuPhase = D_84195255;
sSide0RootMenuKind = D_84195256;
sSide1MenuPhase = D_8419526D;
sBattlePhase = D_84195278;
sBattleSelectionCount = D_8419527C;
sBattleSnapshotQueue = D_84195280;
sActiveSnapshot = D_84199D80;
sActiveSnapshotFlags = D_84199D81;
sActiveSnapshotEnabled = D_84199D82;
sActiveSnapshotDuration = D_84199D86;
sActiveSnapshotSide0Color = D_84199D98;
sActiveSnapshotTextBlock = D_84199DE8;
sActiveTextLineCount = D_84199F6A;
sActiveTextStartDelay = D_84199F72;
sActiveTextDurationAndDialogue = D_84199F74;
sActiveDialogueStartDelay = D_84199FFA;
sActiveDialogueDuration = D_84199FFC;
sWaitTrainerDialogueAfterText = D_8419A004;
sIdleCameraActive = D_8419A005;
sIdleCameraStep = D_8419A006;
sIdleCameraUseEntryShot = D_8419A007;
sBattleTimerState = D_8419A008;
sBattleTurnTimeLimit = D_8419A00C;
sBattleElapsedFrames = D_8419A010;
sBattleElapsedSeconds = D_8419A016;
sBattleTimerFlags = D_8419A01A;
sBattleTrainerDialogue = D_8419A020;
sSide0DialogueArmedMask = D_8419A024;
sBattleDemoMode = D_8419A0A0;
sBattleCompletedSelections = D_8419A0A1;
sBattleReplayAborted = D_8419A0A2;
sBattleInputLockoutFrames = D_8419A0A3;

/* Battle engine fragment79 global variable aliases */
sParticleRenderCleanupDL = D_8416A170;
sParticleRenderSetupDL = D_8416A1C0;
sBattleAnimScriptTable = D_84182154;
sMoveAnimIndirectWords = D_84182A18;
sMoveAnimWordLists = D_84182A30;
sMoveAnimRecords = D_84182A5C;
sBattleStageBaseLights = D_841833E0;
sBattleMainGeoLayout = D_84183548;
sBattleSplitGeoLayout = D_84183610;
sProceduralEffectStartTable = D_84183700;
sProceduralEffectUpdateTable = D_84183778;
sProceduralEffectDrawTable = D_841837F0;
sSplitDividerTopColor = D_84183870;
sSplitDividerBottomColor = D_84183874;
sSide0ThumbnailGeoLayout = D_84183878;
sSide1ThumbnailGeoLayout = D_841838D4;
sCamSnapOrbitPresets = D_84183930;
sCamLockedFacingTransforms = D_8418393C;
sCamTargetOrbitPresets = D_84183944;
sCamHitTargetOrbitPresets = D_84183960;
sCamForwardLeadPresets = D_84183970;
sCamDeadzoneSkipSpecies = D_84183988;
sAudioArenaOrigin = D_841839C0;
sAudioReferencePoint = D_841839CC;
sActorRenderFlag2Moves = D_841839E0;
sWithdrawBuiltInShellSpecies = D_841839EC;
sLickBuiltInTongueSpecies = D_841839F4;
sRolloutBuiltInBallSpecies = D_84183A04;
sLassoSqueezeHitMoves = D_84183A0C;
sDelayedEventSignalMoves = D_84183A18;
sFullSleepAnimSpecies = D_84183A28;
sSkipEventTrackSpecies = D_84183A3C;
sFreezeFrameZeroSpecies = D_84183A50;
sFaintFloatingSpecies = D_84183A5C;
sSendOutCamTrackRomOffsets = D_84183A90;
sSendOutCamPresetPool = D_84183AA8;
sBone9TrackingSpecies = D_84183AB0;
sCamPresetPoolStandard = D_84183BDC;
sCamPresetPoolAngled = D_84183BE8;
sCamPresetPoolForwardLead = D_84183BF0;
sCamPresetPoolForwardAngled = D_84183BFC;
sCamPresetPoolSweepIn = D_84183C04;
sCamPresetPoolHighForward = D_84183C0C;
sCamPresetPoolLowStandard = D_84183C14;
sCamPresetPoolSideStandard = D_84183C1C;
sCamPresetPoolSideForward = D_84183C24;
sCamPresetPoolBreathAttack = D_84183C2C;
sCamPresetPoolBreathTarget = D_84183C34;
sIdleRoarCamPresetPool = D_84183C44;
sIdleOrbitCamPresetPool = D_84183C54;
sArenaOverviewPresetPool = D_84183C60;
sForesightCamPresetSeq = D_84183C6C;
sFaintCamPresetPool = D_84183C74;
sRecallSwitchOutCamPresetPool = D_84183C7C;
sSwayLaunchSpeedDefault = D_84183C90;
sAfterimageTrailRatios = D_84183C98;
sAfterimageRotationYStepLag = D_84183CA4;
sAgilityOffsetInit = D_84183CAC;
sDoubleTeamInitPhases = D_84183CB8;
sDoubleTeamOffsetInit = D_84183CC0;
sDoubleTeamCloneSigns = D_84183CCC;
sFaintAttackInitPhases = D_84183CDC;
sFaintAttackOffsetInit = D_84183CE4;
sFaintAttackCloneSigns = D_84183CF0;
sSignedMotionTransInit = D_84183D00;
sSignedMotionRotationInit = D_84183D0C;
sBlowAwayTransInit = D_84183D14;
sBlowAwayRotationInit = D_84183D20;
sPokeBallThrowTransInit = D_84183D28;
sPokeBallThrowRotationInit = D_84183D34;
sParalysisShiverOffsetInit = D_84183D3C;
sActorCallbackNoop = D_84183D50;
sActorCallbackSetTable = D_84183D54;
sEmptyCameraStage = D_84184144;
sCameraStageNoop = D_84184148;
sCameraStageSetTable = D_8418414C;
sArenaOverviewCamPresets = D_841844D0;
sBattleCameraPresets = D_8418455C;
sBattleCameraPresetWide37 = D_84184968;
sBattleCameraPresetWide38 = D_84184984;
sMoveCameraPresetTable = D_841849BC;
sRazorWindChargeCamPreset = D_84185196;
sSolarBeamChargeCamPreset = D_8418519E;
sSkullBashChargeCamPreset = D_841851A6;
sSkyAttackChargeCamPreset = D_841851AE;
sSendOutCamTrackDescs = D_841851BC;
sSendOutCamTrackByteSizes = D_841851D4;
sArenaFixedCameras = D_84185258;
sWeatherTypeDamageModifiers = D_84185400;
sStatStageMultipliers = D_84185410;
sAccuracyStageMultipliers = D_8418542C;
sFlailReversalPowerTable = D_84185448;
sPresentOutcomeTable = D_84185454;
sMoveEffectPriorities = D_8418545C;
sMagnitudePowerTable = D_8418546C;
sHighCritMoves = D_8418547C;
sCritStageThresholds = D_84185484;
sMetronomeExcludedMoves = D_8418548C;
sConsumableHeldItemEffects = D_8418549C;
sMoveAnnounceUsedMoves1 = D_841854B4;
sMoveAnnounceUsedMoves2 = D_841854D4;
sMoveAnnounceUsedMoves3 = D_841854DC;
sMoveAnnounceAttackMoves = D_841854E8;
sMoveEffectCommandStreams = D_84185C3C;
sBattleCommandHandlers = D_84185EB0;
sBattleHudWidgets = D_84186188;
sSide0PortraitWidget = D_841861D8;
sSide1PortraitWidget = D_84186200;
sSide0PokeBallRowWidget = D_84186278;
sSide1PokeBallRowWidget = D_841862A0;
sMonDetailPartnerSlots = D_841865EA;
sBattleTextBoxWidget = D_841866D8;
sTrainerPortraitWidget = D_84186728;
sScreenWipeWidget = D_84186868;
sEndBannerWidget = D_84186890;
sReplayBadgeWidget = D_841868B8;
sDemoLogoWidget = D_841868E0;
sDemoMarqueeWidget = D_84186908;
sBattleHudOpaDecalDL = D_841869A8;
sBattleHudXluModulateDL = D_841869E0;
sBattleHudFaintedNoiseDL = D_84186A20;
sEndBannerSilhouetteDL = D_84186B20;
sEndBannerGlowLerpDL = D_84186B60;
sPortraitBaseX = D_84186BA0;
sSideBoxBaseX = D_84186BAC;
sNameplateBaseY = D_84186BB0;
sHpBarMaxWidth = D_84186BF0;
sPokeBallRowBaseX = D_84186BF4;
sPokeBallIconSpacingX = D_84186BFC;
sCommandButtonBaseX = D_84186C00;
sCommandButtonBaseY = D_84186C0C;
sMoveMenuBaseX = D_84186C2C;
sMoveMenuPillOffsetX = D_84186C34;
sMoveDetailBaseX = D_84186C8C;
sRosterPanelBaseX = D_84186CD4;
sMonDetailBaseX = D_84186D3C;
sMonDetailTypeBadgeOffsetX = D_84186D78;
sDialogPanelBaseX = D_84186DD8;
sDialogPanelWidth = D_84186DE0;
sQuitOptionGapX = D_84186DE8;
sQuitCursorWidth = D_84186DEC;
sMessageBoxBaseX = D_84186E00;
sMessageBoxLineHeight = D_84186E18;
sTrainerPortraitBaseX = D_84186E1C;
sMoveHintBaseX = D_84186E2C;
sRosterHint1v1BaseX = D_84186E4C;
sRosterHintCoopBaseX = D_84186E58;
sTurnTimerBaseX = D_84186E8C;
sTurnTimerDigitsOffsetX = D_84186E9C;
sMatchTimerBaseX = D_84186EA4;
sEndBannerBaseX = D_84186ED0;
sReplayBadgeBaseX = D_84186ED8;
sDemoLogoBaseX = D_84186EE0;
sDemoMarqueeBaseX = D_84186EE8;
sAuxBackdropBaseX = D_84186EF0;
sHudSlideFadeAnimFrames = D_84186F00;
sHudPanelCloseAnimFrames = D_84186F04;
sHudPanelOpenAnimFrames = D_84186F08;
sHudHorizontalSlideDist = D_84186F0C;
sHudVerticalSlideDist = D_84186F10;
sHorizSlideEaseStepsBase1 = D_84186F13;
sHorizSlideEaseSteps = D_84186F14;
sVertSlideEaseStepsBase1 = D_84186F1B;
sVertSlideEaseSteps = D_84186F1C;
sMoveMenuSpreadEaseY = D_84186F24;
sMoveMenuSpreadEaseX = D_84186F2C;
sScreenWipeAnimFrames = D_84186F34;
sHpBoxFlashAnimFrames = D_84186F38;
sBattleUiWhiteRgb = D_84186F3C;
sNameplatePortRgbTable = D_84186F44;
sPanelPortRgbTable = D_84186F50;
sAButtonHighlightRgb = D_84186F68;
sCButtonIconRgb = D_84186F70;
sHpBarHighRgb = D_84186F7C;
sHpBarEmptyTrackRgb = D_84186F88;
sIllegalMovesetTextRgb = D_84186F90;
sMovePpNumberRgb = D_84186F94;
sBattleUiTypeRgbTable = D_84186F98;
sTurnTimerStateRgbTable = D_84186FD4;
sStatusBadgeTexIndices = D_84186FE0;
sTypeBadgeTexIndices = D_84186FE8;
sChoiceErrorTextIds = D_84186FFC;
sEndBannerRevealRamp = D_84187004;
sComOffenseScoreWeight = D_84187030;
sComDefenseScoreWeight = D_84187034;
sComSwitchBaseWeight = D_84187038;
sComMoveComboWeight = D_8418703C;
sComMajorStatusWeight = D_84187040;
sComStatStageWeights = D_84187044;
sComFlinchScoreWeight = D_8418704C;
sComUtilityEffectWeight = D_84187050;
sComUnusedScoreWeight = D_84187054;
sComVolatileStatusWeight = D_84187058;
sComWeatherScoreWeight = D_8418705C;
sComDelayedMoveWeight = D_84187060;
sComRecoveryBonusWeight = D_84187064;
sAuroraBeamInnerCombineC1 = D_84187070;
sAuroraBeamInnerCombineC2 = D_84187090;
sAuroraBeamOuterCombineC1 = D_841870B0;
sAuroraBeamOuterCombineC2 = D_841870D0;
sIceBeamRibbonCombineC1 = D_841870F0;
sIceBeamRibbonCombineC2 = D_84187110;
sPsybeamInnerCombineC1 = D_84187130;
sPsybeamInnerCombineC2 = D_84187150;
sPsybeamOuterCombineC1 = D_84187170;
sPsybeamOuterCombineC2 = D_84187190;
sEffect77InnerCombineC1 = D_841871B0;
sEffect77InnerCombineC2 = D_841871D0;
sEffect77OuterCombineC1 = D_841871F0;
sEffect77OuterCombineC2 = D_84187210;
sSolarBeamTubeCombineC1 = D_84187230;
sSolarBeamTubeCombineC2 = D_84187250;
sHyperBeamInnerCombineC1 = D_84187270;
sHyperBeamInnerCombineC2 = D_84187290;
sHyperBeamOuterCombineC1 = D_841872B0;
sHyperBeamOuterCombineC2 = D_841872D0;
sHyperBeamRibbonCombineC1 = D_841872F0;
sHyperBeamRibbonCombineC2 = D_84187310;
sSurfTerrainGridPtr = D_84187330;
sSurfCameraBoundsPtr = D_84187334;
sSurfWaterSurfaceSetupDL = D_84187338;
sSurfUnderwaterQuadSetupDL = D_841873B0;
sStrip400StatePtr = D_84187498;
sStrip400RenderSetupDL = D_841874A0;
sRadial20PoolBasePtr = D_84187530;
sRadial20FlatRibbonSetupDL = D_84187538;
sRadial20PrismBeamSetupDL = D_841875C0;
sTriAttackRibbonRedLut = D_84187610;
sTriAttackRibbonGreenLut = D_84187614;
sTriAttackRibbonBlueLut = D_84187618;
sTriAttackPrismRadiusScale = D_8418761C;
sRippleGrid16Ptr = D_84187630;
sRippleGrid16SetupDL = D_84187660;
sPhaseGrid16Ptr = D_841876E0;
sPhaseGrid16SetupDL = D_84187710;
sFlatGrid16Ptr = D_84187790;
sFlatGrid16SetupDL = D_841877C0;
sSwiftRibbonPoolPtr = D_84187840;
sSwiftRibbonStripSetupDL = D_84187888;
sSwiftStarHeadDL = D_841878D8;
sThickLineSetupDL = D_84187940;
sThickLineTemplateVtx = D_841879D0;
sFourStreamTrailPoolPtr = D_84187A70;
sSonicBoomHeadMeshDL = D_84187AB8;
sSonicBoomTrailStripSetupDL = D_84187B20;
sSpikeCannonPoolPtr = D_84187B70;
sSpikeCannonTrailSetupDL = D_84187B78;
sStingerStreamPoolPtr = D_84187BD0;
sStingerTrailSetupDL = D_84187BD8;
sLeafTrailStripSetupDL = D_84187C30;
sLeafPetalHeadQuadDL = D_84187CC0;
sDoubleTextureTrailPoolPtr = D_84187D40;
sDoubleTextureTrailSetupDL = D_84187D48;
sSixSlotTrailArenaBasePtr = D_84187DC0;
sSixSlotTrailDefaultColor = D_84187DC4;
sSixSlotTrailSetupDL = D_84187DD0;
sAuxSparklePoolPtr = D_84187E40;
sAuxSparkleBillboardDL = D_84188690;
sSpikeStingerHeadMeshDL = D_84188A70;
sParticlePool = D_8418C950;
sParticlePoolCursor = D_8418C954;
sParticleSharedAnchors = D_8418C958;
sBattleAnimAssetPointers = D_8418CA20;
sBattleAnimFlatGridTexture = D_8418CAB0;
sBattleAnimFourStreamTexture = D_8418CAB4;
sBattleAnimRippleGridTexture = D_8418CAB8;
sBattleAnimRibbonSheetTexture = D_8418CABC;
sBattleAnimScreenQuadAsset = D_8418CB88;
sBattleAnimResourceList = D_8418D240;
sBattleAnimResourceTablePtrs = D_8418D260;
sEffectDisplayPool = D_8418D2A0;
sParticleCachedAnchorPos = D_84190020;
sEffectDisplayRootNode = D_84190030;
sParticleMatrixPoolIndex = D_84190070;
sParticleMatrixPool = D_84190074;
sBattleAnimDefaultScale = D_84190078;
sBattleAnimCameraContext = D_84190090;
sBattleAnimCameraSnapshot = D_84190098;
sBattleAnimCameraSnapshotPtr = D_84190114;
sParticleEmitterPool = D_84190150;
sParticleEmitterPoolCursor = D_84190154;
sParticleBurstRotationJitter = D_84190158;
sParticleBurstAxisOffsetXY = D_84190160;
sParticleBurstAxisOffsetZ = D_84190164;
sBattleAnimScriptCursor = D_84190170;
sBattleAnimScriptEmitter = D_84190174;
sBattleAnimSingleAnchorMode = D_84190178;
sPrimaryAnimQueuedId = D_84190180;
sPrimaryAnimPending = D_84190184;
sPrimaryAnimPhaseMode = D_84190188;
sSecondaryAnimQueuedId = D_8419018C;
sSecondaryAnimPending = D_84190190;
sBattleAnimCurrentOwner = D_84190194;
sBattleAnimSecondaryOwner = D_84190198;
sBattleAnimTertiaryOwner = D_8419019C;
sForcedSwitchFadeTrigger = D_841901A4;
sDigMoundEventPending = D_841901A8;
sProceduralEffectPersist = D_841901AC;
sProceduralEffectStateFlag = D_841901B0;
sEffectCallbackSlotCursor = D_841901B4;
sBattleAnimImpactPhaseFlag = D_841901B8;
sEffectUpdateCallbacks = D_841901C0;
sEffectDrawCallbacks = D_841901E0;
sBattleStageGeoLayoutPtr = D_84190200;
sBattleStageBackdrop = D_84190204;
sBattleStageIndex = D_84190208;
sBattleMainSceneGraphRoot = D_8419020C;
sBattleSplitSceneGraphRoot = D_84190210;
sBattleStageLightTints = D_84190218;
sSide0ThumbnailCamera = D_84190230;
sSide1ThumbnailCamera = D_84190320;
sBattleDebugPaused = D_84190410;
sBattleDebugStepFrame = D_84190411;
sSide0ThumbnailImage = D_84190414;
sSide1ThumbnailImage = D_84190418;
sSide0ThumbnailRoot = D_8419041C;
sSide1ThumbnailRoot = D_84190420;
sMainBattleCamera = D_84190428;
sMainBattleCameraFlags = D_84190429;
sMainBattleCameraEye = D_841904D0;
sMainBattleCameraAt = D_841904DC;
sSubstituteModelContext = D_84190518;
sMoveVfxLoadContext = D_8419051C;
sSendOutCamTrackBuffer = D_84190520;
sBattleArenaId = D_841910D8;
sSpeciesCueArchive = D_841910DC;
sSubBattleCamera = D_841910E0;
sSubBattleCameraFlags = D_841910E1;
sMainCamController = D_841911E0;
sSubCamController = D_841911E4;
sActiveCamController = D_841911E8;
sActiveCamStageIndex = D_841911EC;
sActiveActorCallbackSlot = D_841911F4;
sHitKoShortenedFlag = D_841911F8;
sSendOutCamTrackId = D_841911F9;
sIdleWeatherSpawned = D_841911FA;
sBattleActors = D_84191200;
sSide0BattleActor = D_84191208;
sSide1BattleActor = D_8419120C;
sSpeciesCueTableBuffer = D_84191210;
sActiveSnapshotPtr = D_84193DD0;
sMoveResourceRequest = D_84193DD8;
sMoveResourceRequestFlags = D_84193DDC;
sSpeciesCloseUpCamData = D_84193DF8;
sSpeciesMetricsData = D_84193E38;
sSpeciesThumbnailFraming = D_84193E98;
sSpeciesSpecialCueAnchors = D_84193ED8;
sThumbnailStates = D_84193F80;
sSide0ThumbnailState = D_84193F88;
sSide1ThumbnailState = D_84193F8C;
sMotionPreVelDamping = D_84193F90;
sMotionLaunchImpulse = D_84193F94;
sMotionPostVelDrag = D_84193F98;
sMotionTimeScaleFactor = D_84193F9C;
sBattleSceneDebugState = D_84193FA0;
sDebugStepInputReady = D_84193FA4;
sBattleRngBufferIndex = D_84195180;
sBattleCommandStream = D_84195198;
sBattleCommandStreamEnd = D_841951B6;
sBattleCommandCursor = D_841951B8;
sBattleAttackerSide = D_841951BC;
sBattleDefenderSide = D_841951BD;
sBattleFirstMoverSide = D_841951BE;
sBattleCurrentMoveId = D_841951BF;
sBattleCurrentMoveSlot = D_841951C0;
sBattleCurrentMoveType = D_841951C1;
sBattleCurrentMovePower = D_841951C2;
sBattleCurrentMoveEffect = D_841951C3;
sBattleCurrentMoveAccuracy = D_841951C4;
sBattleAttackerHeldItem = D_841951C5;
sBattleDefenderHeldItem = D_841951C6;
sBattleCurrentDamageLow = D_841951CA;
sBattleCalcAttackStat = D_841951CC;
sBattleCalcDefenseStat = D_841951CE;
sBattleCalcAttackerLevel = D_841951D0;
sBattleCritFlag = D_841951D1;
sBattleMoveFailed = D_841951D2;
sBattleSecondaryEffectBlocked = D_841951D3;
sBattleLethalDamageClamped = D_841951D4;
sBattleTypeModifier = D_841951D5;
sBattleTurnAborted = D_841951D6;
sBattleKickCounter = D_841951D7;
sBattleStatChangeResult = D_841951D8;
sBattleStatChangeParam = D_841951D9;
sBattleBeatUpDidHit = D_841951E0;
sBattleDisplayCritResult = D_841951E4;
sBattleDisplayEffectiveness = D_841951E5;
sBattleSubstituteHitState = D_841951E6;
sBattleSurvivalTrigger = D_841951E7;
sBattleLastAppliedDamage = D_841951E8;
sBattleHudFontHandle = D_8419A0B0;
sTrainerPortraitTexBuf = D_8419A0B8;
sMoveDescriptionCache = D_8419C0C0;
sDemoMarqueeWrapWidth = D_8419D7A0;
sQuitOptionOffsetsX = D_8419D7A4;
sQuitYesOptionOffsetX = D_8419D7A6;
sComPredictedSwitchPair = D_8419D7B0;
sComPredictedSwitchScore = D_8419D7B1;
sComTurnRandomByte = D_8419D7B2;
sComCandidatePlans = D_8419D7C0;
sComSimBattleState = D_8419E780;
sComSimSide1State = D_8419E84C;
sComSimWeather = D_8419E918;
sComSimDecidingSide = D_8419E91A;
sComSimSnapshotStack = D_8419E920;
sComTrackedMoveMemory = D_8419EE00;
sBattleVfxSharedArena = D_8419F070;
sSonicBoomFrameTimer = D_841A4D00;
sSpikeCannonFrameTimer = D_841A4D02;
sStingerStreamFrameTimer = D_841A4D04;
sTriAttackFrameTimer = D_841A4D06;
sSharedEffectModelMtx = D_841A4D08;
sIceBeamEmitTimer = D_841A4D48;
sTrapLassoEmitTimer = D_841A4D4A;
sSwiftEmitTimer = D_841A4D4C;
sStringShotEmitTimer = D_841A4D4E;
sHyperBeamEmitTimer = D_841A4D50;
sDisableBeamEmitTimer = D_841A4D52;
sRazorLeafEmitTimer = D_841A4D54;
sPetalDanceEmitTimer = D_841A4D56;
sSurfGridEndTriggered = D_841A4D60;
sSurfWaterTile0Scroll = D_841A4D62;
sSurfWaterTile1Scroll = D_841A4D64;
sRippleGrid16FadeOutFlag = D_841A4D70;
sPhaseGrid16FadeOutFlag = D_841A4D80;
sFlatGrid16FadeOutFlag = D_841A4D90;
sSwiftPoolEndFrame = D_841A4DA0;
sSwiftPoolFrameCount = D_841A4DA2;
sSwiftPoolPhase = D_841A4DA4;
sLeafTrailPoolEndFrame = D_841A4DB0;
sLeafTrailPoolFrameCount = D_841A4DB2;
sLeafTrailPoolPhase = D_841A4DB4;
sSixSlotTrailEndFrame = D_841A4DC0;
sSixSlotTrailFrameCount = D_841A4DC2;
sSixSlotTrailEndingFlag = D_841A4DC4;
/* Geo layout command state (src/40600.c), GB Tower scheduler clients, GB save buffers and Transfer Pak error scene. */
sGeoPool = D_80126450;
sGeoStack = D_80126458;
sGeoNodeList = D_80126498;
sGeoNodeIndex = D_80126518;
sGeoStackIndex = D_8012651A;
sGeoReturnIndex = D_8012651E;
sGeoCmd = D_80126520;
gGbEmuClient = D_801281B0;
gGbAudioClient = D_801281B4;
gGbSaveDldBuffers = D_80128730;
sControllerNodes = D_82A019C8;
sEyeAnimations = D_82A01898;
sRepeatController = D_801270AC;
