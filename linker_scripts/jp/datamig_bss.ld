/* C-owned .data/.bss that lies inside a JP fragment's loaded image or runtime
 * storage. The image supplies the initial bytes, so these are NOLOAD views at
 * the JP addresses; linker_scripts/us/datamig_bss.ld documents each object.
 *
 * Linked before pokestadiumgs.ld so these input sections are claimed here.
 */

SECTIONS
{
    .27590_data 0x800931CC (NOLOAD) : SUBALIGN(4)
    {
        build/src/27590.o(.data)
    }

    .fragment1_code_bss 0x835040E4 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/gym_leader_castle_clear/fragment1_code.o(.bss)
    }

    .fragment2_code_bss 0x81900820 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/minigame_shared_graphics/fragment2_code.o(.bss)
    }

    .fragment10_D5250_bss 0x82802A60 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/transfer_pak_select/fragment10_D5250.o(.bss)
    }

    .fragment15_code_bss 0x83F00400 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/n64_logo/fragment15_code.o(.bss)
    }

    .fragment16_code_bss 0x82001CB8 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/title_screen/fragment16_code.o(.bss)
    }

    .fragment17_113A60_bss 0x822104B8 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/area_select/fragment17_113A60.o(.bss)
    }

    .fragment17_1154C0_data 0x8220EA50 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/area_select/fragment17_1154C0.o(.data)
    }

    .fragment17_1154C0_bss 0x82210510 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/area_select/fragment17_1154C0.o(.bss)
    }

    .fragment17_1162A0_bss 0x8220EB10 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/area_select/fragment17_1162A0.o(.bss)
    }

    .fragment17_118870_bss 0x82210580 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/area_select/fragment17_118870.o(.bss)
    }

    .fragment17_11A7F0_data 0x82210890 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/area_select/fragment17_11A7F0.o(.data)
    }

    .fragment17_11B210_bss 0x82210B02 (NOLOAD) : SUBALIGN(2)
    {
        build/src/fragments/area_select/fragment17_11B210.o(.bss)
    }

    .fragment19_121100_bss 0x82305E68 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/cup_select/fragment19_121100.o(.bss)
    }

    .fragment19_124E40_bss 0x82306AF8 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/cup_select/fragment19_124E40.o(.bss)
    }

    .fragment20_12C460_bss 0x8261A3D0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/battle_prep/fragment20_12C460.o(.bss)
    }

    .fragment21_140700_bss 0x82508F7C (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/gym_leader_castle/fragment21_140700.o(.bss)
    }

    .fragment21_140B40_bss 0x82508D08 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/gym_leader_castle/fragment21_140B40.o(.bss)
    }

    .fragment21_143DD0_bss 0x82508F78 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/gym_leader_castle/fragment21_143DD0.o(.bss)
    }

    .fragment21_144790_data 0x82509004 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/gym_leader_castle/fragment21_144790.o(.data)
    }

    .fragment21_144790_bss 0x82508FF0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/gym_leader_castle/fragment21_144790.o(.bss)
    }

    .fragment21_147D10_bss 0x82509680 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/gym_leader_castle/fragment21_147D10.o(.bss)
    }

    .fragment22_14A2E0_bss 0x827034C8 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/options/fragment22_14A2E0.o(.bss)
    }

    .fragment22_14B090_bss 0x827034E0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/options/fragment22_14B090.o(.bss)
    }

    .fragment23_code_data 0x82A01964 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/transfer_pak_error/fragment23_code.o(.data)
    }

    .fragment23_code_bss 0x82A018D0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/transfer_pak_error/fragment23_code.o(.bss)
    }

    .fragment24_150C10_bss 0x82B12400 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/event_battle/fragment24_150C10.o(.bss)
    }

    .fragment31_177430_bss 0x882345A4 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/lab_pc/fragment31_177430.o(.bss)
    }

    .fragment31_18E660_bss 0x88234671 (NOLOAD) : SUBALIGN(1)
    {
        build/src/fragments/lab_pc/fragment31_18E660.o(.bss)
    }

    .fragment32_1B6E40_data 0x88308E20 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/pokedex/fragment32_1B6E40.o(.data)
    }

    .fragment43_1E5A10_data 0x8AC08788 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/academy_shared_library/fragment43_1E5A10.o(.data)
    }

    .fragment43_1E5A10_bss 0x8AC09798 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/academy_shared_library/fragment43_1E5A10.o(.bss)
    }

    .fragment44_1EE290_bss 0x8AF2B9D0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_1EE290.o(.bss)
    }

    .fragment44_1F0680_bss 0x8AF2B9E0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_1F0680.o(.bss)
    }

    .fragment44_207AF0_bss 0x8AF35260 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_207AF0.o(.bss)
    }

    .fragment44_20D3A0_bss 0x8AF39058 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_20D3A0.o(.bss)
    }

    .fragment44_212740_bss 0x8AF3A198 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_212740.o(.bss)
    }

    .fragment45_2251A0_data 0x8AB12968 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/pokemon_quiz/fragment45_2251A0.o(.data)
    }

    .fragment45_2251A0_bss 0x8AB161F0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/pokemon_quiz/fragment45_2251A0.o(.bss)
    }

    .fragment45_22AB80_bss 0x8AB16676 (NOLOAD) : SUBALIGN(2)
    {
        build/src/fragments/pokemon_quiz/fragment45_22AB80.o(.bss)
    }

    .fragment53_code_bss 0x8650D440 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/scyther_game/fragment53_code.o(.bss)
    }

    .fragment54_code_bss 0x86607410 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/pichu_game/fragment54_code.o(.bss)
    }

    .fragment55_code_bss 0x8670C850 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/togepi_game/fragment55_code.o(.bss)
    }

    .fragment57_code_bss 0x8330ABF8 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/move_relearner_scene/fragment57_code.o(.bss)
    }

    .fragment58_code_bss 0x83404948 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/prize_pokemon_award/fragment58_code.o(.bss)
    }

    .fragment59_code_bss 0x8691A2A0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/cleffa_game/fragment59_code.o(.bss)
    }

    .fragment60_code_bss 0x86A465BC (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/delibird_game/fragment60_code.o(.bss)
    }

    .fragment61_code_bss 0x86B17A78 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/eevee_game/fragment61_code.o(.bss)
    }

    .fragment66_code_bss 0x82E05778 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/credits/fragment66_code.o(.bss)
    }

    .fragment67_344D70_bss 0x8291B1A0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/demo_scenes/fragment67_344D70.o(.bss)
    }

    .fragment67_34AB40_bss 0x8291B534 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/demo_scenes/fragment67_34AB40.o(.bss)
    }

    .fragment67_34B0F0_bss 0x8291B588 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/demo_scenes/fragment67_34B0F0.o(.bss)
    }

    .fragment69_code_bss 0x8F1DE968 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/debug_model_viewer/fragment69_code.o(.bss)
    }

    .fragment72_code_bss 0x8F4020C0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/debug_creating_icon/fragment72_code.o(.bss)
    }

    .fragment73_code_bss 0x8F5009A0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/debug_music_room/fragment73_code.o(.bss)
    }

    .fragment74_code_bss 0x8F600BF0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/debug_trainer_viewer/fragment74_code.o(.bss)
    }

    .fragment75_code_bss 0x8FA0208A (NOLOAD) : SUBALIGN(2)
    {
        build/src/fragments/debug_ogawanoyu/fragment75_code.o(.bss)
    }

    .fragment77_code_bss 0x8F809D9C (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/debug_pokemon_editor/fragment77_code.o(.bss)
    }

    .fragment79_393CA0_bss 0x84194D38 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/battle_engine/fragment79_393CA0.o(.bss)
    }

    .fragment79_3A4250_data 0x84185D80 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/battle_engine/fragment79_3A4250.o(.data)
    }

    .fragment79_3C40B0_bss 0x8419E4C8 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/battle_engine/fragment79_3C40B0.o(.bss)
    }

    .fragment82_420EA0_data 0x82D07438 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/custom_rules_editor/fragment82_420EA0.o(.data)
    }

    .fragment83_code_bss 0x82C05E30 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/battle_rules_viewer/fragment83_code.o(.bss)
    }

    .fragment84_code_bss 0x8FC0C728 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/debug_making_vs/fragment84_code.o(.bss)
    }

}
