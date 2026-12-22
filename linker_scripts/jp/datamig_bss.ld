/* C-owned .data/.bss that lies inside a JP fragment's loaded image or runtime
 * storage. The image supplies the initial bytes, so these are NOLOAD views at
 * the JP addresses; linker_scripts/us/datamig_bss.ld documents each object.
 *
 * Linked before pokestadiumgs.ld so these input sections are claimed here.
 */

SECTIONS
{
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

    .fragment31_177430_bss 0x882345A4 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/lab_pc/fragment31_177430.o(.bss)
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

    .fragment44_1F0680_bss 0x8AF2B9E0 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_1F0680.o(.bss)
    }

    .fragment44_20D3A0_bss 0x8AF39058 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_20D3A0.o(.bss)
    }

    .fragment44_212740_bss 0x8AF3A198 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/earls_pokemon_academy/fragment44_212740.o(.bss)
    }

    .fragment67_34AB40_bss 0x8291B534 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/demo_scenes/fragment67_34AB40.o(.bss)
    }

    .fragment67_34B0F0_bss 0x8291B588 (NOLOAD) : SUBALIGN(4)
    {
        build/src/fragments/demo_scenes/fragment67_34B0F0.o(.bss)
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

}
